"""Find unmapped dispatchers and prepare an optional, reviewable stage split."""

import csv
import difflib
import hashlib
import json
import re
import subprocess
import tempfile
from collections import defaultdict
from pathlib import Path

import focus
import origins
import patterns
from toolchain import ROOT, STATE

# Like audit_mml.inspect, offsets include the program's 0x800 header. See origins.py.


def program(archive, part):
    folder = ROOT / "config/overlay" / ("splat.us." + archive)
    chunks = json.loads((folder / "build.json").read_text())["overlays"]
    entries = [c for c in chunks if c[0] == part and "progbin" in part.lower()]
    if len(entries) != 1:
        raise ValueError(f"Expected one program for {archive}/{part}")
    _, offset, _, size, _ = entries[0]
    filename = archive + ".BIN"
    raw = (ROOT / "disks/us/CDDATA/DAT" / filename).read_bytes()
    expected = (ROOT / "hash/us" / (filename + ".sha1")).read_text().split()[0]
    if hashlib.sha1(raw).hexdigest() != expected:
        raise ValueError(f"Archive changed: {archive}. Check ./mml doctor.")
    image = raw[offset : offset + size + 0x800]
    if len(image) != size + 0x800:
        raise ValueError(f"Truncated program: {archive}/{part}")
    return image


def find_segments(rows, archive=None, everything=False):
    """Keep complete containing segments. Only unmapped hashes drive selection,
    unless everything is asked for: then every unnamed assembly block is kept."""
    known = set()
    modules = defaultdict(list)
    for row in rows:
        if row["realm"] != "stage":
            continue
        if row["form"] in ("C", "stub"):
            known.add(row["sha256"])
        key = row["archive"], Path(row["source"]).parts[2]
        modules[key].append(row)
    if archive and not any(a == archive for a, _ in modules):
        raise ValueError(f"Unknown stage archive: {archive}")
    segments = defaultdict(list)
    hits = defaultdict(list)
    for (name, part), entries in sorted(modules.items()):
        if archive and name != archive:
            continue
        functions = {int(r["vram"], 16) for r in entries}
        image = None
        for row in entries:
            if row["form"] != "asm":
                continue
            source = row["source"]
            segments[source].append(row)
            if int(row["bytes"]) != patterns.SIZE or row["sha256"] in known:
                continue
            if image is None:
                image = program(name, part)
            offset = int(row["vram"], 16) - origins.origin(name)
            body = image[offset : offset + patterns.SIZE]
            if offset < 0 or hashlib.sha256(body).hexdigest() != row["sha256"]:
                raise ValueError(f"Wrong bytes for {name}/{row['name']}")
            match = patterns.decode(body, origins.origin(name), image, functions)
            if match:
                hits[source].append((row, match))
    chosen = sorted(hits)
    if everything:
        chosen = sorted(p for p in segments if re.fullmatch(r"[0-9a-fA-F]+\.s", Path(p).name))
    return {path: segments[path] for path in chosen}, hits


def split_segment(source, rows, text):
    """Only change an exact unnamed assembly entry with a known start and end."""
    _, archive, part, filename = Path(source).parts
    if not re.fullmatch(r"[0-9a-fA-F]+\.s", filename):
        raise ValueError(f"Expected an unnamed assembly segment: {source}")
    start = int(Path(filename).stem, 16)
    pos = start
    origin = origins.origin(archive)
    code = f"Code{origin + start:08X}"
    path = Path("src", archive, part, code + ".c")
    folder = f"config/overlay/splat.us.{archive}/../../../asm/{archive}/{part}/nonmatchings/{code}"
    lines = ['#include "common.h"', "", "/* Keep these stage routines in link order. */"]
    for row in sorted(rows, key=lambda r: int(r["vram"], 16)):
        address = int(row["vram"], 16)
        size = int(row["bytes"])
        if (row["source"] != source or row["form"] != "asm"
                or address != origin + pos or size <= 0 or size % 4):
            raise ValueError(f"Noncontiguous or invalid range at {row['name']} in {source}")
        # Splat emits func_ADDR.s even when its unsplit raw words had a D_ADDR label.
        name = row["name"]
        if name == f"D_{address:08X}":
            name = f"func_{address:08X}"
        if not re.fullmatch(r"[A-Za-z_]\w*", name):
            raise ValueError(f"Unsupported label {name}")
        lines.append(f'INCLUDE_ASM("{folder}", {name});')
        pos += size
    entries = list(re.finditer(r"(?m)^ +-[ ]+\[(0x[0-9A-Fa-f]+)\b", text))
    indexes = [i for i, m in enumerate(entries) if int(m[1], 16) == start]
    if len(indexes) != 1 or indexes[0] + 1 >= len(entries):
        raise ValueError(f"Cannot locate segment boundaries for {source}")
    entry, following = entries[indexes[0] : indexes[0] + 2]
    old = f"[{entry[1]}, asm]"
    if int(following[1], 16) != pos or not text.startswith(old, entry.start(1) - 1):
        raise ValueError(f"Unexpected segment type or end for {source}")
    at = entry.start(1) - 1
    text = text[:at] + f"[{entry[1]}, c, {code}]" + text[at + len(old):]
    return text, path, "\n".join(lines) + "\n"


def make_patch(segments):
    files = {}
    for source, rows in segments.items():
        _, archive, part, _ = Path(source).parts
        config = Path("config/overlay", "splat.us." + archive, part + ".yaml")
        if config not in files:
            original = (ROOT / config).read_text()
            files[config] = original, original
        original, text = files[config]
        updated, dest, content = split_segment(source, rows, text)
        if dest in files or (ROOT / dest).exists() or (ROOT / dest).is_symlink():
            raise ValueError(f"Refusing to replace {dest}")
        files[config] = original, updated
        files[dest] = "", content
    return "".join(
        line
        for path, (old, new) in sorted(files.items())
        for line in difflib.unified_diff(
            old.splitlines(True), new.splitlines(True),
            "a/" + str(path) if old else "/dev/null", "b/" + str(path),
        )
    )


def main(args, git):
    head, report, _, rows = focus.verified_inputs(git)
    focus.check_trial_inputs(git, head, report)
    segments, hits = find_segments(rows, args.archive, getattr(args, "all", False))
    unique = {r["sha256"] for copies in hits.values() for r, _ in copies}
    print(f"{len(unique)} unmapped dispatchers, {sum(map(len, hits.values()))} copies, "
          f"{len(segments)} segments at {head[:12]}.")
    if not args.patch:
        for path, entries in segments.items():
            print(f"{len(hits.get(path, [])):3} dispatchers in {len(entries):4} routines  {path}")
        return 0
    if not segments:
        return 0
    if git("status", "--porcelain"):
        raise ValueError("Prepare mapping patches from a clean verified tree.")
    patch = make_patch(segments)
    subprocess.run(["git", "apply", "--check", "--index", "-"], cwd=ROOT,
                   input=patch, text=True, check=True)
    base = STATE / "maps"
    base.mkdir(exist_ok=True)
    output = Path(tempfile.mkdtemp(prefix=head[:12] + "-", dir=base))
    (output / "mapping.diff").write_text(patch)
    with (output / "candidates.csv").open("w", newline="") as stream:
        writer = csv.writer(stream)
        writer.writerow(["commit", "source", "function", "vram", "sha256", "field", "table"])
        for path, copies in hits.items():
            for r, match in copies:
                writer.writerow([head, path, r["name"], r["vram"], r["sha256"],
                                 hex(match.field), hex(match.table)])
    print(f"Review {output / 'mapping.diff'} before applying. No source files changed.")
    return 0

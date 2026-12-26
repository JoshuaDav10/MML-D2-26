"""Turn the main program's unnamed assembly blocks into C files of placeholders.

Each block becomes one C file holding an INCLUDE_ASM line for every routine, in
link order, so the routines become ordinary targets for briefs and drafts. The
bytes of the build do not change: only where each routine is listed.
"""

import difflib
import re
import subprocess
import tempfile
from pathlib import Path

import focus
from toolchain import ROOT, STATE

# The yaml gives file offsets, and the executable has a 0x800 header first.
BASE = 0x8000F800
CONFIG = Path("config/splat.us.rock_neo.yaml")
ENTRY = re.compile(r"(?m)^ +- +\[(0x[0-9A-Fa-f]+), *([^\]]*)\]")


def plan(rows, text):
    """Return the new yaml text and {path: content} for every unnamed block."""
    entries = list(ENTRY.finditer(text))
    by_source = {}
    for r in rows:
        if r["archive"] == "rock_neo":
            by_source.setdefault(r["source"], []).append(r)
    files, out = {}, text
    for i, m in enumerate(entries):
        offset, kind = int(m[1], 16), m[2].strip()
        if kind != "asm":
            continue
        source = f"asm/rock_neo/{offset:X}.s"
        routines = sorted(by_source.get(source, []), key=lambda r: int(r["vram"], 16))
        if not routines:
            raise ValueError(f"No routines are known for {source}")
        code = f"Code{BASE + offset:08X}"
        lines = ['#include "common.h"', "", "/* Keep these routines in link order. */"]
        at = offset
        for r in routines:
            address, size = int(r["vram"], 16), int(r["bytes"])
            if r["realm"] != "engine" or r["form"] != "asm":
                raise ValueError(f"{r['name']} in {source} is not unmapped game code")
            if address != BASE + at or size <= 0 or size % 4:
                raise ValueError(f"{r['name']} in {source} does not follow the routine before it")
            if not re.fullmatch(r"[A-Za-z_]\w*", r["name"]):
                raise ValueError(f"Unsupported label {r['name']}")
            lines.append(
                f'INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/{code}", {r["name"]});'
            )
            at += size
        if i + 1 >= len(entries) or int(entries[i + 1][1], 16) != at:
            raise ValueError(f"The routines of {source} do not fill the block")
        old = f"[{m[1]}, asm]"
        if out.count(old) != 1:
            raise ValueError(f"{old} is not unique in {CONFIG}")
        out = out.replace(old, f"[{m[1]}, c, {code}]")
        files[Path("src/rock_neo", code + ".c")] = "\n".join(lines) + "\n"
    return out, files


def make_patch(rows, text):
    new, files = plan(rows, text)
    for dest in files:
        if (ROOT / dest).exists() or (ROOT / dest).is_symlink():
            raise ValueError(f"Refusing to replace {dest}")
    patch = "".join(difflib.unified_diff(
        text.splitlines(True), new.splitlines(True), "a/" + str(CONFIG), "b/" + str(CONFIG)
    ))
    for dest, content in sorted(files.items()):
        patch += "".join(difflib.unified_diff(
            [], content.splitlines(True), "/dev/null", "b/" + str(dest)
        ))
    return patch, files


def register(sub):
    p = sub.add_parser(
        "map-main", help="list the main program's unnamed assembly blocks, or prepare their split"
    )
    p.add_argument(
        "--patch", action="store_true", help="prepare a private patch without changing sources"
    )


def main(args, git):
    head, report, _, rows = focus.verified_inputs(git)
    focus.check_trial_inputs(git, head, report)
    text = (ROOT / CONFIG).read_text()
    _, files = plan(rows, text)
    count = sum(content.count("INCLUDE_ASM(") for content in files.values())
    size = sum(
        int(r["bytes"]) for r in rows
        if r["archive"] == "rock_neo" and r["realm"] == "engine" and r["form"] == "asm"
    )
    print(f"{len(files)} unnamed blocks, {count} routines, {size:,} bytes at {head[:12]}.")
    if not args.patch:
        for dest, content in sorted(files.items()):
            print(f"{content.count('INCLUDE_ASM('):4} routines  {dest}")
        return 0
    if not files:
        return 0
    if git("status", "--porcelain"):
        raise ValueError("Prepare mapping patches from a clean verified tree.")
    patch, _ = make_patch(rows, text)
    subprocess.run(["git", "apply", "--check", "--index", "-"], cwd=ROOT,
                   input=patch, text=True, check=True)
    base = STATE / "maps"
    base.mkdir(exist_ok=True)
    output = Path(tempfile.mkdtemp(prefix=head[:12] + "-main-", dir=base))
    (output / "mapping.diff").write_text(patch)
    print(f"Review {output / 'mapping.diff'} before applying. No source files changed.")
    print("Apply with: git apply --index FILE, then ./mml verify --staged. "
          "Mapping alone must add no C bytes.")
    return 0

"""Recover bounded PS1 switch tables from the verified image for m2c."""

import csv
import difflib
import os
import shutil
import subprocess
import tempfile
import re
import struct
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import focus
import workqueue
from toolchain import ROOT, PYTHON

TABLE = re.compile(r"%hi\((jtbl_([0-9A-Fa-f]{8}))\)")
LINE = re.compile(r"/\* [\dA-Fa-f]+ ([\dA-Fa-f]{8}) [\dA-Fa-f]{8} \*/")
LABEL = re.compile(r"(?m)^\s*(?:glabel |jlabel )?(\.L([\da-fA-F]{8}))(?=:|\s|$)")


def bound(words, hi, address):
    """Recognize sltiu / branch / index*4 / lui / addu / lw / jr."""
    if hi < 3 or hi + 4 >= len(words):
        raise ValueError("truncated dispatch")
    upper, add, load, _, jump = words[hi:hi+5]
    low = (load & 65535) - ((load & 32768) << 1)
    base = upper >> 16 & 31
    # Some loops hoist the base address and add the scaled index later.
    if (upper >> 26 == 15 and add >> 26 == 9 and add >> 21 & 31 == base
            and add >> 16 & 31 == base):
        low = (add & 65535) - ((add & 32768) << 1)
        if (upper & 65535) * 65536 + low != address:
            raise ValueError("table address mismatch")
        for k in range(hi+3, min(hi+40, len(words)-3)):
            shift, plus = words[k-1:k+1]
            index, scaled = shift >> 16 & 31, shift >> 11 & 31
            if shift >> 21 or shift & 2047 != 128:
                continue
            if plus >> 26 or plus & 2047 != 33 or {plus >> 21 & 31, plus >> 16 & 31} != {scaled, base}:
                continue
            ptr = plus >> 11 & 31
            for n in range(k+1, min(k+12, len(words)-2)):
                lw = words[n]
                if lw >> 26 != 35 or lw >> 21 & 31 != ptr or lw & 65535:
                    continue
                if words[n+2] != ((lw >> 16 & 31) << 21 | 8):
                    continue
                for j in range(hi+2, n-1):
                    cmp = words[j]
                    if (cmp >> 26 == 11 and cmp >> 21 & 31 == index and
                            words[j+1] >> 16 == (4 << 10 | (cmp >> 16 & 31) << 5)):
                        return cmp & 65535
        raise ValueError("unrecognized loop dispatch")
    if (upper >> 26 != 15 or load >> 26 != 35 or
            (upper & 65535) * 65536 + low != address or
            add & 63 != 33 or add >> 26 or add >> 11 & 31 != base or
            load >> 21 & 31 != base or jump != ((load >> 16 & 31) << 21 | 8)):
        raise ValueError("unrecognized table address or jump")
    regs = [add >> 21 & 31, add >> 16 & 31]
    if base not in regs:
        raise ValueError("unrecognized address addition")
    regs.remove(base)
    for i in range(hi - 1, max(-1, hi - 7), -1):
        shift = words[i]
        if shift >> 21 or shift & 2047 != 128 or shift >> 11 & 31 != regs[0]:
            continue
        index = shift >> 16 & 31
        for j in range(i-1, max(-1, i-17), -1):
            cmp = words[j]
            if cmp >> 26 != 11 or cmp >> 21 & 31 != index:
                continue
            check = cmp >> 16 & 31
            if any(w >> 16 == (4 << 10 | check << 5) for w in words[j+1:i]):
                return cmp & 65535
    raise ValueError("no matching bounds check")


def decode(listing, start, code, origin, image):
    """Use the comparison count, never scan until the first invalid pointer."""
    labels = {int(addr, 16): name for name, addr in LABEL.findall(listing)}
    words = struct.unpack(f"<{len(code)//4}I", code)
    tables = {}
    for line in listing.splitlines():
        match = TABLE.search(line)
        if not match:
            continue
        symbol, hex_addr = match.groups()
        address = int(hex_addr, 16)
        loc = LINE.search(line)
        if not loc or (int(loc[1], 16) - start) % 4:
            raise ValueError("missing dispatch location")
        hi = (int(loc[1], 16) - start) // 4
        count = bound(words, hi, address)
        offset = address - origin
        if not 1 <= count <= 4096 or offset < 0 or offset % 4 or offset + 4*count > len(image):
            raise ValueError("table outside image")
        entries = struct.unpack_from(f"<{count}I", image, offset)
        if any(x not in labels or not start <= x < start + len(code) or x % 4 for x in entries):
            raise ValueError("table target is not a local label")
        targets = tuple(labels[x] for x in entries)
        if symbol in tables and tables[symbol][1] != targets:
            raise ValueError("conflicting table lengths")
        tables[symbol] = (offset, targets)
    if not tables:
        raise ValueError("no named jump table")
    return tables


def recover(world, label):
    row = world.rows[label]
    path = world.listing(label)
    if not path:
        raise ValueError("missing assembly")
    text = path.read_text()
    code, origin, image = focus.reference(world.cache, row, world.report["trial_images"])
    tables = decode(text, int(row["vram"], 16), code, origin, image)
    extra = ["", ".section .rodata"]
    for symbol, (_, entries) in tables.items():
        extra.append("glabel " + symbol)
        extra.extend("    .word " + name for name in entries)
    return text + "\n".join(extra) + "\n", tables


def describe(tables):
    return " ".join(f"{name} [{pos:#x},{pos+len(labels)*4:#x})" for name, (pos, labels) in tables.items())


def scan(args, world, batch):
    import ladder

    if args.check:
        if not args.function:
            raise ValueError("--check requires one function")
        return check(world, batch, world.row(args.function, args.archive), args.check)
    todo = [t for t in world.tasks if int(t["Computed jumps"]) and
            t["Tier"] != "map-first" and (args.copies or t["Tier"] != "reuse") and
            (not args.archive or t["Target"].startswith(args.archive + "/"))]
    if args.function:
        label = workqueue.label(world.row(args.function, args.archive))
        todo = [world.task[label]] if label in world.task else []
        if not todo or world.rows[label]["form"] != "stub":
            raise ValueError("Need an unmatched function in a C file.")
        todo = [dict(todo[0], Target=label)]
    todo = todo[:args.limit]
    out = batch.dir / "switches" / world.head[:12]
    out.mkdir(parents=True, exist_ok=True)

    def one(t):
        label = t["Target"]
        try:
            text, tables = recover(world, label)
        except ValueError as exc:
            return label, "unsupported", str(exc)
        file = out / (label + ".s")
        file.parent.mkdir(parents=True, exist_ok=True)
        file.write_text(text)
        status = "decoded"
        if args.drafts or args.function:
            draft = ladder.machine_draft(world, batch, label, listing=file)
            status = "no draft"
            if draft:
                file.with_suffix(".c").write_text(draft)
                status = "draft"
        return label, status, describe(tables)

    with ThreadPoolExecutor(args.jobs) as pool:
        rows = list(pool.map(one, todo))
    report = out / ("inventory" if not args.function else "single")
    with report.with_suffix(".csv").open("w", newline="") as f:
        writer = csv.writer(f)
        writer.writerow(["Target", "Status", "Table and program offsets or reason"])
        writer.writerows(rows)
    print(f"{len(rows)} candidates. {dict(Counter(r[1] for r in rows))}")
    print(f"Unverified switch inputs and drafts in {out}")
    if args.function:
        print(*rows[0])
        return int(rows[0][1] != "draft")
    return 0


def layout(config, stem, start, end):
    """Carve out a table in assembly data or extend a neighboring C segment."""
    items = list(re.finditer(
        r"(?m)^( +)- \[(0x[\da-fA-F]+), ([.\w]+)(?:, ([\w.]+))?\][ \t]*$", config
    ))
    offsets = [int(m[2], 16) for m in items]
    if not (start % 4 == end % 4 == 0 and start < end):
        raise ValueError("Bad table range.")
    owners = [i for i, m in enumerate(items) if m[3] == ".rodata" and m[4] == stem]
    for i, m in enumerate(items[:-1]):
        if m[3] != "rodata" or not offsets[i] <= start < end <= offsets[i+1]:
            continue
        lines = []
        if start > offsets[i]:
            lines.append(m[0])
        if owners == [i-1] and start == offsets[i]:
            pass  # existing C data grows at the end
        elif owners == [i+1] and end == offsets[i+1]:
            # Move the existing C data start earlier and preserve comments.
            item = items[i+1]
            suffix = config[m.end():item.start(2)] + hex(start) + config[item.end(2):]
            return config[:m.start()] + "\n".join(lines) + suffix
        elif owners:
            raise ValueError("Separate data ranges share this C file. Split the source first.")
        else:
            lines.append(f"{m[1]}- [0x{start:X}, .rodata, {stem}]")
        if end < offsets[i+1]:
            lines.append(f"{m[1]}- [0x{end:X}, rodata]")
        return config[:m.start()] + "\n".join(lines) + config[m.end():]
    raise ValueError("No single assembly rodata region covers this table.")


def check(world, batch, row, draft):
    """Build the stage with real section placement. No source or ledger writes."""
    import cli

    if row["realm"] != "stage" or row["form"] != "stub":
        raise ValueError("Scratch checks need one unmatched stage function.")
    if cli.dirty():
        raise ValueError("Use a clean verified checkout. The scratch build uses HEAD.")
    label = workqueue.label(row)
    _, tables = recover(world, label)
    if len(tables) != 1:
        raise ValueError("Lay out multiple tables manually.")
    start, entries = next(iter(tables.values()))
    src = Path(row["source"])
    ar, part = src.parts[1:3]
    config = Path("config/overlay", f"splat.us.{ar}", part + ".yaml")
    name = row["name"]
    cfg = layout((ROOT / config).read_text(), src.stem, start, start+4*len(entries))
    text = focus.insert((ROOT / src).read_text(), name, draft.read_text())
    out = batch.dir / "checks" / world.head[:12] / label
    out.mkdir(parents=True, exist_ok=True)
    # One directory per attempt. A previous exact patch cannot be mistaken
    # for the result of a new failing attempt.
    result = Path(tempfile.mkdtemp(dir=out))
    print(f"{label}  {describe(tables)}  Log in {result}")
    expected, origin, image = focus.reference(world.cache, row, world.report["trial_images"])
    with tempfile.TemporaryDirectory(prefix="mml-switch-") as d:
        root = Path(d)
        cli.snapshot(root, world.head)
        for path, updated in ((src, text), (config, cfg)):
            (root / path).write_text(updated)
        (root / "logs").mkdir()
        (root / "build").mkdir()
        sym = "build/generated.rock_neo.syms.txt"
        shutil.copyfile(world.cache / sym, root / sym)
        env = dict(os.environ, PATH=str(PYTHON.parent)+os.pathsep+os.environ["PATH"])
        with (result / "build.log").open("w") as log:
            proc = subprocess.run(
                [PYTHON, "-B", "tools/verify/switches.py", ar, part, config, src, name],
                env=env, cwd=root, stdout=log, stderr=subprocess.STDOUT,
            )
        if proc.returncode:
            print("Build failed. Inspect build.log for compiler or layout errors.")
            return 1
        raw = (root / focus.image(focus.module(row))).read_bytes()
        obj = root / ("build/" + str(src) + ".o")
        listing = subprocess.check_output(["mipsel-elf-objdump", "-t", obj], text=True)
        sizes = re.findall(r"\bF\s+\.text\s+([\da-fA-F]+)\s+"+re.escape(name)+r"$", listing, re.M)
        if len(sizes) != 1:
            raise ValueError("Expected one function symbol in the rebuilt object.")
        linked = (root / "build" / (focus.module(row)+".map")).read_text()
        matches = re.findall(r"^\s+(0x[\da-fA-F]+)\s+"+re.escape(name)+r"$", linked, re.M)
        if len(matches) != 1:
            raise ValueError("Could not establish the linked address from the map.")
        addr = int(matches[0], 16)
        rc = focus.compare_trial(root, row, expected, origin, image, addr, int(sizes[0], 16), raw)
        if rc:
            return rc
        # verify still has to block assembly fallback and check every archive
        with (result / "exact.diff").open("w") as stream:
            for path in (src, config):
                stream.writelines(difflib.unified_diff(
                    (ROOT/path).read_text().splitlines(True), (root/path).read_text().splitlines(True),
                    "a/"+str(path), "b/"+str(path)))
    print("Scratch stage matched. Review exact.diff and run staged verification before committing.")
    return 0


if __name__ == "__main__":
    import sys
    sys.path.insert(0, str(Path("tools").resolve()))
    import worker
    from build_flags import flags
    import buildoverlay as overlay

    if not Path(".audit-scratch").is_file() or Path(".git").exists():
        raise SystemExit("Needs a disposable build tree.")
    archive, chunk, yaml, source, function = sys.argv[1:]
    worker.split(Path(yaml))
    pp = subprocess.check_output(["cpp", *flags("CPP_FLAGS", True), source])
    cc = subprocess.check_output(["bin/cc1-27", *flags("CC_FLAGS", True)], input=pp)
    focus.require_c_body(cc, function)
    overlay.build_chunk(archive, chunk)
    overlay.binarize_chunk(archive, chunk)

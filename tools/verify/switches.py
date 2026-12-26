"""Recover bounded PS1 switch tables from the verified image for m2c.

Also the command that gives stage C files the jump tables of their functions
(`./mml switches --own`). The layout itself is in stage_rodata.py.
"""

import csv
import re
import struct
from collections import Counter, defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import focus
import stage_rodata
import workqueue
from toolchain import ROOT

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
    text = stage_rodata.strip(path.read_text())
    code, origin, image = focus.reference(world.cache, row, world.report["trial_images"])
    tables = decode(text, int(row["vram"], 16), code, origin, image)
    extra = ["", ".section .rodata"]
    for symbol, (_, entries) in tables.items():
        extra.append("glabel " + symbol)
        extra.extend("    .word " + name for name in entries)
    return text + "\n".join(extra) + "\n", tables


def own(args, world):
    """Give C files the jump tables of their functions. Changes tracked files."""
    import cli

    if cli.dirty():
        raise ValueError("Use a clean checkout. This changes configuration and source files.")
    programs = defaultdict(list)
    for row in world.all:
        if args.archive and row["archive"].lower() != args.archive.lower():
            continue
        if row["realm"] == "stage":
            programs[Path(row["source"]).parts[1:3]].append(row)
        elif row["archive"] == "rock_neo":
            # the main program: its own functions and the library's share one read-only data area
            programs[("rock_neo", "")].append(row)
    changed = failed = 0
    for (archive, chunk), rows in sorted(programs.items()):
        rows.sort(key=lambda r: int(r["vram"], 16))
        sources = sorted({r["source"] for r in rows if r["source"].endswith(".c")})
        if not sources:
            continue
        texts = [f.read_text() for f in (world.cache / "asm" / archive / chunk).rglob("*.s")]
        texts += [(ROOT / source).read_text() for source in sources]
        named = {int(x, 16) for t in texts for x in re.findall(r"jtbl_([0-9A-Fa-f]{8})", t)}
        symbols = {int(x, 16) for t in texts for x in re.findall(r"\bD_(8[0-9A-Fa-f]{7})\b", t)}
        try:
            done = stage_rodata.migrate(ROOT, rows, named, symbols, main=archive == "rock_neo")
        except ValueError as error:
            failed += 1
            print(f"{archive}: left as it is. {error}")
            continue
        if done:
            changed += 1
            print(f"{archive}: {done}")
    print(f"Changed {changed} programs. {failed} could not be laid out.")
    if changed:
        print("Next: git add -A && ./mml verify --staged")
    return int(bool(failed))


def describe(tables):
    return " ".join(f"{name} [{pos:#x},{pos+len(labels)*4:#x})" for name, (pos, labels) in tables.items())


def scan(args, world, batch):
    import ladder

    if args.own:
        return own(args, world)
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

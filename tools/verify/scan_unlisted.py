#!/usr/bin/env python3
"""Look for machine code on the disc that the function list does not have.

The percentage is measured against a list of functions. This asks the other
question: is there code the list leaves out? It reads the original files in
disks/us and the rows of a verified run, and reports

  1. the main program outside its listed functions,
  2. every program chunk of every archive outside its listed functions,
  3. every other chunk of every archive,
  4. the boot program, which the project does not build.

Code is recognised by two words no data is likely to hold often: `jr ra`
and `addiu sp,sp,-N`. The sizes printed are estimates from where those words
sit, not a function list.

    tools/verify/scan_unlisted.py AUDIT.csv

AUDIT.csv is `audit.csv` of a verified run (`.mml/runs/COMMIT-*/audit.csv`).
"""

import collections
import csv
import hashlib
import json
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
DISC = ROOT / "disks/us"
JR_RA = 0x03E00008
MAIN_ORIGIN = 0x8000F800
STAGE_ORIGIN = 0x800FF800


def words(data):
    return struct.unpack(f"<{len(data) // 4}I", data[: len(data) // 4 * 4])


def returns(ws):
    """Indexes of `jr ra` words."""
    return [i for i, w in enumerate(ws) if w == JR_RA]


def prologues(ws):
    """Indexes of `addiu sp,sp,-N` words, N a multiple of 8."""
    return [i for i, w in enumerate(ws) if w >> 16 == 0x27BD and w & 0x8000 and w % 8 == 0]


def outside(data, origin, spans):
    """Offsets of code-like words that no listed function covers."""
    covered = bytearray(len(data))
    for vram, size in spans:
        covered[vram - origin : vram - origin + size] = b"\x01" * size
    ws = words(data)
    return [4 * i for i in sorted(returns(ws) + prologues(ws)) if not covered[4 * i]]


def extent(ws):
    """(functions, first byte, last byte) of the code in ws, by its returns."""
    r, p = returns(ws), prologues(ws)
    if not r:
        return 0, 0, 0
    return len(r), 4 * min(r + p), 4 * (r[-1] + 2)


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    spans = collections.defaultdict(list)
    listed = collections.Counter()
    for r in csv.DictReader(open(sys.argv[1])):
        spans[r["archive"]].append((int(r["vram"], 16), int(r["bytes"])))
        listed[r["realm"]] += int(r["bytes"])

    exe = (DISC / "ROCK_NEO.EXE").read_bytes()
    hits = outside(exe, MAIN_ORIGIN, spans["rock_neo"])
    print(f"Main program: {len(hits)} code-like words outside listed functions.")
    print(f"  Listed there: {listed['engine']:,} bytes of game code, {listed['sdk']:,} bytes of library code.")

    found = {}
    stray = 0
    programs = 0
    for path in sorted((DISC / "CDDATA/DAT").glob("*.BIN")):
        name = path.stem
        data = path.read_bytes()
        build = json.loads((ROOT / f"config/overlay/splat.us.{name}/build.json").read_text())
        for part, off, _, length, _ in build["overlays"]:
            chunk = data[off : off + length + 0x800]
            if "progbin" in part.lower():
                programs += 1
                if outside(chunk, STAGE_ORIGIN, spans[name]):
                    body = chunk[0x800:]
                    n, lo, hi = extent(words(body))
                    key = hashlib.sha1(body).hexdigest()
                    twin = found.get(key)
                    found.setdefault(key, (name, n, hi - lo))
                    note = f", same bytes as {twin[0]}" if twin else ""
                    print(f"  {name}: about {n} functions, {hi - lo:,} bytes of code not on the list{note}")
            else:
                ws = words(chunk)
                if len(returns(ws)) >= 3 and len(prologues(ws)) >= 3:
                    stray += 1
                    print(f"  {name} {part}: looks like code and is not a program chunk")
    n = sum(v[1] for v in found.values())
    size = sum(v[2] for v in found.values())
    print(f"Archive programs: {programs} scanned. {len(found)} distinct programs hold code that is not on the list:")
    print(f"  about {n} functions, {size:,} bytes.")
    print(f"Other archive chunks that look like code: {stray}.")

    boot = sorted(DISC.glob("SLUS_*"))
    if boot:
        body = boot[0].read_bytes()[0x800:]
        n, lo, hi = extent(words(body))
        print(f"Boot program {boot[0].name}: about {n} functions. The project does not build it.")
    return 0


if __name__ == "__main__":
    sys.exit(main())

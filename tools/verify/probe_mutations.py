#!/usr/bin/env python3
"""Check that counted functions really are built from their C.

For a random sample of functions the last verified run counted as C, change
one constant inside the function in a scratch copy of its file and run
`./mml try` on it. Every one must stop matching. A function that still
matches after its C changed is not built from that C.

    tools/verify/probe_mutations.py AUDIT.csv [--count 40] [--seed 1]

AUDIT.csv is `audit.csv` of a verified run (`.mml/runs/COMMIT-*/audit.csv`).
Nothing tracked is changed. Exit status 1 if any sampled function still
matches.
"""

import argparse
import csv
import random
import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
CONSTANT = re.compile(r"(=\s*)(0x[0-9A-Fa-f]+|\d+)(\s*;)")


def body(text, name):
    """(start, end) of the braces of the definition of name, or None."""
    head = re.compile(
        r"(?m)^[A-Za-z_][^\n;{}=]*\b" + re.escape(name) + r"\s*\([^;{}]*\)\s*"
        r"(?:\n(?:[^\n;{}]*;[ \t]*\n)+)?\{"
    )
    m = head.search(text)
    if not m:
        return None
    depth, i = 0, m.end() - 1
    while i < len(text):
        c = text[i]
        if c == "{":
            depth += 1
        elif c == "}":
            depth -= 1
            if depth == 0:
                return m.end(), i
        i += 1
    return None


def mutate(text, name, pick):
    """The file with one constant in the function changed, or None."""
    span = body(text, name)
    if not span:
        return None
    found = list(CONSTANT.finditer(text, *span))
    if not found:
        return None
    m = found[pick % len(found)]
    value = int(m[2], 0)
    return text[: m.start(2)] + str(value + 3) + text[m.end(2) :]


def main():
    p = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    p.add_argument("audit")
    p.add_argument("--count", type=int, default=40)
    p.add_argument("--seed", type=int, default=1)
    args = p.parse_args()

    rows = [r for r in csv.DictReader(open(args.audit)) if r["form"] == "C"]
    rng = random.Random(args.seed)
    rng.shuffle(rows)
    engine = [r for r in rows if r["realm"] == "engine"]
    stage = [r for r in rows if r["realm"] == "stage"]
    want_engine = args.count // 4
    queue = engine[: want_engine * 6] + stage[: (args.count - want_engine) * 6]
    rng.shuffle(queue)

    tally = {"DIFFERENT": 0, "EXACT": 0}
    skipped = 0
    by_realm = {"engine": 0, "stage": 0}
    limit = {"engine": want_engine, "stage": args.count - want_engine}
    with tempfile.TemporaryDirectory() as tmp:
        for r in queue:
            if by_realm[r["realm"]] >= limit[r["realm"]]:
                continue
            source = ROOT / r["source"]
            changed = mutate(source.read_text(), r["name"], rng.randrange(1000))
            if changed is None:
                skipped += 1
                continue
            scratch = Path(tmp) / source.name
            scratch.write_text(changed)
            out = subprocess.run(
                [str(ROOT / "mml"), "try", r["name"], "--archive", r["archive"], "--file", str(scratch)],
                cwd=ROOT, capture_output=True, text=True,
            )  # fmt: skip
            text = out.stdout + out.stderr
            if "EXACT TRIAL" in text:
                verdict = "EXACT"
            elif re.search(r"(?m)^DIFFERENT", text):
                verdict = "DIFFERENT"
            else:
                skipped += 1  # the change did not compile: says nothing either way
                continue
            tally[verdict] += 1
            by_realm[r["realm"]] += 1
            print(f"{verdict:9s} {r['archive']:8s} {r['name']}")
            if sum(by_realm.values()) >= args.count:
                break
    print(
        f"{tally['DIFFERENT']} of {sum(tally.values())} sampled functions stopped matching when their C "
        f"changed ({by_realm['engine']} main program, {by_realm['stage']} stage). "
        f"{skipped} others skipped: no constant to change, or the change did not compile."
    )
    return 1 if tally["EXACT"] else 0


if __name__ == "__main__":
    sys.exit(main())

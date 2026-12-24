"""Compare fixed function ranges and refuse silent regressions or code reclassification."""

import csv
import gzip
import hashlib
from collections import Counter
from pathlib import Path as P


def need(test, why):
    if not test:
        raise SystemExit("FAIL " + str(why))


def sha(path):
    return hashlib.sha256(P(path).read_bytes()).hexdigest()


def readrows(p):
    opener = gzip.open if P(p).suffix == ".gz" else open
    with opener(p, "rt", newline="") as f:
        return list(csv.DictReader(f))


def loadpath(p):
    rows = readrows(p)
    m = {(r["archive"], r["vram"]): r for r in rows}
    need(len(m) == len(rows), "duplicate location")
    return m


def compare(base, candidate, blocked):
    a, b = map(loadpath, [base, candidate])
    need(a.keys() == b.keys(), "address set changed, reconcile boundaries first")
    guards = readrows(blocked)
    need(
        Counter((x["archive"], x["name"]) for x in guards)
        == Counter((x["archive"], x["name"]) for x in b.values() if x["form"] == "C"),
        "guarded and linked C occurrences differ",
    )
    gains = []
    need(bool(a), "empty baseline")
    for k, x in a.items():
        y = b[k]
        need(
            all(y[t] == x[t] for t in ("realm", "bytes", "sha256")),
            (k, "range, class or bytes changed"),
        )
        need(y["form"] in ("C", "asm", "stub"), (k, "unknown origin"))
        need(
            y["realm"] != "sdk" or y["form"] != "C" or x["form"] == "C",
            (k, "SDK outside the verified C scope"),
        )
        need(x["form"] != "C" or y["form"] == "C", (k, "C reverted to assembly"))
        if x["form"] != "C" and y["form"] == "C":
            gains.append(y)

    def distinct_stage(ledger):
        return {
            x["sha256"]: int(x["bytes"])
            for x in ledger.values()
            if x["realm"] == "stage" and x["form"] == "C"
        }

    before = distinct_stage(a)
    after = distinct_stage(b)
    new = set(after) - set(before)
    engine = [x for x in gains if x["realm"] == "engine"]
    return dict(
        verified_rows=len(b),
        guarded_occurrences=sum(x["form"] == "C" for x in b.values()),
        engine_additions=len(engine),
        engine_added_bytes=sum(int(x["bytes"]) for x in engine),
        stage_added_occurrences=sum(x["realm"] == "stage" for x in gains),
        stage_new_bodies=len(new),
        stage_new_bytes=sum(after[k] for k in new),
        baseline_sha256=sha(base),
        ledger_sha256=sha(candidate),
        added_locations=[(r["archive"], r["vram"], r["name"]) for r in gains],
    )


def coverage(path):
    rows = list(loadpath(path).values())
    engine = [r for r in rows if r["realm"] == "engine"]
    stage = [r for r in rows if r["realm"] == "stage"]
    distinct = {}
    for row in stage:
        if row["form"] == "C" or row["sha256"] not in distinct:
            distinct[row["sha256"]] = row
    unique = list(distinct.values())

    def measure(group):
        credit = [r for r in group if r["form"] == "C"]
        return {
            "functions": len(credit),
            "total_functions": len(group),
            "bytes": sum(int(r["bytes"]) for r in credit),
            "total_bytes": sum(int(r["bytes"]) for r in group),
        }

    return {
        k: measure(v)
        for k, v in [
            ("engine", engine),
            ("stage_occurrences", stage),
            ("unique_stages", unique),
            ("combined", engine + unique),
        ]
    }

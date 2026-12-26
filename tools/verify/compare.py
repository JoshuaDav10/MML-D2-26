"""Compare fixed function ranges and refuse silent regressions or code reclassification.

The list is baseline/july.csv.gz. baseline/amendments.csv holds the reviewed corrections to
it and baseline/by_hand.csv the rows the original authors wrote or tuned by hand. Both are
explained, entry by entry, in baseline/AMENDMENTS.md.
"""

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


HERE = P(__file__).resolve().parent
AMENDMENTS = HERE / "baseline/amendments.csv"
BY_HAND = HERE / "baseline/by_hand.csv"
FIELDS = ("realm", "archive", "vram", "name", "bytes", "form", "source", "sha256")


def key(row):
    return (row["archive"], row["vram"])


def span(rows):
    """(archive, first address, end) of rows that must lie end to end in one archive."""
    rows = sorted(rows, key=lambda r: int(r["vram"], 16))
    need(len({r["archive"] for r in rows}) == 1, ("more than one archive", key(rows[0])))
    at = int(rows[0]["vram"], 16)
    for r in rows:
        need(int(r["vram"], 16) == at, (key(r), "rows do not lie end to end"))
        at += int(r["bytes"])
    return rows[0]["archive"], int(rows[0]["vram"], 16), at


def amend(ledger, changes):
    """Apply the reviewed corrections to a ledger that was made before them.

    The function list is fixed, and baseline/amendments.csv is the only way a row of it can
    change. One correction is the rows that share an id. It either cuts one stretch of code
    another way, and then covers exactly the same addresses, or lists code that had been filed
    as data, and then touches no listed row. It can never remove verified C and never grants
    C: the rows it adds are assembly until a build proves otherwise. Their bytes are checked
    against the build like every other row. A ledger that already has a correction is left as
    it is.
    """
    ledger = dict(ledger)
    groups = {}
    for r in changes:
        need(r["change"] in ("remove", "add"), (r["id"], "unknown change"))
        groups.setdefault(r["id"], []).append(r)
    for ident, rows in groups.items():
        gone = [r for r in rows if r["change"] == "remove"]
        new = [r for r in rows if r["change"] == "add"]
        need(new, (ident, "adds nothing"))
        need(len({key(r) for r in new}) == len(new), (ident, "adds a row twice"))
        new_keys, gone_keys = set(map(key, new)), set(map(key, gone))

        def holds(r):
            x = ledger.get(key(r))
            return x is not None and all(x[t] == r[t] for t in ("realm", "bytes", "sha256"))

        if all(map(holds, new)) and not any(k in ledger for k in gone_keys - new_keys):
            continue
        need(
            all(k in ledger for k in gone_keys)
            and not any(k in ledger for k in new_keys - gone_keys),
            (ident, "is partly applied"),
        )
        for r in gone:
            x = ledger.pop(key(r))
            need(
                all(x[t] == r[t] for t in ("realm", "bytes", "sha256")),
                (ident, key(r), "is not the row being corrected"),
            )
            need(x["form"] != "C", (ident, key(r), "would remove verified C"))
        if gone:
            need(span(gone) == span(new), (ident, "does not cover the same addresses"))
        for r in new:
            need(r["form"] in ("asm", "stub", "data"), (ident, key(r), "cannot grant C"))
            need(r["realm"] in ("engine", "stage"), (ident, key(r), "outside the scope"))
            lo, hi = int(r["vram"], 16), int(r["vram"], 16) + int(r["bytes"])
            need(int(r["bytes"]) > 0 and int(r["bytes"]) % 4 == 0, (ident, key(r), "size"))
            for x in ledger.values():
                if x["archive"] == r["archive"]:
                    at = int(x["vram"], 16)
                    need(hi <= at or at + int(x["bytes"]) <= lo, (ident, key(r), "overlaps", key(x)))
            ledger[key(r)] = {t: r[t] for t in FIELDS}
    return ledger


def hand_rows(path=None):
    """Rows the original authors did not get from C: {(archive, address): row}."""
    path = BY_HAND if path is None else path
    rows = readrows(path) if P(path).is_file() else []
    out = {key(r): r for r in rows}
    need(len(out) == len(rows), "a location is listed twice as written by hand")
    return out


def compare(base, candidate, blocked, changes=(), by_hand=()):
    a, b = map(loadpath, [base, candidate])
    a = amend(a, changes)
    need(a.keys() == b.keys(), "address set changed, reconcile boundaries first")
    for k, r in dict(by_hand).items():
        need(k in b, (k, "listed as written by hand but not in the function list"))
        y = b[k]
        need(
            y["bytes"] == r["bytes"] and y["sha256"] == r["sha256"],
            (k, "listed as written by hand with other bytes"),
        )
        need(y["form"] != "C", (k, "listed as written by hand but built from C: unlist it"))
        need(r["kind"] in ("written", "tuned"), (k, "unknown kind"))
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


def coverage(path, by_hand=()):
    """What is C, out of the code that came from C.

    Rows listed as written by hand in the original are counted apart, under "by_hand", and
    are in neither side of the other figures.
    """
    by_hand = dict(by_hand)
    ledger = loadpath(path)
    rows = [r for k, r in ledger.items() if k not in by_hand]
    apart = [ledger[k] for k in by_hand if k in ledger]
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

    out = {
        k: measure(v)
        for k, v in [
            ("engine", engine),
            ("stage_occurrences", stage),
            ("unique_stages", unique),
            ("combined", engine + unique),
        ]
    }
    if by_hand:
        out["by_hand"] = {
            kind: {
                "functions": sum(by_hand[key(r)]["kind"] == kind for r in apart),
                "bytes": sum(int(r["bytes"]) for r in apart if by_hand[key(r)]["kind"] == kind),
            }
            for kind in ("written", "tuned")
        }
    return out

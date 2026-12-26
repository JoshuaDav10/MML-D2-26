"""Print the rows a correction to the fixed function list would need, for review.

    .venv/bin/python -B tools/verify/propose_amendment.py AUDIT.csv ID

AUDIT.csv is the audit.csv a build wrote: ./mml verify --staged leaves it in its run folder
under .mml/runs even when the list check then refuses the build. The rows that differ from
the list as corrected so far are printed in the form of baseline/amendments.csv, all under
ID. Nothing is written. Read them, split them into one id for each cause, append them to
amendments.csv, and write the reason and the evidence into baseline/AMENDMENTS.md. A row that
is new takes the form "asm" where it cuts listed code another way and "data" where the code
had been filed as data.
"""

import csv
import sys
from pathlib import Path

from compare import AMENDMENTS, FIELDS, amend, key, loadpath, readrows

HERE = Path(__file__).resolve().parent


def propose(audit, ident, changes):
    base = amend(loadpath(HERE / "baseline/july.csv.gz"), changes)
    built = loadpath(audit)
    same = {
        k
        for k in set(base) & set(built)
        if all(base[k][t] == built[k][t] for t in ("realm", "bytes", "sha256"))
    }
    gone = [base[k] for k in sorted(set(base) - same)]
    new = [built[k] for k in sorted(set(built) - same)]
    spans = [(r["archive"], int(r["vram"], 16), int(r["vram"], 16) + int(r["bytes"])) for r in gone]
    out = [dict(r, id=ident, change="remove") for r in gone]
    for r in new:
        lo, hi = int(r["vram"], 16), int(r["vram"], 16) + int(r["bytes"])
        cut = any(a == r["archive"] and lo < e and s < hi for a, s, e in spans)
        out.append(dict(r, id=ident, change="add", form="asm" if cut else "data"))
    return out


def main():
    audit, ident = sys.argv[1:3]
    changes = readrows(AMENDMENTS) if AMENDMENTS.is_file() else []
    writer = csv.DictWriter(sys.stdout, ["id", "change", *FIELDS], lineterminator="\n")
    if not changes:
        writer.writeheader()
    writer.writerows(propose(audit, ident, changes))


if __name__ == "__main__":
    main()

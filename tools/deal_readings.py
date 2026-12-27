#!/usr/bin/env python3
"""Cut a lane's reading list into packets for workers, one object's code kept together.

    ./mml polish kinds                                       # writes .mml/kinds/families.csv
    ./mml polish copies --lane claude --list readings.csv    # the lane's reading list
    python3 tools/deal_readings.py readings.csv .mml/kinds/families.csv OUT [--lines 1500] [--only ST00,ST01]

Writes OUT/packet-001.csv ... (file, function, copies, lines, family, how) and OUT/index.csv
(packet, programs, readings, lines, families). A packet is what one worker reads: the
functions of one program, by object (an actor kind, a scene, the townsperson code), up to
about --lines lines. An object larger than that is one packet of its own. A function no table
or call reaches is put with the object of the function before it, marked "near".

Run both commands above again after names are applied: the lists hold function names.
"""
import argparse
import collections
import csv
from pathlib import Path


def deal(readings, families, lines):
    """[[reading]]: readings grouped by program and object, cut at about `lines` lines."""
    family = {(r["archive"], r["function"]): r for r in families}
    by_object = collections.OrderedDict()
    for r in readings:
        archive = r["file"].split("/")[1]
        found = family.get((archive, r["function"]), {})
        name = found.get("family") or "unreached"
        if name == "unreached" and found.get("near"):
            name, how = found["near"], "near: no table or call reaches it"
        else:
            how = found.get("how", "")
        by_object.setdefault((archive, name), []).append(dict(r, family=name, how=how))
    packets, now, size = [], [], 0
    for (archive, _), rows in sorted(by_object.items(), key=lambda item: item[0]):
        weight = sum(int(r["lines"]) for r in rows)
        if now and (size + weight > lines or now[0]["file"].split("/")[1] != archive):
            packets.append(now)
            now, size = [], 0
        now, size = now + rows, size + weight
    return packets + ([now] if now else [])


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("readings")
    p.add_argument("families")
    p.add_argument("out", type=Path)
    p.add_argument("--lines", type=int, default=1500)
    p.add_argument("--only", help="only these programs, comma separated")
    args = p.parse_args()
    only = set(args.only.split(",")) if args.only else None
    readings = [r for r in csv.DictReader(open(args.readings))
                if not only or r["file"].split("/")[1] in only]
    packets = deal(readings, list(csv.DictReader(open(args.families))), args.lines)
    args.out.mkdir(parents=True, exist_ok=True)
    fields = ["file", "function", "copies", "lines", "family", "how"]
    with open(args.out / "index.csv", "w", newline="") as index:
        listing = csv.writer(index, lineterminator="\n")
        listing.writerow(["packet", "programs", "readings", "lines", "families"])
        for number, rows in enumerate(packets, 1):
            name = f"packet-{number:03}.csv"
            with open(args.out / name, "w", newline="") as stream:
                out = csv.DictWriter(stream, fieldnames=fields, lineterminator="\n")
                out.writeheader()
                out.writerows(rows)
            listing.writerow([name, " ".join(sorted({r["file"].split("/")[1] for r in rows})), len(rows),
                              sum(int(r["lines"]) for r in rows), "; ".join(dict.fromkeys(r["family"] for r in rows))])
    print(f"{len(readings):,} readings in {len(packets)} packets, written to {args.out}")


if __name__ == "__main__":
    main()

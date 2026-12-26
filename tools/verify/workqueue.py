"""Sort every unmatched function into a work tier. Writes .mml/queue.csv only.

Tiers say who should try a function first. They are work-order hints. Only a
linked trial shows that a draft works in its destination file.

  standard   one leader per instruction shape, short enough for a routine draft
  reuse      same instruction shape as a leader, so the leader's draft is
             copied to it by ./mml submit. Nobody writes these by hand.
  hard       geometry instructions, long or tangled flow, and a computed jump
             with no similar verified C to start from
  map-first  still inside an assembly block. Split the file into functions first.
"""

import collections
import csv
import functools
import hashlib
import struct
from pathlib import Path

import compare
import focus
import origins
import stage_map
from toolchain import ROOT, STATE

QUEUE = STATE / "queue.csv"
COLUMNS = [
    "Tier", "Target", "Bytes", "Family", "Leader", "Unlocks", "Leverage",
    "Machine miss", "Similar C", "Reason", "Instructions", "Branches", "Backward edges",
    "Indirect calls", "Computed jumps", "Geometry ops", "Direct calls",
    "Copies", "Locations", "Source", "SHA256", "Commit",
]  # fmt: skip
ORDER = {"standard": 0, "reuse": 1, "hard": 2, "map-first": 3}


@functools.lru_cache(None)
def image(archive, part):
    if archive == "rock_neo":
        return (ROOT / "disks/us/ROCK_NEO.EXE").read_bytes(), origins.MAIN
    return stage_map.program(archive, part), origins.origin(archive)


def label(row):
    return row["archive"] + "/" + row["name"]


def instructions(row):
    part = Path(row["source"]).parts[2] if row["realm"] == "stage" else ""
    data, base = image(row["archive"], part)
    start = int(row["vram"], 16) - base
    size = int(row["bytes"])
    raw = data[start : start + size]
    if len(raw) != size or hashlib.sha256(raw).hexdigest() != row["sha256"]:
        raise ValueError("Unexpected input at " + label(row))
    return struct.unpack(f"<{size // 4}I", raw)


def shape(words):
    """Keep registers, branch offsets, stack layout and register-only operations.

    Drops call targets, data addresses and constants. Two functions with one
    shape are the same code with different numbers, never proof of same meaning.
    """
    for w in words:
        op = w >> 26
        if op in (2, 3):
            yield w & 0xFC000000
        elif op in (0, 1, 4, 5, 6, 7, 16, 18) or (w >> 21) & 31 == 29:
            yield w
        else:
            yield w & 0xFFFF0000


def operations(words):
    """Operation of each instruction without registers. Used to rank likeness."""
    for w in words:
        op = w >> 26
        yield (op, w & 63) if op == 0 else (op, (w >> 16) & 31) if op == 1 else (op, 0)


def features(words, address):
    branches = back = indirect = switches = gte = calls = 0
    for i, w in enumerate(words):
        op, rs, fn = w >> 26, (w >> 21) & 31, w & 63
        if op in (1, 4, 5, 6, 7):
            branches += 1
            back += bool(w & 0x8000)
        if op == 2:
            pc = address + 4 * i
            to = ((pc + 4) & 0xF0000000) | ((w & 0x03FFFFFF) << 2)
            back += address <= to <= pc
        switches += op == 0 and fn == 8 and rs != 31
        indirect += op == 0 and fn == 9
        gte += op in (18, 50, 58)
        calls += op == 3
    return len(words), branches, back, indirect, switches, gte, calls


def route(stats, failed, reference):
    n, branches, back, indirect, jumps, gte, _ = stats
    reasons = []
    if failed:
        reasons.append("previous miss")
    if jumps:
        reasons.append("computed jump")
    if gte:
        reasons.append("PS1 geometry instructions")
    if n >= 250:
        reasons.append("250+ instructions")
    if branches >= 16 or back >= 4:
        reasons.append("many paths")
    if n >= 80 and indirect and (back or branches >= 6):
        reasons.append("indirect call with complex flow")
    # A switch needs no layout work any more (stage_rodata.py). It is only hard
    # when there is nothing similar to start from.
    if failed or gte or (reasons and not reference):
        return "hard", ", ".join(reasons)
    if reference:
        return "standard", "similar verified C"
    if n <= 32 and branches <= 2 and not back and not indirect:
        return "standard", (
            "short with few branches" if branches else "short and straight-line"
        )
    return "standard", "try up to two drafts"


def deferred():
    """Functions a worker gave up on. They go to the hard tier next time."""
    out = set()
    for path in [STATE / "pilot/attempts.csv", *STATE.glob("batches/*/deferred.csv")]:
        if path.is_file():
            with path.open() as f:
                for r in csv.DictReader(f):
                    if "label" in r:
                        out.add(tuple(r["label"].split("/")))
                    elif r.get("status") == "deferred":
                        out.add((r["archive"], r["function"]))
    return out


def machine_misses():
    """How far the last machine translation of each function was from exact.

    A count of differing instructions, or "error" when it did not compile.
    Blank means it was never tried or could not be translated at all.
    """
    out = {}
    for path in sorted(STATE.glob("batches/*/attempts.csv"), key=lambda p: p.stat().st_mtime):
        with path.open() as f:
            for r in csv.DictReader(f):
                if r["how"].startswith("auto"):
                    out[r["label"]] = r["differing"] or r["status"].lower()
    return out


def build(rows, head, misses=frozenset(), machine=None, hand=None):
    hand = compare.hand_rows() if hand is None else hand
    rows = [
        r
        for r in rows
        if r["realm"] in ("engine", "stage") and (r["archive"], r["vram"]) not in hand
    ]
    solved = {r["sha256"] for r in rows if r["realm"] == "stage" and r["form"] == "C"}
    references, copies = {}, collections.defaultdict(list)
    for r in rows:
        if r["form"] == "C":
            references.setdefault(tuple(shape(instructions(r))), label(r))
        elif r["realm"] == "engine":
            copies[r["vram"]].append(r)
        elif r["sha256"] not in solved:
            copies[r["sha256"]].append(r)
    families = collections.defaultdict(list)
    for members in copies.values():
        members.sort(key=lambda r: (r["form"] != "stub", label(r)))
        r = members[0]
        words = instructions(r)
        stats = features(words, int(r["vram"], 16))
        failed = any((m["archive"], m["name"]) in misses for m in members)
        families[tuple(shape(words))].append((r, members, stats, failed))
    tasks = []
    for key, group in families.items():
        ref = references.get(key, "")
        group.sort(key=lambda t: (t[0]["form"] != "stub", not t[3], label(t[0])))
        lead = group[0][0]
        unlocks = sum(int(t[0]["bytes"]) for t in group if t[0]["form"] == "stub")
        for i, (r, members, stats, failed) in enumerate(group):
            if r["form"] != "stub":
                tier, why = "map-first", "assembly block"
            elif i and not failed:
                tier, why = "reuse", "wait for one verified example"
            else:
                tier, why = route(stats, failed, ref)
            tasks.append(
                dict(
                    zip(
                        COLUMNS,
                        [
                            tier, label(r), int(r["bytes"]), len(group), label(lead),
                            unlocks, round(unlocks / stats[0], 1),
                            (machine or {}).get(label(r), ""), ref, why, *stats,
                            len(members), " ".join(label(m) for m in members),
                            r["source"], r["sha256"], head[:12],
                        ],  # fmt: skip
                    )
                )
            )
    tasks.sort(key=lambda t: (ORDER[t["Tier"]], -t["Leverage"], t["Target"]))
    return tasks


def load(head):
    """The queue for this commit, or an error telling how to make it."""
    if not QUEUE.is_file():
        raise ValueError("No work queue yet. Run ./mml queue.")
    with QUEUE.open() as f:
        tasks = list(csv.DictReader(f))
    if tasks and tasks[0]["Commit"] != head[:12]:
        raise ValueError("The work queue is from another commit. Run ./mml queue.")
    return tasks


def main(args, git):
    head, report, _, rows = focus.verified_inputs(git)
    focus.check_trial_inputs(git, head, report)
    tasks = build(rows, head, deferred(), machine_misses())
    QUEUE.parent.mkdir(exist_ok=True)
    with QUEUE.open("w", newline="") as f:
        out = csv.DictWriter(f, COLUMNS)
        out.writeheader()
        out.writerows(tasks)
    print(f"{head[:12]}  {len(tasks)} distinct functions remain. Wrote {QUEUE}")
    for tier in ORDER:
        batch = [t for t in tasks if t["Tier"] == tier]
        size = sum(t["Bytes"] for t in batch)
        print(f"  {tier:<10} {len(batch):>5} functions  {size:>9,} bytes")
    print("Leverage is bytes unlocked across the family per instruction to write.")
    if args.deal:
        avoid = set().union(*(changed_files(name) for name in args.avoid)) if args.avoid else set()
        deal(tasks, args.deal, args.each, {label(r): r["source"] for r in rows}, avoid)
    return 0


def changed_files(batch):
    """Source files an open batch holds its own copy of."""
    folder = STATE / "batches" / batch / "files"
    if not folder.is_dir():
        raise ValueError(f"No batch named {batch}.")
    return {str(p.relative_to(folder)) for p in folder.rglob("*.c")}


def keep_clear(tasks, wanted, source_of, avoid):
    """The wanted tasks whose whole family stays out of the files to avoid.

    An exact draft is copied to every look-alike, so one look-alike in a file
    another batch changed is enough to make the two batches collide at merge.
    """
    family = collections.defaultdict(list)
    for t in tasks:
        family[t["Leader"]] += t["Locations"].split()
    return [t for t in wanted if not any(source_of.get(x) in avoid for x in family[t["Leader"]])]


def deal(tasks, workers, each, source_of=None, avoid=()):
    """Split the top of the standard tier into equal, comparable slices."""
    top = [t for t in tasks if t["Tier"] == "standard" and t["Source"].endswith(".c")]
    top = [t for t in top if not t["Target"].startswith("rock_neo/")]
    if avoid:
        clear = keep_clear(tasks, top, source_of or {}, avoid)
        print(f"  Held back {len(top) - len(clear)} targets with a look-alike in a file to avoid.")
        top = clear
    top = top[: workers * each]
    folder = STATE / "slices"
    folder.mkdir(exist_ok=True)
    for i in range(workers):
        mine = top[i::workers]
        path = folder / f"slice{i + 1}.txt"
        with path.open("w") as f:
            f.write("# function archive bytes look-alike-bytes machine-miss\n")
            for t in mine:
                archive, name = t["Target"].split("/")
                f.write(
                    f"{name} {archive} {t['Bytes']} {t['Unlocks']} "
                    f"{t['Machine miss'] or '-'}\n"
                )
        size = sum(int(t["Unlocks"]) for t in mine)
        print(f"  {path}: {len(mine)} targets, {size:,} bytes with look-alikes")


def register(sub):
    q = sub.add_parser("queue", help="sort unmatched functions into work tiers")
    q.add_argument("--deal", type=int, default=0, help="write this many worker slices")
    q.add_argument("--each", type=int, default=40, help="targets per slice")
    q.add_argument("--avoid", action="append", default=[], metavar="BATCH",
                   help="with --deal: leave out targets with a look-alike in a file this open batch changed")  # fmt: skip

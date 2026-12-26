"""Small, scored search around one near miss. All proposals stay private."""

import heapq
from functools import lru_cache
import re
import subprocess
import tempfile
from pathlib import Path

import focus
import workqueue

NUM = r"(?:0[xX][\da-fA-F]+|[0-9]+)"
DECL = re.compile(r"(?:[su](?:8|16|32)|int|short|char|float)\s+([a-zA-Z_]\w*)\s*;")
MEMBER = re.compile(r"(\w+)(?:->(\w+)|\[("+NUM+r")\])")
FIELD = re.compile(r"M2C_FIELD\(\s*(\w+),\s*[us](8|16|32)\s*\*,\s*("+NUM+r")\s*\)")


def simple(line):
    """Only scalar declarations and literal stores. Never move calls or loads."""
    s = line.strip()
    if m := DECL.fullmatch(s):
        return "declaration", "", m[1], 1
    m = re.fullmatch(r"(.+?)\s*=\s*-?"+NUM+r"[uUlL]*;", s)
    if not m:
        return None
    lhs = m[1]
    if f := FIELD.fullmatch(lhs):
        return "offset", f[1], int(f[3], 0), int(f[2]) // 8
    if f := MEMBER.fullmatch(lhs):
        if f[2]:
            return "member", f[1], f[2], 1
        return "index", f[1], int(f[3], 0), 1
    return None


def disjoint(a, b):
    if not a or not b or a[:2] != b[:2]:
        return False
    if a[0] == "offset":
        return a[2]+a[3] <= b[2] or b[2]+b[3] <= a[2]
    return a[2] != b[2]


@lru_cache(maxsize=1)
def engine_pairs():
    """Recover simple two-integer call signatures from engine definitions."""
    signatures = set()
    for source in (focus.ROOT / "src/rock_neo").glob("*.c"):
        signatures.update(re.findall(
            r"(?m)^void (func_800[0-9A-F]{5})\(s32 \w+, s32 \w+\)\s*\{",
            source.read_text(),
        ))
    return signatures


def forwarded(draft, name):
    # The first call can pass the incoming pointer unchanged in a0.
    # m2c sometimes sees only a1 being set and guesses a single argument.
    m = re.search(
        r"(?m)^void "+re.escape(name)+r"\(\w+ \*(\w+)\) \{\s*"
        r"(func_800[0-9A-F]{5})\((0|0x[\da-fA-F]+|[1-9]\d*)\);", draft)
    if not m or m[2] not in engine_pairs():
        return
    decl = f"M2C_UNK {m[2]}(M2C_UNK);"
    if decl in draft and draft.count(m[2]+"(") == 2:
        call = f"{m[2]}((s32){m[1]}, {m[3]});"
        updated = draft[:m.start(2)] + call + draft[m.end():]
        yield updated.replace(decl, f"void {m[2]}(s32, s32);")


def neighbors(draft, name):
    """Move one line within a short homogeneous run inside the named function."""
    yield from forwarded(draft, name)
    match = re.search(r"\b"+re.escape(name)+r"\s*\([^;{}]*\)\s*\{", draft)
    if not match:
        return
    start = draft.count("\n", 0, match.end()) + 1
    lines = draft.splitlines(keepends=True)
    end = next((i for i in range(start, len(lines)) if lines[i].startswith("}")), len(lines))
    kinds = [simple(s) for s in lines[:end]]
    # Nearby swaps first. Stop at a dependency or any unrecognized line.
    for distance in range(1, 5):
        for i in range(start, end-distance):
            j = i+distance
            for src, dst in ((i,j), (j,i)) if distance > 1 else ((i,j),):
                if all(disjoint(kinds[src], kinds[k]) for k in range(i,j+1) if k != src):
                    copy = lines[:]
                    copy.insert(dst, copy.pop(src))
                    yield "".join(copy)


def score(expected, base, origin, image, linked):
    """Zero only when the address, size and complete module agree."""
    addr, size, raw = linked
    if (addr, size, raw) == (base, len(expected), image):
        return (0, 0, 0)
    if addr != base or not 0 <= addr-origin <= len(raw)-size:
        raise ValueError("Function moved. Check earlier drafts and layout.")
    actual = raw[addr-origin:addr-origin+size]
    bad = [i for i in range(0, max(size, len(expected)), 4)
           if actual[i:i+4] != expected[i:i+4]]
    if not bad:
        raise ValueError("Function matches but the rest of the module differs.")
    return len(bad), abs(size-len(expected)), -bad[0]


def search(original, name, evaluate, budget):
    """Visit best-scoring draft first, with a hard cap including the baseline."""
    first = evaluate(original)
    best = (first, original)
    seen = {original}
    frontier = [(first, 0, original)]
    while frontier and len(seen) < budget and best[0][0]:
        _, _, current = heapq.heappop(frontier)
        for candidate in neighbors(current, name):
            if candidate in seen:
                continue
            seen.add(candidate)
            try:
                value = evaluate(candidate)
            except (ValueError, subprocess.CalledProcessError):
                value = None
            if value is not None and value <= best[0]:
                heapq.heappush(frontier, (value, len(seen), candidate))
                if value < best[0]:
                    best = value, candidate
            if len(seen) >= budget or not best[0][0]:
                break
    return first, best[0], best[1], len(seen)


def run(args, world, batch):
    import ladder

    row = world.row(args.function, args.archive)
    label = workqueue.label(row)
    if row["form"] != "stub" or label not in world.task:
        raise ValueError("Expected a queued stub.")
    if int(world.task[label]["Computed jumps"]):
        raise ValueError("Use switches --check for switch layouts.")
    if label in batch.recorded():
        raise ValueError("Already matched in this batch.")
    text = batch.text(row["source"])
    expected, origin, raw = focus.reference(world.cache, row, world.report["trial_images"])
    name = row["name"]

    def evaluate(draft):
        candidate = ladder.drop_known_types(draft, text)
        source = focus.insert(text, name, ladder.wrap(candidate))
        with tempfile.TemporaryDirectory(prefix="mml-refine-") as d:
            linked = focus.compile_one(Path(d), world.cache, row, source)
        return score(expected, int(row["vram"], 16), origin, raw, linked)

    seed = args.draft.read_text() if args.draft else ladder.machine_draft(world, batch, label)
    if not seed:
        raise ValueError("No machine draft. Supply --draft with your best attempt.")
    first, best, draft, count = search(seed, name, evaluate, args.budget)
    if best[0]:
        draft = draft.replace(ladder.MACHINE, "/* Machine draft. Still unmatched. */")
    dest = batch.dir / "refined" / world.head[:12] / label
    dest.mkdir(parents=True, exist_ok=True)
    path = Path(tempfile.mkdtemp(dir=dest)) / "best.c"
    path.write_text(draft)
    print(f"{label}  {count} trials. Differing instructions {first[0]} -> {best[0]}. {path}")
    if best[0]:
        return 1
    if not args.submit:
        print("Exact linked trial. Review, then submit the saved draft.")
        return 0
    # Recheck under the normal recording rules, including concurrent edits.
    status, notes = ladder.submit(world, batch, label, draft, "refine", spread=not args.no_copy)
    print(status, *notes[:3], sep="\n")
    return int(status not in ("EXACT", "RECORDED"))

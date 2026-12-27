"""One reading for every copy of a stage function.

    ./mml polish copies [--lane NAME] [--list OUT.csv]    how many readings the stage code needs
    ./mml polish take FILE --draft COPY [--only A,B]      take a worker's functions from a copy
    ./mml polish carry [--dry] [--lane NAME]              give every copy the edit one copy got

The stage, weapon and support programs hold 10,321 functions, and most of them are the same
C in several programs, compiled at other addresses. Two functions are copies when their C is
the same once every name of the program itself is replaced by its rank of appearance: a name
that ends in an address of a stage, weapon or support program (func_80101234, D_8010BE8C,
Actor_80104B40), and a name the program's symbol list gives one of its own functions or data
(Actor03_main). So a group of copies stays a group when its members are given names. A name
of the main program is the same in every program and is compared as it stands. One of the
copies is read; carry writes the reader's comment and names into the others, with each copy's
own names put back.

A unit is one function with the comment right above it. take and carry move whole units and
nothing else, so two workers can edit copies of one file as long as they read different
functions. Both check the bytes of every file they write and leave out a unit that changes
them. Neither touches a copy that was edited on its own: carry reports it instead.

The group of a function is fixed by the text of the last verified commit. Its reader is the
lane that owns the file of its first copy, in the order of archive and address. A lane
carries into its own files (--lane); the lead carries into all of them after a merge.
"""

import collections
import csv
import re
import subprocess as sp
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import polish
from toolchain import ROOT

# A name that ends in an address: a function, a datum, or a local type named after its function.
ADDRESSED = re.compile(r"[A-Za-z][A-Za-z0-9_]*_[0-9A-Fa-f]{8}")
WORD = re.compile(r"\b[A-Za-z_]\w*\b")
SYMBOL = re.compile(r"(?m)^\s*(\w+)\s*=\s*0x([0-9A-Fa-f]{8})\s*;")
# An address below this is the main program's and means the same in every program.
MAIN_END = 0x800D8800


def addressed(word):
    """Whether a word ends in an address of a stage, weapon or support program."""
    return bool(ADDRESSED.fullmatch(word)) and int(word[-8:], 16) >= MAIN_END


def own_names(text_of, root=ROOT):
    """archive -> the names its symbol list gives the program's own functions and data.

    text_of reads a file of the repository by its path, at whatever commit the caller compares."""
    memo = {}

    def of(archive):
        if archive not in memo:
            found = set()
            for path in sorted((root / "config/overlay" / f"splat.us.{archive}").glob("syms.us.*.txt")):
                if "progbin" not in path.name.lower():
                    continue
                try:
                    text = text_of(path.relative_to(root).as_posix())
                except (sp.CalledProcessError, OSError):
                    continue
                found |= {name for name, at in SYMBOL.findall(text) if int(at, 16) >= MAIN_END}
            memo[archive] = frozenset(found)
        return memo[archive]

    return of


def skeleton(name, text, local=frozenset()):
    """The text with the program's own names replaced by rank, and those names in order.

    The function's own name is rank 0. local is what own_names gives for its program."""
    order = {name: "@0@"}

    def swap(m):
        word = m[0]
        if word == name or word in local or addressed(word):
            return order.setdefault(word, f"@{len(order)}@")
        return word

    return WORD.sub(swap, text), list(order)


def unit_start(text, start):
    """Where the comment that ends right above a definition begins, or the definition itself.

    A comment with a blank line under it is not the function's: it stays where it is."""
    head = text[:start].rstrip()
    if text.count("\n", len(head), start) > 1:
        return start
    if head.endswith("*/"):
        begin = head.rfind("/*")
        return begin if begin >= 0 else start
    begin, end = len(head), len(head)
    while True:
        line = head.rfind("\n", 0, end) + 1
        if not head[line:end].lstrip().startswith("//"):
            break
        begin = line
        if line == 0:
            break
        end = line - 1
    return begin if begin < len(head) else start


def units(text, wanted=None):
    """Functions of a file: name to (start of its unit, start of its definition, end).

    wanted keeps only those names: a function that its prototype renames for the linker is
    found under both names, and only the linker's name is in the verified list."""
    return {name: (unit_start(text, s), s, e) for name, (s, e) in polish.definitions(text).items()
            if wanted is None or name in wanted}


def translate(text, names, target, local=frozenset(), there=frozenset()):
    """A reader's unit rewritten for a copy: the program's own names become the copy's, by rank.

    local and there are the own names of the reader's program and of the copy's. A name the
    reader added that ends in the function's own address (a local type) gets the copy's
    address. A name of the reader's program that the function does not use is kept if the
    copy's program has that name too. Returns the text and the names the copy has no
    counterpart for."""
    table = dict(zip(names, target))
    both = ADDRESSED.fullmatch(names[0]) and ADDRESSED.fullmatch(target[0])
    own, other = names[0][-8:].upper(), target[0][-8:]
    stray = set()

    def swap(m):
        word = m[0]
        if word in table:
            return table[word]
        if names == target:
            return word
        if addressed(word):
            if both and word[-8:].upper() == own:
                return word[:-8] + other
            stray.add(word)
        elif word in local and word not in there:
            stray.add(word)
        return word

    return WORD.sub(swap, text), sorted(stray)


def stage_rows(rows):
    return sorted((r for r in rows if r["realm"] == "stage" and r["form"] == "C"),
                  key=lambda r: (r["archive"], int(r["vram"], 16)))


def groups(rows, text_of, local_of=lambda archive: frozenset()):
    """Groups of copies. Each member is (row, skeleton names); the first is the one to read.

    local_of gives a program's own names (own_names of the same text)."""
    cache, found = {}, collections.defaultdict(list)
    for row in stage_rows(rows):
        source = row["source"]
        if source not in cache:
            text = text_of(source)
            cache[source] = text, units(text)
        text, spans = cache[source]
        if row["name"] not in spans:
            raise ValueError(f"{row['name']} is not in {source} at the last verified commit")
        _, start, end = spans[row["name"]]
        key, names = skeleton(row["name"], text[start:end], local_of(row["archive"]))
        found[key].append((row, names))
    return list(found.values())


def base_text(git, base):
    def read(source):
        return sp.run(["git", "-C", str(ROOT), "show", f"{base}:{source}"], stdout=sp.PIPE,
                      check=True).stdout.decode(errors="surrogateescape")
    return read


def copies(args, git):
    base, report, cache, rows = polish.inputs(git)
    owner = polish.read_lanes()
    read = base_text(git, base)
    found = groups(rows, read, own_names(read))
    texts = {}

    def lines(row):
        source = row["source"]
        if source not in texts:
            text = (ROOT / source).read_text(errors="surrogateescape")
            texts[source] = text, units(text)
        text, spans = texts[source]
        begin, _, end = spans.get(row["name"], (0, 0, 0))
        return text[begin:end].count("\n") + 1

    wanted = [g for g in found if not args.lane or owner.get(g[0][0]["source"]) == args.lane]
    places = sum(len(g) for g in wanted)
    print(f"{len(wanted):,} readings cover {places:,} functions in the stage, weapon and support "
          f"programs{' (lane ' + args.lane + ')' if args.lane else ''}.")
    print(f"{sum(len(g) == 1 for g in wanted):,} are in one place only; the largest group has "
          f"{max((len(g) for g in wanted), default=0)} copies.")
    if args.lane and not wanted:
        print("No stage file is dealt to this lane: see docs/readability/lanes.csv.")
    if args.list:
        with open(args.list, "w", newline="") as stream:
            out = csv.writer(stream, lineterminator="\n")
            out.writerow(["file", "function", "copies", "lines"])
            for g in wanted:
                out.writerow([g[0][0]["source"], g[0][0]["name"], len(g), lines(g[0][0])])
        print(f"The functions to read, one of each group: {args.list}")
    return 0


def checker(git):
    """A function that says whether a file's new text still builds to the verified bytes."""
    base, report, cache, rows = polish.inputs(git)
    if "trial_images" not in report or not cache.is_dir():
        raise ValueError("Run ./mml verify to prepare fast trials.")
    polish.focus.check_tools()
    if git("diff", "--name-only", "HEAD", "--", *polish.BUILD_INPUTS).split():
        raise ValueError("Build inputs changed. Run ./mml verify first.")
    first = {}
    for row in rows:
        if row["form"] == "C":
            first.setdefault(row["source"], row)

    def fails(source, text):
        try:
            return polish.check_one(cache, first[source], report["trial_images"], text)
        except (ValueError, sp.CalledProcessError) as e:
            return "does not build: " + str(e).splitlines()[0][:160]

    return fails


def put(text, edits, known=None):
    """The text with units replaced. edits: [(name, new unit)]; spans are read from text."""
    spans = units(text, known)
    for name, new in sorted(edits, key=lambda e: spans[e[0]][0], reverse=True):
        begin, _, end = spans[name]
        text = text[:begin] + new + text[end:]
    return text


def settle(text, edits, fails, known=None):
    """The edits that can go into a file without changing its bytes, found by halving."""
    if not edits:
        return []
    if not fails(put(text, edits, known)):
        return edits
    if len(edits) == 1:
        return []
    half = len(edits) // 2
    kept = settle(text, edits[:half], fails, known) + settle(text, edits[half:], fails, known)
    return kept if kept and not fails(put(text, kept, known)) else []


def write_all(plans, fails_for, known=None):
    """Write each file with the edits that keep its bytes. Returns {source: (kept, dropped)}."""
    def one(item):
        source, edits = item
        path = ROOT / source
        text = path.read_text(errors="surrogateescape")
        kept = settle(text, edits, lambda new: fails_for(source, new), known)
        if kept:
            path.write_text(put(text, kept, known), errors="surrogateescape")
        names = {n for n, _ in kept}
        return source, ([n for n, _ in kept], [n for n, _ in edits if n not in names])

    with ThreadPoolExecutor(max_workers=4) as pool:
        return dict(pool.map(one, sorted(plans.items())))


def take(args, git):
    if len(args.files) != 1 or not args.draft:
        raise ValueError("take needs one FILE and --draft COPY.")
    source = args.files[0]
    source = str(Path(source).resolve().relative_to(ROOT)) if Path(source).is_absolute() else source
    base, report, cache, rows = polish.inputs(git)
    known = {r["name"] for r in rows if r["source"] == source and r["form"] == "C"}
    if not known:
        raise ValueError(f"No verified C functions in {source}")
    before = base_text(git, args.since or "HEAD")(source)
    draft = Path(args.draft).read_text(errors="surrogateescape")
    old, new = units(before, known), units(draft, known)
    missing = sorted(set(old) - set(new))
    if missing:
        raise ValueError("The draft lost functions: " + ", ".join(missing[:6]))
    changed = [n for n in old if before[old[n][0]:old[n][2]] != draft[new[n][0]:new[n][2]]]
    only = [n for n in (args.only or "").split(",") if n]
    unknown = sorted(set(only) - set(old))
    if unknown:
        raise ValueError("Not functions of this file: " + ", ".join(unknown))
    wanted = [n for n in changed if not only or n in only]
    edits = [(n, draft[new[n][0]:new[n][2]]) for n in wanted]
    if not edits:
        print("Nothing to take: the draft changes none of these functions.")
        return 0
    kept, dropped = write_all({source: edits}, checker(git), known)[source]
    print(f"Took {len(kept)} functions into {source}; the file still builds to the verified bytes.")
    if dropped:
        print(f"LEFT OUT {len(dropped)} that change the bytes or do not build: " + ", ".join(dropped))
    rest = [n for n in changed if n not in wanted]
    if rest:
        print(f"Not asked for, left as they are: {len(rest)} other functions the draft changes.")
    if put(before, [(n, "") for n in old], known) != put(draft, [(n, "") for n in new], known):
        print("The draft also changes text outside its functions (types, declarations). Not taken.")
    return 1 if dropped else 0


def carry_plan(found, unit_before, unit_now, local_of=lambda archive: frozenset()):
    """What carry would write: {source: [(name, new unit)]}, and what it leaves alone.

    unit_before and unit_now give a function's unit at the last verified commit and now."""
    plans, twice, stray, sources = collections.defaultdict(list), [], [], 0
    for group in found:
        if len(group) == 1:
            continue
        state = []
        for row, names in group:
            now = unit_now(row)
            state.append((row, names, now, unit_before(row) != now))
        edited = [s for s in state if s[3]]
        if not edited:
            continue
        first = local_of(state[0][0]["archive"])
        results = {translate(text, names, state[0][1], local_of(row["archive"]), first)[0]
                   for row, names, text, _ in edited}
        if len(results) > 1:
            twice.append(", ".join(f"{r['archive']} {r['name']}" for r, _, _, _ in edited[:4]))
            continue
        sources += 1
        reader, names, text, _ = edited[0]
        for row, target, _, done in state:
            if done:
                continue
            new, missing = translate(text, names, target, local_of(reader["archive"]), local_of(row["archive"]))
            if missing:
                stray.append(f"{row['archive']} {row['name']}: no counterpart for {', '.join(missing[:3])}")
            else:
                plans[row["source"]].append((row["name"], new))
    return plans, twice, stray, sources


def carry(args, git):
    base, report, cache, rows = polish.inputs(git)
    read = base_text(git, base)
    local_of = own_names(read)
    found = groups(rows, read, local_of)
    sides = {}

    def unit(side, row):
        source = row["source"]
        if (side, source) not in sides:
            text = read(source) if side == "before" else (ROOT / source).read_text(errors="surrogateescape")
            sides[side, source] = text, units(text)
        text, spans = sides[side, source]
        if row["name"] not in spans:
            raise ValueError(f"{row['name']} is no longer in {source}. Carry before names are applied.")
        begin, _, end = spans[row["name"]]
        return text[begin:end]

    plans, twice, stray, sources = carry_plan(
        found, lambda row: unit("before", row), lambda row: unit("now", row), local_of)
    if args.lane:
        owner = polish.read_lanes()
        plans = {s: edits for s, edits in plans.items() if owner.get(s) == args.lane}
    total = sum(len(v) for v in plans.values())
    print(f"{sources:,} edited functions have copies; {total:,} copies in {len(plans)} files "
          f"{'would get' if args.dry else 'get'} the same edit.")
    for line in twice[:10]:
        print(f"READ TWICE, with different results, so left alone: {line}")
    for line in stray[:10]:
        print(f"NOT CARRIED  {line}")
    if len(twice) > 10 or len(stray) > 10:
        print(f"... {len(twice)} read twice and {len(stray)} not carried in all.")
    if args.dry or not plans:
        return 0
    done = write_all(plans, checker(git))
    kept = sum(len(k) for k, _ in done.values())
    print(f"Carried {kept:,} copies into {sum(bool(k) for k, _ in done.values())} files; "
          "every file written still builds to the verified bytes.")
    for source, (_, dropped) in sorted(done.items()):
        if dropped:
            print(f"LEFT OUT in {source}: {', '.join(dropped[:8])}{' ...' if len(dropped) > 8 else ''}")
    return 0

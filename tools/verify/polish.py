"""Readability work: measure it, deal it out, and check that an edit left the bytes alone.

    ./mml polish status [--lane NAME] [--worst N]
    ./mml polish check [FILE ...] [--draft COPY]
    ./mml polish lanes [--deal NAME,NAME ...]
    ./mml polish copies | take | carry

status  reads every C function the last verified build counted and says what a reader still
        has to fight in it: an address for a name, no comment, machine names for locals, fields
        reached by raw offset, data named by address. A function with none of these is "clear".
        The figures are a floor, not a judgment: a comment that says nothing passes. Review
        decides quality; this decides what has not been touched at all.

check   recompiles each C file given (default: the ones that differ from the last commit) and
        compares the whole linked program with the verified one. A readability edit must pass
        it unchanged. With --draft, COPY is compiled in place of the one FILE named, for a
        worker who may not edit the checkout. A changed header is a change to every file that
        includes it: check says so and tells you to run ./mml verify --staged.

copies, take, carry
        one reading for every copy of a stage function: see copies.py.

lanes   prints who owns which files (docs/readability/lanes.csv). --deal writes that file for
        the main program: its files in address order, cut into one run of neighbours for each
        lane, so each lane gets whole subsystems and the runs are near the same size.
        --deal-stages adds the stage, weapon and support programs, whole programs in name
        order, weighed by what each lane will have to read once copies are counted once.

docs/READABILITY.md has the standard and the way two workers share the work.
"""

import collections
import csv
import json
import re
import subprocess as sp
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import focus
from compare import readrows
from toolchain import ROOT, STATE

LANES = ROOT / "docs/readability/lanes.csv"
MACHINE = "Machine translation"
DEBTS = ("address name", "no comment", "machine locals", "raw offsets", "address data")

ADDRESS_NAME = re.compile(r"func_[0-9A-Fa-f]{8}")
LOCALS = re.compile(r"\b(?:temp|var|sp|phi|new_var|unused)_?[a-z]?\d\w*\b|\bM2C_UNK\b|\bM2C_ERROR\b")
OFFSETS = re.compile(
    r"\bM2C_FIELD\s*\(|\*\s*\(\s*(?:volatile\s+)?(?:unsigned\s+|signed\s+)?\w+\s*\*+\s*\)\s*\(\s*[^()]*\+\s*(?:0x[0-9A-Fa-f]+|\d+)\s*\)"
)
DATA = re.compile(r"\b[DW]_[0-9A-Fa-f]{8}\b")


DEFINITION = re.compile(
    r"(?m)^(?![ \t#/*}])[^;{}()\n]*\b(\w+)\s*\([^;{]*\)\s*(?:[^;{}()]+;\s*)*\{"
)
# A prototype that gives a function another name for the linker:
#     s32 func_80042044_value(PL_WORK *pl) __asm__("func_80042044");
LABELLED = re.compile(
    r'(?m)^(?![ \t#/*}])[^;{}()\n]*\b(\w+)\s*\([^;{]*\)\s*__asm__\s*\(\s*"(\w+)"\s*\)\s*;'
)


def definitions(text):
    """Every function defined in a file: name to where its definition starts and ends.

    A definition is a line that starts at the margin, a name, its parameters and a brace, with
    old-style parameter declarations allowed in between. A prototype ends in a semicolon and is
    never one. A function whose prototype gives it another name for the linker is listed under
    that name too, from the prototype on, so that a comment above the prototype counts."""
    found = {}
    for m in DEFINITION.finditer(text):
        depth, i = 0, m.end() - 1
        while i < len(text):
            depth += (text[i] == "{") - (text[i] == "}")
            i += 1
            if depth == 0:
                break
        # A file may define a function twice, in the two halves of an #if. Keep the last: by
        # this project's habit the compiled half comes second (#ifndef ... #else).
        found[m[1]] = (m.start(), i)
    for m in LABELLED.finditer(text):
        if m[1] in found and m[2] not in found:
            found[m[2]] = (min(m.start(), found[m[1]][0]), found[m[1]][1])
    return found


def comment_above(text, start):
    """The comment that ends right above a definition, without the machine translator's mark."""
    head = text[max(0, start - 6000) : start].rstrip()
    if head.endswith("*/"):
        found = head[max(head.rfind("/*"), 0) :]
    else:
        lines = []
        for line in reversed(head.split("\n")):
            if not line.lstrip().startswith("//"):
                break
            lines.append(line)
        found = "\n".join(reversed(lines))
    words = re.sub(r"[/*]", " ", found)
    return "" if MACHINE in words else " ".join(words.split())


def debts(text, name, spans=None):
    """What a reader still has to fight in one function. Empty when the function is clear."""
    span = (spans if spans is not None else definitions(text)).get(name)
    if span is None:
        return None
    body = text[span[0] : span[1]]
    found = []
    if ADDRESS_NAME.fullmatch(name):
        found.append(DEBTS[0])
    if len(comment_above(text, span[0])) < 12:
        found.append(DEBTS[1])
    if LOCALS.search(body):
        found.append(DEBTS[2])
    if OFFSETS.search(body):
        found.append(DEBTS[3])
    if DATA.search(body):
        found.append(DEBTS[4])
    return found


def ledger():
    latest = STATE / "latest.json"
    if not latest.is_file():
        raise ValueError("Run ./mml verify first.")
    report = json.loads(latest.read_text())
    return report, readrows(STATE / "runs" / report["run"] / "audit.csv")


def renames(rows):
    """{(archive, old name): new name} from the register, copies included.

    The list of functions carries the names of the last verification. A name
    applied since then is in the C under its new name, so look there too.
    """
    import names

    found = {(r["archive"], r["old"]): r["new"] for r in names.with_copies(names.load(), rows)}
    return follow(found)


def follow(found):
    """A corrected name is two rows (address to first name, first name to second): end at the last."""
    out = {}
    for (archive, old), new in found.items():
        seen = {old}
        while (archive, new) in found and new not in seen:
            seen.add(new)
            new = found[archive, new]
        out[archive, old] = new
    return out


def measure(rows, root=ROOT, renamed=None):
    """One record for each C function location: its file, its size and its debts."""
    out, texts = [], {}
    renamed = renames(rows) if renamed is None else renamed
    for row in rows:
        if row["form"] != "C":
            continue
        source = row["source"]
        if source not in texts:
            path = root / source
            text = path.read_text(errors="replace") if path.is_file() else ""
            texts[source] = text, definitions(text)
        text, spans = texts[source]
        name = row["name"]
        if name not in spans:
            name = renamed.get((row["archive"], name), name)
        found = debts(text, name, spans)
        out.append(dict(row, debts=found if found is not None else ["not found"]))
    return out


def read_lanes(path=LANES):
    if not path.is_file():
        return {}
    with path.open(newline="") as stream:
        return {r["file"]: r["lane"] for r in csv.DictReader(stream)}


def summary(records, title):
    total = len(records)
    size = sum(int(r["bytes"]) for r in records)
    clear = [r for r in records if not r["debts"]]
    print(f"{title}: {len(clear):,} of {total:,} functions clear "
          f"({sum(int(r['bytes']) for r in clear):,} of {size:,} bytes)")
    count = collections.Counter(d for r in records for d in r["debts"])
    for debt in (*DEBTS, "not found"):
        if count[debt]:
            print(f"  {debt:<15} {count[debt]:>6,} functions")


def status(args):
    report, rows = ledger()
    records = measure(rows)
    lanes = read_lanes()
    if args.lane:
        records = [r for r in records if lanes.get(r["source"]) == args.lane]
        if not records:
            raise ValueError(f"No files in lane {args.lane}. See ./mml polish lanes.")
    print(f"Readability at {report['commit'][:12]} (working tree), by function location.")
    summary([r for r in records if r["realm"] == "engine"], "Main program")
    summary([r for r in records if r["realm"] == "stage"], "Stages, weapons, support")
    summary(records, "All")
    files = collections.defaultdict(list)
    for r in records:
        files[r["source"]].append(r)
    with (STATE / "polish.csv").open("w", newline="") as stream:
        out = csv.writer(stream)
        out.writerow(["file", "lane", "functions", "clear", "bytes", *DEBTS])
        for source, group in sorted(files.items()):
            count = collections.Counter(d for r in group for d in r["debts"])
            out.writerow([source, lanes.get(source, ""), len(group),
                          sum(not r["debts"] for r in group),
                          sum(int(r["bytes"]) for r in group), *(count[d] for d in DEBTS)])
    if args.worst:
        print(f"\nFiles with the most left, first {args.worst}:")
        order = sorted(files.items(), key=lambda kv: -sum(bool(r["debts"]) for r in kv[1]))
        for source, group in order[: args.worst]:
            left = sum(bool(r["debts"]) for r in group)
            print(f"  {left:>5} of {len(group):<5} {lanes.get(source, '-'):<8} {source}")
    print(f"By file: {STATE / 'polish.csv'}")
    return 0


BUILD_INPUTS = ("Makefile", "tools", "config", "bin", "mml")


def inputs(git, state=STATE):
    """The cache of the last verified commit, which HEAD may be ahead of.

    A lane commits after every file, and a full verification takes minutes. The verified
    programs are the original bytes, so they stay the reference for as long as the commits
    since then changed no build input and no header: only C files, notes and names.
    """
    latest = state / "latest.json"
    if not latest.is_file():
        raise ValueError("Run ./mml verify first.")
    report = json.loads(latest.read_text())
    if report.get("mode") != "VERIFIED":
        raise ValueError("The last result is a preview. Run ./mml verify.")
    base, head = report["commit"], git("rev-parse", "HEAD")
    if base != head:
        if git("merge-base", base, head) != base:
            raise ValueError("The last verification is of another history. Run ./mml verify.")
        moved = git("diff", "--name-only", base, head, "--", *BUILD_INPUTS, "include").split()
        if moved:
            raise ValueError(
                "Build inputs or headers changed since the last verification ("
                + ", ".join(moved[:3]) + (" ..." if len(moved) > 3 else "") + "). Run ./mml verify."
            )
    folder = state / "runs" / report["run"]
    if focus.digest(folder / "audit.csv") != report["july_delta"]["ledger_sha256"]:
        raise ValueError("Changed function ledger. Run ./mml verify.")
    return base, report, folder / "focus", readrows(folder / "audit.csv")


WORD = re.compile(r"\b[A-Za-z_][A-Za-z0-9_]*\b")


def uses(rows, root=ROOT):
    """How often the C uses each main-program function and each data name, and in how many programs.

    Returns ({function: [uses, programs]}, {data name: [uses, programs]}). A function's own
    definition is not counted. Data is what still has an address for a name.
    """
    functions = {r["name"]: r for r in rows if r["realm"] == "engine" and r["form"] == "C"}
    count, where = collections.Counter(), collections.defaultdict(set)
    for path in sorted((root / "src").rglob("*.c")):
        program = path.relative_to(root / "src").parts[0]
        for word in WORD.findall(path.read_text(errors="replace")):
            if word in functions or DATA.fullmatch(word):
                count[word] += 1
                where[word].add(program)
    fn = {n: [max(0, count[n] - 1), len(where[n])] for n in functions}
    data = {n: [count[n], len(where[n])] for n in count if n not in functions}
    return fn, data


def vocabulary(args):
    """The names worth settling first: the ones the most other code would read better for."""
    report, rows = ledger()
    lanes = read_lanes()
    fn, data = uses(rows)
    source = {r["name"]: r["source"] for r in rows if r["realm"] == "engine"}
    todo = [(n, u, p) for n, (u, p) in fn.items() if ADDRESS_NAME.fullmatch(n)]
    if args.lane:
        todo = [x for x in todo if lanes.get(source[x[0]]) == args.lane]
    todo.sort(key=lambda x: (-x[1], x[0]))
    total = sum(u for _, u, _ in todo)
    top = args.top or 30
    print(f"Main-program functions still named by address: {len(todo):,}, used {total:,} times in the C.")
    seen = 0
    for name, used, programs in todo[:top]:
        seen += used
        print(f"  {used:>6} uses in {programs:>2} programs  {name}  {lanes.get(source[name], '-'):<8} {source[name]}")
    if todo:
        print(f"These {min(top, len(todo))} are {100 * seen / max(total, 1):.0f}% of those uses.")
    names = sorted(data.items(), key=lambda kv: (-kv[1][0], kv[0]))
    print(f"\nData still named by address: {len(names):,} names, used {sum(u for _, (u, _) in names):,} times.")
    for name, (used, programs) in names[:top]:
        print(f"  {used:>6} uses in {programs:>2} programs  {name}")
    with (STATE / "vocabulary.csv").open("w", newline="") as stream:
        out = csv.writer(stream)
        out.writerow(["kind", "name", "uses", "programs", "lane", "file"])
        for name, used, programs in todo:
            out.writerow(["function", name, used, programs, lanes.get(source[name], ""), source[name]])
        for name, (used, programs) in names:
            out.writerow(["data", name, used, programs, "", ""])
    print(f"All of them: {STATE / 'vocabulary.csv'}")
    return 0


def changed(git, since="HEAD"):
    names = git("diff", "--name-only", since, "--", "src", "include").split()
    return [n for n in names if n.endswith(".c")], [n for n in names if not n.endswith(".c")]


def check_one(cache, row, hashes, source):
    with tempfile.TemporaryDirectory(prefix="mml-polish-") as d:
        expected, origin, raw = focus.reference(cache, row, hashes)
        addr, size, trial = focus.compile_one(Path(d), cache, row, source)
        if addr != int(row["vram"], 16) or size != len(expected):
            return f"{row['name']} moved or changed size"
        if trial != raw:
            at = next(i for i, (a, b) in enumerate(zip(trial, raw)) if a != b) if len(trial) == len(raw) else None
            where = f"first difference at {origin + at:08X}" if at is not None else "length differs"
            return f"linked program differs, {where}"
    return None


def check(args, git):
    base, report, cache, rows = inputs(git)
    if "trial_images" not in report or not cache.is_dir():
        raise ValueError("Run ./mml verify to prepare fast trials.")
    focus.check_tools()
    if git("diff", "--name-only", "HEAD", "--", *BUILD_INPUTS).split():
        raise ValueError("Build inputs changed. Use ./mml verify --staged for changes beyond a C file.")
    first = {}
    for row in rows:
        if row["form"] == "C":
            first.setdefault(row["source"], row)
    files, headers = changed(git, base if args.all else "HEAD")
    if args.files:
        files = [str(Path(f).resolve().relative_to(ROOT)) if Path(f).is_absolute() else f for f in args.files]
    if args.draft and len(files) != 1:
        raise ValueError("--draft takes the place of exactly one FILE.")
    unknown = [f for f in files if f not in first]
    if unknown:
        raise ValueError("No verified C functions in: " + ", ".join(unknown))
    if not files and not headers:
        print("Nothing to check: no C file differs from the last "
              + ("verified commit." if args.all else "commit. --all checks every file changed since the last verification."))
        return 0

    def one(name):
        text = Path(args.draft).read_text() if args.draft else (ROOT / name).read_text()
        try:
            return name, check_one(cache, first[name], report["trial_images"], text)
        except (ValueError, sp.CalledProcessError) as e:
            return name, "does not build: " + str(e).splitlines()[0][:160]

    with ThreadPoolExecutor(max_workers=4) as pool:
        results = list(pool.map(one, files))
    bad = [(n, why) for n, why in results if why]
    for name, why in bad:
        print(f"CHANGED  {name}: {why}")
    print(f"{len(results) - len(bad)} of {len(results)} files still build to the verified bytes.")
    if headers:
        print("Headers changed: " + ", ".join(headers[:6]) + (" ..." if len(headers) > 6 else ""))
        print("A header reaches every file that includes it. Run: git add -A && ./mml verify --staged")
    return 1 if bad else 0


def deal(rows, names):
    """The main program's files in address order, cut into one run of neighbours for each lane.

    Neighbouring files belong to one subsystem more often than not, so each lane gets whole
    subsystems and meets the other at one place. The runs are near the same size in bytes."""
    first, size = {}, collections.Counter()
    for row in rows:
        if row["realm"] == "engine" and row["form"] == "C":
            first.setdefault(row["source"], int(row["vram"], 16))
            size[row["source"]] += int(row["bytes"])
    order = sorted(first, key=first.get)
    total, seen, dealt = sum(size.values()), 0, {}
    for name in order:
        dealt[name] = names[min(seen * len(names) // total, len(names) - 1)]
        seen += size[name]
    return dealt


def deal_stages(found, names):
    """The stage, weapon and support programs in name order, cut into one run for each lane.

    found is the groups of copies. A program weighs what its lane will read: the functions it
    holds the first copy of. A program and the variants named after it (ST03 and ST03B) stay
    together, and the runs are near the same weight."""
    weight = collections.Counter()
    for group in found:
        weight[group[0][0]["archive"]] += int(group[0][0]["bytes"])
        for row, _ in group:
            weight[row["archive"]] += 0
    total, seen, head, lane, dealt = sum(weight.values()), 0, None, names[0], {}
    for archive in sorted(weight):
        if head is None or not archive.startswith(head):
            head, lane = archive, names[min(seen * len(names) // total, len(names) - 1)]
        dealt[archive] = lane
        seen += weight[archive]
    return dealt


def lanes(args, git=None):
    report, rows = ledger()
    if args.deal_stages:
        import copies  # it imports this module

        names = [n for n in args.deal_stages.split(",") if n]
        if len(names) < 2 or len(set(names)) != len(names):
            raise ValueError("--deal-stages takes two or more different lane names, comma separated.")
        owner = read_lanes()
        if not owner:
            raise ValueError("Deal the main program first: ./mml polish lanes --deal NAME,NAME")
        base, _, _, verified = inputs(git)
        read = copies.base_text(git, base)
        by_archive = deal_stages(copies.groups(verified, read, copies.own_names(read)), names)
        files = {r["source"]: by_archive[r["archive"]] for r in copies.stage_rows(verified)}
        if set(files) & set(owner) and not args.again:
            raise ValueError("Stage files are dealt already. Lanes are dealt once; --again replaces them.")
        owner.update(files)
        with LANES.open("w", newline="") as stream:
            out = csv.writer(stream, lineterminator="\n")
            out.writerow(["file", "lane"])
            out.writerows(sorted(owner.items()))
    if args.deal:
        names = [n for n in args.deal.split(",") if n]
        if len(names) < 2 or len(set(names)) != len(names):
            raise ValueError("--deal takes two or more different lane names, comma separated.")
        if LANES.is_file() and not args.again:
            raise ValueError(f"{LANES.relative_to(ROOT)} exists. Lanes are dealt once; --again replaces them.")
        dealt = deal(rows, names)
        LANES.parent.mkdir(parents=True, exist_ok=True)
        with LANES.open("w", newline="") as stream:
            out = csv.writer(stream, lineterminator="\n")
            out.writerow(["file", "lane"])
            out.writerows(sorted(dealt.items()))
    owner = read_lanes()
    if not owner:
        raise ValueError("No lanes yet. Deal them: ./mml polish lanes --deal NAME,NAME")
    records = measure(rows)
    by = collections.defaultdict(list)
    for r in records:
        by[owner.get(r["source"], "(not dealt)")].append(r)
    for lane, group in sorted(by.items()):
        left = sum(bool(r["debts"]) for r in group)
        print(f"{lane:<12} {len({r['source'] for r in group}):>4} files  {len(group):>6,} functions  "
              f"{left:>6,} not clear  {sum(int(r['bytes']) for r in group):>9,} bytes")
    print(f"File by file: {LANES.relative_to(ROOT)}")
    return 0


def register(sub):
    p = sub.add_parser("polish", help="readability: measure it, deal it, check an edit kept the bytes")
    p.add_argument("action", choices=("status", "check", "lanes", "vocabulary", "copies", "take", "carry", "kinds"))
    p.add_argument("files", nargs="*", help="check: C files, default the ones that differ from HEAD")
    p.add_argument("--draft", help="check: compile this copy in place of the one FILE; "
                                   "take: the copy to take functions from")
    p.add_argument("--only", help="take: only these functions, comma separated")
    p.add_argument("--since", help="take: the commit the draft was made from (default HEAD)")
    p.add_argument("--list", help="copies: write the functions to read, one of each group, to this file; "
                                  "kinds: the folder to write to (default .mml/kinds)")
    p.add_argument("--dry", action="store_true", help="carry: say what would be written, write nothing")
    p.add_argument("--all", action="store_true",
                   help="check: every C file changed since the last verified commit, committed or not")
    p.add_argument("--top", type=int, default=0, help="vocabulary: list this many names (default 30)")
    p.add_argument("--lane", help="status, copies, carry: only this lane's files")
    p.add_argument("--worst", type=int, default=0, help="status: list this many files with the most left")
    p.add_argument("--deal", help="lanes: deal the main program's files to these lanes")
    p.add_argument("--deal-stages", help="lanes: deal the stage, weapon and support programs to these lanes")
    p.add_argument("--again", action="store_true", help="lanes: replace an existing deal")


def main(args, git):
    args.files = list(args.files or [])
    if args.action == "status":
        return status(args)
    if args.action == "check":
        return check(args, git)
    if args.action == "vocabulary":
        return vocabulary(args)
    if args.action in ("copies", "take", "carry"):
        import copies  # it imports this module

        return getattr(copies, args.action)(args, git)
    if args.action == "kinds":
        import kinds  # it imports this module

        return kinds.kinds(args, git)
    return lanes(args, git)

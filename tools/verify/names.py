"""Give functions and data their names, everywhere at once.

    ./mml names check          read the register and say what apply would do
    ./mml names apply          rename in the C, the headers and the symbol lists

The register is every `names/*.csv`. Each worker writes its own file there, so two workers never
edit the same one. A row is

    archive,old,new,what,sure

archive  rock_neo, or the archive of a stage, weapon or support program (ST14, ARM05R, SUPPORT)
old      the name the code has now (func_80031618, D_800C356C, or a name to replace)
         To correct a name that was already applied, add a row whose old is that name. Leave
         the first row as it is: it says where the name came from.
new      the name it gets
what     one plain line: what it does, or what it holds
sure     yes, or guess. A guess is applied all the same and can be found again.

A name is never changed by hand in one file: a function of the main program is called from 50
stage programs, and the symbol lists that name it for the assembly must change with the C.
apply does all of it and nothing else. It refuses, with the rows at fault, when two rows
disagree, when a new name is taken, or when a row names one of the 17 functions that stay
assembly (their names are in the fixed list). Then: git add -A && ./mml verify --staged.

A main-program name is replaced in every C file and header. A name inside a stage, weapon or
support program is replaced in that program's own files only, because other programs use the
same addresses for other things. Its copies in other archives get the same name unless the
register says otherwise: the same bytes, and the same C at other addresses (./mml polish
copies) where an archive holds it once. The data those copies use at the same place follows. A header gets a program's name when every program
that includes it has a row giving the same name; otherwise apply refuses.
"""

import collections
import csv
import json
import re
from pathlib import Path

from compare import readrows
from toolchain import ROOT, STATE

REGISTER = ROOT / "names"
FIELDS = ("archive", "old", "new", "what", "sure")
MAIN = "rock_neo"
MAIN_SYMS = ROOT / "config/syms.us.rock_neo.txt"
BY_HAND = ROOT / "tools/verify/baseline/by_hand.csv"
IDENT = re.compile(r"[A-Za-z_][A-Za-z0-9_]*\Z")
ADDRESSED = re.compile(r"(?:func|D|W|jtbl)_([0-9A-Fa-f]{8})\Z")
KEYWORDS = frozenset(
    "auto break case char const continue default do double else enum extern float for goto if "
    "int long register return short signed sizeof static struct switch typedef union unsigned "
    "void volatile while asm inline".split()
)
# Weapon programs are loaded over the end of the main program's memory. A name for an address
# in that range would mean one thing in the main program and another in each weapon program.
SHARED = range(0x800D8800, 0x800DA000)
# The assembler step (tools/verify/patches/maspx.patch) knows data outside the loaded program
# by the spelling of these names, and writes a load from them the way the original assembler
# did. Under another name the load would come out with its operands the other way round, so
# the name such a datum is given goes on a list that step reads too (maspx-names.patch).
SPELLED = ("D_801F8", "D_8015C", "D_8013A", "D_80164", "D_800D", "STAGE_IDX_LOAD_ADDRESS")
OUTSIDE = "config/regfirst_names.txt"
OUTSIDE_HEAD = """# Names of data outside the loaded program, one a line. Written by ./mml names.
# The assembler step writes a load from these with the base register first, as it does for
# the address names that tools/verify/patches/maspx.patch lists by their spelling.
"""


def outside_names(root):
    path = root / OUTSIDE
    if not path.is_file():
        return set()
    return {line.split()[0] for line in path.read_text().splitlines() if line.strip() and not line.startswith("#")}


def load(folder=REGISTER):
    rows = []
    for path in sorted(folder.glob("*.csv")):
        with path.open(newline="") as stream:
            reader = csv.DictReader(stream)
            if tuple(reader.fieldnames or ()) != FIELDS:
                raise ValueError(f"{path.name}: the header must be {','.join(FIELDS)}")
            for number, row in enumerate(reader, 2):
                rows.append(dict(row, where=f"{path.name}:{number}"))
    return rows


def validate(rows, taken):
    """Problems in the register itself. taken maps an archive to the names it already uses."""
    problems = []
    chosen = {}
    by_new = collections.defaultdict(set)
    for row in rows:
        where, archive, old, new = row["where"], row["archive"], row["old"], row["new"]
        if not archive or not IDENT.match(old or ""):
            problems.append(f"{where}: needs an archive and the name the code has now")
            continue
        if not IDENT.match(new or "") or new in KEYWORDS:
            problems.append(f"{where}: {new!r} is not a name C accepts")
            continue
        if ADDRESSED.match(new):
            problems.append(f"{where}: {new} is an address, not a name")
        if row["sure"] not in ("yes", "guess"):
            problems.append(f"{where}: sure must be yes or guess")
        if len(row["what"].split()) < 2:
            problems.append(f"{where}: say what {new} is in a few plain words")
        before = chosen.setdefault((archive, old), row)
        if before["new"] != new:
            problems.append(
                f"{where}: {archive} {old} is {new} here and {before['new']} at {before['where']}"
            )
        by_new[archive, new].add(old)
    for (archive, new), olds in sorted(by_new.items()):
        if len(olds) > 1:
            problems.append(f"{archive}: {new} is given to {', '.join(sorted(olds))}")
        scopes = [archive] if archive == MAIN else [archive, MAIN]
        for scope in scopes:
            if new in taken.get(scope, ()) and new not in olds:
                problems.append(f"{archive}: {new} is already a name in {scope}")
    return problems


def words(text):
    return set(re.findall(r"[A-Za-z_][A-Za-z0-9_]*", text))


def replace(text, mapping):
    """Whole names only, all in one pass, so a swap of two names works."""
    if not mapping:
        return text
    pattern = re.compile(r"\b(?:" + "|".join(map(re.escape, sorted(mapping, key=len, reverse=True))) + r")\b")
    return pattern.sub(lambda m: mapping[m[0]], text)


def address(old, known):
    """The address a name stands for: from the verified function list, or from the name itself."""
    if old in known:
        return known[old]
    m = ADDRESSED.match(old)
    return int(m[1], 16) if m else None


def syms(text, mapping, addresses, functions):
    """A symbol list with the names replaced, and a line added for each name it did not have."""
    listed = set(re.findall(r"(?m)^\s*([A-Za-z_]\w*)\s*=", text))
    out = replace(text, mapping)
    added = []
    for old, new in sorted(mapping.items()):
        if old in listed:
            continue
        where = addresses.get(old)
        if where is None:
            raise ValueError(f"No address known for {old}. Name it in the symbol list by hand first.")
        added.append(f"{new} = 0x{where:08X};" + (" // type:func" if old in functions else ""))
    if added:
        out = out.rstrip("\n") + "\n" + "\n".join(added) + "\n"
    return out


INCLUDE = re.compile(r'(?m)^[ \t]*#[ \t]*include[ \t]*"([^"]+)"')


def includers(root, texts):
    """For each header, the archives whose C reaches it, through other headers too."""
    def reached(text, seen):
        for name in INCLUDE.findall(text):
            path = root / "include" / name
            if path in texts and path not in seen:
                seen.add(path)
                reached(texts[path], seen)
        return seen

    out = collections.defaultdict(set)
    for path, text in texts.items():
        if path.suffix == ".c":
            for header in reached(text, set()):
                out[header].add(path.relative_to(root / "src").parts[0])
    return out


def program_syms(archive):
    folder = ROOT / "config/overlay" / ("splat.us." + archive)
    found = [p for p in folder.glob("syms.us.*.txt") if "progbin" in p.name.lower()]
    if len(found) != 1:
        raise ValueError(f"Expected one program symbol list for {archive}")
    return found[0]


def ledger():
    latest = STATE / "latest.json"
    if not latest.is_file():
        raise ValueError("Run ./mml verify first.")
    report = json.loads(latest.read_text())
    return readrows(STATE / "runs" / report["run"] / "audit.csv")


def with_copies(rows, audit, groups=()):
    """Add a row for each copy of a renamed stage function in another archive.

    A copy is the same bytes. With groups (copies.groups), it is also the same C at other
    addresses. A copy gets the name only in an archive that holds that C (or those bytes)
    once: an archive that holds it twice needs two names, and so two rows of its own. Data
    that such copies use at the same place in their text is the same datum and gets the same
    name.

    A C that the rows themselves name two ways does several jobs: the one line that calls
    through a table is the entry of many things. No copy is named for such a C, nor for a
    datum at a place that rows name two ways. Each of those needs a row of its own."""
    at = {(r["archive"], r["name"]): r for r in audit if r["realm"] == "stage"}
    by_hash, holds = collections.defaultdict(list), collections.Counter()
    for r in audit:
        if r["realm"] == "stage":
            by_hash[r["sha256"]].append(r)
            holds[r["sha256"], r["archive"]] += 1
    group_of = {}
    for group in groups:
        members = [m for m, _ in group]
        for r, _ in group:
            group_of[r["archive"], r["name"]] = members
    # Where each of a program's own names is used: (group, rank among the names of that member's text).
    used_at = collections.defaultdict(list)
    for group in groups:
        for r, names in group:
            for rank, name in enumerate(names[1:], 1):
                used_at[r["archive"], name].append((group, rank))
    said, said_at = collections.defaultdict(set), collections.defaultdict(set)
    for row in rows:
        members = group_of.get((row["archive"], row["old"]))
        if members is not None:
            said[id(members)].add(row["new"])
        for group, rank in used_at.get((row["archive"], row["old"]), ()):
            said_at[id(group), rank].add(row["new"])
    given = {(r["archive"], r["old"]) for r in rows}
    extra = []
    for row in rows:
        source = at.get((row["archive"], row["old"]))
        if row["archive"] != MAIN and source is None:
            # Data of a stage program: the copies of the functions that use it name their own
            # datum at the same place. It gets the name where that points at one datum only.
            found = collections.defaultdict(set)
            for group, rank in used_at.get((row["archive"], row["old"]), ()):
                if len(said_at[id(group), rank]) > 1:
                    continue
                for m, names in group:
                    if m["archive"] != row["archive"]:
                        found[m["archive"]].add(names[rank])
            for archive, olds in sorted(found.items()):
                key = archive, min(olds)
                if len(olds) == 1 and key not in given:
                    given.add(key)
                    extra.append(dict(row, archive=archive, old=key[1], where=row["where"] + " (copy)"))
        if row["archive"] == MAIN or source is None:
            continue
        members = group_of.get((row["archive"], row["old"]), [])
        if len(said[id(members)]) > 1:
            members = []
        once = collections.Counter(m["archive"] for m in members)
        twins = [m for m in by_hash[source["sha256"]] if holds[m["sha256"], m["archive"]] == 1]
        twins += [m for m in members if once[m["archive"]] == 1]
        for twin in twins:
            key = twin["archive"], twin["name"]
            if key not in given:
                given.add(key)
                extra.append(dict(row, archive=twin["archive"], old=twin["name"],
                                  where=row["where"] + " (copy)"))
    return rows + extra


def plan(rows, audit, root=ROOT):
    """What apply would write: {path: new text}, and the rows already applied."""
    files = {MAIN: sorted([*root.glob("src/**/*.c"), *root.glob("include/**/*.h")])}
    for archive in {r["archive"] for r in rows} - {MAIN}:
        files[archive] = sorted((root / "src" / archive).glob("**/*.c"))
        if not files[archive]:
            raise ValueError(f"No C files for archive {archive}")
    texts = {p: p.read_text(errors="surrogateescape") for group in files.values() for p in group}
    used = {a: set().union(*(words(texts[p]) for p in group)) if group else set()
            for a, group in files.items()}
    by_hand = set()
    if BY_HAND.is_file():
        with BY_HAND.open(newline="") as stream:
            by_hand = {r["name"] for r in csv.DictReader(stream)}
    todo, done, problems, same = collections.defaultdict(dict), [], [], {}
    listed, moved, plain = outside_names(root), {}, {}
    # A name that was applied and turned out wrong is corrected by a later row whose old is
    # that name. The first row then stands as history: it was applied, and its name has moved on.
    corrected = {(r["archive"], r["old"]) for r in rows}
    for row in rows:
        archive, old, new = row["archive"], row["old"], row["new"]
        if old not in used[archive]:
            applied = new in used[archive] or (archive, new) in corrected
            (done if applied else problems).append(
                row if applied else f"{row['where']}: {old} is not in {archive}'s code"
            )
            continue
        if old.startswith(SPELLED) or old in listed:
            moved[old] = new
        else:
            plain[new] = row["where"]
        if archive == MAIN and old in by_hand:
            problems.append(f"{row['where']}: {old} stays assembly and keeps its listed name")
            continue
        todo[archive][old] = new
        # Code outside the main program sometimes spells one of its addresses the other way:
        # D_80013420 for func_80013420. It is the same thing and gets the same name.
        spelled = ADDRESSED.match(old) if archive == MAIN else None
        for other in ("func_" + spelled[1], "D_" + spelled[1]) if spelled else ():
            if other != old and other in used[MAIN]:
                same[other] = new
    for other, new in same.items():
        if todo[MAIN].get(other, new) != new:
            problems.append(f"{other} and its other spelling get two names: {todo[MAIN][other]} and {new}")
    taken = {a: names - set(todo[a]) for a, names in used.items()}
    problems += validate([r for r in rows if r not in done], taken)
    functions = collections.defaultdict(dict)
    for r in audit:
        functions[MAIN if r["realm"] != "stage" else r["archive"]][r["name"]] = int(r["vram"], 16)
    out = {}
    shared = includers(root, texts)
    for archive, mapping in todo.items():
        known = functions[archive]
        addresses = {old: address(old, known) for old in mapping}
        if archive == MAIN:
            for old, where in addresses.items():
                if where in SHARED:
                    problems.append(f"{old}: its address is also inside the weapon programs. "
                                    "Name it in each program's own symbol list by hand.")
        in_code = {**same, **mapping} if archive == MAIN else mapping
        for path in files[archive]:
            # A stage file is renamed twice: by the main program's names and by its own
            # archive's. Start from what the other pass left, or one undoes the other.
            new = replace(out.get(path, texts[path]), in_code)
            if new != texts[path]:
                out[path] = new
        for header, archives in sorted(shared.items()) if archive != MAIN else ():
            # A program's name also stands in a header, but only when every program that
            # includes the header gives the old name the same new one.
            found = {old: new for old, new in mapping.items() if old in words(texts[header])}
            if archive not in archives or not found:
                continue
            for old, new in sorted(found.items()):
                others = sorted(a for a in archives if todo.get(a, {}).get(old) != new)
                if others:
                    problems.append(
                        f"{header.relative_to(root)}: {old} becomes {new} in {archive}, but "
                        f"{', '.join(others[:4])} also includes this header and has no such row"
                    )
            out[header] = replace(out.get(header, texts[header]), found)
        listing = MAIN_SYMS if archive == MAIN else program_syms(archive)
        old_text = listing.read_text() if listing.is_file() else ""
        try:
            new_text = syms(old_text, mapping, addresses, set(known))
        except ValueError as e:
            problems.append(str(e))
            continue
        if new_text != old_text:
            out[listing] = new_text
    after = (listed - set(moved)) | set(moved.values())
    for new in sorted(after & set(plain)):
        problems.append(f"{plain[new]}: {new} is also the name of data outside the loaded program "
                        f"({OUTSIDE}). The assembler step tells the two apart by name: choose another.")
    if after != listed:
        out[root / OUTSIDE] = OUTSIDE_HEAD + "".join(name + "\n" for name in sorted(after))
    if problems:
        raise ValueError("The register needs fixing:\n  " + "\n  ".join(dict.fromkeys(problems)))
    return out, done, todo


def copies_given(extra, todo):
    """One line for each name not yet applied that goes to copies no row names: read them before apply.

    A name that says which program it is in (a weapon's number, a stage's) is wrong in a copy
    elsewhere; the cure is a row of its own for that copy."""
    by = collections.defaultdict(list)
    for r in extra:
        if todo.get(r["archive"], {}).get(r["old"]) == r["new"]:
            by[r["new"], r["where"].replace(" (copy)", "")].append(r["archive"])
    return [f"  {new} ({where}) also names its copy in {' '.join(sorted(archives))}"
            for (new, where), archives in sorted(by.items())]


def run(args, git):
    rows = load()
    if not rows:
        raise ValueError("No names yet. Add rows to names/YOURLANE.csv (see docs/READABILITY.md).")
    audit = ledger()
    import copies  # the groups of stage functions that are the same C at other addresses

    commit = json.loads((STATE / "latest.json").read_text())["commit"]
    read = copies.base_text(git, commit)
    groups = copies.groups(audit, read, copies.own_names(read))
    every = with_copies(rows, audit, groups)
    out, done, todo = plan(every, audit)
    count = sum(len(m) for m in todo.values())
    print(f"{len(rows)} rows in the register: {count} names to apply in {len(todo)} programs "
          f"(copies included), {len(done)} already applied.")
    if args.action == "check":
        print(f"apply would change {len(out)} files.")
        if args.copies:
            for line in copies_given(every[len(rows):], todo):
                print(line)
        return 0
    if git("status", "--porcelain", "--untracked-files=no", "--", "src", "include", "config"):
        raise ValueError("Commit or set aside other changes to src, include and config first.")
    for path, text in out.items():
        path.write_text(text, errors="surrogateescape")
    print(f"Changed {len(out)} files. Next: git add -A && ./mml verify --staged")
    return 0


def register(sub):
    p = sub.add_parser("names", help="rename functions and data everywhere from the register in names/")
    p.add_argument("action", choices=("check", "apply"))
    p.add_argument("--copies", action="store_true",
                   help="with check: list the names that go to copies no row names")

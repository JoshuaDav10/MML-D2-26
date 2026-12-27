"""Read the stage programs' tables and write the names those tables prove.

    ./mml polish kinds [--list DIR]     writes four files into DIR (default .mml/kinds)

    kinds.csv         every entry of every kind table of every stage: pool, kind, entry, notes
    table-names.csv   rows for the name register (names/tables.csv): what the tables prove
    conflicts.csv     what no rule names, and names that failed a check, with the reason
    families.csv      the object each stage function belongs to, for dealing reading lists

The repository is only read, with the disc under disks/us: the tables are read from the
programs' bytes, not from the C. The steps, each a function that can be tested alone:

    read_tables(root)            one row for each entry of each kind table of each stage
    mode_tables(root, rows)      the tables behind those entries: modes (byte 8), actions (byte 9)
    names(root, rows, tables, same)  candidate names, before any check
    check(found, ...)            the names that pass, and the ones that do not with the reason
    families(root, rows, tables, same)  whose code each function is

How a stage program is put together, and the scheme of the names, is in
docs/readability/STAGE-PRIMER.md.

Rules for the words (they are read from the machine code, so a field's name in the C cannot mislead):
    _init   entry 0 of a mode table, if it calls Obj_model_set, or puts 1 into byte 8 of its record
            (stores 1 there, or adds 1 to it)
    _play   entry 1, if entry 0 is _init and puts 1 into byte 8, and entry 1 is not _free
    _free   entry 2, if no path through it misses a call that frees a record of its pool
    _modeN  every other entry. Actions are always _actN: the word is a reader's job.
A table is a mode table if the entry function calls through it with byte 8 of the record it was
given, an action table if the _play routine does so with byte 9. A table ends at the next address
the program's code, C or data points at, or at the first word that is neither 0 nor code.
"""
import bisect
import collections
import csv
import functools
import re
import struct
from pathlib import Path

import copies
import polish
from toolchain import ROOT, STATE

# The main program's tables: three by stage number, one by scene number.
STAGE_ENTRIES = {
    0x80089714: ("Stage_tables_set", "Points the six scratchpad slots at the stage's kind tables"),
    0x80089790: ("Stage_area_enter", "Sets up the area that is entered"),
    0x80088FA8: ("Stage_event_check", "Runs the area's routine each frame while no scene runs"),
}
SCENES = 0x80089024
# Scratchpad slot: pool, prefix of its names, table name, the calls that free a record.
POOLS = {
    0x1F800058: ("actor", "Actor", "Actor_free"),
    0x1F80005C: ("big actor", "Big_actor", "Big_actor_free"),
    0x1F800060: ("shot", "Shot", "Shot_free"),
    0x1F800064: ("effect", "Effect", "Effect_free"),
    0x1F800068: ("event work", "Eve_work", "Close_EVE_WORK"),
    0x1F80006C: ("small object", "Small_obj", "Small_obj_free"),
}
PREFIX = {pool: prefix for pool, prefix, _ in POOLS.values()}
FREE = {pool: free for pool, _, free in POOLS.values()}
LISTED = ("actor", "big actor")  # their kind table holds lists, indexed by byte 4
MANY = 4  # an entry that serves this many kinds gets no kind number
CLASSES = {0x20: "actor", 0x40: "big actor", 0x60: "shot", 0x80: "effect", 0xE0: "small object"}
TEXTURE = re.compile(r"\\((EM|BS|SH)([0-9A-F]{2})\w*)\.TIM", re.I)
TEXTURE_POOL = {"EM": "actor", "BS": "big actor", "SH": "shot"}
SLOT = re.compile(r"0x(1F8000(?:58|5C|60|64|68|6C))\s*=\s*([^;]+);", re.I)
WORD = re.compile(r"[A-Za-z_]\w*")
ADDRESSED = re.compile(r"(?:func|D)_([0-9A-Fa-f]{8})$")
SYMBOL = re.compile(r"(?m)^\s*(\w+)\s*=\s*0x([0-9A-Fa-f]{8})\s*;")
MAIN = range(0x80010000, 0x800D8800)


# ---- reading ---------------------------------------------------------------------------------

def blocks(path):
    """The blocks of a disc file: (type, load address, source path, bytes)."""
    data, at = path.read_bytes(), 0
    while at + 0x800 <= len(data):
        name = data[at + 64:at + 128].split(b"\0")[0].decode("latin1")
        if name.startswith(".."):
            kind, size, _, load = struct.unpack_from("<4I", data, at)
            yield kind, load, name, data[at + 0x800:at + 0x800 + size]
        at += 0x800


def symbols(root, archive=None):
    """Names a symbol list gives, for functions and data that no longer have an address name."""
    folder = root / "config" / (f"overlay/splat.us.{archive}" if archive else "")
    paths = folder.glob("syms.us.*progbin*.txt" if archive else "syms.us.rock_neo.txt")
    if archive:
        paths = [p for p in folder.glob("syms.us.*.txt") if "progbin" in p.name.lower()]
    return {n: int(a, 16) for p in paths for n, a in SYMBOL.findall(p.read_text())}


class Program:
    """One stage program: its bytes, its functions and the addresses its C uses."""

    def __init__(self, root, archive):
        self.archive = archive
        _, self.base, _, self.data = next(blocks(root / f"disks/us/CDDATA/DAT/{archive}.BIN"))
        self.end = self.base + len(self.data)
        self.syms = symbols(root, archive)
        self.c = "\n".join(p.read_text(errors="replace")
                           for p in sorted((root / "src" / archive).rglob("*.c")))
        self.words = set(WORD.findall(self.c))
        self.functions = {}
        for name in polish.definitions(self.c):
            address = self.address(name)
            if address and (address not in self.functions or ADDRESSED.match(name)):
                self.functions[address] = name
        self.starts = sorted(self.functions)
        self.used = {self.address(w) for w in self.words} - {None}
        self.scans = {}

    def address(self, name):
        found = ADDRESSED.match(name)
        return self.syms.get(name) or (int(found[1], 16) if found else None)

    def data_name(self, address):
        return next((n for n, a in self.syms.items() if a == address and n in self.words),
                    f"D_{address:08X}")

    def word(self, address):
        return struct.unpack_from("<I", self.data, address - self.base)[0]

    def code(self, value):
        return value in self.functions or value in MAIN

    def table(self, start, stops):
        """The words from start to the next address in stops, or to the first that is not code."""
        i = bisect.bisect_right(stops, start)
        last = min(stops[i] if i < len(stops) else self.end, self.end)
        out = []
        for at in range(start, last - 3, 4):
            value = self.word(at)
            if value and not self.code(value):
                break
            out.append(value)
        while out and not out[-1]:
            out.pop()
        return out

    @functools.cached_property
    def stops(self):
        """Every address the code, the C or a pointer in the data uses: where a table may start."""
        out = self.used | set(self.kind_tables.values())
        for function in self.starts:
            out |= {t for t, _ in self.scan(function)["dispatch"]}
        first = min(self.kind_tables.values())
        pointers = {self.word(a) for a in range(first & ~3, self.end - 3, 4)}
        out |= {p for p in pointers if self.starts[-1] < p < self.end and not p & 3}
        return sorted(out)

    def scan(self, function):
        if function not in self.scans:
            i = bisect.bisect_right(self.starts, function)
            end = self.starts[i] if i < len(self.starts) else self.end
            words = [self.word(a) for a in range(function, end - 3, 4)]
            self.scans[function] = scan(words, function)
        return self.scans[function]


@functools.lru_cache(None)
def programs(root):
    """Every program whose C fills the six slots."""
    out = {}
    for folder in sorted((root / "src").glob("ST*")):
        program = Program(root, folder.name)
        program.kind_tables = {}
        for slot, value in SLOT.findall(program.c):
            found = [program.address(w) for w in WORD.findall(value)]
            program.kind_tables[int(slot, 16)] = next(a for a in reversed(found) if a)
        if len(program.kind_tables) != len(POOLS):
            raise ValueError(f"{folder.name}: {len(program.kind_tables)} of 6 kind tables in the C")
        out[folder.name] = program
    return out


def main_words(root, address, count=1):
    data = (root / "disks/us/ROCK_NEO.EXE").read_bytes()
    return struct.unpack_from(f"<{count}I", data, address - 0x8000F800)


def models(root):
    """What the area files hold for each (stage, pool, kind): model variants, texture names."""
    variants, textures = collections.defaultdict(set), collections.defaultdict(set)
    for path in sorted((root / "disks/us/CDDATA/DAT").glob("ST*.BIN")):
        stage = path.name[:4]
        for kind, load, name, data in blocks(path):
            if name.upper().endswith(".EBD"):
                for i in range(struct.unpack_from("<I", data)[0]):
                    group, number, variant = data[4 + 16 * i:7 + 16 * i]
                    if group in CLASSES:
                        variants[stage, CLASSES[group], number].add(variant)
            found = TEXTURE.search(name) if "\\OBJ\\" in name.upper() else None
            if found:
                key = stage, TEXTURE_POOL[found[2].upper()], int(found[3], 16)
                textures[key].add(found[1].upper())
    return variants, textures


def read_tables(root):
    """One row for each entry of each kind table: archive, pool, kind, routine, entry, table."""
    rows = []
    variants, textures = models(root)
    for archive, program in programs(root).items():
        tables = sorted(program.kind_tables.values())
        lists = sorted(set(tables) | {program.word(a) for slot, (pool, *_) in POOLS.items()
                                      if pool in LISTED
                                      for a in range(program.kind_tables[slot],
                                                     tables[bisect.bisect_right(tables, program.kind_tables[slot])], 4)})
        for slot, (pool, *_) in POOLS.items():
            start = program.kind_tables[slot]
            if pool in LISTED:
                stop = tables[bisect.bisect_right(tables, start)]
                entries = [(k, r, f) for k, a in enumerate(range(start, stop, 4)) if program.word(a)
                           for r, f in enumerate(program.table(program.word(a), lists)) if f]
            else:
                entries = [(k, None, f) for k, f in enumerate(program.table(start, tables)) if f]
            for kind, routine, entry in entries:
                key = archive[:4], pool, kind
                rows.append(dict(archive=archive, pool=pool, kind=kind, routine=routine, entry=entry,
                                 table=start + 4 * kind, variants=sorted(variants[key]),
                                 textures=sorted(textures[key])))
    return rows


def main_kinds(root):
    """The main program's own entries, for the kinds from 0x80 up of shots and effects."""
    syms = symbols(root)
    text = next(p.read_text() for p in sorted((root / "src/rock_neo").glob("*.c"))
                if "0x1F800060" in p.read_text())
    bases = []
    for name in dict.fromkeys(re.findall(r"\b(\w+)\[\w+\[2\]\]\(\)", text)):
        bases.append((syms.get(name) or int(name[-8:], 16)) + 0x200)
    known = {a: n for n, a in syms.items()}
    rows = []
    for pool, start, stop in zip(("player shot", "effect"), sorted(bases), sorted(bases)[1:] + [None]):
        for i in range(0x80):
            at = start + 4 * i
            value = main_words(root, at)[0]
            if at == stop or not 0x80010000 <= value < 0x80100000:
                break
            note = "weapon program entry" if value not in MAIN else known.get(value, "")
            rows.append(dict(archive="rock_neo", pool=pool, kind=0x80 + i, entry=value, table=at, note=note))
    return rows


# ---- machine code ----------------------------------------------------------------------------

def scan(words, start):
    """What one function does with the record it is given in $a0, followed from top to bottom.

    Where branches meet, a register counts as known only if every way there agrees. Returns

    calls     addresses called by name
    always    calls no branch or return can jump over
    dispatch  (table, byte): calls through table[record byte]
    refs      addresses the code builds or reads through: tables, data, functions passed on
    to_one    it puts 1 into byte 8 of the record (stores 1, or adds 1 to it)
    """
    reg = {0: ("n", 0), 4: ("rec", 0)}
    calls, always, dispatch, refs, to_one = [], [], [], set(), False
    reach = start  # the furthest address a branch so far may jump to
    returned, dead, jump, coming = False, False, None, {}
    for i, w in enumerate(words):
        pc = start + 4 * i
        if pc in coming:
            ways = coming.pop(pc) + ([] if dead else [reg])
            reg, dead = {}, False
            for r, v in ways[0].items():
                all_v = [x.get(r) for x in ways]
                if all(x == v for x in all_v):
                    reg[r] = v
                elif all(x and x[0] == "entry" for x in all_v):  # a routine taken from one table or another
                    reg[r] = ("entry", frozenset().union(*(x[1] for x in all_v)))
                elif all(all_v) and {("n", 1), ("next",)} & set(all_v):  # 1 on one of the ways: enough for to_one
                    reg[r] = ("next",)
        op, rs, rt, rd = w >> 26, w >> 21 & 31, w >> 16 & 31, w >> 11 & 31
        low, imm = w & 0xFFFF, (w & 0xFFFF) - (w >> 15 & 1) * 0x10000
        a, b = reg.get(rs), reg.get(rt)
        dest, value = rt, None
        if op >= 32 and a and a[0] in ("n", "slot"):
            refs.add(a[1] + imm & 0xFFFFFFFF)
        if op == 3:
            target = 0x80000000 | (w & 0x3FFFFFF) << 2
            calls.append(target)
            if reach <= pc and not returned:
                always.append(target)
        if op in (1, 4, 5, 6, 7) and not (op == 4 and rs == rt == 0 and imm < 0):
            reach = max(reach, pc + 4 + 4 * imm)
        if op == 2:
            reach = max(reach, 0x80000000 | (w & 0x3FFFFFF) << 2)
        turn = (pc + 4 + 4 * imm, op == 4 and rs == rt == 0) if op in (1, 4, 5, 6, 7) else \
            (0x80000000 | (w & 0x3FFFFFF) << 2, True) if op == 2 else (None, True) if op == 0 and w & 63 == 8 else None
        if op == 0 and w & 63 == 9 and a and a[0] == "entry":
            dispatch += [x for x in a[1] if x[1] is not None]
        if op == 0 and w & 63 == 8:
            returned = True
        if op == 0 and w & 63 in (0x21, 0x25, 0) and w:
            dest = rd
            if w & 63 == 0:
                value = ("index", b[1]) if b and b[0] == "byte" and w >> 6 & 31 == 2 else None
            elif rt == 0 or rs == 0:
                value = b if rs == 0 else a
            elif a and b and {a[0], b[0]} == {"n", "index"}:
                n, x = (a, b) if a[0] == "n" else (b, a)
                value = ("slot", n[1], x[1])
            elif w & 63 == 0x21 and "n" in (a and a[0], b and b[0]) and not (a and b):
                value = ("slot", (a or b)[1], None)
        elif op == 0:
            dest = rd
        elif op == 15:
            value = ("n", low << 16)
        elif op in (8, 9, 13):
            if a and a[0] in ("n", "rec"):
                value = (a[0], a[1] + (low if op == 13 else imm))
                if a[0] == "n":
                    refs.add(value[1])
            elif a and a == ("byte", 8) and imm == 1:
                value = ("next",)
        elif op == 12 and a and low == 0xFF and a[0] in ("byte", "next"):
            value = a
        elif op in (32, 36) and a and a[0] == "rec":
            value = ("byte", a[1] + imm)
        elif op == 35 and a and a[0] == "slot":
            value = ("entry", frozenset({(a[1] + imm & 0xFFFFFFFF, a[2])}))
        elif op in (40, 41, 43):
            if a == ("rec", 8 - imm) and b in (("n", 1), ("next",)):
                to_one = True
            dest = None
        elif op in (1, 2, 3, 4, 5, 6, 7):
            dest = None
        if dest:
            reg.pop(dest, None)
            if value:
                reg[dest] = value
        before = words[i - 1] if i else 0
        if before >> 26 == 3 or before >> 26 == 0 and before & 63 == 9:
            for r in (*range(1, 16), 24, 25):  # the call's delay slot is done: what it may change goes
                reg.pop(r, None)
        if jump:  # the branch before this delay slot goes now
            if jump[0] and jump[0] > pc:
                coming.setdefault(jump[0], []).append(dict(reg))
            dead = jump[1]
        jump = turn
    return dict(calls=set(calls), always=set(always), dispatch=set(dispatch),
                refs=refs, to_one=to_one)


def frees(program, function, free, seen=()):
    """Whether every path through a function calls free, itself or in a stage function it calls."""
    if function not in program.functions or function in seen:
        return function == free
    always = program.scan(function)["always"]
    return free in always or any(frees(program, f, free, (*seen, function)) for f in always)


def mode_tables(root, rows):
    """{(archive, entry function, pool): {"modes": (table, [(function, word)]), "actions": ...}}"""
    syms, out = symbols(root), {}
    for row in rows:
        program, key = programs(root)[row["archive"]], (row["archive"], row["entry"], row["pool"])
        if key in out or row["entry"] not in program.functions:
            continue
        def behind(function, byte):
            found = {t for t, b in program.scan(function)["dispatch"] if b == byte}
            inside = [t for t in found if program.base <= t < program.end - 3 and not t & 3]
            return (inside[0], program.table(inside[0], program.stops)) if len(inside) == 1 else None

        out[key] = {"modes": None, "actions": None}
        found = behind(row["entry"], 8)
        if not found or not found[1]:
            continue
        table, functions = found
        entries, free = [], syms[FREE[row["pool"]]]
        look = [program.scan(f) if f in program.functions else None for f in functions[:3]] + [None] * 3
        init = bool(look[0]) and (look[0]["to_one"] or syms["Obj_model_set"] in look[0]["calls"])
        for i, function in enumerate(functions):
            word = f"mode{i}"
            if i == 0 and init:
                word = "init"
            elif i == 1 and init and look[0]["to_one"] and look[1] and not frees(program, function, free):
                word = "play"
            elif i == 2 and function and frees(program, function, free):
                word = "free"
            entries.append((function, word))
        out[key]["modes"] = table, entries
        if len(entries) > 1 and entries[1][1] == "play":
            found = behind(entries[1][0], 9)
            if found and found[1]:
                out[key]["actions"] = found[0], [(f, f"act{i}") for i, f in enumerate(found[1])]
    return out


# ---- naming ----------------------------------------------------------------------------------

def same_c(git):
    """{(archive, function name): group number}, by the project's own grouping (./mml polish copies)."""
    base, _, _, audit = polish.inputs(git)
    read = copies.base_text(git, base)
    return {(row["archive"], row["name"]): i
            for i, group in enumerate(copies.groups(audit, read, copies.own_names(read)))
            for row, _ in group}


def townspeople(root, rows, tables, same):
    """The entries of the townsperson code: {(archive, entry)}.

    Its mark is the routine at mode 0. Take the entries that serve MANY kinds or more, and the
    C that most stages have at mode 0 behind them. Every actor entry with that C is one."""
    kinds, marks = serves(rows), collections.defaultdict(set)

    def mark(archive, entry, pool):
        found = tables.get((archive, entry, pool), {}).get("modes")
        return found and same.get((archive, programs(root)[archive].functions.get(found[1][0][0])))
    for (archive, entry, pool), served in kinds.items():
        if pool == "actor" and len(served) >= MANY and mark(archive, entry, pool) is not None:
            marks[mark(archive, entry, pool)].add(archive)
    if not marks:
        return set()
    best = max(marks, key=lambda g: len(marks[g]))
    return {(a, e) for a, e, p in kinds if p == "actor" and mark(a, e, p) == best}


def serves(rows):
    """{(archive, entry, pool): sorted [(kind, routine)]}, one for each kind: its lowest routine."""
    found = collections.defaultdict(dict)
    for r in rows:
        kinds = found[r["archive"], r["entry"], r["pool"]]
        kinds[r["kind"]] = min(kinds.get(r["kind"], 999), r["routine"] or 0)
    return {k: sorted(v.items()) for k, v in found.items()}


def names(root, rows, tables, same):
    """Candidates and what no rule names: ([dict(archive, address, old, new, what, sure, sort)], problems)."""
    found, problems = [], []
    town = townspeople(root, rows, tables, same)
    texture = {(r["archive"], r["pool"], r["kind"]): r["textures"] for r in rows}

    def add(archive, address, new, what, sure, sort):
        program = programs(root)[archive]
        old = program.functions.get(address) if sort not in ("kind table", "table") else program.data_name(address)
        found.append(dict(archive=archive, address=address, old=old or f"func_{address:08X}", new=new,
                          what=what.replace(",", ""), sure=sure, sort=sort))

    for archive, program in programs(root).items():
        number = int(archive[2:4], 16)
        for table, (new, what) in STAGE_ENTRIES.items():
            add(archive, main_words(root, table + 4 * number)[0], new,
                f"{what}: main program table 0x{table:08X} entry 0x{number:02X}", "yes", "stage entry")
        for slot, (pool, prefix, _) in POOLS.items():
            add(archive, program.kind_tables[slot], f"Stage_{prefix.lower()}_tbl",
                f"Kind table of the {pool} pool: set at 0x{slot:08X}", "yes", "kind table")

    for (archive, entry, pool), kinds in serves(rows).items():
        if entry in MAIN:
            continue
        (kind, routine), prefix = kinds[0], PREFIX[pool]
        listing = " ".join(f"{k:02X}" for k, _ in kinds)
        if (archive, entry) in town:
            name, sure, of = "Npc", "guess", f"the townsperson code (actor kinds {listing})"
        elif len(kinds) >= MANY:
            old = programs(root)[archive].functions[entry]
            behind = tables[archive, entry, pool]["modes"]
            problems.append((archive, old, f"serves {len(kinds)} {pool} kinds ({listing}) and is not the townsperson code"
                             + (f"; the {len(behind[1])} modes behind it are not named either" if behind else "")))
            continue
        else:
            name, sure = f"{prefix}{kind:02X}" + (f"_r{routine}" if routine else ""), "yes"
            of = f"{pool} kind 0x{kind:02X}" + (f" (routine {routine})" if pool in LISTED else "")
        what = f"Entry of {of}: Stage_{prefix.lower()}_tbl entry 0x{kind:02X}"
        if name != "Npc":
            what += f". Also kinds {listing[3:]}" if len(kinds) > 1 else ""
            shown = texture[archive, pool, kind]
            what += f". Texture {' '.join(shown)}" if shown else ""
        add(archive, entry, f"{name}_main", what, sure, "entry")
        for sort, short, byte in (("modes", "mode", 8), ("actions", "act", 9)):
            behind = tables.get((archive, entry, pool), {}).get(sort)
            if not behind:
                continue
            table, entries = behind
            add(archive, table, f"{name}_{short}_tbl", f"{short.capitalize()} table of {of}: indexed by byte {byte}",
                sure, "table")
            for i, (function, word) in enumerate(entries):
                if function and function not in MAIN:
                    add(archive, function, f"{name}_{word}",
                        f"{'Mode' if byte == 8 else 'Action'} {i} of {of}: {name}_{short}_tbl entry {i}", sure, sort[:-1])

    for number, address in enumerate(scene_table(root)):
        if address in MAIN or not address:
            continue
        starts = [a for a, p in programs(root).items() if address in p.functions]
        proven = [a for a in starts if number in started(programs(root)[a].c)]
        for archive in proven:
            add(archive, address, f"Scene{number:02X}_main",
                f"Scene 0x{number:02X}: Sce_event_tbl entry 0x{number:02X}; this stage starts it by number", "yes", "scene")
        if not proven:
            problems.append(("rock_neo", f"Sce_event_tbl entry 0x{number:02X}", f"scene owner not proven: 0x{address:08X} "
                             f"starts a function in {' '.join(starts) or 'no stage'} and none starts the scene by a plain number"))
    return found, problems


def scene_table(root):
    """The routine of each scene number. The table ends at the first word that is neither 0 nor code."""
    out = []
    while (value := main_words(root, SCENES + 4 * len(out))[0]) in MAIN or value == 0 or 0x80100000 <= value < 0x80140000:
        out.append(value)
    return out


def started(c):
    """Scene numbers a program's C passes to Sce_event_start as a plain number."""
    return {int(n, 0) for n in re.findall(r"\bSce_event_start\)?\s*\(\s*(0[xX][0-9A-Fa-f]+|\d+)\s*\)", c)}


# ---- checking --------------------------------------------------------------------------------

def taken_names(root):
    """Every word of the C, the headers and the register, by its lower-case form."""
    out = collections.defaultdict(set)
    for folder in ("src", "include", "names"):
        for path in (root / folder).rglob("*"):
            if path.is_file():
                for word in set(WORD.findall(path.read_text(errors="replace"))):
                    out[word.lower()].add(word)
    return out


def check(found, problems, taken, present):
    """(names that pass, problems). present: {archive: words of its C}. taken: see taken_names.

    The same C can be the entry of two kinds, in one stage or in two (the one line that calls
    through a table). Each place keeps the row its own table proves: ./mml names gives no
    name to a copy of a C that rows name two ways."""
    problems, place = list(problems), collections.defaultdict(list)
    for r in found:
        place[r["archive"], r["address"]].append(r)
    good = []
    for (archive, _), rows in place.items():
        if len({r["new"] for r in rows}) > 1:
            problems.append((archive, rows[0]["old"], "would get two names: " + " ".join(sorted({r["new"] for r in rows}))))
        else:
            good.append(rows[0])

    def drop(bad):
        nonlocal good
        for r in good:
            if bad.get(id(r)):
                problems.append((r["archive"], r["old"], bad[id(r)]))
        good = [r for r in good if id(r) not in bad]

    bad = {}
    for r in good:
        if not ADDRESSED.match(r["old"]):
            bad[id(r)] = None  # it has a name already: nothing to propose, and nothing wrong
        elif r["old"] not in present[r["archive"]]:
            bad[id(r)] = f"not in this archive's C under that spelling (would be {r['new']})"
        elif taken.get(r["new"].lower()):
            bad[id(r)] = f"{r['new']} exists already as {' '.join(sorted(taken[r['new'].lower()]))}"
    drop({i: p for i, p in bad.items()})
    by_new = collections.defaultdict(list)
    for r in good:
        by_new[r["archive"], r["new"].lower()].append(r)
    drop({id(r): f"{r['new']} would name {len(rows)} things here: {' '.join(sorted(x['old'] for x in rows))}"
          for rows in by_new.values() if len(rows) > 1 for r in rows})

    return good, problems


# ---- families --------------------------------------------------------------------------------

def edges(program, function):
    """What a function leads to: [(function, how)], tables first, then calls, then other data."""
    seen, out = program.scan(function), []
    name = program.functions[function]
    byte_of = dict(seen["dispatch"])
    kinds = {8: "mode table", 9: "action table"}
    own = set(program.kind_tables.values())
    data = []
    for ref in sorted(seen["refs"] | set(byte_of)):
        if ref in program.functions:
            data.append((ref, f"address taken by {name}"))
        elif program.starts[-1] < ref < program.end and not ref & 3 and ref not in own:
            if ref in byte_of:
                label = kinds.get(byte_of[ref], f"table by byte 0x{byte_of[ref]:X}")
                out += [(f, f"{label} 0x{ref:08X} entry {i}")
                        for i, f in enumerate(program.table(ref, program.stops)) if f in program.functions]
            todo, done = [ref], {ref}
            while todo:  # the datum, and the data it points at
                at = todo.pop(0)
                i = bisect.bisect_right(program.stops, at)
                stop = min(program.stops[i] if i < len(program.stops) else program.end, program.end)
                for value in (program.word(a) for a in range(at, stop - 3, 4)):
                    if value in program.functions:
                        data.append((value, f"in data 0x{at:08X} named by {name}"))
                    elif program.starts[-1] < value < program.end and not value & 3 and value not in done | own:
                        done.add(value)
                        todo.append(value)
    out += [(f, f"called by {name}") for f in sorted(seen["calls"]) if f in program.functions]
    return out + data


def reached(program, roots, steps):
    """{function: how} for everything a family's roots lead to, by the fewest steps."""
    found, todo = dict(roots), list(roots)
    while todo:
        at = todo.pop(0)
        if at not in steps:
            steps[at] = edges(program, at)
        for function, how in steps[at]:
            if function not in found:
                found[function] = how
                todo.append(function)
    return found


def families(root, rows, tables, same):
    """One row for each function: archive, function, family, how, near."""
    town, reach, steps = townspeople(root, rows, tables, same), {}, collections.defaultdict(dict)
    served = serves(rows)
    all_programs = programs(root)
    for archive, program in all_programs.items():
        roots = collections.defaultdict(dict)
        for (where, entry, pool), kinds in served.items():
            if where != archive or entry not in program.functions:
                continue
            kind, routine = kinds[0]
            family = "npc" if (archive, entry) in town else f"{pool} 0x{kind:02X}" + (f" r{routine}" if routine else "")
            roots[family][entry] = "entry" + (" of kinds " + " ".join(f"{k:02X}" for k, _ in kinds) if len(kinds) > 1 else "")
        entries = {main_words(root, t + 4 * int(archive[2:4], 16))[0]: f"entry (main table 0x{t:08X})" for t in STAGE_ENTRIES}
        check_entry = main_words(root, 0x80088FA8 + 4 * int(archive[2:4], 16))[0]
        found = {f: reached(program, r, steps[archive]) for f, r in roots.items()}
        found["area routines"] = {f: how for f, how in reached(program, {check_entry: ""}, steps[archive]).items()
                                  if f != check_entry}
        before = {f: how for f, how in entries.items() if f != check_entry}
        found["stage entries"] = {**reached(program, before, steps[archive]), check_entry: entries[check_entry]}
        reach[archive] = found

    def open_at(archive, address):
        return address in all_programs[archive].functions and not any(address in f for f in reach[archive].values())
    for number, address in enumerate(scene_table(root)):
        if not address or address in MAIN:
            continue
        starts = [a for a, p in all_programs.items() if address in p.functions]
        proven = [a for a in starts if number in started(all_programs[a].c)]
        how = f"Sce_event_tbl entry 0x{number:02X}"
        if not proven:
            proven = [a for a in starts if open_at(a, address)]
            how += "; no other stage has an unclaimed function there"
            if len({a[:4] for a in proven}) != 1:
                continue
        for archive in proven:
            reach[archive][f"scene 0x{number:02X}"] = reached(all_programs[archive], {address: how}, steps[archive])

    out = []
    for archive, program in all_programs.items():
        near = ""
        for function in program.starts:
            by = [f for f in reach[archive] if function in reach[archive][f]]
            family = by[0] if len(by) == 1 else "shared" if by else "unreached"
            how = reach[archive][family][function] if len(by) == 1 else ", ".join(sorted(by))
            out.append((archive, program.functions[function], family, how, near))
            near = family if len(by) == 1 else near
    return out


# ---- writing ---------------------------------------------------------------------------------

def kind_lines(rows, root, same):
    where, shared = collections.defaultdict(set), serves(rows)
    code = {id(r): same.get((r["archive"], programs(root)[r["archive"]].functions.get(r["entry"]))) for r in rows}
    for r in rows:
        where[r["pool"], r["kind"], r["routine"], code[id(r)]].add(r["archive"][:4])
    for r in rows:
        note = [f"routine {r['routine']} (byte 4)"] if r["routine"] is not None else []
        others = where[r["pool"], r["kind"], r["routine"], code[id(r)]] - {r["archive"][:4]}
        if others and code[id(r)] is not None:
            note.append("same code in " + " ".join(sorted(others)))
        also = [f"{k:02X}" for k, _ in shared[r["archive"], r["entry"], r["pool"]] if k != r["kind"]]
        if also:
            note.append("entry shared with kinds " + " ".join(also))
        if r["variants"]:
            note.append("model variants " + " ".join(f"{v:02X}" for v in r["variants"]))
        if r["textures"]:
            note.append("texture " + " ".join(t + ".TIM" for t in r["textures"]))
        yield dict(r, note="; ".join(note))


def write(path, header, rows):
    with open(path, "w", newline="") as stream:
        out = csv.writer(stream, lineterminator="\n")
        out.writerow(header)
        out.writerows(rows)


def kinds(args, git):
    root = ROOT
    out = Path(args.list) if args.list else STATE / "kinds"
    out.mkdir(parents=True, exist_ok=True)
    rows, same = read_tables(root), same_c(git)
    tables = mode_tables(root, rows)
    found, problems = names(root, rows, tables, same)
    good, problems = check(found, problems, taken_names(root), {a: x.words for a, x in programs(root).items()})
    write(out / "kinds.csv", ["archive", "pool", "kind", "entry", "table", "note"],
          [(r["archive"], r["pool"], f"0x{r['kind']:02X}", f"0x{r['entry']:08X}", f"0x{r['table']:08X}", r["note"])
           for r in [*kind_lines(rows, root, same), *main_kinds(root)]])
    good.sort(key=lambda r: (r["archive"], r["address"]))
    write(out / "table-names.csv", ["archive", "old", "new", "what", "sure"],
          [[r[k] for k in ("archive", "old", "new", "what", "sure")] for r in good])
    write(out / "conflicts.csv", ["archive", "old", "problem"], sorted(problems))
    write(out / "families.csv", ["archive", "function", "family", "how", "near"], families(root, rows, tables, same))
    named = sum(1 for r in found if not ADDRESSED.match(r["old"]))
    print(f"{len(rows):,} table entries in {len(programs(root))} stage programs. The tables prove {len(found):,} names: "
          f"{named:,} are applied, {len(good):,} are new, {len(problems):,} need a reader.")
    for sort, n in collections.Counter(r["sort"] for r in good).most_common():
        print(f"  {n:5,} {sort}")
    print(f"Written to {out}: kinds.csv, table-names.csv (rows for names/tables.csv), conflicts.csv, families.csv")
    return 0

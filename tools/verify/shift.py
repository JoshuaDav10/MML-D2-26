"""Prove that code and data can move.

    ./mml shift                 check, then build and check every kind of shifted game
    ./mml shift --plan start    only one kind (start, middle, every)
    ./mml shift --disc          also write a disc image of each, to play it
    ./mml shift --plant         break it on purpose and see that the checks notice

It builds the game once as it is and links it with all relocations kept. A relocation is the
linker's note that a word holds an address. Two checks follow:

1. Nothing unnamed. A word that looks like an address inside a program but has no relocation would
   keep its old value when something moves. Such words are errors, except the ones listed in
   config/lookalikes.us.txt: colours, sizes and other numbers that only look like it.
2. Everything follows. Empty space is put into every program, all are built again, and the two
   builds are compared word by word: every address has to point to the same thing as before, and
   every other word has to be the same.

Neither says that the game plays. For that, build the discs and play them. See docs/SHIFTING.md."""

import bisect
import collections
import os
import re
import shutil
import struct
import subprocess as sp
import tempfile
from pathlib import Path

import addresses
import disc
import reach

LOOKALIKES = "config/lookalikes.us.txt"
TOGETHER = "config/together.us.txt"
MAIN = addresses.MAIN
R_32, R_26, R_HI, R_LO, R_GP = 2, 4, 5, 6, 7
RANGES = [(addresses.MAIN_START, addresses.MAIN_END), *addresses.LIMITS.items()]
LIBRARY = "psxsdk/code"  # the object with the code of Sony's library
PLANS = ("start", "middle", "every")
PAD_FUNCTION = 'void Shift_pad_%d(void) { __asm__ volatile(".space 8"); }\n'
PAD_FUNCTION_SIZE = 16
MARKERS = re.compile(r"(_START|_END|_SIZE|_VRAM|_bin|_s|\.top)$|^(\$|\.|_gp|gcc2_|__gnu|game_bss|chunk_)")


def register(sub):
    p = sub.add_parser("shift", help="prove that code and data can move, and build shifted games")
    p.add_argument("--plan", choices=PLANS, action="append", help="which kind of shift (default: all)")
    p.add_argument("--disc", action="store_true", help="write a disc image of each shifted game")
    p.add_argument("--plant", action="store_true", help="plant mistakes and check that they are found")
    p.add_argument("-j", "--jobs", type=int, default=min(os.cpu_count() or 1, 6))


# ---- one linked program -----------------------------------------------------------------------


class Program:
    """A program linked with its relocations kept."""

    def __init__(self, elf, link_map, objects):
        from elftools.elf.elffile import ELFFile  # here, so that ./mml setup starts without it
        e = ELFFile(elf)
        sections = list(e.iter_sections())
        table = list(e.get_section_by_name(".symtab").iter_symbols())
        body = max((s for s in sections if s["sh_addr"] >= 0x80000000), key=lambda s: s["sh_size"])
        self.start, self.data = body["sh_addr"], body.data()
        self.end = self.start + len(self.data)
        self.relocations = collections.defaultdict(list)
        rel = e.get_section_by_name(".rel" + body.name)
        for r in rel.iter_relocations() if rel else ():
            s = table[r["r_info_sym"]]
            self.relocations[r["r_offset"]].append((r["r_info_type"], s.name, s["st_shndx"] == "SHN_ABS", s["st_value"]))
        self.symbols = {s.name: s["st_value"] for s in table if s.name and s["st_shndx"] != "SHN_UNDEF"}
        self.fixed = {s.name for s in table if s.name and s["st_shndx"] == "SHN_ABS"}
        self.gp = self.symbols.get("_gp", 0)
        self.pieces = pieces(link_map, self.start, self.end)
        self.labels = {n: self.symbols[n] for n in objects if n in self.symbols}
        section = body.name[1:]
        self.code = self.symbols[section + "_TEXT_START"], self.symbols[section + "_TEXT_END"]

    def word(self, address):
        return struct.unpack_from("<I", self.data, address - self.start)[0]

    def __contains__(self, address):
        return self.start <= address < self.end


def pieces(link_map, start, end):
    """{(object, section, n): address} of everything the linker placed, from its map."""
    found, count = {}, collections.Counter()
    # A long section name stands on a line of its own
    text = re.sub(r"(?m)^( \.[\w.]+)\n +0x", r"\1 0x", link_map.read_text())
    for m in re.finditer(r"(?m)^ (\.[\w.]+|COMMON) +0x([0-9a-f]+) +0x([0-9a-f]+) (build/\S+)$", text):
        address, size = int(m[2], 16) & 0xFFFFFFFF, int(m[3], 16)
        if size and start <= address < end:
            key = m[4], m[1]
            found[(*key, count[key])] = address
            count[key] += 1
    return found


def link(tree, base, out):
    """Link once more with relocations kept, from the objects of a finished build."""
    names = f"build/{base}.names.ld"
    command = ["mipsel-elf-ld", "-q", "-o", out, "-Map", f"{out}.map", "-T", f"{base}.ld", "-T", names]
    done = sp.run([*command, "--no-check-sections", "-nostdlib"], cwd=tree, capture_output=True, text=True)
    if done.returncode:
        raise ValueError(f"{base} does not link:\n{done.stderr[-2000:]}")
    script = (tree / f"{base}.ld").read_text()
    objects = [o for o in dict.fromkeys(re.findall(r"build/[^\s(]+\.o(?=\()", script)) if (tree / o).exists()]
    return Program(open(out, "rb"), Path(f"{out}.map"), addresses.defined_in(objects, tree))


def programs(tree):
    """{program: base name of its files}. The main program first."""
    found = {MAIN: MAIN}
    for folder in sorted((tree / "src").glob("*/ovl*")):
        found[folder.parent.name] = f"{folder.parent.name}.{folder.name}"
    return found


def load(tree):
    with tempfile.TemporaryDirectory(prefix="mml-link-") as tmp:
        return {p: link(tree, base, f"{tmp}/{p}.elf") for p, base in programs(tree).items()}


# ---- check 1: nothing unnamed -------------------------------------------------------------------


def movable(value):
    return any(a <= value < b for a, b in RANGES)


def unnamed(p):
    """[(address, value)] of the words that look like an address and have no relocation."""
    found = []
    starts = set(p.symbols.values())
    known = {}  # register: upper half it was loaded with
    text, end = p.code
    for at in range(text, end, 4):
        if at in starts:
            known = {}
        if at in p.relocations:
            word = p.word(at)
            known.pop(word >> 16 & 31, None)
            if word >> 26 == 15:
                known[word >> 16 & 31] = None  # the upper half has a name, so the lower needs one
            continue
        word = p.word(at)
        op, rs, rt, low = word >> 26, word >> 21 & 31, word >> 16 & 31, word & 0xFFFF
        signed = low - 0x10000 if low & 0x8000 else low
        if op in (2, 3):
            found.append((at, 0x80000000 | (word & 0x3FFFFFF) << 2))
        elif op == 15:
            known[rt] = low << 16
        elif rs in known and (op in (8, 9, 13) or op >= 32):
            if known[rs] is None:
                found.append((at, low))
            else:
                value = known[rs] | low if op == 13 else known[rs] + signed & 0xFFFFFFFF
                if movable(value):
                    found.append((at, value))
        if op >= 8 and op != 15 and op < 40:
            known.pop(rt, None)
        elif op == 0:
            known.pop(word >> 11 & 31, None)
    for at in [*range(p.start, text, 4), *range(end, p.end - 3, 4)]:
        if at not in p.relocations and movable(p.word(at)):
            found.append((at, p.word(at)))
    return found


def read_lookalikes(path):
    """{program: {(name, offset): value}}"""
    found = collections.defaultdict(dict)
    for number, line in enumerate(path.read_text().splitlines(), 1):
        parts = line.split("#")[0].split()
        if parts:
            m = re.fullmatch(r"(\w+)(?:\+0x([0-9a-f]+))?", parts[1]) if len(parts) == 3 else None
            if not m:
                raise ValueError(f"{path.name}, line {number}: cannot read {line!r}")
            found[parts[0]][m[1], int(m[2] or "0", 16)] = int(parts[2], 16)
    return found


def check_unnamed(all_programs, allowed):
    """The words of check 1 that are not listed. The list goes by name, so it holds in changed programs too."""
    bad, used = [], 0
    for name, p in all_programs.items():
        for at, value in unnamed(p):
            if allowed.get(name, {}).get(place_in(p, at)) == value:
                used += 1
            else:
                bad.append(f"{name} {at:08X}: {value:#010x} in {near(p, at)}")
    return bad, used


def place_in(p, address):
    """(name, offset) of an address."""
    at = max((v for v in p.labels.values() if v <= address), default=p.start)
    return min((n for n, v in p.labels.items() if v == at), default=f"{p.start:08X}"), address - at


def near(p, address):
    name, offset = place_in(p, address)
    return name + (f" + {offset:#x}" if offset else "")


def check_pins(all_programs, listed):
    """Names that one program takes from another have to be where that program really has them.
    listed: what addresses.read_names gives."""
    lines, given, dead = listed
    main, bad = all_programs[MAIN], []
    inside = {}  # a place inside something: the linker works it out, if no address is written there
    for line in lines:
        name, expression = (x.strip(" ;") for x in line.split("=", 1))
        inside[name] = not any(movable(int(n, 16)) for n in re.findall(r"0x([0-9A-Fa-f]+)", expression))
    for name, p in all_programs.items():
        used = {(n, v) for rows in p.relocations.values() for _, n, fixed, v in rows if fixed}
        for n, value in sorted(used):
            if not movable(value) or n in dead:
                continue
            if name != MAIN:
                real = main.symbols.get(n)
            elif n in inside:
                real = value if inside[n] else None
            else:
                owner, function = given[n][:2] if n in given else n.split(".", 1) if "." in n else (None, None)
                real = all_programs[owner].symbols.get(function) if owner else None
            if real != value:
                bad.append(f"{name}: {n} is {value:#010x}, but it is really " + (f"at {real:#010x}" if real else "nowhere"))
    return bad


# ---- check 2: everything follows ----------------------------------------------------------------


class Moves:
    """Where each place of the first build is in the second."""

    def __init__(self, old, new):
        steps = {}
        for a, b in ((old.pieces, new.pieces), (old.labels, new.labels)):
            for key, at in a.items():
                if key not in b:
                    raise ValueError(f"{key} is missing in the shifted build.")
                if at in old:
                    steps[at] = b[key]
        self.old, self.new = sorted(steps), [steps[k] for k in sorted(steps)]

        if self.old[0] != old.start:
            raise ValueError(f"The linker's map does not say what is at {old.start:08X}.")

    def __call__(self, address):
        i = bisect.bisect(self.old, address) - 1
        return address if i < 0 else self.new[i] + address - self.old[i]


# A table whose first entry is number 0x80 is used as its name minus 0x80 entries plus the number.
# So an address this far before a name leads into the table all the same.
HIGHER = 0x100


def values(p):
    """{address: value} of every relocated word: the address that it stands for."""
    found, high = {}, {}
    for at in sorted(p.relocations):
        for kind, name, _, _ in p.relocations[at]:
            word = p.word(at)
            low = word & 0xFFFF
            signed = low - 0x10000 if low & 0x8000 else low
            if kind == R_32:
                found[at] = word
            elif kind == R_26:
                found[at] = 0x80000000 | (word & 0x3FFFFFF) << 2
            elif kind == R_GP:
                found[at] = p.gp + signed
            elif kind == R_HI:
                high[name] = low << 16
            elif kind == R_LO and name.endswith(".top"):
                high[name[:-4]] = low << 16
            elif kind == R_LO and name in high:
                found[at] = high[name] | low if word >> 26 == 13 else high[name] + signed & 0xFFFFFFFF
    return found


def follow(name, old, new, moves, listed):
    """Compare one program of both builds. Returns (mistakes, words that moved, addresses that changed)."""
    here, bad = moves[name], []
    before, after = values(old[name]), values(new[name])
    a, b = old[name], new[name]
    changed = 0

    def place(value):
        """All right places for an address. The end of one thing is also the start of the next."""
        owner = name if value in a or value == a.end else MAIN if value in old[MAIN] else None
        if owner is None:
            owners = [q for q in moves if name == MAIN and q != MAIN and value in old[q]]
            return {moves[q](value) for q in owners} or {value}
        return {moves[owner](value), moves[owner](value - 1) + 1}

    def elsewhere(at):
        """The name of another program's function that this word uses. check_pins looks at its place."""
        for _, n, fixed, _ in a.relocations[at]:
            if fixed and (n in listed[1] or n in listed[2] or name == MAIN and "." in n and not n.endswith(".top")):
                return n
        return None

    free = range(a.symbols.get("game_bss_end", 0), addresses.MAIN_END) if name == MAIN else ()
    for at in range(a.start, a.end - 3, 4):
        if at in free:
            continue
        to = here(at)
        if at in before:
            if to not in after:
                bad.append(f"{name} {at:08X}: the address in {near(a, at)} lost its name")
            elif before[at] == a.gp and any(n == "_gp" for _, n, _, _ in a.relocations[at]):
                if after[to] != b.gp:  # gp is a distance from the small variables, not a place
                    bad.append(f"{name} {at:08X}: gp is not loaded with its new value")
            elif (n := elsewhere(at)) and after[to] - b.symbols[n] == before[at] - a.symbols[n]:
                pass
            elif (base := a.relocations[at][0][3]) - before[at] >= HIGHER and not n:
                if after[to] - before[at] not in {q - base for q in place(base)}:
                    bad.append(f"{name} {at:08X}: {near(a, at)} did not move with its table, {base:08X}")
            elif n or after[to] not in place(before[at]):
                bad.append(f"{name} {at:08X}: {near(a, at)} pointed to {before[at]:08X} and now to {after[to]:08X}")
            changed += after.get(to) != before[at]
        elif at not in a.relocations and a.word(at) != b.word(to):
            if not (name == MAIN and at in file_rows(a)):
                bad.append(f"{name} {at:08X}: a plain number changed in {near(a, at)}")
    return bad, changed


def file_rows(main):
    at = main.symbols["Cd_file_tbl"]
    return range(at, at + 247 * 12)


# ---- making room ----------------------------------------------------------------------------------


def uses(programs, found):
    """{(program, address): how code and data use it}, for every place in the data.

    one      read or written as a single value
    index    a number that is only known in the running game was added to it: a table
    address  its address is taken
    word     a word in the data points to it
    library  Sony's library uses it"""
    how = collections.defaultdict(set)
    for name, p in programs.items():
        text, end = p.code
        starts = set(p.labels.values())
        library = min((at for (o, *_), at in p.pieces.items() if LIBRARY in o and text <= at < end), default=end)
        summed, held = set(), {}  # registers with a sum in them, and with the address of a name
        for at in range(text, end, 4):
            word = p.word(at)
            op, rs, rt, rd = word >> 26, word >> 21 & 31, word >> 16 & 31, word >> 11 & 31
            if at in starts:
                summed, held = set(), {}
            if at in found[name] and op not in (2, 3, 15):
                place = found[name][at]
                key = name if place in p else MAIN, place
                how[key].add("address" if op in (9, 13) else "index" if rs in summed else "one")
                if at >= library:
                    how[key].add("library")
                if op < 40:
                    summed.discard(rt)
                    held.pop(rt, None)
                if op in (9, 13):
                    held[rt] = key
            elif op == 0:
                if word & 63 in (0x20, 0x21) and rs and rt:
                    for r in (rs, rt):
                        if r in held:
                            how[held[r]].add("index")
                    summed.add(rd)
                else:
                    summed.discard(rd)
                held.pop(rd, None)
            elif 8 <= op < 40:
                summed.discard(rt)
                held.pop(rt, None)
        for at, place in found[name].items():
            if not text <= at < end:
                how[name if place in p else MAIN, place].add("word")
    return how


class Neighbours:
    """What has to stay together in the data of each program."""

    def __init__(self, programs, listed, by_hand):
        self.programs, self.inside, self.by_hand = programs, inside_names(listed[0]), by_hand
        self.values = {n: values(p) for n, p in programs.items()}
        self.reach = reach.Reach(programs, self.values, MAIN)
        # Splat also puts a name where a table numbered from a higher number would begin. That is in
        # the middle of something else, and nothing uses it. The programs of the stages have the
        # same addresses, so what one of them uses says nothing about another.
        used = {
            n: {v for at, v in self.values[n].items() if p.relocations[at][0][3] - v < HIGHER}
            | {v for rows in p.relocations.values() for *_, v in rows}
            for n, p in programs.items()
        }
        self.uses = uses(programs, self.values)
        self.used = {n: set().union(*(used[q] for q in self.seen_by(n))) for n in programs}

    def points_to_data(self, name, start, end):
        """Is everything from here to the next name a pointer to data?"""
        p = self.programs[name]
        if p.code[0] <= start < p.code[1] or start % 4 or end - start < 4:
            return False
        for at in range(start, end - 3, 4):
            place = self.values[name].get(at)
            if place is None or p.code[0] <= place < p.code[1]:
                return False
        return True

    def seen_by(self, name):
        """Stage and weapon programs use names of the main program, but not of each other."""
        return list(self.programs) if name == MAIN else [name]

    def spans(self, name):
        p = self.programs[name]
        labels = sorted(set(p.labels.values()))
        found = []
        # 1. An address given as a name and a distance leads to the next name or further.
        # That can be the end of something and not a part of it. The two look the same.
        for q in self.seen_by(name):
            other = self.programs[q]
            for at, value in self.values[q].items():
                for kind, used, fixed, _ in other.relocations[at]:
                    used = self.inside.get(used, used)
                    if kind == R_HI or used not in p.labels or value not in p or (fixed and q == name and used in p.fixed):
                        continue
                    base, owner = p.labels[used], labels[bisect.bisect(labels, value) - 1]
                    if base - value >= HIGHER:
                        continue
                    if owner != base:
                        found.append((min(base, owner), max(base, owner)))
        # 2. Code holds the address of a name and goes on from there
        found += self.reach.spans(name)
        # 3. Nothing uses the name, so whatever uses this place comes from the name before
        found += [(a, b) for a, b in zip(labels, labels[1:]) if b not in self.used[name] and b != p.code[0]]
        # 4. A table, and behind it a name that is only used as a single value. That can be one entry
        # of the table with a name of its own. ST00's walls got wrong colors this way.
        # A table can also be found through a pointer to it: the songs of ST03 lost three rooms.
        table = None
        for a in labels:
            how = self.uses.get((name, a), set())
            if how & {"index", "word"}:
                table = a
            elif how - {"one", "library"}:
                table = None
            elif table is not None and how:
                found.append((table, a))
        # 5. A table of pointers to data, and behind it another one. Texts and scripts jump by number
        # through one long table whose parts have names of their own.
        kinds = [self.points_to_data(name, a, b) for a, b in zip(labels, [*labels[1:], p.end])]
        found += [(a, b) for a, b, x, y in zip(labels, labels[1:], kinds, kinds[1:]) if x and y]
        # 6. The data of Sony's library. It comes from the disc in finished blocks, and where one
        # block ends is not known.
        found += [(a, b) for a, b in zip(labels, labels[1:]) if all("library" in self.uses.get((name, x), ()) for x in (a, b))]
        # 7. Names closer than a word. One can be the other minus one entry, for a list that is counted
        # from 1. The pause menu showed items nobody had this way.
        found += [(a, b) for a, b in zip(labels, labels[1:]) if b - a < 4]
        # 8. The list
        for first, last in self.by_hand.get(name, ()):
            if first not in p.labels or last not in p.labels:
                raise ValueError(f"{TOGETHER}: {name} has no {first if first not in p.labels else last}")
            found.append((p.labels[first], p.labels[last]))
        return [(a, b) for a, b in found if not p.code[0] <= a < p.code[1]]

    def groups(self, name):
        joined = []
        for a, b in sorted(self.spans(name)):
            if joined and a <= joined[-1][1]:
                joined[-1][1] = max(b, joined[-1][1])
            else:
                joined.append([a, b])
        return joined

    def text(self):
        """One line for each group."""
        out = []
        for name, p in self.programs.items():
            for a, b in self.groups(name):
                inside = [min(n for n, v in p.labels.items() if v == at) for at in sorted({v for v in p.labels.values() if a <= v <= b})]
                out.append(f"{name} {a:08X}: {len(inside)} names, " + " ".join(inside))
        return out

    def free_places(self, name):
        """Names in the data where something can be put in front, in address order."""
        p, joined = self.programs[name], self.groups(name)
        starts = [a for a, _ in joined]
        found = {}
        for label, at in p.labels.items():
            if p.code[0] <= at < p.code[1] or at % 4 or at not in p or MARKERS.search(label):
                continue
            i = bisect.bisect_left(starts, at) - 1
            if i < 0 or at > joined[i][1]:
                found[at] = label
        return [found[a] for a in sorted(found)]


def read_together(path):
    """{program: [(first name, last name)]}"""
    found = collections.defaultdict(list)
    for number, line in enumerate(path.read_text().splitlines(), 1):
        parts = line.split("#")[0].split()
        if parts:
            if len(parts) != 3:
                raise ValueError(f"{path.name}, line {number}: cannot read {line!r}")
            found[parts[0]].append((parts[1], parts[2]))
    return found


def inside_names(lines):
    """{name: the name that it is a place in} from the expressions of config/names.us.txt."""
    found = {}
    for line in lines:
        name, expression = (x.strip(" ;") for x in line.split("=", 1))
        m = re.match(r"([A-Za-z_]\w*)", expression)
        if m and not name.endswith(".top"):
            found[name] = m[1]
    return found


def pad_data(folder, wanted):
    """Put empty space in front of names in the data listings. wanted: {name: bytes}. Returns bytes added."""
    added = 0
    for listing in sorted(folder.rglob("*.s")):
        out, changed = [], False
        for line in listing.read_text().split("\n"):
            m = re.match(r"nonmatching (\w+)", line)
            if m and m[1] in wanted and "data" in listing.parts:
                out.append(f".space {wanted[m[1]]}")
                added += wanted[m[1]]
                changed = True
            out.append(line)
        if changed:
            listing.write_text("\n".join(out))
    return added


def functions(text):
    """Offsets in a C file right behind each function."""
    return [m.end() for m in re.finditer(r"(?m)^}\n(?=\n)", text)]


def pad_code(sources, step, first=0):
    """Put a small function behind every `step`th function of the C files. Returns bytes added."""
    added = seen = 0
    for source in sources:
        text = source.read_text()
        cuts = [at for i, at in enumerate(functions(text), seen) if i % step == first % step]
        seen += len(functions(text))
        for n, at in reversed(list(enumerate(cuts))):
            text = text[:at] + "\n" + PAD_FUNCTION % n + text[at:]
        text = text.replace("Shift_pad_", f"Shift_pad_{re.sub(r'[^A-Za-z0-9]', '_', source.stem)}_")
        if cuts:
            source.write_text(text)
            added += len(cuts) * PAD_FUNCTION_SIZE
    return added


def pad_script(script, before, size):
    """Leave `size` bytes free in front of a line of the linker script."""
    text = script.read_text()
    if text.count(before) != 1:
        raise ValueError(f"{script.name} should hold this once: {before.strip()}")
    script.write_text(text.replace(before, f"        . += 0x{size:X};\n{before}"))


def room(p):
    limit = next(b for a, b in RANGES if a == p.start)
    end = p.symbols.get("game_bss_end", p.end)
    return limit - end


def make_room(tree, plan, name, base, neighbours):
    """Add empty space to one program. Returns a line that says how much."""
    folder = tree / "asm" / (MAIN if name == MAIN else base.replace(".", "/", 1))
    source = tree / "src" / (MAIN if name == MAIN else base.replace(".", "/", 1))
    script = tree / f"{base}.ld"
    lines = script.read_text().splitlines(keepends=True)
    section = "main" if name == MAIN else next(m[1] for m in re.finditer(r"(?m)^ *(\w+)_TEXT_START = ", script.read_text()))
    code = [line for line in lines if re.search(r"\.o\(\.text\);", line)]
    p, places = neighbours.programs[name], neighbours.free_places(name)
    left = room(p)
    bss = p.symbols.get("game_bss_start", p.end)
    rows = [n for n in places if p.labels[n] < bss], [n for n in places if p.labels[n] >= bss]
    if plan == "start":
        # Not a multiple of 16, and in the main program big enough to change upper halves too
        size = 0x9014 if name == MAIN else min(left // 4 & ~3, 0x1014)
        pad_script(script, f"        {section}_RODATA_START = .;\n", 0x14)
        pad_script(script, code[0], size)
        first = [n for n in rows[0] if p.labels[n] >= p.code[1]][:1]
        wanted = dict.fromkeys([*first, *rows[1][:1]], 0x14)
        return 0x14 + size + pad_data(folder, wanted)
    if plan == "middle":
        size = 0x4028 if name == MAIN else min(left // 4 & ~7, 0x828)
        if len(code) > 1:
            pad_script(script, code[len(code) // 2], size)
            added = size
        else:
            c = next(iter(sorted(source.glob("*.c"))))
            added = pad_code([c], max(len(functions(c.read_text())), 1), len(functions(c.read_text())) // 2)
        data = [n for n in rows[0] if p.labels[n] >= p.code[1]]
        wanted = {}
        if data:
            wanted[data[len(data) // 2]] = min(size, 0x1008)
        if rows[1]:
            wanted[rows[1][len(rows[1]) // 2]] = 0x1008
        return added + pad_data(folder, wanted)
    # every: behind every function and in front of everything that may be moved by itself
    budget = left * 3 // 4
    sources = sorted(source.glob("*.c"))
    count = sum(len(functions(c.read_text())) for c in sources)
    step = max(1, -(-count * PAD_FUNCTION_SIZE // max(budget // 2, 1)))
    data_step = max(1, -(-len(places) * 8 // max(budget // 2, 1)))
    added = pad_code(sources, step)
    return added + pad_data(folder, dict.fromkeys(places[::data_step], 8))


# ---- the command ------------------------------------------------------------------------------------


def rebuild(tree, env, log, jobs):
    env.run_worker(tree, log, jobs, "--again")


def report(title, bad):
    if bad:
        print(f"FAIL  {title}: {len(bad)}")
        for line in bad[:20]:
            print("      " + line)
        if len(bad) > 20:
            print(f"      and {len(bad) - 20} more")
    return bool(bad)


def check(old, new, listed):
    """Compare two builds of all programs."""
    moves = {name: Moves(old[name], new[name]) for name in old}
    bad, changed = [], 0
    for name in old:
        wrong, count = follow(name, old, new, moves, listed)
        bad += wrong
        changed += count
    return bad, changed


def built_files(tree, disc_folder):
    files = {disc.MAIN: (tree / "build/rock_neo.exe").read_bytes()}
    for original in sorted((disc_folder / "CDDATA/DAT").glob("*.BIN")):
        files[disc.ARCHIVES + original.name] = (tree / "build" / original.name).read_bytes()
    return files


def write_disc(tree, env, folder, track, music):
    table = disc.file_table(tree / "build/rock_neo.elf.unstripped")
    disc.write(track, music, built_files(tree, env.DISC), folder, table)
    listing = addresses.symbols(tree / "build/rock_neo.elf.unstripped")
    (folder / "symbols.txt").write_text("".join(f"{v:08X} {n}\n" for n, v in sorted(listing.items(), key=lambda x: x[1])))


def main(args, git, env):
    track = disc.find_track(None, env.DISC)
    if args.disc and not track.is_file():
        raise ValueError(f"Missing {track}.")
    music = disc.find_music(None, track) if args.disc else None
    folder = env.STATE / "shift"
    folder.mkdir(parents=True, exist_ok=True)
    env.doctor()
    failed = False
    listed = addresses.read_names(env.ROOT / addresses.NAMES)
    by_hand = read_together(env.ROOT / TOGETHER)
    with tempfile.TemporaryDirectory(prefix="mml-shift-", dir=folder) as tmp:
        base = Path(tmp) / "base"
        base.mkdir()
        env.snapshot(base, disc.working_tree(git, env.ROOT))
        env.run_worker(base, folder / "build.log", args.jobs, "--disc")
        old = load(base)
        allowed = read_lookalikes(env.ROOT / LOOKALIKES)
        bad, used = check_unnamed(old, allowed)
        failed |= report("Addresses without a name", bad)
        failed |= report("Names at the wrong place", check_pins(old, listed))
        if not failed:
            words = sum(len(p.relocations) for p in old.values())
            print(f"OK    Nothing unnamed: {words:,} addresses in {len(old)} programs follow the linker, {used} look-alikes are listed.")
        neighbours = Neighbours(old, listed, by_hand)
        joined = neighbours.text()
        (folder / "together.txt").write_text("\n".join(joined) + "\n")
        print(f"      {len(joined)} groups of neighbours have to stay together. They are in", folder / "together.txt")
        if args.plant:
            return plant(base, env, folder, args.jobs, allowed, listed, by_hand) or int(failed)
        for plan in args.plan or PLANS:
            tree = Path(tmp) / plan
            sp.run(["cp", "-a", "--reflink=auto", str(base), str(tree)], check=True)
            added = {n: make_room(tree, plan, n, b, neighbours) for n, b in programs(tree).items()}
            rebuild(tree, env, folder / f"{plan}.log", args.jobs)
            new = load(tree)
            bad, changed = check(old, new, listed)
            wrong = report(f"{plan}: words that did not follow", bad)
            wrong |= report(f"{plan}: names at the wrong place", check_pins(new, listed))
            failed |= wrong
            if not wrong:
                print(f"OK    {plan}: {added[MAIN]:,} bytes added to the main program, {sum(added.values()) - added[MAIN]:,} to the others. {changed:,} addresses changed, all to the right place.")
            if args.disc:
                write_disc(tree, env, folder / plan, track, music)
                print("      Image:", folder / plan / "mml.cue")
            shutil.rmtree(tree)
    return int(failed)


PLANTED = (
    # (what it is, which check finds it, words of the message)
    ("a table entry that is a plain number", "unnamed", "in Moji_var_tbl"),
    ("C that writes an address as a number", "unnamed", "Shift_plant_number"),
    ("an address with a name in its upper half only", "unnamed", "Shift_plant_half"),
    ("a name from another program with a fixed address", "pins", "Plant_pin"),
    ("a word that points to the wrong place after the shift", "follow", "Moji_var_tbl + 0x4"),
)


def plant(tree, env, folder, jobs, allowed, listed, by_hand):
    """Plant one mistake of each kind, shift the game, and see that each one is found."""
    listing = next(f for f in (tree / "asm" / MAIN / "data").glob("*.s") if "glabel Moji_var_tbl" in f.read_text())
    text = listing.read_text()
    start = text.index("glabel Moji_var_tbl")
    # 1. The first entry of a table becomes the number that it stands for
    entry = re.compile(r"/\* \w+ (\w+) (\w{8}) \*/ \.word [A-Za-z]\S*(?: \+ \w+)?").search(text, start)
    value = struct.unpack("<I", bytes.fromhex(entry[2]))[0]
    text = text[: entry.start()] + f"/* */ .word 0x{value:08X}" + text[entry.end() :]
    listing.write_text(text)
    # 2 to 4. A stage program with an address as a number, a half of one, and a name that is pinned wrongly
    source = sorted((tree / "src/ST00").glob("ovl*/*.c"))[0]
    more = (
        "\nextern int Plant_pin;\n"
        "int Shift_plant_number(void) { return *(volatile int *)0x800C1B60 + Plant_pin; }\n"
        "int Shift_plant_half(void) { int v; __asm__(\"lui %0,%%hi(Game_work)\\n\\taddiu %0,%0,0x1234\" : \"=r\"(v)); return v; }\n"
    )
    source.write_text(source.read_text() + more)
    pins = next((tree / "config/overlay/splat.us.ST00").glob("undefined_syms_auto*progbin*"), None) or next(
        (tree / "config/overlay/splat.us.ST00").glob("undefined_syms_auto*PROGBIN*")
    )
    pins.write_text(pins.read_text() + "Plant_pin = 0x800C1B64;\n")
    # The build itself refuses such a pin. Let it through here, to see that the check finds it too.
    names = tree / addresses.NAMES
    names.write_text(names.read_text() + "\ndead Plant_pin\n")
    rebuild(tree, env, folder / "plant.log", jobs)
    old = load(tree)
    neighbours = Neighbours(old, listed, by_hand)
    for name, base in programs(tree).items():
        make_room(tree, "middle", name, base, neighbours)
    # 5. The second entry of the table moves on by one word, in the shifted game only
    text = listing.read_text()
    second = re.compile(r"\.word ([A-Za-z]\S*(?: \+ \w+)?)").search(text, text.index("glabel Moji_var_tbl"))
    listing.write_text(text[: second.end()] + " + 4" + text[second.end() :])
    rebuild(tree, env, folder / "plant.log", jobs)
    new = load(tree)
    found = {"unnamed": check_unnamed(old, allowed)[0], "pins": check_pins(new, listed), "follow": check(old, new, listed)[0]}
    missed = 0
    for what, by, words in PLANTED:
        hits = [line for line in found[by] if words in line]
        missed += not hits
        print(f"{'OK  ' if hits else 'FAIL'}  {'Found' if hits else 'Missed'}: {what}")
        for line in hits[:1]:
            print("      " + line)
    extra = [line for lines in found.values() for line in lines if not any(w in line for *_, w in PLANTED)]
    missed += report("Findings that nobody planted", extra)
    return int(bool(missed))

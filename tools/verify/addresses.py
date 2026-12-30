"""Keep addresses out of the build, so that code and data can move.

The original programs were linked once, and splat reads them as finished bytes. Three things in
its output hold on to the original places. This file replaces each by a name the linker fills in.

1. Tables and Sony's library hold addresses as plain numbers. `after_split` puts the names from
   config/pointers.us.txt into the generated listings.
2. splat's lists of undefined names pin names to addresses, and in a linker script `name = number`
   wins over the function itself. `names` writes the list the linker gets instead: only names that
   nothing in the program defines.
3. The main program's tables call into the stage programs, which are linked later. `entries`
   looks up where those functions ended up. The main program is then linked once more.

What stays fixed on purpose is in docs/SHIFTING.md and include/memory_map.h.

    python tools/verify/addresses.py names rock_neo        before the main program is linked
    python tools/verify/addresses.py entries               after all stage programs are linked
"""

import json
import re
import struct
import subprocess as sp
import sys
from pathlib import Path

MAIN = "rock_neo"
MAIN_CONFIG = "config/splat.us.rock_neo.yaml"
POINTERS = "config/pointers.us.txt"
NAMES = "config/names.us.txt"
FIRST_ENTRIES = "config/generated.entries.us.txt"
ENTRIES = "build/entries.ld"
FILE_TO_MEMORY = 0x8000F800
MAIN_START = 0x80010000
MAIN_END = 0x800D8800  # weapon programs are loaded here
# Where each kind of program is loaded, and the first address after it that is in use
LIMITS = {0x800D8800: 0x800D9B00, 0x80100000: 0x80139F00, 0x801D8000: 0x801E4000}
ENTRY = re.compile(r"^\s*/\* (?:[0-9A-F]+ )?([0-9A-F]{8})(?: [0-9A-F]{8})? \*/\s+(\S.*?)\s*$")
VALUE = re.compile(r"\.(byte|short|word)\s+(\S+)")
PIN = re.compile(r"^\s*([\w.$]+)\s*=\s*(0x[0-9A-Fa-f]+)\s*;", re.M)
REGISTERS = (
    "zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp fp ra"
).split()


class Fixed(ValueError):
    """An address that would not follow when something moves."""


def option(config, name):
    m = re.search(rf"(?m)^\s*{name}:\s*(\S+)", config)
    return m[1] if m else None


def program_of(basename):
    return basename.split(".")[0]


# ---- the lists ------------------------------------------------------------------------------


def read_pointers(path):
    """{program: {address: (kind, target)}} from the list."""
    found = {}
    for number, line in enumerate(path.read_text().splitlines(), 1):
        parts = line.split("#")[0].split()
        if not parts:
            continue
        if len(parts) not in (3, 4) or not re.fullmatch(r"[0-9A-F]{8}", parts[1]):
            raise ValueError(f"{path.name}, line {number}: cannot read {line!r}")
        program, address, target = parts[0], int(parts[1], 16), parts[2]
        count = int(parts[3][1:]) if len(parts) == 4 else 1
        m = re.fullmatch(r"%(\w+)\((.+)\)", target)
        kind, name = (m[1], m[2]) if m else ("word", target)
        for i in range(count):
            place = found.setdefault(program, {})
            if address + 4 * i in place:
                raise ValueError(f"{path.name}, line {number}: {address + 4 * i:08X} is listed twice")
            place[address + 4 * i] = kind, name
    return found


def read_names(path):
    """(lines for the linker, {name: (program, function, original address)}, names that lead nowhere)"""
    lines, entries, dead = [], {}, set()
    for line in path.read_text().splitlines():
        line = line.split("#")[0].strip()
        if not line:
            continue
        parts = line.split()
        if parts[0] == "entry":
            program, function = parts[2].split("/")
            entries[parts[1]] = program, function, int(parts[3], 16)
        elif parts[0] == "top":
            lines.append(f"{parts[1]}.top = ABSOLUTE({parts[1]}) >> 16;")
        elif parts[0] == "dead":
            dead.add(parts[1])
        else:
            lines.append(line)
    return lines, entries, dead


def entry_name(target):
    """The name the main program uses for a function of a stage program."""
    return target.replace("/", ".")


# ---- after splat ----------------------------------------------------------------------------


def instruction(word, kind, name):
    """One instruction that was only a number, with a name in it. `top` and `low` are for a
    lui/ori pair: %hi would add one to the upper half whenever the lower half is above 0x7FFF."""
    op, rs, rt = word >> 26, REGISTERS[word >> 21 & 31], REGISTERS[word >> 16 & 31]
    if kind == "call" and op in (2, 3):
        return f"{'j' if op == 2 else 'jal'} {name}"
    if kind in ("hi", "top") and op == 15:
        part = f"%hi({name})" if kind == "hi" else f"%lo({name}.top)"
        return f"lui ${rt}, {part}"
    plain = {8: "addi", 9: "addiu", 13: "ori"}
    if kind in ("lo", "low") and op in plain and (kind == "low") == (op == 13):
        return f"{plain[op]} ${rt}, ${rs}, %lo({name})"
    memory = {32: "lb", 33: "lh", 35: "lw", 36: "lbu", 37: "lhu", 40: "sb", 41: "sh", 43: "sw"}
    if kind == "lo" and op in memory:
        return f"{memory[op]} ${rt}, %lo({name})(${rs})"
    raise ValueError(f"%{kind}({name}) does not fit the instruction 0x{word:08X}")


def name_words(text, places, word):
    """Put the names of `places` into a listing. Returns (new text, addresses done)."""
    lines, out, done, i = text.splitlines(), [], set(), 0
    while i < len(lines):
        m = ENTRY.match(lines[i])
        address = int(m[1], 16) if m else None
        if address not in places:
            out.append(lines[i])
            i += 1
            continue
        kind, name = places[address]
        used, value = 1, VALUE.match(m[2])
        if value and value[1] != "word":
            used = {"byte": 4, "short": 2}[value[1]]
            for k in range(used):
                q = ENTRY.match(lines[i + k])
                if not q or int(q[1], 16) != address + k * 4 // used or not q[2].startswith("." + value[1]):
                    raise ValueError(f"{address:08X}: the listing does not hold one whole word here")
        if name == "=":
            body = f".word 0x{word(address):08X}"
        elif kind == "word":
            if not value:
                raise ValueError(f"{address:08X}: there is an instruction, not a table entry")
            body = f".word {entry_name(name)}"
        else:
            body = instruction(word(address), kind, entry_name(name))
        out.append(lines[i][: lines[i].index("*/") + 2] + " " + body)
        done.add(address)
        i += used
    return "\n".join(out) + "\n", done


def after_split(config_path, root=Path(".")):
    """Run on one configuration after splat. Changes generated files only."""
    config = (root / config_path).read_text()
    basename, target = option(config, "basename"), root / option(config, "target_path")
    vram = option(config, "vram")
    script = root / f"{basename}.ld"
    if not vram or not script.exists():
        return 0
    text = script.read_text()
    if "/* movable */" in text:
        return 0
    vram, program = int(vram, 16), program_of(basename)
    has_code = bool(re.search(r"(?m)^\s*- \[0x[0-9A-Fa-f]+, c,", config))
    if not has_code:
        return 0
    start = int(re.search(r"(?m)^\s*start:\s*(0x[0-9A-Fa-f]+)\n\s*vram:", config)[1], 16)
    image = target.read_bytes()

    def word(address):
        return struct.unpack_from("<I", image, address - vram + start)[0]

    places = read_pointers(root / POINTERS).get(program, {})
    done = set()
    for f in sorted((root / option(config, "asm_path")).rglob("*.s")):
        listing = f.read_text()
        new, found = name_words(listing, places, word)
        if found:
            f.write_text(new)
            done |= found
    if missing := sorted(set(places) - done):
        raise ValueError(f"{program}: not found in the listings: " + ", ".join(f"{a:08X}" for a in missing))
    if program == MAIN:
        first = {entry_name(n): word(a) for a, (k, n) in places.items() if "/" in n}
        first |= {f"{p}.{f}": a for p, f, a in read_names(root / NAMES)[1].values()}
        (root / FIRST_ENTRIES).write_text("".join(f"{n} = 0x{a:08X};\n" for n, a in sorted(first.items())))
        header = root / option(config, "asm_path") / "header.s"
        header.write_text(replace_once(header.read_text(), ".word 0x80068000 ", ".word D_80068000 "))
        text = main_script(text)
        rest = root / option(config, "asset_path") / "B5E88.bin"
        rest.write_bytes(rest.read_bytes()[MAIN_END - FILE_TO_MEMORY - 0xB5E88 :])
    else:
        text = stage_script(text, root / option(config, "asm_path"))
    script.write_text("/* movable */\n" + text)
    return len(done)


def replace_once(text, old, new):
    if text.count(old) != 1:
        raise ValueError(f"This should be in the generated file once: {old.strip()}")
    return text.replace(old, new)


def own_data(folder, kinds):
    """The line that places data which C files define themselves. The original programs have next to none."""
    return f"        build/src/{folder}/*.c.o({kinds});\n"


def main_script(text):
    line = "        build/asm/rock_neo/data/%s.s.o(.%s);\n"
    sdata, common, common2, bss = (
        line % x for x in (("80064.sdata", "sdata"), ("88958.scommon", "scommon"), ("89260.scommon", "scommon"), ("8B648.bss", "bss"))
    )
    text = re.sub(r"(?m)^ *_gp = .*\n", "", text)
    text = replace_once(text, sdata, own_data(MAIN, ".data") + "        _gp = . + 0x8000;\n" + sdata + own_data(MAIN, ".sdata"))
    text = replace_once(text, common, "        game_bss_start = .;\n" + common)
    # Small variables go here, where the code can reach them through gp
    text = replace_once(text, common2, common2 + own_data(MAIN, ".sbss .scommon"))
    text = replace_once(text, bss, bss + own_data(MAIN, ".bss COMMON") + "        . = ALIGN(4);\n        game_bss_end = .;\n")
    return replace_once(
        text,
        "        B5E88_bin = .;\n",
        f"        . = 0x{MAIN_END - MAIN_START:X}; /* The program is too long when this fails: see docs/SHIFTING.md */\n        B5E88_bin = .;\n",
    )


def stage_script(text, folder):
    sources = "/".join(folder.parts[-2:])
    section = re.findall(r"(?m)^ *\.(\w+) 0x8\w+ :", text)[-1]
    text = replace_once(
        text,
        f"        {section}_DATA_END = .;\n",
        own_data(sources, ".data .sdata .sbss .scommon .bss COMMON") + f"        {section}_DATA_END = .;\n",
    )
    limit = LIMITS[int(re.search(rf"(?m)^ *\.{section} (0x8\w+) :", text)[1], 16)]
    text += f'ASSERT({section}_VRAM + SIZEOF(.{section}) <= 0x{limit:X}, "This program is too long: see docs/SHIFTING.md");\n'
    text += f"chunk_bytes = SIZEOF(.{section});\nchunk_sectors = 1 + (chunk_bytes + 0x7FF) / 0x800;\n"
    header = folder / f"{section}_header.s"
    lines = header.read_text().splitlines()
    words = [i for i, line in enumerate(lines) if line.startswith(".word")]
    lines[words[1]], lines[words[2]] = ".word chunk_bytes", ".word chunk_sectors"
    header.write_text("\n".join(lines) + "\n")
    return text


# ---- before linking -------------------------------------------------------------------------


def defined_in(objects, root=Path(".")):
    """Names that object files define."""
    out = sp.run(["mipsel-elf-nm", "-g", *objects], cwd=root, check=True, capture_output=True, text=True).stdout
    return {p[2] for p in map(str.split, out.splitlines()) if len(p) == 3 and p[1] != "U"}


def names(base, root=Path(".")):
    """Write build/BASE.names.ld: every name this program needs from outside, and nothing else.

    A name that the program defines itself is never in the list, because the linker would
    prefer the number in the list to the real place.
    """
    script = (root / f"{base}.ld").read_text()
    objects = [o for o in dict.fromkeys(re.findall(r"build/[^\s(]+\.o(?=\()", script)) if (root / o).exists()]
    needed = undefined_in(objects, root) - defined_in(objects, root)
    extra, given, dead = read_names(root / NAMES)
    if base == MAIN:
        pins = [root / f"config/undefined_{k}_auto.us.rock_neo.txt" for k in ("syms", "funcs")]
        places = dict(PIN.findall((root / FIRST_ENTRIES).read_text()))
        if (root / ENTRIES).exists():
            places |= {n: a for n, a in PIN.findall((root / ENTRIES).read_text()) if n in places}
        lines = extra + [f"{n} = {p}.{f};" for n, (p, f, _) in given.items()]
        lines += [f"{n} = {a};" for n, a in places.items()]
        done = {line.split("=")[0].strip() for line in lines}
        start, end = MAIN_START, MAIN_END
    else:
        archive, chunk = base.split(".", 1)
        folder = root / f"config/overlay/splat.us.{archive}"
        pins = [folder / f"undefined_{k}_auto.us.{chunk}.txt" for k in ("syms", "funcs")]
        pins.append(root / f"build/{base}.syms.ld")
        main_names = PIN.findall((root / "build/generated.rock_neo.syms.txt").read_text())
        lines = [f"{n} = {a};" for n, a in main_names if n in needed]
        done = {n for n, _ in main_names}
        start = end = 0
        if "/src/" in script:
            start = int(re.findall(r"(?m)^ *\.\w+ (0x8\w+) :", script)[-1], 16)
            end = start + original_size(root, archive, chunk)
    stuck = []
    for path in pins:
        for name, address in PIN.findall(path.read_text()) if path.exists() else []:
            if name not in needed or name in done:
                continue
            done.add(name)
            lines.append(f"{name} = {address};")
            place = int(address, 16)
            movable = start <= place < end or MAIN_START <= place < MAIN_END
            movable |= base == MAIN and any(a <= place < b for a, b in LIMITS.items())
            if movable and name not in dead:
                stuck.append(f"{name} = {address}")
    if stuck:
        raise Fixed(
            f"{base}: these names have an address but no definition, so they cannot move:\n  "
            + "\n  ".join(stuck)
            + f"\nSay in {NAMES} what they belong to."
        )
    out = root / f"build/{base}.names.ld"
    out.write_text("\n".join(lines) + "\n")
    return out


def undefined_in(objects, root):
    out = sp.run(["mipsel-elf-nm", "-u", *objects], cwd=root, check=True, capture_output=True, text=True).stdout
    return {line.split()[1] for line in out.splitlines() if line.strip().startswith("U ")}


def original_size(root, archive, chunk):
    listing = json.loads((root / f"config/overlay/splat.us.{archive}/build.json").read_text())["overlays"]
    return next(row[3] for row in listing if row[0] == chunk)


SECTOR = 0x800


def fill_archive(archive, built):
    """Put the built pieces ({offset: bytes}) into a copy of the original archive.

    An archive is a chain of pieces. The first sector of each is its header, which says how many
    sectors it takes, so a program that grew or shrank moves what follows it."""
    for offset in sorted(built, reverse=True):
        new = built[offset]
        kind, _, count, _ = struct.unpack_from("<iIII", archive, offset)
        now = struct.unpack_from("<I", new, 8)[0]
        if kind == 0 and now != count:
            archive[offset : offset + count * SECTOR] = new.ljust(now * SECTOR, b"\0")
        else:
            archive[offset : offset + len(new)] = new


# ---- after the stage programs ---------------------------------------------------------------


def symbols(elf):
    out = sp.run(["mipsel-elf-nm", str(elf)], check=True, capture_output=True, text=True).stdout
    return {p[2]: int(p[0], 16) for p in map(str.split, out.splitlines()) if len(p) == 3}


# The same program is on the disc two or three times. The main program has one table for all of them.
TWINS = {"ST03": ["ST03B"], "ST04": ["ST04B"], "ST0C": ["ST0CB", "ST0CC"], "ST10": ["ST10B"], "ST11": ["ST11B"], "SUPPORT": ["SUPPORT2"]}


def entries(root=Path(".")):
    """Look up the functions the main program calls in stage programs. True when any of them moved."""
    first = root / FIRST_ENTRIES
    wanted = [n for n, _ in PIN.findall(first.read_text())]
    tables, found, bad = {}, {}, []

    def program(name):
        if name not in tables:
            elf = [p for p in (root / "build").glob(f"{name}.ovl0__*.elf") if "progbin" in p.name.lower()]
            tables[name] = symbols(elf[0])
        return tables[name]

    for name in wanted:
        owner, function = name.split(".", 1)
        places = {p: program(p).get(function) for p in [owner, *TWINS.get(owner, [])]}
        if None in places.values():
            bad.append(f"{function} is missing in " + ", ".join(p for p, a in places.items() if a is None))
        elif len(set(places.values())) > 1:
            bad.append(f"{function} is at different places: " + ", ".join(f"{p} 0x{a:08X}" for p, a in places.items()))
        else:
            found[name] = places[owner]
    if bad:
        raise Fixed("The main program calls these functions through one table.\n  " + "\n  ".join(bad) + "\nMake the same change in every copy of the program.")
    out = root / ENTRIES
    now = out if out.exists() else first
    before = {n: int(a, 16) for n, a in PIN.findall(now.read_text())}
    out.write_text("".join(f"{n} = 0x{a:08X};\n" for n, a in sorted(found.items())))
    return before != found


def main(args):
    try:
        if args[0] == "names":
            names(args[1])
        elif args[0] == "entries":
            if entries():
                print("Stage programs moved: linking the main program again.")
                for old in ("build/rock_neo.elf", "build/rock_neo.exe"):
                    Path(old).unlink(missing_ok=True)
                sp.run(["make", "CPP=cpp", "build_rock_neo_only"], check=True)
        else:
            raise SystemExit(__doc__)
    except ValueError as error:
        raise SystemExit(f"addresses: {error}") from None


if __name__ == "__main__":
    main(sys.argv[1:] or [""])

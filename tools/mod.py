#!/usr/bin/env python3
"""Build one or more mods from mods/ and put them on a copy of your own disc image.

    python3 tools/mod.py bandana --track "Mega Man Legends (Track 1).bin"

A mod is a folder with a mod.json: C compiled with the game's own compiler and linked at a fixed address in memory that the
game leaves empty. The listed calls of the game are pointed at it. ROCK_NEO.EXE already covers that memory, so its size stays
the same. The exact copy in src/ is not touched."""

import argparse
import json
import re
import struct
import subprocess as sp
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools/verify"))
import disc

FILE_BASE = 0x8000F800  # address of the first byte of ROCK_NEO.EXE
FREE = range(0x800C5700, 0x800D8800)  # empty in every test so far; the game's own variables end at 0x800C5688
CROSS = "mipsel-elf-"
CPP = ("cpp -Iinclude -undef -Wall -lang-c -fno-builtin -Dmips -D__GNUC__=2 -D__OPTIMIZE__ -D__mips__ -D__mips "
       "-Dpsx -D__psx__ -D__psx -D_PSYQ -D__EXTENSIONS__ -D_MIPSEL -D_LANGUAGE_C -DLANGUAGE_C -DHACKS")
CC = ("bin/cc1-27 -mcpu=3000 -quiet -O2 -Wall -funsigned-char -fpeephole -ffunction-cse -fpcc-struct-return -fcommon "
      "-fgnu-linker -mgas -msoft-float -G0 -gcoff -mel")


def symbols():
    text = (ROOT / "config/syms.us.rock_neo.txt").read_text()
    return {n: int(a, 16) for n, a in re.findall(r"^(\w+)\s*=\s*(0x[0-9A-Fa-f]+)", text, re.M)}


def jal(address):
    return 0x0C000000 | (address & 0x0FFFFFFF) >> 2


def compile_mod(folder, mod):
    """Returns (code, {name: address})."""
    known = symbols()
    address = int(mod["address"], 16)
    if address not in FREE or address + mod["room"] > FREE.stop or address % 16:
        raise ValueError("The mod's address and room leave the free memory.")
    with tempfile.TemporaryDirectory(prefix="mml-mod-") as tmp:
        tmp = Path(tmp)

        def step(command, data):
            done = sp.run(command, input=data, capture_output=True, cwd=ROOT)
            # The game's own headers warn a lot; show warnings about the mod only, but every error.
            for line in done.stderr.decode(errors="replace").splitlines():
                if done.returncode or re.match(rf"\S*{re.escape(mod['source'])}:\d+:", line):
                    print(line, file=sys.stderr)
            if done.returncode:
                raise ValueError(f"{command[0]} failed.")
            return done.stdout

        text = step([*CPP.split(), str(folder / mod["source"])], b"")
        text = step(CC.split(), text)
        text = step([sys.executable, "tools/maspx/maspsx.py", "--no-macro-inc", "--expand-div"], text)
        step([CROSS + "as", "-EL", "-Iinclude", "-march=r3000", "-mtune=r3000", "-no-pad-sections", "-O1", "-G0",
              "-o", str(tmp / "mod.o")], text)
        # Only names the mod does not define itself come from the game.
        need = step([CROSS + "nm", "-u", str(tmp / "mod.o")], b"").decode().split()
        missing = [n for n in need if n != "U" and n not in known]
        if missing:
            raise ValueError("Not in the game: " + ", ".join(missing))
        script = "".join(f"{n} = {known[n]:#x};\n" for n in need if n != "U")
        script += (f"SECTIONS {{ . = {address:#x}; .mod : {{ *(.text*) *(.rodata*) *(.data*) *(.sdata*) "
                   "*(.sbss*) *(.scommon) *(.bss*) *(COMMON) } /DISCARD/ : { *(*) } }\n")
        (tmp / "mod.ld").write_text(script)
        step([CROSS + "ld", "-EL", "-T", str(tmp / "mod.ld"), "-o", str(tmp / "mod.elf"), str(tmp / "mod.o")], b"")
        step([CROSS + "objcopy", "-O", "binary", "--set-section-flags", ".mod=alloc,load,contents",
              str(tmp / "mod.elf"), str(tmp / "mod.bin")], b"")
        names = step([CROSS + "nm", str(tmp / "mod.elf")], b"").decode()
        code = (tmp / "mod.bin").read_bytes()
    code += bytes(-len(code) % 4)
    if len(code) > mod["room"]:
        raise ValueError(f"The mod is {len(code)} bytes and has room for {mod['room']}.")
    return code, {n: int(a, 16) for a, n in re.findall(r"^([0-9a-f]+) \w (\w+)$", names, re.M)}


def patch(program, mod, code, names):
    """The main program with the mod's code and calls in it. Refuses a program that is not what it expects."""
    known = symbols()
    new = bytearray(program)
    start = int(mod["address"], 16) - FILE_BASE
    if any(new[start:start + mod["room"]]):
        raise ValueError("The memory for the mod is not empty in this program.")
    new[start:start + len(code)] = code
    for site, old, target in mod["calls"]:
        address = int(site, 16)
        at = address - FILE_BASE
        if struct.unpack_from("<I", new, at)[0] != jal(known[old]):
            raise ValueError(f"{address:#x} is not a call of {old}.")
        struct.pack_into("<I", new, at, jal(names[target]))
    return bytes(new)


def overlap(mods):
    """Refuse two code mods that want the same memory or the same call."""
    used, taken = [], {}
    for name, mod in mods.items():
        start = int(mod["address"], 16)
        for other, a, b in used:
            if start < b and a < start + mod["room"]:
                raise ValueError(f"{name} and {other} use the same memory.")
        used.append((name, start, start + mod["room"]))
        for site, *_ in mod["calls"]:
            if site in taken:
                raise ValueError(f"{name} and {taken[site]} both change the call at {site}.")
            taken[site] = name


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("names", nargs="+", metavar="name", help="folders in mods/")
    ap.add_argument("--track", type=Path, required=True, help="Track 1 of your own US disc")
    ap.add_argument("--music", type=Path, help="Track 2; found by itself when it lies beside Track 1")
    ap.add_argument("--out", type=Path, help="folder for the image, instead of .mml/disc-<names>")
    args = ap.parse_args()
    mods = {n: json.loads((ROOT / "mods" / n / "mod.json").read_text()) for n in args.names}
    overlap(mods)
    if disc.sha1(args.track) != disc.TRACK_SHA1:
        raise ValueError(f"{args.track} is not Track 1 of the US disc.")
    with args.track.open("rb") as image:
        files = {disc.MAIN: disc.payload(image, *disc.files(image)[disc.MAIN])}
    said = []
    for name, mod in mods.items():
        code, names = compile_mod(ROOT / "mods" / name, mod)
        files[disc.MAIN] = patch(files[disc.MAIN], mod, code, names)
        said.append(f"{name}: {len(code)} bytes of code, {len(mod['calls'])} calls")
    out = args.out or ROOT / ".mml" / "-".join(["disc", *args.names])
    disc.write(args.track, disc.find_music(args.music, args.track.resolve()), files, out)
    print("OK ", "; ".join(said))
    print("Image:", out / "mml.cue")


if __name__ == "__main__":
    try:
        main()
    except ValueError as e:
        sys.exit(f"ERROR  {e}")

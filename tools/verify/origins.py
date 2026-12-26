"""Where byte 0 of each program's file sits in the console's memory.

A program is loaded 0x800 bytes into its chunk, behind the chunk header: a stage program at
0x80100000, a weapon program at 0x800D8800 and the support program at 0x801D8000. The
program's layout states the file offset and the address of its code, so the address of byte 0
is read from there. Tools that turn a function's address into a file offset ask here.
"""

import functools
import re

from toolchain import ROOT

MAIN = 0x8000F800


def read(text):
    """The origin a program layout states: the address of its code less its file offset."""
    found = re.findall(
        r"type:\s*code\s+start:\s*(0x[0-9A-Fa-f]+)\s+vram:\s*(0x[0-9A-Fa-f]+)", text
    )
    if len(found) != 1:
        raise ValueError("Expected one code segment with a start and an address")
    return int(found[0][1], 16) - int(found[0][0], 16)


@functools.lru_cache(None)
def origin(archive):
    if archive == "rock_neo":
        return MAIN
    folder = ROOT / "config/overlay" / ("splat.us." + archive)
    layouts = [p for p in folder.glob("*.yaml") if "progbin" in p.name.lower()]
    if len(layouts) != 1:
        raise ValueError(f"Expected one program layout for {archive}")
    return read(layouts[0].read_text())

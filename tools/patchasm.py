# patches MIPS assembly output from GCC to fix shenanigans caused by the assembler

import sys
import re

def patch_asm(asm):
    re_li_pattern = r"li\s+(\$\w+),\s*(0x[0-9a-fA-F]+)"
    # Ensure that any li instance where the \2 value is below 0x8000 becomes addiu.
    # GNU as splits the `li` macro at 0x8000: below it emits addiu (sign-extended
    # 16-bit), at/above it emits ori (zero-extended). The bound here was 0xFFFF, which
    # forced addiu for the whole 0x8000..0xFFFE band where the original uses ori —
    # e.g. map_screen_set's 0xF000/0xF0FF came out 0x2402F000 instead of 0x3402F000.
    # Narrowed 2026-07-26. Blast radius measured first: compiling every src/**.c with
    # the real flags yields exactly TWO hex `li` constants in that band, both in the
    # function being added, so no already-matched byte can change. Gated on
    # `make CPP=cpp check`.
    for line in asm.splitlines():
        match = re.match(re_li_pattern, line)
        if match:
            reg, val = match.groups()
            if int(val, 16) < 0x8000:
                asm = asm.replace(line, f"addiu {reg}, $0, {val}")

    return asm


# cc1-27 at -O1+ defers all compiled C function bodies to the end of the
# translation unit, after every top-level __asm__ (INCLUDE_ASM) block, which
# scrambles .text layout for files that mix real C with INCLUDE_ASM stubs.
# It does, however, emit a `.globl NAME` at the function's source position.
# This pass moves each deferred body back up to its marker.
ENT_RE = re.compile(r"^\s*\.ent\s+(\S+)")
END_RE = re.compile(r"^\s*\.end\s+(\S+)")
GLOBL_RE = re.compile(r"^\s*\.globl\s+(\S+)")

def reorder_deferred_functions(asm):
    lines = asm.split("\n")

    # Collect .ent/.end blocks. Blocks containing a .include are INCLUDE_ASM
    # chunks (already in the right place); the rest are compiled C bodies.
    blocks = []
    cur = None
    for idx, line in enumerate(lines):
        if cur is None:
            m = ENT_RE.match(line)
            if m:
                cur = [m.group(1), idx, None, False]
                continue
        else:
            if ".include" in line:
                cur[3] = True
            m = END_RE.match(line)
            if m and m.group(1) == cur[0]:
                cur[2] = idx
                blocks.append(tuple(cur))
                cur = None

    deferred = {name: (start, end) for name, start, end, is_inc in blocks if not is_inc}
    if not deferred:
        return asm

    in_block = set()
    for _, start, end, _ in blocks:
        in_block.update(range(start, end + 1))

    # Marker = the lone `.globl NAME` outside any block for a deferred function.
    markers = {}
    for idx, line in enumerate(lines):
        if idx in in_block:
            continue
        m = GLOBL_RE.match(line)
        if m and m.group(1) in deferred and m.group(1) not in markers:
            markers[m.group(1)] = idx

    removed = set()
    inserts = {}  # marker line idx -> body lines
    for name, marker_idx in markers.items():
        start, end = deferred[name]
        if marker_idx > start:
            continue  # body already precedes its marker; don't touch
        inserts[marker_idx] = lines[start:end + 1]
        removed.update(range(start, end + 1))

    out = []
    for idx, line in enumerate(lines):
        if idx in removed:
            continue
        out.append(line)
        if idx in inserts:
            out.extend(inserts[idx])
    return "\n".join(out)


# The compiler writes jump tables and constants to `.rdata`. Send them through an
# assembler macro instead, so that a source file can say where they go: stage
# files redefine it at the boundaries of the original files (RODATA_FILE in
# include/include_asm.h). Unmatched functions use the same macro for the tables
# they bring along (tools/verify/stage_rodata.py). The default is `.rdata`.
RODATA_HERE = ".macro rodata_here\n.rdata\n.endm\n"
RDATA_RE = re.compile(r"(?m)^[ \t]*\.rdata[ \t]*$")

def place_rodata(asm):
    return RODATA_HERE + RDATA_RE.sub("rodata_here", asm)


def main():
    asm = reorder_deferred_functions(sys.stdin.read())
    result = place_rodata(patch_asm(asm))
    print(result)
    # Debug dump; skip silently if build/ doesn't exist (e.g. when the
    # pipeline is driven from a decomp-permuter workdir rather than the
    # repo root). The stdout output above is the authoritative result.
    try:
        with open("build/test.s", "w") as f:
            f.write(result)
    except OSError:
        pass

if __name__ == "__main__":
    main()

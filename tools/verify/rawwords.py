"""Read again a listing that the split left as raw words.

A function that uses the PlayStation's geometry unit comes out of the split
as `.word` lines only: the splitter reads plain R3000 instructions, meets one
it does not know and gives the whole function up. A brief of such a function
had numbers to show and nothing else: no calls, no data names, no labels.

read() decodes the words with the geometry instructions included and writes
the listing in the splitter's own form, so that everything that reads a
listing reads this one too: named calls, `%hi`/`%lo` pairs for addresses,
`%gp_rel` for the small-data area and a label at every branch target.

The words themselves stay what is built and compared. This is for reading.
"""

import json
import re
import subprocess
import sys

LINE = re.compile(r"^(\s*/\* \w+ (\w+) \w+ \*/)\s*(.*)$")
WORD = re.compile(r"\.word\s+0x([0-9A-Fa-f]{8})\s*(?:/\*[^*]*\*/\s*)?$")
# Caller-saved registers: a call leaves nothing known in them.
LOST = {"at", "v0", "v1", "a0", "a1", "a2", "a3", "t0", "t1", "t2", "t3", "t4", "t5", "t6", "t7", "t8", "t9", "ra"}


def raw(text):
    """True when the listing has instruction lines and every one is a raw word."""
    found = [m[3] for m in map(LINE.match, text.splitlines()) if m]
    return bool(found) and all(WORD.match(x) for x in found)


def memory(value):
    """Program memory: an address there is reached through a name."""
    return 0x80000000 <= value < 0x80200000


def nearest(value, names, reach=0x1000):
    """`NAME + 0x10` for the closest named address below, or "" when none is near."""
    below = [a for a in names if value - reach <= a < value]
    return f"{names[max(below)]} + 0x{value - max(below):X}" if below else ""


def read(text, names, gp=None):
    """(listing, unnamed): the listing with each word read as an instruction.

    names: address -> name, for everything that has a link name.
    gp: the small-data pointer of the program, if it has one.
    unnamed: the addresses the function uses that have no name in `names`,
    sorted. A draft that declares one of them does not link.

    The scratchpad at 0x1F800000 is reached through plain numbers in C, so an
    address there is shown as a number unless it has a name.
    """
    try:
        import rabbitizer
    except ImportError:
        return elsewhere(text, names, gp)
    lines = text.splitlines()
    spots = [(n, m[1], int(m[2], 16), int(WORD.match(m[3])[1], 16))
             for n, m in enumerate(map(LINE.match, lines)) if m and WORD.match(m[3])]  # fmt: skip
    geometry = rabbitizer.InstrCategory.R3000GTE
    code = [rabbitizer.Instruction(word, vram, category=geometry) for _, _, vram, word in spots]
    first, last = spots[0][2], spots[-1][2]
    unnamed, shown, labels = set(), {}, set()

    def name(value):
        if value not in names:
            unnamed.add(value)
        return names.get(value, f"D_{value:08X}")

    known, calls = {}, {}  # register -> (index of its lui, upper half); index -> call
    for k, ins in enumerate(code):
        op = ins.uniqueId.name
        for at in [c for c in calls if k > c + 1]:
            for reg in LOST:
                known.pop(reg, None)
            del calls[at]
        if ins.isBranch():
            target = ins.getBranchVramGeneric()
            labels.add(target)
            shown[k] = f".L{target:08X}"
        elif ins.isJumpWithAddress():
            target = ins.getInstrIndexAsVram()
            if ins.doesLink():
                shown[k] = names.get(target, f"func_{target:08X}")
                calls[k] = True
            elif first <= target <= last:
                labels.add(target)
                shown[k] = f".L{target:08X}"
            else:
                shown[k] = names.get(target, f"func_{target:08X}")
        elif op == "cpu_jalr":
            calls[k] = True
        elif op == "cpu_lui":
            known[ins.rt.name] = (k, ins.getProcessedImmediate() << 16)
            continue
        elif ins.canBeLo() and ins.rs.name == "gp" and gp is not None:
            shown[k] = f"%gp_rel({name(gp + ins.getProcessedImmediate())})"
        elif ins.canBeLo() and ins.rs.name in known:
            at, upper = known[ins.rs.name]
            value = upper + ins.getProcessedImmediate()
            if op == "cpu_ori" or not (memory(value) or value in names):
                shown.setdefault(at, f"(0x{value & 0xFFFFFFFF:08X} >> 16)")
                shown[k] = f"(0x{value & 0xFFFFFFFF:08X} & 0xFFFF)"
            else:
                shown.setdefault(at, f"%hi({name(value)})")
                shown[k] = f"%lo({name(value)})"
        # whatever this instruction writes is no longer the upper half of an address
        if ins.modifiesRt():
            known.pop(ins.rt.name, None)
        if ins.modifiesRd():
            known.pop(ins.rd.name, None)

    out, at = [], {n: k for k, (n, *_) in enumerate(spots)}
    for n, line in enumerate(lines):
        if n not in at:
            out.append(line)
            continue
        k = at[n]
        if spots[k][2] in labels:
            out.append(f".L{spots[k][2]:08X}:")
        out.append(f"{spots[k][1]}  {code[k].disassemble(immOverride=shown.get(k))}")
    return "\n".join(out) + "\n", sorted(unnamed)


def project_python():
    from toolchain import PYTHON

    return PYTHON


def ready():
    """True when read() can run: here, or in the Python that ./mml setup makes."""
    try:
        import rabbitizer  # noqa: F401
    except ImportError:
        return project_python().exists()
    return True


def elsewhere(text, names, gp):
    """read() run by the project's Python, which has the disassembler.

    `./mml` itself runs on the system's Python, so that setup needs nothing
    installed. This file is then run as a program: the question goes in and
    the answer comes back as JSON.
    """
    asked = json.dumps({"text": text, "names": {str(a): n for a, n in names.items()}, "gp": gp})
    done = subprocess.run([project_python(), "-I", __file__], input=asked, capture_output=True, text=True)
    if done.returncode:
        raise ValueError("Could not read the raw words. Run ./mml setup.\n" + done.stderr[-400:])
    listing, unnamed = json.loads(done.stdout)
    return listing, unnamed


if __name__ == "__main__":
    import rabbitizer  # noqa: F401  fail here, not by asking again

    question = json.load(sys.stdin)
    json.dump(read(question["text"], {int(a): n for a, n in question["names"].items()}, question["gp"]), sys.stdout)

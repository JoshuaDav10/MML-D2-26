"""Let a C file own the jump tables of its functions.

Written for the stage programs. The main program is laid out the same way and
uses the same code: see `MAIN` below.

A stage program keeps its jump tables in read-only data ahead of the code, in
the order of the functions that use them. While those bytes sat in a separate
assembly data file, a function with a `switch` could not be written in C: the
compiler emits its table into the C file's own read-only data, somewhere
else, and every later table moves.

So each C file owns the whole run of tables of its functions. An unmatched
function brings its tables along in its own listing (`after_split` puts them
there before every build), and a matched one gets them from the compiler. The
two kinds mix freely, and replacing a stub by C needs no layout change.

One more thing is needed. The compiler aligns each table to 8 bytes counted
from the start of its file's read-only data, and the original program was
linked from many files, each placed on a 4-byte boundary. So tables in one of
our C files can be 8-aligned from different starting points. `RODATA_FILE(n)`
in the source marks such a boundary. Everything after it goes to its own
section, which the linker places on a 4-byte boundary like an original file.

`migrate` changes a stage's configuration and sources to this layout. It is
run through `./mml switches --own`, once per stage program and again after
new C files are made there.
"""

import bisect
import collections
import re
import struct
from pathlib import Path

ITEM = re.compile(r"(?m)^( +)- \[(0x[\da-fA-F]+), ([.\w]+)(?:, ([\w.]+))?\][ \t]*\n")
INSN = re.compile(r"(?m)^\s*/\* [\dA-Fa-f]+ ([\dA-Fa-f]{8}) [\dA-Fa-f]{8} \*/")
USES = re.compile(r"%(?:hi|lo)\(jtbl_([0-9A-Fa-f]{8})\)")
MARK = "/* Jump tables of this function. Added by tools/verify/stage_rodata.py before each build. */"
LAST = "    .section .text\n"
TEXT = ("asm", "c")
NOTE = (
    "# Read-only data ahead of the code. Each C file owns the jump tables of its",
    "# functions, in function order. See tools/verify/stage_rodata.py. These lines",
    "# are written by ./mml switches --own: run it again instead of editing them.",
)
# include/stage_effect_init.h writes these bytes wherever it is first included
EFFECT = '#include "stage_effect_init.h"'
EFFECT_BYTES = bytes([0x20, 0x20, 0x08, 0x00, 0x08, 0x08, 0x02, 0x00])


# The main program's configuration. Its stage counterpart is worked out from a source path.
MAIN = "config/splat.us.rock_neo.yaml"


def option(config, name):
    m = re.search(r"(?m)^\s*" + name + r":\s*(\S+)", config)
    return m[1] if m else None


def layout(config):
    """The code segment of a stage program: load address and ordered pieces."""
    vram = int(option(config, "vram"), 16)
    items = [(int(m[2], 16), m[3], m[4]) for m in pieces_of(config)]
    if not items:
        raise ValueError("No pieces in this configuration.")
    return vram, items


def pieces_of(config):
    """The configuration lines that name a piece of the program. The main program's file header is not one."""
    return [m for m in ITEM.finditer(config) if m[3] != "header"]


def owned(items):
    """(start, end, file) of each read-only data piece that a C file owns."""
    return [
        (off, items[i + 1][0], name)
        for i, (off, kind, name) in enumerate(items[:-1])
        if kind == ".rodata" and name
    ]


# ------------------------------------------------------------ before each build


def table_block(text, lo, hi, word):
    """The read-only data lines for one unmatched function, or '' if it has no table here.

    lo, hi: addresses of the piece its C file owns. word(address) reads the
    original program. A table runs while its entries point into the function.
    """
    where = [int(x, 16) for x in INSN.findall(text)]
    if not where:
        return ""
    start, end = where[0], where[-1] + 4
    names = sorted({int(x, 16) for x in USES.findall(text)})
    out = []
    for i, at in enumerate(names):
        if not lo <= at < hi:
            continue  # still defined in an assembly data file
        stop = min([hi] + names[i + 1 : i + 2])
        entries = []
        while at + 4 * len(entries) < stop:
            target = word(at + 4 * len(entries))
            if not start <= target < end or target % 4:
                break
            entries.append(target)
        if not entries:
            raise ValueError(f"jtbl_{at:08X} has no entries inside its function.")
        out += ["    .align 3", f"jtbl_{at:08X}:"]
        out += [f"    .word .L{target:08X}" for target in entries]
    if not out:
        return ""
    return "\n".join([MARK, "    rodata_here", *out]) + "\n" + LAST + "\n"


def strip(text):
    """A listing without the lines after_split added."""
    if not text.startswith(MARK):
        return text
    return text[text.index(LAST) + len(LAST) :].lstrip("\n")


def after_split(config_path, root=Path(".")):
    """Run on one configuration after splat and before the build. Changes generated files only."""
    config = Path(config_path).read_text()
    try:
        vram, items = layout(config)
    except (TypeError, ValueError):
        return 0
    pieces = owned(items)
    if not pieces:
        return 0
    image = (root / option(config, "target_path")).read_bytes()
    first = items[0][0]

    def word(address):
        return struct.unpack_from("<I", image, address - vram + first)[0]

    done = 0
    for off, end, name in pieces:
        folder = root / option(config, "asm_path") / "nonmatchings" / name
        for path in sorted(folder.glob("*.s")) if folder.is_dir() else []:
            text = path.read_text()
            if text.startswith(MARK):
                continue
            block = table_block(text, off - first + vram, end - first + vram, word)
            if block:
                path.write_text(block + text)
                done += 1
    # A C file's read-only data may be in several sections. Keep them together and in order.
    script = root / (option(config, "basename") + ".ld")
    text = script.read_text()
    fixed = re.sub(r"(\.c\.o)\(\.rodata\);", r"\1(SORT_BY_NAME(.rodata*));", text)
    if fixed != text:
        script.write_text(fixed)
    return done


# ------------------------------------------------------------------ migration


def definition(text, name):
    """Offset where the function's stub or definition starts, above its comment."""
    m = re.search(r"(?m)^[ \t]*INCLUDE_ASM\([^\n]*\b" + re.escape(name) + r"\s*\)", text)
    if not m:
        m = re.search(
            r"(?m)^[A-Za-z_][^\n;{}()]*\b" + re.escape(name) + r"\s*\([^;{}]*\)[^;{}]*(?:;[^{}]*)?\{",
            text,
        )
    if not m:
        return None
    at = m.start()
    above = text[:at].rstrip()
    if above.endswith("*/"):
        start = above.rfind("/*")
        line = text.rfind("\n", 0, start) + 1
        if not text[line:start].strip():
            at = line
    return at


def chunks(lo, hi, word, owner, named, mine, settled):
    """Everything in the read-only data, in order, as [start, end, kind, who].

    kind is one of
      done     a piece whose C file already owns all its tables (who: the file)
      table    a jump table (who: the ledger row of its function)
      emitted  other bytes in a piece a C file owns, which it already produces
      free     bytes that nothing accounts for yet
    """
    out = []
    for a in range(lo, hi, 4):
        piece = next((p for p in mine if p[0] <= a < p[1]), None)
        row = owner(word(a))
        if piece and piece[2] in settled:
            kind, who = "done", piece[2]
        elif row is not None:
            kind, who = "table", row
        elif piece:
            kind, who = "emitted", piece[2]
        else:
            kind, who = "free", None
        last = out[-1] if out else None
        if last and last[2] == kind and last[3] == who and not (kind == "table" and a in named):
            last[1] = a + 4
        else:
            out.append([a, a + 4, kind, who])
    # Inside a piece a C file already owned, a zero word that brings the next
    # table to 8 bytes from the start of that piece is the compiler's padding.
    for i, c in enumerate(out[:-1]):
        if c[2] != "emitted" or out[i + 1][2] != "table":
            continue
        base = next(p[0] for p in mine if p[0] <= c[0] < p[1])
        if (c[1] - 4 - base) % 8 == 4 and word(c[1] - 4) == 0:
            c[1] -= 4
            out[i + 1 : i + 1] = [[c[1], c[1] + 4, "free", None]]
    return [c for c in out if c[1] > c[0]]


def plan(fs, config, image, named, symbols, sources):
    """Work out the pieces and the source lines for one stage program.

    fs: ledger rows of its functions in address order. named: addresses known
    to start a table. symbols: addresses some code refers to by name. sources:
    text of each C file by path. Returns (pieces, before, after): pieces are
    (address, kind, file stem); before maps (file, function) to lines that go
    above that function; after maps a file to lines for its end.
    """
    vram, items = layout(config)
    first = items[0][0]
    text0 = next(off for off, kind, _ in items if kind in TEXT)
    lo, hi = vram, text0 - first + vram
    starts = [int(r["vram"], 16) for r in fs]
    tlo, thi = hi, starts[-1] + int(fs[-1]["bytes"])
    folder = str(Path(next(r["source"] for r in fs if r["source"].endswith(".c"))).parent)
    mine = [
        (a - first + vram, b - first + vram, f"{folder}/{name}.c") for a, b, name in owned(items)
    ]

    def word(a):
        return struct.unpack_from("<I", image, a - vram + first)[0]

    def data(a, b):
        return image[a - vram + first : b - vram + first]

    def owner(w):
        if not tlo <= w < thi or w % 4:
            return None
        i = bisect.bisect_right(starts, w) - 1
        return fs[i] if i >= 0 and w < starts[i] + int(fs[i]["bytes"]) else None

    def raw(a, b):
        """Source lines for bytes that nothing else accounts for."""
        cuts = sorted({a, b} | {x for x in symbols if a < x < b})
        if any(x % 4 for x in cuts):
            raise ValueError(f"a symbol inside D_{a:08X} is not on a word boundary")
        return [
            'RODATA_WORDS(D_%08X, "%s");'
            % (x, ", ".join(f"0x{w:08X}" for w in struct.unpack(f"<{(y - x) // 4}I", data(x, y))))
            for x, y in zip(cuts, cuts[1:])
        ]

    # A C file is settled when every table of its functions is inside its own piece.
    apart = set()
    for a in range(lo, hi, 4):
        row = owner(word(a))
        if row is not None and row["source"].endswith(".c"):
            if not any(p[0] <= a < p[1] and p[2] == row["source"] for p in mine):
                apart.add(row["source"])
    settled = {p[2] for p in mine} - apart
    for src in sorted(apart):
        if "RODATA_FILE(" in sources.get(src, ""):
            raise ValueError(f"{src} has file marks, and tables outside its piece. Lay it out by hand.")

    pieces = [(lo, "rodata", None)]
    before = collections.defaultdict(list)
    after = collections.defaultdict(list)
    regions = collections.Counter()
    file, base, last_owner = None, None, None
    free = None  # unclaimed bytes since the last claimed chunk, as (start, end)
    effect = None  # (address, lines) of the effect header's bytes waiting for the next table

    def close():
        """The file's run ends. A waiting effect header goes to the end of the file."""
        nonlocal effect
        if effect:
            after[file].extend(effect[1] + [EFFECT])
            effect = None

    def assembly(at):
        if pieces[-1][1] != "rodata":
            pieces.append((at, "rodata", None))

    for start, end, kind, who in chunks(lo, hi, word, owner, named, mine, settled):
        if kind == "free":
            free = (free[0] if free else start, end)
            continue
        src = who["source"] if kind == "table" else who
        fa, fb = free or (start, start)
        key = (src, who["name"]) if kind == "table" else None
        if kind == "done" or not src.endswith(".c"):
            # nothing to change here. Bytes in front of it stay assembly data.
            if file is not None:
                close()
            if fb > fa or kind == "table":
                assembly(fa)
            if kind == "done":
                pieces.append((start, ".rodata", Path(src).stem))
            file, base = None, None
        elif src != file:
            if file is None:
                at = start  # what comes before stays assembly data
                if fb > fa:
                    assembly(fa)
            else:
                close()
                at = fa + (fb - fa) % 8 if kind == "table" else start
                after[file].extend(raw(fa, at))
            if at < start:
                before[key].extend(raw(at, start))
            pieces.append((at, ".rodata", Path(src).stem))
            file, base = src, at
        elif kind == "emitted":
            lines = raw(fa, start)
            if data(start, end) == EFFECT_BYTES and EFFECT in sources[src]:
                effect = (start, lines)  # its include must come down to here
            elif lines:
                raise ValueError(f"unclaimed data before bytes that {src} emits at {start:08X}")
        else:
            lines = []
            if effect:
                at, lines = effect[0], list(effect[1])
                if (start - base) % 8 and (start - at) % 8 == 0:
                    regions[src] += 1
                    lines.append(f"RODATA_FILE({regions[src]:02d});")
                    base = at
                lines.append(EFFECT)
                effect = None
            if (start - base) % 8 == 0:
                blob = fb
                if (fb - fa) % 8 == 4 and data(fb - 4, fb) == bytes(4):
                    blob -= 4  # the compiler's own alignment padding
                if blob > fa and who is last_owner:
                    raise ValueError(f"data between two tables of {who['name']}")
                lines += raw(fa, blob)
            else:
                if who is last_owner:
                    raise ValueError(f"alignment changes inside {who['name']}")
                at = fa + (fb - fa) % 8
                regions[src] += 1
                lines += raw(fa, at) + [f"RODATA_FILE({regions[src]:02d});"] + raw(at, fb)
                base = at
            before[key].extend(lines)
        free = None
        if kind == "table":
            last_owner = who
    if file is not None:
        close()
    if free:
        assembly(free[0])
    return pieces, before, after


def migrate(root, fs, named, symbols, main=False):
    """Rewrite one program's configuration and sources under root. Returns a summary, or ''.

    fs holds the ledger rows of one stage program, or with main those of the
    main program: its own functions and the library's, in address order.
    """
    c_files = sorted({r["source"] for r in fs if r["source"].endswith(".c")})
    if main:
        cfg_path = root / MAIN
    else:
        archive, chunk = Path(c_files[0]).parts[1:3]
        cfg_path = root / "config/overlay" / f"splat.us.{archive}" / (chunk + ".yaml")
    config = cfg_path.read_text()
    image = (root / option(config, "target_path")).read_bytes()
    sources = {src: (root / src).read_text() for src in c_files}
    pieces, before, after = plan(fs, config, image, named, symbols, sources)
    vram, items = layout(config)
    first = items[0][0]
    text0 = next(off for off, kind, _ in items if kind in TEXT)
    found = [m for m in pieces_of(config) if int(m[2], 16) < text0]
    wanted = [(a - vram + first, kind, stem) for a, kind, stem in pieces]
    every = [x for v in list(before.values()) + list(after.values()) for x in v]
    if wanted == [(int(m[2], 16), m[3], m[4]) for m in found] and not every:
        return ""
    indent = found[0][1]
    lines = [
        f"{indent}- [0x{off:X}, {kind}" + (f", {stem}]" if stem else "]") + "\n"
        for off, kind, stem in wanted
    ]
    # comments between the old pieces described the old layout: one note replaces them
    head = config[: found[0].start()]
    note = "".join(f"{indent}{x}\n" for x in NOTE)
    if head.endswith(note):
        note = ""
    cfg_path.write_text(head + note + "".join(lines) + config[found[-1].end() :])

    def drop_include(text, limit):
        top = text.find(EFFECT + "\n")
        if top < 0 or top > limit:
            raise ValueError("the effect header is not included above the place its bytes belong")
        return text[:top] + text[top + len(EFFECT) + 1 :], len(EFFECT) + 1

    edits = collections.defaultdict(list)
    for (src, name), add in before.items():
        if add:
            edits[src].append((name, add))
    for src in set(edits) | {s for s, v in after.items() if v}:
        text = sources[src]
        for name, add in edits[src]:
            at = definition(text, name)
            if at is None:
                raise ValueError(f"{src}: cannot find {name}")
            if EFFECT in add:
                text, moved = drop_include(text, at)
                at -= moved
            text = text[:at] + "\n".join(add) + "\n" + text[at:]
        if after[src]:
            if EFFECT in after[src]:
                text, _ = drop_include(text, len(text))
            text = text.rstrip("\n") + "\n\n" + "\n".join(after[src]) + "\n"
        (root / src).write_text(text)
    return (
        f"{len([p for p in pieces if p[1] == '.rodata'])} C pieces, "
        f"{sum(x.startswith('RODATA_FILE') for x in every)} file marks, "
        f"{sum(x.startswith('RODATA_WORDS') for x in every)} word blocks, "
        f"{sum(x == EFFECT for x in every)} moved includes"
    )

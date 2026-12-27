"""The ladder: solve each function with the cheapest method that works.

  ./mml auto      rung 0. Machine translation, no person or model. Records
                  every function it gets exactly right.
  ./mml brief     rung 1 and up. Everything a worker needs for one function
                  on one page: instructions, the machine draft and where it
                  misses, the closest solved function, existing declarations.
  ./mml submit    test a draft. If exact, record it and copy it to every
                  function with the same instruction shape.
  ./mml defer     give up on a function and pass it to a stronger worker.
  ./mml batch     status, check, spread or merge a batch of recorded drafts.
                  spread copies every recorded draft to its look-alikes again,
                  for use after other drafts changed what a file declares.

Nothing here edits the checkout until ./mml batch merge. Recorded drafts live
in .mml/batches/NAME/files as full copies of the changed source files, so any
number of workers can share one checkout. Only ./mml verify records progress.
"""

import collections
import contextlib
import csv
import difflib
import fcntl
import hashlib
import os
import re
import subprocess
import sys
import tempfile
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import focus
import workqueue
import stage_rodata
import switches
import refine
import pairing
import rawwords
from toolchain import HERE, PYTHON, ROOT, STATE

BATCHES = STATE / "batches"
COMMANDS = ("pair", "switches", "refine", "auto", "brief", "submit", "defer", "batch")
OPEN, CLOSE = "/*<batch*/", "/*batch>*/"
MACHINE = "/* Machine translation. Byte-exact, not yet read or named by a person. */"
# W_ADDRESS is data inside a weapon program (see the symbol lists under config/overlay/splat.us.ARM*).
SYMBOL = re.compile(r"\b(?:func|D|W|jtbl)_[0-9A-Fa-f]{8}\b")
NUMBER = re.compile(r"(?<![\w.])-?(?:0[xX][0-9A-Fa-f]+|\d+)(?![\w.])")
LITERAL = re.compile(r"(?<![\w.])(?:0[xX][0-9A-Fa-f]+|\d+)(?![\w.xX])")
USED = re.compile(r"\bjal\s+(\w+)|%(?:hi|lo)\((\w+)")
GUARD = re.compile(r"(?ms)^#ifndef (STAGE_\w+_H)\n#define \1\n(.*?)^#endif[^\n]*\n")
TYPEDEF = re.compile(r"(?ms)^typedef\b[^;{]*(?:\{.*?^\}[^;\n]*)?;\n")
# Failed drafts of one function by one worker before `submit` says stop. Measured on
# 2026-12-25 from a batch's own attempts.csv: of 611 hand drafts that ended exact, 99%
# needed at most 20 failed ones first, while the 11 cases past 20 held two thirds of
# all failed submits. The longest, 1,714 scripted variants, never matched. A second
# worker recorded that function after one failed submit. See docs/PLAYBOOK.md.
CAP = 20
ONE_LINE = re.compile(r"^(?!typedef|return|#)[A-Za-z_][^{}=]*;$")
# The name line of an old-style definition: `s32 f(a, b)` with nothing after it.
OLD_STYLE = re.compile(r"^[A-Za-z_][\w \*]*\b\w+\((?:\w+(?:, ?\w+)*)?\)$")
TABLE_CALL = re.compile(r"\*\(&(D_[0-9A-F]{8}) \+ \((.+?) \* 4\)\)\(")
CONTEXT_TAIL = "\ntypedef s32 M2C_UNK; typedef s8 M2C_UNK8; typedef s16 M2C_UNK16;\n"
# Translator settings to try, in order. Measured on 300 functions the plain
# setting missed: --gotos-only, --no-andor, --no-casts, --reg-vars and four
# targeted rewrites together solved 3 more. One setting is enough.
VARIANTS = {"plain": []}


# ---------------------------------------------------------------- batch store


class Batch:
    """A private folder of recorded drafts. Safe for several writers at once."""

    def __init__(self, name):
        if name in (".", "..") or not re.fullmatch(r"[\w.-]+", name):
            raise ValueError("Batch names use letters, digits, dot, dash, underscore.")
        self.name = name
        self.dir = BATCHES / name
        for sub in ("files", "drafts", "locks", "context"):
            (self.dir / sub).mkdir(parents=True, exist_ok=True)

    def shadow(self, source):
        return self.dir / "files" / source

    def stale(self, source):
        """True when the checkout's file changed after the batch copied it."""
        mark = self.dir / "base" / (source + ".sha1")
        now = hashlib.sha1((ROOT / source).read_bytes()).hexdigest()
        return mark.is_file() and mark.read_text().strip() != now

    def text(self, source):
        path = self.shadow(source)
        if not path.is_file():
            return (ROOT / source).read_text()
        if self.stale(source):
            raise ValueError(
                f"{source} changed in the checkout after batch {self.name} recorded "
                "drafts for it. Merge that batch first or pick a new --batch name."
            )
        return path.read_text()

    def write(self, source, text):
        path = self.shadow(source)
        mark = self.dir / "base" / (source + ".sha1")
        if not path.is_file():
            mark.parent.mkdir(parents=True, exist_ok=True)
            mark.write_text(hashlib.sha1((ROOT / source).read_bytes()).hexdigest())
        path.parent.mkdir(parents=True, exist_ok=True)
        # Readers see the old or the new source, never a partially written file.
        tmp = path.with_suffix(f".{os.getpid()}.{time.monotonic_ns()}")
        tmp.write_text(text)
        tmp.replace(path)

    @contextlib.contextmanager
    def lock(self, key):
        name = hashlib.sha1(key.encode()).hexdigest()[:16]
        with open(self.dir / "locks" / name, "w") as f:
            fcntl.flock(f, fcntl.LOCK_EX)
            try:
                yield
            finally:
                fcntl.flock(f, fcntl.LOCK_UN)

    def rows(self, table):
        path = self.dir / (table + ".csv")
        if not path.is_file():
            return []
        with self.lock(table), path.open() as f:
            return list(csv.DictReader(f))

    def append(self, table, row):
        path = self.dir / (table + ".csv")
        with self.lock(table):
            new = not path.is_file()
            with path.open("a", newline="") as f:
                out = csv.DictWriter(f, list(row))
                if new:
                    out.writeheader()
                out.writerow(row)

    def recorded(self):
        return {r["label"]: r for r in self.rows("results")}


class World:
    """The verified commit: its ledger, its queue and its cached listings."""

    def __init__(self, git):
        self.git = git
        self.head, self.report, self.cache, rows = focus.verified_inputs(git)
        self.rows = {
            workqueue.label(r): r for r in rows if r["realm"] in ("stage", "engine")
        }
        self.all = rows
        self.tasks = workqueue.load(self.head)
        self.task = {}
        for t in self.tasks:
            for where in t["Locations"].split():
                self.task[where] = t
        self.families = collections.defaultdict(list)
        for t in self.tasks:
            self.families[t["Leader"]].append(t)

    def row(self, function, archive):
        return focus.select(self.all, function, archive)

    def listing(self, label):
        """Instruction text of an unmatched function, or None."""
        row = self.rows.get(label)
        if not row or not row["source"].endswith(".c"):
            return None
        source = Path(row["source"])
        path = (
            self.cache / "asm" / source.parent.relative_to("src")
            / "nonmatchings" / source.stem / (row["name"] + ".s")
        )  # fmt: skip
        return path if path.is_file() else None

    def link_names(self, row):
        """address -> name for all that a draft in this row's program can name.

        The main program's names come from its linked symbols. A stage adds
        every name the split wrote for it: each one is a label there or is
        given an address in the stage's list of outside symbols.
        """
        names = linked_names((self.cache / "build/generated.rock_neo.syms.txt").read_text())
        if row["realm"] == "stage":
            folder = self.cache / "asm" / Path(row["source"]).parent.relative_to("src")
            found = set()
            for path in folder.rglob("*.s"):
                found.update(re.findall(r"\b((?:D|W|func|jtbl)_([0-9A-F]{8}))\b", path.read_text()))
            for name, value in found:
                names[int(value, 16)] = name
        return names

    def gp(self, row):
        """The main program's small-data pointer. A stage has none."""
        if row["realm"] == "stage":
            return None
        value = re.search(r"(?m)^\s*gp_value:\s*(0x[0-9A-Fa-f]+)", (ROOT / stage_rodata.MAIN).read_text())
        return int(value[1], 16) if value else None

    def family(self, label):
        """Every location that shares the instruction shape of this function."""
        task = self.task.get(label)
        if not task:
            return []
        out = []
        for t in self.families[task["Leader"]]:
            out += t["Locations"].split()
        return [x for x in out if x != label]


def linked_names(text):
    """address -> name from the list of linked symbols.

    The compiler marks the start of every object file with a name of its own.
    A function that happens to be first in its file is not called by that.
    """
    names = {}
    for name, value in re.findall(r"(?m)^([A-Za-z_]\w*) = 0x([0-9a-fA-F]+);", text):
        if not name.startswith("__gnu_compiled"):
            names.setdefault(int(value, 16), name)
    return names


def who():
    return os.environ.get("MML_WORKER", "lead")


# --------------------------------------------------------------------- trials


def trial(row, text):
    """Link one whole replacement file and compare one function in it."""
    with tempfile.NamedTemporaryFile("w", suffix=".c", prefix="mml-ladder-") as f:
        f.write(text)
        f.flush()
        p = subprocess.run(
            [sys.executable, "-B", str(HERE / "cli.py"), "try", row["name"],
             "--archive", row["archive"], "--file", f.name, "--all"],
            cwd=ROOT, capture_output=True, text=True,
        )  # fmt: skip
    lines = (p.stdout + p.stderr).strip().splitlines()
    lines = [x.replace(f.name, row["source"]) for x in lines]
    for i, line in enumerate(lines):
        word = line.split(" ")[0]
        if word in ("EXACT", "DIFFERENT", "CHECK"):
            return word, [x for x in lines[i:] if "Only ./mml verify" not in x]
    kept = [x for x in lines if not x.startswith(("Testing this", "FAIL:"))][1:]
    # a draft that never reached the compiler has only the FAIL line to show
    return "ERROR", kept or [x[:300] for x in lines if x.startswith("FAIL:")][:2]


def wrap(draft):
    return OPEN + "\n" + draft.strip("\n") + "\n" + CLOSE


def drop_known_types(draft, base):
    """Leave out type definitions the file already has, word for word.

    A second definition of a type does not compile, even an identical one.
    Blocks under a STAGE_..._H guard are left alone. The guard handles those.
    """
    guarded = [m.span() for m in GUARD.finditer(draft)]

    def swap(m):
        inside = any(a <= m.start() < b for a, b in guarded)
        return m[0] if inside or m[0] not in base else ""

    return TYPEDEF.sub(swap, draft)


def without(draft, names):
    """The draft minus its own declarations of these names.

    Used when the file already declares them another way. The file's version
    then applies, and the trial shows whether the code is still exact.
    """
    guarded = [m.span() for m in GUARD.finditer(draft)]
    for name in names:
        word = r"\b" + re.escape(name) + r"\b"
        line = re.compile(r"(?m)^(?!typedef)[A-Za-z_][^\n;{}=]*" + word + r"[^\n;{}=]*;[ \t]*\n")
        draft = line.sub("", draft)

        def swap(m, name=name):
            inside = any(a <= m.start() < b for a, b in guarded)
            named = re.search(r"\b" + re.escape(name) + r"\s*;\n$", m[0])
            return m[0] if inside or not named else ""

        draft = TYPEDEF.sub(swap, draft)
    return draft


def retype_prototype(base, name, draft, bare=False):
    """Make earlier one-line declarations of a function match its definition.

    Returns the changed file text, or None when there is nothing to change.
    Callers compiled against the old declaration are covered by the trial,
    which compares the whole stage program.

    With bare, or when the definition is old-style, the declaration keeps
    empty brackets and only its return type changes. A caller that passes no
    arguments still compiles then, which a full prototype would refuse.
    """
    start = r"(?m)^([A-Za-z_][^\n;{}()=]*\b" + re.escape(name) + r"\s*)\(([^;{}]*)\)"
    new_style = re.search(start + r"\s*\{", draft)
    m = new_style or re.search(start + r"[ \t]*\n(?:[^\n;{}]*;[ \t]*\n)+\{", draft)
    if not m:
        return None
    arguments = m[2] if new_style and not bare else ""
    signature = re.sub(r"\s+", " ", f"{m[1]}({arguments})") + ";"
    new, count = re.subn(start + r";[ \t]*$", lambda _: signature, base)
    return new if count and new != base else None


DECLARES = re.compile(
    r"(?m)^[ \t]*(?:extern[ \t]+)?([A-Za-z_][\w \t\*]*?)\b(func_[0-9A-Fa-f]{8})[ \t]*\([^;{}]*\)[ \t]*[;{]"
)
SAME_TYPE = {"int": "s32", "M2C_UNK": "s32", "long": "s32"}


def returns(text):
    """Return type of every func_ declaration or definition in the text, by name."""
    out = collections.defaultdict(set)
    for m in DECLARES.finditer(text):
        kind = re.sub(r"\s+", " ", m[1]).replace(" *", "*").strip()
        if kind and kind.split(" ")[0] not in ("return", "else", "do", "case", "goto"):
            out[m[2]].add(SAME_TYPE.get(kind, kind))
    return out


def new_return_types(draft, text, own):
    """Functions the draft declares with a return type the file does not use for them.

    The compiler accepts two declarations of one function inside two bodies,
    whatever they say. The clash only shows when that function is written,
    and by then the draft that caused it is recorded and cannot be changed.
    """
    have = returns(text)
    # only a function that is still to be written in this file can be blocked this way
    waiting = set(re.findall(r"(?m)^[ \t]*INCLUDE_ASM\([^\n]*\b(func_[0-9A-Fa-f]{8})\s*\)", text))
    return [
        (name, sorted(kinds)[0], sorted(have[name])[0])
        for name, kinds in sorted(returns(draft).items())
        if name != own and name in waiting and have.get(name) and not kinds & have[name]
    ]


NOISE = re.compile(
    r"warning: .* redefined|previous definition|^\s*\d*\s*\|| In function `|^In file included"
)


def main_error(lines):
    """The line that says what went wrong, past the warnings in front of it."""
    for line in lines:
        if not NOISE.search(line):
            return line
    return lines[0] if lines else ""


def submit(world, batch, label, draft, how, spread=True, quiet=False, dry=False):
    """Test a draft in its file as the batch has it. Record it when exact.

    With dry, nothing is written and nothing is counted: the same test, as a
    trial. ./mml try builds from the checkout, which lacks what other workers
    have recorded, so the two can disagree about a declaration.
    """
    row = world.rows[label]
    source, name = row["source"], row["name"]
    if label in batch.recorded():
        return "RECORDED", ["Already recorded in this batch."]
    note = []

    def place(text, retype):
        if retype:
            text = retype_prototype(text, name, draft, bare=retype == "bare") or text
        return focus.insert(text, name, wrap(drop_known_types(draft, text)))

    try:
        base, retype = batch.text(source), False
        odd = new_return_types(draft, base, name)
        if odd:
            other, mine, theirs = odd[0]
            raise ValueError(
                f"Your draft declares {other} as returning `{mine}`. This file already declares it as "
                f"returning `{theirs}`. Use that return type and cast where you use the result. "
                "Two forms compile now and stop that function from being written later."
            )
        status, lines = trial(row, place(base, retype))
        clash = set(re.findall(r"conflicting types for `(\w+)'", "\n".join(lines)))
        if status == "ERROR" and clash:
            # the file declares these another way: use the file's version
            original, draft = draft, without(draft, clash - {name})
            retype = name in clash and bool(retype_prototype(base, name, draft))
            again = trial(row, place(base, retype))
            if retype and again[0] == "ERROR" and re.search(
                r"too (few|many) arguments to function `" + re.escape(name), "\n".join(again[1])
            ):
                # a caller passes other arguments: change the return type only
                retype = "bare"
                again = trial(row, place(base, retype))
            if again[0] == "EXACT":
                status, lines = again
                kept = sorted(clash - {name})
                if kept:
                    note.append("Used the file's own declaration of " + ", ".join(kept) + ".")
                if retype:
                    note.append("An earlier declaration of it was changed to match.")
            else:
                draft, retype = original, False
        if status == "EXACT" and not dry:
            with batch.lock(source):
                current = batch.text(source)
                text = place(current, retype)
                if current != base:  # another worker recorded here meanwhile
                    status, lines = trial(row, text)
                if status == "EXACT":
                    batch.write(source, text)
    except ValueError as error:
        status, lines = "ERROR", [str(error)]
    if dry:
        return status, lines + (note if status == "EXACT" else [])
    differing = lines[0].split()[1] if status == "DIFFERENT" else ""
    batch.append(
        "attempts",
        dict(time=int(time.time()), label=label, status=status, differing=differing,
             how=how, who=who()),
    )  # fmt: skip
    if status != "EXACT":
        return status, lines
    lines = lines + note
    task = world.task.get(label, {})
    saved = batch.dir / "drafts" / (label + ".c")
    saved.parent.mkdir(parents=True, exist_ok=True)
    saved.write_text(draft)
    batch.append(
        "results",
        dict(label=label, leader=task.get("Leader", label), bytes=row["bytes"],
             sha256=row["sha256"], how=how, who=who()),
    )  # fmt: skip
    if spread:
        lines += spread_draft(world, batch, label, draft, quiet)
    return status, lines


# ------------------------------------------------- copying to the look-alikes


def instructions(path):
    out = []
    for line in path.read_text().splitlines():
        m = re.match(r"\s*/\*.*?\*/\s*(.*)", line)
        if m:
            text = re.sub(r"\s+", " ", m[1].strip())
            out.append(re.sub(r"\.L[0-9A-F]{8}", ".L", text))
    return out


def differences(a, b):
    """How one listing turns into another of the same shape.

    Returns symbol renames, number changes and the lines that fit neither.
    """
    symbols, numbers, other = {}, [], []
    for i, (x, y) in enumerate(zip(a, b)):
        if x == y:
            continue
        sx, sy = SYMBOL.findall(x), SYMBOL.findall(y)
        if len(sx) == len(sy) and SYMBOL.sub("S", x) == SYMBOL.sub("S", y):
            for p, q in zip(sx, sy):
                if symbols.setdefault(p, q) != q:
                    other.append((i, x, y))
            continue
        nx, ny = NUMBER.findall(x), NUMBER.findall(y)
        if len(nx) == len(ny) and NUMBER.sub("N", x) == NUMBER.sub("N", y):
            numbers += [(i, int(p, 0), int(q, 0)) for p, q in zip(nx, ny) if p != q]
        else:
            other.append((i, x, y))
    return symbols, numbers, other


def rename(draft, symbols):
    if not symbols:
        return draft
    words = "|".join(map(re.escape, symbols))
    return re.sub(r"\b(" + words + r")\b", lambda m: symbols[m[1]], draft)


def renumber(draft, numbers):
    """Change every literal with a changed value. None if the changes clash."""
    change = {}
    for _, old, new in numbers:
        for a, b in ((old, new), (-old, -new)):
            if a >= 0 and b >= 0 and change.setdefault(a, b) != b:
                return None

    def swap(m):
        value = int(m[0], 0)
        if value not in change:
            return m[0]
        return hex(change[value]) if m[0][:2].lower() == "0x" else str(change[value])

    return LITERAL.sub(swap, draft)


def own_names(text, source_label, target_label):
    """Names that carry the leader's address get the copy's address.

    A draft names its own types after its function (Actor_80101234). In the
    leader's own file those names are taken already, or they are defined
    inside the leader's body where the copy cannot see them.
    """
    a = re.fullmatch(r"func_([0-9A-F]{8})", source_label.split("/")[1])
    b = re.fullmatch(r"func_([0-9A-F]{8})", target_label.split("/")[1])
    if not (a and b):
        return text
    mine = re.compile(r"\b(?!(?:func|D|W|jtbl)_" + a[1] + r"\b)(\w+_)" + a[1] + r"\b")
    return mine.sub(lambda m: m[1] + b[1], text)


def adapt(world, source_label, target_label, draft):
    """The same draft for a look-alike, or (None, reason)."""
    a, b = world.listing(source_label), world.listing(target_label)
    if not a or not b:
        return None, "its file is not split into functions yet"
    a, b = instructions(a), instructions(b)
    if len(a) != len(b):
        return None, "different length"
    symbols, numbers, other = differences(a, b)
    symbols[source_label.split("/")[1]] = target_label.split("/")[1]
    if other:
        i, x, y = other[0]
        return None, f"+0x{4 * i:04x} {x}  ->  {y}"
    text = rename(draft, {k: v for k, v in symbols.items() if k != v})
    if world.rows[source_label]["source"] == world.rows[target_label]["source"]:
        text = own_names(text, source_label, target_label)
    if numbers:
        text = renumber(text, numbers)
        if text is None:
            return None, "one number changes two ways"
    return text, ""


def spread_draft(world, batch, label, draft, quiet=False):
    exact, left = 0, []
    done = batch.recorded()
    targets = [t for t in world.family(label) if t not in done and t in world.rows]
    for target in targets:
        text, why = adapt(world, label, target, draft)
        if text is None:
            left.append((target, why))
            continue
        status, lines = submit(world, batch, target, text, "copy", spread=False)
        if status == "EXACT":
            exact += 1
        elif status != "RECORDED":
            left.append((target, main_error(lines) or status))
    if not targets:
        return []
    out = [f"Copied to {exact} of {len(targets)} look-alikes."]
    if not quiet:
        out += [f"  left: {t}  {why[:110]}" for t, why in left[:12]]
        if left:
            out.append(
                "  For those, write a draft for one of them and submit it. "
                "It is copied to the rest."
            )
    return out


# ------------------------------------------------------- machine translation


def context(batch, source, text=None):
    """The file as the batch has it, preprocessed, as types for the translator."""
    text = batch.text(source) if text is None else text
    key = hashlib.sha1(text.encode()).hexdigest()[:16]
    path = batch.dir / "context" / (key + ".c")
    if not path.is_file():
        plain = re.sub(r"(?m)^[ \t]*(?:INCLUDE_ASM|RODATA_FILE|RODATA_WORDS)\(.*$", "", text)
        p = subprocess.run(
            ["cpp", "-P", "-Iinclude", "-D__asm__(...)=", "-D__attribute__(...)=", "-"],
            input=plain, cwd=ROOT, capture_output=True, text=True,
        )  # fmt: skip
        tmp = path.with_suffix(f".{os.getpid()}.{time.monotonic_ns()}")
        tmp.write_text(p.stdout + CONTEXT_TAIL)
        tmp.replace(path)
    return path


def tidy_machine(body):
    """Repair what the translator always gets wrong for this compiler."""
    tables = {m[1] for m in TABLE_CALL.finditer(body)}
    body = TABLE_CALL.sub(lambda m: f"{m[1]}[{m[2]}](", body)
    for table in tables:
        body = re.sub(
            rf"(?m)^extern \S+ {table};$", f"extern s32 (*{table}[])();", body
        )
    body = re.sub(r"(?m)[ \t]+/\* extern \*/$", "", body)
    # the marker sits on the function, below the declarations it needs
    return re.sub(r"(?m)^(?=[A-Za-z_][^;=\n]*\)\s*\{\s*$)", MACHINE + "\n", body, count=1)


def machine_draft(world, batch, label, flags=(), committed=False, above=None, listing=None):
    """Translate one function with no person or model. None if it cannot.

    With committed, the translator sees the file as committed, not as the batch
    has it. That is much faster across a whole queue, because one preprocessed
    file serves every function in it, but it misses declarations added by
    drafts recorded since.
    """
    if not (ROOT / "tools/m2c/m2c.py").is_file():
        return None
    if listing is None:
        listing = world.listing(label)
        if listing and int(world.task.get(label, {}).get("Computed jumps", 0)):
            # the translator needs the jump tables next to the code
            try:
                text, _ = switches.recover(world, label)
            except ValueError:
                return None
            with tempfile.TemporaryDirectory() as d:
                asm = Path(d) / "switch.s"
                asm.write_text(text)
                return machine_draft(world, batch, label, flags, committed, above, asm)
    if not listing:
        return None
    source = world.rows[label]["source"]
    # above: only the part of the file before the function, so the translator
    # relies on nothing declared further down. Exact, but one context per call.
    whole = (ROOT / source).read_text() if committed else None
    types = context(batch, source, above if above is not None else whole)
    p = subprocess.run(
        [str(PYTHON), "tools/m2c/m2c.py", "-t", "mipsel-gcc-c", "--valid-syntax",
         "--globals", "used", "--context", str(types), *flags, str(listing)],
        cwd=ROOT, capture_output=True, text=True,
    )  # fmt: skip
    body = p.stdout.strip()
    if p.returncode or not body or "M2C_ERROR" in body:
        return None
    head = '#include "auto_draft.h"\n' if "M2C_" in body or "NULL" in body else ""
    return head + tidy_machine(body) + "\n"


def auto(args, world, batch):
    tiers = set(args.tier.split(","))
    skip = set(batch.recorded())
    if not args.retry:  # a stopped run picks up where it left off
        skip |= {a["label"] for a in batch.rows("attempts") if a["how"][:4] == "auto"}
    tasks = [
        t for t in world.tasks
        if t["Tier"] in tiers and t["Target"] in world.rows
        and t["Source"].endswith(".c") and t["Target"] not in skip
        and (not args.archive or t["Target"].split("/")[0].lower() == args.archive.lower())
    ][: args.limit]  # fmt: skip
    print(f"Machine translation of {len(tasks)} functions, {args.jobs} at a time.")

    def one(task):
        label, near = task["Target"], None
        for name, flags in VARIANTS.items():
            draft = machine_draft(world, batch, label, flags, committed=True)
            if draft is None:
                continue
            status, lines = submit(world, batch, label, draft, "auto:" + name, quiet=True)
            if status == "ERROR":  # often a clash with a draft recorded meanwhile
                draft = machine_draft(world, batch, label, flags)
                if draft is None:
                    continue
                status, lines = submit(
                    world, batch, label, draft, "auto:" + name, quiet=True
                )
            if status == "EXACT":
                return label, name, lines
            if status == "DIFFERENT":
                count = int(lines[0].split()[1])
                if near is None or count < near:
                    near = count
        return label, None, near

    started = time.monotonic()
    with ThreadPoolExecutor(args.jobs) as pool:
        results = list(pool.map(one, tasks))
    hits = [r for r in results if r[1]]
    own = leftovers(args, world, batch)
    done = batch.recorded()
    size = sum({r["sha256"]: int(r["bytes"]) for r in done.values()}.values())
    print(
        f"{len(hits)} of {len(tasks)} exact with no model, "
        f"{time.monotonic() - started:.0f} s. By setting: "
        + ", ".join(f"{k} {sum(r[1] == k for r in hits)}" for k in VARIANTS)
    )
    print(
        f"Batch {batch.name} now holds {len(done)} recorded copies, "
        f"{len({r['sha256'] for r in done.values()})} distinct functions, {size:,} bytes."
    )
    if own[0]:
        print(
            f"{own[1]} of {own[0]} look-alikes that a copy did not fit were exact "
            "from their own translation."
        )
    print(f"Next: ./mml batch check {batch.name}, then ./mml batch merge {batch.name}")
    return 0


def leftovers(args, world, batch):
    """Translate look-alikes of solved functions that the copy did not fit.

    A copy fails when the other file declares a symbol differently. The
    translator, reading that file, often gets it right on its own.
    """
    done, left = batch.recorded(), {}
    tried = {a["label"] for a in batch.rows("attempts") if a["how"] == "auto:own"}
    for label in done:
        for other in world.family(label):
            if other not in done and other not in tried and world.listing(other):
                left.setdefault(world.rows[other]["sha256"], other)

    def one(label):
        draft = machine_draft(world, batch, label, committed=True)
        if draft is None:
            return False
        return submit(world, batch, label, draft, "auto:own", quiet=True)[0] == "EXACT"

    with ThreadPoolExecutor(args.jobs) as pool:
        results = list(pool.map(one, left.values()))
    return len(results), sum(results)


# ----------------------------------------------------------------- the brief


def declarations(text, wanted):
    """Top-level declarations that mention the wanted names, as one-liners."""
    found = collections.defaultdict(list)
    depth = start = 0
    head = None
    for i, ch in enumerate(text):
        if ch == "{":
            if depth == 0:
                head = text[start:i]
            depth += 1
            continue
        elif ch == "}":
            depth -= 1
            if depth == 0 and head.rstrip().endswith(")"):
                chunk, start = head.strip() + ";", i + 1
            else:
                continue
        elif ch == ";" and depth == 0:
            chunk, start = text[start : i + 1].strip(), i + 1
        else:
            continue
        if "{" in chunk or chunk.startswith("typedef"):
            continue
        line = re.sub(r"\s+", " ", chunk)
        for name in set(re.findall(r"\b\w+\b", line)) & wanted:
            if line not in found[name]:
                found[name].append(line)
    return found


def declared_below(below, wanted, known):
    """Declarations after the stub that the list from above does not show.

    A draft is pasted at the stub. A later declaration of the same name in
    another form stops the compile just as an earlier one does, and it was the
    most common reason for a failed draft on 2026-12-25.
    """
    plain = re.sub(r"(?s)/\*.*?\*/", "", below)
    plain = re.sub(r"(?m)^[ \t]*#.*$", "", plain)
    out = {}
    for name, lines in declarations(plain, wanted).items():
        fresh = [x for x in lines if x not in known.get(name, []) and "INCLUDE_ASM" not in x]
        if fresh:
            out[name] = fresh
    return out


def function_text(text, name):
    m = re.search(
        r"(?m)^[A-Za-z_][^\n;{}()]*\b" + re.escape(name) + r"\s*\([^;{}]*\)\s*\{", text
    )
    if not m:
        return None
    depth = 0
    for i in range(m.end() - 1, len(text)):
        depth += (text[i] == "{") - (text[i] == "}")
        if depth == 0:
            return text[m.start() : i + 1]
    return None


def closest(world, label, limit=1):
    """Solved functions most like this one, by operation sequence."""
    target = list(workqueue.operations(workqueue.instructions(world.rows[label])))
    bag, n = collections.Counter(target), len(target)
    solved, rough = {}, []
    for r in world.all:
        if r["form"] == "C" and r["realm"] == "stage":
            solved.setdefault(r["sha256"], r)
    for r in solved.values():
        size = int(r["bytes"]) // 4
        if 0.6 * n <= size <= 1.67 * n:
            ops = list(workqueue.operations(workqueue.instructions(r)))
            shared = sum((bag & collections.Counter(ops)).values())
            rough.append((2 * shared / (n + size), r, ops))
    rough.sort(key=lambda t: -t[0])
    out = []
    for score, r, ops in rough[:12]:
        ratio = difflib.SequenceMatcher(None, target, ops, autojunk=False).ratio()
        out.append((ratio, r))
    out.sort(key=lambda t: -t[0])
    return out[:limit]


def brief(args, world, batch):
    row = world.row(args.function, args.archive)
    label = workqueue.label(row)
    listing = world.listing(label)
    if row["form"] != "stub" or not listing:
        raise ValueError("Not an unmatched function in a C file. See ./mml queue.")
    done = batch.recorded().get(label)
    if done:
        print(f"{label} is already recorded in this batch ({done['how']}, by {done['who'] or 'the lead'}).")
        print("Count it as done. Its draft is in " + str(batch.dir / "drafts" / (label + ".c")))
        return 0
    family = world.family(label)
    task = world.task.get(label, {})
    print(f"{label}  {row['bytes']} bytes, {int(row['bytes']) // 4} instructions")
    print(f"File: {row['source']}")
    if family:
        print(
            f"Same shape as {len(family)} other locations. "
            f"An exact draft is copied to them ({task.get('Unlocks', '?')} bytes in all)."
        )
    text = batch.text(row["source"])
    stub = re.search(r"(?m)^[ \t]*INCLUDE_ASM\([^\n]*\b" + row["name"] + r"\s*\)", text)
    above = text[: stub.start()] if stub else text
    code, unnamed = stage_rodata.strip(listing.read_text()), []
    names = world.link_names(row) if rawwords.raw(code) else {}
    print("\n== Instructions ==")
    if names:
        # the split gives a function with geometry instructions as numbers only
        code, unnamed = rawwords.read(code, names, world.gp(row))
        print("(Uses the geometry unit. The split left it as raw words. They are read again here.")
        print(" Write the geometry instructions as the SDK's inline macros do. See docs/WORKER_BRIEF.md.)")
    for line in code.splitlines():
        m = re.match(r"\s*/\* \w+ (\w+) \w+ \*/\s*(.*)", line)
        if m:
            print(f"  {m[1][-4:]}  {re.sub(r'  +', ' ', m[2])}")
        elif line.strip().startswith((".L", "glabel")) or line.strip().endswith(":"):
            print(line.strip())
    if int(task.get("Computed jumps", 0)):
        try:
            _, tables = switches.recover(world, label)
            print("\n== Jump tables. Entry 0 is case 0 of the switch that uses the table ==")
            for name, (_, targets) in tables.items():
                print(f"  {name}: " + " ".join(t[-4:] for t in targets))
            print("  Write a plain switch. The compiler makes the table, and its place is checked.")
        except ValueError as error:
            print(f"\nNo safe reading of the jump tables: {error}")
    draft = machine_draft(world, batch, label, above=above)
    if draft:
        status, lines = trial(row, focus.insert(text, row["name"], wrap(draft)))
        print(f"\n== Machine draft: {status} ==")
        print(draft.strip())
        print("-- result --")
        print("\n".join(lines[:14]))
    names = {a or b for a, b in USED.findall(code)} | {row["name"]}
    known = declarations(context(batch, row["source"], above).read_text(), names)
    if unnamed:
        print("\n== No link name. A draft that declares one of these does not link ==")
        print("  Reach each through a named neighbour, with the offset on the symbol, not in the index.")
        for value in unnamed:
            near = rawwords.nearest(value, world.link_names(row))
            print(f"  D_{value:08X}" + (f" = {near}" if near else "  (nothing named within 0x1000 below it)"))
        names -= {f"D_{value:08X}" for value in unnamed}
    print("\n== Already declared in this file. Use these, do not redeclare ==")
    for name in sorted(known):
        for line in known[name][:2]:
            print("  " + line[:160])
    later = declared_below(text[stub.end() :] if stub else "", names, known)
    if later:
        print("== Declared further down this file. Your draft must agree with these too ==")
        for name in sorted(later):
            for line in later[name][:2]:
                print("  " + line[:160])
    # A jump table is made by the compiler from the switch. It is never declared.
    missing = sorted(
        n for n in names - set(known) - set(later) - {row["name"]} if not n.startswith("jtbl_")
    )
    if missing:
        print("== Not declared yet. Declare in your draft ==")
        print("  " + " ".join(missing))
    includes = dict.fromkeys(re.findall(r'(?m)^#include "([^"]+)"', text))
    print("== Headers this file includes ==\n  " + " ".join(includes))
    for ratio, r in closest(world, label):
        if ratio < 0.6:
            break
        body = function_text((ROOT / r["source"]).read_text(), r["name"])
        if body and body.count("\n") <= 120:
            print(
                f"\n== Closest solved function: {workqueue.label(r)} "
                f"(likeness {ratio:.2f}) in {r['source']} =="
            )
            print(body)
    print(
        f"\n== Submit ==\n./mml submit {row['name']} --archive {row['archive']} "
        f"--draft YOUR_FILE.c --batch {batch.name} --all"
    )
    cap, failed = submit_cap(), failed_drafts(batch.rows("attempts"), label, who())
    if cap:
        print(f"You have sent {failed} of at most {cap} failed drafts of this function.")
    return 0


# ---------------------------------------------------------- submit and defer


def submit_cap():
    """How many failed drafts of one function a worker may send. 0 means no cap."""
    try:
        return max(0, int(os.environ.get("MML_SUBMIT_CAP", CAP)))
    except ValueError:
        return CAP


def failed_drafts(attempts, label, name):
    """Drafts of this function by this worker that were not exact."""
    return sum(
        a["label"] == label and a["who"] == name and a["how"] == "draft" and a["status"] != "EXACT"
        for a in attempts
    )


def submit_command(args, world, batch):
    row = world.row(args.function, args.archive)
    label = workqueue.label(row)
    if label not in world.rows or row["form"] != "stub":
        raise ValueError("Not an unmatched stage function. See ./mml queue.")
    cap, failed = submit_cap(), failed_drafts(batch.rows("attempts"), label, who())
    if args.dry:
        status, lines = submit(world, batch, label, args.draft.read_text(), "draft", dry=True)
        print(f"{label}  {status}")
        print("\n".join(lines if args.all or status != "DIFFERENT" else lines[:25]))
        print("Dry run in the batch's copy of the file. Nothing recorded, nothing counted.")
        return 0 if status in ("EXACT", "RECORDED") else 1
    if cap and failed >= cap:
        print(
            f"{label}  STOP\n"
            f"{failed} drafts of this function were not exact. More variations rarely close it.\n"
            "Park it: ./mml defer with your best draft and one sentence on what still differs.\n"
            "A second pass by a stronger worker starts from that note and usually lands it.\n"
            "The lead can raise the limit with MML_SUBMIT_CAP."
        )
        return 1
    status, lines = submit(
        world, batch, label, args.draft.read_text(), "draft", spread=not args.no_copy
    )
    print(f"{label}  {status}")
    shown = lines if args.all or status != "DIFFERENT" else lines[:25]
    print("\n".join(shown))
    if len(shown) < len(lines):
        print(f"  ... {len(lines) - len(shown)} more lines. Use --all to see them.")
    if status == "EXACT":
        print(f"Recorded in batch {batch.name}. Only ./mml verify records progress.")
    return 0 if status in ("EXACT", "RECORDED") else 1


def defer(args, world, batch):
    row = world.row(args.function, args.archive)
    label = workqueue.label(row)
    if args.draft:
        saved = batch.dir / "deferred" / (label + ".c")
        saved.parent.mkdir(parents=True, exist_ok=True)
        saved.write_text(args.draft.read_text())
    batch.append("deferred", dict(label=label, who=who(), note=args.note))
    print(f"{label} deferred. The next ./mml queue lists it as hard.")
    return 0


# ------------------------------------------------------------ check and merge


def recheck(world, batch, text_of, jobs):
    """Retest recorded functions. Returns how many there are and the failures.

    An exact trial also proves that the whole stage program still agrees, so
    one function per file settles that file. Only a file that fails is retested
    function by function, to name what broke.
    """
    by_file = collections.defaultdict(list)
    for label in sorted(batch.recorded()):
        by_file[world.rows[label]["source"]].append(label)

    def one(label):
        row = world.rows[label]
        status, lines = trial(row, text_of(row["source"]))
        return label, status, lines

    with ThreadPoolExecutor(jobs) as pool:
        first = list(pool.map(one, [labels[0] for labels in by_file.values()]))
        again = [
            label
            for (_, status, _), labels in zip(first, by_file.values())
            if status != "EXACT"
            for label in labels[1:]
        ]
        results = first + list(pool.map(one, again))
    bad = [r for r in results if r[1] != "EXACT"]
    for label, status, lines in bad[:20]:
        print(f"  {label}  {status}  {lines[0][:120] if lines else ''}")
    return sum(map(len, by_file.values())), bad


def lift_headers(text, written):
    """Turn each shared block into a header. The first copy defines it."""

    def swap(m):
        name = m[1].lower()[:-2] + ".h"
        path = ROOT / "include" / name
        body = m[2].strip("\n")
        if not re.search(r"(?m)^#include", body):
            body = '#include "types.h"\n\n' + body
        guard = m[1]
        whole = f"#ifndef {guard}\n#define {guard}\n\n{body}\n\n#endif\n"
        if name not in written and not path.is_file():
            written[name] = whole
        if (written.get(name) or path.read_text()) != whole:
            return m[0]  # a different block under the same name stays in place
        return f'#include "{name}"\n'

    return GUARD.sub(swap, text)


def clean(text):
    """Strip batch markers and declarations that repeat an earlier line."""
    out, seen, inside, parameters = [], set(), False, False
    for line in text.split("\n"):
        if line == OPEN:
            inside = True
            continue
        if line == CLOSE:
            inside = False
            continue
        key = re.sub(r"\s+", " ", line.rstrip())
        # An old-style definition lists its parameter types between the name
        # line and the brace. They are part of the function, not declarations.
        if parameters and not key.startswith("{"):
            out.append(line)
            continue
        parameters = bool(OLD_STYLE.match(key))
        # only lines that start in the first column. Locals are indented.
        repeat = ONE_LINE.match(key) or key.startswith('#include "')
        if repeat and key in seen and inside:
            continue
        if repeat:
            seen.add(key)
        out.append(line)
    return re.sub(r"\n{3,}", "\n\n", "\n".join(out))


def hoist_helper(text):
    """One include of the machine-draft helpers, with the file's other includes."""
    line = '#include "auto_draft.h"\n'
    if line not in text:
        return text
    text = text.replace(line, "")
    lead = re.match(r"(?:#include[^\n]*\n)+", text)
    at = lead.end() if lead else 0
    return text[:at] + line + text[at:]


def merged(batch, source, written):
    text = lift_headers(batch.shadow(source).read_text(), written)
    return clean(hoist_helper(text))


def batch_command(args, world, batch):
    done = batch.recorded()
    bodies = {r["sha256"]: int(r["bytes"]) for r in done.values()}
    if args.action == "status":
        how = collections.Counter(r["how"].split(":")[0] for r in done.values())
        attempts = batch.rows("attempts")
        print(
            f"Batch {batch.name}: {len(done)} recorded copies, {len(bodies)} distinct "
            f"functions, {sum(bodies.values()):,} bytes."
        )
        print("  by method: " + ", ".join(f"{k} {v}" for k, v in sorted(how.items())))
        by = collections.defaultdict(lambda: [0, 0])
        for a in attempts:
            if a["how"] == "draft":
                by[a["who"]][0] += 1
                by[a["who"]][1] += a["status"] == "EXACT"
        for name, (tries, exact) in sorted(by.items()):
            print(f"  {name}: {tries} drafts submitted, {exact} exact")
        parked = {d["label"] for d in batch.rows("deferred")} - set(done)
        print(f"  deferred and still open: {len(parked)}")
        return 0
    if args.action == "spread":
        before = len(done)
        for label, r in sorted(done.items()):
            saved = batch.dir / "drafts" / (label + ".c")
            if not r["how"].startswith("copy") and saved.is_file():
                spread_draft(world, batch, label, saved.read_text(), quiet=True)
        after = batch.recorded()
        print(f"Copied recorded drafts again: {len(after) - before} more look-alikes fit.")
        return 0
    if args.action == "check":
        total, bad = recheck(world, batch, batch.text, args.jobs)
        print(f"{total - len(bad)} of {total} recorded copies are exact in the batch files.")
        return 1 if bad else 0
    if args.action == "replay":
        return replay(args, world, batch)
    sources = sorted({world.rows[label]["source"] for label in done})
    stranded = shared_files(world, batch.name, set(done), set(sources))
    if stranded and not args.alone:
        for name, count, files in stranded:
            print(
                f"Batch {name} also holds {count} recorded functions in {files} of these "
                "files that this batch does not."
            )
        names = " ".join(f"--from {n}" for n in [batch.name] + [x[0] for x in stranded])
        raise ValueError(
            "A merge writes whole files, so merging this batch alone would leave the other "
            f"unmergeable. Record them in one batch and merge that: ./mml batch replay NEW {names}. "
            "To merge this batch anyway, add --alone."
        )
    if world.git("status", "--porcelain", "--", *sources):
        raise ValueError("Merge needs the files it will write to be unchanged.")
    if any(batch.stale(source) for source in sources):
        raise ValueError("This batch was recorded against older source files.")
    written = {}
    for source in sources:
        (ROOT / source).write_text(merged(batch, source, written))
    for name, text in written.items():
        (ROOT / "include" / name).write_text(text)
    print(f"Wrote {len(sources)} source files and {len(written)} new headers.")
    total, bad = recheck(world, batch, lambda s: (ROOT / s).read_text(), args.jobs)
    print(f"{total - len(bad)} of {total} recorded copies are exact in the checkout.")
    if bad:
        print("Fix those or restore them with git checkout, then check again.")
        return 1
    print("Next: git add -A && ./mml verify --staged, then commit and ./mml verify.")
    return 0


def recorded_rows(name):
    """The results of a batch, read without creating anything."""
    path = BATCHES / name / "results.csv"
    if not path.is_file():
        return []
    with path.open() as f:
        return list(csv.DictReader(f))


def shared_files(world, name, mine, sources):
    """Other batches with unmerged functions in the files this one will write.

    Returns (batch, functions, files) for each. A function counts only while it
    is still unmatched at the verified commit and this batch does not hold it too.
    """
    out = []
    for folder in sorted(BATCHES.iterdir()) if BATCHES.is_dir() else []:
        if folder.name == name:
            continue
        files, count = set(), 0
        for r in recorded_rows(folder.name):
            row = world.rows.get(r["label"])
            if row and row["form"] == "stub" and row["source"] in sources and r["label"] not in mine:
                files.add(row["source"])
                count += 1
        if count:
            out.append((folder.name, count, len(files)))
    return out


def replay_plan(rows, have, source_of):
    """Which saved drafts to submit again, by source file, in first-recorded order.

    rows: results rows of the source batches in order, each with `draft`, the
    path of its saved text or None. Copies are left out because submitting
    their leader makes them again. Returns (plan, skipped): plan maps a source
    file to [(label, path)], skipped lists labels with no saved text.
    """
    plan, skipped, seen = {}, [], set(have)
    for r in rows:
        label = r["label"]
        if r["how"].startswith("copy") or label in seen:
            continue
        seen.add(label)
        source = source_of(label)
        if r["draft"] is None or source is None:
            skipped.append(label)
            continue
        plan.setdefault(source, []).append((label, r["draft"]))
    return plan, skipped


def replay(args, world, batch):
    """Record the saved drafts of other batches again in this one.

    Each draft goes through the ordinary submit, so it is tested next to every
    draft already here and copied to its look-alikes. Nothing is trusted from
    the old batch except the draft text.
    """
    if not args.source:
        raise ValueError("Name the batches to take drafts from: --from NAME, once for each.")
    rows = []
    for name in args.source:
        found = recorded_rows(name)
        if not found:
            raise ValueError(f"Batch {name} has no recorded drafts.")
        for r in found:
            path = BATCHES / name / "drafts" / (r["label"] + ".c")
            tidy = args.override / (r["label"] + ".c") if args.override else None
            if tidy and tidy.is_file():
                path = tidy
            rows.append(dict(r, draft=path if path.is_file() else None))

    def source_of(label):
        row = world.rows.get(label)
        return row["source"] if row and row["form"] == "stub" else None

    plan, skipped = replay_plan(rows, batch.recorded(), source_of)

    def one_file(items):
        out = []
        for label, path in items:
            status, lines = submit(world, batch, label, path.read_text(), "replay", quiet=True)
            out.append((label, path, status, lines[0][:160] if lines else ""))
        return out

    # Files run side by side. Drafts in one file keep their order, because a
    # later draft may use a type block an earlier one added.
    with ThreadPoolExecutor(args.jobs) as pool:
        results = [x for part in pool.map(one_file, plan.values()) for x in part]
    good = ("EXACT", "RECORDED")
    bad = [x for x in results if x[2] not in good]
    if bad:
        # a draft can lean on a declaration that arrives as a copy from another
        # file's draft, which may not have landed yet. One more try, one by one.
        results = [x for x in results if x[2] in good] + one_file([x[:2] for x in bad])
        bad = [x for x in results if x[2] not in good]
    names = ", ".join(args.source)
    print(
        f"Replayed {len(results)} drafts from {names} into {batch.name}: "
        f"{len(results) - len(bad)} exact, {len(bad)} not."
    )
    for label, _, status, why in bad:
        print(f"  {label}  {status}  {why}")
    if skipped:
        print(f"{len(skipped)} recorded drafts were skipped: no saved text, or no longer unmatched.")
    wanted = {r["label"] for r in rows if source_of(r["label"])}
    now = set(batch.recorded())
    print(f"{len(wanted & now)} of {len(wanted)} functions from {names} are recorded in {batch.name}.")
    for label in sorted(wanted - now)[:40]:
        print(f"  missing: {label}")
    if wanted - now:
        print("Fix those drafts and run the same command again. It only adds what is missing.")
        return 1
    print(f"Next: ./mml batch check {batch.name} && ./mml batch merge {batch.name}")
    return 0


# ----------------------------------------------------------------------- cli


def register(sub):
    def common(cmd, function=True):
        if function:
            cmd.add_argument("function", help="function name or hex address")
            cmd.add_argument("--archive", help="stage archive such as ST11")
        cmd.add_argument("--batch", default="current", help="batch name")
        return cmd

    pair = sub.add_parser("pair", help="assign two workers disjoint families in a shared batch")
    pair.add_argument("action", choices=("start", "status", "done"))
    pair.add_argument("--batch", required=True)
    pair.add_argument("--each", type=focus.positive, default=20)
    r = common(sub.add_parser("refine", help="score nearby declaration and store orders"))
    r.add_argument("--draft", type=Path, help="default: fresh machine draft")
    r.add_argument("--budget", type=focus.positive, default=16)
    r.add_argument("--submit", action="store_true", help="record only an exact linked result")
    r.add_argument("--no-copy", action="store_true")
    j = common(sub.add_parser("switches", help="jump tables: recover them, or give them to the C files"), False)  # fmt: skip
    j.add_argument("function", nargs="?")
    j.add_argument("--archive")
    j.add_argument("--own", action="store_true",
                   help="lead: give stage C files the jump tables of their functions")  # fmt: skip
    j.add_argument("--drafts", action="store_true", help="run m2c on recovered listings")
    j.add_argument("--copies", action="store_true", help="include reuse targets")
    j.add_argument("--limit", type=focus.positive, default=100000)
    j.add_argument("-j", "--jobs", type=focus.positive, default=4)
    a = common(sub.add_parser("auto", help="machine-translate the queue, keep what is exact"), False)  # fmt: skip
    a.add_argument("--tier", default="standard,hard")
    a.add_argument("--archive", help="only this archive, such as ST11 or rock_neo")
    a.add_argument("--limit", type=int, default=100000)
    a.add_argument("--retry", action="store_true", help="redo functions already tried")
    a.add_argument("-j", "--jobs", type=int, default=min(os.cpu_count() or 1, 10))
    common(sub.add_parser("brief", help="everything needed to write one function"))
    s = common(sub.add_parser("submit", help="test a draft, record and copy it if exact"))  # fmt: skip
    s.add_argument("--draft", type=Path, required=True)
    s.add_argument("--no-copy", action="store_true", help="do not copy to look-alikes")
    s.add_argument("--all", action="store_true", help="print every difference")
    s.add_argument(
        "--dry", action="store_true",
        help="test exactly as submit would, in the batch's copy of the file, and record nothing",
    )
    d = common(sub.add_parser("defer", help="pass a function to a stronger worker"))
    d.add_argument("--note", required=True, help="what was tried and where it misses")
    d.add_argument("--draft", type=Path, help="best draft so far")
    b = sub.add_parser("batch", help="inspect, recheck or merge recorded drafts")
    b.add_argument("action", choices=("status", "check", "spread", "merge", "replay"))
    b.add_argument("batch", nargs="?", default="current")
    b.add_argument("--from", dest="source", action="append", default=[], metavar="BATCH",
                   help="replay: a batch to take saved drafts from. Repeat for more")  # fmt: skip
    b.add_argument("--override", type=Path, metavar="FOLDER",
                   help="replay: ARCHIVE/FUNCTION.c files to use instead of the saved drafts")  # fmt: skip
    b.add_argument("--alone", action="store_true",
                   help="merge: go ahead although another batch changed the same files")  # fmt: skip
    b.add_argument("-j", "--jobs", type=int, default=min(os.cpu_count() or 1, 10))


def main(args, git):
    world = World(git)
    focus.check_trial_inputs(git, world.head, world.report)
    batch = Batch(args.batch)
    run = {
        "pair": pairing.run, "refine": refine.run, "switches": switches.scan, "auto": auto, "brief": brief, "submit": submit_command,
        "defer": defer, "batch": batch_command,
    }  # fmt: skip
    with pairing.session(args, world, batch, who()):
        return run[args.cmd](args, world, batch)

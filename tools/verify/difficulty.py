"""Rate every function in the work queue: a level from 1 to 5, a kind and a note.

The work queue (workqueue.py) says who should try a function first. This says how hard each
one is expected to be, in words a reader who does not write C can follow. The rating is a
judgment from the function's measurements and from the notes workers left with parked
drafts. It is not a forecast of time.

RULES is the list the report page prints. Change it together with kind().
"""

import csv

LEVELS = {1: "Free", 2: "Easy", 3: "Moderate", 4: "Hard", 5: "Very hard"}
TAKES = {
    1: "No writing. The tool copies it from its twin once the twin is matched.",
    2: "One or two drafts by a mid-tier worker.",
    3: "A careful draft or two. Sometimes parked for a stronger worker. "
    "The unsplit ones need mapping first.",
    4: "Several attempts by a strong worker. Some will be parked.",
    5: "Needs groundwork or a new technique first, then lead-level attention one at a time.",
}

# Instruction counts where the rating changes.
RAW_SMALL, SHORT, MENU_LARGE, LONG, GIANT = 60, 100, 150, 250, 500
CLOSE = 4  # an automatic draft this few instructions off is a head start
# Words in a worker's parked note that settle the kind.
HAND_WRITTEN = ("hand-written",)
BAD_SPLIT = ("function boundary", "function split", "split assigns")

# id: (level, title, what it is, what it takes)
KINDS = {
    "twin-near": (
        1, "Twins of easy or moderate functions",
        "Near-identical copies of a function that is itself easy or moderate.",
        "No writing. Each arrives when its twin is matched. A few need a small adjusted "
        "draft when the other file names something differently.",
    ),
    "twin-far": (
        1, "Twins of hard or very hard functions",
        "Near-identical copies of a function that is itself hard or very hard.",
        "No writing, but a long wait: they only arrive when the hard twin is matched.",
    ),
    "easy": (
        2, "Short, ordinary functions",
        f"Under {SHORT} instructions with simple flow, or the automatic draft was already "
        f"within {CLOSE} instructions.",
        "One or two drafts each by a mid-tier worker. The cheapest real progress.",
    ),
    "split": (
        2, "Wrong start or end point",
        "The map cuts the function at the wrong spot, so no draft can match as it stands.",
        "Fix the boundary in the stage map. The parked draft covers the true function.",
    ),
    "ordinary": (
        3, "Mid-sized ordinary functions",
        f"{SHORT} to {LONG - 1} instructions, no special feature.",
        "A careful draft or two each. Some get parked for a stronger worker.",
    ),
    "menu-s": (
        3, "Menu-style functions, compact",
        f"Pick one of several paths from a number. Under {MENU_LARGE} instructions.",
        "Written by hand: the automatic translator almost never lands these. "
        "The playbook lists the habits that work.",
    ),
    "raw-s": (
        3, "Main program, not split out yet: small",
        f"Still one block of raw assembly. Under {RAW_SMALL} instructions each.",
        "Their start and end must be mapped and a C file made first. Then most are easy.",
    ),
    "menu-m": (
        4, "Menu-style functions, large",
        f"The same kind with {MENU_LARGE} to {LONG - 1} instructions or many branching paths.",
        "Several attempts each by a strong worker. Expect some to be parked.",
    ),
    "long": (
        4, "Long or heavily branching functions",
        f"{LONG} to {GIANT - 1} instructions, or a great many branching paths, "
        "with no menu logic.",
        "Hard through size alone. Several attempts each by a strong worker.",
    ),
    "raw-m": (
        4, "Main program, not split out yet: mid-sized",
        f"Still raw assembly. {RAW_SMALL} to {LONG - 1} instructions each.",
        "Mapping first, then an ordinary to hard draft each.",
    ),
    "tangled": (
        4, "Functions that call through tables, with tangled flow",
        "They call other functions through a table and branch heavily around it.",
        "A strong worker each. The types of the table entries have to be worked out first.",
    ),
    "missed": (
        4, "Resisted an earlier attempt",
        "A real draft was tried and stayed a few instructions off, usually over which "
        "register the compiler picks.",
        "Remove helper locals, ask the compiler with ./mml lab, then try a bounded sweep. "
        "Each has a parked draft and a note.",
    ),
    "menu-l": (
        5, "Menu-style functions, very large",
        f"{LONG} instructions or more on top of the menu logic.",
        "Lead-level work, one at a time. Each is a small project.",
    ),
    "main-menu": (
        5, "Main program: menu-style functions",
        "Menu-style functions in the main program. Only a stage C file can own its jump "
        "tables so far.",
        "Blocked until the main program gets the same support. After that they are like "
        "the other menu-style ones.",
    ),
    "chip": (
        5, "Functions that use the 3D math chip",
        "They contain instructions for the console's geometry chip, which plain C cannot "
        "produce.",
        "The chip's instruction macros have to be set up first. After that, usually a "
        "hand-tuned draft each.",
    ),
    "raw-l": (
        5, "Main program, not split out yet: large",
        f"Still raw assembly. {LONG} instructions or more.",
        "Mapping first, then lead-level work.",
    ),
    "huge": (
        5, "Giant functions",
        f"{GIANT} instructions or more.",
        "Lead-level work. Best split into sections and matched piece by piece.",
    ),
    "asm": (
        5, "Hand-written assembly",
        "Written in assembly by the original programmers: stack swaps, break instructions, "
        "hand-tuned loops.",
        "C cannot express some of these at all. They may have to stay assembly.",
    ),
}  # fmt: skip

# In the order kind() tests them. A function takes the first rule that fits.
RULES = [
    ("Free", "The work queue marks it as a look-alike of another open function. It is listed "
     "as a twin of an easy or moderate function, or of a hard or very hard one."),
    ("Hand-written assembly (very hard)", "A worker's parked note says the routine was "
     "written in assembly."),
    ("Wrong start or end point (easy)", "A parked note says the function is cut at the "
     "wrong spot."),
    ("3D math chip (very hard)", "It contains at least one geometry-chip instruction."),
    ("Main program, not split out yet", "The queue's map-first tier. Menu-style ones are "
     f"very hard. The rest are moderate under {RAW_SMALL} instructions, hard from {RAW_SMALL} "
     f"to {LONG - 1} and very hard from {LONG}."),
    ("Menu-style", "It jumps through a table. In the main program it is very hard, because "
     "only a stage C file can own its jump tables so far. In a stage program it is moderate "
     f"under {MENU_LARGE} instructions, hard from {MENU_LARGE} to {LONG - 1} or with many "
     f"paths, and very hard from {LONG}."),
    ("Giant (very hard)", f"{GIANT} instructions or more."),
    ("Resisted an earlier attempt (hard)", "The queue records a real draft that missed."),
    ("Long or heavily branching (hard)", f"The queue flags {LONG} or more instructions, "
     "or many paths."),
    ("Calls through tables, tangled flow (hard)", "The queue flags an indirect call with "
     "complex flow."),
    ("Easy", f"Anything else under {SHORT} instructions, or whose automatic draft was within "
     f"{CLOSE} instructions, or with a similar solved function to start from."),
    ("Moderate", f"Everything that remains: ordinary functions of {SHORT} to {LONG - 1} "
     "instructions."),
]  # fmt: skip


def parked(state):
    """The note a worker left with each parked draft. The newest batch wins."""
    out = {}
    for path in sorted(state.glob("batches/*/deferred.csv"), key=lambda p: p.stat().st_mtime):
        with path.open() as f:
            for r in csv.DictReader(f):
                if r.get("label") and r.get("note"):
                    out[r["label"].strip()] = " ".join(r["note"].split())
    return out


def number(task, key):
    try:
        return int(float(task.get(key) or 0))
    except ValueError:
        return 0


def kind(task, note=""):
    """The kind of one queue row. A look-alike is "twin" until rate() sees its leader."""
    tier, reason = task["Tier"], task["Reason"]
    n, jumps = number(task, "Instructions"), number(task, "Computed jumps")
    main = task["Target"].startswith("rock_neo/")
    low = note.lower()
    if tier == "reuse":
        return "twin"
    if any(word in low for word in HAND_WRITTEN):
        return "asm"
    if any(word in low for word in BAD_SPLIT):
        return "split"
    if number(task, "Geometry ops"):
        return "chip"
    if tier == "map-first":
        if jumps:
            return "main-menu"
        return "raw-l" if n >= LONG else "raw-m" if n >= RAW_SMALL else "raw-s"
    if jumps:
        if main:
            return "main-menu"
        if n >= LONG:
            return "menu-l"
        return "menu-m" if n >= MENU_LARGE or "many paths" in reason else "menu-s"
    if n >= GIANT:
        return "huge"
    if tier == "hard":
        if "previous miss" in reason:
            return "missed"
        if "indirect call" in reason and "250+" not in reason and "many paths" not in reason:
            return "tangled"
        return "long"
    miss = task["Machine miss"]
    close = miss.isdigit() and int(miss) <= CLOSE
    if n < SHORT or close or task["Similar C"] or reason.startswith("short"):
        return "easy"
    return "ordinary"


def describe(task, what, leader, note):
    """One or two plain sentences about a function. leader is the kind of its twin."""
    n, branches = number(task, "Instructions"), number(task, "Branches")
    twin = what.startswith("twin")
    bits = []
    if twin:
        about = ""
        if leader in KINDS:
            level, title = KINDS[leader][:2]
            about = f", which is {LEVELS[level].lower()} ({title.lower()})"
        bits.append(f"Twin of {task['Leader']}{about}. Comes free when that one is matched.")
    unsplit = " Also not split out yet." if task["Tier"] == "map-first" else ""
    if what.startswith("raw"):
        bits.append("Not split out of the raw assembly yet. Mapping comes first.")
    if what == "main-menu":
        bits.append("Menu-style function in the main program. Waits for jump-table support "
                    "there." + unsplit)  # fmt: skip
    if what in ("menu-s", "menu-m", "menu-l"):
        bits.append("Menu-style: picks one of several paths from a number. "
                    "Hand-written draft needed.")  # fmt: skip
    if what == "chip":
        bits.append(f"Uses the 3D math chip ({number(task, 'Geometry ops')} chip "
                    "instructions)." + unsplit)  # fmt: skip
    if what == "asm":
        bits.append("Looks hand-written in assembly. May have to stay assembly.")
    if what == "split":
        bits.append("Cut at the wrong spot in the map. Fix the split, then the parked draft "
                    "should fit.")  # fmt: skip
    if n >= GIANT:
        bits.append(f"Giant: {n:,} instructions.")
    elif n >= LONG:
        bits.append(f"Long: {n} instructions.")
    if branches >= 40:
        bits.append(f"{branches} branches.")
    elif "many paths" in task["Reason"]:
        bits.append(f"Many paths ({branches} branches).")
    if number(task, "Backward edges") >= 3:
        bits.append(f"{number(task, 'Backward edges')} loops.")
    if not twin:
        if number(task, "Indirect calls"):
            bits.append("Calls through a table of functions.")
        miss = task["Machine miss"]
        if miss.isdigit():
            m = int(miss)
            if m <= 10:
                bits.append(f"Automatic draft was {m} instruction{'' if m == 1 else 's'} off: "
                            "start from it.")  # fmt: skip
            elif m <= 30:
                bits.append(f"Automatic draft was {m} instructions off.")
            else:
                bits.append(f"Automatic draft was far off ({m} instructions).")
        elif miss == "error" and what in ("easy", "ordinary"):
            bits.append("Automatic draft did not compile, so it is written from the listing.")
        if task["Similar C"]:
            bits.append(f"A similar solved function exists: {task['Similar C']}.")
        family = number(task, "Family")
        if task["Leader"] == task["Target"] and family > 1:
            bits.append(f"Has {family - 1} twin{'' if family == 2 else 's'}: matching it gives "
                        f"{number(task, 'Unlocks'):,} bytes in all.")  # fmt: skip
        if note:
            bits.append("Parked draft, with the worker's note: " + note)
    if not bits:
        bits.append("Plain function, no special feature.")
    return " ".join(bits)


def rate(tasks, notes):
    """One dict for each queue row: target, program, name, bytes, instructions, kind,
    level, note and tier."""
    first = {t["Target"]: kind(t, notes.get(t["Target"], "")) for t in tasks}
    out = []
    for t in tasks:
        target = t["Target"]
        what, leader = first[target], ""
        if what == "twin":
            leader = first.get(t["Leader"], "")
            what = "twin-far" if leader in KINDS and KINDS[leader][0] > 3 else "twin-near"
        program, name = target.split("/")
        out.append(
            dict(
                target=target, program=program, name=name, bytes=number(t, "Bytes"),
                instructions=number(t, "Instructions"), kind=what, level=KINDS[what][0],
                note=describe(t, what, leader, notes.get(target, "")), tier=t["Tier"],
            )  # fmt: skip
        )
    return out

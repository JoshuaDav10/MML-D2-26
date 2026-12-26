"""./mml twins SPEC.json --batch NAME [--show] [--submit] [--family] [--plain NAME] ARCHIVE/FUNCTION...

Fits a leader's exact draft to each look-alike in another stage file, tries it
with ./mml try and, with --submit, records it in the batch.

The leader draft has to be written so that it does not depend on the file it
is in (docs/WORKER_BRIEF.md, "A draft that fits every copy"): own types with
the function's address as a suffix, every call through a function-pointer
cast, data through a cast of the symbol's address. The spec is a JSON file:

  leader  "ST03/func_8010F474"
  draft   path of the leader's body, with no declarations of shared names
  decl    {name: "declaration to add when a file has none above the function"}
  ret     optional: the return type to give every copy instead of the file's
  force   optional: names whose "decl" line is always added

Names that differ from file to file (functions and data of the stage itself)
are matched by their position in the two listings.

Started in round two of 2026-12-26 as a lead's script. It recorded about 300
copies there. The figures are in docs/PLAYBOOK.md.
"""

import csv
import json
import os
import re
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
STATE = ROOT / ".mml"
SAFE_TYPES = {
    "void", "s8", "u8", "s16", "u16", "s32", "u32", "M2C_UNK", "char", "short", "int", "long",
    "unsigned", "signed", "const", "extern",
}  # fmt: skip


def register(sub):
    p = sub.add_parser(
        "twins", help="fit a leader's portable draft to its look-alikes, try each and record it"
    )
    p.add_argument("spec", type=Path, help="JSON file: leader, draft, decl, and optionally ret, force")
    p.add_argument("targets", nargs="*", metavar="ARCHIVE/FUNCTION")
    p.add_argument("--batch", required=True, help="the open batch to read from and record in")
    p.add_argument("--show", action="store_true", help="print the differences of a trial that is not exact")
    p.add_argument("--submit", action="store_true", help="record each copy with ./mml submit")
    p.add_argument(
        "--strict", action="store_true",
        help="kept for old command lines. A copy is always submitted only after an exact trial",
    )
    p.add_argument(
        "--family", action="store_true",
        help="also take every location of the leader's family that the batch has not recorded",
    )
    p.add_argument(
        "--plain", metavar="NAME",
        help="for a location still missing at the end, call NAME plainly, with no cast and no declaration",
    )
    p.add_argument(
        "--dir", type=Path, help="folder for briefs and generated drafts (default .mml/twins/BATCH)"
    )


def listing_symbols(brief):
    """Called functions and data symbols of a brief's listing, in order."""
    listing = brief[brief.index("== Instructions"):]
    if "\n== " in listing[5:]:
        listing = listing[: listing.index("\n== ", 5)]
    return [a or b for a, b in re.findall(r"jal (\w+)|%hi\((\w+)\)", listing)]


def brief_sections(brief):
    """The 'already declared' and 'declared further down' parts of a brief."""

    def cut(title):
        start = brief.find(title)
        if start < 0:
            return ""
        end = brief.find("\n== ", start + 4)
        return brief[start : end if end > 0 else len(brief)]

    return cut("== Already declared"), cut("== Declared further down")


def fit(body, lead_name, name, rename, ret=None, first_parameter=None):
    """The leader's body with this copy's names, return type and first parameter."""
    text = body
    if ret:
        text = re.sub(
            r"(?m)^[A-Za-z_][\w ]*?[\s\*]+" + re.escape(lead_name) + r"\(",
            lambda _: f"{ret} {lead_name}(", text, count=1,
        )  # fmt: skip
    if first_parameter:
        # A portable body takes `void *arg`. The file's own type is kept.
        text = re.sub(
            r"(?m)^([A-Za-z_][\w \*]*?" + re.escape(lead_name) + r"\()void \*arg\b",
            lambda m: m[1] + first_parameter + "arg", text, count=1,
        )  # fmt: skip
    # Type and macro names carry the leader's address as a suffix. Change that
    # first, then every symbol in one pass, so that no new name is renamed again.
    text = re.sub(
        r"\b(?!D_|func_)([A-Za-z]\w*?)_" + lead_name[5:] + r"\b",
        lambda m: f"{m[1]}_{name[5:]}", text,
    )  # fmt: skip
    names = {**rename, lead_name: name}
    pattern = "|".join(re.escape(a) for a in sorted(names, key=len, reverse=True))
    return re.sub(r"\b(" + pattern + r")\b", lambda m: names[m[1]], text)


def plain_calls(text, name):
    """Calls NAME without a cast and drops its declaration line from the head."""
    lines = text.splitlines(keepends=True)
    blank = next((i for i, line in enumerate(lines) if line.strip() == ""), 0)
    head = [line for line in lines[:blank] if not re.search(r"\b" + re.escape(name) + r"\b", line)]
    text = "".join(head + lines[blank:])
    return re.subn(r"\(\([^()]*\(\*\)\([^()]*\)\)" + re.escape(name) + r"\)\(", name + "(", text)


def common_prototype(line, name):
    """True for a prototype of NAME that uses only the common types, with or without parameter names."""
    m = re.match(r"\s*([\w \*]+?)\b" + re.escape(name) + r"\s*\(([^;{}()]*)\)\s*;\s*$", line)
    if not m or not set(re.findall(r"[A-Za-z_]\w*", m[1])) <= SAFE_TYPES:
        return False
    for parameter in m[2].split(","):
        words = re.findall(r"[A-Za-z_]\w*", parameter)
        types = words[:-1] if len(words) > 1 and words[-1] not in SAFE_TYPES else words
        if words and not (types and set(types) <= SAFE_TYPES):
            return False
    return True


def declarations(source, name, spec, rename, have, from_drafts, for_trial):
    """Declaration lines this copy needs above the function, from the spec's 'decl'."""
    lines = source.splitlines()
    stub = next(
        (i for i, line in enumerate(lines) if line.startswith("INCLUDE_ASM") and name + ")" in line),
        len(lines),
    )

    def mentions(symbol):
        found = []
        for i, line in enumerate(lines):
            # A definition further down counts as its own prototype.
            if re.match(r"[A-Za-z_][\w \*]*\b" + re.escape(symbol) + r"\s*\([^;{}]*\)\s*\{\s*$", line):
                line = line.rstrip().rstrip("{").rstrip() + ";"
            top = re.match(r"[A-Za-z_]", line) or re.match(r"\s+extern\b", line)
            # A RODATA_WORDS line supplies the bytes of a name. It does not declare it.
            if not top or not line.rstrip().endswith(";") or line.startswith(("INCLUDE_ASM", "RODATA_")):
                continue
            if re.search(r"\b" + re.escape(symbol) + r"\b", line):
                found.append((i, line.strip() if line[:1].isspace() else line))
        return found

    out = []
    for symbol, line in spec.get("decl", {}).items():
        local = rename.get(symbol, symbol)
        line = re.sub(r"\b" + re.escape(symbol) + r"\b", local, line)
        if symbol in spec.get("force", []):
            out.append(line)
            continue
        hits = mentions(local)
        above = [text for i, text in hits if i < stub]
        later = [text for i, text in hits if i > stub]
        in_brief = re.search(r"\b" + re.escape(local) + r"\b", have) is not None
        if above:
            continue  # declared before the function in this copy
        if in_brief and not later and not (for_trial and local in from_drafts):
            continue  # comes from a header
        if later:
            # A declaration inside another function's body cannot be copied to
            # file level: the file may declare the name another way further on.
            outer = [text for i, text in hits if i > stub and not lines[i][:1].isspace()]
            joined = "\n".join(outer or later)
            if line.startswith("extern"):
                m = re.search(r"^\s*(extern [^;]*\b" + re.escape(local) + r"\b[^;]*;)", joined, re.M)
                if m:
                    line = m[1]
            else:
                # A later prototype with narrow parameters does not agree with
                # empty brackets. Copy it whole when it only uses common types.
                whole = next((text.strip() for text in later if common_prototype(text, local)), None)
                m = re.search(r"^\s*([A-Za-z_][\w ]*?[\s\*]+)" + re.escape(local) + r"\s*\(", joined, re.M)
                if whole:
                    line = whole
                elif m:
                    line = f"{m[1].strip()} {local}();"
        out.append(line)
    return out


def top_names(source):
    return {
        m for line in source.splitlines() if re.match(r"[A-Za-z_]", line) and line.rstrip().endswith(";")
        for m in re.findall(r"\b(?:func_|D_)?[A-Za-z_]\w*\b", line)
    }  # fmt: skip


def family_missing(leader, recorded):
    rows = list(csv.DictReader((STATE / "queue.csv").open()))
    family = [r for r in rows if r.get("Leader") == leader or r.get("Target") == leader]
    places = sorted({place for r in family for place in r["Locations"].split()})
    return [place for place in places if place not in recorded]


def main(args):
    spec = json.loads(args.spec.read_text())
    batch = args.batch
    folder = args.dir or STATE / "twins" / batch
    folder.mkdir(parents=True, exist_ok=True)
    results = STATE / "batches" / batch / "results.csv"
    env = {**os.environ, "MML_WORKER": os.environ.get("MML_WORKER", "lead")}
    lead_arch, lead_name = spec["leader"].split("/")
    body = Path(spec["draft"]).read_text()

    def recorded():
        return {r["label"] for r in csv.DictReader(results.open())} if results.exists() else set()

    def run(*command):
        r = subprocess.run(["./mml", *command], cwd=ROOT, capture_output=True, text=True, env=env)
        return r.stdout + r.stderr

    def brief(arch, name):
        saved = folder / f"b_{arch}_{name}.txt"
        if not saved.exists() or "Instructions" not in saved.read_text():
            saved.write_text(run("brief", name, "--archive", arch, "--batch", batch))
        return saved.read_text()

    # ./mml brief refuses a function that is already recorded, so the leader's
    # brief has to be fetched here before the leader is submitted. It is kept.
    lead_brief = brief(lead_arch, lead_name)
    if "Instructions" not in lead_brief:
        print(f"FAIL: no brief for the leader {spec['leader']}. Fetch it before the leader is recorded.")
        return 1
    lead_symbols = listing_symbols(lead_brief)

    def one(target, plain=None):
        arch, name = target.split("/")
        if target in recorded():
            print(target, "already recorded")
            return
        text = brief(arch, name)
        if "Instructions" not in text:
            print(target, "NO BRIEF", text[-200:].replace("\n", " "))
            return
        symbols = listing_symbols(text)
        if len(symbols) != len(lead_symbols):
            print(target, "listing differs in shape")
            return
        rename = {a: b for a, b in zip(lead_symbols, symbols) if a != b}
        have, below = brief_sections(text)
        # ./mml try builds from the checkout and ./mml submit from the batch's
        # copy, which also holds the other workers' drafts. The declarations
        # are worked out for each.
        rel = re.search(r"^File: (\S+)", text, re.M)[1]
        checkout = (ROOT / rel).read_text()
        shared_path = STATE / "batches" / batch / "files" / rel
        shared = shared_path.read_text() if shared_path.exists() else checkout
        from_drafts = top_names(shared) - top_names(checkout)
        own = re.search(
            r"^\s*(?!//)([A-Za-z_][\w ]*?[\s\*]+)" + re.escape(name) + r"\s*\(", have + below, re.M
        )
        ret = spec.get("ret") or (own[1].strip() if own else None)
        parameter = re.search(
            r"(?m)^[A-Za-z_][\w ]*?[\s\*]+" + re.escape(name)
            + r"\s*\(\s*([A-Za-z_][\w ]*?\s*\*)\s*\w*\s*[,)][^{]*?;",
            shared,
        )
        fitted = fit(body, lead_name, name, rename, ret, parameter[1] if parameter else None)
        record = "\n".join(declarations(shared, name, spec, rename, have, from_drafts, False))
        trial = "\n".join(declarations(checkout, name, spec, rename, have, from_drafts, True))
        record, trial = record + "\n\n" + fitted, trial + "\n\n" + fitted
        if plain:
            record, count = plain_calls(record, plain)
            trial, _ = plain_calls(trial, plain)
            print(f"   {plain} called plainly in {count} places")
        record_file = folder / f"tw_{arch}_{name}.c"
        trial_file = folder / f"tw_{arch}_{name}_try.c"
        record_file.write_text(record)
        trial_file.write_text(trial)
        # The trial is submit's own test in the batch's copy of the file, so
        # the trial and the submit cannot disagree about a declaration.
        result = run("submit", name, "--archive", arch, "--draft", str(record_file),
                     "--batch", batch, "--all", "--dry")
        m = re.search(r"(EXACT TRIAL|DIFFERENT\s+\d+ instruction positions differ[^\n]*)", result)
        if m:
            print(target, m[1])
            if args.show and "EXACT" not in m[1]:
                (folder / f"tw_{arch}_{name}.diff").write_text(result)
                for line in [x for x in result.splitlines() if x.startswith("  +0x")][:44]:
                    print("   ", line[:100])
        else:
            errors = [
                x for x in result.splitlines()
                if re.search(r"error|conflict|parse|undeclared|too (few|many)|FAIL", x) and "redefined" not in x
            ]  # fmt: skip
            print(target, "NO RESULT", [e[-150:] for e in errors[:3]] or result[-300:])
        exact = bool(m) and "EXACT" in m[1]
        if args.submit and exact:
            result = run("submit", name, "--archive", arch, "--draft", str(record_file), "--batch", batch, "--all")
            keep = [
                x for x in result.splitlines()
                if re.search(r"EXACT|Copied|left:|DIFFERENT|FAIL|ERROR|error|conflict|undeclared", x)
                and "redefined" not in x
            ]  # fmt: skip
            print("   submit:", " | ".join(k.strip()[:400] for k in keep[:8]) or result[-300:].strip())

    for target in args.targets:
        one(target)
    if args.family:
        for target in family_missing(spec["leader"], recorded()):
            one(target)
        if args.plain:
            for target in family_missing(spec["leader"], recorded()):
                one(target, plain=args.plain)
        left = " ".join(family_missing(spec["leader"], recorded()))
        print("missing after:" if args.submit else "not recorded yet (no --submit):", left)
    return 0

"""Fast local experiments using the last clean build. Never writes a score."""

import hashlib
import json
import os
import difflib
import re
import shutil
import subprocess as sp
import sys
import tempfile
import time
from pathlib import Path

from build_flags import flags
from compare import readrows
from origins import origin as program_origin
from toolchain import PYTHON, ROOT, STATE, check_tools, digest


def module(row):
    if row["realm"] == "engine":
        return "rock_neo"
    return row["archive"] + "." + Path(row["source"]).parts[2]


def scripts(name):
    if name == "rock_neo":
        return [
            "rock_neo.ld",
            "config/undefined_syms_auto.us.rock_neo.txt",
            "config/undefined_funcs_auto.us.rock_neo.txt",
            "build/rock_neo.names.ld",
        ]
    archive, part = name.split(".", 1)
    folder = f"config/overlay/splat.us.{archive}"
    return [
        name + ".ld",
        f"{folder}/undefined_syms_auto.us.{part}.txt",
        f"{folder}/undefined_funcs_auto.us.{part}.txt",
        f"build/{name}.syms.ld",
        "build/generated.rock_neo.syms.txt",
        f"build/{name}.names.ld",
    ]


def image(name):
    return "build/rock_neo.exe" if name == "rock_neo" else f"build/{name}.elf.bin"


def prepare(tree, output):
    """Keep just the linker inputs for modules with C source. No disc symlinks."""
    dest = output / "focus"
    dest.mkdir()
    rows = readrows(output / "audit.csv")
    modules = {
        module(r)
        for r in rows
        if r["realm"] in ("engine", "stage") and r["source"].startswith("src/")
    }
    files = set()
    hashes = {}
    for name in modules:
        paths = scripts(name)
        files.update(
            f for f in paths if not f.endswith(".syms.ld") or (tree / f).is_file()
        )
        script = (tree / paths[0]).read_text()
        objects = set(re.findall(r"\b(build/[\w./-]+\.o)\(", script))
        if not objects:
            raise ValueError(f"No objects in {name}")
        files.update(objects)
        files.add(image(name))
        hashes[name] = digest(tree / image(name))
    for f in (tree / "asm").rglob("*.s"):
        if "nonmatchings" in f.parts:
            files.add(f.relative_to(tree).as_posix())
    for rel in sorted(files):
        if ".." in Path(rel).parts or Path(rel).is_absolute():
            raise ValueError(f"Invalid cache path {rel}")
        (dest / rel).parent.mkdir(exist_ok=True, parents=True)
        shutil.copyfile(tree / rel, dest / rel)
    return dict(sorted(hashes.items()))


def select(rows, key, archive):
    found = [
        r
        for r in rows
        if (r["name"] == key or r["vram"] == key.lower().removeprefix("0x").upper())
        and (not archive or r["archive"].lower() == archive.lower())
    ]
    if not found:
        raise ValueError("Unknown function or archive. See ./mml targets.")
    if len(found) > 1:
        choices = ", ".join(sorted({r["archive"] for r in found}))
        raise ValueError(f"Ambiguous function. Specify --archive from {choices}")
    row = found[0]
    if row["realm"] == "sdk" or not row["source"].startswith("src/"):
        raise ValueError(
            "This address is outside the C files. Map it first or pick a stub from ./mml targets."
        )
    return row


def queue(rows, archive, minimum):
    known = {r["sha256"] for r in rows if r["realm"] == "stage" and r["form"] == "C"}
    chosen = {}
    for r in rows:
        if (
            r["form"] != "stub"
            or r["realm"] not in ("stage", "engine")
            or int(r["bytes"]) < 4 * minimum
        ):
            continue
        if archive and r["archive"].lower() != archive.lower():
            continue
        stage = r["realm"] == "stage"
        if stage and r["sha256"] in known:
            continue
        key = (r["realm"], r["sha256"] if stage else r["vram"])
        chosen.setdefault(key, r)
    return sorted(
        chosen.values(), key=lambda r: (int(r["bytes"]), r["archive"], r["vram"])
    )


def insert(source, name, draft):
    pattern = (
        r'(?m)^[ \t]*INCLUDE_ASM\s*\(\s*"[^"]+"\s*,\s*' + re.escape(name) + r"\s*\)\s*;"
    )
    result, count = re.subn(pattern, lambda _: draft + "\n", source)
    if count != 1:
        raise ValueError(f"Expected one INCLUDE_ASM for {name}, found {count}.")
    return result


def reference(cache, row, hashes):
    name = module(row)
    raw = (cache / image(name)).read_bytes()
    origin = program_origin("rock_neo" if name == "rock_neo" else row["archive"])
    start = int(row["vram"], 16) - origin
    expected = raw[start : start + int(row["bytes"])]
    if (
        hashlib.sha256(raw).hexdigest() != hashes.get(name)
        or hashlib.sha256(expected).hexdigest() != row["sha256"]
    ):
        raise ValueError("Local reference changed. Run ./mml verify.")
    return expected, origin, raw


def disasm(data, addr, tmp):
    path = tmp / "words.bin"
    path.write_bytes(data)
    text = sp.check_output(
        [
            "mipsel-elf-objdump",
            "-D",
            "-z",
            "-b",
            "binary",
            "-m",
            "mips:3000",
            "-EL",
            f"--adjust-vma={addr}",
            path,
        ],
        text=True,
    )
    return {
        int(k, 16) - addr: " ".join(v.split())
        for k, v in re.findall(r"^\s*([0-9a-f]+):\s+([0-9a-f]{8}.*)$", text, re.M)
    }


def trial_runner(tmp, cache):
    for key in ("asm", "config", "build"):
        (tmp / key).symlink_to(cache / key, target_is_directory=True)
    (tmp / "include").symlink_to(ROOT / "include", target_is_directory=True)
    env = dict(
        PATH=str(PYTHON.parent) + os.pathsep + os.environ["PATH"],
        LC_ALL="C",
        PYTHONNOUSERSITE="1",
        PYTHONDONTWRITEBYTECODE="1",
    )

    def run(cmd, data=None):
        result = sp.run(cmd, cwd=tmp, env=env, input=data, capture_output=True)
        for line in result.stderr.decode(errors="replace").splitlines():
            if result.returncode or not line.startswith("gprel.py: note:"):
                print(line, file=sys.stderr)
        result.check_returncode()
        return result.stdout

    return run


def preprocess(tmp, run, row, source):
    src = tmp / row["source"]
    src.parent.mkdir(parents=True, exist_ok=True)
    src.write_text(source)
    options = flags("CPP_FLAGS", row["realm"] == "stage", ROOT)
    return run(["cpp", *options, row["source"]])


def require_c_body(cc, name):
    body = re.findall(
        r"^\s*\.ent\s+"
        + re.escape(name)
        + r"\s*$(.*?)^\s*\.end\s+"
        + re.escape(name)
        + r"\s*$",
        cc.decode(),
        re.M | re.S,
    )
    if (
        len(body) != 1
        or ".frame" not in body[0]
        or re.search(r"\.(?:include|incbin)\b", body[0])
    ):
        raise ValueError(
            f"{name} has no independent C body. Replace its stub or use --draft."
        )


def compile_object(run, name, stage, pp):
    """Shared by linked trials and preprocessed permuter candidates."""

    def options(key):
        return flags(key, stage, ROOT)

    cc = run([ROOT / "bin/cc1-27", *options("CC_FLAGS")], pp)
    require_c_body(cc, name)
    asm = run(
        [PYTHON, ROOT / "tools/maspx/maspsx.py", "--no-macro-inc", "--expand-div"], cc
    )
    if not stage:
        asm = run([PYTHON, ROOT / "tools/gprel.py"], asm)
    asm = run([PYTHON, ROOT / "tools/patchasm.py"], asm)
    run(["mipsel-elf-as", *options("AS_FLAGS"), "-o", "trial.o"], asm)


def compile_one(tmp, cache, row, source):
    run = trial_runner(tmp, cache)
    pp = preprocess(tmp, run, row, source)
    name = row["name"]
    compile_object(run, name, row["realm"] == "stage", pp)
    return link_object(tmp, cache, row, run)


def link_object(tmp, cache, row, run):
    name = row["name"]
    symbols = run(["mipsel-elf-objdump", "-t", "trial.o"]).decode()
    matches = re.findall(
        r"^([\da-f]+)\s+.*?\bF\s+\.text\s+([\da-f]+)\s+" + re.escape(name) + r"$",
        symbols,
        re.M,
    )
    if len(matches) != 1:
        raise ValueError("Expected one compiled function symbol.")
    off, size = map(lambda x: int(x, 16), matches[0])
    paths = scripts(module(row))
    script = (cache / paths[0]).read_text()
    obj = "build/" + row["source"] + ".o"
    if obj + "(.text)" not in script:
        raise ValueError("Source object absent from link. Refresh with ./mml verify.")
    (tmp / "trial.ld").write_text(script.replace(obj + "(", "trial.o("))
    args = ["mipsel-elf-ld", "-o", "trial.elf", "-Map", "trial.map", "-T", "trial.ld"]
    for path in paths[1:]:
        if not path.endswith(".syms.ld") or (cache / path).is_file():
            args.extend(["-T", cache / path])
    run([*args, "--no-check-sections", "-nostdlib", "-s"])
    linked = (tmp / "trial.map").read_text()
    section = re.findall(
        r"^ \.text\s+0x([\da-f]+)\s+0x([\da-f]+) trial\.o$", linked, re.M
    )
    if len(section) != 1 or off + size > int(section[0][1], 16) or not size or size % 4:
        raise ValueError("Cannot establish the linked function range.")
    addr = int(section[0][0], 16) + off
    run(["mipsel-elf-objcopy", "-O", "binary", "trial.elf", "trial.bin"])
    return addr, size, (tmp / "trial.bin").read_bytes()


def lined_up(left, right):
    """Differences between two listings after lining them up by instruction.

    left, right: offset -> "word mnemonic operands", as disasm gives them.
    Returns (offset in the original, original lines, draft lines) for each
    place that differs. A draft that is one instruction longer differs at
    every later position when compared place by place; lined up, it differs
    in one. Branch targets are left out of the match, since they move too.
    So are call targets when the lengths differ: every function behind this
    one has moved by the difference.
    """
    moved = len(left) != len(right)

    def key(text):
        text = text.split(" ", 1)[1] if " " in text else text
        if re.match(r"(b|j\b)", text) or (moved and text.startswith("jal ")):
            text = re.sub(r"0x[0-9a-f]+$", "TARGET", text)
        return text

    a = [(i, key(left[i])) for i in sorted(left)]
    b = [(i, key(right[i])) for i in sorted(right)]
    match = difflib.SequenceMatcher(None, [k for _, k in a], [k for _, k in b], autojunk=False)
    out = []
    for kind, a0, a1, b0, b1 in match.get_opcodes():
        if kind != "equal":
            at = a[a0][0] if a0 < len(a) else (a[-1][0] + 4 if a else 0)
            out.append((at, [k for _, k in a[a0:a1]], [k for _, k in b[b0:b1]]))
    return out


def compare_trial(tmp, row, expected, origin, raw, addr, size, trial, limit=6):
    base = int(row["vram"], 16)
    start = addr - origin
    if start < 0 or start + size > len(trial):
        raise ValueError("Linked function is outside its module.")
    actual = trial[start : start + size]
    if base != addr:
        print(
            f"Moved from {base:08X} to {addr:08X}. Check earlier functions and alignment."
        )
    if actual != expected:
        left, right = disasm(expected, base, tmp), disasm(actual, addr, tmp)
        offsets = [
            i
            for i in range(0, max(size, len(expected)), 4)
            if expected[i : i + 4] != actual[i : i + 4]
        ]
        print(
            f"DIFFERENT  {len(offsets)} instruction positions differ. Expected {len(expected)} bytes, got {size}."
        )
        places = lined_up(left, right)
        moved = max(sum(len(x[1]) for x in places), sum(len(x[2]) for x in places))
        if len(expected) != size or 2 * moved < len(offsets):
            # place by place, everything after an added or missing instruction differs
            print(
                f"Lined up by instruction: {len(places)} places differ "
                f"({sum(len(x[1]) for x in places)} original instructions, "
                f"{sum(len(x[2]) for x in places)} in the draft)."
            )
            for at, ours, theirs in places[:limit]:
                print(f"  at +0x{at:04x}  original: " + ("; ".join(ours) or "(nothing)"))
                print("              draft:    " + ("; ".join(theirs) or "(nothing)"))
            return 1
        for i in offsets[:limit]:
            print(
                f"  +0x{i:04x}  {left.get(i, '(missing)'):<38} -> {right.get(i, '(missing)')}"
            )
        return 1
    if addr != base or raw != trial:
        pos = next(
            (i for i, (a, b) in enumerate(zip(raw, trial)) if a != b),
            min(len(raw), len(trial)),
        )
        print(
            f"CHECK LAYOUT  Function bytes agree. Module or placement differs. First file difference at 0x{pos:X}."
        )
        return 1
    print(
        f"EXACT TRIAL  {size} linked bytes at {base:08X}. Entire {module(row)} output agrees."
    )
    return 0


def verified_inputs(git):
    latest = STATE / "latest.json"
    if not latest.is_file():
        raise ValueError("Run ./mml verify first.")
    report = json.loads(latest.read_text())
    head = git("rev-parse", "HEAD")
    if report["commit"] != head or report["mode"] != "VERIFIED":
        raise ValueError("Need a clean verification of this commit. Run ./mml verify.")
    folder = STATE / "runs" / report["run"]
    if digest(folder / "audit.csv") != report["july_delta"]["ledger_sha256"]:
        raise ValueError("Changed function ledger. Run ./mml verify.")
    rows = readrows(folder / "audit.csv")
    return head, report, folder / "focus", rows


def check_trial_inputs(git, head, report):
    last = STATE / "last-attempt.json"
    if not last.exists() or json.loads(last.read_text()) != {
        "commit": head,
        "run": report["run"],
        "state": "passed",
    }:
        raise ValueError("Last clean run unfinished or failed. Run ./mml verify.")
    if git(
        "diff",
        "--name-only",
        "HEAD",
        "--",
        "Makefile",
        "include",
        "tools",
        "config",
        "bin",
        "mml",
    ):
        raise ValueError(
            "Build inputs changed. Use ./mml verify --staged for changes beyond a C file."
        )
    if (
        digest(ROOT / "bin/cc1-27") != report["compiler_sha256"]
        or check_tools() != report["tool_hashes"]
    ):
        raise ValueError("Tool change detected. Check ./mml doctor.")


def run_trial(args, git):
    started = time.perf_counter()
    head, report, cache, rows = verified_inputs(git)
    if args.cmd == "targets":
        chosen = queue(rows, args.archive, args.min_words)
        print(
            f"{len(chosen)} eligible targets at {head[:10]}. Stage copies grouped, previously credited bodies excluded."
        )
        for r in chosen[: args.limit]:
            print(
                f"{r['archive']:<9} {int(r['bytes']) // 4:>4} instructions  {r['name']:<26} {r['source']}"
            )
        return 0
    if "trial_images" not in report or not cache.is_dir():
        raise ValueError("Run ./mml verify to prepare fast trials.")
    if args.cmd == "test":
        check_tools()
        return sweep(cache, rows, report["trial_images"])
    row = select(rows, args.function, args.archive)
    expected, origin, raw = reference(cache, row, report["trial_images"])
    name = row["name"]
    path = Path(row["source"])
    print(
        f"{row['archive']}  {name}  {path}  ({row['form']} at {head[:10]})", flush=True
    )
    with tempfile.TemporaryDirectory(prefix="mml-trial-") as d:
        tmp = Path(d)
        if args.cmd == "show":
            draft = Path("drafts") / path.stem / (name + ".c")
            if (ROOT / draft).is_file():
                print("Unverified draft available:", draft)
            if row["form"] == "stub":
                asm = (
                    cache
                    / "asm"
                    / path.parent.relative_to("src")
                    / "nonmatchings"
                    / path.stem
                    / (name + ".s")
                )
                if asm.is_file():
                    print(asm.read_text())
                    return 0
            for offset, line in disasm(expected, int(row["vram"], 16), tmp).items():
                print(f"  +0x{offset:04x}  {line}")
            return 0
        check_trial_inputs(git, head, report)
        source = (args.file or ROOT / path).read_text()
        if args.draft:
            source = insert(source, name, args.draft.read_text())
        print(
            "Testing this file only. Other files come from the verified build. No progress credit.",
            flush=True,
        )
        addr, size, trial = compile_one(tmp, cache, row, source)
        limit = None if args.all else 6
        result = compare_trial(
            tmp, row, expected, origin, raw, addr, size, trial, limit
        )
    print(
        f"{1000 * (time.perf_counter() - started):.0f} ms. Only ./mml verify records progress."
    )
    return result


def register(sub):
    for name, help_text in [
        ("targets", "list uncredited C stubs from the last verified commit"),
        ("show", "inspect one function and its original instructions"),
        (
            "try",
            "compile one C file and compare the linked result without editing the checkout",
        ),
    ]:
        cmd = sub.add_parser(name, help=help_text)
        cmd.add_argument("--archive", help="rock_neo or a stage archive such as ST11")
        if name == "targets":
            cmd.add_argument(
                "--min-words",
                type=positive,
                default=1,
                help="minimum instruction count",
            )
            cmd.add_argument("--limit", type=positive, default=12)
        else:
            cmd.add_argument("function", help="function name or hex address")
        if name == "try":
            cmd.add_argument(
                "--all",
                action="store_true",
                help="print every differing instruction, not the first six",
            )
            group = cmd.add_mutually_exclusive_group()
            group.add_argument(
                "--draft",
                type=Path,
                help="replace one INCLUDE_ASM in memory with this C snippet",
            )
            group.add_argument(
                "--file",
                type=Path,
                help="use this complete source file in place of the current one",
            )


def positive(value):
    if int(value) < 1:
        raise ValueError("Expected a positive number.")
    return int(value)


def sweep(cache, rows, hashes):
    """Exercise each file with C once, checking the entire linked module."""
    from concurrent.futures import ThreadPoolExecutor

    unique = {}
    for row in rows:
        if row["form"] == "C":
            unique.setdefault(row["source"], row)
    if not unique:
        raise ValueError("No C files in the verified ledger.")

    def one(row):
        with tempfile.TemporaryDirectory(prefix="mml-sweep-") as d:
            expected, origin, raw = reference(cache, row, hashes)
            source = (ROOT / row["source"]).read_text()
            addr, size, trial = compile_one(Path(d), cache, row, source)
            if addr != int(row["vram"], 16) or size != len(expected) or trial != raw:
                raise ValueError(
                    "Trial disagrees with verified output for " + row["source"]
                )

    with ThreadPoolExecutor(max_workers=4) as pool:
        list(pool.map(one, unique.values()))
    print(
        f"PASS  Recompiled {len(unique)} C files independently. All linked modules agree."
    )
    return 0

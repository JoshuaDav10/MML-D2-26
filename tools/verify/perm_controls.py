"""Run under the project venv. Exercise the actual permuter and linked checker."""

import os
import re
import subprocess as sp
import sys
import tempfile
from pathlib import Path

import focus
from cli import git
from permute import TOOL, WRAPPER, prepare
from toolchain import PYTHON, ROOT

sys.path.insert(0, str(TOOL))
from src.scorer import Scorer


def scorer(job):
    return Scorer(
        str(job / "target.o"), stack_differences=True, algorithm="difflib",
        debug_mode=False, ign_branch_targets=True, objdump_command=None,
    )


def compile_candidate(job, path):
    sp.run([job / "compile.sh", job / "base.c", "-o", path], check=True)
    return scorer(job).score(str(path))[0]


def controls(job):
    head, report, cache, rows = focus.verified_inputs(git)
    name = "func_8001D878"
    row = focus.select(rows, name, "rock_neo")
    (job / "settings.toml").write_text(f'func_name = "{name}"\ncompiler_type = "gcc"\n')
    (job / "compile.sh").symlink_to(WRAPPER)
    os.environ.update(prepare(job, cache, rows, report))
    expected, origin, raw = focus.reference(cache, row, report["trial_images"])
    source = git("show", head + ":" + row["source"]) + "\n"
    mask = "D_80098AB8[0] & 0x20"
    cases = [
        ("correct", source, 0, 0),
        ("wrong mask", source.replace(mask, "D_80098AB8[0] & 0x21"), 10, 1),
        ("wrong size", source.replace(mask, "0"), 200020, 1),
        ("wrong neighbor", source.replace("D_80098788 = arg0;", "D_80098788 = 1;"), 0, 1),
    ]
    base = job / "base.c"
    for label, text, score, verdict in cases:
        with tempfile.TemporaryDirectory() as temp:
            work = Path(temp)
            wrapper = work / "wrapper"
            wrapper.mkdir()
            run = focus.trial_runner(wrapper, cache)
            base.write_bytes(focus.preprocess(wrapper, run, row, text))
            actual = compile_candidate(job, wrapper / "trial.o")
            linked = focus.compile_one(work, cache, row, text)
            if focus.link_object(wrapper, cache, row, run) != linked:
                raise ValueError(f"{label}: wrapper and checker linked results differ")
            print(f"{label}: score {actual}", flush=True)
            result = focus.compare_trial(work, row, expected, origin, raw, *linked)
            if (actual, result) != (score, verdict):
                raise ValueError(f"{label}: unexpected score or linked verdict")
    base.write_text("int broken( {")
    invalid = job / "invalid.o"
    failure = sp.run([job / "compile.sh", base, "-o", invalid], capture_output=True)
    if not failure.returncode or invalid.exists() or b"cc1-27" not in failure.stderr:
        raise ValueError("Compiler failure did not stop the wrapper")
    os.environ["PERMUTER_ONLY_FUNC"] = "missing_function"
    try:
        scorer(job)
    except ValueError as error:
        if "Missing function" not in str(error):
            raise
    else:
        raise ValueError("Missing function silently scored")
    print("Invalid C and missing symbol rejected.", flush=True)
    os.environ["PERMUTER_ONLY_FUNC"] = name
    base.write_text(
        f"extern unsigned char D_80098AB8[];\nint {name}(void) {{\n"
        "    return D_80098AB8[0] & PERM_GENERAL(0x21, 0x20);\n}\n"
    )
    sp.run(
        [PYTHON, TOOL / "permuter.py", job, "--stack-diffs", "--stop-on-zero",
         "--no-context-output", "-j", "2"],
        cwd=TOOL, check=True, timeout=30,
    )
    winners = list(job.glob("output-0-*/source.c"))
    if not winners:
        raise ValueError("Two-choice search failed to find the correct mask")
    # Require the actual emitted winner to survive reinsertion and linking.
    text, count = re.subn(
        rf"^s32 {name}\(void\) \{{.*?^\}}", lambda _: winners[0].read_text(),
        source, flags=re.M | re.S,
    )
    with tempfile.TemporaryDirectory() as temp:
        tmp = Path(temp)
        linked = focus.compile_one(tmp, cache, row, text)
        if count != 1 or focus.compare_trial(tmp, row, expected, origin, raw, *linked):
            raise ValueError("Winning source failed the linked check")
    print("PASS: permuter controls. No progress credit.")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(prefix="mml permuter ") as directory:
        controls(Path(directory))

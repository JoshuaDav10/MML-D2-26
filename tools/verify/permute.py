"""Optional, local decomp-permuter integration for the main executable."""

import os
import re
import shutil
import subprocess as sp
import tarfile
import tempfile
import tomllib
from pathlib import Path

import focus
from toolchain import HERE, PYTHON, ROOT

REVISION = "70d74f7eff7ee0708694265d06533471010a31a4"
TOOL = ROOT / "tools/decomp-permuter"
WRAPPER = HERE / "perm_compile.py"


def register(sub):
    cmd = sub.add_parser("permute", help="local main-game C search and controls")
    actions = cmd.add_subparsers(dest="action", required=True)
    setup = actions.add_parser("setup", help="import a local checkout without changing it")
    setup.add_argument("checkout", type=Path)
    actions.add_parser("test", help="compare positional scoring to linked trials")
    for name, help_text in [
        ("score", "score base.c once, without searching"),
        ("run", "search in the foreground until interrupted or a score of zero"),
    ]:
        action = actions.add_parser(name, help=help_text)
        action.add_argument("experiment", help="directory name, e.g. mml_DDE4")
        if name == "run":
            action.add_argument("-j", "--jobs", type=focus.positive, default=1)
        else:
            action.add_argument("--file", type=Path, help="alternate preprocessed base C file")


def copy_base(source, dest):
    text = source.read_text()
    if dest.name == "mml_53B40":
        # This old experiment included an unrelated stub that is now verified
        # C. Keep the fallback guard active and use a declaration like its peers.
        text = re.sub(
            r'^asm\("[^\n]*func_80057924\.s[^\n]*"\);;?$',
            "s32 func_80057924(MOJI_TASK *m);", text, flags=re.M,
        )
    (dest / "base.c").write_text(text)


def install(source):
    if TOOL.exists():
        raise ValueError(f"Leaving existing installation intact at {TOOL}")
    with tempfile.TemporaryDirectory(dir=TOOL.parent) as directory:
        tmp = Path(directory)
        with tempfile.TemporaryFile() as stream:
            sp.run(["git", "archive", REVISION], cwd=source, stdout=stream, check=True)
            stream.seek(0)
            with tarfile.open(fileobj=stream) as archive:
                archive.extractall(tmp, filter="data")
        for patch in ("permuter-local.patch", "permuter-mml.patch"):
            sp.run(
                ["patch", "--batch", "-F0", "-p1", "-i", HERE / "patches" / patch],
                cwd=tmp, check=True,
            )
        sp.run([PYTHON, "-B", "permuter.py", "--help"], cwd=tmp,
               stdout=sp.DEVNULL, check=True)
        jobs = sorted(source.glob("mml_*/base.c"))
        for base in jobs:
            dest = tmp / base.parent.name
            dest.mkdir()
            shutil.copyfile(base.parent / "settings.toml", dest / "settings.toml")
            copy_base(base, dest)
            (dest / "compile.sh").symlink_to("../../verify/perm_compile.py")
        tmp.rename(TOOL)
    print(f"Installed {REVISION[:12]} with both patches and {len(jobs)} experiments.")


def prepare(job, cache, rows, report):
    settings = tomllib.loads((job / "settings.toml").read_text())
    name = settings.get("func_name")
    if not isinstance(name, str) or not re.fullmatch(r"\w+", name):
        raise ValueError("Expected a function name in settings.toml.")
    row = focus.select(rows, name, "rock_neo")
    focus.reference(cache, row, report["trial_images"])
    if (job / "compile.sh").resolve() != WRAPPER:
        raise ValueError(f"Expected shared compile.sh in {job}")
    # Never use a historical target.o. Take the relocatable object from the
    # same verified run that supplies the GP census and the linked reference.
    target = cache / "build" / (row["source"] + ".o")
    with tempfile.TemporaryDirectory(dir=job) as directory:
        fresh = Path(directory) / "target.o"
        shutil.copyfile(target, fresh)
        fresh.replace(job / "target.o")
    return dict(
        os.environ, PERMUTER_ONLY_FUNC=name, MML_FOCUS=str(cache),
        MML_TARGET_BYTES=row["bytes"], PYTHONDONTWRITEBYTECODE="1", PYTHONNOUSERSITE="1",
    )


def main(args, git):
    if args.action == "setup":
        return install(args.checkout.resolve())
    if not (TOOL / "permuter.py").is_file():
        raise ValueError("Run ./mml permute setup PATH_TO_LOCAL_CHECKOUT first.")
    head, report, cache, rows = focus.verified_inputs(git)
    focus.check_trial_inputs(git, head, report)
    if not cache.is_dir() or "trial_images" not in report:
        raise ValueError("Run ./mml verify to prepare fast trials.")
    if args.action == "test":
        return sp.run([PYTHON, "-B", HERE / "perm_controls.py"], cwd=ROOT).returncode
    if not re.fullmatch(r"mml_\w+", args.experiment):
        raise ValueError("Use the experiment directory name, e.g. mml_DDE4.")
    job = TOOL / args.experiment
    print("Search scores only. Check the candidate in its full file with ./mml try.",
          flush=True)
    with tempfile.TemporaryDirectory(prefix="mml-score-") as tmp:
        if args.action == "score" and args.file:
            original = job
            job = Path(tmp) / original.name
            job.mkdir()
            shutil.copyfile(original / "settings.toml", job / "settings.toml")
            (job / "compile.sh").symlink_to(WRAPPER)
            copy_base(args.file, job)
        env = prepare(job, cache, rows, report)
        options = ["--base-only"] if args.action == "score" else [
            "--best-only", "--stop-on-zero", "-j", str(args.jobs)
        ]
        try:
            return sp.run(
                [PYTHON, "-u", "permuter.py", job, "--stack-diffs", *options],
                cwd=TOOL, env=env,
            ).returncode
        except KeyboardInterrupt:
            return 130

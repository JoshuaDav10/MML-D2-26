"""Local US build checks. A pass always refers to a specific Git revision."""

import argparse
import hashlib
import json
import os
import shutil
import subprocess as sp
import sys
import tarfile
import tempfile
import time
from datetime import datetime, timezone
from pathlib import Path

import disc
import shift
import focus
import lab
import twins
import ladder
import names
import polish
import patterns
import permute
import report
import stage_map
import main_map
import workqueue
from compare import AMENDMENTS, compare, coverage, hand_rows, readrows
from toolchain import (
    HERE,
    HOST_TOOLS,
    PYTHON,
    ROOT,
    STATE,
    TOOLS,
    check_python,
    check_tools,
    digest,
    host_check,
    setup,
)

BASE = HERE / "baseline/july.csv.gz"
DISC = ROOT / "disks/us"
LATEST = STATE / "latest.json"
RUNS = STATE / "runs"


def git(*args):
    return sp.check_output(["git", *args], cwd=ROOT, text=True).strip()


def dirty():
    return git("status", "--porcelain", "--untracked-files=normal")


def check_input(path, expected):
    if not path.is_file():
        raise ValueError(f"Missing {path}. See README.md for the US disc layout.")
    if hashlib.sha1(path.read_bytes()).hexdigest() != expected:
        raise ValueError(f"Wrong input bytes for {path}. Check your US extraction.")


def check_disc(folder):
    check_input(folder / "ROCK_NEO.EXE", "ffc08fd2b6113e84dc0e75ba63a4feaca0eb1d46")
    files = sorted((folder / "CDDATA/DAT").glob("*.BIN"))
    if len(files) != 205:
        raise ValueError(
            f"Expected 205 US archives in {folder}/CDDATA/DAT, found {len(files)}."
        )
    for f in files:
        check_input(f, (ROOT / "hash/us" / (f.name + ".sha1")).read_text().split()[0])


def doctor():
    host_check()
    print("OK  Historical compiler and host commands")
    check_python()
    print("OK  Python environment")
    tools = check_tools()
    print("OK  Three patched tools verified")
    check_disc(DISC)
    print("OK  US main executable and all 205 original archives")
    return tools


def extract(track):
    check_input(track, "904489e2e8d06e1c44e60d8925329f9472b2d037")
    if DISC.exists() or DISC.is_symlink():
        raise ValueError(f"Refusing to overwrite {DISC}. Run ./mml doctor first.")
    with tempfile.TemporaryDirectory(dir=DISC.parent) as tmp:
        dest = Path(tmp) / "us"
        sp.run(["dumpsxiso", "-x", dest, track], cwd=tmp, check=True)
        check_disc(dest)
        dest.rename(DISC)
    print("OK  Verified extraction in disks/us")


def report_line(d):
    rows = d["coverage"]
    print(f"{d['mode']}  {d['commit'][:12]}  {d['finished_utc']}  {d['seconds']}s")
    print("Main executable identical | 205/205 archives | 604/604 configured chunks")
    print(
        f"Assembly fallback blocked for {d['july_delta']['guarded_occurrences']:,} C occurrences"
    )
    for key, label in [
        ("engine", "Main game"),
        ("unique_stages", "Stage, weapon, support"),
        ("combined", "Combined mapped code"),
    ]:
        r = rows[key]
        print(
            f"{label:23} {r['functions']:>5,} / {r['total_functions']:,} functions    {r['bytes']:>7,} / {r['total_bytes']:,} bytes  ({100 * r['bytes'] / r['total_bytes']:.2f}%)"
        )
    apart = rows.get("by_hand")
    if apart:
        w, t = apart["written"], apart["tuned"]
        print(
            f"Assembly in the original, counted apart: {w['functions']} written by hand "
            f"({w['bytes']:,} bytes), {t['functions']} tuned by hand ({t['bytes']:,} bytes)"
        )
    print(
        "Coverage excludes Sony's library and the boot program. Matching does not certify readability."
    )
    for label, key in [
        ("July", "july_delta"),
        (d.get("compared_to", "")[:12], "previous_delta"),
    ]:
        if key not in d:
            continue
        c = d[key]
        print(
            f"Since {label}: +{c['engine_added_bytes']:,} main bytes, +{c['stage_new_bytes']:,} distinct stage bytes ({c['stage_added_occurrences']} new stage occurrences)"
        )


def current_head():
    return git("rev-parse", "--verify", "HEAD")


def status():
    if not LATEST.exists():
        raise ValueError("No verified commit yet. Run ./mml verify.")
    d = json.loads(LATEST.read_text())
    if d["commit"] != current_head() or dirty():
        print("STALE  The last passing report describes a different source state.")
        report_line(d)
        return 1
    if (STATE / "last-attempt.json").exists():
        attempt = json.loads((STATE / "last-attempt.json").read_text())
        if attempt["state"] != "passed" and attempt["commit"] == d["commit"]:
            print(
                "CAUTION  The latest verification did not finish successfully. Last pass follows."
            )
            report_line(d)
            return 1
    report_line(d)
    print(
        "Last successful clean build for this commit. Run ./mml doctor to recheck local inputs."
    )
    return 0


def write_json(path, obj):
    tmp = path.with_suffix(".tmp")
    tmp.write_text(json.dumps(obj, indent=2) + "\n")
    tmp.replace(path)


def snapshot(path, tree):
    # Only the files used by the build. No notes symlinks, caches or old objects.
    with tempfile.TemporaryFile() as archive:
        sp.run(
            [
                "git",
                "archive",
                tree,
                "--",
                "Makefile",
                "bin",
                "config",
                "src",
                "tools",
                "include",
                "hash",
                "disks/README.md",
            ],
            stdout=archive,
            check=True,
        )
        archive.seek(0)
        with tarfile.open(fileobj=archive, mode="r:") as tf:
            tf.extractall(path, filter="data")
    for name in TOOLS:
        shutil.copytree(
            ROOT / "tools" / name,
            path / "tools" / name,
            ignore=shutil.ignore_patterns("__pycache__"),
        )
    (path / "disks/us").symlink_to(DISC.resolve(), target_is_directory=True)
    (path / ".audit-scratch").write_text(tree + "\n")


def run_worker(path, log, jobs, *extra):
    env = {k: os.environ[k] for k in ("HOME", "TMPDIR", "USER") if k in os.environ}
    env.update(
        PATH=str(PYTHON.parent) + os.pathsep + os.environ["PATH"],
        LC_ALL="C",
        CPP="cpp",
        PYTHONDONTWRITEBYTECODE="1",
        PYTHONNOUSERSITE="1",
    )
    with (
        log.open("w") as out,
        sp.Popen(
            [PYTHON, "-u", "tools/verify/worker.py", str(jobs), *extra],
            cwd=path,
            env=env,
            stdout=sp.PIPE,
            stderr=sp.STDOUT,
            text=True,
            errors="replace",
        ) as proc,
    ):
        for line in proc.stdout:
            out.write(line)
            if line.startswith(
                ("[", "Assembly fallback blocked", "205/205", "Engine identical.")
            ):
                print(line.rstrip(), flush=True)
        code = proc.wait()
    if code:
        print("\n".join(log.read_text().splitlines()[-12:]), file=sys.stderr)
        raise ValueError(f"Build failed. See {log}")


def previous(head):
    if not LATEST.exists():
        return None
    prev = json.loads(LATEST.read_text())
    old = prev["commit"]
    if sp.run(["git", "merge-base", "--is-ancestor", old, head]).returncode:
        print("Previous report is from another history. Comparing with July only.")
        return None
    path = RUNS / prev["run"] / "audit.csv"
    if digest(path) != prev["july_delta"]["ledger_sha256"]:
        raise ValueError("Previous local ledger changed.")
    return old, path


def verify(args):
    import fcntl

    start = time.monotonic()
    head = current_head()
    if not args.staged and dirty():
        raise ValueError(
            "Uncommitted files. Commit the intended changes or use ./mml verify --staged for a preview."
        )
    if args.staged and git(
        "diff",
        "--name-only",
        "--",
        "tools/verify",
        "requirements.txt",
        "mml",
        "bin/cc1-27",
        "hash",
    ):
        raise ValueError(
            "Stage edits to the verifier and input checks before previewing."
        )
    tree = git("write-tree") if args.staged else head
    RUNS.mkdir(parents=True, exist_ok=True)
    lock = (STATE / "verify.lock").open("a")
    try:
        fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
    except BlockingIOError:
        raise ValueError("Another verification is running.") from None
    output = Path(tempfile.mkdtemp(prefix=head[:10] + "-", dir=RUNS))
    log = output / "build.log"
    attempt = {"run": output.name, "commit": head, "state": "incomplete"}
    if not args.staged:
        write_json(STATE / "last-attempt.json", attempt)
    print("[1/5] Checking tools and disc inputs", flush=True)
    tools = doctor()
    old = previous(head)
    with tempfile.TemporaryDirectory(prefix="mml-verify-") as tmp:
        path = Path(tmp)
        snapshot(path, tree)
        run_worker(path, log, args.jobs)
        audit = output / "audit.csv"
        blocked = output / "blocked.csv"
        changes = readrows(AMENDMENTS) if AMENDMENTS.is_file() else []
        hand = hand_rows()
        shutil.copy2(path / "build/audit.csv", audit)
        shutil.copy2(path / "logs/blocked.csv", blocked)
        result = {
            "mode": "STAGED PREVIEW" if args.staged else "VERIFIED",
            "commit": head,
            "tree": git("rev-parse", tree + "^{tree}"),
            "run": output.name,
            "main_sha256": digest(path / "build/rock_neo.exe"),
            "tool_hashes": tools,
            "host_versions": {
                cmd: sp.check_output([cmd, "--version"], text=True).splitlines()[0]
                for cmd in HOST_TOOLS
                if cmd not in ("xxd", "patch", "bash")
            },
            "python_version": sp.check_output([PYTHON, "--version"], text=True).strip(),
            "compiler_sha256": digest(path / "bin/cc1-27"),
            "matched_archives": 205,
            "matched_configured_chunks": 604,
            "july_delta": compare(BASE, audit, blocked, changes, hand),
            "coverage": coverage(audit, hand),
        }
        if not args.staged:
            print("Preparing local linker inputs for ./mml try", flush=True)
            result["trial_images"] = focus.prepare(path, output)
        if old:
            result["compared_to"] = old[0]
            result["previous_delta"] = compare(old[1], audit, blocked, changes, hand)
    if (
        current_head() != head
        or (not args.staged and dirty())
        or (args.staged and git("write-tree") != tree)
    ):
        raise ValueError("Source changed during verification. Run again.")
    result["seconds"] = round(time.monotonic() - start, 1)
    result["finished_utc"] = datetime.now(timezone.utc).isoformat(timespec="seconds")
    write_json(output / "result.json", result)
    if not args.staged:
        write_json(LATEST, result)
        write_json(STATE / "last-attempt.json", dict(attempt, state="passed"))
    report_line(result)
    print("Report:", output / "result.json")
    if args.staged:
        print(
            "Staged files only. Commit and run ./mml verify before claiming progress."
        )
    lock.close()


def main():
    p = argparse.ArgumentParser(
        prog="./mml",
        description=__doc__,
        epilog="For worked examples and troubleshooting, open docs/MANUAL.md.",
    )
    sub = p.add_subparsers(dest="cmd", required=True)
    sub.add_parser(
        "setup", help="install pinned tools and Python packages"
    ).add_argument(
        "--cache",
        type=Path,
        help="offline directory with pinned .tar.gz files and wheels/",
    )
    sub.add_parser("doctor", help="validate tools and local US files")
    sub.add_parser(
        "extract", help="extract your US track 1 without overwriting files"
    ).add_argument(
        "track", type=Path, nargs="?", default=ROOT / "disks/mml1.us.track1.bin"
    )
    v = sub.add_parser(
        "verify",
        help="rebuild current commit in an empty directory and measure coverage",
    )
    v.add_argument(
        "--staged",
        action="store_true",
        help="preview the Git index, ignoring unstaged edits",
    )
    v.add_argument("-j", "--jobs", type=int, default=min(os.cpu_count() or 1, 6))
    sub.add_parser(
        "status", help="show the last verified report and flag stale results"
    )
    sub.add_parser("test", help="run quick checks without game files").add_argument(
        "--linked",
        action="store_true",
        help="also recompile each file with verified C against a local clean build",
    )
    sub.add_parser(
        "patterns", help="find byte-indexed stage dispatchers in verified stubs"
    ).add_argument(
        "--test", action="store_true",
        help="generate private C drafts and check each copy and combined file",
    )
    mapping = sub.add_parser(
        "map-stages", help="locate assembly blocks containing unmapped stage dispatchers"
    )
    mapping.add_argument("--archive", type=str.upper, help="limit to one stage such as ST06")
    mapping.add_argument(
        "--patch", action="store_true", help="prepare a private patch without changing sources"
    )
    mapping.add_argument(
        "--all", action="store_true",
        help="take every unnamed stage assembly block, not only those with a dispatcher",
    )
    main_map.register(sub)
    permute.register(sub)
    focus.register(sub)
    workqueue.register(sub)
    ladder.register(sub)
    lab.register(sub)
    disc.register(sub)
    shift.register(sub)
    twins.register(sub)
    report.register(sub)
    polish.register(sub)
    names.register(sub)
    args = p.parse_args()
    if args.cmd == "queue":
        # The report is made from the queue, so it follows every new queue.
        return workqueue.main(args, git) or report.main(args, git)
    if args.cmd == "report":
        return report.main(args, git)
    if args.cmd == "polish":
        return polish.main(args, git)
    if args.cmd == "names":
        return names.run(args, git)
    if args.cmd == "disc":
        return disc.main(args, git, sys.modules[__name__])
    if args.cmd == "shift":
        return shift.main(args, git, sys.modules[__name__])
    if args.cmd == "lab":
        return lab.main(args)
    if args.cmd == "twins":
        return twins.main(args)
    if args.cmd in ladder.COMMANDS:
        return ladder.main(args, git)
    if args.cmd == "map-stages":
        return stage_map.main(args, git)
    if args.cmd == "map-main":
        return main_map.main(args, git)
    if args.cmd == "patterns":
        return patterns.main(args, git)
    if args.cmd == "permute":
        return permute.main(args, git)
    if args.cmd in ("targets", "show", "try"):
        return focus.run_trial(args, git)
    if args.cmd == "setup":
        setup(args.cache.resolve() if args.cache else None)
    elif args.cmd == "doctor":
        doctor()
    elif args.cmd == "extract":
        extract(args.track.resolve())
    elif args.cmd == "verify":
        if not 1 <= args.jobs <= 32:
            p.error("choose 1 to 32 jobs")
        verify(args)
    elif args.cmd == "status":
        return status()
    elif args.cmd == "test":
        sp.run(
            [sys.executable, "-B", "-m", "unittest", "discover", "-s", HERE, "-v"],
            check=True,
        )
        if args.linked:
            if dirty():
                raise ValueError("Use a clean checkout for the linked test.")
            return focus.run_trial(args, git)
    return 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except (ValueError, OSError, sp.CalledProcessError, tarfile.TarError) as e:
        sys.exit("FAIL: " + str(e))

"""Run in a new disposable tree. Each build step must return success."""

import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import addresses
import stage_rodata


def run(args, output=None):
    subprocess.run(args, stdout=output, check=True)


def split(config):
    if config.parent.name != "config":
        extra = config.with_name("syms.us." + config.stem + ".txt")
        extra.with_name("generated." + extra.name).write_bytes(
            Path("config/syms.us.rock_neo.txt").read_bytes()
            + (extra.read_bytes() if extra.exists() else b"")
        )
    log = Path("logs") / (config.parent.name + "." + config.name + ".log")
    with log.open("wb") as stream:
        run([sys.executable, "tools/splat/split.py", str(config)], stream)


def archive(config):
    run([sys.executable, "tools/buildoverlay.py", config.name])


def programs(jobs, exact):
    """Compile and link everything that changed."""
    run(["make", "-j" + str(jobs), "CPP=cpp", "build_rock_neo_only"])
    if exact:
        run(["make", "CPP=cpp", "check_rock_neo_only"])
    run([sys.executable, "tools/generate_rock_neo_syms.py"])
    with ThreadPoolExecutor(jobs) as pool:
        list(pool.map(archive, sorted(Path("config/overlay").glob("splat.us.*"))))
    # The main program's tables call functions of the stage programs, which are linked now.
    run([sys.executable, "tools/verify/addresses.py", "entries"])


def again(jobs):
    """Build once more in a finished tree, after changes to it. For ./mml shift."""
    if not Path(".audit-scratch").exists():
        raise SystemExit("Only for a scratch tree")
    for old in ("build/rock_neo.elf", "build/rock_neo.exe"):
        Path(old).unlink(missing_ok=True)
    programs(jobs, False)


def main(jobs, disc=False):
    """disc: build only, for ./mml disc. Changed C is allowed, so nothing is compared or counted."""
    if (
        Path(".git").exists()
        or not Path(".audit-scratch").exists()
        or Path("build").exists()
    ):
        raise SystemExit("Only run through ./mml verify in a fresh scratch tree")
    Path("logs").mkdir()
    print("[2/5] Splitting the original files into named pieces", flush=True)
    split(Path("config/splat.us.rock_neo.yaml"))
    # Unmatched functions bring their jump tables with them. The stage build does the same.
    stage_rodata.after_split(stage_rodata.MAIN)
    # Addresses in tables get their names. The stage build does the same.
    addresses.after_split(addresses.MAIN_CONFIG)
    with ThreadPoolExecutor(jobs) as pool:
        list(pool.map(split, sorted(Path("config/overlay").glob("*/*.yaml"))))
    print("[3/5] Blocking assembly fallbacks for functions claimed as C", flush=True)
    run([sys.executable, "tools/verify/guard.py", *(["--allow-new"] if disc else [])])
    print("[4/5] Rebuilding the main executable and 205 archives", flush=True)
    programs(jobs, not disc)
    if disc:
        return
    run(["make", "CPP=cpp", "check_rock_neo_only"])
    run(["make", "CPP=cpp", "check_overlays"])
    print(
        "[5/5] Checking bytes, linked functions and progress against July", flush=True
    )
    with Path("build/audit.csv").open("wb") as out:
        run([sys.executable, "tools/verify/audit_mml.py"], out)


if __name__ == "__main__":
    if "--again" in sys.argv[2:]:
        again(int(sys.argv[1]))
    else:
        main(int(sys.argv[1]), "--disc" in sys.argv[2:])

"""Prepare pinned upstream snapshots with tracked project-specific changes."""

import hashlib
import json
import os
import shutil
import subprocess
import sys
import tarfile
import tempfile
import urllib.request
import venv
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
HERE = ROOT / "tools/verify"
STATE = ROOT / ".mml"
PYTHON = ROOT / ".venv/bin/python"
TOOLS = {
    "maspx": (
        "mkst/maspsx",
        "661027375aa3850784dbb032fb825f7526398e9c",
        "d2506912745ffea9cbd46e746db05562239085d5be7dbecdb49c87df1cf3c8df",
    ),
    "asm-differ": (
        "simonlindholm/asm-differ",
        "ae408664a89ea4dc70d005d0afc69ac26c938cbb",
        "25dc9a49556073d1158aeb56e89fe302d3f46963785936a4fd76e72565c224e4",
    ),
    "splat": (
        "ethteck/splat",
        "0696f13c097c212335722ab72647fb04739ca9a3",
        "92a7b453afd15e4e5ec5b4a49e30756ca0350dcdce53000687c9b07828de179f",
    ),
}
# bin/cc1-27 is GCC 2.7.2 built for a 64-bit host, with one fix made in the binary.
# reorg.c calls negate_rtx with no declaration in sight, so on a 64-bit host the
# pointer it returns was cut to 32 bits, and the compiler crashed every time the
# delayed-branch pass moved an add of a constant from the top of a loop into the
# branch slot. The fix keeps the whole pointer (mov %eax,%ecx became
# mov %rax,%rcx; the two instructions after it are folded into one to make room).
# Input that compiled before cannot come out differently: that path always crashed.
# tools/verify/test_compiler.py checks all of this.
COMPILER_HASH = "487f865e69e2c85d4058275e3854b8e7623ff75d9274c7c9c12101aaf0b5f467"
COMPILER_FIX = dict(
    before="5371de6b1748a562cf3fd1f3730840075b9df7fddc33056e3244ac9a5a7ff62c",
    offset=0x16FF9C,
    old="89c1488b45980fb640020fb6f0",
    new="4889c1488b45980fb670026690",
)
HOST_TOOLS = (
    "git",
    "make",
    "cpp",
    "bash",
    "xxd",
    "cmp",
    "sha1sum",
    "mipsel-elf-as",
    "mipsel-elf-ld",
    "mipsel-elf-objcopy",
    "mipsel-elf-objdump",
    "patch",
)


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def installed_hash(folder):
    """Include names and content. Ignore only Python caches."""
    result = hashlib.sha256()
    for path in sorted(folder.rglob("*")):
        if "__pycache__" in path.parts:
            continue
        if path.is_symlink():
            raise ValueError(f"Unexpected symlink in {folder}: {path}")
        if path.is_file():
            result.update(path.relative_to(folder).as_posix().encode() + b"\0")
            result.update(bytes.fromhex(digest(path)))
    return result.hexdigest()


def host_check():
    if sys.version_info < (3, 12):
        raise ValueError("Use Python 3.12 or newer (tested on 3.14).")
    missing = [name for name in HOST_TOOLS if not shutil.which(name)]
    if missing:
        raise ValueError("Install missing commands: " + ", ".join(missing))
    cc = ROOT / "bin/cc1-27"
    if not os.access(cc, os.X_OK) or digest(cc) != COMPILER_HASH:
        raise ValueError(
            "Missing or modified bin/cc1-27. Restore the tracked compiler."
        )
    subprocess.run(
        [cc, "-quiet", "-O2"],
        input=b"int probe(void){return 0;}\n",
        stdout=subprocess.DEVNULL,
        check=True,
    )


def check_python():
    if not PYTHON.is_file():
        raise ValueError("No .venv found. Run ./mml setup.")
    code = "import json, importlib.metadata as m, sys; print(json.dumps({n:m.version(n) for n in sys.argv[1:]}))"
    reqs = dict(
        line.strip().split("==")
        for line in (ROOT / "requirements.txt").read_text().splitlines()
        if "==" in line
    )
    found = json.loads(
        subprocess.check_output([PYTHON, "-I", "-c", code, *reqs], text=True)
    )
    errors = [f"{n}=={v} (found {found[n]})" for n, v in reqs.items() if found[n] != v]
    if errors:
        raise ValueError("Wrong Python dependencies: " + ", ".join(errors))
    subprocess.run(
        [PYTHON, "-I", "-c", "import yaml, elftools, spimdisasm, rabbitizer, pygfxd"],
        check=True,
    )


def check_tools():
    expected = json.loads((HERE / "installed.json").read_text())
    for name in TOOLS:
        target = ROOT / "tools" / name
        if not target.is_dir() or installed_hash(target) != expected[name]:
            raise ValueError(
                f"{target} is missing or modified. Preserve local edits, move it aside and run ./mml setup."
            )
    return expected


# Later changes to maspx, in the order they are applied on top of maspx.patch.
MASPX_STEPS = (
    "maspx-div.patch", "maspx-pause.patch", "maspx-other.patch", "maspx-root.patch", "maspx-load.patch",
    "maspx-names.patch",
)
# The only installed trees eligible for the in-place, offline upgrade, and
# how many of those steps each already has.
OLD_MASPX = {
    "0438f68d8ca318eb9cbfe79e9f88edaab7be469e61901d7e9ffd006ccfe38e32": 0,
    "35f8b4b2a35cb84ec68b1989a447082323bb7226f55b00d9a876735dda9bdd84": 1,
    "4f3bea4e42cf4a6c7bf23090e0cea675b5a464557a92df96f3c15ba64ce88e1b": 2,
    "cf2b187da65dcfa276e971236ca617cc0b366df53178029f4e8638919585aab2": 3,
    "5f0f40a30a83ac1cb09a72763cf56e057906a38b4437fe532aee154a0c7ac84f": 4,
    "aca6eb05dd3de77fced538c950c25ddc981f678a739d482b92b95726c9d993a8": 5,
}


def patch_maspx(folder, done=0):
    for name in MASPX_STEPS[done:]:
        subprocess.run(
            ["patch", "-s", "--batch", "--fuzz=0", "-p1", "-i", HERE / "patches" / name],
            cwd=folder, check=True,
        )


def upgrade_maspx(target, expected):
    # Patch an isolated copy. Unknown or user-edited installations stay intact.
    done = OLD_MASPX.get(installed_hash(target))
    if done is None:
        raise ValueError("Unexpected maspx tree. Refusing upgrade.")
    with tempfile.TemporaryDirectory(dir=target.parent) as tmp:
        copy = Path(tmp) / "maspx"
        shutil.copytree(target, copy, ignore=shutil.ignore_patterns("__pycache__"))
        patch_maspx(copy, done)
        if installed_hash(copy) != expected:
            raise ValueError("Unexpected maspx tree. Refusing upgrade.")
        module = Path("maspsx/__init__.py")
        (copy / module).replace(target / module)


def install_tool(name, cache):
    repo, rev, want = TOOLS[name]
    target = ROOT / "tools" / name
    expected = json.loads((HERE / "installed.json").read_text())[name]
    if target.is_symlink():
        raise ValueError(f"Refusing to replace symlink {target}")
    if target.exists() and any(target.iterdir()):
        if name == "maspx" and installed_hash(target) in OLD_MASPX:
            upgrade_maspx(target, expected)
        if installed_hash(target) != expected:
            raise ValueError(
                f"Will not overwrite {target}. Use a fresh checkout or move local tools aside."
            )
        print(f"OK  {name} already installed")
        return
    with tempfile.TemporaryDirectory(dir=STATE) as tmp:
        tmp = Path(tmp)
        filename = rev + ".tar.gz"
        archive = (cache or tmp) / filename
        if not cache:
            url = f"https://codeload.github.com/{repo}/tar.gz/{rev}"
            with (
                urllib.request.urlopen(url, timeout=60) as response,
                archive.open("wb") as dst,
            ):
                shutil.copyfileobj(response, dst)
        if digest(archive) != want:
            raise ValueError(f"Unexpected download for {name}, installation stopped")
        with tarfile.open(archive, "r:gz") as tar:
            tar.extractall(tmp, filter="data")
        folder = tmp / (repo.split("/")[-1] + "-" + rev)
        subprocess.run(
            [
                "patch",
                "-s",
                "--batch",
                "--fuzz=0",
                "-p1",
                "-i",
                HERE / "patches" / (name + ".patch"),
            ],
            cwd=folder,
            check=True,
        )
        if name == "maspx":
            patch_maspx(folder)
        if installed_hash(folder) != expected:
            raise ValueError(f"Unexpected patched tree for {name}")
        folder.rename(target)
        print("OK ", name, rev[:10], "+ checked patch")


def setup(cache=None):
    host_check()
    STATE.mkdir(exist_ok=True)
    for name in TOOLS:
        install_tool(name, cache)
    if not PYTHON.is_file():
        venv.create(ROOT / ".venv", with_pip=True)
    opts = ["--no-index", "--find-links", str(cache / "wheels")] if cache else []
    subprocess.run(
        [
            PYTHON,
            "-m",
            "pip",
            "--disable-pip-version-check",
            "install",
            "-q",
            *opts,
            "-r",
            ROOT / "requirements.txt",
        ],
        check=True,
    )
    subprocess.run([PYTHON, "-m", "pip", "check"], check=True)
    check_python()
    check_tools()

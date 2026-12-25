#!/usr/bin/env python3
"""decomp-permuter calls this as compile.sh INPUT -o OUTPUT."""

import os
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

import focus


def main():
    if len(sys.argv) != 4 or sys.argv[2] != "-o":
        sys.exit("usage: compile.sh INPUT -o OUTPUT")
    if not os.getenv("MML_FOCUS") or not os.getenv("PERMUTER_ONLY_FUNC"):
        sys.exit("Start with ./mml permute run or ./mml permute score.")
    with tempfile.TemporaryDirectory(prefix="mml-perm-") as directory:
        tmp = Path(directory)
        run = focus.trial_runner(tmp, Path(os.environ["MML_FOCUS"]))
        focus.compile_object(
            run, os.environ["PERMUTER_ONLY_FUNC"], False, Path(sys.argv[1]).read_bytes()
        )
        shutil.copyfile(tmp / "trial.o", sys.argv[3])


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, subprocess.CalledProcessError) as error:
        sys.exit(str(error))

#!/usr/bin/env python3
"""Refuse a commit or a push that holds private information.

    private_check.py staged         names and added lines of the staged files, and the committer
    private_check.py message FILE   a commit message
    private_check.py range A..B     everything a push would send

The owner's own patterns (one regular expression a line) are in the file `private-patterns` of
the Git folder. Git never uploads that file, so the check does not give away what it looks for.
Never write one of those values into this file."""

import re
import subprocess as sp
import sys
from pathlib import Path

GENERAL = [
    r"[\w.+-]+@(?:gmail|googlemail|yahoo|hotmail|outlook|live|icloud|me|proton|protonmail)\.\w+",
    r"\b192\.168\.\d+\.\d+\b",
    r"BEGIN [A-Z ]*PRIVATE KEY",
    r"\b(?:sk-ant-|gh[opsu]_|github_pat_|xox[bp]-)[\w-]{12,}",
    r"\bAKIA[0-9A-Z]{16}\b",
]
NEW_FILE = re.compile(
    r"(?i)hand-?_?off|transcript|(?:cursor|chat)[ _-]?(?:chats?|logs?|history)|cursorchat"
    r"|\.(?:exe|gbf|iso|cue|jsonl|pem)$|(?:^|/)\.env|(?:^|/)SLUS_"
)


def git(*args):
    return sp.run(["git", *args], capture_output=True, check=True).stdout.decode("utf-8", "replace")


def patterns():
    own = Path(git("rev-parse", "--git-common-dir").strip()) / "private-patterns"
    if not own.exists():
        print(f"private_check: {own} is missing; only the general patterns are used.", file=sys.stderr)
        return [re.compile(x, re.I) for x in GENERAL]
    lines = [x.strip() for x in own.read_text().splitlines()]
    return [re.compile(x, re.I) for x in GENERAL + [x for x in lines if x and x[0] != "#"]]


def search(text, where, found):
    for number, pattern in enumerate(patterns(), 1):
        if pattern.search(text):
            found.append(f"{where}: private pattern {number}")


def diff(found, *args):
    name = "?"
    lines = {}
    for line in git("diff", "-U0", "--no-color", "--no-ext-diff", *args).splitlines():
        if line.startswith("+++ "):
            name = line[6:]
        elif line.startswith("+"):
            lines.setdefault(name, []).append(line[1:])
    for name, added in lines.items():
        search("\n".join(added), name, found)
    for name in git("diff", "--name-only", "--diff-filter=ACR", *args).splitlines():
        search(name, name, found)
    for name in git("diff", "--name-only", "--diff-filter=A", *args).splitlines():
        if NEW_FILE.search(name):
            found.append(f"{name}: a handoff, chat, key or game file stays local (use .mml/)")


def main(mode, arg=None):
    found = []
    if mode == "staged":
        diff(found, "--cached")
        for who in ("GIT_AUTHOR_IDENT", "GIT_COMMITTER_IDENT"):
            search(git("var", who), who, found)
    elif mode == "message":
        search(Path(arg).read_text(errors="replace"), "commit message", found)
    elif mode == "range":
        for commit in git("rev-list", arg).split():
            search(git("log", "-1", "--format=%an <%ae>%n%cn <%ce>%n%B", commit), commit[:8], found)
            diff(found, f"{commit}^!")
    else:
        raise SystemExit(__doc__)
    if found:
        print("Stopped: private information must not go into Git.", file=sys.stderr)
        print("\n".join("  " + x for x in dict.fromkeys(found)), file=sys.stderr)
        raise SystemExit(1)


if __name__ == "__main__":
    main(*sys.argv[1:])

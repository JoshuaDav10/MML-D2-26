"""Scratch tree only. Refuse assembly fallback for every cc1-emitted C function."""

import csv
import os
import re
import subprocess as sp
import sys
from pathlib import Path as P

from build_flags import flags

root = P.cwd()
if (
    (root / ".git").exists()
    or not (root / ".audit-scratch").is_file()
    or (root / "build").exists()
):
    sys.exit("Needs the verifier scratch tree before compilation")


def need(test, detail):
    if not test:
        raise SystemExit("FAIL " + str(detail))


def output(cmd, data=None):
    return sp.run(cmd, input=data, stdout=sp.PIPE, check=True).stdout


def gps():
    return set(
        v
        for f in P("asm/rock_neo").rglob("*.s")
        for v in re.findall(r"%gp_rel\(([\w$]+)", f.read_text())
    )


original = gps()
targets = {}
new = []  # a changed game may have functions that the original lacks; the exact check may not
for f in sorted(P("src").rglob("*.c")):
    stage = f.parts[1] != "rock_neo"
    pp = output(["cpp", *flags("CPP_FLAGS", stage), str(f)])
    cc = output(["./bin/cc1-27", *flags("CC_FLAGS", stage)], pp).decode()
    for n, body in re.findall(
        r"^\s*\.ent\s+(\w+)\s*$(.*?)^\s*\.end\s+\1\s*$", cc, re.M | re.S
    ):
        if ".frame" not in body:
            continue
        need(
            ".include" not in body and ".incbin" not in body,
            (n, "reference in C block"),
        )
        path = P("asm", *f.parts[1:-1], "nonmatchings", f.stem, n + ".s")
        if "--allow-new" in sys.argv[1:] and not path.exists():
            new.append(n)
            continue
        need(
            path.is_file()
            and path not in targets
            and path.resolve().is_relative_to(root / "asm"),
            path,
        )
        targets[path] = (f.parts[1], n)
need(len(targets) > 0, "no C bodies")
if new:
    print("New functions, not in the original:", ", ".join(new), flush=True)
for f in targets:
    f.write_text('.error "forbidden fallback to matched assembly"\n')
# gprel scans comments too. Preserve names alone in a non-linked folder.
g = P("asm/rock_neo/nonmatchings/_audit_gp")
g.mkdir()
(g / "symbols.s").write_text(
    "".join("# %gp_rel(" + s + ")\n" for s in sorted(original))
)
need(gps() == original, "GP symbol list drift")
with open("logs/blocked.csv", "w") as out:
    w = csv.writer(out)
    w.writerow(["archive", "name", "file"])
    for f, (a, n) in targets.items():
        w.writerow([a, n, str(f)])
# Prove the assembler rejects a sentinel when asked to include it.
res = sp.run(
    ["mipsel-elf-as", "-o", os.devnull, "-"],
    input=('.include "' + str(next(iter(targets))) + '"\n').encode(),
    capture_output=True,
)
need(
    res.returncode != 0 and b"forbidden fallback" in res.stderr,
    "assembler negative control",
)
print(
    "Assembly fallback blocked for",
    len(targets),
    "functions. GP symbols retained:",
    len(original),
    flush=True,
)

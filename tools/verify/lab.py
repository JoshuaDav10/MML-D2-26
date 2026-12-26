"""Ask the compiler a question: compile one small C file the way the game is compiled.

For "which of these two ways of writing it gives which instructions". The file must stand on
its own or include project headers. Nothing is linked, compared or recorded, and no game
files are needed, so it runs in milliseconds.

With --passes DIR the compiler also writes its own record of every pass into DIR, and the
order of the instructions after each of the two scheduling passes is printed. That is the
way to see why an instruction ends up above or below another one.
"""

import re
import shutil
import subprocess as sp
from pathlib import Path

from build_flags import flags

ROOT = Path(__file__).resolve().parents[2]
NOISE = re.compile(
    r"^\s*(?:\.(?:file|ent|end|frame|mask|fmask|globl|align|text|set|def|loc|option|include)\b.*"
    r"|#.*|gcc2_compiled\.:|__gnu_compiled_c:)?$"
)
INSN = re.compile(r"\((?:insn|call_insn|jump_insn)(?:/\w)? (\d+) \d+ \d+ (.*?)\n\n", re.S)
# The compiler's record of a pass names registers by number. Their usual names read better.
NAMES = "zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp fp ra".split()


def register(sub):
    p = sub.add_parser(
        "lab", help="compile a small C file the way the game is compiled and print the assembly"
    )
    p.add_argument("file", type=Path, help="a C file that stands on its own")
    p.add_argument(
        "--engine", action="store_true", help="use the main executable's flags instead of a stage's"
    )
    p.add_argument(
        "--passes", type=Path, metavar="DIR", help="keep the compiler's record of every pass in DIR"
    )


def tidy(assembly):
    """The instructions and labels only, with registers named."""
    lines = [line for line in assembly.splitlines() if not NOISE.match(line)]
    text = "\n".join(lines)
    return re.sub(r"\$(\d+)\b", lambda m: "$" + NAMES[int(m[1])] if int(m[1]) < 32 else m[0], text)


def order(dump):
    """One line for each instruction of a pass record, in the order the pass left them."""
    rows = []
    for number, body in INSN.findall(dump):
        body = " ".join(body.split())
        # Drop the bookkeeping lists that follow the pattern and its name.
        body = re.sub(r"\s-?\d+ (\{[\w*+]+\})?\s*\((?:nil|insn_list|expr_list).*$", r" \1", body)
        rows.append(f"  {number:>4}  {body[:150]}")
    return rows


def main(args):
    stage = not args.engine
    source = args.file.resolve()
    pre = sp.run(
        ["cpp", "-P", *flags("CPP_FLAGS", stage, ROOT), str(source)],
        cwd=ROOT, capture_output=True,
    )  # fmt: skip
    if pre.returncode:
        print(pre.stderr.decode().strip())
        return 1
    options = [f for f in flags("CC_FLAGS", stage, ROOT) if not f.startswith("-g")]
    command = [str(ROOT / "bin/cc1-27"), *options]
    if args.passes:
        folder = args.passes.resolve()
        shutil.rmtree(folder, ignore_errors=True)
        folder.mkdir(parents=True)
        (folder / "lab.i").write_bytes(pre.stdout)
        done = sp.run([*command, "-da", "lab.i", "-o", "lab.s"], cwd=folder, capture_output=True)
        assembly = (folder / "lab.s").read_text() if (folder / "lab.s").exists() else ""
    else:
        done = sp.run([*command, "-o", "-"], input=pre.stdout, capture_output=True)
        assembly = done.stdout.decode()
    errors = done.stderr.decode().strip()
    if errors:
        print(errors)
    if done.returncode:
        return 1
    print(tidy(assembly))
    if args.passes:
        for name, title in (("sched", "first"), ("sched2", "second")):
            print(f"\n== Order after the {title} scheduling pass ({folder / ('lab.i.' + name)}) ==")
            print("\n".join(order((folder / f"lab.i.{name}").read_text())))
        print(f"\nEvery pass: {folder}")
    return 0

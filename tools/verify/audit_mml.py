#!/usr/bin/env python3
"""Read-only audit for MML-D2-26 dev 0ebc1b6. Run from the root AFTER a fresh
split + engine + chunks build. Redirect stdout to save the CSV. Requires the
project toolchain. Output comparisons do not establish freshness on their own.
Count C only when cc1 emits a frame, the linked .text input contains that
function, and its final bytes agree with the disc. Unknown layout fails closed.
"""

import csv
import hashlib
import json
import re
import subprocess as sp
import sys
from collections import Counter
from pathlib import Path as P
from statistics import median

from build_flags import flags


def check(cond, msg):
    if not cond:
        raise SystemExit("FAIL: " + str(msg))


def say(*a):
    print(*a, file=sys.stderr)


def run(cmd, data=None):
    return sp.run(cmd, input=data, stdout=sp.PIPE, check=True).stdout


def origins(source, stage):
    pp = run(["cpp", *flags("CPP_FLAGS", stage), source])
    cc = run(["./bin/cc1-27", *flags("CC_FLAGS", stage)], pp).decode()
    out = {}
    for n, body in re.findall(
        r"^\s*\.ent\s+(\w+)\s*$(.*?)^\s*\.end\s+\1\s*$", cc, re.M | re.S
    ):
        inc = ".include" in body
        frame = ".frame" in body
        check(inc != frame and n not in out, (source, n))
        out[n] = "stub" if inc else "C"
    return out


def entries(obj, base, end):
    if obj.endswith(".c.o"):
        modes = origins(obj[6:-2], not obj.startswith("build/src/rock_neo/"))
        syms = run(["mipsel-elf-objdump", "-t", obj]).decode()
        found = re.findall(
            r"^([\da-f]+)\s+.*?\bF\s+\.text\s+([\da-f]+)\s+(\S+)", syms, re.M
        )
        check(
            set(modes) == {f[2] for f in found},
            (obj, "cc1/object disagreement", set(modes) ^ {f[2] for f in found}),
        )
        return sorted((base + int(a, 16), int(b, 16), n, modes[n]) for a, b, n in found)
    asm = P(obj[6:-2]).read_text()
    starts = [
        (int(a, 16), n)
        for n, a in re.findall(
            r"^glabel\s+(\S+)\s*\n\s*/\*\s*\w+\s+([\dA-Fa-f]{8})\s+", asm, re.M
        )
    ]
    check(
        len(starts) == len(re.findall("^glabel ", asm, re.M)), (obj, "unparsed label")
    )
    return [
        (a, b - a, n, "asm")
        for (a, n), b in zip(starts, [x[0] for x in starts[1:]] + [end])
    ]


rows = []


def inspect(name, arch, raw, ref, origin):
    check(raw == ref, name + " differs from disc")
    mp = P("build/" + name + ".map").read_text()
    blocks = re.findall(r"^ \.text\s+0x(8\w+)\s+0x(\w+) (build/\S+\.o)$", mp, re.M)
    last = 0
    for a, b, obj in blocks:
        start = int(a, 16)
        end = start + int(b, 16)
        if start == end:
            continue
        check(start >= last, (name, obj, "overlap"))
        last = end
        realm = (
            "stage" if arch != "rock_neo" else "sdk" if "/psxsdk/" in obj else "engine"
        )
        pos = start
        for addr, size, n, state in entries(obj, start, end):
            check(pos == addr and size > 0 and size % 4 == 0, (obj, n, pos, addr, size))
            pos += size
            off = addr - origin
            data = raw[off : off + size]
            check(
                off >= 0 and len(data) == size and data == ref[off : off + size],
                (name, n),
            )
            rows.append(
                dict(
                    realm=realm,
                    archive=arch,
                    vram=f"{addr:08X}",
                    name=n,
                    bytes=size,
                    form=state,
                    source=obj[6:-2],
                    sha256=hashlib.sha256(data).hexdigest(),
                )
            )
        check(pos == end, (obj, "unaccounted .text bytes", pos, end))


disc = P("disks/us")
exe = (disc / "ROCK_NEO.EXE").read_bytes()
check(
    hashlib.sha1(exe).hexdigest() == "ffc08fd2b6113e84dc0e75ba63a4feaca0eb1d46",
    "wrong engine input",
)
inspect("rock_neo", "rock_neo", P("build/rock_neo.exe").read_bytes(), exe, 0x8000F800)
bins = sorted((disc / "CDDATA/DAT").glob("*.BIN"))
check(len(bins) == 205, "archive inventory")
chunks = 0
vol = 0
span = 0
layouts = Counter()
for f in bins:
    name = f.stem
    orig = f.read_bytes()
    vol += len(orig)
    check(orig == (P("build") / f.name).read_bytes(), f)
    folder = P("config/overlay/splat.us." + name)
    for part, off, typ, length, unused in json.loads(
        (folder / "build.json").read_text()
    )["overlays"]:
        if not (folder / (part + ".yaml")).is_file():
            continue
        k = name + "." + part
        chunk = P("build/" + k + ".elf.bin").read_bytes()
        check(len(chunk) > 0 and chunk == orig[off : off + len(chunk)], k)
        chunks += 1
        span += len(chunk)
        if "progbin" in part.lower():
            check(len(chunk) == length + 0x800, (k, "program length"))
            layouts[len(chunk) - length] += 1
            # Byte 0 of the chunk in memory: stages, weapons and support load at different
            # addresses, and the layout states the one it was built for.
            code = re.findall(
                r"type:\s*code\s+start:\s*(0x\w+)\s+vram:\s*(0x\w+)",
                (folder / (part + ".yaml")).read_text(),
            )
            check(len(code) == 1, (k, "one code segment"))
            origin = int(code[0][1], 16) - int(code[0][0], 16)
            check(
                origin + 0x800 == int.from_bytes(chunk[12:16], "little"),
                (k, "layout address differs from the chunk header"),
            )
            inspect(k, name, chunk, orig[off : off + len(chunk)], origin)
check(
    chunks == len(list(P("config/overlay").glob("*/*.yaml"))),
    "unaccounted configurations",
)
check(sum(layouts.values()) == 51 and chunks == 604, "unexpected US chunk inventory")
say(
    "Engine identical. Archives",
    len(bins),
    "configured chunks",
    chunks,
    "bytes written",
    span,
    "of",
    vol,
    "PROGBIN size less declared payload",
    layouts,
)


def summarize(title, items):
    c = [r for r in items if r["form"] == "C"]
    a, b = [sum(r["bytes"] for r in g) for g in (c, items)]
    say(
        title,
        Counter(r["form"] for r in items),
        f"{len(c)}/{len(items)} ({len(c) * 100 / len(items):.3f}%)",
        f"{a}/{b} bytes ({a * 100 / b:.3f}%)",
        "C median",
        median([r["bytes"] for r in c]) if c else "-",
        "other median",
        median([r["bytes"] for r in items if r["form"] != "C"])
        if len(c) < len(items)
        else "-",
    )


e, s, d = [[r for r in rows if r["realm"] == t] for t in ("engine", "stage", "sdk")]
u = list({r["sha256"]: r for r in sorted(s, key=lambda r: r["form"] == "C")}.values())
say(
    "Stage archives with mapped text",
    len({r["archive"] for r in s}),
    "with C",
    len({r["archive"] for r in s if r["form"] == "C"}),
)
for name, g in [
    ("Engine", e),
    ("Stages by instance", s),
    ("Stages by distinct bytes", u),
    ("SDK", d),
    ("Engine + distinct stages", e + u),
    ("Repo scope incl SDK", e + u + d),
    ("All mapped instances", rows),
]:
    summarize(name, g)
writer = csv.DictWriter(sys.stdout, fieldnames=list(rows[0]))
writer.writeheader()
writer.writerows(rows)

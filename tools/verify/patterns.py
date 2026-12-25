"""Recognize stage dispatchers and test C drafts without editing game sources."""

import contextlib
import csv
import struct
import subprocess
import tempfile
import time
from collections import defaultdict
from pathlib import Path
from typing import NamedTuple

import focus
from toolchain import ROOT, STATE

# R3000 byte-indexed dispatcher. Only the LBU field and the two halves of
# the table address vary. Match registers and delay slots exactly.
DISPATCH = (
    0x27BDFFE8, 0xAFBF0010,              # reserve 24 bytes, save ra
    0x90820000, 0, 0x00021080,           # v0 = work[field] * 4
    0x3C010000, 0x00220821, 0x8C220000,  # load entry from table + v0
    0, 0x0040F809, 0,                   # call through v0, preserving a0
    0x8FBF0010, 0x27BD0018, 0x03E00008, 0,
)
LAYOUT = struct.Struct(f"<{len(DISPATCH)}I")
SIZE = LAYOUT.size


class Dispatch(NamedTuple):
    field: int
    table: int
    first_handler: int

    def draft(self, name):
        symbol = f"D_{self.table:08X}"
        return (
            f"extern void (*{symbol}[])(u8 *);\n\n"
            f"void {name}(u8 *work) {{\n"
            f"    {symbol}[work[{self.field:#x}]](work);\n"
            "}\n"
        )


def decode(data, origin, image, functions):
    if len(data) != SIZE:
        return None
    words = list(LAYOUT.unpack(data))
    field, high, low = (words[i] & 0xFFFF for i in (2, 5, 7))
    for i in (2, 5, 7):
        words[i] &= 0xFFFF0000
    if tuple(words) != DISPATCH or field >= 0x8000:
        return None
    # LW sign-extends the low half. OR-ing the halves misses high-bit offsets.
    table = (high << 16) + (low if low < 0x8000 else low - 0x10000)
    offset = table - origin
    if table % 4 or not 0 <= offset <= len(image) - 4:
        return None
    first = struct.unpack_from("<I", image, offset)[0]
    if first not in functions:
        return None
    return Dispatch(field, table, first)


def scan(rows, cache, hashes):
    eligible = {
        r["sha256"] for r in focus.queue(rows, None, 1) if r["realm"] == "stage"
    }
    functions = defaultdict(set)
    for row in rows:
        if row["realm"] == "stage":
            functions[focus.module(row)].add(int(row["vram"], 16))
    groups = defaultdict(list)
    rejected = set()
    for row in rows:
        if (
            row["realm"] != "stage"
            or row["form"] != "stub"
            or int(row["bytes"]) != SIZE
            or row["sha256"] not in eligible
        ):
            continue
        data, origin, image = focus.reference(cache, row, hashes)
        match = decode(data, origin, image, functions[focus.module(row)])
        if match:
            groups[row["sha256"]].append((row, match))
        else:
            rejected.add(row["sha256"])
    # An identical body can refer to different data in another stage.
    # Never count a group if only some copies passed the table checks.
    for key in rejected:
        groups.pop(key, None)
    return groups


def trial(cache, hashes, row, source, log):
    with (
        tempfile.TemporaryDirectory(prefix="mml-dispatch-") as d,
        log.open("w") as stream,
        contextlib.redirect_stdout(stream),
        contextlib.redirect_stderr(stream),
    ):
        tmp = Path(d)
        ref = focus.reference(cache, row, hashes)
        try:
            linked = focus.compile_one(tmp, cache, row, source)
            if focus.compare_trial(tmp, row, *ref, *linked) == 0:
                return "exact"
            return "different"
        except (OSError, ValueError, subprocess.CalledProcessError) as exc:
            print(exc)
            return "error"


def check_drafts(groups, cache, hashes, head, output):
    by_file = defaultdict(list)
    for copies in groups.values():
        for row, match in copies:
            by_file[row["source"]].append((row, match))

    failures = set()
    with (output / "results.csv").open("w", newline="") as stream:
        writer = csv.writer(stream)
        writer.writerow([
            "commit", "archive", "function", "source", "body_sha256", "field",
            "table", "first_handler", "individual", "combined_file",
        ])
        for path, targets in sorted(by_file.items()):
            folder = output / Path(path).with_suffix("")
            folder.mkdir(parents=True)
            original = combined = (ROOT / path).read_text()
            results = []
            for row, match in targets:
                name = row["name"]
                draft = match.draft(name)
                (folder / (name + ".c")).write_text(draft)
                single = focus.insert(original, name, draft)
                combined = focus.insert(combined, name, draft)
                results.append(trial(cache, hashes, row, single, folder / (name + ".log")))
            # Test interactions among declarations and the complete linked image.
            (folder / "combined.c").write_text(combined)
            first = targets[0][0]
            together = trial(cache, hashes, first, combined, folder / "combined.log")
            print(
                f"{path}  {results.count('exact')}/{len(targets)} exact, combined {together}",
                flush=True,
            )
            for (row, match), result in zip(targets, results):
                if result != "exact" or together != "exact":
                    failures.add(row["sha256"])
                writer.writerow([
                    head, row["archive"], row["name"], path, row["sha256"],
                    hex(match.field), f"{match.table:08X}", f"{match.first_handler:08X}",
                    result, together,
                ])
            stream.flush()
    return len(groups) - len(failures)


def main(args, git):
    started = time.monotonic()
    head, report, cache, rows = focus.verified_inputs(git)
    if not cache.is_dir() or "trial_images" not in report:
        raise ValueError("Run ./mml verify to prepare linked stage inputs.")
    hashes = report["trial_images"]
    if args.test:
        focus.check_trial_inputs(git, head, report)
        if git("diff", "--name-only", "HEAD", "--", "src"):
            raise ValueError("Source changes present. Test from the verified source tree.")
    groups = scan(rows, cache, hashes)
    copies = sum(map(len, groups.values()))
    print(f"{len(groups)} unique stage dispatchers, {copies} copies at {head[:12]}.")
    if not args.test:
        for items in groups.values():
            row, match = items[0]
            archives = ", ".join(r["archive"] for r, _ in items)
            print(f"{row['name']}  field {match.field:#x}  D_{match.table:08X}  {archives}")
        return 0
    if not groups:
        print("No matching stubs to test.")
        return 0
    base = STATE / "patterns"
    base.mkdir(exist_ok=True)
    output = Path(tempfile.mkdtemp(prefix=head[:12] + "-", dir=base))
    print("Drafts and results:", output, flush=True)
    passed = check_drafts(groups, cache, hashes, head, output)
    print(
        f"{passed}/{len(groups)} unique bodies passed all trials in "
        f"{time.monotonic() - started:.1f}s. No progress credit."
    )
    return int(passed != len(groups))

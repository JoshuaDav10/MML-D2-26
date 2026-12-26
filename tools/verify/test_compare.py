"""Use only metadata. No disc or compiler required."""

import csv
import tempfile
import unittest
from pathlib import Path as P

from compare import amend, compare, coverage, loadpath, readrows

kit = P(__file__).resolve().parent
base = kit / "baseline/july.csv.gz"
blocked = kit / "baseline/blocked.csv.gz"


def read(path):
    return readrows(path)


def emit(path, rows):
    with path.open("w") as f:
        writer = csv.DictWriter(f, fieldnames=list(rows[0]))
        writer.writeheader()
        writer.writerows(rows)
    return path


class Compare(unittest.TestCase):
    def setUp(self):
        t = tempfile.TemporaryDirectory()
        self.addCleanup(t.cleanup)
        self.t = P(t.name)
        self.rows = read(base)
        self.i = next(i for i, r in enumerate(self.rows) if r["form"] == "C")

    def test_no_delta(self):
        self.assertEqual(compare(base, base, blocked)["guarded_occurrences"], 968)

    def test_duplicate(self):
        with self.assertRaisesRegex(SystemExit, "duplicate"):
            compare(
                base, emit(self.t / "candidate", self.rows + [self.rows[1]]), blocked
            )

    def test_lost_range(self):
        with self.assertRaisesRegex(SystemExit, "address set"):
            compare(base, emit(self.t / "candidate", self.rows[:-1]), blocked)

    def test_unprotected(self):
        with self.assertRaisesRegex(SystemExit, "guarded"):
            compare(base, base, emit(self.t / "blocked", read(blocked)[1:]))

    def test_hash_drift(self):
        self.rows[0]["sha256"] = "00" * 32
        with self.assertRaisesRegex(SystemExit, "bytes changed"):
            compare(base, emit(self.t / "candidate", self.rows), blocked)

    def test_regression(self):
        row = self.rows[self.i]
        row["form"] = "stub"
        guards = [
            x
            for x in read(blocked)
            if (x["archive"], x["name"]) != (row["archive"], row["name"])
        ]
        with self.assertRaisesRegex(SystemExit, "reverted"):
            compare(
                base,
                emit(self.t / "candidate", self.rows),
                emit(self.t / "blocked", guards),
            )

    def test_real_engine_gain(self):
        x = next(x for x in self.rows if x["realm"] == "engine" and x["form"] != "C")
        x["form"] = "C"
        extra = dict(archive=x["archive"], name=x["name"], file="simulated")
        summary = compare(
            base,
            emit(self.t / "candidate", self.rows),
            emit(self.t / "blocked", read(blocked) + [extra]),
        )
        self.assertEqual(
            (summary["engine_additions"], summary["engine_added_bytes"]),
            (1, int(x["bytes"])),
        )

    def test_duplicate_body_no_credit(self):
        covered = {
            x["sha256"] for x in self.rows if x["realm"] == "stage" and x["form"] == "C"
        }
        x = next(
            x
            for x in self.rows
            if x["realm"] == "stage" and x["form"] != "C" and x["sha256"] in covered
        )
        x["form"] = "C"
        extra = dict(archive=x["archive"], name=x["name"], file="simulated")
        summary = compare(
            base,
            emit(self.t / "candidate", self.rows),
            emit(self.t / "blocked", read(blocked) + [extra]),
        )
        self.assertEqual(
            (summary["stage_added_occurrences"], summary["stage_new_bytes"]), (1, 0)
        )


def pair(rows):
    """Two listed rows of one stage that lie end to end and are not C."""
    for x, y in zip(rows, rows[1:]):
        if (
            x["realm"] == y["realm"] == "stage"
            and x["archive"] == y["archive"]
            and x["form"] != "C" != y["form"]
            and int(x["vram"], 16) + int(x["bytes"]) == int(y["vram"], 16)
        ):
            return x, y


class Amend(unittest.TestCase):
    """Corrections to the fixed list: baseline/amendments.csv."""

    def setUp(self):
        t = tempfile.TemporaryDirectory()
        self.addCleanup(t.cleanup)
        self.t = P(t.name)
        self.rows = read(base)
        self.x, self.y = pair(self.rows)
        self.one = dict(
            self.x, bytes=str(int(self.x["bytes"]) + int(self.y["bytes"])), sha256="ab" * 32
        )
        self.changes = [
            dict(self.x, id="t", change="remove"),
            dict(self.y, id="t", change="remove"),
            dict(self.one, id="t", change="add", form="asm"),
        ]
        self.built = [r for r in self.rows if r is not self.x and r is not self.y]
        self.built.append(dict(self.one, form="asm"))

    def test_a_recorded_correction_lets_the_cut_move(self):
        candidate = emit(self.t / "candidate", self.built)
        with self.assertRaisesRegex(SystemExit, "address set"):
            compare(base, candidate, blocked)
        self.assertEqual(compare(base, candidate, blocked, self.changes)["verified_rows"],
                         len(self.rows) - 1)  # fmt: skip

    def test_a_ledger_that_has_the_correction_is_left_alone(self):
        once = amend(loadpath(base), self.changes)
        self.assertEqual(amend(once, self.changes), once)
        self.assertNotIn((self.y["archive"], self.y["vram"]), once)

    def test_it_cannot_drop_listed_addresses(self):
        self.changes[2]["bytes"] = str(int(self.one["bytes"]) - 4)
        with self.assertRaisesRegex(SystemExit, "drops listed addresses"):
            amend(loadpath(base), self.changes)

    def test_it_cannot_grow_into_a_listed_row(self):
        self.changes[2]["bytes"] = str(int(self.one["bytes"]) + 4)
        with self.assertRaisesRegex(SystemExit, "overlaps"):
            amend(loadpath(base), self.changes)

    def test_it_must_name_the_row_as_listed(self):
        self.changes[0]["sha256"] = "00" * 32
        with self.assertRaisesRegex(SystemExit, "not the row being corrected"):
            amend(loadpath(base), self.changes)

    def test_it_cannot_remove_verified_c(self):
        c = next(r for r in self.rows if r["form"] == "C" and r["realm"] == "stage")
        with self.assertRaisesRegex(SystemExit, "remove verified C"):
            amend(loadpath(base), [dict(c, id="t", change="remove"),
                                   dict(c, id="t", change="add", form="asm",
                                        sha256="ab" * 32)])  # fmt: skip

    def test_it_cannot_grant_c(self):
        self.changes[2]["form"] = "C"
        with self.assertRaisesRegex(SystemExit, "cannot grant C"):
            amend(loadpath(base), self.changes)

    def test_new_code_may_not_overlap_a_listed_row(self):
        inside = dict(self.x, vram=f"{int(self.x['vram'], 16) + 4:08X}", bytes="4")
        with self.assertRaisesRegex(SystemExit, "overlaps"):
            amend(loadpath(base), [dict(inside, id="t", change="add", form="data")])

    def test_new_code_is_added_as_not_c(self):
        end = max(int(r["vram"], 16) + int(r["bytes"]) for r in self.rows
                  if r["archive"] == self.x["archive"])  # fmt: skip
        extra = dict(self.x, vram=f"{end:08X}", bytes="8", name="extra", sha256="cd" * 32)
        changes = [dict(extra, id="t", change="add", form="data")]
        candidate = emit(self.t / "candidate", self.rows + [dict(extra, form="stub")])
        self.assertEqual(compare(base, candidate, blocked, changes)["verified_rows"],
                         len(self.rows) + 1)  # fmt: skip


class ByHand(unittest.TestCase):
    """Rows the original authors did not get from C: baseline/by_hand.csv."""

    def setUp(self):
        self.rows = read(base)
        self.r = next(r for r in self.rows if r["realm"] == "engine" and r["form"] != "C")
        self.hand = {(self.r["archive"], self.r["vram"]): dict(self.r, kind="written")}

    def test_listed_rows_are_counted_apart(self):
        plain, apart = coverage(base), coverage(base, self.hand)
        self.assertEqual(apart["engine"]["total_functions"], plain["engine"]["total_functions"] - 1)
        self.assertEqual(apart["engine"]["functions"], plain["engine"]["functions"])
        self.assertEqual(apart["by_hand"]["written"],
                         {"functions": 1, "bytes": int(self.r["bytes"])})  # fmt: skip
        self.assertNotIn("by_hand", plain)

    def test_a_listed_row_built_from_c_is_refused(self):
        c = next(r for r in self.rows if r["realm"] == "engine" and r["form"] == "C")
        with self.assertRaisesRegex(SystemExit, "built from C"):
            compare(base, base, blocked, (), {(c["archive"], c["vram"]): dict(c, kind="written")})

    def test_a_listed_row_must_have_the_listed_bytes(self):
        self.hand[(self.r["archive"], self.r["vram"])]["sha256"] = "00" * 32
        with self.assertRaisesRegex(SystemExit, "other bytes"):
            compare(base, base, blocked, (), self.hand)


if __name__ == "__main__":
    unittest.main()

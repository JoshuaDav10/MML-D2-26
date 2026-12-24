"""Use only metadata. No disc or compiler required."""

import csv
import tempfile
import unittest
from pathlib import Path as P

from compare import compare, readrows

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


if __name__ == "__main__":
    unittest.main()

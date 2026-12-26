"""Metadata checks with synthetic examples for the fast trial diagnostics."""

import contextlib
import io
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

import focus
from compare import readrows
from toolchain import HERE


class Trial(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.rows = readrows(HERE / "baseline/july.csv.gz")

    def test_unique_uncredited_only(self):
        result = focus.queue(self.rows, None, 1)
        self.assertEqual(len(result), 171 + 611)
        self.assertEqual(len(focus.queue(self.rows, "rock_neo", 1)), 171)
        seen = {
            x["sha256"] for x in self.rows if x["realm"] == "stage" and x["form"] == "C"
        }
        for x in result:
            self.assertEqual(x["form"], "stub")
            if x["realm"] == "stage":
                self.assertNotIn(x["sha256"], seen)
                seen.add(x["sha256"])

    def test_addresses_need_archive(self):
        with self.assertRaisesRegex(ValueError, "Ambiguous"):
            focus.select(self.rows, "80101b70", None)
        row = focus.select(self.rows, "0x80101B70", "st11")
        self.assertEqual(row["archive"], "ST11")
        self.assertEqual(row, focus.select(self.rows, row["name"], "ST11"))

    def test_min_words(self):
        targets = focus.queue(self.rows, "ST11", 50)
        self.assertTrue(targets)
        self.assertTrue(
            all(x["archive"] == "ST11" and int(x["bytes"]) >= 200 for x in targets)
        )

    def test_draft_requires_one_stub(self):
        src = 'INCLUDE_ASM("example", first);\nINCLUDE_ASM("example", second);\n'
        text = focus.insert(src, "first", "void first(void) {}")
        self.assertIn("second", text)
        self.assertNotIn("first);", text)
        for source in (src + src, text):
            with self.assertRaisesRegex(ValueError, "Expected one"):
                focus.insert(source, "first", "")

    def test_wrong_address_and_neighbor_changes(self):
        row = dict(vram="80010000", realm="engine")
        addr = int(row["vram"], 16)
        expected = b"abcd"
        raw = b"abcdabcd"
        with (
            tempfile.TemporaryDirectory() as d,
            contextlib.redirect_stdout(io.StringIO()),
            patch.object(focus, "disasm", return_value={}),
        ):

            def compare(data, start=addr):
                return focus.compare_trial(
                    Path(d), row, expected, addr, raw, start, 4, data
                )

            self.assertEqual(compare(raw), 0)
            self.assertNotEqual(compare(b"abceabcd"), 0)
            self.assertNotEqual(compare(b"abcdabce"), 0)
            self.assertNotEqual(compare(raw, addr + 4), 0)

    def test_lined_up_shows_one_place_for_one_added_instruction(self):
        left = {0: "8c820000 lw v0,0(a0)", 4: "10400003 beqz v0,0x80100010", 8: "24020001 li v0,1", 12: "03e00008 jr ra"}
        right = {
            0: "8c820000 lw v0,0(a0)", 4: "00000000 nop", 8: "10400003 beqz v0,0x80100014",
            12: "24020001 li v0,1", 16: "03e00008 jr ra",
        }
        # place by place all four later positions differ. Lined up, one instruction was added.
        self.assertEqual(focus.lined_up(left, right), [(4, [], ["nop"])])
        self.assertEqual(focus.lined_up(left, left), [])
        swapped = {**left, 8: "24030001 li v1,1"}
        self.assertEqual(focus.lined_up(left, swapped), [(8, ["li v0,1"], ["li v1,1"])])

    def test_lined_up_leaves_out_call_targets_that_only_moved(self):
        left = {0: "0c040400 jal 0x80101000", 4: "00000000 nop", 8: "03e00008 jr ra"}
        longer = {0: "00000000 nop", 4: "0c040401 jal 0x80101004", 8: "00000000 nop", 12: "03e00008 jr ra"}
        self.assertEqual(focus.lined_up(left, longer), [(0, [], ["nop"])])
        # at the same length another call target is a real difference
        other = {**left, 0: "0c040401 jal 0x80101004"}
        self.assertEqual(focus.lined_up(left, other), [(0, ["jal 0x80101000"], ["jal 0x80101004"])])

    def test_cache_tampering(self):
        with tempfile.TemporaryDirectory() as d:
            p = Path(d) / "build"
            p.mkdir()
            (p / "rock_neo.exe").write_bytes(b"abcd")
            with self.assertRaisesRegex(ValueError, "reference changed"):
                focus.reference(
                    Path(d),
                    dict(realm="engine", vram="8000F800", bytes="4", sha256="bad"),
                    {},
                )

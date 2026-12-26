"""Stage mapping controls using synthetic byte ranges and dispatcher tables."""

import struct
import tempfile
import unittest
from hashlib import sha256
from pathlib import Path
from unittest.mock import patch

import patterns
import stage_map


class StageMap(unittest.TestCase):
    def setUp(self):
        self.source = "asm/ST01/ovl0__progBIN.bin/800.s"
        self.config = "  - [0x800, asm]\n  - [0x840, asm]\n  - [0x880, data]\n"
        self.row = dict(
            realm="stage", archive="ST01", form="asm", source=self.source,
            name="func_80100000", vram="80100000", bytes="64", sha256="unknown",
        )

    def test_order_and_label(self):
        first = dict(self.row, bytes="32")
        second = dict(first, vram="80100020", name="D_80100020")
        text, dest, src = stage_map.split_segment(self.source, [second, first], self.config)
        self.assertEqual(text, self.config.replace("800, asm", "800, c, Code80100000"))
        self.assertEqual(str(dest), "src/ST01/ovl0__progBIN.bin/Code80100000.c")
        self.assertLess(src.index("func_80100000"), src.index("func_80100020"))
        self.assertEqual(src.count("INCLUDE_ASM("), 2)

    def test_boundaries(self):
        for invalid in (dict(self.row, bytes="60"), dict(self.row, vram="80100004"),
                        dict(self.row, bytes="63"), dict(self.row, form="C")):
            with self.assertRaises(ValueError):
                stage_map.split_segment(self.source, [invalid], self.config)
        with self.assertRaises(ValueError):
            stage_map.split_segment(self.source, [self.row], self.config.replace("asm", "c"))

    def test_multiple_segments_and_collision(self):
        other = self.source.replace("800.s", "840.s")
        parts = {
            self.source: [self.row],
            other: [dict(self.row, vram="80100040", name="func_80100040", source=other)],
        }
        with tempfile.TemporaryDirectory() as tmp, patch.object(stage_map, "ROOT", Path(tmp)):
            config = Path(tmp, "config/overlay/splat.us.ST01/ovl0__progBIN.bin.yaml")
            config.parent.mkdir(parents=True)
            config.write_text(self.config)
            diff = stage_map.make_patch(parts)
            self.assertEqual(diff.count("--- /dev/null"), 2)
            self.assertEqual(diff.count(", c, Code"), 2)
            self.assertEqual(config.read_text(), self.config)
            dest = Path(tmp, "src/ST01/ovl0__progBIN.bin/Code80100040.c")
            dest.parent.mkdir(parents=True)
            dest.write_text("local")
            with self.assertRaisesRegex(ValueError, "replace"):
                stage_map.make_patch(parts)
            self.assertEqual(dest.read_text(), "local")

    def test_everything_keeps_unnamed_blocks_that_have_no_dispatcher(self):
        plain = dict(self.row, bytes="8")
        named = dict(self.row, source="asm/ST01/ovl0__progBIN.bin/libgte.s", vram="80100040", name="func_80100040", bytes="8")
        with patch.object(stage_map, "program", return_value=bytes(0x900)):
            self.assertEqual(stage_map.find_segments([plain, named])[0], {})
            segments, hits = stage_map.find_segments([plain, named], everything=True)
        self.assertEqual(segments, {self.source: [plain]})
        self.assertFalse(hits)

    def test_find_only_unmapped_and_preserve_neighbors(self):
        words = list(patterns.DISPATCH)
        words[2] |= 8
        words[5] |= 0x8010
        words[7] |= 0x40
        body = patterns.LAYOUT.pack(*words)
        row = dict(self.row, bytes=str(len(body)), sha256=sha256(body).hexdigest())
        image = bytes(0x800) + body + bytes(4) + struct.pack("<I", 0x80100000)
        neighbor = dict(self.row, vram="8010003C", bytes="4", name="func_8010003C")
        with patch.object(stage_map, "program", return_value=image):
            segments, hits = stage_map.find_segments([row, neighbor])
            self.assertEqual(segments[self.source], [row, neighbor])
            self.assertEqual(len(hits[self.source]), 1)
            for form in ("stub", "C"):
                self.assertFalse(stage_map.find_segments([row, dict(row, form=form)])[1])
            with self.assertRaisesRegex(ValueError, "Wrong bytes"):
                stage_map.find_segments([dict(row, sha256="changed")])
            with self.assertRaisesRegex(ValueError, "Unknown stage"):
                stage_map.find_segments([row], "UNKNOWN")

"""Synthetic stage dispatcher checks. No game files needed."""

import contextlib
import io
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

import patterns


class Dispatchers(unittest.TestCase):
    def setUp(self):
        self.origin = 0x80108000
        self.image = bytearray(64)
        self.handler = self.origin + 32
        self.image[4:8] = self.handler.to_bytes(4, "little")
        self.words = list(patterns.DISPATCH)
        self.words[2] |= 0x123
        self.words[5] |= 0x8011
        self.words[7] |= 0x8004
        self.body = patterns.LAYOUT.pack(*self.words)

    def decode(self, data):
        return patterns.decode(data, self.origin, self.image, {self.handler})

    def test_signed_low_half_and_draft(self):
        match = self.decode(self.body)
        self.assertEqual(match, patterns.Dispatch(0x123, 0x80108004, self.handler))
        self.assertIn("D_80108004[work[0x123]](work);", match.draft("dispatch"))

    def test_unsigned_low_half(self):
        self.words[5] = 0x3C018010
        self.words[7] = 0x8C220004
        self.origin = 0x80100000
        self.assertEqual(self.decode(patterns.LAYOUT.pack(*self.words)).table, 0x80100004)

    def test_reject_near_misses(self):
        for size in (self.body[:-4], self.body + bytes(4)):
            self.assertIsNone(self.decode(size))
        for index in range(len(self.words)):
            changed = self.words.copy()
            changed[index] ^= 1 << 16  # register, opcode or nonempty delay slot
            self.assertIsNone(self.decode(patterns.LAYOUT.pack(*changed)))
        for slot, value in [(2, 0xFFFF), (7, 0x8005), (7, 0x8040), (7, 0x7FFC)]:
            changed = self.words.copy()
            changed[slot] = (changed[slot] & 0xFFFF0000) | value
            self.assertIsNone(self.decode(patterns.LAYOUT.pack(*changed)))
        self.image[4:8] = bytes(4)
        self.assertIsNone(self.decode(self.body))

    def rows(self):
        return [
            dict(realm="stage", archive=a, name="sample", vram="80108020",
                 source=f"src/{a}/part/code.c", sha256="shared", form="stub", bytes="60")
            for a in ("ST01", "ST01B")
        ]

    def test_duplicates_and_credited_body(self):
        rows = self.rows()
        ref = self.body, self.origin, self.image
        with patch.object(patterns.focus, "reference", return_value=ref) as get:
            self.assertEqual(len(patterns.scan(rows, None, {})["shared"]), 2)
            get.side_effect = [ref, (self.body, self.origin, bytes(64))]
            self.assertFalse(patterns.scan(rows, None, {}))
            rows[1]["form"] = "C"
            self.assertFalse(patterns.scan(rows, None, {}))

    def test_one_bad_copy_or_combination_blocks_group(self):
        match = self.decode(self.body)
        with (
            tempfile.TemporaryDirectory() as folder,
            patch.object(patterns, "ROOT", Path(folder)),
            contextlib.redirect_stdout(io.StringIO()),
        ):
            rows = self.rows()
            for row in rows:
                src = Path(folder) / row["source"]
                src.parent.mkdir(parents=True)
                src.write_text('INCLUDE_ASM("unused", sample);\n')
            groups = {"shared": [(r, match) for r in rows]}
            for i in range(5):
                results = ["exact"] * 4
                if i < 4:
                    results[i] = "different"
                dest = Path(folder) / str(i)
                dest.mkdir()
                with patch.object(patterns, "trial", side_effect=results):
                    count = patterns.check_drafts(groups, None, {}, "test", dest)
                    self.assertEqual(count, int(i == 4))

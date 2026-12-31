import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import mod


class PatchTest(unittest.TestCase):
    MOD = {"address": "0x800C5700", "room": 16, "calls": [["0x8003C21C", "Pl_update", "New"]]}

    def program(self):
        p = bytearray(0xC9800)
        struct.pack_into("<I", p, 0x8003C21C - mod.FILE_BASE, mod.jal(mod.symbols()["Pl_update"]))
        return p

    def test_puts_code_and_call_in_and_nothing_else(self):
        old = self.program()
        new = mod.patch(bytes(old), self.MOD, b"\1\2\3\4", {"New": 0x800C5700})
        self.assertEqual(len(new), len(old))
        differs = {i & ~3 for i in range(len(old)) if old[i] != new[i]}
        self.assertEqual(differs, {0x8003C21C - mod.FILE_BASE, 0x800C5700 - mod.FILE_BASE})
        self.assertEqual(struct.unpack_from("<I", new, 0x8003C21C - mod.FILE_BASE)[0], 0x0C0315C0)

    def test_refuses_a_place_that_is_not_the_named_call(self):
        with self.assertRaisesRegex(ValueError, "not a call of Pl_update"):
            mod.patch(bytes(0xC9800), self.MOD, b"\1\2\3\4", {"New": 0x800C5700})

    def test_refuses_memory_in_use(self):
        p = self.program()
        p[0x800C570F - mod.FILE_BASE] = 1
        with self.assertRaisesRegex(ValueError, "not empty"):
            mod.patch(bytes(p), self.MOD, b"\1\2\3\4", {"New": 0x800C5700})

    def test_refuses_an_address_outside_the_free_memory(self):
        with self.assertRaisesRegex(ValueError, "leave the free memory"):
            mod.compile_mod(Path("."), {"address": "0x800C5000", "room": 16})


class OverlapTest(unittest.TestCase):
    def mod(self, address, site):
        return {"address": address, "room": 0x100, "calls": [[site, "A", "B"]]}

    def test_refuses_the_same_memory_and_the_same_call(self):
        a = self.mod("0x800C5700", "0x80020000")
        with self.assertRaisesRegex(ValueError, "same memory"):
            mod.overlap({"a": a, "b": self.mod("0x800C57F0", "0x80020004")})
        with self.assertRaisesRegex(ValueError, "both change"):
            mod.overlap({"a": a, "b": self.mod("0x800C5800", "0x80020000")})
        mod.overlap({"a": a, "b": self.mod("0x800C5800", "0x80020004")})


if __name__ == "__main__":
    unittest.main()

import struct
import unittest

import rawwords

BASE = 0x80020000


def listing(words, note=""):
    lines = ["nonmatching func_80020000", "", "glabel func_80020000"]
    for n, word in enumerate(words):
        raw = struct.pack("<I", word).hex().upper()
        lines.append(f"    /* {0x10800 + 4 * n:X} {BASE + 4 * n:08X} {raw} */ .word 0x{word:08X}{note}")
    return "\n".join(lines + [".size func_80020000, . - func_80020000", ""])


def shown(text):
    return [" ".join(line.split("*/", 1)[-1].split()) for line in text.splitlines()[3:-1]]


WORDS = [
    0x3C04800B,  # lui a0, 0x800B
    0x84845260,  # lh a0, 0x5260(a0)
    0x10800002,  # beqz a0, +2
    0x8F8207A0,  # lw v0, 0x7A0(gp)
    0x0C00C8D5,  # jal 0x80032354
    0x4A180001,  # rtps
    0x3C101F80,  # lui s0, 0x1F80
    0x36100100,  # ori s0, s0, 0x100
    0x3C02801A,  # lui v0, 0x801A
    0xAC43FFFC,  # sw v1, -4(v0)
    0x03E00008,  # jr ra
    0x00000000,  # nop
]
NAMES = {0x800B5260: "Player_life", 0x80032354: "Sound_play", 0x80098004: "D_80098004", 0x8019FFF0: "D_8019FFF0"}


NEEDS = unittest.skipUnless(rawwords.ready(), "needs the project's Python: run ./mml setup")


class Tests(unittest.TestCase):
    def test_a_listing_is_raw_only_when_every_instruction_is_a_word(self):
        self.assertTrue(rawwords.raw(listing(WORDS)))
        self.assertTrue(rawwords.raw(listing(WORDS, " /* invalid instruction */")))
        mixed = listing(WORDS).replace(".word 0x00000000", "nop")
        self.assertFalse(rawwords.raw(mixed))
        self.assertFalse(rawwords.raw("glabel func_80020000\n"))

    @NEEDS
    def test_words_are_read_with_names_labels_and_address_pairs(self):
        text, unnamed = rawwords.read(listing(WORDS, " /* invalid instruction */"), NAMES, gp=0x80097864)
        self.assertEqual(shown(text), [
            "lui $a0, %hi(Player_life)",
            "lh $a0, %lo(Player_life)($a0)",
            "beqz $a0, .L80020014",
            "lw $v0, %gp_rel(D_80098004)($gp)",
            "jal Sound_play",
            ".L80020014:",
            "rtps",
            "lui $s0, (0x1F800100 >> 16)",
            "ori $s0, $s0, (0x1F800100 & 0xFFFF)",
            "lui $v0, %hi(D_8019FFFC)",
            "sw $v1, %lo(D_8019FFFC)($v0)",
            "jr $ra",
            "nop",
        ])
        self.assertIn("/* 10800 80020000 0B80043C */", text)
        self.assertEqual(unnamed, [0x8019FFFC])
        self.assertEqual(rawwords.nearest(0x8019FFFC, NAMES), "D_8019FFF0 + 0xC")
        self.assertEqual(rawwords.nearest(0x80300000, NAMES), "")

    @NEEDS
    def test_a_call_ends_what_is_known_of_the_scratch_registers(self):
        words = [0x3C02800B, 0x0C00C8D5, 0x00000000, 0x8C445260]  # lui v0; jal; nop; lw a0, 0x5260(v0)
        text, unnamed = rawwords.read(listing(words), NAMES)
        self.assertEqual(shown(text)[0], "lui $v0, 0x800B")
        self.assertEqual(shown(text)[3], "lw $a0, 0x5260($v0)")
        self.assertEqual(unnamed, [])

    @NEEDS
    def test_a_written_register_is_no_longer_an_address(self):
        words = [0x3C01800B, 0x00410821, 0x8C365260]  # lui at; addu at, v0, at; lw s6, 0x5260(at)
        self.assertEqual(shown(rawwords.read(listing(words), NAMES)[0])[2], "lw $s6, 0x5260($at)")


if __name__ == "__main__":
    unittest.main()

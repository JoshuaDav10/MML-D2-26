"""Main-program mapping controls using a synthetic yaml and routine rows."""

import unittest

import main_map


class MainMap(unittest.TestCase):
    def setUp(self):
        self.text = (
            "  - [0x800, c, start]\n  - [0x1000, asm]\n  - [0x1040, asm, libgte]\n"
            "  - [0x1080, asm]\n  - [0x10A0, data]\n"
        )
        row = dict(realm="engine", archive="rock_neo", form="asm")
        self.rows = [
            dict(row, source="asm/rock_neo/1000.s", name="func_80010820", vram="80010820", bytes="32"),
            dict(row, source="asm/rock_neo/1000.s", name="func_80010800", vram="80010800", bytes="32"),
            dict(row, source="asm/rock_neo/1080.s", name="func_80010880", vram="80010880", bytes="32"),
            dict(row, realm="sdk", source="asm/rock_neo/libgte.s", name="RotTrans", vram="80010840", bytes="64"),
        ]

    def test_blocks_become_files_in_link_order(self):
        text, files = main_map.plan(self.rows, self.text)
        self.assertIn("[0x1000, c, Code80010800]", text)
        self.assertIn("[0x1080, c, Code80010880]", text)
        self.assertIn("[0x1040, asm, libgte]", text)
        self.assertEqual(sorted(map(str, files)), [
            "src/rock_neo/Code80010800.c", "src/rock_neo/Code80010880.c",
        ])
        first = files[next(p for p in files if p.name == "Code80010800.c")]
        self.assertLess(first.index("func_80010800"), first.index("func_80010820"))
        self.assertEqual(first.count("INCLUDE_ASM("), 2)
        self.assertIn('"config/../asm/rock_neo/nonmatchings/Code80010800"', first)

    def test_gap_is_refused(self):
        self.rows[0]["vram"] = "80010824"
        with self.assertRaisesRegex(ValueError, "does not follow"):
            main_map.plan(self.rows, self.text)

    def test_short_block_is_refused(self):
        del self.rows[0]
        with self.assertRaisesRegex(ValueError, "do not fill"):
            main_map.plan(self.rows, self.text)

    def test_library_code_is_refused(self):
        self.rows[2]["realm"] = "sdk"
        with self.assertRaisesRegex(ValueError, "not unmapped game code"):
            main_map.plan(self.rows, self.text)

    def test_nothing_to_do(self):
        text = self.text.replace("[0x1000, asm]", "[0x1000, c, a]").replace("[0x1080, asm]", "[0x1080, c, b]")
        self.assertEqual(main_map.plan(self.rows, text), (text, {}))

    def test_patch_creates_the_files(self):
        patch, files = main_map.make_patch(self.rows, self.text)
        self.assertEqual(patch.count("+++ b/src/rock_neo/Code"), 2)
        self.assertIn("-  - [0x1000, asm]", patch)
        self.assertIn("+  - [0x1000, c, Code80010800]", patch)


if __name__ == "__main__":
    unittest.main()

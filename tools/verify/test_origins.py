import unittest

import origins

STAGE = """
segments:
  - name: ST1B_r3_st1b_0_header
    type: dashchunkheader
    start: 0x00000000
  - name: ST1B_r3_st1b_0
    type: code
    start: 0x00000800
    vram: 0x80100000
"""


class Origins(unittest.TestCase):
    def test_stage_weapon_and_support_layouts(self):
        self.assertEqual(origins.read(STAGE), 0x800FF800)
        self.assertEqual(origins.read(STAGE.replace("0x80100000", "0x800D8800")), 0x800D8000)
        self.assertEqual(origins.read(STAGE.replace("0x80100000", "0x801D8000")), 0x801D7800)

    def test_a_layout_without_one_code_segment_is_refused(self):
        with self.assertRaises(ValueError):
            origins.read("segments:\n  - name: x\n    type: dashchunkheader\n")
        with self.assertRaises(ValueError):
            origins.read(STAGE + STAGE)

    def test_main_program(self):
        self.assertEqual(origins.origin("rock_neo"), 0x8000F800)


if __name__ == "__main__":
    unittest.main()

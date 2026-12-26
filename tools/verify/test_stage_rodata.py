"""Synthetic controls for the jump-table layout of stage C files."""
import importlib.util
import struct
import tempfile
import unittest
from pathlib import Path

import stage_rodata
from toolchain import ROOT

VRAM = 0x80100000
CONFIG = """\
options:
  basename: ST99.prog
  target_path: prog.bin
  asm_path: asm
segments:
  - name: prog
    vram: 0x80100000
    subsegments:
      - [0x800, rodata]
      # the tables
      - [0x808, rodata]
      - [0x82C, c, A]
      - [0x86C, c, B]
      - [0x88C, data]
"""
# read-only data from 80100000 to 8010002C, then f1 and f2 of A.c and g1 of B.c
RODATA = (
    0x12345678, 0,           # nothing claims these: they stay assembly data
    0x80100030, 0x80100034,  # table of f1 at 08, where A.c's own data starts
    0,                       # end of the first original file
    0x80100050,              # table of f2 at 14: not 8 bytes from 08, so a new file starts
    0x0000AAAA, 0,           # start of B.c's data
    0x80100070, 0x80100074,  # table of g1 at 20, 8 bytes from 18
    0x55,                    # assembly data again
)
ROWS = [
    dict(name="f1", vram="8010002C", bytes="32", source="src/ST99/prog/A.c"),
    dict(name="f2", vram="8010004C", bytes="32", source="src/ST99/prog/A.c"),
    dict(name="g1", vram="8010006C", bytes="32", source="src/ST99/prog/B.c"),
]
F1 = (
    "nonmatching f1, 0x20\n\nglabel f1\n"
    "    /* 82C 8010002C 1080013C */  lui $at, %hi(jtbl_80100008)\n"
    "    /* 830 80100030 2000228C */  lw $v0, %lo(jtbl_80100008)($at)\n"
    "    /* 848 80100048 0800E003 */  jr $ra\n"
)


def image():
    data = bytes(0x800) + struct.pack(f"<{len(RODATA)}I", *RODATA)
    return data + bytes(0x88C - len(data))


def tree(root):
    """A stage program with three unmatched functions, as splat leaves it."""
    (root / "config/overlay/splat.us.ST99").mkdir(parents=True)
    (root / "config/overlay/splat.us.ST99/prog.yaml").write_text(CONFIG)
    (root / "prog.bin").write_bytes(image())
    (root / "src/ST99/prog").mkdir(parents=True)
    (root / "src/ST99/prog/A.c").write_text(
        '#include "common.h"\n\n// first\nINCLUDE_ASM("asm/nonmatchings/A", f1);\n'
        'INCLUDE_ASM("asm/nonmatchings/A", f2);\n'
    )
    (root / "src/ST99/prog/B.c").write_text("void g1(void) {\n}\n")
    return root / "config/overlay/splat.us.ST99/prog.yaml"


class LayoutTests(unittest.TestCase):
    def plan(self, symbols=()):
        sources = {"src/ST99/prog/A.c": "", "src/ST99/prog/B.c": ""}
        return stage_rodata.plan(ROWS, CONFIG, image(), {VRAM + 8}, set(symbols), sources)

    def test_each_file_gets_the_run_of_its_tables(self):
        pieces, before, after = self.plan()
        self.assertEqual(pieces, [
            (VRAM, "rodata", None), (VRAM + 0x08, ".rodata", "A"),
            (VRAM + 0x18, ".rodata", "B"), (VRAM + 0x28, "rodata", None),
        ])
        self.assertEqual(dict(before), {
            # f2's table is 8-aligned from another start: mark the boundary
            ("src/ST99/prog/A.c", "f2"): ['RODATA_WORDS(D_80100010, "0x00000000");', "RODATA_FILE(01);"],
            ("src/ST99/prog/B.c", "g1"): ['RODATA_WORDS(D_80100018, "0x0000AAAA, 0x00000000");'],
        })
        self.assertFalse(any(after.values()))

    def test_named_addresses_split_the_words(self):
        _, before, _ = self.plan({VRAM + 0x1C})
        self.assertEqual(before[("src/ST99/prog/B.c", "g1")], [
            'RODATA_WORDS(D_80100018, "0x0000AAAA");', 'RODATA_WORDS(D_8010001C, "0x00000000");',
        ])

    def test_migrate_writes_once_and_then_has_nothing_to_do(self):
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            config = tree(root)
            done = stage_rodata.migrate(root, ROWS, {VRAM + 8}, set())
            self.assertEqual(done, "2 C pieces, 1 file marks, 2 word blocks, 0 moved includes")
            text = config.read_text()
            self.assertIn(
                "run it again instead of editing them.\n"
                "      - [0x800, rodata]\n      - [0x808, .rodata, A]\n"
                "      - [0x818, .rodata, B]\n      - [0x828, rodata]\n      - [0x82C, c, A]\n",
                text,
            )
            self.assertNotIn("# the tables", text)
            a = (root / "src/ST99/prog/A.c").read_text()
            self.assertIn(
                '// first\nINCLUDE_ASM("asm/nonmatchings/A", f1);\n'
                'RODATA_WORDS(D_80100010, "0x00000000");\nRODATA_FILE(01);\nINCLUDE_ASM(',
                a,
            )
            self.assertTrue((root / "src/ST99/prog/B.c").read_text().startswith("RODATA_WORDS(D_80100018"))
            self.assertEqual(stage_rodata.migrate(root, ROWS, {VRAM + 8}, set()), "")
            self.assertEqual(config.read_text(), text)
            self.assertEqual((root / "src/ST99/prog/A.c").read_text(), a)

    def test_the_main_program_is_laid_out_the_same_way_and_keeps_its_header_line(self):
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            tree(root)
            config = root / stage_rodata.MAIN
            config.write_text(
                CONFIG.replace("segments:\n", "segments:\n  - [0x800, header]\n").replace("ST99.prog", "rock_neo")
            )
            # the library's functions are in the ledger too, as assembly: their tables stay where they are
            rows = ROWS[:2] + [dict(ROWS[2], source="asm/psxsdk/code.s")]
            done = stage_rodata.migrate(root, rows, {VRAM + 8}, set(), main=True)
            self.assertEqual(done, "1 C pieces, 1 file marks, 1 word blocks, 0 moved includes")
            text = config.read_text()
            self.assertIn("  - [0x800, header]\n", text)
            self.assertIn(
                "      - [0x800, rodata]\n      - [0x808, .rodata, A]\n"
                "      - [0x818, rodata]\n      - [0x82C, c, A]\n",
                text,
            )
            self.assertEqual(stage_rodata.layout(text)[1][0], (0x800, "rodata", None))
            self.assertEqual(stage_rodata.migrate(root, rows, {VRAM + 8}, set(), main=True), "")

    def test_a_marked_file_with_tables_outside_its_piece_is_refused(self):
        sources = {"src/ST99/prog/A.c": "RODATA_FILE(01);\n", "src/ST99/prog/B.c": ""}
        config = CONFIG.replace("      - [0x82C, c, A]", "      - [0x808, .rodata, A]\n      - [0x810, rodata]\n      - [0x82C, c, A]")
        with self.assertRaises(ValueError):
            stage_rodata.plan(ROWS, config, image(), {VRAM + 8}, set(), sources)


class BuildStepTests(unittest.TestCase):
    def word(self, address):
        return struct.unpack_from("<I", image(), address - VRAM + 0x800)[0]

    def test_an_unmatched_function_brings_its_table(self):
        block = stage_rodata.table_block(F1, VRAM + 8, VRAM + 0x18, self.word)
        self.assertEqual(block.splitlines()[1:], [
            "    rodata_here", "    .align 3", "jtbl_80100008:",
            "    .word .L80100030", "    .word .L80100034", "    .section .text", "",
        ])
        self.assertEqual(stage_rodata.strip(block + F1), F1)
        self.assertEqual(stage_rodata.strip(F1), F1)
        # a table outside the piece its file owns is still assembly data
        self.assertEqual(stage_rodata.table_block(F1, VRAM + 0x10, VRAM + 0x18, self.word), "")
        # a matched function's listing is blanked by the guard: nothing to add
        self.assertEqual(stage_rodata.table_block('.error "no"\n', VRAM, VRAM + 0x40, self.word), "")

    def test_after_split_changes_listings_and_the_linker_script_once(self):
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            config = tree(root)
            stage_rodata.migrate(root, ROWS, {VRAM + 8}, set())
            folder = root / "asm/nonmatchings/A"
            folder.mkdir(parents=True)
            (folder / "f1.s").write_text(F1)
            script = root / "ST99.prog.ld"
            script.write_text("build/src/A.c.o(.rodata);\nbuild/asm/data/800.rodata.s.o(.rodata);\n")
            self.assertEqual(stage_rodata.after_split(config, root), 1)
            text = (folder / "f1.s").read_text()
            self.assertTrue(text.startswith(stage_rodata.MARK) and text.endswith(F1))
            self.assertEqual(
                script.read_text(),
                "build/src/A.c.o(SORT_BY_NAME(.rodata*));\nbuild/asm/data/800.rodata.s.o(.rodata);\n",
            )
            self.assertEqual(stage_rodata.after_split(config, root), 0)
            self.assertEqual((folder / "f1.s").read_text(), text)

    def test_compiler_tables_go_through_the_macro(self):
        spec = importlib.util.spec_from_file_location("patchasm", ROOT / "tools/patchasm.py")
        patchasm = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(patchasm)
        out = patchasm.place_rodata("\t.rdata\n\t.align\t3\n$L5:\n\t.word\t$L1\n\t.text\n# .rdata in a comment\n")
        self.assertTrue(out.startswith(".macro rodata_here\n.rdata\n.endm\n"))
        self.assertIn("\nrodata_here\n\t.align\t3\n", out)
        self.assertIn("# .rdata in a comment", out)


if __name__ == "__main__":
    unittest.main()

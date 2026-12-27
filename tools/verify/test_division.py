"""The pinned assembler must keep both HI/LO spacing and division checks."""

import json
import shutil
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

import toolchain
from toolchain import HERE, ROOT

sys.path.insert(0, str(ROOT / "tools/maspx"))
from maspsx import MaspsxProcessor
sys.path.pop(0)


def translate(move, gap, op="div", expand=True):
    src = [move + "\t$2"] + ["addu\t$5,$6,$7"] * gap + [op + "\t$2,$3,$4"]
    return MaspsxProcessor(src, expand_div=expand).process_lines()


class DivisionTests(unittest.TestCase):
    def test_result_read_then_division(self):
        for move in ("mflo", "mfhi"):
            for gap in range(3):
                with self.subTest(move=move, gap=gap):
                    out = translate(move, gap)
                    div = "div\t$zero,$3,$4"
                    self.assertEqual(out.count(div), 1)
                    self.assertNotIn("div\t$2,$3,$4", out)
                    self.assertEqual(sum(s.startswith("nop") for s in out[:out.index(div)]), 2-gap)
                    self.assertEqual(out.count("addu\t$5,$6,$7"), gap)
                    self.assertIn("break\t0x7", out)
                    self.assertIn("break\t0x6", out)
                    self.assertIn("mflo\t$2", out[out.index(div):])

    def test_disabled_and_multiply(self):
        for gap in range(3):
            for op, expand in (("div", False), ("mult", True)):
                out = translate("mflo", gap, op, expand)
                self.assertEqual(out.count(op + "\t$2,$3,$4"), 1)
                self.assertNotIn("break\t0x7", out)


def run(lines, expand=True):
    out = MaspsxProcessor(lines, expand_div=expand).process_lines()
    return [x.split(" #")[0].strip() for x in out if not x.startswith((".set", "#"))]


class PauseTests(unittest.TestCase):
    """Two instructions must pass between reading HI/LO and the next multiply or divide."""

    def test_the_unsigned_forms_wait_too(self):
        for op, first in (("multu", "multu\t$2,$3,$4"), ("divu", "divu\t$zero,$3,$4"), ("remu", "divu\t$zero,$3,$4")):
            for gap in range(3):
                with self.subTest(op=op, gap=gap):
                    out = run(["mfhi\t$2"] + ["addu\t$5,$6,$7"] * gap + [op + "\t$2,$3,$4"])
                    self.assertEqual(out[: out.index(first)].count("nop"), 2 - gap)

    def test_the_result_a_divide_ends_with_waits_too(self):
        # the listing of rock_neo/func_8005DF4C: mflo; li; nop; divu
        for op, move in (("divu", "mflo"), ("remu", "mfhi"), ("div", "mflo"), ("rem", "mfhi")):
            with self.subTest(op=op):
                out = run([op + "\t$3,$4,$5", "li\t$6,0xF0", "divu\t$7,$8,$6"])
                start = out.index(move + "\t$3")
                self.assertEqual(out[start + 1 : out.index("divu\t$zero,$8,$6")], ["li\t$6,0xF0", "nop"])
                out = run([op + "\t$3,$4,$5", "multu\t$8,$6"])
                self.assertEqual(out[out.index(move + "\t$3") + 1 :], ["nop", "nop", "multu\t$8,$6"])
                # far enough already: nothing added
                out = run([op + "\t$3,$4,$5", "li\t$6,1", "li\t$9,2", "multu\t$8,$6"])
                self.assertNotIn("nop", out[out.index(move + "\t$3") :])

    def test_no_nop_after_a_divide_when_the_next_instruction_starts_with_lui(self):
        # rock_neo/Swing_Camera2 ends: mflo v0; lui at; sb v0. A plain use of the result waits one instruction.
        for op, move in (("divu", "mflo"), ("div", "mflo"), ("rem", "mfhi"), ("remu", "mfhi")):
            with self.subTest(op=op):
                out = run([op + "\t$2,$3,$4", "sb\t$2,D_800A395F"])
                self.assertEqual(out[out.index(move + "\t$2") + 1 :], ["sb\t$2,D_800A395F"])
                out = run([op + "\t$2,$3,$4", "addu\t$5,$2,$6"])
                self.assertEqual(out[out.index(move + "\t$2") + 1 :], ["nop", "addu\t$5,$2,$6"])

    def test_a_multiply_right_after_a_divide_waits_two_even_when_it_uses_the_result(self):
        # rock_neo/func_8002D404: mflo; nop; nop; mult. One nop was the old output.
        for op, move in (("divu", "mflo"), ("div", "mflo")):
            with self.subTest(op=op):
                out = run([op + "\t$3,$4,$5", "mult\t$3,$6"])
                self.assertEqual(out[out.index(move + "\t$3") + 1 :], ["nop", "nop", "mult\t$3,$6"])

    def test_a_plain_load_before_the_next_multiply_is_followed_by_one_nop(self):
        # ARM10R/func_800D8D08: mflo a0; lw v0,28(s1); nop; mult a2,v1. The
        # multiply does not read the load, so no load-delay nop fills the pause.
        # All 112 such places in the original programs have exactly one nop.
        src = ["mult\t$4,$3", "mflo\t$4", "lw\t$2,28($17)", "mult\t$6,$3"]
        out = run(src)
        self.assertEqual(out[out.index("mflo\t$4") + 1 :], ["lw\t$2,28($17)", "nop", "mult\t$6,$3"])
        # The multiply reads the load: the load-delay nop is the pause. Still one.
        src = ["mult\t$4,$3", "mflo\t$11", "lw\t$6,52($sp)", "mult\t$6,$2"]
        out = run(src)
        self.assertEqual(out[out.index("mflo\t$11") + 1 :], ["lw\t$6,52($sp)", "nop", "mult\t$6,$2"])

    def test_the_pause_after_a_load_is_for_that_load_only(self):
        # Two instructions already stand between: no nop. A later plain load gets none either.
        src = ["mflo\t$4", "lw\t$2,28($17)", "addu\t$5,$5,$7", "mult\t$6,$3", "lw\t$2,28($17)", "addu\t$5,$5,$7"]
        self.assertEqual(run(src), src)
        # A load through a symbol is two instructions (lui, lw) and needs no nop.
        out = run(["mflo\t$4", "lw\t$2,D_800A395C", "mult\t$6,$3"])
        self.assertNotIn("nop", [line.split("#")[0].strip() for line in out])

    def test_unsigned_remainder_is_written_out_like_the_divide(self):
        self.assertEqual(run(["remu\t$2,$3,$4"]), [
            "divu\t$zero,$3,$4", "bnez\t$4,.L_NOT_DIV_BY_ZERO_0", "nop", "break\t0x7",
            ".L_NOT_DIV_BY_ZERO_0:", "mfhi\t$2",
        ])
        self.assertEqual(run(["remu\t$2,$3,$4"], expand=False), ["remu\t$2,$3,$4"])


class OrderTests(unittest.TestCase):
    """Where the original assembler adds the base register before $at."""

    def test_a_store_to_a_far_plain_address(self):
        # ST05/func_80111898: sh zero to 0x1F800122 indexed by v0
        self.assertEqual(run(["sh\t$0,528482594($2)"]), [
            "lui\t$at,%hi(528482594)", "addu\t$at,$2,$at", "sh\t$0,%lo(528482594)($at)",
        ])
        for near in ("sh\t$0,32767($2)", "sw\t$4,-4($sp)", "sb\t$2,Game_work+2($3)"):
            self.assertEqual(run([near]), [near])

    def test_a_load_from_a_far_plain_address(self):
        # rock_neo/func_80023EA8: lw s6 from 0x1F8001C8 indexed by v0. Any registers.
        self.assertEqual(run(["lw\t$22,528482760($2)", "addu\t$4,$5,$6"]), [
            "lui\t$at,%hi(528482760)", "addu\t$at,$2,$at", "lw\t$22,%lo(528482760)($at)", "addu\t$4,$5,$6",
        ])
        self.assertEqual(run(["lhu\t$2,49344($2)", "addu\t$4,$5,$6"])[:2], ["lui\t$at,%hi(49344)", "addu\t$at,$2,$at"])
        self.assertEqual(run(["lw\t$22,32767($2)", "addu\t$4,$5,$6"])[0].split(" ")[0], "lw\t$22,32767($2)")

    def test_the_left_half_of_an_unaligned_load(self):
        # rock_neo/func_80037890: a struct copied from a table that is expanded base register first
        self.assertEqual(run(["lwl\t$2,STAGE_IDX_LOAD_ADDRESS+3($4)"]), [
            "lui\t$at,%hi(STAGE_IDX_LOAD_ADDRESS+3)", "addu\t$at,$4,$at",
            "lwl\t$2,%lo(STAGE_IDX_LOAD_ADDRESS+3)($at)",
        ])
        for other in ("lwl\t$2,Game_work+3($4)", "lwl\t$2,3($4)"):
            self.assertEqual(run([other]), [other])


class OtherTests(unittest.TestCase):
    """Three nops the assembler step got wrong, and the forms of another assembler."""

    def test_a_branch_behind_noreorder_waits_for_the_divide(self):
        # rock_neo/func_8004BDC8: div; mflo; nop; blez with a filled delay slot
        for op, move in (("div", "mflo"), ("divu", "mflo"), ("rem", "mfhi"), ("remu", "mfhi")):
            with self.subTest(op=op):
                out = run([
                    op + "\t$2,$3,$4", ".set\tnoreorder", ".set\tnomacro", "blez\t$2,$L5",
                    "addu\t$5,$6,$7", ".set\tmacro", ".set\treorder",
                ])
                at = out.index(move + "\t$2")
                self.assertEqual(out[at + 1 : at + 3], ["nop", "blez\t$2,$L5"])

    def test_a_store_by_name_after_a_load_leaves_the_mark_the_gp_pass_reads(self):
        # rock_neo/func_80038894: lbu v0,D_800A395E; nop; sw v0,%gp_rel(D_8009866C)(gp).
        # Only tools/gprel.py knows the store is one instruction; it reads this mark.
        out = MaspsxProcessor(["lbu\t$2,D_800A395E", "sw\t$2,D_8009866C"], expand_div=True).process_lines()
        self.assertEqual([out[0], out[2]], ["lbu\t$2,D_800A395E", "sw\t$2,D_8009866C"])
        self.assertRegex(out[1], r"^\s*#nop\b.*uses \$at")
        out = MaspsxProcessor(["lbu\t$2,D_800A395E", "sw\t$3,D_8009866C"], expand_div=True).process_lines()
        self.assertEqual(out, ["lbu\t$2,D_800A395E", "sw\t$3,D_8009866C"])

    def test_a_constant_that_takes_two_instructions_is_the_pause_already(self):
        # rock_neo/func_800679B8: mfhi v0; lui a3; ori a3; multu a1,a3
        out = run(["mfhi\t$2", "li\t$7,0xcccccccd", "multu\t$5,$7"])
        self.assertEqual(out, ["mfhi\t$2", "li\t$7,0xcccccccd", "multu\t$5,$7"])
        for short in ("0xF0", "0x10000", "-1"):
            with self.subTest(short=short):
                out = run(["mfhi\t$2", "li\t$7," + short, "multu\t$5,$7"])
                self.assertEqual(out, ["mfhi\t$2", "li\t$7," + short, "nop", "multu\t$5,$7"])

    def test_the_other_forms_apply_to_listed_functions_only(self):
        # rock_neo/func_8002DE5C and func_8002DEEC: ori for a small constant, and the
        # whole constant address in $at before the index register is added
        src = [
            ".ent\tfunc_A", "func_A:", "li\t$17,0x00000004", "lbu\t$2,-2146693696($2)", "addu\t$3,$2,$4",
            ".end\tfunc_A", ".ent\tfunc_B", "func_B:", "li\t$17,0x00000004", ".end\tfunc_B",
        ]
        out = MaspsxProcessor(src, expand_div=True, other={"func_A"}).process_lines()
        out = [x.split(" #")[0].strip() for x in out]
        cut = out.index(".ent\tfunc_B")
        first, second = out[:cut], out[cut:]
        self.assertIn("ori\t$17,$zero,0x00000004", first)
        at = first.index("lui\t$at,0x800C")
        self.assertEqual(
            first[at : at + 4],
            ["lui\t$at,0x800C", "ori\t$at,$at,0xDC0", "addu\t$at,$at,$2", "lbu\t$2,0($at)"],
        )
        self.assertEqual(first[at + 5 : at + 7], ["nop", "addu\t$3,$2,$4"])
        self.assertIn("li\t$17,0x00000004", second)
        # a constant ori cannot write, or one the assembler writes with ori anyway, is left alone
        out = MaspsxProcessor([".ent\tfunc_A", "li\t$4,-1", "li\t$5,0x9000"], other={"func_A"}).process_lines()
        self.assertEqual(out[-2:], ["li\t$4,-1", "li\t$5,0x9000"])

    def test_the_list_is_a_text_file_with_comments(self):
        import os
        from maspsx import other_functions
        with tempfile.TemporaryDirectory() as d:
            path = Path(d) / "other.txt"
            path.write_text("# why\nfunc_A   # first\n\nfunc_B\n")
            before = os.environ.get("MASPSX_OTHER")
            os.environ["MASPSX_OTHER"] = str(path)
            try:
                self.assertEqual(other_functions(), {"func_A", "func_B"})
                os.environ["MASPSX_OTHER"] = str(Path(d) / "missing.txt")
                self.assertEqual(other_functions(), frozenset())
            finally:
                if before is None:
                    del os.environ["MASPSX_OTHER"]
                else:
                    os.environ["MASPSX_OTHER"] = before

    def test_the_list_is_found_from_any_folder(self):
        # a trial runs the step from a temporary folder, the build from the project root
        import os
        import maspsx
        self.assertEqual(Path(maspsx.OTHER_LIST).resolve(), (ROOT / "config/other_assembler.txt").resolve())
        before, here = os.environ.pop("MASPSX_OTHER", None), os.getcwd()
        with tempfile.TemporaryDirectory() as d:
            os.chdir(d)
            try:
                self.assertEqual(maspsx.other_functions(), {"func_8002DE5C", "func_8002DEEC"})
            finally:
                os.chdir(here)
                if before is not None:
                    os.environ["MASPSX_OTHER"] = before

    def test_the_project_list_names_only_functions_that_exist(self):
        names = [x.split("#")[0].strip() for x in (ROOT / "config/other_assembler.txt").read_text().splitlines()]
        names = [x for x in names if x]
        self.assertTrue(names)
        source = (ROOT / "src/rock_neo/Code8002DE5C.c").read_text()
        for name in names:
            self.assertIn(name, source)


class UpgradeTests(unittest.TestCase):
    def test_each_older_installed_tree_upgrades_to_the_expected_one(self):
        expected = json.loads((HERE / "installed.json").read_text())["maspx"]
        self.assertEqual(toolchain.installed_hash(ROOT / "tools/maspx"), expected)
        for old, done in toolchain.OLD_MASPX.items():
            with self.subTest(done=done), tempfile.TemporaryDirectory() as tmp:
                tree = Path(tmp) / "maspx"
                shutil.copytree(ROOT / "tools/maspx", tree, ignore=shutil.ignore_patterns("__pycache__"))
                for name in reversed(toolchain.MASPX_STEPS[done:]):
                    subprocess.run(
                        ["patch", "-s", "--batch", "--fuzz=0", "-R", "-p1", "-i", HERE / "patches" / name],
                        cwd=tree, check=True,
                    )
                self.assertEqual(toolchain.installed_hash(tree), old)
                toolchain.upgrade_maspx(tree, expected)
                self.assertEqual(toolchain.installed_hash(tree), expected)

    def test_an_unknown_tree_is_left_alone(self):
        with tempfile.TemporaryDirectory() as tmp:
            tree = Path(tmp) / "maspx"
            shutil.copytree(ROOT / "tools/maspx", tree, ignore=shutil.ignore_patterns("__pycache__"))
            (tree / "maspsx/__init__.py").write_text("# mine\n")
            with self.assertRaises(ValueError):
                toolchain.upgrade_maspx(tree, "0" * 64)
            self.assertEqual((tree / "maspsx/__init__.py").read_text(), "# mine\n")


if __name__ == "__main__":
    unittest.main()

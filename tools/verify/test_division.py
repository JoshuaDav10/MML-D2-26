"""The pinned assembler must keep both HI/LO spacing and division checks."""

import sys
import unittest

from toolchain import ROOT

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

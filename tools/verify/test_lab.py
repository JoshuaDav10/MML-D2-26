import unittest

import lab


class LabTests(unittest.TestCase):
    def test_tidy_keeps_instructions_and_names_registers(self):
        text = "\n".join([
            "\t.file\t1 \"q.c\"", "gcc2_compiled.:", "__gnu_compiled_c:", "\t.text", "\t.align\t2",
            "\t.globl\tf", "\t.ent\tf", "f:", "\t.frame\t$sp,0,$31", "\tlb\t$3,0($5)",
            "\tj\t$31", "\taddu\t$2,$3,$2", "\t.end\tf", "",
        ])  # fmt: skip
        self.assertEqual(
            lab.tidy(text), "f:\n\tlb\t$v1,0($a1)\n\tj\t$ra\n\taddu\t$v0,$v1,$v0"
        )

    def test_order_lists_instructions_as_the_pass_left_them(self):
        dump = (
            "(note 2 0 4 \"\" NOTE_INSN_DELETED)\n\n"
            "(insn 55 52 22 (set (reg:QI 82)\n        (mem/s:QI (plus:SI (reg/v:SI 72)\n"
            "                (const_int 11)))) 166 {movqi_internal2} (nil)\n    (nil))\n\n"
            "(insn 22 55 57 (set (reg/v:SI 73)\n        (plus:SI (reg/v:SI 72)\n"
            "            (const_int 24))) 3 {addsi3_internal} (nil)\n    (nil))\n\n"
        )
        rows = lab.order(dump)
        self.assertEqual(len(rows), 2)
        self.assertIn("55  (set (reg:QI 82) (mem/s:QI (plus:SI (reg/v:SI 72) (const_int 11))))", rows[0])
        self.assertTrue(rows[0].rstrip().endswith("{movqi_internal2}"))
        self.assertIn("  22  (set (reg/v:SI 73)", rows[1])


if __name__ == "__main__":
    unittest.main()

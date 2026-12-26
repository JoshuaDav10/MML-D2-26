"""Synthetic controls for scratch switches, scored edits and paired workers."""
import os
import struct
import tempfile
import unittest
from pathlib import Path
from types import SimpleNamespace as NS
from unittest.mock import patch

import focus
import ladder
import pairing
import refine
import switches


class SwitchTests(unittest.TestCase):
    # sltiu, beqz, sll, lui, addu, lw, nop, jr, nop
    words = (0x2c620003, 0x10400006, 0x00031080,
             0x3c018011, 0x00220821, 0x8c22fff0, 0, 0x00400008, 0)
    listing = ("/* 00 8010000C 1180013C */ lui $at, %hi(jtbl_8010FFF0)\n"
               "glabel .L80100000\n.L80100020:\n")

    def decode(self, *targets):
        return switches.decode(self.listing, 0x80100000, struct.pack("<9I", *self.words),
                               0x8010FFF0, struct.pack("<%dI" % len(targets), *targets))

    def test_signed_offset_and_repeated_default(self):
        self.assertEqual(self.decode(0x80100020, 0x80100000, 0x80100020, 77),
                         {"jtbl_8010FFF0": (0, (".L80100020", ".L80100000", ".L80100020"))})

    def test_no_guessing(self):
        for targets in ((0x80100020,), (0x80100000, 0x80100002, 0x80100020),
                        (0x80100000, 0x80100000, 0x80200000)):
            with self.assertRaises(ValueError):
                self.decode(*targets)
        with self.assertRaises(ValueError):
            switches.bound(self.words, 3, 0x8010fff4)
        with self.assertRaises(ValueError):
            switches.bound((0,)+self.words[1:], 3, 0x8010fff0)

    def test_layout_preserves_neighbors(self):
        config = "  - [0x800, rodata]\n  - [0x900, c, actors]\n"
        result = switches.layout(config, "actors", 0x820, 0x830)
        self.assertEqual(result, "  - [0x800, rodata]\n  - [0x820, .rodata, actors]\n"
                         "  - [0x830, rodata]\n  - [0x900, c, actors]\n")
        self.assertIn("[0x840, rodata]", switches.layout(result, "actors", 0x830, 0x840))
        self.assertIn("[0x810, .rodata, actors]", switches.layout(result, "actors", 0x810, 0x820))
        with self.assertRaises(ValueError):
            switches.layout(result, "actors", 0x850, 0x860)
        with self.assertRaises(ValueError):
            switches.layout(config, "actors", 0x8f0, 0x910)

    def test_no_assembly_fallback(self):
        with self.assertRaises(ValueError):
            focus.require_c_body(b".ent f\n.include bad.s\n.end f\n", "f")


class RefinementTests(unittest.TestCase):
    def test_whole_module_required(self):
        self.assertEqual(refine.score(b"abcd", 4, 0, b"1234abcd", (4, 4, b"1234abcd"))[0], 0)
        with self.assertRaises(ValueError):
            refine.score(b"abcd", 4, 0, b"1234abcd", (4, 4, b"1235abcd"))
        with self.assertRaises(ValueError):
            refine.score(b"abcd", 4, 0, b"1234abcd", (0, 4, b"abcdabcd"))

    def test_limits_and_dependencies(self):
        draft = "void f(void) {\n    s32 a;\n    s32 b;\n    g();\n    x[0] = 4;\n}\n"
        def evaluate(s):
            return (int(s.index("a;") < s.index("b;")), 0, 0)
        self.assertEqual(refine.search(draft, "f", evaluate, 1)[-1], 1)
        _, score, _, count = refine.search(draft, "f", evaluate, 9)
        self.assertEqual((score[0], count), (0, 2))
        self.assertEqual(len(list(refine.neighbors(draft, "f"))), 1)
        a = refine.simple("M2C_FIELD(p, u32 *, 4) = 1;")
        b = refine.simple("M2C_FIELD(p, s16 *, 6) = 2;")
        self.assertFalse(refine.disjoint(a, b))
        self.assertFalse(refine.disjoint(a, refine.simple("p->b = call();")))

    def test_forward_only_known_two_arg_callee(self):
        src = ("M2C_UNK func_80012344(M2C_UNK);\nvoid f(u8 *p) {\n"
               "    func_80012344(0);\n}\n")
        with patch.object(refine, "engine_pairs", return_value=set()):
            self.assertEqual(list(refine.forwarded(src, "f")), [])
        with patch.object(refine, "engine_pairs", return_value={"func_80012344"}):
            self.assertIn("func_80012344((s32)p, 0);", next(refine.forwarded(src, "f")))


class PairedWork(unittest.TestCase):
    @patch("builtins.print")
    def test_assignments_and_barrier(self, _print):
        tasks = [dict(Target=a, Leader=a, Locations=a, Tier="standard", Bytes=8,
                      Unlocks=8, **{"Machine miss": ""}) for a in ("ST/A", "ST/B", "ST/C")]
        world = NS(head="abc", tasks=tasks, families={t["Target"]:[t] for t in tasks},
                   row=lambda n,a: {"archive":a, "name":n})
        world.families["ST/A"].append({"Locations":"ST/D"})
        with tempfile.TemporaryDirectory() as d, patch.object(ladder, "BATCHES", Path(d)):
            b = ladder.Batch("shared")
            pairing.create(world, b, 1)
            with self.assertRaises(ValueError):
                pairing.create(world, b, 1)
            submit = NS(cmd="submit", function="D", archive="ST")
            pairing.authorize(submit, world, b, "claude")
            with self.assertRaises(ValueError):
                pairing.authorize(submit, world, b, "codex")
            merge = NS(cmd="batch", action="merge")
            for worker in pairing.WORKERS:
                with self.assertRaises(ValueError):
                    pairing.authorize(merge, world, b, "lead")
                with patch.dict(os.environ, MML_WORKER=worker):
                    pairing.run(NS(action="done"), world, b)
            pairing.authorize(merge, world, b, "lead")
            with self.assertRaises(ValueError):
                pairing.authorize(submit, world, b, "claude")
            world.head="xyz"
            with self.assertRaises(ValueError):
                pairing.authorize(merge, world, b, "lead")

    def test_copies_show_what_an_exact_row_hides(self):
        world = NS(family=lambda target: ["ST1/B", "ST2/B"])
        self.assertEqual(pairing.copies(world, {"ST0/B", "ST1/B", "ST2/B"}, "ST0/B"), "3/3 copies")
        self.assertEqual(pairing.copies(world, {"ST0/B"}, "ST0/B"), "1/3 copies, 2 LEFT")
        self.assertEqual(pairing.copies(world, set(), "ST0/B"), "0/3 copies")

    def test_directory_traversal(self):
        with self.assertRaises(ValueError):
            ladder.Batch("..")

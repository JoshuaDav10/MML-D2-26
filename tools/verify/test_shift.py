"""The shift test's own rules, on small made-up programs. No game file is needed."""

import sys
import subprocess
import collections
import struct
import tempfile
import unittest
from pathlib import Path
from unittest import mock

import addresses
import reach
import shift

CODE, DATA = 0x80010000, 0x80010100


def lui(rt):
    return 0x3C000000 | rt << 16


def i_type(op, rs, rt, half=0):
    return op << 26 | rs << 21 | rt << 16 | half & 0xFFFF


def add(rd, rs, rt):
    return rs << 21 | rt << 16 | rd << 11 | 0x21


def sll(rd, rt, by):
    return rt << 16 | rd << 11 | by << 6


ADDIU, SLTI, BNE, LW, SW = 9, 10, 5, 35, 43


class Fake:
    """One function at CODE and names in the data from DATA on."""

    def __init__(self, code, **labels):
        # code: words, or (word, name, distance) for the lower half of an address
        self.words = [c[0] if isinstance(c, tuple) else c for c in code]
        self.words += [0] * (0x80 - len(self.words))
        self.start, self.end = CODE, CODE + 4 * len(self.words)
        self.code = CODE, DATA
        self.labels = {"Code": CODE, **labels}
        self.pieces = {}
        self.relocations, self.values = collections.defaultdict(list), {}
        for i, c in enumerate(code):
            if isinstance(c, tuple):
                kind = shift.R_HI if c[0] >> 26 == 15 else shift.R_LO
                self.relocations[CODE + 4 * i].append((kind, c[1], False, labels[c[1]]))
                self.values[CODE + 4 * i] = labels[c[1]] + c[2]

    def word(self, address):
        return self.words[(address - self.start) // 4]

    def __contains__(self, address):
        return self.start <= address < self.end


def spans(code, **labels):
    p = Fake(code, **labels)
    return reach.Reach({"main": p}, {"main": p.values}, "main").spans("main")


class Reaches(unittest.TestCase):
    NAMES = {"A": DATA, "B": DATA + 8, "C": DATA + 16}

    def test_field_in_the_next_name(self):
        code = [(lui(2), "A", 0), (i_type(ADDIU, 2, 2), "A", 0), i_type(LW, 2, 3, 12)]
        self.assertEqual(spans(code, **self.NAMES), [(DATA, DATA + 8)])

    def test_field_of_its_own_joins_nothing(self):
        code = [(lui(2), "A", 0), (i_type(ADDIU, 2, 2), "A", 0), i_type(LW, 2, 3, 4)]
        self.assertEqual(spans(code, **self.NAMES), [])

    def test_backwards_from_the_last_record(self):
        code = [(lui(2), "C", 0), (i_type(ADDIU, 2, 2), "C", 0), i_type(LW, 2, 3, -4)]
        self.assertEqual(spans(code, **self.NAMES), [(DATA + 8, DATA + 16)])

    def test_counted_loop(self):
        code = [
            (lui(2), "A", 0),
            (i_type(ADDIU, 2, 2), "A", 0),
            i_type(ADDIU, 0, 4, 0),
            i_type(SW, 2, 0, 0),
            i_type(ADDIU, 4, 4, 1),
            i_type(SLTI, 4, 3, 5),
            i_type(BNE, 3, 0, -4),
            i_type(ADDIU, 2, 2, 4),
        ]
        self.assertEqual(spans(code, **self.NAMES), [(DATA, DATA + 16)])

    def test_reads_on_after_a_jump(self):
        """The smoke of ST03's ship: the address of the last row is made at a jump to shared code."""
        jump = 2 << 26 | (CODE + 4 * 6 & 0xFFFFFFF) >> 2
        code = [
            (lui(2), "A", 0),
            (i_type(ADDIU, 2, 2), "A", 0),
            jump,
            i_type(ADDIU, 2, 4, 8),
            (lui(4), "C", 0),
            (i_type(ADDIU, 4, 4), "C", 0),
            i_type(LW, 4, 3, 4),
        ]
        self.assertIn((DATA, DATA + 8), spans(code, **self.NAMES))

    def test_columns_of_a_table_with_wide_rows(self):
        def read(by):
            return [sll(4, 4, by), (lui(1), "A", 0), add(1, 1, 4), (i_type(LW, 1, 3), "A", 0)]

        self.assertEqual(spans(read(2), **self.NAMES), [])
        self.assertEqual(spans(read(4), **self.NAMES), [(DATA, DATA + 8)])


class Groups(unittest.TestCase):
    def groups(self, distance):
        names = {"A": DATA, "B": DATA + 8, "Table": DATA + 0x80}
        code = [(lui(1), "Table", distance), add(1, 1, 4), (i_type(LW, 1, 3), "Table", distance)]
        n = shift.Neighbours.__new__(shift.Neighbours)
        p = Fake(code, **names)
        n.programs, n.inside, n.by_hand = {shift.MAIN: p}, {}, {}
        n.values, n.used = {shift.MAIN: p.values}, {shift.MAIN: set(names.values())}
        n.reach, n.uses = reach.Reach(n.programs, n.values, shift.MAIN), {}
        return n.groups(shift.MAIN)

    def test_table_numbered_from_a_higher_number_is_free(self):
        self.assertEqual(self.groups(-0x200), [])

    def test_a_name_where_such_a_table_would_begin_is_not_used(self):
        names = {"A": DATA, "D_middle": DATA + 8, "Table": DATA + 0x208 - 0x100}
        code = [(lui(1), "Table", -0x100), add(1, 1, 4), (i_type(LW, 1, 3), "Table", -0x100), (lui(2), "A", 0)]
        p = Fake(code, **names)
        n = shift.Neighbours.__new__(shift.Neighbours)
        with mock.patch.object(shift, "values", lambda q: q.values):
            n.__init__({shift.MAIN: p}, ([], {}, {}), {})
        self.assertNotIn(DATA + 8, n.used[shift.MAIN])
        self.assertEqual(n.groups(shift.MAIN), [[DATA, DATA + 8]])

    def test_a_name_used_by_another_stage_only_is_joined(self):
        names = {"List": DATA, "Middle": DATA + 8}
        one = Fake([(lui(2), "List", 0), (i_type(ADDIU, 2, 2), "List", 0)], **names)
        two = Fake([(lui(2), "Other", 0), (i_type(ADDIU, 2, 2), "Other", 0)], Other=DATA + 8)
        main = Fake([], Main=DATA)
        with mock.patch.object(shift, "values", lambda p: p.values):
            n = shift.Neighbours({shift.MAIN: main, "ST00": one, "ST09": two}, ([], {}, set()), {})
        self.assertIn((DATA, DATA + 8), n.spans("ST00"))
        self.assertNotIn(DATA + 8, n.used["ST00"])

    def test_place_just_before_a_name_is_joined(self):
        self.assertEqual(self.groups(-2), [[DATA + 8, DATA + 0x80]])

    def joined(self, code, pointers=(), library=False, **names):
        """The groups when the code uses the names and the words at `pointers` point to other data."""
        p = Fake(code, **names)
        for at in pointers:
            p.relocations[at].append((shift.R_32, "Text", False, names["Text"]))
            p.values[at] = names["Text"]
        if library:
            p.pieces = {("build/asm/rock_neo/psxsdk/code.s.o", ".text", 0): CODE}
        with mock.patch.object(shift, "values", lambda q: q.values):
            return shift.Neighbours({shift.MAIN: p}, ([], {}, {}), {}).groups(shift.MAIN)

    def read(self, name):
        return [(lui(2), name, 0), (i_type(LW, 2, 3), name, 0)]

    def table(self, name):
        return [(lui(1), name, 0), add(1, 1, 4), (i_type(LW, 1, 3), name, 0)]

    def test_an_entry_of_a_table_with_its_own_name(self):
        """The wall lights of ST00: a table, and its second entry read by name."""
        code = [*self.table("Table"), *self.read("Entry")]
        self.assertEqual(self.joined(code, Table=DATA, Entry=DATA + 4), [[DATA, DATA + 4]])

    def test_an_entry_of_a_table_found_through_a_pointer(self):
        """The songs of ST03: a list of pointers leads to the table, its seventh entry has a name."""
        code = self.read("Entry")
        names = {"Text": DATA, "Entry": DATA + 12}
        self.assertEqual(self.joined(code, (DATA + 0x40,), **names), [[DATA, DATA + 12]])

    def test_two_single_values_are_free(self):
        self.assertEqual(self.joined([*self.read("A"), *self.read("B")], A=DATA, B=DATA + 4), [])

    def test_two_tables_of_numbers_are_free(self):
        self.assertEqual(self.joined([*self.table("A"), *self.table("B")], A=DATA, B=DATA + 8), [])

    def test_one_table_of_texts_with_two_names(self):
        """The menu texts: entries of one long table are called by number, whatever their name."""
        code = [*self.table("A"), *self.table("B"), *self.read("Text")]
        names = {"A": DATA, "B": DATA + 4, "Text": DATA + 8}
        self.assertEqual(self.joined(code, (DATA, DATA + 4), **names), [[DATA, DATA + 4]])

    def test_a_list_counted_from_one(self):
        """The item list of the menu: written by one name, read by another one byte before it."""
        code = [*self.table("From_1"), *self.table("List")]
        self.assertEqual(self.joined(code, From_1=DATA + 7, List=DATA + 8), [[DATA + 7, DATA + 8]])

    def test_the_library_stays_together(self):
        code = [*self.read("A"), *self.read("B")]
        self.assertEqual(self.joined(code, library=True, A=DATA, B=DATA + 8), [[DATA, DATA + 8]])


class Files(unittest.TestCase):
    def setUp(self):
        t = tempfile.TemporaryDirectory()
        self.addCleanup(t.cleanup)
        self.t = Path(t.name)

    def test_the_lists_in_the_repository_can_be_read(self):
        root = Path(__file__).resolve().parents[2]
        self.assertTrue(shift.read_lookalikes(root / shift.LOOKALIKES))
        self.assertTrue(shift.read_together(root / shift.TOGETHER))
        self.assertTrue(addresses.read_names(root / addresses.NAMES))

    def test_a_bad_line_is_refused(self):
        path = self.t / "together.txt"
        path.write_text("rock_neo OnlyOne\n")
        with self.assertRaisesRegex(ValueError, "line 1"):
            shift.read_together(path)



class Setup(unittest.TestCase):
    def test_the_command_starts_before_the_packages_are_installed(self):
        """./mml setup installs them, so it has to start without them."""
        cli = Path(__file__).resolve().with_name("cli.py")
        # -S leaves out installed packages.
        done = subprocess.run([sys.executable, "-S", "-B", str(cli), "--help"], capture_output=True, text=True)
        self.assertEqual(done.returncode, 0, done.stderr)


if __name__ == "__main__":
    unittest.main()

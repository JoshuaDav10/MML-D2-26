import bisect
import unittest

import kinds

# ST09 0x80113A00, "D_8011E2BC[work[8]](work);": the one-line routine most kinds enter through.
DISPATCH = [0x27BDFFE8, 0xAFBF0010, 0x90820008, 0x00000000, 0x00021080, 0x3C018012, 0x00220821,
            0x8C22E2BC, 0x00000000, 0x0040F809, 0x00000000, 0x8FBF0010, 0x27BD0018, 0x03E00008, 0x00000000]
JR_RA, NOP = 0x03E00008, 0


def jal(address):
    return 0x0C000000 | (address >> 2 & 0x3FFFFFF)


class Scan(unittest.TestCase):
    def test_a_call_through_a_table_by_byte_8_of_the_record(self):
        found = kinds.scan(DISPATCH, 0x80113A00)
        self.assertEqual(found["dispatch"], {(0x8011E2BC, 8)})
        self.assertEqual(found["calls"], set())
        self.assertFalse(found["to_one"])

    def test_storing_1_into_byte_8_is_seen(self):
        # addiu v0,zero,1 / sb v0,8(a0) / jr ra / nop
        self.assertTrue(kinds.scan([0x24020001, 0xA0820008, JR_RA, NOP], 0x80101000)["to_one"])
        # the same with 2
        self.assertFalse(kinds.scan([0x24020002, 0xA0820008, JR_RA, NOP], 0x80101000)["to_one"])
        # lbu v0,8(a0) / addiu v0,v0,1 / sb v0,8(a0): adding 1 to the mode counts too
        self.assertTrue(kinds.scan([0x90820008, 0x24420001, 0xA0820008, JR_RA, NOP], 0x80101000)["to_one"])

    def test_a_call_a_branch_can_jump_over_is_not_made_on_every_path(self):
        # jal A / nop / beq v0,zero,+3 / nop / jal B / nop / jr ra / nop
        words = [jal(0x80031618), NOP, 0x10400003, NOP, jal(0x8003161C), NOP, JR_RA, NOP]
        found = kinds.scan(words, 0x80101000)
        self.assertEqual(found["calls"], {0x80031618, 0x8003161C})
        self.assertEqual(found["always"], {0x80031618})

    def test_a_call_after_the_return_is_not_made_on_every_path(self):
        words = [jal(0x80031618), NOP, JR_RA, NOP, jal(0x8003161C), NOP, JR_RA, NOP]
        self.assertEqual(kinds.scan(words, 0x80101000)["always"], {0x80031618})


def program(words, base=0x80100000, functions=()):
    import struct

    p = object.__new__(kinds.Program)
    p.base, p.data = base, struct.pack(f"<{len(words)}I", *words)
    p.end = base + len(p.data)
    p.functions = {f: f"func_{f:08X}" for f in functions}
    p.starts = sorted(p.functions)
    p.scans = {}
    return p


class Table(unittest.TestCase):
    def setUp(self):
        # two functions' worth of filler, then a table of three routines, a zero, and other data
        self.p = program([NOP, NOP, 0x80100000, 0x80100004, 0x80031618, 0, 0x20A020A0, 0x80100000],
                         functions=(0x80100000, 0x80100004))

    def test_it_ends_at_the_first_word_that_is_not_code(self):
        self.assertEqual(self.p.table(0x80100008, []), [0x80100000, 0x80100004, 0x80031618])

    def test_it_ends_where_the_next_table_begins(self):
        self.assertEqual(self.p.table(0x80100008, [0x80100008, 0x80100010]), [0x80100000, 0x80100004])

    def test_an_empty_entry_inside_is_kept_and_one_at_the_end_is_not(self):
        p = program([0x80100018, 0, 0x80100018, 0, 0, 0x12345678, NOP], functions=(0x80100018,))
        self.assertEqual(p.table(0x80100000, []), [0x80100018, 0, 0x80100018])

    def test_a_function_is_scanned_up_to_the_next_one(self):
        p = program([0x24020001, 0xA0820008, JR_RA, NOP, JR_RA, NOP], functions=(0x80100000, 0x80100010))
        self.assertTrue(p.scan(0x80100000)["to_one"])
        self.assertFalse(p.scan(0x80100010)["to_one"])

    def test_frees_follows_calls_made_on_every_path(self):
        free = 0x8002B5DC
        direct = [jal(free), NOP, JR_RA, NOP]
        through = [jal(0x80100000), NOP, JR_RA, NOP]
        maybe = [0x10400003, NOP, jal(free), NOP, JR_RA, NOP]
        p = program(direct + through + maybe, functions=(0x80100000, 0x80100010, 0x80100020))
        self.assertTrue(kinds.frees(p, 0x80100000, free))
        self.assertTrue(kinds.frees(p, 0x80100010, free))
        self.assertFalse(kinds.frees(p, 0x80100020, free))


class Rows(unittest.TestCase):
    def test_an_entry_is_named_after_the_lowest_routine_of_each_kind_it_serves(self):
        rows = [dict(archive="ST09", entry=0x80101000, pool="actor", kind=5, routine=2),
                dict(archive="ST09", entry=0x80101000, pool="actor", kind=5, routine=0),
                dict(archive="ST09", entry=0x80101000, pool="actor", kind=3, routine=1),
                dict(archive="ST09", entry=0x80102000, pool="shot", kind=9, routine=None)]
        self.assertEqual(kinds.serves(rows), {("ST09", 0x80101000, "actor"): [(3, 1), (5, 0)],
                                              ("ST09", 0x80102000, "shot"): [(9, 0)]})

    def test_the_scenes_a_program_starts_by_a_plain_number(self):
        c = "Sce_event_start(0x1C); Sce_event_start(7); Sce_event_start(n); (Sce_event_start)( 12 );"
        self.assertEqual(kinds.started(c), {0x1C, 7, 12})

    def test_a_disc_file_is_split_into_its_blocks(self):
        import tempfile
        from pathlib import Path

        head = bytearray(0x800)
        head[0:16] = (1).to_bytes(4, "little") + (8).to_bytes(4, "little") + bytes(4) + (0x80100000).to_bytes(4, "little")
        name = b"..\\BIN\\ST09.x"
        head[64:64 + len(name)] = name
        with tempfile.TemporaryDirectory() as d:
            path = Path(d) / "ST09.BIN"
            path.write_bytes(bytes(head) + b"ABCDEFGH" + bytes(0x7F8))
            (kind, load, name, data), = kinds.blocks(path)
        self.assertEqual((kind, load, data), (1, 0x80100000, b"ABCDEFGH"))


def found(archive, address, new, old=None, sort="entry"):
    return dict(archive=archive, address=address, old=old or f"func_{address:08X}", new=new, what="", sure="yes", sort=sort)


class Check(unittest.TestCase):
    def check(self, rows, taken=None, present=None):
        present = present or {"ST09": {r["old"] for r in rows}, "ST0A": {r["old"] for r in rows}}
        return kinds.check(rows, [], taken or {}, present)

    def test_a_place_two_tables_name_differently_goes_to_a_reader(self):
        good, problems = self.check([found("ST09", 0x80101000, "Actor03_main"), found("ST09", 0x80101000, "Shot09_main"),
                                     found("ST09", 0x80102000, "Actor04_main")])
        self.assertEqual([r["new"] for r in good], ["Actor04_main"])
        self.assertIn("would get two names: Actor03_main Shot09_main", problems[0][2])

    def test_one_name_for_two_places_of_a_program_goes_to_a_reader(self):
        good, problems = self.check([found("ST09", 0x80101000, "Actor03_main"), found("ST09", 0x80102000, "Actor03_main")])
        self.assertEqual(good, [])
        self.assertEqual(len(problems), 2)

    def test_the_same_name_in_two_programs_is_fine(self):
        good, problems = self.check([found("ST09", 0x80101000, "Actor03_main"), found("ST0A", 0x80105000, "Actor03_main")])
        self.assertEqual((len(good), problems), (2, []))

    def test_a_name_the_project_uses_already_is_refused_whatever_its_case(self):
        good, problems = self.check([found("ST09", 0x80101000, "Actor03_main")], taken={"actor03_main": {"ACTOR03_MAIN"}})
        self.assertEqual(good, [])
        self.assertIn("exists already as ACTOR03_MAIN", problems[0][2])

    def test_what_has_a_name_already_is_neither_proposed_nor_a_problem(self):
        good, problems = self.check([found("ST09", 0x80101000, "Actor03_act2", old="Actor03_act_walk")])
        self.assertEqual((good, problems), ([], []))

    def test_a_spelling_the_c_does_not_have_goes_to_a_reader(self):
        good, problems = self.check([found("ST09", 0x80101000, "Stage_actor_tbl", old="D_80101000")],
                                    present={"ST09": {"func_80101000"}})
        self.assertEqual(good, [])
        self.assertIn("not in this archive's C", problems[0][2])


if __name__ == "__main__":
    unittest.main()

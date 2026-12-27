import unittest

import copies

READ = '''/* Machine translation of func_80101000. */
void func_80101000(u8 *arg0) {
    typedef struct { s16 x; } Vec_80101000;
    if (D_8010BE8C != 0) {
        func_80102000(arg0);
    }
    Actor_free(arg0);
}'''

COPY = READ.replace("80101000", "80105000").replace("D_8010BE8C", "D_8010C000").replace(
    "func_80102000", "func_80106000")


def row(archive, name, source="src/A/a.c"):
    return {"archive": archive, "name": name, "source": source, "realm": "stage", "form": "C",
            "vram": name[-8:]}


class Skeleton(unittest.TestCase):
    def test_copies_at_other_addresses_have_one_skeleton(self):
        a, names_a = copies.skeleton("func_80101000", READ)
        b, names_b = copies.skeleton("func_80105000", COPY)
        self.assertEqual(a, b)
        self.assertEqual(names_a, ["func_80101000", "Vec_80101000", "D_8010BE8C", "func_80102000"])
        self.assertEqual(names_b[3], "func_80106000")

    def test_another_constant_is_another_function(self):
        a, _ = copies.skeleton("func_80101000", READ)
        b, _ = copies.skeleton("func_80101000", READ.replace("!= 0", "!= 1"))
        self.assertNotEqual(a, b)

    def test_a_name_the_program_gave_its_own_table_is_matched_by_rank(self):
        named = "void Shot09_main(u8 *w) { Shot09_mode_tbl[w[8]](w); }"
        a, names_a = copies.skeleton("Shot09_main", named, {"Shot09_main", "Shot09_mode_tbl", "Shot09_init"})
        b, _ = copies.skeleton("func_80105000", "void func_80105000(u8 *w) { D_8010C000[w[8]](w); }")
        self.assertEqual(a, b)
        self.assertEqual(names_a, ["Shot09_main", "Shot09_mode_tbl"])
        self.assertNotEqual(a, copies.skeleton("Shot09_main", named)[0])

    def test_a_name_of_the_main_program_is_compared_as_it_stands(self):
        a, names = copies.skeleton("func_80101000", "void func_80101000(void) { func_80031618(); D_800B51B0 = 0; }")
        b, _ = copies.skeleton("func_80105000", "void func_80105000(void) { func_8003161C(); D_800B51B0 = 0; }")
        self.assertNotEqual(a, b)
        self.assertEqual(names, ["func_80101000"])

    def test_own_names_are_read_from_the_programs_symbol_list(self):
        import tempfile
        from pathlib import Path
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            folder = root / "config/overlay/splat.us.ST09"
            folder.mkdir(parents=True)
            (folder / "syms.us.ovl0__progbin_r3_st09.bin.txt").write_text(
                "// a note\nShot09_main = 0x80113A00; // type:func\nShot09_mode_tbl = 0x8011E2BC;\n"
                "Player_work = 0x800B51B0;\n")
            (folder / "syms.us.ovl1__MAP_DATA_ST09_MAP.IDX.txt").write_text("Map_thing = 0x80150000;\n")
            of = copies.own_names(lambda path: (root / path).read_text(), root)
            self.assertEqual(of("ST09"), {"Shot09_main", "Shot09_mode_tbl"})
            self.assertEqual(of("ST0A"), frozenset())

    def test_a_function_that_has_a_name_is_still_its_own_first_name(self):
        text, names = copies.skeleton("St0c_event", "void St0c_event(void) { St0c_event(); func_80101000(); }")
        self.assertEqual(text, "void @0@(void) { @0@(); @1@(); }")
        self.assertEqual(names, ["St0c_event", "func_80101000"])


class Translate(unittest.TestCase):
    def names(self, name, text):
        return copies.skeleton(name, text[text.index("void"):])[1]

    def test_a_named_table_becomes_the_copys_own_table(self):
        local = {"Shot09_main", "Shot09_mode_tbl", "Shot09_init", "Stage_shot_tbl"}
        read = "/* Shot09_main runs Shot09_mode_tbl by the mode. */\nvoid Shot09_main(u8 *w) { Shot09_mode_tbl[w[8]](w); }"
        names = copies.skeleton("Shot09_main", read[read.index("void"):], local)[1]
        out, stray = copies.translate(read, names, ["func_80105000", "D_8010C000"], local, {"Stage_shot_tbl"})
        self.assertEqual(out, "/* func_80105000 runs D_8010C000 by the mode. */\n"
                              "void func_80105000(u8 *w) { D_8010C000[w[8]](w); }")
        self.assertEqual(stray, [])

    def test_a_name_of_the_readers_program_that_the_function_does_not_use(self):
        local = {"Shot09_main", "Shot09_init", "Stage_shot_tbl"}
        read = "/* Entry in Stage_shot_tbl. Shot09_init runs first. */\nvoid Shot09_main(u8 *w) { }"
        names = copies.skeleton("Shot09_main", read[read.index("void"):], local)[1]
        out, stray = copies.translate(read, names, ["func_80105000"], local, {"Stage_shot_tbl"})
        self.assertIn("Entry in Stage_shot_tbl.", out)
        self.assertEqual(stray, ["Shot09_init"])

    def test_the_readers_edit_reaches_a_copy_with_the_copys_addresses(self):
        new = READ.replace("/* Machine translation of func_80101000. */", "/* Frees the actor once D_8010BE8C is set. */").replace("arg0", "actor")
        out, stray = copies.translate(new, self.names("func_80101000", READ), self.names("func_80105000", COPY))
        self.assertEqual(stray, [])
        self.assertEqual(out, COPY.replace("/* Machine translation of func_80105000. */", "/* Frees the actor once D_8010C000 is set. */").replace("arg0", "actor"))

    def test_a_copy_whose_own_address_is_the_readers_callee_is_not_mixed_up(self):
        read = "void func_80101000(void) { func_80102000(); }"
        copy = "void func_80102000(void) { func_80103000(); }"
        out, _ = copies.translate(read, copies.skeleton("func_80101000", read)[1],
                                  copies.skeleton("func_80102000", copy)[1])
        self.assertEqual(out, copy)

    def test_a_local_type_the_reader_adds_gets_the_copys_address(self):
        new = READ.replace("    if (", "    typedef struct { u8 b; } Life_80101000;\n    if (")
        out, stray = copies.translate(new, self.names("func_80101000", READ), self.names("func_80105000", COPY))
        self.assertEqual(stray, [])
        self.assertIn("Life_80105000;", out)

    def test_a_stage_address_the_copy_has_no_counterpart_for_is_reported(self):
        new = READ.replace("Machine translation of func_80101000", "See func_80109999")
        out, stray = copies.translate(new, self.names("func_80101000", READ), self.names("func_80105000", COPY))
        self.assertEqual(stray, ["func_80109999"])

    def test_a_main_program_address_means_the_same_everywhere(self):
        new = READ.replace("Machine translation of func_80101000", "Like func_80031618")
        out, stray = copies.translate(new, self.names("func_80101000", READ), self.names("func_80105000", COPY))
        self.assertEqual(stray, [])
        self.assertIn("Like func_80031618", out)


class Units(unittest.TestCase):
    def test_the_comment_right_above_belongs_to_the_function(self):
        text = "s32 x;\n\n" + READ + "\n"
        begin, start, end = copies.units(text)["func_80101000"]
        self.assertEqual(text[begin:end], READ)
        self.assertTrue(text[start:].startswith("void func_80101000"))

    def test_a_comment_with_a_blank_line_under_it_stays(self):
        text = "/* The actors of this stage. */\n\nvoid func_80101000(void) {\n}\n"
        begin, start, _ = copies.units(text)["func_80101000"]
        self.assertEqual(begin, start)

    def test_line_comments_above_belong_to_the_function(self):
        text = "s32 x;\n// Frees it.\n// Twice.\nvoid func_80101000(void) {\n}\n"
        begin, _, end = copies.units(text)["func_80101000"]
        self.assertEqual(text[begin:end], "// Frees it.\n// Twice.\nvoid func_80101000(void) {\n}")

    def test_put_replaces_units_and_nothing_else(self):
        text = "s32 x;\n/* a */\nvoid func_80101000(void) {\n}\n\ns32 y;\nvoid func_80102000(void) {\n}\n"
        out = copies.put(text, [("func_80102000", "/* b */\nvoid func_80102000(void) {\n    y = 1;\n}"),
                                ("func_80101000", "void func_80101000(void) {\n}")])
        self.assertEqual(out, "s32 x;\nvoid func_80101000(void) {\n}\n\ns32 y;\n/* b */\nvoid func_80102000(void) {\n    y = 1;\n}\n")

    def test_settle_keeps_the_edits_that_do_not_change_the_bytes(self):
        text = "".join(f"void func_8010{i}000(void) {{\n}}\n" for i in range(1, 6))
        edits = [(f"func_8010{i}000", f"/* {i} */\nvoid func_8010{i}000(void) {{\n}}") for i in range(1, 6)]
        kept = copies.settle(text, edits, lambda new: "changed" if "/* 4 */" in new else None)
        self.assertEqual([n for n, _ in kept], ["func_80101000", "func_80102000", "func_80103000", "func_80105000"])


class Carry(unittest.TestCase):
    def setUp(self):
        self.a, self.b, self.c = row("ST01", "func_80101000"), row("ST02", "func_80105000", "src/B/b.c"), row("ST03", "func_80105000", "src/C/c.c")
        self.before = {id(self.a): READ, id(self.b): COPY, id(self.c): COPY}
        texts = {"src/A/a.c": READ, "src/B/b.c": COPY, "src/C/c.c": COPY}
        self.found = copies.groups([self.c, self.a, self.b], lambda source: texts[source])

    def test_three_copies_are_one_group_read_in_the_first_archive(self):
        self.assertEqual(len(self.found), 1)
        self.assertEqual(self.found[0][0][0]["archive"], "ST01")

    def test_an_edit_goes_to_the_copies_that_were_not_touched(self):
        now = dict(self.before)
        now[id(self.a)] = READ.replace("arg0", "actor")
        plans, twice, stray, sources = copies.carry_plan(
            self.found, lambda r: self.before[id(r)], lambda r: now[id(r)])
        self.assertEqual((twice, stray, sources), ([], [], 1))
        self.assertEqual(plans["src/B/b.c"], [("func_80105000", COPY.replace("arg0", "actor"))])
        self.assertEqual(plans["src/C/c.c"], [("func_80105000", COPY.replace("arg0", "actor"))])

    def test_the_same_edit_in_two_copies_is_not_a_conflict(self):
        now = dict(self.before)
        now[id(self.a)] = READ.replace("arg0", "actor")
        now[id(self.b)] = COPY.replace("arg0", "actor")
        plans, twice, _, _ = copies.carry_plan(self.found, lambda r: self.before[id(r)], lambda r: now[id(r)])
        self.assertEqual(twice, [])
        self.assertEqual(list(plans), ["src/C/c.c"])

    def test_two_different_edits_are_left_for_a_person(self):
        now = dict(self.before)
        now[id(self.a)] = READ.replace("arg0", "actor")
        now[id(self.b)] = COPY.replace("arg0", "enemy")
        plans, twice, _, _ = copies.carry_plan(self.found, lambda r: self.before[id(r)], lambda r: now[id(r)])
        self.assertEqual(dict(plans), {})
        self.assertEqual(twice, ["ST01 func_80101000, ST02 func_80105000"])


if __name__ == "__main__":
    unittest.main()

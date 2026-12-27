import tempfile
import unittest
from pathlib import Path

import names


def row(archive, old, new, what="Takes a free effect slot", sure="yes", where="a.csv:2"):
    return dict(archive=archive, old=old, new=new, what=what, sure=sure, where=where)


class Register(unittest.TestCase):
    def test_a_good_row_passes(self):
        self.assertEqual(names.validate([row("rock_neo", "func_80031618", "Effect_alloc")], {}), [])

    def test_two_rows_that_disagree_are_refused(self):
        rows = [
            row("rock_neo", "func_80031618", "Effect_alloc"),
            row("rock_neo", "func_80031618", "Effect_new", where="b.csv:2"),
        ]
        problems = names.validate(rows, {})
        self.assertTrue(any("Effect_new" in p and "a.csv:2" in p for p in problems))

    def test_one_name_for_two_things_is_refused(self):
        rows = [
            row("rock_neo", "func_80031618", "Effect_alloc"),
            row("rock_neo", "func_80031700", "Effect_alloc", where="b.csv:2"),
        ]
        self.assertTrue(any("is given to" in p for p in names.validate(rows, {})))

    def test_a_taken_name_is_refused_also_from_the_main_program(self):
        taken = {"rock_neo": {"Sound_call2"}, "ST14": set()}
        self.assertTrue(names.validate([row("ST14", "func_8010D984", "Sound_call2")], taken))
        self.assertEqual(names.validate([row("ST14", "func_8010D984", "Spark_start")], taken), [])

    def test_bad_names_and_missing_words_are_refused(self):
        for bad in ("3shots", "while", "has space", "func_80031618", "D_800C356C"):
            self.assertTrue(names.validate([row("rock_neo", "func_80031618", bad)], {}), bad)
        self.assertTrue(names.validate([row("rock_neo", "func_80031618", "Effect_alloc", what="x")], {}))
        self.assertTrue(names.validate([row("rock_neo", "func_80031618", "Effect_alloc", sure="")], {}))

    def test_the_header_is_fixed(self):
        with tempfile.TemporaryDirectory() as d:
            Path(d, "lane.csv").write_text("archive,old,new\nrock_neo,a,b\n")
            with self.assertRaises(ValueError):
                names.load(Path(d))
            Path(d, "lane.csv").write_text(
                "archive,old,new,what,sure\nrock_neo,func_80031618,Effect_alloc,Takes a slot,yes\n"
            )
            rows = names.load(Path(d))
            self.assertEqual(rows[0]["where"], "lane.csv:2")


class Apply(unittest.TestCase):
    def test_whole_names_only_and_a_swap_in_one_pass(self):
        text = "func_80031618(); func_800316180(); xfunc_80031618(); a = b;"
        self.assertEqual(
            names.replace(text, {"func_80031618": "Effect_alloc", "a": "b", "b": "a"}),
            "Effect_alloc(); func_800316180(); xfunc_80031618(); b = a;",
        )

    def test_symbol_list_replaces_a_listed_name_and_adds_an_unlisted_one(self):
        text = "Sound_call2 = 0x8001A050;\nfunc_80031618 = 0x80031618; // type:func\n"
        out = names.syms(
            text,
            {"func_80031618": "Effect_alloc", "func_80031700": "Effect_free", "D_800C356C": "Effect_count"},
            {"func_80031618": 0x80031618, "func_80031700": 0x80031700, "D_800C356C": 0x800C356C},
            {"func_80031618", "func_80031700"},
        )
        self.assertIn("Effect_alloc = 0x80031618; // type:func\n", out)
        self.assertNotIn("func_80031618", out)
        self.assertIn("Effect_free = 0x80031700; // type:func\n", out)
        self.assertIn("Effect_count = 0x800C356C;\n", out)

    def test_a_name_with_no_known_address_is_refused(self):
        with self.assertRaises(ValueError):
            names.syms("", {"Old_name": "New_name"}, {"Old_name": None}, set())

    def test_address_from_the_list_or_from_the_name(self):
        self.assertEqual(names.address("Sub_screen_shift_check", {"Sub_screen_shift_check": 0x80060EC0}), 0x80060EC0)
        self.assertEqual(names.address("D_800C356C", {}), 0x800C356C)
        self.assertIsNone(names.address("Game_work", {}))

    def test_a_stage_name_goes_to_its_copies_unless_the_register_names_them(self):
        audit = [
            dict(realm="stage", archive="ST0C", name="func_80100168", sha256="aa"),
            dict(realm="stage", archive="ST0CB", name="func_80100168", sha256="aa"),
            dict(realm="stage", archive="ST0CC", name="func_80100170", sha256="aa"),
            dict(realm="stage", archive="ST18", name="func_80100168", sha256="bb"),
        ]
        rows = [row("ST0C", "func_80100168", "Door_open"), row("ST0CC", "func_80100170", "Door_open_c")]
        out = names.with_copies(rows, audit)
        got = {(r["archive"], r["old"]): r["new"] for r in out}
        self.assertEqual(
            got,
            {
                ("ST0C", "func_80100168"): "Door_open",
                ("ST0CB", "func_80100168"): "Door_open",
                ("ST0CC", "func_80100170"): "Door_open_c",
            },
        )

    def test_a_later_row_corrects_a_name_that_was_already_applied(self):
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            (root / "src/rock_neo").mkdir(parents=True)
            source = root / "src/rock_neo/a.c"
            source.write_text("void Cam_eye_set(void) {}\nvoid f(void) { Cam_eye_set(); }\n")
            listing = root / "syms.txt"
            listing.write_text("Cam_eye_set = 0x8001E7E4; // type:func\n")
            rows = [
                row("rock_neo", "func_8001E7E4", "Cam_eye_set"),
                row("rock_neo", "Cam_eye_set", "Cam_look_at_set", where="a.csv:3"),
            ]
            kept, names.MAIN_SYMS = names.MAIN_SYMS, listing
            try:
                out, done, todo = names.plan(rows, [], root)
                self.assertEqual(dict(todo), {"rock_neo": {"Cam_eye_set": "Cam_look_at_set"}})
                self.assertEqual(done, [rows[0]])
                for path, text in out.items():
                    path.write_text(text)
                self.assertIn("Cam_look_at_set();", source.read_text())
                self.assertEqual(listing.read_text(), "Cam_look_at_set = 0x8001E7E4; // type:func\n")
                out, done, todo = names.plan(rows, [], root)
                self.assertEqual((out, [m for m in todo.values() if m], done), ({}, [], rows))
            finally:
                names.MAIN_SYMS = kept

    def two_stages(self, code, rows):
        """plan over two stage programs, given as {archive: C text}."""
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            (root / "src/rock_neo").mkdir(parents=True)
            (root / "src/rock_neo/a.c").write_text("s32 Main_word;\n")
            for archive, text in code.items():
                (root / "src" / archive).mkdir()
                (root / "src" / archive / "b.c").write_text(text)
            empty = root / "list.txt"
            empty.write_text("")
            kept = names.MAIN_SYMS, names.program_syms
            names.MAIN_SYMS, names.program_syms = empty, lambda archive: empty
            try:
                return names.plan(rows, [], root)
            finally:
                names.MAIN_SYMS, names.program_syms = kept

    def test_a_name_another_stage_program_has_is_free_but_a_main_name_is_not(self):
        code = {"ST00": "void func_80100000(void) {}\n", "ST09": "void Actor03_act_walk(void) {}\n"}
        out, done, todo = self.two_stages(code, [row("ST00", "func_80100000", "Actor03_act_walk")])
        self.assertEqual(todo["ST00"], {"func_80100000": "Actor03_act_walk"})
        with self.assertRaisesRegex(ValueError, "Main_word is already a name in rock_neo"):
            self.two_stages(code, [row("ST00", "func_80100000", "Main_word")])

    def test_a_first_row_is_history_when_a_correction_elsewhere_moved_its_name_on(self):
        code = {"ST0E": "void Shot13_act_walk(void) {}\n", "ST09": "void Shot13_act_walk(void) {}\n"}
        rows = [row("ST0E", "func_801065F0", "Shot13_act0"),
                row("ST09", "Shot13_act0", "Shot13_act_walk", where="a.csv:3")]
        out, done, todo = self.two_stages(code, rows)
        self.assertEqual((out, done), ({}, rows))

    def test_a_stage_file_gets_the_main_names_and_its_own_in_one_apply(self):
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            (root / "src/rock_neo").mkdir(parents=True)
            (root / "src/ST0C").mkdir()
            (root / "src/rock_neo/a.c").write_text("s32 D_800B51C4;\n")
            stage = root / "src/ST0C/b.c"
            stage.write_text("extern s32 D_800B51C4;\ns32 D_801129A0;\ns32 f(void) { return D_800B51C4 + D_801129A0; }\n")
            main_list, stage_list = root / "main.txt", root / "stage.txt"
            main_list.write_text("")
            stage_list.write_text("")
            rows = [
                row("rock_neo", "D_800B51C4", "Player_pos"),
                row("ST0C", "D_801129A0", "St0c_event_shot", where="a.csv:3"),
            ]
            kept = names.MAIN_SYMS, names.program_syms
            names.MAIN_SYMS, names.program_syms = main_list, lambda archive: stage_list
            try:
                out, done, todo = names.plan(rows, [], root)
            finally:
                names.MAIN_SYMS, names.program_syms = kept
            self.assertEqual(
                out[stage],
                "extern s32 Player_pos;\ns32 St0c_event_shot;\n"
                "s32 f(void) { return Player_pos + St0c_event_shot; }\n",
            )

    def header_case(self, rows):
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            for folder in ("src/rock_neo", "src/SUPPORT", "src/SUPPORT2", "include"):
                (root / folder).mkdir(parents=True)
            (root / "src/rock_neo/a.c").write_text("s32 x;\n")
            for archive in ("SUPPORT", "SUPPORT2"):
                (root / "src" / archive / "b.c").write_text(
                    '#include "menu.h"\nextern u8 D_801DC208;\ns32 f(void) { return MENU.step; }\n')
            header = root / "include/menu.h"
            header.write_text("#define MENU (*(Menu *)&D_801DC208)\n")
            empty = root / "list.txt"
            empty.write_text("")
            kept = names.MAIN_SYMS, names.program_syms
            names.MAIN_SYMS, names.program_syms = empty, lambda archive: empty
            try:
                out, done, todo = names.plan(rows, [], root)
            finally:
                names.MAIN_SYMS, names.program_syms = kept
            return out[header]

    def test_a_header_gets_a_program_name_when_every_program_including_it_agrees(self):
        text = self.header_case([
            row("SUPPORT", "D_801DC208", "Support_menu_work"),
            row("SUPPORT2", "D_801DC208", "Support_menu_work", where="a.csv:3"),
        ])
        self.assertEqual(text, "#define MENU (*(Menu *)&Support_menu_work)\n")

    def test_a_header_shared_with_a_program_that_has_no_such_row_is_refused(self):
        with self.assertRaisesRegex(ValueError, "SUPPORT2 also includes this header"):
            self.header_case([row("SUPPORT", "D_801DC208", "Support_menu_work")])

    def test_the_same_c_at_another_address_gets_the_name_where_an_archive_holds_it_once(self):
        def stage(archive, name, sha):
            return {"realm": "stage", "archive": archive, "name": name, "sha256": sha}

        audit = [stage("ARM01R", "func_800D8804", "a"), stage("ARM10R", "func_800D8848", "b"),
                 stage("ARM09R", "func_800D8848", "c"), stage("ARM09R", "func_800D8A5C", "d")]
        groups = [[(r, []) for r in audit]]
        out = names.with_copies([row("ARM01R", "func_800D8804", "Arm_shot_run")], audit, groups)
        self.assertEqual([(r["archive"], r["old"], r["new"]) for r in out], [
            ("ARM01R", "func_800D8804", "Arm_shot_run"),
            ("ARM10R", "func_800D8848", "Arm_shot_run"),
        ])
        self.assertEqual(out[1]["where"], "a.csv:2 (copy)")

    def test_a_c_that_rows_name_two_ways_is_not_named_in_a_copy(self):
        def stage(archive, name, sha):
            return {"realm": "stage", "archive": archive, "name": name, "sha256": sha}

        audit = [stage("ST00", "func_80101000", "a"), stage("ST01", "func_80102000", "b"),
                 stage("ST02", "func_80103000", "c")]
        groups = [[(r, []) for r in audit]]
        one = names.with_copies([row("ST00", "func_80101000", "Shot09_main")], audit, groups)
        self.assertEqual(len(one), 3)
        two = names.with_copies([row("ST00", "func_80101000", "Shot09_main"),
                                 row("ST01", "func_80102000", "Effect03_main")], audit, groups)
        self.assertEqual([(r["archive"], r["new"]) for r in two],
                         [("ST00", "Shot09_main"), ("ST01", "Effect03_main")])

    def test_a_datum_at_a_place_that_rows_name_two_ways_is_not_named_in_a_copy(self):
        def stage(archive, name):
            return {"realm": "stage", "archive": archive, "name": name, "sha256": archive + name}

        a, b, c = stage("ST00", "func_80101000"), stage("ST01", "func_80102000"), stage("ST02", "func_80103000")
        groups = [[(a, ["func_80101000", "D_80110000"]), (b, ["func_80102000", "D_80120000"]),
                   (c, ["func_80103000", "D_80130000"])]]
        one = names.with_copies([row("ST00", "D_80110000", "Shot09_mode_tbl")], [a, b, c], groups)
        self.assertEqual({(r["archive"], r["old"]) for r in one},
                         {("ST00", "D_80110000"), ("ST01", "D_80120000"), ("ST02", "D_80130000")})
        two = names.with_copies([row("ST00", "D_80110000", "Shot09_mode_tbl"),
                                 row("ST01", "D_80120000", "Effect03_mode_tbl")], [a, b, c], groups)
        self.assertEqual(len(two), 2)

    def test_a_copy_is_not_given_a_name_its_archive_has_for_something_else(self):
        def stage(archive, name, sha):
            return {"realm": "stage", "archive": archive, "name": name, "sha256": sha}

        # ST05 has its own kind 1 and, at another address, a copy of what is kind 1 in ST00.
        audit = [stage("ST00", "func_80101000", "a"), stage("ST05", "func_801116F0", "b"),
                 stage("ST05", "func_801204C4", "c"), stage("ST06", "func_80103000", "d")]
        groups = [[(audit[0], []), (audit[2], []), (audit[3], [])], [(audit[1], [])]]
        out = names.with_copies([row("ST00", "func_80101000", "Shot01_main"),
                                 row("ST05", "func_801116F0", "Shot01_main")], audit, groups)
        self.assertEqual([(r["archive"], r["old"]) for r in out],
                         [("ST00", "func_80101000"), ("ST05", "func_801116F0"), ("ST06", "func_80103000")])

    def test_a_name_a_table_proves_in_one_place_never_goes_to_a_copy(self):
        def stage(archive, name, sha):
            return {"realm": "stage", "archive": archive, "name": name, "sha256": sha, "vram": name[-8:]}

        a, b = stage("ST07", "func_80102760", "a"), stage("ST0B", "func_8010E854", "b")
        groups = [[(a, ["func_80102760", "D_80110000"]), (b, ["func_8010E854", "D_80120000"])]]
        read = names.with_copies([row("ST07", "func_80102760", "Actor00_act0", where="lane.csv:2"),
                                  row("ST07", "D_80110000", "Actor00_tbl", where="lane.csv:3")], [a, b], groups)
        self.assertEqual(len(read), 4)
        placed = names.with_copies([row("ST07", "func_80102760", "Actor00_act0", where="tables.csv:2"),
                                    row("ST07", "D_80110000", "Actor00_tbl", where="tables.csv:3")], [a, b], groups)
        self.assertEqual(len(placed), 2)

    def test_a_correction_reaches_every_copy_that_has_the_name(self):
        def stage(archive, name, sha):
            return {"realm": "stage", "archive": archive, "name": name, "sha256": sha, "vram": sha}

        a, b = stage("ST09", "Actor03_act2", "a"), stage("ST14", "Actor03_act2", "b")
        c, d = stage("ST0B", "Actor32_act4", "c"), stage("ST15", "func_80101A6C", "d")
        groups = [[(a, ["Actor03_act2", "Actor03_tbl"]), (b, ["Actor03_act2", "Actor03_tbl"]),
                   (c, ["Actor32_act4", "Actor32_tbl"]), (d, ["func_80101A6C", "D_80102EAC"])]]
        out = names.with_copies([row("ST09", "Actor03_act2", "Actor03_act_walk", where="tables.csv:9"),
                                 row("ST09", "Actor03_tbl", "Actor03_walk_tbl")], [a, b, c, d], groups)
        self.assertEqual({(r["archive"], r["old"], r["new"]) for r in out[2:]}, {
            ("ST14", "Actor03_tbl", "Actor03_walk_tbl"), ("ST14", "Actor03_act2", "Actor03_act_walk")})

    def test_the_same_program_built_twice_follows_even_where_the_c_does_several_jobs(self):
        def stage(archive, name, sha):
            return {"realm": "stage", "archive": archive, "name": name, "sha256": sha, "vram": name[-8:]}

        audit = [stage("ST03", "func_80101000", "a"), stage("ST03B", "func_80101000", "a"),
                 stage("ST03", "func_80102000", "b"), stage("ST03B", "func_80102000", "b"),
                 stage("ST05", "func_80101000", "a")]
        groups = [[(r, []) for r in audit]]
        out = names.with_copies([row("ST03", "func_80101000", "St03_gate_a"),
                                 row("ST03", "func_80102000", "St03_gate_b")], audit, groups)
        self.assertEqual({(r["archive"], r["old"], r["new"]) for r in out[2:]},
                         {("ST03B", "func_80101000", "St03_gate_a"), ("ST03B", "func_80102000", "St03_gate_b")})
        self.assertTrue(names.variant("ST0C", "ST0CC") and names.variant("SUPPORT2", "SUPPORT"))
        self.assertFalse(names.variant("ST03", "ST03") or names.variant("ST03", "ST04") or names.variant("ARM01R", "ARM02R"))

    def test_the_same_bytes_twice_in_an_archive_are_not_named_as_copies(self):
        def stage(archive, name):
            return {"realm": "stage", "archive": archive, "name": name, "sha256": "same"}

        audit = [stage("ST00", "func_80101000"), stage("ST01", "func_80102000"), stage("ST01", "func_80102008"),
                 stage("ST02", "func_80103000")]
        out = names.with_copies([row("ST00", "func_80101000", "Stage_nothing")], audit)
        self.assertEqual([(r["archive"], r["old"]) for r in out],
                         [("ST00", "func_80101000"), ("ST02", "func_80103000")])

    def test_the_names_given_to_copies_are_listed_for_the_lead(self):
        extra = [dict(row("ST05", "func_80118D74", "Vec_distance2"), where="a.csv:2 (copy)"),
                 dict(row("ST00", "func_80110070", "Obj_move"), where="a.csv:3 (copy)"),
                 dict(row("ST09", "func_80113878", "Obj_move"), where="a.csv:3 (copy)"),
                 dict(row("ST0A", "func_80112638", "Obj_done"), where="a.csv:4 (copy)")]
        todo = {"ST05": {"func_80118D74": "Vec_distance2"}, "ST00": {"func_80110070": "Obj_move"},
                "ST09": {"func_80113878": "Obj_move"}}
        self.assertEqual(names.copies_given(extra, todo), [
            "  Obj_move (a.csv:3) also names its copy in ST00 ST09",
            "  Vec_distance2 (a.csv:2) also names its copy in ST05",
        ])

    def test_data_used_at_the_same_place_by_copies_gets_the_name(self):
        def stage(archive, name):
            return {"realm": "stage", "archive": archive, "name": name, "sha256": archive + name}

        a, b, c1, c2 = (stage("ARM01R", "func_800D8804"), stage("ARM10R", "func_800D8848"),
                        stage("ARM09R", "func_800D8848"), stage("ARM09R", "func_800D8A5C"))
        groups = [[(a, ["func_800D8804", "W_800D8C44"]), (b, ["func_800D8848", "W_800D8C28"]),
                   (c1, ["func_800D8848", "W_800D973C"]), (c2, ["func_800D8A5C", "W_800D9744"])]]
        out = names.with_copies([row("ARM01R", "W_800D8C44", "Arm_routine_tbl")], [a, b, c1, c2], groups)
        self.assertEqual([(r["archive"], r["old"]) for r in out],
                         [("ARM01R", "W_800D8C44"), ("ARM10R", "W_800D8C28")])

    def test_the_other_spelling_of_a_main_address_gets_the_name_too(self):
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            (root / "src/rock_neo").mkdir(parents=True)
            (root / "src/ST01").mkdir()
            (root / "src/rock_neo/a.c").write_text("void func_80013420(void) {\n}\n")
            stage = root / "src/ST01/b.c"
            stage.write_text("extern u8 D_80013420[];\nvoid f(void) { func_80012F78(D_80013420); }\n")
            empty = root / "list.txt"
            empty.write_text("")
            kept = names.MAIN_SYMS
            names.MAIN_SYMS = empty
            try:
                out, done, todo = names.plan(
                    [row("rock_neo", "func_80013420", "Title_task")],
                    [{"realm": "engine", "archive": "rock_neo", "name": "func_80013420", "vram": "80013420"}],
                    root)
            finally:
                names.MAIN_SYMS = kept
            self.assertEqual(out[stage], "extern u8 Title_task[];\nvoid f(void) { func_80012F78(Title_task); }\n")
            self.assertEqual(out[empty].count("Title_task"), 1)

    def outside_case(self, rows, listed="", want=None, files={}):
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            (root / "src/rock_neo").mkdir(parents=True)
            (root / "config").mkdir()
            (root / "src/rock_neo/a.c").write_text("extern s32 D_8015C008[];\nextern s32 Map_block_models[];\ns32 D_800B51C4;\n")
            if listed:
                (root / names.OUTSIDE).write_text(listed)
            for path, text in files.items():
                (root / path).parent.mkdir(parents=True, exist_ok=True)
                (root / path).write_text(text)
            listing = root / "list.txt"
            listing.write_text("Map_block_models = 0x8015C008;\n")
            kept = names.MAIN_SYMS
            names.MAIN_SYMS = listing
            try:
                out, done, todo = names.plan(rows, [], root)
            finally:
                names.MAIN_SYMS = kept
            return out.get(root / (want or names.OUTSIDE))

    def test_two_programs_that_name_one_outside_address_differently_both_go_on_the_list(self):
        code = "extern s32 D_8015C002[];\n"
        text = self.outside_case([row("ST0E", "D_8015C002", "Door_block_tbl"), row("ST09", "D_8015C002", "Map_block_y_tbl")],
                                 files={"src/ST0E/a.c": code, "src/ST09/a.c": code})
        self.assertEqual([l for l in text.splitlines() if not l.startswith("#")], ["Door_block_tbl", "Map_block_y_tbl"])

    def test_a_renamed_function_of_the_other_assembler_moves_on_its_list(self):
        text = self.outside_case([row("rock_neo", "func_8002DEEC", "Body_draw")], want=names.OTHER,
                                 files={"src/rock_neo/b.c": "void func_8002DEEC(void) {\n}\n",
                                        names.OTHER: "# head\nfunc_8002DE5C\nfunc_8002DEEC\n"})
        self.assertEqual(text, "# head\nfunc_8002DE5C\nBody_draw\n")

    def test_data_the_assembler_step_knows_by_its_spelling_puts_its_new_name_on_the_list(self):
        text = self.outside_case([row("rock_neo", "D_8015C008", "Map_blocks_models")])
        self.assertEqual(text.splitlines()[-1], "Map_blocks_models")
        self.assertTrue(text.startswith("#"))

    def test_a_correction_of_a_listed_name_takes_its_place_on_the_list(self):
        text = self.outside_case([row("rock_neo", "Map_block_models", "Map_block_model_tbl")],
                                 listed="# head\nMap_block_models\nTask_now\n")
        self.assertEqual([l for l in text.splitlines() if not l.startswith("#")], ["Map_block_model_tbl", "Task_now"])

    def test_ordinary_data_does_not_touch_the_list(self):
        self.assertIsNone(self.outside_case([row("rock_neo", "D_800B51C4", "Player_pos")]))

    def test_a_listed_name_cannot_be_given_to_ordinary_data(self):
        with self.assertRaisesRegex(ValueError, "Task_now is also the name of data outside"):
            self.outside_case([row("rock_neo", "D_800B51C4", "Task_now")], listed="Task_now\n")

    def test_a_name_nobody_carries_and_no_row_corrects_is_still_refused(self):
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            (root / "src/rock_neo").mkdir(parents=True)
            (root / "src/rock_neo/a.c").write_text("void other(void) {}\n")
            with self.assertRaisesRegex(ValueError, "func_8001E7E4 is not in rock_neo's code"):
                names.plan([row("rock_neo", "func_8001E7E4", "Cam_eye_set")], [], root)


if __name__ == "__main__":
    unittest.main()

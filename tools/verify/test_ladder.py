"""Checks for the ladder's text handling. No game files needed."""

import os
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

import ladder
import workqueue


class Copying(unittest.TestCase):
    def test_symbols_and_numbers(self):
        a = ["jal func_80031988", "addiu $a1, $zero, 0x40", "lui $v0, %hi(D_80116FBC)"]
        b = ["jal func_80031A00", "addiu $a1, $zero, 0x80", "lui $v0, %hi(D_80117000)"]
        symbols, numbers, other = ladder.differences(a, b)
        self.assertEqual(
            symbols, {"func_80031988": "func_80031A00", "D_80116FBC": "D_80117000"}
        )
        self.assertEqual(numbers, [(1, 0x40, 0x80)])
        self.assertEqual(other, [])

    def test_one_symbol_two_targets_is_reported(self):
        a = ["jal func_80031988", "jal func_80031988"]
        b = ["jal func_80031A00", "jal func_80031B00"]
        self.assertTrue(ladder.differences(a, b)[2])

    def test_other_instruction_is_reported(self):
        self.assertTrue(ladder.differences(["lw $v0, 0($a0)"], ["lh $v0, 0($a0)"])[2])

    def test_weapon_data_names_pair_up_like_other_symbols(self):
        a = ["lui $at, %hi(W_800D8C44)", "jal func_800D89F8"]
        b = ["lui $at, %hi(W_800D90EC)", "jal func_800D8D74"]
        symbols, numbers, other = ladder.differences(a, b)
        self.assertEqual(symbols, {"W_800D8C44": "W_800D90EC", "func_800D89F8": "func_800D8D74"})
        self.assertEqual((numbers, other), ([], []))

    def test_rename_whole_words(self):
        text = ladder.rename("func_80031988(D_80116FBC, xfunc_80031988)", {"func_80031988": "f"})
        self.assertEqual(text, "f(D_80116FBC, xfunc_80031988)")

    def test_renumber_keeps_radix_and_other_literals(self):
        draft = "a->x40 = 0x40; b = 64; c = 0x400; d = 1.64;"
        self.assertEqual(
            ladder.renumber(draft, [(0, 0x40, 0x80)]),
            "a->x40 = 0x80; b = 128; c = 0x400; d = 1.64;",
        )

    def test_renumber_negative_pair(self):
        self.assertEqual(ladder.renumber("x - 8", [(0, -8, -16)]), "x - 16")

    def test_a_copy_in_the_same_file_gets_its_own_type_names(self):
        draft = "typedef struct { s32 x; } Frame_8005B85C;\nvoid func_8005AB78(void) { Frame_8005B85C *f; D_8005B85C = 1; }"
        out = ladder.own_names(draft, "rock_neo/func_8005B85C", "rock_neo/func_8005AB78")
        self.assertIn("} Frame_8005AB78;", out)
        self.assertIn("Frame_8005AB78 *f;", out)
        self.assertIn("D_8005B85C = 1", out)  # a data symbol is not a name of the draft's own
        self.assertEqual(ladder.own_names(draft, "rock_neo/Swing_Camera2", "rock_neo/func_8005AB78"), draft)

    def test_linked_names_skip_the_marker_at_the_start_of_an_object_file(self):
        text = "__gnu_compiled_c = 0x8005EBC4;\nfunc_8005EBC4 = 0x8005EBC4;\nPlayer_work = 0x800B51B0;\n"
        self.assertEqual(ladder.linked_names(text), {0x8005EBC4: "func_8005EBC4", 0x800B51B0: "Player_work"})

    def test_renumber_clash(self):
        self.assertIsNone(ladder.renumber("x = 4;", [(0, 4, 8), (1, 4, 12)]))


class Briefing(unittest.TestCase):
    TEXT = """
typedef struct { int a; } T;
void func_80031988(T *actor, int n);
extern unsigned char D_80116FBC[];
int func_8010A44C(int kind) { if (kind) { return 1; } return func_80031988; }
static int table[2] = { 1, 2 };
"""

    def test_declarations(self):
        found = ladder.declarations(
            self.TEXT, {"func_80031988", "D_80116FBC", "func_8010A44C", "table"}
        )
        self.assertEqual(found["func_80031988"], ["void func_80031988(T *actor, int n);"])
        self.assertEqual(found["D_80116FBC"], ["extern unsigned char D_80116FBC[];"])
        self.assertEqual(found["func_8010A44C"], ["int func_8010A44C(int kind);"])
        self.assertNotIn("table", found)

    def test_declared_below(self):
        below = (
            "\n/* a note; with a semicolon */\n#include \"other.h\"\n"
            "extern s16 D_80116FBC[];\nvoid func_80031988(T *actor, int n);\n"
            'INCLUDE_ASM("asm/x", func_8010A44C);\n'
            "s32 later(void) {\n    extern int D_80116FBC;\n    return 0;\n}\n"
        )
        known = {"func_80031988": ["void func_80031988(T *actor, int n);"]}
        found = ladder.declared_below(below, {"func_80031988", "D_80116FBC", "func_8010A44C"}, known)
        self.assertEqual(found, {"D_80116FBC": ["extern s16 D_80116FBC[];"]})
        self.assertEqual(ladder.declared_below("", {"D_80116FBC"}, {}), {})

    def test_function_text(self):
        body = ladder.function_text(self.TEXT, "func_8010A44C")
        self.assertTrue(body.startswith("int func_8010A44C(int kind) {"))
        self.assertTrue(body.endswith("return func_80031988; }"))
        self.assertIsNone(ladder.function_text(self.TEXT, "func_80031988"))

    def test_table_call_repair(self):
        body = "extern M2C_UNK D_8011C84C;\n\nvoid f(A *a) {\n    *(&D_8011C84C + (a->routine * 4))(a);\n}"
        fixed = ladder.tidy_machine(body)
        self.assertIn("extern s32 (*D_8011C84C[])();", fixed)
        self.assertIn("D_8011C84C[a->routine](a);", fixed)
        self.assertIn(ladder.MACHINE + "\nvoid f(A *a) {", fixed)

    def test_marker_and_extern_notes(self):
        body = "s32 g(s32);                 /* extern */\n\ns32 f(void) {\n    return g(1);\n}"
        self.assertEqual(
            ladder.tidy_machine(body),
            "s32 g(s32);\n\n" + ladder.MACHINE + "\ns32 f(void) {\n    return g(1);\n}",
        )


class Submitting(unittest.TestCase):
    def test_drop_known_types(self):
        one = "typedef struct {\n    s16 x, y;\n} Vec16;\n"
        two = "typedef s32 Fixed;\n"
        guard = "#ifndef STAGE_A_H\n#define STAGE_A_H\n" + two + "#endif\n"
        draft = one + two + guard + "void f(void) {\n}\n"
        self.assertEqual(
            ladder.drop_known_types(draft, "int a;\n" + one + two),
            guard + "void f(void) {\n}\n",
        )
        self.assertEqual(ladder.drop_known_types(draft, "typedef s16 Fixed;\n"), draft)

    def test_without(self):
        guard = "#ifndef STAGE_A_H\n#define STAGE_A_H\ntypedef s32 Vec16;\n#endif\n"
        draft = (
            "extern u8 D_80116FBC[];\nvoid func_80031988(Actor *);\n"
            "typedef struct {\n    s16 x;\n} Vec16;\ntypedef s32 Other;\n"
            + guard
            + "void f(void) {\n    func_80031988(0);\n}\n"
        )
        self.assertEqual(
            ladder.without(draft, {"func_80031988", "Vec16"}),
            "extern u8 D_80116FBC[];\ntypedef s32 Other;\n"
            + guard
            + "void f(void) {\n    func_80031988(0);\n}\n",
        )

    def test_retype_prototype(self):
        base = "void func_80104900(void);\nvoid func_8010491C(void);\nint x;\n"
        draft = "s32 func_8010491C(Actor *actor,\n                  s32 n) {\n    return n;\n}\n"
        self.assertEqual(
            ladder.retype_prototype(base, "func_8010491C", draft),
            "void func_80104900(void);\ns32 func_8010491C(Actor *actor, s32 n);\nint x;\n",
        )
        self.assertIsNone(ladder.retype_prototype("int x;\n", "func_8010491C", draft))
        same = "s32 func_8010491C(Actor *actor, s32 n);\n"
        self.assertIsNone(ladder.retype_prototype(same, "func_8010491C", draft))

    def test_retype_keeps_empty_brackets_for_callers_without_arguments(self):
        # split1: two callers were written as f(); a full prototype refused them
        base = "M2C_UNK func_8011C060();\nint a;\nM2C_UNK func_8011C060();\n"
        draft = "void func_8011C060(u8 *actor) {\n}\n"
        both = "void func_8011C060();\nint a;\nvoid func_8011C060();\n"
        self.assertEqual(ladder.retype_prototype(base, "func_8011C060", draft, bare=True), both)
        full = ladder.retype_prototype(base, "func_8011C060", draft)
        self.assertEqual(full.count("void func_8011C060(u8 *actor);"), 2)
        old_style = "void func_8011C060(actor)\n    u8 *actor;\n{\n}\n"
        self.assertEqual(ladder.retype_prototype(base, "func_8011C060", old_style), both)

    def test_dry_submit_tests_in_the_batch_copy_and_records_nothing(self):
        class Batch:
            def __init__(self):
                self.calls = []

            def recorded(self):
                return set()

            def text(self, source):
                return 'INCLUDE_ASM("x", func_80100000);\n'

            def write(self, *a):
                self.calls.append("write")

            def append(self, *a):
                self.calls.append("append")

            def lock(self, key):
                raise AssertionError("a dry run must not take the file lock")

        class World:
            rows = {"ST01/func_80100000": dict(source="src/a.c", name="func_80100000", bytes="8", sha256="s")}
            task = {}

        seen = []

        def trial(row, text):
            seen.append(text)
            return "EXACT", ["EXACT TRIAL"]

        batch = Batch()
        with patch.object(ladder, "trial", trial):
            status, lines = ladder.submit(
                World, batch, "ST01/func_80100000", "void func_80100000(void) {\n}\n", "draft", dry=True
            )
        self.assertEqual((status, lines), ("EXACT", ["EXACT TRIAL"]))
        self.assertEqual(batch.calls, [])
        self.assertIn("void func_80100000(void) {", seen[0])

    def test_a_new_return_type_for_a_function_the_file_declares_is_named(self):
        text = (
            "s32 func_80100000(void) {\n    s32 func_80105A0C();\n    return func_80105A0C(1);\n}\n"
            "void func_80100040();\n"
            'INCLUDE_ASM("asm/x", func_80105A0C);\n'
        )
        draft = (
            "void func_80100080(void *arg) {\n    void *func_80105A0C();\n    M2C_UNK func_80100000();\n"
            "    void func_80100040();\n    s32 func_80109999();\n    return func_80105A0C(arg);\n}\n"
        )
        self.assertEqual(
            ladder.new_return_types(draft, text, "func_80100080"), [("func_80105A0C", "void*", "s32")]
        )
        self.assertEqual(ladder.new_return_types(draft.replace("void *func_8010", "s32 func_8010"), text, "x"), [])
        # a function of another program is never written in this file: nothing to block
        self.assertEqual(ladder.new_return_types(draft, text.replace("INCLUDE_ASM", "OTHER"), "x"), [])

    def test_main_error_looks_past_macro_warnings(self):
        lines = [
            'src/a.c:10: warning: "W4A" redefined',
            " 4151 | #define W4A ((LaunchActor *)work)",
            "      |         ^~~",
            "src/a.c:9: note: this is the location of the previous definition",
            "src/a.c: In function `func_80108C68':",
            "src/a.c:116: parse error before `StageActor'",
        ]
        self.assertEqual(ladder.main_error(lines), lines[-1])
        self.assertEqual(ladder.main_error(lines[:1]), lines[0])
        self.assertEqual(ladder.main_error([]), "")


class Rounds(unittest.TestCase):
    """What the round of 2026-12-25 taught, kept as behaviour."""

    def test_failed_drafts_counts_one_worker_one_function(self):
        rows = [
            dict(label="ST03/f", who="w1", how="draft", status="DIFFERENT"),
            dict(label="ST03/f", who="w1", how="draft", status="ERROR"),
            dict(label="ST03/f", who="w1", how="draft", status="EXACT"),
            dict(label="ST03/f", who="w1", how="copy", status="DIFFERENT"),
            dict(label="ST03/f", who="w2", how="draft", status="DIFFERENT"),
            dict(label="ST03/g", who="w1", how="draft", status="DIFFERENT"),
        ]
        self.assertEqual(ladder.failed_drafts(rows, "ST03/f", "w1"), 2)
        self.assertEqual(ladder.failed_drafts(rows, "ST03/f", "w2"), 1)
        self.assertEqual(ladder.failed_drafts(rows, "ST03/f", "w3"), 0)

    def test_submit_cap_from_environment(self):
        old = os.environ.pop("MML_SUBMIT_CAP", None)
        try:
            self.assertEqual(ladder.submit_cap(), ladder.CAP)
            os.environ["MML_SUBMIT_CAP"] = "0"
            self.assertEqual(ladder.submit_cap(), 0)
            os.environ["MML_SUBMIT_CAP"] = "35"
            self.assertEqual(ladder.submit_cap(), 35)
            os.environ["MML_SUBMIT_CAP"] = "many"
            self.assertEqual(ladder.submit_cap(), ladder.CAP)
        finally:
            os.environ.pop("MML_SUBMIT_CAP", None)
            if old is not None:
                os.environ["MML_SUBMIT_CAP"] = old

    def test_replay_plan_keeps_order_and_leaves_out_copies(self):
        rows = [
            dict(label="ST03/a", how="draft", draft="a.c"),
            dict(label="ST04/a2", how="copy", draft="a2.c"),
            dict(label="ST03/b", how="refine", draft="b.c"),
            dict(label="ST05/c", how="draft", draft=None),
            dict(label="ST03/a", how="draft", draft="again.c"),
            dict(label="ST06/d", how="replay", draft="d.c"),
            dict(label="ST07/gone", how="draft", draft="gone.c"),
            dict(label="ST03/have", how="draft", draft="have.c"),
        ]
        files = {"ST03/a": "three.c", "ST03/b": "three.c", "ST05/c": "five.c", "ST06/d": "six.c"}
        plan, skipped = ladder.replay_plan(rows, {"ST03/have"}, files.get)
        self.assertEqual(
            plan, {"three.c": [("ST03/a", "a.c"), ("ST03/b", "b.c")], "six.c": [("ST06/d", "d.c")]}
        )
        self.assertEqual(skipped, ["ST05/c", "ST07/gone"])

    def test_shared_files_names_the_batch_a_merge_would_strand(self):
        class World:
            rows = {
                "ST03/a": dict(form="stub", source="three.c"),
                "ST03/b": dict(form="stub", source="three.c"),
                "ST03/done": dict(form="C", source="three.c"),
                "ST04/c": dict(form="stub", source="four.c"),
            }

        old = ladder.BATCHES
        with tempfile.TemporaryDirectory() as folder:
            ladder.BATCHES = Path(folder)
            try:
                for name, labels in (("mine", ["ST03/a"]), ("other", ["ST03/a", "ST03/b", "ST03/done", "ST04/c"]), ("apart", ["ST04/c"])):  # fmt: skip
                    (Path(folder) / name).mkdir()
                    text = "label,how\n" + "".join(f"{x},draft\n" for x in labels)
                    (Path(folder) / name / "results.csv").write_text(text)
                found = ladder.shared_files(World, "mine", {"ST03/a"}, {"three.c"})
                self.assertEqual(found, [("other", 1, 1)])
                both = ladder.shared_files(World, "mine", {"ST03/a", "ST03/b"}, {"three.c"})
                self.assertEqual(both, [])
            finally:
                ladder.BATCHES = old

    def test_keep_clear_holds_back_a_family_with_one_look_alike_in_the_way(self):
        tasks = [
            dict(Target="ST03/a", Leader="ST03/a", Locations="ST03/a"),
            dict(Target="ST05/a2", Leader="ST03/a", Locations="ST05/a2 ST06/a2"),
            dict(Target="ST03/b", Leader="ST03/b", Locations="ST03/b ST04/b"),
        ]
        files = {"ST03/a": "three.c", "ST03/b": "three.c", "ST04/b": "four.c",
                 "ST05/a2": "five.c", "ST06/a2": "six.c"}  # fmt: skip
        wanted = [tasks[0], tasks[2]]
        self.assertEqual(workqueue.keep_clear(tasks, wanted, files, {"six.c"}), [tasks[2]])
        self.assertEqual(workqueue.keep_clear(tasks, wanted, files, {"four.c"}), [tasks[0]])
        self.assertEqual(workqueue.keep_clear(tasks, wanted, files, set()), wanted)

    def test_error_with_only_a_fail_line_is_not_blank(self):
        source = Path(ladder.__file__).read_text()
        self.assertIn('kept or [x[:300] for x in lines if x.startswith("FAIL:")]', source)


class Merging(unittest.TestCase):
    def test_clean_drops_repeats_only_inside_drafts(self):
        o, c = ladder.OPEN, ladder.CLOSE
        text = "\n".join(
            ["void f(int);", "void f(int);", o, "void f(int);", "void g(void);",
             "int h(void) {", "    return 1;", "}", c, o, "void g(void);", "x = 1;", c]
        )  # fmt: skip
        self.assertEqual(
            ladder.clean(text).split("\n"),
            ["void f(int);", "void f(int);", "void g(void);",
             "int h(void) {", "    return 1;", "}", "x = 1;"],
        )  # fmt: skip

    def test_clean_keeps_repeated_locals(self):
        o, c = ladder.OPEN, ladder.CLOSE
        one = ["void f(void) {", "    s32 temp;", "    temp = 1;", "}"]
        two = ["void g(void) {", "    s32 temp;", "    temp = 1;", "}"]
        text = "\n".join([o, *one, c, o, *two, c])
        self.assertEqual(ladder.clean(text).split("\n"), one + two)

    def test_clean_keeps_old_style_parameters(self):
        o, c = ladder.OPEN, ladder.CLOSE
        one = ["void h(void);", "s32 f(actor)", "u8 *actor;", "{", "    actor[0] = 1;", "}"]
        two = ["s32 g(actor, n)", "u8 *actor;", "s32 n;", "{", "    actor[0] = n;", "}"]
        text = "\n".join([o, *one, c, o, *two, "void h(void);", c])
        self.assertEqual(ladder.clean(text).split("\n"), one + two)

    def test_hoist_helper(self):
        text = '#include "common.h"\n\nint a;\n#include "auto_draft.h"\nint b;\n#include "auto_draft.h"\n'
        self.assertEqual(
            ladder.hoist_helper(text),
            '#include "common.h"\n#include "auto_draft.h"\n\nint a;\nint b;\n',
        )

    def test_lift_headers(self):
        block = "#ifndef STAGE_DOOR_H\n#define STAGE_DOOR_H\ntypedef int Door;\n#endif\n"
        other = "#ifndef STAGE_DOOR_H\n#define STAGE_DOOR_H\ntypedef long Door;\n#endif\n"
        with tempfile.TemporaryDirectory() as d, patch.object(ladder, "ROOT", Path(d)):
            (Path(d) / "include").mkdir()
            written = {}
            self.assertEqual(
                ladder.lift_headers("a;\n" + block + "b;\n" + block, written),
                'a;\n#include "stage_door.h"\nb;\n#include "stage_door.h"\n',
            )
            self.assertEqual(list(written), ["stage_door.h"])
            self.assertIn('#include "types.h"\n\ntypedef int Door;', written["stage_door.h"])
            # a different block under the same name is left where it is
            self.assertEqual(ladder.lift_headers(other, written), other)
            # other conditional blocks are not headers
            plain = "#ifndef DEBUG\n#define DEBUG\nint x;\n#endif\n"
            self.assertEqual(ladder.lift_headers(plain, written), plain)


class Queue(unittest.TestCase):
    def test_shape_ignores_targets_and_constants(self):
        a = [0x0C00C757, 0x24050040, 0x8E220064, 0x27BDFFE8]
        b = [0x0C00C800, 0x24050080, 0x8E220010, 0x27BDFFE8]
        self.assertEqual(list(workqueue.shape(a)), list(workqueue.shape(b)))
        self.assertNotEqual(list(workqueue.shape(a)), list(workqueue.shape([*a[:3], 0x27BDFFE0])))
        self.assertNotEqual(list(workqueue.shape(a)), list(workqueue.shape([a[0], a[1], 0x8E230064, a[3]])))

    def test_tiers(self):
        self.assertEqual(workqueue.route((20, 0, 0, 0, 0, 0, 1), False, "")[0], "standard")
        self.assertEqual(workqueue.route((20, 0, 0, 0, 1, 0, 1), False, "")[0], "hard")
        self.assertEqual(workqueue.route((20, 0, 0, 0, 1, 0, 1), False, "ST03/f")[0], "standard")
        self.assertEqual(workqueue.route((20, 0, 0, 0, 0, 0, 1), True, "")[0], "hard")
        self.assertEqual(workqueue.route((300, 0, 0, 0, 0, 0, 1), False, "ST03/f")[0], "standard")


if __name__ == "__main__":
    unittest.main()

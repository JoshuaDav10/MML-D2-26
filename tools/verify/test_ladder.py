"""Checks for the ladder's text handling. No game files needed."""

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
        self.assertEqual(workqueue.route((20, 0, 0, 0, 0, 0, 1), True, "")[0], "hard")
        self.assertEqual(workqueue.route((300, 0, 0, 0, 0, 0, 1), False, "ST03/f")[0], "standard")


if __name__ == "__main__":
    unittest.main()

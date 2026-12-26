import unittest

import twins

BRIEF = """ST03/func_8010F474  40 bytes, 10 instructions
File: src/ST03/a/Code.c

== Instructions ==
  F474  jal func_8004B414
  F478  lui $a1, %hi(D_800B51C4)
  F47C  jal func_80110000
  F480  lui $v0, %hi(D_8011AAAA)
== Already declared in this file. Use these, do not redeclare ==
  s32 func_8010F474(u8 *);
== Declared further down this file. Your draft must agree with these too ==
  void func_80110000(s8 set);
== Submit ==
./mml submit ...
"""

BODY = """typedef struct { s16 x; } Actor_8010F474;
#define AIM_8010F474(a) ((s32 (*)(void *))func_80110000)(a)

void func_8010F474(void *arg) {
    Actor_8010F474 *actor = arg;
    ((void (*)(s32, void *))Sound_call2)(1, actor);
    *(u16 *)&D_8011AAAA = AIM_8010F474(actor);
}
#undef AIM_8010F474
"""


class TwinsTests(unittest.TestCase):
    def test_listing_symbols_are_read_in_order_and_stop_at_the_next_section(self):
        self.assertEqual(
            twins.listing_symbols(BRIEF),
            ["func_8004B414", "D_800B51C4", "func_80110000", "D_8011AAAA"],
        )

    def test_brief_sections_end_where_the_next_section_starts(self):
        have, below = twins.brief_sections(BRIEF)
        self.assertIn("s32 func_8010F474(u8 *);", have)
        self.assertNotIn("func_80110000", have)
        self.assertIn("void func_80110000(s8 set);", below)
        self.assertNotIn("Submit", below)

    def test_fit_renames_symbols_suffixes_return_type_and_first_parameter(self):
        text = twins.fit(
            BODY, "func_8010F474", "func_80105C10",
            {"func_80110000": "func_80107700", "D_8011AAAA": "D_80112222"},
            ret="s32", first_parameter="u8 *",
        )  # fmt: skip
        self.assertIn("s32 func_80105C10(u8 *arg) {", text)
        self.assertIn("Actor_80105C10 *actor = arg;", text)
        self.assertIn("#define AIM_80105C10(a) ((s32 (*)(void *))func_80107700)(a)", text)
        self.assertIn("*(u16 *)&D_80112222 = AIM_80105C10(actor);", text)
        self.assertNotIn("8010F474", text)
        self.assertIn("Sound_call2", text)

    def test_fit_does_not_rename_a_new_name_again(self):
        # Two stage functions swap places between the files.
        body = "void func_80100010(void *arg) { func_80100020(); func_80100030(); }\n"
        text = twins.fit(
            body, "func_80100010", "func_80100010",
            {"func_80100020": "func_80100030", "func_80100030": "func_80100020"},
        )  # fmt: skip
        self.assertIn("{ func_80100030(); func_80100020(); }", text)

    def test_plain_calls_drop_the_cast_and_the_declaration_line(self):
        draft = "s32 Sound_call2();\nextern u16 D_1;\n\n" + BODY
        text, count = twins.plain_calls(draft, "Sound_call2")
        self.assertEqual(count, 1)
        self.assertNotIn("s32 Sound_call2();", text)
        self.assertIn("extern u16 D_1;", text)
        self.assertIn("    Sound_call2(1, actor);", text)

    def test_declarations_follow_what_the_file_has_above_and_below_the_function(self):
        source = "\n".join([
            "extern u16 D_800B51C4;",
            'INCLUDE_ASM("asm/ST03/nonmatchings/Code", func_8010F474);',
            "void func_80110000(s8 set);",
            "void func_80120000(Thing *thing);",
        ])  # fmt: skip
        spec = {"decl": {
            "D_800B51C4": "extern u16 D_800B51C4;",
            "func_80110000": "void func_80110000();",
            "func_80120000": "s32 func_80120000();",
            "func_8004B414": "s32 func_8004B414();",
            "Sound_call2": "s32 Sound_call2();",
        }}  # fmt: skip
        have = "== Already declared ==\n  s32 Sound_call2(s32, void *);\n"
        lines = twins.declarations(source, "func_8010F474", spec, {}, have, set(), False)
        self.assertEqual(lines, [
            "void func_80110000(s8 set);",   # narrow parameter: the later prototype is copied whole
            "void func_80120000();",         # unknown type: empty brackets, the later return type
            "s32 func_8004B414();",          # declared nowhere
        ])  # fmt: skip

    def test_declarations_skip_a_rodata_line_and_prefer_the_file_level_line_below(self):
        source = "\n".join([
            "RODATA_WORDS(D_80100108, 0x1, 0x2);",
            'INCLUDE_ASM("asm/ST03/nonmatchings/Code", func_8010F474);',
            "void func_80110000(void) {",
            "    extern s8 D_800C1B60;",
            "}",
            "extern u8 D_800C1B60;",
        ])  # fmt: skip
        spec = {"decl": {"D_80100108": "extern s32 D_80100108[2];", "D_800C1B60": "extern s16 D_800C1B60;"}}
        lines = twins.declarations(source, "func_8010F474", spec, {}, "", set(), False)
        self.assertEqual(lines, [
            "extern s32 D_80100108[2];",   # the RODATA_WORDS line above is not a declaration
            "extern u8 D_800C1B60;",       # the file's own line, not the one inside a body
        ])  # fmt: skip

    def test_common_prototype_allows_parameter_names_and_refuses_other_types(self):
        self.assertTrue(twins.common_prototype("void func_1(s8 set);", "func_1"))
        self.assertTrue(twins.common_prototype("s32 func_1(u8 *, unsigned char c, s16 *box);", "func_1"))
        self.assertTrue(twins.common_prototype("M2C_UNK func_1(void);", "func_1"))
        self.assertFalse(twins.common_prototype("void func_1(NpcActor *npc, s8 set);", "func_1"))
        self.assertFalse(twins.common_prototype("Thing *func_1(s8 set);", "func_1"))
        self.assertFalse(twins.common_prototype("void func_1(s8 set) {", "func_1"))

    def test_declarations_read_a_definition_further_down_as_a_prototype(self):
        source = 'INCLUDE_ASM("asm/x", func_80100010);\nvoid func_80103AB0(s8 set) {\n}\n'
        spec = {"decl": {"func_80103AB0": "void func_80103AB0();"}}
        self.assertEqual(
            twins.declarations(source, "func_80100010", spec, {}, "", set(), False),
            ["void func_80103AB0(s8 set);"],
        )

    def test_declarations_add_a_forced_line_and_a_line_the_trial_alone_needs(self):
        source = 'extern u16 D_1;\nINCLUDE_ASM("asm/x", func_80100010);\n'
        spec = {"decl": {"D_1": "extern u16 D_1;", "D_2": "extern u8 D_2[];"}, "force": ["D_1"]}
        have = "== Already declared ==\n  extern u8 D_2[];\n"
        self.assertEqual(
            twins.declarations(source, "func_80100010", spec, {}, have, {"D_2"}, False),
            ["extern u16 D_1;"],
        )
        self.assertEqual(
            twins.declarations(source, "func_80100010", spec, {}, have, {"D_2"}, True),
            ["extern u16 D_1;", "extern u8 D_2[];"],
        )


if __name__ == "__main__":
    unittest.main()

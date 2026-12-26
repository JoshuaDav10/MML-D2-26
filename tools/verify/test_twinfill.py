"""The repairs the twin fill makes to a copied function. No disc required."""

import unittest

import twinfill


class Target:
    def __init__(self, text):
        self.text = text


class TwinFillTests(unittest.TestCase):
    def test_names_a_typedef_declares(self):
        self.assertEqual(twinfill.typedef_names("typedef struct {\n    s32 a;\n} Foo;\n"), ["Foo"])
        self.assertEqual(twinfill.typedef_names("typedef void (*Fn)(s32);\n"), ["Fn"])
        self.assertEqual(twinfill.typedef_names("typedef u8 Byte;\n"), ["Byte"])

    def test_calls_go_through_a_cast_and_declarations_stay(self):
        text = "void f(u8 *a) {\n    extern void g();\n    g(a);\n    if (a) g(a, 1);\n}\n"
        out = twinfill.cast_calls(text, "g", "void")
        self.assertIn("    extern void g();\n", out)
        self.assertEqual(out.count("((void (*)())g)("), 2)
        self.assertIsNone(twinfill.cast_calls("void f(void) {\n}\n", "g", "void"))

    def test_return_type_comes_from_the_nearest_declaration(self):
        self.assertEqual(twinfill.declared_return(["s16 g(void *, s16);\n"], "g"), "s16")
        self.assertEqual(twinfill.declared_return(["u8 *g();\n"], "g"), "u8*")
        self.assertEqual(twinfill.declared_return(["x = g(1);\n"], "g"), "s32")  # none: implicit int

    def test_a_function_called_before_it_is_defined_returns_int(self):
        text = "void f(u8 *actor) {\n    actor[0] = 1;\n}\n"
        out = twinfill.own_signature(text, "f", Target("void other(void) {\n    f(0);\n}\n"))
        self.assertTrue(out.startswith("s32 f(u8 *actor) {"))
        self.assertIsNone(twinfill.own_signature(text, "f", Target("nothing here\n")))

    def test_the_file_s_signature_wins_and_arguments_are_copied(self):
        text = "void f(u8 *actor) {\n    actor[0] = 1;\n}\n"
        out = twinfill.own_signature(text, "f", Target("void f(void *);\n"))
        self.assertIn("void f(void * arg0_) {\n    u8 * actor = (u8 *)arg0_;\n    actor[0] = 1;", out)


if __name__ == "__main__":
    unittest.main()

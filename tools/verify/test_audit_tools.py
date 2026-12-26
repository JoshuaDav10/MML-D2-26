import struct
import unittest

import probe_mutations
import scan_unlisted

SOURCE = """\
s32 first(s32 a) {
    return a + 1;
}

void second(u8 *p) {
    if (p) {
        p[0] = 5;
        p[2] = 0x17;
    }
}

void third(p)
    u8 *p;
{
    p[1] = 9;
}
"""


class Mutations(unittest.TestCase):
    def test_it_changes_a_constant_inside_the_named_function_only(self):
        changed = probe_mutations.mutate(SOURCE, "second", 0)
        self.assertIn("p[0] = 8;", changed)
        self.assertIn("return a + 1;", changed)
        self.assertIn("p[1] = 9;", changed)

    def test_it_finds_an_old_style_definition(self):
        self.assertIn("p[1] = 12;", probe_mutations.mutate(SOURCE, "third", 0))

    def test_it_says_when_there_is_nothing_to_change(self):
        self.assertIsNone(probe_mutations.mutate(SOURCE, "first", 0))
        self.assertIsNone(probe_mutations.mutate(SOURCE, "missing", 0))


def image(*words):
    return struct.pack(f"<{len(words)}I", *words)


PROLOGUE = 0x27BDFFE8  # addiu sp,sp,-0x18
RETURN = 0x03E00008  # jr ra


class Scan(unittest.TestCase):
    def test_code_inside_a_listed_function_is_not_reported(self):
        data = image(PROLOGUE, 0, RETURN, 0)
        self.assertEqual(scan_unlisted.outside(data, 0x80100000, [(0x80100000, 16)]), [])

    def test_code_outside_every_listed_function_is_reported(self):
        data = image(0, 0, PROLOGUE, 0, RETURN, 0)
        self.assertEqual(scan_unlisted.outside(data, 0x80100000, [(0x80100000, 8)]), [8, 16])

    def test_a_stack_word_that_is_not_a_prologue_is_ignored(self):
        data = image(0x27BD0018, 0x27BDFFE4)  # addiu sp,sp,0x18 and a size no compiler uses
        self.assertEqual(scan_unlisted.outside(data, 0x80100000, []), [])

    def test_extent_counts_returns(self):
        ws = scan_unlisted.words(image(0, PROLOGUE, RETURN, 0, PROLOGUE, RETURN, 0, 0))
        self.assertEqual(scan_unlisted.extent(ws), (2, 4, 28))


if __name__ == "__main__":
    unittest.main()

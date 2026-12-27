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


if __name__ == "__main__":
    unittest.main()

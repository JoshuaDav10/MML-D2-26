import unittest

import polish

FILE = '''#include "common.h"

extern s32 D_800C356C;
void func_80011111(s32);
M2C_UNK func_80012222();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80011111(s32 arg0) {
    s32 temp_v0 = *(s32 *)(arg0 + 0x10);
    D_800C356C = temp_v0;
}

/* Counts the shots left in the current clip and stores the total. */
void Weapon_count_shots(Weapon *weapon) {
    weapon->shots = weapon->clip * 3;
}

// Starts the reload timer of the weapon in hand.
void Weapon_reload(weapon, frames)
    u8 *weapon;
    u8 frames;
{
    if (frames) {
        weapon[2] = frames;
    }
}

void func_80013333(void) {
}
'''


def fake_git(head, base, ancestor=True, moved=""):
    def git(*args):
        if args[0] == "rev-parse":
            return head
        if args[0] == "merge-base":
            return base if ancestor else "0" * 40
        if args[0] == "diff":
            return moved
        raise AssertionError(args)
    return git


class Inputs(unittest.TestCase):
    """The byte check leans on the last verified commit, with readability commits on top."""

    def state(self, tmp, mode="VERIFIED"):
        import json
        from pathlib import Path

        import focus

        state = Path(tmp)
        (state / "runs/r1").mkdir(parents=True)
        (state / "runs/r1/audit.csv").write_text("realm,archive,vram,name,bytes,form,source,sha256\n")
        (state / "latest.json").write_text(json.dumps(dict(
            mode=mode, commit="b" * 40, run="r1",
            july_delta=dict(ledger_sha256=focus.digest(state / "runs/r1/audit.csv")),
        )))
        return state

    def test_head_may_be_ahead_of_the_verified_commit_by_commits_that_change_no_build_input(self):
        import tempfile

        with tempfile.TemporaryDirectory() as tmp:
            state = self.state(tmp)
            self.assertEqual(polish.inputs(fake_git("b" * 40, "b" * 40), state)[0], "b" * 40)
            self.assertEqual(polish.inputs(fake_git("c" * 40, "b" * 40), state)[0], "b" * 40)

    def test_a_changed_header_tool_or_layout_since_then_needs_a_new_verification(self):
        import tempfile

        with tempfile.TemporaryDirectory() as tmp:
            state = self.state(tmp)
            with self.assertRaisesRegex(ValueError, "include/common.h"):
                polish.inputs(fake_git("c" * 40, "b" * 40, moved="include/common.h\n"), state)
            with self.assertRaisesRegex(ValueError, "another history"):
                polish.inputs(fake_git("c" * 40, "b" * 40, ancestor=False), state)

    def test_a_preview_is_not_a_verification(self):
        import tempfile

        with tempfile.TemporaryDirectory() as tmp:
            with self.assertRaisesRegex(ValueError, "preview"):
                polish.inputs(fake_git("b" * 40, "b" * 40), self.state(tmp, mode="STAGED"))


class Measure(unittest.TestCase):
    def test_every_definition_is_found_and_a_prototype_is_not_one(self):
        found = polish.definitions(FILE)
        self.assertEqual(
            set(found), {"func_80011111", "Weapon_count_shots", "Weapon_reload", "func_80013333"}
        )
        start, end = found["Weapon_reload"]
        self.assertTrue(FILE[start:end].startswith("void Weapon_reload(weapon, frames)"))
        self.assertTrue(FILE[start:end].rstrip().endswith("}"))

    def test_one_odd_definition_does_not_hide_the_next(self):
        odd = FILE.replace("weapon[2] = frames;", "weapon[2] = '{';")
        self.assertIn("func_80013333", polish.definitions(odd))

    def test_a_function_named_for_the_linker_by_its_prototype_is_found_under_that_name(self):
        text = (
            "/* Turns the player toward the one direction that is held. */\n"
            's32 func_80042044_value(PL_WORK* pl, s32 a1) __asm__("func_80042044");\n'
            "\n"
            "s32 func_80042044_value(PL_WORK* pl, s32 a1) {\n"
            "    return a1;\n"
            "}\n"
        )
        found = polish.definitions(text)
        self.assertEqual(found["func_80042044"], (text.index("s32 func"), len(text) - 1))
        self.assertEqual(polish.debts(text, "func_80042044"), ["address name"])
        renamed = text.replace('"func_80042044"', '"Pl_turn_held"')
        self.assertEqual(polish.debts(renamed, "Pl_turn_held"), [])

    def test_a_corrected_name_is_followed_to_its_last_row(self):
        found = {
            ("rock_neo", "func_8001E7E4"): "Cam_eye_set",
            ("rock_neo", "Cam_eye_set"): "Cam_look_at_set",
            ("ST14", "func_80100000"): "Door_open",
        }
        out = polish.follow(found)
        self.assertEqual(out["rock_neo", "func_8001E7E4"], "Cam_look_at_set")
        self.assertEqual(out["ST14", "func_80100000"], "Door_open")

    def test_debts(self):
        self.assertEqual(
            polish.debts(FILE, "func_80011111"),
            ["address name", "no comment", "machine locals", "raw offsets", "address data"],
        )
        self.assertEqual(polish.debts(FILE, "Weapon_count_shots"), [])
        self.assertEqual(polish.debts(FILE, "Weapon_reload"), [])
        self.assertEqual(polish.debts(FILE, "func_80013333"), ["address name", "no comment"])
        self.assertIsNone(polish.debts(FILE, "func_80012222"))

    def test_a_function_renamed_since_the_last_verification_is_still_found(self):
        import tempfile
        from pathlib import Path

        with tempfile.TemporaryDirectory() as tmp:
            (Path(tmp) / "a.c").write_text(FILE)
            rows = [
                dict(archive="rock_neo", name="func_80019999", form="C", source="a.c"),
                dict(archive="rock_neo", name="func_80013333", form="C", source="a.c"),
                dict(archive="rock_neo", name="func_80018888", form="C", source="a.c"),
            ]
            renamed = {("rock_neo", "func_80019999"): "Weapon_reload", ("rock_neo", "func_80013333"): "Unused"}
            out = polish.measure(rows, Path(tmp), renamed)
        # Found under its new name and judged by it; the old name wins while it is still there.
        self.assertEqual([r["debts"] for r in out], [[], ["address name", "no comment"], ["not found"]])

    def test_uses_count_calls_and_data_across_programs_but_not_the_definition(self):
        import tempfile
        from pathlib import Path

        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / "src/rock_neo").mkdir(parents=True)
            (root / "src/ST01").mkdir(parents=True)
            (root / "src/rock_neo/a.c").write_text("void func_80011111(s32 a) { D_800C356C = a; }\nvoid Named(void) { func_80011111(1); }\n")
            (root / "src/ST01/b.c").write_text("void f(void) { func_80011111(2); func_80011111(D_800C356C); Named(); }\n")
            rows = [
                dict(realm="engine", form="C", name="func_80011111", source="src/rock_neo/a.c"),
                dict(realm="engine", form="C", name="Named", source="src/rock_neo/a.c"),
            ]
            fn, data = polish.uses(rows, root)
        self.assertEqual(fn, {"func_80011111": [3, 2], "Named": [1, 2]})
        self.assertEqual(data, {"D_800C356C": [2, 2]})

    def test_weapon_data_named_by_address_counts_as_address_data(self):
        text = "/* Reads the spread table of the weapon. */\ns32 Spread(s32 i) {\n    return W_800D95B0[i];\n}\n"
        self.assertEqual(polish.debts(text, "Spread"), ["address data"])

    def test_deal_gives_each_lane_one_run_of_neighbours(self):
        rows = [
            dict(realm="engine", form="C", source=f"src/rock_neo/f{i}.c", vram=f"{0x80010000 + i * 0x100:08X}", bytes="100")
            for i in range(10)
        ] + [dict(realm="stage", form="C", source="src/ST00/x.c", vram="80100000", bytes="900")]
        dealt = polish.deal(rows, ["a", "b"])
        self.assertNotIn("src/ST00/x.c", dealt)
        order = [dealt[f"src/rock_neo/f{i}.c"] for i in range(10)]
        self.assertEqual(order, ["a"] * 5 + ["b"] * 5)


class DealStages(unittest.TestCase):
    def group(self, *members):
        return [({"archive": a, "bytes": str(b)}, []) for a, b in members]

    def test_a_program_weighs_what_it_is_the_first_copy_of_and_variants_stay_together(self):
        found = [
            self.group(("ARM01R", 100), ("ARM02R", 100)),
            self.group(("ST03", 300), ("ST03B", 300)),
            self.group(("ST03B", 50)),
            self.group(("ST04", 400)),
            self.group(("ST05", 100)),
        ]
        dealt = polish.deal_stages(found, ["a", "b"])
        self.assertEqual(dealt, {"ARM01R": "a", "ARM02R": "a", "ST03": "a", "ST03B": "a",
                                 "ST04": "a", "ST05": "b"})


if __name__ == "__main__":
    unittest.main()

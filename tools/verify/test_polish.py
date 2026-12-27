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


if __name__ == "__main__":
    unittest.main()

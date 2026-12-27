# Glossary: the game's records and what the source calls them

Names the readable source uses for the game's main records, with the
evidence for each. A name here is the one to use everywhere. To change
one, change it here and in the register (`names/`) in the same commit.

Words the game's own code gave us are marked **game**. They come from the
symbol names the project started with. Every other word is ours.

## Objects ("Obj_work")

Every thing in the world is a record in one of eight pools. The byte at
offset 1 of a record is its id. `Obj_class_from_id` (0x8002FE74) turns an
id into a class, and `Obj_work_get` (0x80036294) turns an id into the
record. The game's own name for any such record is an object work:
`Obj_work_flag_change` (**game**) walks all eight pools.

| Class | Records | Size | At | We call it | Why |
| --- | --- | --- | --- | --- | --- |
| 0x00 | 2 | 0x5F4 | `Player_work` (**game**) | player | The game's name. |
| 0x10 | 16 | 0x10C | `D_800BFB20` | player shot (`Pl_shot`) | Slots are taken only by the main program and the weapon programs. |
| 0x20 | 16 | 0x3C0 | `D_8009F108` | actor | Enemies and other characters. Taken by nearly every stage, from the lists of things an area creates. |
| 0x40 | 4 | 0x5A4 | `D_800C3580` | big actor | The same with a larger record. Twelve stages use it. |
| 0x60 | 32 | 0x10C | `D_8009CF88` | shot | The record size of a player shot, taken by stages only. An object of this class with kind 0x80 or more gets its model from the player shots' list. A guess. |
| 0x80, 0xA0 | 64 | 0x48 | `D_800A3B40` | effect | Small records taken by everything, weapon programs included: 607 call lines. The only pool that `func_8002FBF4` closes without first calling `func_80052528`, whose job is not known yet. A guess. |
| 0xC0 | 16 | 0x24 | `D_800A2D08` | event work (`EVE_WORK`, **game**) | `Close_EVE_WORK` frees one. Stage code uses them for script controllers and spawners. |
| 0xE0 | 32 | 0x50 | `D_800BF118` | small object | Stage code puts props, pick-ups and child parts here. What they have in common is not known. A guess. |

A slot is taken with `X_alloc` and given back with `X_free`. A free does
not take effect at once: it sets a bit in the pool's pending word, and
`Obj_free_commit` (0x80031AA4) clears the live bits once a frame and on
area loads.

Fields that all object records share are collected from the workers'
evidence in `names/fields/claude.csv` until the shared header exists.

## Numbers

- A position at offset 0x1C of an object is three 16.16 fixed-point
  words. Offset 0x14 holds the same position rounded to three `s16`.
  `Vec_fixed_to_short` (0x80030150) does the rounding.
- An angle is 12 bits: 0x1000 is a full turn.

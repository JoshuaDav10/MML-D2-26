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

## Words settled in the second wave

Two workers often met the same thing and chose different words. These
are decided, and the names in the register follow them.

| Thing | Word | Not |
| --- | --- | --- |
| Screen fades and wipes | `Screen_fade_...` | `Fade_...` alone |
| The request to change area, a record at 0x800C3558 | `Area_change_...` | `Warp_...`, `Map_next_...` |
| Pad buttons | `Pad_held` (down now), `Pad_pressed` (went down this frame) | `Pad_now`, `Pad_trg` |
| The 11 background layers | `Bg_layers` | |
| Functions of the player's own code | `Pl_...` | `Player_...` |
| Data that is a field of `Player_work`, `Game_work`, `Scene_work`, `Camera_work` | `Player_...`, `Game_...`, `Scene_...`, `Camera_...` | |
| A table | ends in `_tbl` | |
| The 16.16 form of a function or of a value | ends in `_fixed` | `_fine` |
| A function that only tests | ends in `_check` | |
| A function that starts something if the conditions hold | ends in `_try` | `_check` |
| The streamed sound on the disc | `Cd_xa_...` | `Cd_voice_...` (that it is voice is not proven) |

## The map: floor and block

A cell of the map holds an id. A negative id is a flat **floor** tile. A
positive id is a **map block**: a breakable record at 0x8015C000 with a
model and a life. `Map_floor_...` draws the first, `Map_block_...` works
on the second.

## The player: mode, action, step

Byte 8 of the player's record is the **mode**, byte 9 the **action**,
byte 0xA the **step** inside the action, byte 0xB the **side**. In modes
2 and 3 byte 9 is used as the step. The tables were read from the main
program.

| Mode | Word | Function |
| --- | --- | --- |
| 0 | start | `Pl_mode_start` |
| 1 | play: the only mode that runs the two action tables | `Pl_mode_play` |
| 2 | dead: set by the knock-down when life is below 0 | `Pl_mode_dead` |
| 3 | scripted: set by stage code and the door code | `Pl_mode_scripted` |

Each frame of play runs the action's input check (`Pl_input_tbl`,
`Pl_input_WORD`) and then the action (`Pl_act_tbl`, `Pl_act_WORD`).

| Action | Word | What shows it |
| --- | --- | --- |
| 0 | stand | Speeds to 0, animation 0. |
| 1 | walk | Forward or back with the button at 0x134 held; speed 0x50 against the run's 0x200. |
| 2 | run | Speed 0x200 in the direction at 0x112. |
| 3 | dash | Speed 0x280 to 0x400 while 0x134 is held; needs option bit 2. Probably the jet skates. |
| 4 | turn | Turn keys only, no move. |
| 5 | face_turn | Turns heading and 0x116 together until 0x116 is 0. |
| 6 | sidestep | Sideways with 0x134 and a step key. |
| 7 | jump | Crouch, then leap. Steps 4 and 5 are every fall. |
| 8 | run_jump | Leap without a crouch. Step 6 on is every landing. |
| 9 | flip | Sideways leap, not hittable. |
| 0xA | slide_off | Set on floor the map flags 0x4000; moves down and in one of 8 directions. |
| 0xB | flinch | Light hit. |
| 0xC | knockdown | Heavy hit, hit in the air, or life at 0. |
| 0xD | ledge | Grab, hang, climb or let go. |
| 0xE | aim | The aim key (0x140). |
| 0x10 | talk (a guess) | Set by the message code while a message shows. |
| 0xF, 0x11 to 0x14 | not identified | 0x13 and 0x14 are two reactions in one talk scene. No C sets 0xF, 0x11 or 0x12. |

Player 0x428 and 0x438 are the **place**: where a scene puts the player.
`Pl_mode_scripted` copies it over the real position every frame.

A weapon slot (16 of 8 bytes at player + 0x4F4, indexed by weapon number)
holds five levels (attack, bullet, distance, repeat, special), a byte no
code reads, and the ammo left as an `s16`. Whether a weapon is owned is
story flag 0x4C0 + weapon, not a byte of the slot.

## The scripted camera

The record at 0x800BC730 that a scene drives. Offset 0x10 is the point
looked AT (the **target**). 0x40, 0x44 and 0x48 are heading, pitch and
distance: the camera orbits the target. 0x70 is where the camera stands,
used only when byte 8 is set. This is a different record from
`Camera_work` (0x800A3958), the game camera.

## The special weapons and their programs (added 2026-12-26)

**Proven for all twelve.** The main program holds a list of 14 names for its
debug weapon menu at `D_8008DBF4` (16 bytes a row, text at +4). The menu
(`src/rock_neo/debug.c`, lines 143 to 260) indexes it with the weapon number at
player + 0x170 and writes the chosen row back there, so row number = weapon
number:

0 NORMAL, 1 BUSTER, 2 M_GUN, 3 SHOT, 4 DRILL, 5 BOMB, 6 SPREAD, 7 VACUUM,
8 HOMING, 9 BLADE, 10 BOMB2, 11 MINE, 12 SHIELD, 13 LASER

The English names lie in the main program's text (0x8008C260 on) in the same
order: Normal Arm, MegaMan Buster, Machine Buster, Powered Buster, Drill Arm,
Grenade Arm, Spread Buster, Vacuum Arm, Active Buster, Blade Arm, Grand
Grenade, Splash Mine, Shield Arm, Shining Laser. The code that reads that text
was not traced; the match is by order and by meaning. The weapon screen's
descriptions (SUB_WPN.BIN, 0xC480 on) follow the same order without weapon 1.

Which program goes with which number has three witnesses that agree:

- The file list at `D_80089208`, indexed by weapon in `Pl_equip_file_load`
  (`src/rock_neo/scene.c`): 5 to 18 are ARM01R.BIN to ARM13R.BIN in `cd.h`.
- The shot kind in the 12-byte rows at `D_80089A84` (byte 7) is 0x80 + weapon,
  and kinds 0x82 to 0x8D all enter at 0x800D8804.
- The weapon slot (player + 0x4F4 + 8 * weapon) or number each program reads.

| Folder | Program | Weapon | How its code shows the number | What it does | Weapon of the game |
| --- | --- | --- | --- | --- | --- |
| ARM01R | shl04 | 4 | `Weapon_attack_get(.., 4)`; compares 0x170 with 4; ammo 0x51A | Holds a turning part and a tapering hit capsule on the arm; hits blocks for 0x80 | Drill Arm, proven |
| ARM02R | shl02 | 2 | attack and range of 2; levels 0x507, 0x508 | Rapid straight shots with random spread | Machine Buster, proven |
| ARM03R | shl03 | 3 | attack and range of 3 | A shot that speeds up, leaves puffs, blasts and shakes the camera | Powered Buster, proven |
| ARM05R | shl05 | 5 | level rows `D_80089C6C` (entry 5); levels 0x51C, 0x51E | A thrown grenade that bounces, blinks and blasts | Grenade Arm, proven |
| ARM06R | shl06 | 6 | attack and range of 6; levels 0x524, 0x528 | A fan of 3, 5 or 7 lobbed shots that blast | Spread Buster, proven |
| ARM07R | shl07 | 7 | range of 7; compares 0x170 with 7; ammo 0x532 | Draws pickups (effect kind 0x87) to the player | Vacuum Arm, proven |
| ARM08R | shl08 | 8 | attack and range of 8; levels 0x534, 0x536 | A fast shot with a line trail that homes on a target | Active Buster, proven |
| ARM09R | shl09 | 9 | attack and range of 9; levels 0x53C, 0x53E | A 13-frame hit along the arm, with a flying piece from distance level 1 | Blade Arm, proven (that the piece is a wave is a guess) |
| ARM10R | shl0d | 13 | attack of 13; level 0x55E; ammo 0x562 | A held beam that grows to 64 units and stops at the map | Shining Laser, proven |
| ARM11R | shl0c | 12 | level 0x558; ammo 0x55A | Held ahead of the arm; the player cannot be hit while a shot is near in front | Shield Arm, proven |
| ARM12R | shl0b | 11 | attack of 11; level 0x54C | Thrown, lies 240 frames, flashes 60, blasts when touched or at the end | Splash Mine, proven |
| ARM13R | shl0a | 10 | range of 10; level 0x544 (its attack is read for weapon 1) | A lobbed bomb that makes a ring of blasts | Grand Grenade, proven |

Weapons 0 and 1 have no program of their own: the main program runs shot kinds
0x80 (0x800433C0) and 0x81 (`func_800437A8`). ARM04R.BIN is file 9, which the
list gives to weapon 1.

### The level rows (`Weapon_level_tbl`, the list at 0x80089EAC)

16 pointers, one for each weapon slot. Each points at 8 rows of four `s16`:
attack, ammo, range, repeat, each read at its own level. 0x7FFF ammo is
unlimited. Rows from the last real one on are repeats.

| Entry | Points at | First four rows (attack, ammo, range, repeat) |
| --- | --- | --- |
| 0 | 0x80089B2C | 4 max 0 0; 8 max 0 0; 12 max 0 0; 16 max 0 0 |
| 1 | 0x80089B6C | 24 3 18 4; 32 4 22 3; 40 5 26 2; 48 6 32 1 |
| 2 | 0x80089BAC | 16 128 25 3; 32 192 35 2; 48 288 35 1; 48 400 35 1 |
| 3 | 0x80089BEC | 128 16 32 0; 192 32 48 0; 256 32 64 0; 256 32 80 0 |
| 4 | 0x80089C2C | 16 1800 0 0; 24 3600 0 0; 32 max 0 0; 32 max 0 0 |
| 5 | 0x80089C6C | 16 24 45 0; 32 32 67 0; 32 40 80 0; 32 48 80 0 |
| 6 | 0x80089CAC | 32 16 70 0; 64 24 90 0; 96 32 90 0; 96 32 90 0 |
| 7 | 0x80089CEC | 0 1800 2500 0; 0 max 4000 0; 0 max 6000 0; 0 max 6000 0 |
| 8 | 0x80089D2C | 32 32 20 3; 48 56 23 2; 64 96 34 1; 80 max 45 0 |
| 9 | 0x80089D6C | 32 32 0 0; 64 64 400 0; 96 128 600 0; 96 128 900 0 |
| 10 | 0x80089DAC | 32 8 56 0; 64 16 72 0; 64 32 96 0; 64 32 96 0 |
| 11 | 0x80089DEC | 64 24 0 0; 96 32 0 0; 96 48 0 0; 96 48 0 0 |
| 12 | 0x80089E2C | 0 300 0 0; 0 450 0 0; 0 600 0 0; 0 1200 0 0 |
| 13 | 0x80089E6C | 12 600 2500 0; 32 1000 3000 0; 64 1800 3500 0; 128 max 3500 0 |
| 14 | 0x80089BAC | 16 128 25 3; 32 192 35 2; 48 288 35 1; 48 400 35 1 (weapon 2's rows) |
| 15 | 0x80089BAC | 16 128 25 3; 32 192 35 2; 48 288 35 1; 48 400 35 1 (weapon 2's rows) |

"max" is 0x7FFF. Weapon 1 is the only one with more than four different rows.

The list is named `Weapon_level_tbl`. Only entry 5 has a name of its own in
the C (`Weapon5_level_tbl`, which weapon 5's program reads directly), because
`./mml names` names only what the code spells out. The table above is the
record for the other entries. `D_80089C70` in ARM05R is the range column of
entry 5's rows (the same rows, 4 bytes on), not a table of its own.

### Words in weapon programs

- A function or datum of one weapon starts with `WeaponN_`, N the weapon
  number in decimal: ARM01R is weapon 4, so `Weapon4_shot_init`; ARM10R is
  weapon 13, so `Weapon13_beam_init`. Never the folder's number. What
  several weapon programs hold starts with `Weapon_` (`Weapon_shot_run`).
- The entry the main program calls each frame ends in `_run`. Most programs
  have one of two: `Weapon_shot_run` (runs the routine for the shot's mode)
  and `Weapon_shot_run_queued` (the same, then queues the shot for the test
  against solid objects).
- The first-frame routine ends in `_init`. A routine that adds the shot's
  attack to the hit test ends in `_hit_add`, like `Hit_capsule_add` and
  `Hit_sphere_add` of the main program, which add attacks and draw nothing.
- A table of routines picked by byte 8 ends in `_mode_tbl`.
- **Blast** is effect kind 0x80 (the main program's): `Weapon8_blast_spawn`.
  A `_blast_row_tbl` holds, for each attack level, the row of the main
  program's blast size and attack tables. **Puff** is effect kind 0x83,
  variant 1.
- A second copy of a main-program function has that function's name with a
  2: `Vec_distance2`.
- Code that weapon programs share with stage programs is not named after
  the weapon: `Obj_move_accel_limited` and `Effect19_fill` are in ARM05R and
  in eight stage programs.

## Words settled while the stage programs were read (added 2026-12-27)

The list, with what each word stands for, is under "Words settled" in the
last section of [names/claude-notes.md](../../names/claude-notes.md): cues and
scene steps, scene actor sets, area routines by story phase, exit locks, the
two face tracks, examine box and body box, townspeople, life shield, stage
gauge.

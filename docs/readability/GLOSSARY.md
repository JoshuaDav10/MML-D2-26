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

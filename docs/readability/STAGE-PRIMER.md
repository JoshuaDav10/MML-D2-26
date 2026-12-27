# Stage programs: what every reader should know first

Every address can be checked; a guess is marked. Tables are in the main program unless a stage is named.
With this page: [stage-kinds.csv](stage-kinds.csv) (every table entry of every stage, written by `./mml polish kinds`)
and `tools/stage_messages.py` (prints an area's message text).

## 1. How the main program enters a stage

A stage loads at 0x80100000. It starts with one word, the stage number + 0x13 (all 31 checked), then switch tables,
code and data. There is no header of pointers.
The main program knows each stage's entry functions by address, in tables indexed by stage number:

| Table | Read by | The stage's function | Example ST03 / ST09 |
| --- | --- | --- | --- |
| 0x80089714 | `Sce_stage_load`, once per stage load | sets the six kind tables | 801004BC / 80100330 |
| 0x80089790 | `Sce_area_enter`, on every area | sets up the area: background, map, object list | 80100524 / 80100398 |
| 0x80088FA8 `Sce_event_check_tbl` | `Sce_event_update`, each frame when no scene runs and no area change is on | runs the area's own routine | 8010089C / 8010061C |
| 0x80089024 `Sce_event_tbl` | `Sce_event_update`, each frame of a scene | one routine for each **scene number**, all stages together | scene 0x08 = 80101D18 (ST03) |

The first of them is the same six lines in every stage. ST03:

    *(u8 **)0x1F800058 = D_80114350;   /* actor        */    *(u8 **)0x1F800064 = D_80114568;  /* effect       */
    *(u8 **)0x1F80005C = D_801144E4;   /* big actor    */    *(u8 **)0x1F800068 = D_8011458C;  /* event work   */
    *(u8 **)0x1F800060 = D_801144E8;   /* shot         */    *(u8 **)0x1F80006C = D_801145E0;  /* small object */

ST03B, ST04B, ST0CB, ST0CC, ST10B, ST11B are byte for byte ST03, ST04, ST0C, ST0C, ST10, ST11.

## 2. From an object to its code

The bytes at the start of a record (`Obj_list_create` and the loops in `Code80016FD4.c`):

| Byte | Our word | |
| --- | --- | --- |
| 1 | id | pool class + slot |
| 2 | **kind** | index into the pool's kind table |
| 3 | **variant** | which model (`Obj_model_set`), often options too |
| 4 | **routine** | actors and big actors only: index into the kind's own list |
| 8 | **mode** | 0 init, 1 play, 2 remove; see part 3 |
| 9 / 0xA / 0xB | **action / step / side** | as for the player in the GLOSSARY |
| 0xC | script | copied from the placement list |

| Pool | Call, once a frame for each live record | Kinds |
| --- | --- | --- |
| actor, big actor | `stage_tbl[kind][routine](record)` | all from the stage |
| shot | `stage_tbl[kind](record)` | 0x80 up: main program or weapon program (0x80089A20 is kind 0x80) |
| effect | `stage_tbl[kind](record)` | 0x80 up: main program (0x80089A58 is kind 0x80) |
| event work, small object | `stage_tbl[kind](record)` | all from the stage |

**The kind number means the same thing in every stage.** Model lists and texture names on the disc use it (part 6). The code behind it need not be the same:
- Enemies, shots, effects, small objects and event works: nearly always the same C in every stage. Actor 0x03 is one code
  in ST00, ST09, ST14, ST1A, ST1D; event work 0x04 in 16 stages. stage-kinds.csv says "same code in".
- People (actor 0x05, 0x06, 0x13, 0x45 ...): routine 0 is the townsperson code, routines 1 and up are often one stage's own.
- Big actors: each stage adds its routine to the same kind. Big actor 0x05 has routines 1, 2, 3 in ST00, 4 in ST02,
  5 in ST0D, 6 in ST0E and ST14, 7 in ST1A. Routine 0 differs between ST18, ST1B and ST1E, so routine
  numbers are not fully global.

"Shot" is only the pool's name. Shot kind 0x04 is **cars**: its variants 0, 1, 6, 8 go with textures CA0000, CA0001,
CA0601, CA0800 in every area that has both, and CA0800 reads POLICE. Do not write "projectile" for the pool alone.

## 3. The shapes object code comes in

**A. Entry that only picks the mode.** Usual for shots, small objects, event works. ST09 shot 0x09:

    void func_80113A00(u8 *work) { D_8011E2BC[work[0x8]](work); }     /* 80113A3C init, 80113D08 ... */

**B. Entry with a frame's common work.** Usual for enemies: keeps the last position and angles, runs the mode, steps
the animation, draws the shadow, adds a hit sphere. ST09 actor 0x03, `func_80103450`:

    mode table D_8011DE3C:   0 func_801035F4 init   1 func_801037E4 play   2 func_80103A48 Actor_free
    action table D_8011DE48: 0 func_80103A68 wait   1 func_80103B98 turn   2 func_80103CC4 walk   3 func_80103E80 jump attack ...

Play (mode 1) runs `action table[byte 9]`; when an action reports it is done, play picks the next one.

**C. The townsperson code.** One body of about 60 functions, compiled into 18 stages, for up to 29 kinds at once. In ST03
the entry is `func_80107B84` (kinds 00 05 06 09 11 13 14 ...), in ST05 `func_8010D400`:

    mode table D_80116E28:   0 func_80107BC0 init   1 func_80107D80 play   2 func_80107F3C free
    action table D_80116E34: 0 stand   1, 2 patrol   3 wander   4 to 8 talk (step in byte 0x34B, not 0xA)

- Mode 0 is init: it calls `Obj_model_set` in 128 of the 145 actor mode tables found, and usually ends by setting mode 1.
- Mode 2 is remove: `Sce_actor_remove` (0x8001E20C) writes 2 to byte 8 and calls the routine to get rid of a scene's
  actor, big actor, shot or small object. A mode 3 or later has no fixed meaning.
- Mode tables and action tables lie end to end. A table ends where the next one's address begins: do not read past it.
- About 1 table in 5 at this level is indexed by byte 3 (variant), not byte 8, most of all in effects. Look at the index.

## 4. What else a stage holds

Shares, counted by following calls and tables from the entry points:
| | ST05 (665 functions) | ST09 (331) |
| --- | --- | --- |
| object code | 80% | 90% |
| scenes | 7% | 1% |
| entries, area set-up, area routines | 6% | 2% |
| not reached by the count (empty functions, tables inside tables) | 8% | 7% |

- **Area routine**: the event check calls `tbl[area](Sce_area_work)` until story flag 0x1FF is set, then
  `tbl[story phase][area](Sce_area_work)` (ST03 `func_8010089C`, tables D_80115124 and D_801150E4). Byte 4 is its step.
  It tests story flags and starts scenes with `Sce_event_start(number)`.
- **Scene**: gets `Scene_work`. Byte 1 is the scene number, byte 4 the step. Uses `Sce_camera_...`, `Sce_cue_...`,
  `Sce_actor_...` and puts the player in mode 3. ST05 `func_80106E38` is an area routine that starts scenes 0xE, 6, 7.
- **Doors and area changes** are mostly not stage code: the stage gives the main program a table at 0x1F800050.
- **Data**: placement lists (20-byte records: live, class, kind, variant, routine, -, -, angle, script, x, y, z, -).
  ST09: pointers by area at 0x8011D488, the first list at 0x8011CFB0.

## 5. Field names in the old C do not agree
`routine` is byte 8 in `stage_actor_update.h` and byte 9 in the local type of `func_801037E4`, where `kind` is byte 3.
Trust the offset and use the words of part 2.

## 6. What tells you what a kind is

- **Texture names on the disc.** `EM` + kind + variant is an actor, `BS` a big actor, `SH` a shot: EM3500.TIM is actor 0x35.
  Of 643 EM files, 626 sit beside a model list that has that actor kind (BS 86 of 90, SH 11 of 13). stage-kinds.csv lists them.
- **Message text**: `python3 tools/stage_messages.py disks/us/CDDATA/DAT/ST03_00.BIN` prints an area's messages by number.
  It shows who is in the area. How an actor's code names its message was not traced.
- **The code**: init reads the life and drops of an actor that can be fought from `Actor_param_tbl[kind]`. Kinds seen doing so:
  00 02 03 04 0E 13 19 1A 1C 1F 20 23 2C 32 33 35 37 3B 3D 3E 40 41 43 48 4B 57 67 (13 only as routine 1, ST09).
- No debug strings or enemy names were found in the stage programs or the main program.
- Guess, from faces in the textures: people are actors 05 06 0D 0F 13 14 15 16 17 1B 24 26 28 2D 30 34 38 39 3A 3F 42 44
  47 49 4A 4D 54 5C 64 65.

## 7. Names

`./mml polish kinds` reads the tables of parts 1 to 3 from the programs' bytes and writes the names they prove as rows
for the register (`names/tables.csv`). The lead applies them, so a reader finds them in the code and adds the words a
table cannot give: `Actor03_act2` becomes `Actor03_act_walk`. A kind is two hex digits, as on the disc; a mode, an
action and a routine are counted in decimal, as the tables count them.

| Thing | Name | Notes |
| --- | --- | --- |
| Code of one kind | `Actor03_...`, `Big_actor02_...`, `Shot09_...`, `Effect05_...`, `Eve_work04_...`, `Small_obj0B_...` | two hex digits, capitals |
| its entry | `..._main` | routine 1 and up: `Actor05_r6_main`. Two or three kinds share it: use the lowest |
| its modes | `..._init`, `..._play`, `..._free` | only where mode 0, 1, 2 do that; otherwise `..._mode3` |
| its actions | `..._act_WORD`, steps `..._act_WORD_STEP` | no word proven: `..._act5` |
| its tables | `..._mode_tbl`, `..._act_tbl`, `..._WORD_step_tbl` | |
| Townsperson code | `Npc_...` with the same endings | never a kind number: it serves many |
| A helper with no kind in it | what it does, like the main program's names | |
| Stage entries, kind tables | `Stage_tables_set`, `Stage_area_enter`, `Stage_event_check`; `Stage_actor_tbl` ... | same in every stage |
| Scene | `Scene08_main`, `Scene08_step2` | scene numbers are global, so no stage number |
| Area routine, and anything of one stage only | `St03_area1_...` | the only names with a stage number |

- Never put a guess about looks in the name. Put it in `what`: "Actor 0x35 (texture EM35) ...". Never use a character's name.
- One name may be used in several stages (even for different code), but only once inside a stage, and it may not be a
  main-program name. If your function is one of several equal ones in a stage (the one-line dispatchers), name each by its table.

| Example | Name | Proof |
| --- | --- | --- |
| ST03 func_801004BC | `Stage_tables_set` | 0x80089714 entry 3 |
| ST05 func_801008F4 | `Stage_area_enter` | 0x80089790 entry 5 |
| ST03 func_8010089C | `Stage_event_check` | 0x80088FA8 entry 3 |
| ST03 func_80101D18 | `Scene08_main` | 0x80089024 entry 8 |
| ST03 func_80107B84 | `Npc_main` | routine 0 of 16 kinds at D_80114350 |
| ST03 func_80107BC0 | `Npc_init` | D_80116E28 entry 0 |
| ST09 func_80103450 | `Actor03_main` | D_8011CCBC entry 3 |
| ST09 func_801037E4 | `Actor03_play` | D_8011DE3C entry 1 |
| ST09 func_80103CC4 | `Actor03_act_walk` | D_8011DE48 entry 2 |
| ST09 func_80113A00 | `Shot09_main` | D_8011CDD8 entry 9 |

# Lane `claude`: notes for the lead

## Wave 1, 2026-12-26

Files read by four background workers (Sonnet), 173 functions:
Code8002F9C4, Code8002FE74, Code8002FEA4, Code80030628 (w1);
Code80031824, Code8003187C, Code800322A8, Code80032304, Code80032488,
Code80032538, Code800333B4 (w2); scene.c (w3); Code80033F04, Code800358F0,
Code80036478, Code8003648C, Code800364B0, Code80036B40, Code80037694,
Code80039820, Code80039E18, Code8003A13C, Code8003A154 (w4).

### Found by the workers, to decide or to check

- **Two descriptions of one record.** `Code800322A8.c` (`SEQ_WORK`,
  `SEQ_CMD`) and `Code80032488.c` / `Code80032304.c` (`StageAnimActor`,
  `StageAnimStep`) describe the same animation fields at 0x90 to 0xAC of
  an object. `stage_anim_323fc.h` and `stage_anim_32538.h` repeat the step
  type. They should become one type in the shared object header.
- **A function declared `void` whose result is used.** `func_8003648C`
  passes through the value of `func_800364B0`, and callers in many
  programs read it. The same for `func_80049C24`, called by
  `func_80037694`. The bytes match either way. The prototypes should say
  what the callers rely on.
- **Possibly a fault in the game itself.** `func_80030968` writes the
  flight time to offset 0xCA of the *target*, where `func_80030EE8` writes
  it to 0x4A of the thrower. Not checked against the listing.
- **One table declared in two halves.** `D_800988E8` is declared as an
  `s32` next to `Scene_work`, and `func_8001DEE4` clears `D_800ACD40` by
  walking down from `D_800ACDBC`: one table of 32 entries.
  `Debug_work[0x39]` is `Scene_work[1]`, written by `func_80039FAC` and
  restored by `func_80039E18`.
- **Siblings outside this wave's files.** `func_8002F9EC` and
  `func_8002FA10` are the same as `Obj_model_set` with model lists at
  0x80190000 and 0x801F2000. They need matching names.
- **No caller found in the C** for `func_80031324`, `func_80030CB8`,
  `func_80030CF0`, `func_80033D80`, `func_80035C90`, `func_80036B40`.
  Their names are guesses.
- **Still unknown:** what story flags 0x2E0 to 0x2EB record, the 16 words
  at `D_800BE438`, which equipment slot is which in `func_8001F5E4`, which
  model `func_8003A744` relights, and the meaning of `D_80097D08`.
- `Game_work.x60` as a meter of good and bad deeds is an inference.

### Old comments that were wrong

Workers were told to check every existing comment. They corrected eleven,
among them: "keeps it around its anchor" (the function only rounds a
position), "tint colours" (they are scales), "light or effect record"
(they are hit spheres), "HUD/menu words" (it is the list of disc files of
each stage), and view "cones" that are ground-plane heading windows.
Comments written while matching cannot be trusted without a second look.

### How the names were checked

The four workers proposed 183 names (functions and data) and 126 rows of
struct fields. Before anything was applied:

- The lead settled the names of the eight object pools, where two workers
  had named the same pools differently
  ([GLOSSARY.md](../docs/readability/GLOSSARY.md)).
- Two reviewers (Opus), who had not seen the workers' reasoning, read the
  body and at least two callers behind each of the other 169 names and
  tried to prove it wrong. 140 stood. 29 were renamed: one group because
  the meaning was wrong (three names said "run a waiting actor" for code
  that removes an actor), two because two workers had picked the same
  name for different functions, the rest for a prefix or a suffix that
  did not fit the sibling names. None was thrown out.
- The reviewers also found 44 one-line descriptions and the comments of
  about 30 functions inexact or wrong, and corrected them. The corrected
  files passed the byte check.

What it cost, in model tokens: the four workers 636,916 for 173 functions
(about 3,700 a function, about four minutes each); the two reviewers
489,496. Together about 6,500 a function. The lead's own tokens were not
measured.

What it bought, measured on the 23 files of the wave: functions without a
comment 16 to 0, with machine-made locals 4 to 1. Names and data names
change only when the register is applied. Raw offsets (23 functions) are
untouched: they wait for the shared object header, for which
`names/fields/claude.csv` now holds the evidence.

### Tool faults met

- `names/` may hold only registers: the names tool reads every `*.csv`
  there. Field evidence lives in `names/fields/`.
- The names tool counts a word in a comment as a name in use. One stage
  comment that already said `Camera_work` had to be reworded before that
  name could be given to `D_800A3958`.
- The readability measure does not find `func_80042044` in `player.c`.
## Wave 2: what the workers found (2026-12-26)

### The player's state machine (player.c)

Read from the tables in the built main program.

- Mode, byte 0x8, table `D_80089F94`: 0 start, 1 play, 2 `func_80041AB0`
  (dead), 3 `func_80041B8C` (held).
- Routine, byte 0x9, step table `D_80089FA4`: 0 stand, 1 slow walk, 2 run,
  3 skating dash, 4 turn, 5 face turn, 6 side-step, 7 jump, 8 run jump and
  landing, 9 side flip, 10 slide off, 11 flinch, 12 knocked down,
  13 ledge, 14 to 20 `func_8003EEC0` to `func_8003F588`.
- Check table `D_80089FF8`, same index, run before the step.
- Old comments that were wrong: `func_8003E6B0` said "dodge roll" and is
  the flinch set by the hit reaction; `func_8003CBF8` said "side-step" and
  walks forward or back; `func_8003E4A8` said "ledge or ladder" and slides
  off floor flagged 0x4000; `func_8003C2D8` said "shadows" and adds hit
  spheres.
- `include/stage_player_move.h` calls 0x134 `keyDash`; it also gates the
  slow walk and the side-step. Its "0x112: which way the body faces" is
  the direction of the run. Which pad button 0x134 is stays unknown.
- `func_8003C07C`: the odd braces mean the position at 0x10 is restored
  only with bit 0x20 or 0x40 set. That is the game's behaviour.

### Drawing (Code800272D0.c, Code8002AB70.c)

- `D_800898D0` is a table of 7 draw routines (80029C18, 8002A160,
  80029C18, 8002A160, 8002AB70, 8002B2C8, 8002BD48), picked by bits 2 to 4
  of an object's first byte. That is why some of them have no C caller.
- Old comments that were wrong: `func_80027678` is a drawing pass, not
  "collision effects"; `func_80028DE0` draws actors, not their shadows;
  `func_80029A38`, `func_80029B10`, `func_80029B94` call draw routines, not
  update handlers, and the last walks the small objects.
- player.c calls 0x168 and 0x169 `tiltX` and `tiltY`. They go to
  `func_8002D004` as picture numbers in a 6-wide sheet of 42 by 51 cells
  (probably the face; not confirmed), so those field names look wrong.
- `Model_Shadow_Trans` is the game's name, but nothing in it makes the
  shadow more see-through than the others. It differs by taking the s16
  at 0x116 off the heading and by not clamping the floor height.
- `func_80029C18` works out a palette shade shift and then overwrites it.
  The C builds to the original bytes, so the game does this.

### Map and background drawing (Code80020A4C.c)

- Old comments that were wrong: `func_80022FD4` sets up the 11 background
  layers (`D_800BBA90`), not "window records"; `func_80023C08` draws the
  two visible lists of floor cells, not font or panel uploads; the
  `func_80023CF0` family is a cell model whose face groups are picked by
  camera side, not space-partition nodes drawn nearest first, and the
  "colour" words in `func_80023E1C`'s family are texture words;
  `func_80024F30` has no off-screen test; `func_800238B4`'s kind 0x33
  records are shots (`D_8009CF88`), not actors.
- Draw table at 0x80089890: `func_80024BAC` and `func_800267AC` index
  `draw[pass][shape >> 31]`, so only columns 0 and 1 can be reached.
  `func_80023CF0`, `func_80024D4C`, `func_80025748`, `func_8002694C` sit in
  column 2 and no other C caller was found.
- `func_8002626C` (a copy of `func_8002466C`) has no C caller.
  `func_800267AC`, `func_80026B04` and the `_26xxx` variants are copies; no
  names were proposed for them.
- `func_8002235C`: a back-facing, one-sided, four-cornered face ends the
  whole loop (`break`), while `func_80021B14` only skips it. It is what
  builds to the original bytes; it may be a fault of the game.
- Unknown: `func_8001782C` (still assembly; takes both visible lists),
  `D_80098824` (suppresses these draws), `D_80097C3C` (cleared by
  `func_80020A40`; no reader found in C).

### Disc reading (cd.c) and the title screen's actors

- Every real call of `func_8001D494` passes (0, 1, 0): stop the streamed
  sound. `func_8001D7E4` does the same job as the game's own
  `Cd_read_wait` (`func_8001D888`).
- Old comments that were wrong: `func_8001D648` only queues a seek and
  does not start playing; `func_80014AC0` loads a motion script, not
  "collision sizes and model data"; `CD_CMD` was said to use commands 1, 4
  and 6 only, and 2 and 7 are used too.
- `include/rock_neo/cd.h` declares `int Cd_read_comb(CD_COMB)`, but cd.c
  defines `void Cd_read_comb(s32)`.
- Possible faults of the game, C left as it is: `func_8001D414` queues a
  voice without setting the end word (no caller found); `func_8001D58C`
  saves the queue head's start and end for repeats, which is the new clip
  only if the queue was empty; control kind 0 never leaves the queue (no
  caller passes it); kind 2 leaves a state that makes a following voice
  skip its read (no caller either).
- `func_80014AC0`, `func_800150E0`, `func_800153CC`, `func_800153EC` and
  `func_80015428` are the title screen's actor show. The routine table at
  0x800808A0, holding only `func_800153EC`, is installed by
  `func_800135DC`.
- Unknown: sector kinds 2 and 6 in the loader have no handling; what the
  blocks at 0x8013B000 hold (kinds 7 and 8).

### Title screen, fades, palettes (Code800133D8.c, Code8001786C.c)

- `func_80017C30` (316 uses) starts a screen fade: 0 to 15 are fades,
  16 to 23 effect or wipe sequences; ignored while one is running.
- `D_8008F168` in `func_800179FC` is `D_800AD168` minus 0x1E000 (indexed
  by CLUT row y), and `D_800B1168` is `D_800AD168` + 0x4000: one pair of
  palette buffers under three symbols.
- The title work at `Code800133D8_work` is declared `s32[3]` in one file
  and `s16` in `Code800133D8.h` and sub_scrn.c, but word [3] is written:
  byte 0xC is the menu cursor. The record is at least 16 bytes.
- `include/rock_neo/game.h` gives `UnkStruc_80098934` `x70[3]` plus `x7C`;
  main.c clears 8 entries there and `func_800137D4` links into entry 4.
- `func_800665FC` is defined `void`, but its caller uses the value that
  comes back from the handler it calls.
- Siblings in ChatGPT's files, for names that sit together: `func_800176A4`
  copies 16-byte blocks and `func_800176DC` 32-byte blocks;
  `func_800175D8` and `func_800175FC` move the stack to the scratchpad and
  back.
- Old comments that were wrong: `func_80017944` does not toggle and covers
  the whole palette copy; `func_800136B8` is the title picture that times
  out to the demo, not an "opening notice"; `func_800137D4` draws the 3D
  scene behind the title.

### Camera (Code80037C50.c, Code8003AD14.c and the files between)

- QUESTION ON WAVE 1: in the scripted camera at `D_800BC730`, "eye" (0x10)
  and "target" (0x70) look swapped. From `func_80037FB4`'s arithmetic the
  first argument of `func_80038324` and `func_800384A4` is the point
  looked AT, and the second argument of `func_800384A4` is where the
  camera stands. `Sce_camera_eye_set` is then misnamed. Settled below.
- `func_80039630` takes a pitch, not a distance; player.c passes a second
  argument that is ignored.
- `func_80039A38` is declared `(void)` but passes its command pointer on
  to `func_800399EC`; player.c declares it with a parameter.
- Looks like faults of the game, kept: the queue head in `func_800399EC`
  never advances (harmless with its one caller); `Swing_Camera2` writes
  its near clamp into delta.z, so the clamp never applies.
- `Game_work` 0x28 to 0x3C count zenny paid (ST06 reaches them as
  `zenny`); old comments said "remaining counts".
- Three empty functions (`func_8003949C`, `func_800394A4`,
  `func_8003BE38`): no call and no pointer to them was found on the disc.

### Sound (sound.c, Code80016FD4.c)

- Most used: `func_8001B314` keys off SPU voices 15 to 23 (sound
  effects); `func_8001B33C` stops all 4 music sequences; `func_8001B2F0`
  keys off one voice; `func_8001A0A8` says whether music slot n plays.
- Nine callees are routines of Sony's sound library, named from their
  assembly: SsSeqStop, SsSepStop, SsUtKeyOffV, SsInit, SsSeqSetVol,
  SsSepSetVol, SsUtReverbOn, SsSetMono, SsSetStereo.
- `include/stage_seq_slot.h`: the field `keep` (offset 5) is "is
  playing"; `func_8001A110` writes SsIsEos into it every frame.
- `func_8001A968` keys every tone layer on the same voice; the local
  `voice` that is incremented only bounds the loop. The C builds to the
  original bytes, so this is the game's behaviour or its fault.
- `func_80019DE0` clears 4 of the 5 sequence file entries that
  `func_8001A238` searches.
- Old comments that were wrong in Code80016FD4.c: the big actor pool was
  called 16-slot (it has 4), player shots an "effect list", shots
  "effects" and effects "objects".

### Player, second half (player.c from func_8003EE68)

- Byte 9 is the action number, 0 to 0x14: `D_80089FF8[n]` is the input
  check, then `D_80089FA4[n]` the action. Actions 0 to 0xE: stand, walk,
  run, dash, turn, spin, side step, standing jump, running jump, side
  flip, step off a drop, stagger, knock-down, ledge grab, aim. Mode 3 is
  script control (stage code sets it), not "knocked out". Who selects
  actions 0xF to 0x14 is unknown.
- The two workers of this file agree on the tables and differ in a few
  words (flinch and stagger; face turn and spin). The reviewer settles
  them.
- Old comments that were wrong: `func_8003F7F0` is walking's input check
  and `func_8003F97C` running's (they were swapped); `func_800414F0`
  pushes nothing, it is a distance test.
- `func_80040B34` has no C caller. `func_80040E9C` is declared `s32` and
  returns nothing on most paths.
- Unknown: what `func_8005D8C4` and `func_8005D938` decide inside
  `func_8004174C` (life is taken only when one is non-zero).

### Small files between the first wave's (27 files)

- Old comments that were wrong: `func_8002D320` copies triangle and quad
  texture coordinates (a change of face), not vertex lists; `func_8002D404`
  returns a texture offset, not a colour word; `func_8002D464` and
  `func_8002D4B8` take from the frame's packet buffer, of which only the
  pointer is in the scratchpad; `func_8002DC84` returns two addresses, not
  two colours; `func_8002DE5C` draws, it does not update effects.
- Byte 6 of an object: bits 0 and 1 enable update and draw (not "flip
  bits").
- QUESTION ON WAVE 1: `names/fields/claude.csv` says a weapon slot at
  player 0x4F4 is "owned; level; 3 upgrades; pad; ammo". player.h
  (`WPN_DATA`) says attack, bullet, dist and repeat levels, and the code
  read here fits player.h. The `Slot_80037534` typedef in Code80036B40.c
  looks wrong too.
- `func_8002DE5C` steps 0x560-byte records from the actor and big actor
  pool bases, which fits neither pool. No caller in the C; likely left
  over from development.
- Some stages call `func_80037BB4(work)` with an object pointer and ignore
  the result (ST03, ST0C, ST19, ST1B); it does nothing there.
- `Code80030604.c` declares its callee `void`, though the one caller
  (ST05) tests the flags it returns.

### Main loop and game routines (main.c, game.c)

- `func_80016160` is game routine 5: it loads the SUPPORT program and runs
  its menu. It was commented as the game-over sequence; game over is
  routines 9 and 10. Who selects routine 10 is unknown.
- `func_80012988` steps with pad 2 up and down, not left and right.
- In `func_800158F0`'s local struct "songOut" and "songIn" were screen
  effect numbers: 0x18 opens the new area, 0x19 closes the old one.
- game.h: `x78[1]` and `x78[2]` hold the stage and area to return to.
  `func_80016D38` is a byte-for-byte copy of `func_80016D0C`.
- `func_8001319C` writes one byte past the current task slot, into the
  next slot's state. No caller in the main program.
- `func_80012E98` and `func_80016D64` are declared as returning a value;
  the first has no return statement.
- Unknown: what stage 0x18 is (`func_80016434`); what the pad record's
  flags at 0x25 and 0x36 mean.

### What the second readers settled (main loop, title, fades)

- `func_80017C30` starts a screen fade or wipe by number: callers read in
  ST01, ST05, ST07, ST0B, ST0E, ST12, ST1B and SUPPORT, and the tables in
  the program. 16 to 23 are wipes that end in black: 16 to 18 are forms of
  sequence 0, 19 to 23 are sequences 1 to 5.
- Game routines 0 to 10 match `Game_main_tbl` as read from the program.
  Disc files 0xCE and 0xCF are SUPPORT and SUPPORT2, 0x19 is GAMEOVER. No
  code was found that sets request 2 (the save menu).
- `func_800169AC` is the fade-to-white game over; `func_80117830` (ST0B)
  and `func_80114F00` (ST17) select it after a message.
- `func_80013E0C` is the title's Options menu: its text was decoded from
  the program (Turn, Free Look, Sound, Map, Lock-On, Close).
- `func_80017734` (assembly) is the palette copy that main calls;
  `func_8001786C` is its twin, which nothing calls.
- `func_80016D0C` tests once whether a fade runs and never waits;
  `func_80016D38` is identical, and `func_80013F60` is the title's twin.

### What the second readers settled (map and model drawing)

- Two words were the wrong way round in the map drawing file. A negative
  cell id is a flat floor tile (`func_80048EA4` returns its level as the
  floor). A positive id is the breakable record at 0x8015C000, which is
  the map block of the first wave's names. The names now say floor for
  the first and block for the second.
- `func_8002C8CC` puts an entry into a queue at `D_800ACE00` (at most
  0x40), and `func_8002CB18` draws and empties it later in the frame:
  callers read in six stages and ARM05R. The game's own
  `Model_Shadow_Trans` is the player's version of the same queueing.
- Checked in the program: `D_800898D0` holds `func_80029C18` at 0 and 2,
  `func_8002A160` at 1 and 3, then `func_8002AB70`, `func_8002B2C8`,
  `func_8002BD48`; the table at 0x80089890 is indexed by `shape >> 31`, so
  its columns 2 and 3 are never reached, and no other call or pointer to
  the four routines of column 2 was found in the program or in the 51
  built stage, weapon and support programs.
- `func_80020A4C` and `func_80020BB4` only mark map blocks; they are drawn
  later. `func_8001782C` (assembly) takes blocks that are in the far list
  out of the near list.

### What the second readers settled (the most-used data)

- `Game_stage_no` is one byte, but ST05, ST08, ST09, ST0E, ST10, ST13,
  ST14, ST19, ST1D and SUPPORT read it as a `u16` together with the area
  number (stage + area * 0x100).
- `Player_pos`, `Player_pos_fixed`, `Area_change_pos` and
  `Player_aim_point` are a vector in some files and the lone x in others,
  so none is called `_x`; their neighbours are `_y` and `_z`.
- 16.16 data ends in `_fixed`, like the functions. `pos_fine` in the
  field evidence should follow when the shared header is written.
- Player 0x428 and 0x438 are where the player is PUT, not a saved copy:
  `func_80041B8C` copies them over the real position every frame while a
  scene holds the player; stages with their own targets write them
  (ST03B, ST05, ST0C, ST17). The first wave's `Pl_move_saved_pos` is
  corrected to `Pl_place_move_by_heading`.
- `D_800C356D` is set to 1 only by `func_800664BC` (new game): the area's
  object list then creates the players and the record's place is not
  used.
- `D_800B5DB0` is the disc read buffer (ten slots of 0x800 bytes); the
  save data only shares it.
- `Talk_work` also carries map-spot and pick-up messages. The rows of
  `Actor_param_tbl` are 16 bytes and their first word is what the object
  scatters (`func_80046B34`).
- Five of the 80 are not main-program data: three belong to ST0C (copies
  in ST0CB and ST0CC are byte-identical) and two to SUPPORT (SUPPORT2 is
  identical).

### What the second readers settled (sound and disc)

- `func_8001D494` queues a control of the streamed XA sound: kind 1 turns
  the CD mix down and pauses the drive, 2 does that and blocks the next
  clip, 3 toggles CD volume, 0 does nothing. Every call found passes
  kind 1. Drive mode 0xC8 and the channel filter show the stream is XA;
  that it is "voice" is not proven (by sector count clips run to about
  313 seconds), so the family is named `Cd_xa_...`.
- The nine names of Sony's sound-library routines were each confirmed
  from the assembly and the library reference (arguments and behaviour).
- AN EXISTING SYMBOL LOOKS WRONG (not changed): `SsUtReverbOff` at
  0x8006B5C4 only calls `_SpuInit(0)`, so it looks like `SpuInit`; the
  real `SsUtReverbOff` looks like `func_800721A4`, which calls
  `SpuSetReverb(0)`. Check before renaming: the name is older than this
  work.
- `func_80019F94` takes a reverb setting index (0 none, 1), not a file
  number; `D_800896D4` holds only 0 or 1. The local called `file` in
  `Sce_stage_load` (scene.c) misleads the same way.
- The eight `_run_all` loops also skip records whose update bit (byte 6,
  bit 0) is clear.

### What the second readers settled (camera and the small files)

- THE SCRIPTED CAMERA. In the record at `D_800BC730`, 0x10 is the point
  looked AT and 0x70 is where the camera stands (used only when byte 8 is
  set); 0x40, 0x44 and 0x48 are heading, pitch and distance, not three
  angles. `func_80037FB4` puts its first argument straight ahead at
  `distance`, and `Sce_camera_start` fills 0x10 from `Camera_work` + 0x48.
  Some stages set a distance near 0, so the camera then stands at the
  0x10 point itself, which is why the first wave read it as the eye. Two
  applied names are corrected: `Sce_camera_eye_set` to
  `Sce_camera_target_set` and `Sce_camera_angle_set` to
  `Sce_camera_orbit_set`. The locals in ST08 `func_80102498` and
  `func_801077AC` carry the same mistake (stage files, not touched).
- In `names/fields/claude.csv`, base `camera` is two records: worker w3's
  rows are the scripted camera at 0x800BC730, worker w4's are
  `Camera_work` at 0x800A3958.
- `func_8002F9EC`: disc headers show 8 area files loading a second model
  list at 0x80190000, against 126 loads at the usual 0x8016C000.
- `func_80037BB4` takes a hit code and `func_80037C14` a block number. A
  routine copied across about ten stages passes its own object to the
  first and ignores the answer.
- `func_800398E0` writes the same byte as the game's own `Swing_Camera2`.
- `func_80037634`: weapon 7 uses the range as a reach and weapon 10 as a
  speed.

### What the second readers settled (the player)

- One vocabulary for the state machine: mode, action, step, side. The
  table is in the glossary. The two workers' halves agreed on the tables
  and differed in eight words.
- The 16 functions that start an action or a shot when the input allows
  end in `_try`; functions that only test end in `_check`.
- `func_8004174C`: life and the total at 0x73 change only while the life
  gauge already shows alarm or life has run out. Life 0 is still alive;
  death is below 0.
- The button at 0x134 is Circle: it gates the slow walk, the side-step
  and the dash, slows the turn and blocks every run start. 0x112 is both
  the run direction and the way the body is turned. 0x449 is invincible,
  not hidden. 0x16A: the debug menu labels 0 HELMET and 1 HAIR.
- `PlayerMovePad` in `include/stage_player_move.h` describes its two pairs
  the wrong way round. Two local typedefs in player.c call byte 9
  `routine` and byte 0xAC `action`; 0xAC is the animation number.
- The comment on `func_8005D8C4` ("releases voice slot 0") is wrong: it
  is the life gauge. The file is in the other lane.
- WAVE 1 CORRECTED: the weapon slot row in the field evidence and the
  typedef in Code80036B40.c (see the glossary).

### Held back

- Six names are for functions that stay assembly and keep their listed
  names, so the names tool refuses them: `func_800175D8` and
  `func_800175FC` (move the stack to the scratchpad and back),
  `func_800176A4` and `func_800176DC` (copy 16-byte and 32-byte blocks),
  `func_80017734` (copies the palette rows flagged as changed),
  `func_800177CC` (clears words, last address included). The C twin of
  the fifth, `func_8001786C`, waits with it.
- No names for the second copies in the map drawing file
  (`func_8002626C`, `func_800267AC`, `func_8002694C`, `func_80026A78`,
  `func_80026B04`) or for the empty functions.

### Wave 2: how it was checked and what it cost

- Ten workers (Sonnet) read the other 71 files, 431 functions, in about
  five minutes each; one more (Opus) worked out the 80 most-used data
  names. The big player file was split between two workers at a function
  boundary and joined by the lead.
- Six second readers (Opus) tried to prove the 474 proposed names wrong:
  363 stood, 99 were renamed, 12 were marked as guesses, none was thrown
  out. They also corrected three names that wave 1 had already applied,
  about 180 one-line descriptions and the comments in 27 files.
- The workers replaced about fifty old comments that were wrong.
- Cost in model tokens: workers 1,877,803, data names 296,792, second
  readers 1,596,450. About 8,000 for each function, against about 6,500
  in wave 1. The lead's own tokens were not measured.
- Every file was byte-checked three times: by the worker on its draft, by
  the lead when the drafts were copied in, and again after the second
  readers' corrections.

### Held back: three data names the assembler step needs spelled as addresses

`D_8015C008` (the model of each map block; proposed `Map_block_models`),
`D_80164004` (the map grid of each area; proposed `Map_area_grids`) and
`D_801F8300` (the slot of the running task; proposed `Task_now`) keep
their address names. The step that stands in for the original assembler
(`tools/verify/patches/maspx.patch`) tells data outside the loaded
program by the spelling of its name: `D_801F8`, `D_8015C`, `D_8013A`,
`D_80164`, `D_800D` and `STAGE_IDX_LOAD_ADDRESS`. For those it writes a
load as `addu $at,REG,$at`; for everything else as `addu $at,$at,REG`.
Under a new name the main program came out one instruction different in
`Map_break_damage` and the staged verification refused the commit.
`./mml names` now refuses such a row. To name these data, that step has
to learn the names from a list instead of from their spelling.

### CORRECTION, later the same day: the three data names are applied

The assembler step now reads `config/regfirst_names.txt` besides the
spellings it knew, and `./mml names` writes a name there when it renames
such a datum. `Map_block_models`, `Map_area_grids` and `Task_now` are in
the register and applied. The section above this one describes the
state before that change.

## Weapon programs (ARM01R to ARM13R): the pilot of reading stage code, 2026-12-26

Two workers read the 78 functions that the twelve weapon programs hold the
first copy of (one took programs 01, 02, 03, 05, 06 and 07, the other 08 to
13). A second reader then read every proposed name against the code. Which
weapon each program is, and the words used in them, are in
`docs/readability/GLOSSARY.md`.

### What the readers found

- Each program is one special weapon, loaded at 0x800D8804. Its number is
  the hex suffix of the program file (shl04 in ARM01R), not the folder's
  number. Player-shot kinds 0x82 to 0x8D of the main program's table all
  enter at 0x800D8804; the kind is 0x80 + weapon.
- Weapon 2's shots are also fired from the shot pool by other code (byte 3
  = 0x40 to 0x42). The stage programs hold a near copy of weapon 2's code
  (ST0C `func_8010A5E0` and others) whose comments call `D_800B56B8` a
  difficulty: it is weapon 2's special level.
- Old comments that were wrong and are corrected: `Hit_capsule_add` and
  `Hit_sphere_add` add attacks and draw nothing (their seventh or ninth
  argument is the attack, not a colour); byte 0xC picks the hit mask, not a
  size; the vacuum pulls, it does not push; ARM11R is not a flame.
- Offsets of the player's record (0x800B51B0) used here: 0x3C8 muzzle of
  the weapon at 0x170, 0x3A8, 0x54 rotation, 0x11C keys held, 0x13C the
  right weapon's key.

### What the second reader settled

- All twelve weapons are identified from the program, not guessed: the
  debug menu's list of 14 names at `D_8008DBF4` is indexed by the weapon
  number at player + 0x170 (`debug.c`), and the file list at `D_80089208`
  and the shot kinds agree.
- `func_80051BAC` queues an object for the test against solid objects (the
  list `func_80051B68` fills; that test pushes out, squeezes and carries),
  not for the attack test. Word 0x7C of the record is a touch with a solid
  object.
- One word, blast, for effect kind 0x80. Weapon 9's own effect is not that
  one and is named after the blade.
- `Weapon3_blast_row_tbl` and its like hold row numbers (3, 0, 1) of the
  main program's size and attack tables, not sizes.
- Two names said the wrong thing and were changed: the beam's map routine
  returns a length and makes sparks (`Weapon13_beam_map_trace`), and the
  blade's routine moves the shot, not the muzzle (`Weapon9_blade_pos_set`).
  Weapon 6's aim is raised by the random part, not lowered.
- ARM09R holds three one-line routines that are the same C as the other
  programs' entry. One name cannot go to three functions of a program, so
  each has its own (`Weapon9_blade_run`, `Weapon9_wave_run`,
  `Weapon9_sprite_run`).
- Still guesses: that weapon 9's flying piece is a wave; weapon 5's modes 2
  and 4 (nothing in the program sets them), its stored distance (no reader
  found) and that effect kind 0x19 is a splash.

### Possible faults of the original (left as they are)

- Weapon 5's first frame frees the homing slot numbered by byte 0xC (the
  owner's id) instead of 0xD. The real slot stays taken until the next
  area, and slot 0 is freed whoever holds it.
- Weapon 5 fills in an effect at address 0 when no effect slot is free
  (stage 0x0B, height -1).
- Weapon 13 hands the hit test words 4 bytes apart but clears and reads
  them 8 apart, so every second capsule's touch is missed. Nothing shows:
  the colour it would set is the one already there.
- Weapon 10 reads weapon 1's attack. Probably a fault.
- Weapon 8 carries on after freeing the shot on a hit, and can free it a
  second time. Harmless.
- Odd, not faults: `W_800D9600` is written and never read;
  `Obj_move_accel_limited` ends by copying three values onto themselves.

### What the pilot cost

- Two readers: 378,768 tokens for 78 readings. `./mml polish carry` wrote
  seven of them into 122 copies, stage programs included.
- One second reader: 295,291 tokens for 93 names. 28 stood, 65 changed
  (most to bring two workers' words into one), none was rejected, 44
  descriptions were corrected, 42 guesses became certain, and 40 rows were
  added (the entry of each program that holds a copy, and tables).
- One reader for the primer on how stage programs are built: 278,456
  tokens.

## Added 2026-12-27: the stage programs ST01 and ST09

Read by eleven workers (Sonnet), one for ST01 and ten for ST09, one or a
few objects each. Every name was read a second time by Opus: one reader
for ST01, seven for ST09.

### Words settled

- The six `s16` that a record points at from 0x78 are the box for the map
  test: `..._body_box`, like `Pl_body_box`. Attacks use spheres. All ten
  workers had written `hit_box`.
- Subtracting life after a hit ends in `_damage_take`.
- `Actor43_shoot`, `_guard`, `_guard_break`, `_hurt`, `_walk` and `_die` are
  modes. The tables under four of them are indexed by byte 9, so their
  entries are actions: `Actor43_act_shoot_turn`.
- An exit record holds the stage at byte 6 and the area at byte 7.
- A scene's step that sets cues going ends in `_cue_start`; the scene itself
  is started by `Sce_event_start`.

### Copies that need names of their own

- The code of actor 0x37 is **actor 0x67** in ST1D. It takes `Actor67_`.
- `Sce_exit_scene_try` is in ST0E, ST14 and ST1A more than once. One name
  cannot go to two functions of a program.
- Event work 0x02 of ST05 has the same one-line entry as ST09's and other
  routines behind it. Do not take ST09's names or comments there.
- `Actor43_mode5` is `Actor43_hurt` in ST13 and ST1A as well.

### For lane chatgpt

- `src/rock_neo/Code8004678C.c`: the comments on `func_80047148` and
  `func_80047228` say a message is shown. Both throw out the pickups an
  object leaves: they hand the drops word of the object's kind (the second
  one from a chosen row) to `func_80046B34`. Six readers met this. Names to
  consider: `Obj_drops_spawn`, `Obj_drops_spawn_row`.
- `src/rock_neo/Code80063F28.c`: `func_8006471C` sets the object parameter
  tables, not "message tables".

### Comments still wrong, outside the functions that were read

- ST01 `func_8010045C` and its many copies: it runs the current cue's own
  routine (second word of the 8-byte cue at 0xA4) with the scene work and
  does nothing once the shot number (byte 8) is 0xFF. "Dead sentinel" and
  the types `ENTITY_WORK` and `ENTITY_FUNCS` are wrong.
- ST09: the comments above the types before `Actor04_act0`, `Actor04_act4`,
  `Actor04_free` and `Actor13_r1_free`; "Mode check:" above actor 0x37's
  wait routine; two field notes in the types above its play routine (0x08 is
  the sight probe; the three bytes at 0x64 are colour levels); "retire" and
  "carried object" on the small objects' modes 2, 3 and 5.

### Possible faults of the original (left as they are)

Confirmed in the disc's bytes:

- Actor 0x04's action pick has a case without a break: it stores 0 and then
  0x10, so the actor never walks straight.
- Actor 0x0E's init tests `i == 0` in its clean-up. If the first effect is
  missing it frees a pointer that is not set yet; if a later one is missing
  the ones already taken leak.
- Event work 0x02 of ST09 advances byte 4 and picks its mode by byte 8, so
  it stays in mode 0 and its blocks never move. Nothing was found that
  creates it.

From reading the C only:

- Shot 0x06 in stage 0x0B frees a stage shot with `Pl_shot_free`, and fills
  in an effect when no slot was free.
- Actor 0x43 never clears flags 8 and 0x10, so after one knock-down from the
  front all later ones look the same.
- Actor 0x37 starts its jump action at step 0 when it walks off a drop, so it
  leaps before it falls; and its action 2 can leave a step with timer 0,
  which wraps.
- Small object 0x00 never shortens its watch list.
- Small object 0x01 ends its closing at 15/16 of the width. Harmless.

### What it cost

- ST01: 141,469 tokens for the reading, 170,082 for the second one.
- ST09: 1,339,810 tokens for 196 readings by ten workers, 1,244,156 for the
  second reading of 204 names by seven. The workers took under three
  minutes side by side, the second readers about four.
- Small packets cost more a reading than the pilot's: every worker reads the
  four pages first.

## Added 2026-12-27: the rest of the main program, and every stage program

The owner gave ChatGPT's half to this lane, so this round read all that was
left: the rest of the main program, ST00 to ST1E and SUPPORT. One copy of
each function was read by a first reader and checked by a second one, and
the comment and names were carried to the same code elsewhere.

### Words settled

- `Sce_cue_run` runs the current cue of a scene. In a program with several
  scenes each has its own `SceneNN_cue_run`. A cue routine is
  `SceneNN_cue_S_P`: shot and part as the cue list on the disc has them. A
  cue used twice for one shot and part ends in `b`.
- Scene steps: `_cue_start`, `_cue_run`, `_end`.
- `Sce_actor_set_spawn`, `_remove`, `_remove_one`: the numbered sets of
  actors a stage puts down. `Sce_task_start` and `Sce_task_slots`: the eight
  small tasks beside a scene.
- `face_a` and `face_b`: the two animated texture tracks of a face. Which is
  eyes and which is mouth was not settled.
- Area routines: `StNN_areaM_phaseP_run` by story phase, and
  `StNN_areaM_prep_run` for the one `Stage_event_check` runs first.
- `StNN_exit_locks_set` opens and shuts a stage's exits from story flags.
- A box at 0x10 of an object is its `_examine_box` (the player's examine
  button reads it); a box at 0x78 is its `_body_box`.
- What a table indexed by byte 3 enters is `KindNN_vN_main`.
- Townspeople: `Npc_act_WORD_STEP`. The nine actions are the same machine
  code in 24 programs.
- `Pl_shield_*` is the life shield; `Hud_stage_gauge_*` the gauge a stage
  shows for a boss or a boat (`Game_work` 0x5C and 0x5E).
- `Area_map_*` is the map, small or full screen. `Game_logo_*` is a small
  sprite player that the logo and the menus share.
- An empty function in a stage program says only "Does nothing.": its
  comment goes to every other empty body.

### What went wrong, and what caught it

- An old comment about one actor's "Action 7" had spread to more than 200
  empty functions, because the carrying tool sees equal bodies as copies.
- A carried comment can name the wrong kind. After the last carry a script
  compared each comment's kind numbers with the kind tables and found 57
  such comments, all corrected.
- A name can spread in the same way: small object 0x17 of ST0E is 0x27 in
  ST13 and 0x2D in ST14. Such copies have rows of their own in
  `names/lead.csv`, and the names the second readers held back are in
  `names/tables.csv`, whose names never go to a copy.

### Still open

- Header words found misleading and not edited: `stage_scene_face_8011ec1c.h`
  (eyes and mouth swapped), `moji.h` `xB8` and `xBA` (pad held and pressed,
  not a draw mode), `stage_support_menu.h` `eye` (the camera's target) and
  `x94`/`x9C`, `stage_glint_size.h` width and height (growth speed and
  acceleration), `stage_big_enemy_8010556c.h` armor (the two guns' life).
- Local names that say the wrong thing: `time` in event work 0x08's play
  routine (the lowest block life), `hand` and `hand_id` in ST1D (rear
  segments of the boss), `vent_effect` and `cloud` in ST19.
- Names marked `guess` in the register.

### Faults of the original game (left as they are)

The second readers confirmed these in the code; where they looked at the
machine code on the disc the entry says so. None was seen in a run of the
game. Function names are the ones from before this round's names were
applied: `grep` the old name in `names/*.csv` to find the new one.

#### Main program

- func_80059660: the colour test reads script[3] (the next command) where
  the read pass reads script2[2]; the chosen equipped slot loses its colour
  (byte before the command) after one frame. Scripts 0x7 and 0x23 of
  SUB_KEY.BIN have 0x89 at that place.
- func_8005FBB4: opens the yes or no question about the support car (message
  0x4C) and does not wait for or read the answer (no test of Moji_flag
  0x40000000 as its sister routines have); the reply replaces the question
  on the next frame and the car comes unasked.
- func_8004BDC8 shape 14 (pyramid): face 0 computes the room as high x minus
  the z position and face 2 as z plus high z; whether the body stands on the
  face or is pushed off it then depends on where in the world the block
  lies.
- func_8004BDC8 shapes 0x51 and 0x52: the reach uses body box x1 and z0 (the
  sides of shape 0x21) instead of x0 and z1; harmless while the body box is
  symmetric.
- func_8004F150: the low z limit has its comparison reversed; low z goes to
  the edge of the whole box whenever it is inside it. No effect seen: the
  push-out has no case for shapes 0x70 and up.
- func_800514FC: the body box y values are taken off the trigger slab twice
  (here and in func_8004A060); triggers fire over twice the body's reach up
  and down.
- func_800514FC: the footprint test is called without the shape (the
  register holds 0x1F8000C0; machine code read); trigger slabs of shapes
  0x25 0x35 0x45 0x55 are shifted the wrong way.
- func_8004AF28: the height of a slab is worked out and never compared with
  the position; a steep slab flagged 0x4000 above or below a grounded player
  starts the slide.
- func_800497CC: trigger slabs are not left out as they are in
  func_80049C54; the ledge test can take the box of a trigger for a wall.
- func_8004B1E0: stops at the first neighbour outside the grid; at the x
  border of a map the z neighbour is not tested.
- func_8004AE88: each range tests the part of the direction that the mirror
  keeps; angles that point at the wall can be left alone. No effect: nothing
  calls it.
- Game_logo_kill: with a negative id it ORs each slot's locked byte into its
  own loop counter, so the test after the loop is always true; flag 2 is
  sent even when no slot was locked, and a locked slot 0 or 2 makes the loop
  skip a count.
- func_80064D74 and func_80064EA4: when write() or read() fails they return
  without close(), so the file handle stays open.
- func_80064F8C: the result of format() is not tested; if format fails with
  the card still in, the menu shows "Format complete" and goes back to the
  scan.
- func_80053158, func_8005331C and func_800534E0: they look only at the
  carrier's present x and y angles, so its last turn back to 0, or a turn
  about z alone, does not move the rider's position.
- func_800534E0: the "has it turned" test compares a value of 0 to 0xFFF
  with a negated one, so it is true for every angle that is not 0; only time
  is lost.
- Weapon7_pickups_pull (ARM07R): tests a pulled pickup (kind 0x87) against
  the map with D_8008A310, the box table of effect 0x86, not D_8008A618; the
  box is 6 to 12 units half wide instead of 9 to 24, so a pulled pickup can
  sink into walls.
- func_800477A0 (effect 0x88 variants 0 and 3): once the size is 0xFF or
  less the brightness is size minus 0x64 and is not held to 0x80, so the
  explosion jumps from 0x80 to about 0x9B as its fade starts; effect 0x80
  has a corrected formula.
- func_80047354 (effect 0x88): works out the distance to the player and
  never uses it; no visible effect.
- func_8005D8C4 (Pl_shield_drop_try): during the 6 frames in which the life
  shield comes back (state 3) it calls func_8005D4F8, which acts only from
  state 0, and returns 1; a hit landing then does not drop the shield.

#### ST00

- func_80105D10 (actor 0x19 action pick; ST09 func_80109BB8 is the same): no
  break after the straight-walk case. At 0x80105DD0 `sh $zero,0x66($a0)` is
  followed by a jump to the shared store with 0x10 in $v0. The 6 in 16 meant
  for a straight walk become a curve of 0x10 a frame, so it curves that way
  9 times in 16 and the other way 3 in 16.
- Big_actor02_init: when a Shot_alloc fails it frees itself and carries on
  setting itself up; when the second fails it also frees the first arm
  without a test, and that pointer may be 0.
- Big_actor02_mode4: draws the shadow and adds the hit sphere, and
  Big_actor02_main then does both again, so variant 0 has two of each every
  frame.
- Actor1F_play: takes damage only with work flag 2, and nothing in the
  actor's own code sets it (init writes 0x2C), so its damage routine is
  never run.
- func_8010C6B8 (ST00; copy func_80102ADC in ST02): after a jump back the
  entry jumped to is not shown again, so a looping face script drops its
  first cell on every later round (script 11 of the second track: cell 11 is
  replaced by a longer cell 13). Routines 2 and 3 of the same actor hold a
  corrected form.
- func_8011974C with Eve_work03_play, Eve_work03_mode2 and Eve_work04_play
  (and the copies in 16 programs): the end of a palette animation is tested
  with "frame count equals length", but the routine is only called when the
  count is already past it. A list that ends in -1 is never closed: it holds
  its last colours and its event work slot.
- func_80116ED4, func_80117094, func_80117970: the result of Effect_alloc is
  used without a test. With all effect slots taken they write the new
  particle's fields from address 0 on.
- Shot06_init (ST00): an object at rest at once is given mode 3 and the
  increment at the end makes it 4; mode 4 never bursts or frees it and
  ignores hits, so it lies there for good.
- func_8010FDD4 (ST00; same code in ST0B, the stage it tests for): in stage
  0x0B at height -1 a stage shot is freed with Pl_shot_free; its own slot is
  never given back.
- func_8010FDD4 and Effect19_fill (ST00): when no effect slot is free
  Effect19_fill is still called with a null pointer and writes to addresses
  0 to 0x3F.
- Small_obj05_act1 (ST00): the swelling scale D_8011CB08 grows by 0xB4 with
  each broken container and is never set back, so each later one swells a
  little more until the stage is loaded again.
- func_80112D14 (ST00): with byte 0xC set it frees a small object with
  Effect_free, so the small object slot is not given back and an effect slot
  may be freed instead. No C on these lists sets the byte.
- func_80116BB8 (ST00): when no effect slot is free on the frame its count
  is 8 the count is not restarted, so the emitter is silent until the byte
  wraps round.

#### ST02

- func_8010636C and func_8010644C (event work 0x06, variants 2 and 3): the
  hold times come from their own strips but the cell from variant 1's strip;
  their own cells (0 1 2 3 4 and 0 1 2 3 4 2 0 3 1) are never read, so they
  show 0 1 0 1 2 and 0 1 0 1 2 1 0 1 2.
- func_80100830 (scene 4, shot 3 part 2): writes z twice and never x; no
  effect, because the first value is the x the actor already has.
- func_801018DC (scene 4, shot 20): clears the draw bit of slot 1 three
  times; slots 0 and 4, shown in shot 19, are not hidden by it.
- func_80101CC0 (scene 4): ending the shake resets only the vertical camera
  offset, so after the sideways shake the view can stay 1 unit to the side.

#### ST03

- func_80113A30 (event work 0x10): the timer of every step is reloaded from
  the script's first pair, so the step times on the disc (1 3 6 1 and 1 6 3
  1) are ignored and every step lasts 1 frame.
- Actor62_mode6 (hurt): func_8004AC8C turns a world x/y/z velocity, but gets
  the actor's forward/rise/side speeds; an x-side wall sets the sign of the
  forward speed whatever the heading, a z-side wall alone does nothing, and
  a corner stops it.
- func_8010C0B4 (actor 0x10): looks at hit bits 0x1000 and 0x2000 (floor and
  head), not the wall bits 0x100 to 0x800 that actor 0x62 uses, so touching
  a wall does not by itself change the turn.
- func_8010C5F4 (actor 0x10 routine 1): s16 height against an unsigned
  limit, so with the limit negative any y of 0 or more counts as above it
  and the actor is freed at once.
- func_8011137C (Shot11_path_act_turn): compares the whole turn (0xE6) with
  its half (0xE8) and neither changes while turning; the speed-up arm never
  runs so it only slows down in a turn.
- Shot1A_init: lifting the object to 0x82 above the floor stores +0x82 at
  0xE0 where up is negative; the wait action then puts it 0x82 below the
  floor height until it chases.
- Shot15_main: passes three arguments to func_80051B68, which stores a
  fourth; the size word is whatever is left in a3.
- func_80106880 (Actor00_act_hurt): never sets step 2, so step 1 falls into
  step 2 and the timer is counted twice a frame; the reaction lasts about
  half as long. This code is not reached in ST03 or ST05.
- func_80105360 / func_80105694 (Actor00_init / _play): byte 0xC stays set
  when Shot_alloc fails, so play writes the carried position through a null
  pointer. Not reached in ST03 or ST05.
- func_80104364 (Scene1F_step0): if no actor of kind 9 routine 2 is live,
  the scene keeps a pointer one record past the actor pool.

#### ST04 ST05

- func_8010207C (ST04; same code in ST09 func_80100D14): accepts an object
  of the shot pool but calls it through the actor kind table (0x1F800058)
  with byte 4 as routine; it would run a wrong routine. No actor set of ST04
  holds a shot, so there it never happens. The ST03 and ST05 versions use
  the right table.
- func_80106098 (ST05; same code in ST06): after the loop over eight slots
  it clears one more flags byte, 1 byte past the array. In ST05 that byte is
  D_80137E78, for which no reader is known; harmless.
- func_80104FFC (ST05): step 5 waits for flag 0x60D but clears 0x60C, so
  0x60D stays set. No later step of this task tests 0x60D; no visible effect
  found.
- Shot01_play (ST05 and its same-code copies; ST0C and ST11 have another
  version, not read): after Shot_free (time over or height 0 reached) it
  still adds the hit sphere and tests the map in the same frame, so the shot
  can hit once more after it is freed.

#### ST05

- Actor0C_r6_mode2 (ST05): calls Big_actor_free (jal 0x8003187C at
  0x80110B80) for a record of the small actor pool. Scene 6 spawns three of
  these (entries 0x8012E838, 0x8012E84C, 0x8012E860, class 0x20) and
  func_801020B4 sends them to mode 2. The index worked out from the wrong
  pool gives a bit between 11 and 21 for all 16 slots, which the big actor
  mask removes: only byte 0 is cleared, no big actor is freed by mistake,
  and the three actor slots stay taken until the whole pool is freed
  (Actor_free on every live slot) or cleared.
- Actor00_r1_act3 and Actor00_r6_act3 (ST05): step 0 writes speed -0x100 and
  rise 0x300 and overwrites both a few lines on; no effect.
- func_80119D90 (actor 0x32; copy in ST0B): heading minus bearing is not
  wrapped to 12 bits; the facing test fails when the two lie on either side
  of heading 0, and the turn then goes on until its time is up.
- func_8011986C (actor 0x32; copy in ST0B): the sound's place is taken from
  the second shot even when only the first got a slot; it is then read
  through a null pointer.
- Actor32_act3 step 4: with no free effect slot the sound's place is still
  taken from the effect; it is read through a null pointer.
- Actor32_act3 step 4: wreck->fixed.y -= 0xC8 is overwritten a few lines
  later; it has no effect.
- func_8011CC64 (big actor 0x00): with no free effect slot the distance and
  the map are tested at address 0x24 instead of the blast's point; the line
  can end at the wrong time.
- Big_actor09_r5_mode3: step 2 adds 2 to the step, so the second turning leg
  (step 3) never runs.
- func_801079D0: step 0xFF set for the third group is overwritten with 0 at
  once and case 0xFF is never reached; no visible effect.
- func_80100E08 (scene 5 cue): scene byte 0xA is both the mouth list
  position and the skip/freed flags. A skip taken at positions 17 to 31 or
  49 to 55 (odd) finds bit 0x10 set, so the end step does not free the slot
  0 big actor; below 32 it also frees the slot 1 actor a second time.
  Unskipped, the last position (44) keeps bit 0x20 by luck.
- func_801019DC (scene 6): saves the two camera mix bytes (0x800A395A,
  0x800A395B) into the scene and zeroes the saved copies a few lines on, so
  the closing step "restores" 0 and view mixing is off after the scene.
- func_80101C24 (scene 6 end): writes offsets 0xB0 and 0x6E of the new big
  actor and passes it on even if Big_actor_alloc returned NULL. Latent: all
  big actors were freed the step before.
- Big_actor09_r7_mode5: on odd frames the 16.16 height drops by 6.5 but the
  s16 height by 3, so the two drift apart over the 40 frames. No visible
  effect was traced.
- ST05 func_80126160 (Shot22 break step 3): the three spawns stand before
  Effect_alloc and the step only moves on if it succeeds; with the effect
  pool full the two actors and the case and the other actor are spawned
  again every frame.
- ST05 func_801267B0 (Shot22 effect): the test `d >> 4` is zero only for 0
  to 15; a player 1 to 15 units on the negative side moves the puff by -100
  while one 0 to 15 units on the positive side moves it by 0 to 15.
- ST05 Small_obj1D_init: a failed Shot_alloc is skipped but the car still
  counts; its slot byte and pointer keep old values so the later routines
  read and the free routine frees a slot that is not the set's.

#### ST06

- Small_obj13_mode2 (ST06): when a member asks to be removed and holds no
  partner, link->other is NULL and is still written through
  (other->link.other = NULL): it stores 0 at address 0x328. No effect seen,
  only read in the C.
- Eve_work08_init / _free: made while flag 0x640 is on it goes to mode 2 at
  once, and _free then frees six effect pointers this run never stored
  (stale, or zero as on the disc). That the game reaches this was not shown.
- func_80106618 (scene 0x1A, player's routine): adds 0x64 to the 16.16 X of
  the place, under 0.002 units; no visible effect. 100 units was probably
  meant.
- Big_actor0D_r1_act5: step 1 can go straight to the climb (step 3) without
  setting the timer at 0x444 to 0x10 or turning the part spheres on; the
  climb then runs on what the last action left there (up to 0x3F from the
  chase action), so its length is wrong and it can read past the 64-entry
  sine table.

#### ST06 ST07

- Shot00_play (homing shot): the object-hit path frees the shot but does not
  return; the freed shot still moves, adds its hit sphere and queues its
  trail in that frame.
- func_8011EEBC (shot 0x0F, damage): both arms of the z jitter add; the
  blasts are never moved toward -z, as they are for x.
- Small_obj13_mode2 (actor group): a member that asks to be removed while
  tied to no partner (every kind 0x20 actor that was dropped or placed) goes
  through a null pointer; the original writes 0 to address 0x328.
- func_80119C8C (same group, probably a fault): with one member already
  patrolling and fewer than three counted, the mask is overwritten and
  leaves that member out (its distance counts as 0), so it is told to
  attack.

#### ST07 ST08

- ST07 func_801043F8 (small object 0x14 action 1): the end of the downward
  rock sets the timer to 5 but the step to 0, never to 4 (the pause); the
  second pause does not happen and the angle jumps from -0xC0 to 0x40.
- ST07 Actor0B_r22_mode2 and Actor2B_r22_mode2: they give a record of the
  actor pool to Big_actor_free; when one is removed this way it is marked
  empty but its slot is not released in the actor pool, and the big actor
  slot bit is worked out from an address outside that pool.
- ST08 func_80107FF8: with no live actor of kind 0x50 it returns the address
  past the actor pool; actor 0x4A routine 1 uses the result untested.
- ST08 Eve_work12_init: sets five timers where two are used; the other three
  are read with timer bytes as indexes. No visible effect found.

#### ST08 ST0A

- ST0A Actor00_r6_act2 (func_801043F8): the shot pointer is used without a
  test when Shot_alloc returned 0; steps 0 and 1 then write a position
  through a null pointer, into low memory, for about 11 frames.
- ST0A Actor0B_main: the climb speed (0x46) is limited by testing the
  forward speed (0x44), which stops at 0xC and never reaches 0x18; the climb
  speeds up for as long as the actor lives.
- ST0A Actor33_act1 (func_801099DC), variant 1: when the body does not turn,
  the sound counter is set to 0 and then tested, so sound 0xDB is asked for
  every frame; while it turns, the counter runs twice a frame.
- ST0A Actor33_act3 (func_8010A02C): the second shot needs body byte 0x52 to
  be 0, but the only caller sets it to 3 and nothing lowers it; the repeat
  never happens.
- ST0A func_8010B548 (actor 0x3B, gun pitch): an angle of exactly 0xFFF is
  in neither half (tests are < 0xFFF), so the 0x20 limit is skipped for it,
  or the pitch is not stepped at all.

#### ST0A

- ST0A Big_actor01_r1_act3: when Actor_alloc finds no slot nothing is sent,
  but step 4 still waits for the sent actor's 0x2 bit in byte 0xF; the robot
  stays in the action with its hatch open until it dies.
- ST0A func_8010EF3C and Big_actor01_r1_play: the results of func_80113C4C
  are not tested; with no effect slot free the play mode writes three s16
  through a null pointer (address 0x1C) every frame.
- ST0A Big_actor01_r1_free: writes 2 to byte 0xA of the two effects, but
  effect 0x00 closes on byte 8 == 2, so they would never close when this
  mode runs.
- ST0A func_8010EF3C: starts action 10 without releasing a shot held by
  action 1 or 11; the next shot overwrites the pointer and the old one stays
  hanging in the air.
- ST0A func_8010EF3C: starting action 10 in the middle of action 2 or 7
  leaves the arm sphere flags 0x20/0x40 on, so the arms go on hitting until
  the next swing ends.
- ST0A func_8010FBD0: the emitter pointer is not tested; with no actor slot
  free it writes 0x3F to address 0xC.

#### ST0B

- Big_actor0C_r1_act1 (ST0B func_80105790): the slow-down tests speed != 0
  but subtracts 0x20 while the speed-up adds 0x10; from an odd multiple of
  0x10 it skips 0 and the big actor backs away faster and faster until it is
  far again.
- Effect10_init (ST0B): variant 1 never sets the height at 0x36 and
  Effect_alloc does not clear it; Effect10_play tests it for every variant,
  so a negative value left by the slot's last user frees the effect on its
  first frame.
- Actor32_r2_act2 (ST0B): when Effect_alloc fails in step 2, Sound_call2
  still gets the address of a field of the NULL record; the sound is placed
  by whatever lies there.
- Actor32_r4_main (ST0B): for byte 0xC above 0 the height step by byte 0xE
  is overwritten by the bob in the same frame, so it has no effect.
- Effect19_fill (ST0B; only caller func_801112BC, a thrown player shot
  landing at y -1 in stage 0x0B): it stores the place at 0x38, but effect
  0x19 plays and is drawn from the place at 0x1C (flag bit 2 is never set)
  and Effect_alloc does not clear 0x1C, so the effect appears wherever the
  slot's last user left it. Read from the code, not seen running.
- Scene27_setup (func_80118C34, ST0B): spawns ten entries from a table that
  has three; the other seven are bytes of the camera script. None has a
  class that Sce_actor_alloc knows, so nothing is spawned and no slot is
  overwritten: no visible effect.

#### ST0C ST0D ST0E ST11

- func_8010189C (ST0C scene 0x18 set-up; twin of func_80118C34 in ST0B):
  spawns ten scene entries from a table of three; entries 3 to 9 are camera
  script. Their class bytes (01 00 10 00 00 00 00) match no pool so nothing
  is spawned.
- func_8010AE10 (Effect05_emit; ST0C ST00): does not test Effect_alloc for
  0; with the effect pool full it writes a particle at address 0.
- func_8010C968 (Small_obj2C list spawn; ST0E): `skip` is cleared only by an
  entry that is not an actor, so actors right after a left-out kind 0x35 are
  left out too. No list of ST0E has such a pair, so it does nothing there.
- func_80106350 (Actor10_r1_play; ST0C): goes on moving and animating the
  actor after freeing it. Nothing reaches the function in this program.
- Actor33_act3 (ST0C): the branch that fires again is dead: it needs record
  0x52 to be 0 and the only writer (func_80107640) sets 3.

#### ST0E

- Shot1B_main (shot 0x1B): copies the angles at 0x54 to 0x5C and only then
  compares the two, so the test is never true and byte 0xC is never set
  there.
- func_80108820 and func_80108980 (shot 0x1E): the live count of actor 0x3E
  goes up even when func_80108A44 found no free actor slot; nothing takes
  such a count back, so after enough failures fewer than eight (in the end
  none) are released until the stage program is loaded again.
- func_80107DE0 (shot 0x1C): the branch for a hit while rocking needs last
  frame's angle to be 0x1000 or more, but that angle is masked to 12 bits,
  so it can never run. Nor can the rocking action: the shot has 1 life and
  any front damage fells it.
- Small_obj16_free: frees seven effects from a table without checking them.
  Small_obj16_init leaves an entry as it was when no effect slot was free,
  so the free then gets a null or an old pointer: a null makes Effect_free
  write outside its bit words and to address 0, an old one can free an
  effect that belongs to something else.

#### ST0F ST10 ST12 ST1C ST13

- ST12 func_801018E8 (small object 0x20): step 20 lowers Y by 2 a frame but
  its stop test is "Y >= 0x96" (its mirror steps test "< -0x95"). The scene
  starts it at Y 0, so it never rests and keeps moving until the scene ends.
- ST13 func_80113910 (scene 0x38, shot 1): the face scripts are started on
  frame 1 of the cue but stepped on frame 0 too; on a first play both script
  pointers are still 0, so the player's face numbers come from low memory
  for one frame.
- ST10 Actor10_r1_play (also in the ST03 list): a signed height is tested
  against an unsigned limit, so with a negative limit any y of 0 or more
  frees the actor at once.

#### ST14 ST15

- Big_actor17_play: the sixth limit of D_80115DE4 is 4000000 again (after
  6250000; disc read), so the distance band jumps from 3 to 5 and value 4
  never occurs; the charge speed skips a level.
- func_8010F7BC (big actor 0x17, end of the jump home): if no effect slot
  was free on landing, the pointer at 0x574 is 0 and the routine reads
  address 0 each frame; unless that byte is 0 the actor never walks again.
- func_8010EFF8 (big actor 0x17): writes the floor height to prevFixed.y
  where the same code of actor 0x3D writes fixed.y; prevFixed is overwritten
  next frame, so the 16.16 height is not corrected.
- Eve_work17_act0: with story flag 0x531, 0x532 or 0x533 set, check 1 sets
  byte 0xD every frame even after its message was shown, so later messages
  skip the second zone test.
- Eve_work17_init / Eve_work17_act0: once bit 4 is set (flag 0x5D at init,
  or message 4 shown) the mask can never equal 0x6F, so the work stays until
  the area is left.

#### ST17

- ST17 func_80104900 (shot pair of actor 0x32 routine 3): when the first
  shot is made and the shot pool is full for the second, it calls
  Sound_call2 with the second pointer (null) + 0x14, so the sound takes its
  position from low memory.
- ST17 func_80104B34 and the four spark drawers func_80106848 func_801068EC
  func_801069BC func_80106AA0: the result of Sprite_queue_alloc is not
  tested; it is 0 once 256 packets are queued, and the sprite's words are
  then written to addresses 4 to 0x27.
- Big_actor12_r1_main: moves the s16 z by -0x18 but then writes fixed.x from
  pos.x; fixed.z is never updated and goes stale (func_8010C6DC does the
  same move and writes fixed.z).
- func_8010E164: when no effect slot is free, a newly broken part 3 to 8 is
  still marked as handled, so it is never hidden and gets no blast; it stays
  visible while broken.
- Effect12_main: does not test the result of Sprite_queue_alloc, which is 0
  once 256 sprites are queued in a frame; it would then write through
  address 0. Whether 256 is ever reached was not measured.

#### ST17 ST19

- ST17 func_8010B68C: calls func_80105530 with five of its six arguments;
  the last (sets or clears bit 0x20 of the emitter's byte 6) is whatever
  lies on the stack.
- ST17 func_8010B968: distance level 1 (up to 0x53EC60) is always
  overwritten by the next test (up to 0x557300); the second spread angle is
  never used.
- ST19 func_801128E8: its actions for frame 0x190 never start because its
  cue lasts 200 frames; no effect, the next cue starts the same actions.
- ST17 func_801172C0: writes through scene slot 1, whose big actor shot 1
  freed; only slot 0 was filled again. That the record is the reused one is
  likely (lowest free slot is taken) but not proven.

#### ST19

- func_80107040 (actor 0x41): gives Map_hit_life_get the actor pointer
  instead of the map hit code; the answer is not used so nothing goes wrong.
- func_8010601C, Actor41_act1, Actor41_act7 (actor 0x41): with no free shot
  slot the effect 0x0F still copies its position from the shot pointer,
  which is 0, so it appears at a meaningless place.
- Actor41_init: with no free actor slot it still reads byte 1 of the rider
  (address 1) as the rider's id, and later code works on whatever record
  that id names.
- Actor40_act0 and func_80104124 (actor 0x40): share the word at 0x334. The
  turn request sets it to 0, so the homing attack starts on the next frame
  whatever was left of its delay, and the table of growing turn rates is
  never run through for variant 0.
- func_80111458 (scene 0x41 cue shot 2), the 16.16 place Z of the player
  (+0x430) is set from the place X (+0x438) instead of the place Z (+0x43C),
  so from frame 0x33 the player's 16.16 Z disagrees with the s16 Z that is
  moved; no visible effect was traced

#### ST1A

- func_80110CF4 (actor 0x57 variant 1 attack pick; ST1D func_8010C5EC is the
  same): the second test is (roll & 7) < 0xA (andi 7; sltiu 0xA on the
  disc), always true, so attack 3 (the lobbed volleys) is never picked;
  variant 1 uses attack 1 in 5 of 16 and attack 2 in 11 of 16.
- Actor57_play / Actor57_act4 (ST1A and ST1D): a heavy hit sets flag 4 and
  action 4, and only action 4 clears the flag. If the last frame's map test
  met a wall (0xF00), the wall test a few lines on replaces action 4 by
  action 1 in the same frame. Flag 4 then stays set and no later hit can
  stagger that actor again.
- func_8011C080 (ST1A): the total leaves out the weight of an action already
  picked three times in a row, but the draw walks the unfiltered weights
  (the filtered copy D_80132ED4 is written and never read; seen in the
  machine code). The barred action can still come up and later entries lose
  chance; with chase barred while the chase/jump list (8 8 0 0 0) is in use,
  chase is always picked.
- func_8011BD08 and func_8011BDD8 (ST1A): the piece of joint 0xB is reached
  as the joint 6 piece's record + 268 bytes, not by the fourth pointer (seen
  in the machine code). Right only when the two shots got neighbouring pool
  slots, which they do unless the pool has a hole at set-up; otherwise the
  second beam gets the wrong owner id and the charge is drawn at the wrong
  place.
- func_80103ECC (ST1A): no break after case 0x2D (the code at 0x801041A4
  runs straight on into the next case), so two tiles are thrown at frame
  0x2D of the cue: its own and a second copy of the one for frame 0x41. Only
  looks.
- func_8011ED6C (big actor 0x16): the death test is life < damage; a hit
  equal to the life left leaves 0 life and the fight goes on until the next
  hit.
- Big_actor16_act6: the glow (effect 0x1D variant 3) is freed only in step
  3. If the boss dies in step 2 or early in step 3 nothing in the boss's
  code frees it, and the effect never ends by itself.
- Big_actor16_act6 step 1: when no effect slot is free the pointer at 0x510
  is NULL and steps 2 and 3 write through it.
- Big_actor16_act5 steps 1 and 3: when no shot slot is free the pointer at
  0x518 keeps its old value and step 3 writes byte 0xC of that old record
  (or of NULL).
- Effect1D_play: the burst's attack is 0x20 higher when the difficulty is
  BELOW 2, the reverse of this boss's other attack tables (that it is a
  mistake is a guess).
- func_801022DC: the random index is 0 to 7 for rows of 7 bytes. Harmless:
  on the disc the extra byte is 0x90 for level 0 (already in that row) and 0
  (no flash) for levels 1 and 2.
- ST1A func_80121418 with func_801218D0 (shot 0x30; the beam): capsule i is
  given the hit record at 0xCC + 4 * i (disc code 0x80121564: sll 2;
  0x801216BC the same), but a record is two words and both the clearing (sll
  3 at 0x80121480 and 0x801215CC) and the test (sll 3 at 0x801218FC) step 8
  bytes. Records overlap, and the test reads capsules 0, 2, 4, 6 only: a
  beam touching something with an odd capsule alone does not brighten. What
  the target takes is written to the target's own record and is not
  affected.
- Shot34_act3 (ST1A): on reappearing (steps 3 and 4) it shifts the old 16.16
  position at 0x1C left by 16 again instead of taking the new position from
  0x14: the 16.16 words are wrong for a few frames. No visible effect found:
  the play routine rewrites x and z each frame and all three after the
  action ends; and the shown position is 0x14.

#### ST1A SUPPORT

- Big_actor06_r6_main (ST1A): step 6 has a face change (first list 4) at cue
  time 240, but time 198 in the same step already goes on to step 7, which
  is idle. The change never happens.

#### ST1B ST1E

- ST1E Shot38_main: tests byte 8 for 0 but adds 1 to byte 9, so the
  first-frame part (model, colour) runs every frame. The only spawner
  (func_80101930) has no caller, so it is never seen.
- ST1B func_80101C00 (scene 0x48): spawns 7 entries from a list of 6; the
  seventh is read from the cue list behind it. Its class byte is 1, which
  Sce_actor_alloc ignores, so nothing happens.
- ST1B func_80101724 (scene 0x48 shot 1): hides scene slot 5, which no entry
  of the scene's list fills and Sce_event_start set to 0, so it clears bit 1
  of the byte at address 0.
- ST1E Effect22_play: reads the line table at index -1 after line 0; the
  value is not used.

#### ST1D ST1A

- ST1D func_80102864 (big actor 0x14; start of the rush) doubles the curve
  step at 0x426, but the curve action (func_80101904) sets 0x426 to 4 or -4
  every frame before using it: the rush speeds up the straight runs only,
  and on curves the boss keeps its normal pace. The halving in func_80102A84
  is without effect for the same reason.

## Last readability pass (2026-12-28)

Five workers finished the functions that were not clear, and two second readers went through the 753
names still marked `guess`: 706 were proved from the code, 33 renamed and 14 stay guesses. New and
corrected names are in `names/readpass.csv`.

**What `unk_70` means.** A field called `unk_` and its offset is only cleared or set, and nothing was
found that reads it. The search was by offset and field name, not a proof. Its purpose is unknown.

**Raw offsets that stay.** About 60 functions keep one because naming the field changes the compiled
code (the compiler orders a struct member differently). Each was tried in two spellings.

**Bytes left numbered.** xC to xF of actors, and many bytes of scenes, mean different things in
different actions. One name would mislead.

**Names held back** because the address is also inside the weapon programs, where it is other data.
They need a row in each program's own symbol list:

| Address | Meant to be | What |
| --- | --- | --- |
| `D_800D9BCC` | `Draw_time_frame_a` | Scan line counter at the start of the frame; the same value as the next word; never read |
| `D_800D9BD0` | `Draw_time_frame_b` | Scan line counter at the start of the frame; never read |
| `D_800D9BD8` | `Draw_time_bg_start` | Scan line counter when the background layers start; never read |
| `D_800D9BE4` | `Draw_time_pass_start` | Scan line counter at the start of the pass being timed |
| `D_800D9BE8` | `Draw_time_map_scan` | Scan lines the map floor scan took; the queued lines and sprites later write it too |
| `D_800D9BEC` | `Draw_time_map_blocks` | Scan lines the map blocks took; the shadows later write it too |
| `D_800D9BF0` | `Draw_time_shots` | Scan lines the shots took to draw |
| `D_800D9BF4` | `Draw_time_effects` | Scan lines the effects took to draw; the hit pass writes it too |
| `D_800D9BF8` | `Draw_time_small_objs` | Scan lines the small objects took to draw; the hit pass writes it too |
| `D_800D9BFC` | `Draw_time_big_actors` | Scan lines the big actors took to draw |
| `D_800D9C00` | `Draw_time_actors` | Scan lines the actors took to draw |
| `D_800D9D00` | `Pl_anim_steps_tbl` | Step lists of player animations 0 to 0x3F |

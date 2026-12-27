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

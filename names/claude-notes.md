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

The four workers proposed 183 names (functions and data) and 133 rows of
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

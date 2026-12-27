# Reading files for a lane: the worker's brief

For a background worker (a model or a person) who is handed a list of C
files by the owner of a lane. The rules of the whole effort are in
[../READABILITY.md](../READABILITY.md). This page is the loop for one
worker and is enough to do the job.

The C already builds to the original bytes. Your job is to make it
readable **without changing a single byte**, and to write down what you
learn so that the next reader does not have to work it out again.

You are given three things:

- `LANE`: a copy of the repository to read and to run checks in.
- `SCRATCH`: a folder that is yours. Everything you write goes there.
- Your files. Nobody else has them.

## The loop, one file at a time

1. Copy the file: `cp LANE/src/rock_neo/NAME.c SCRATCH/NAME.c`. Edit only
   the copy.
2. For each function, work out what it does. Cheapest evidence first:
   - the body, and the functions it calls that already have names;
   - who calls it: `grep -rn "func_800XXXXX(" LANE/src --include=*.c | head -20`,
     then read two or three callers, from different programs if you can;
   - what its values are compared with, and what data it reads or writes;
   - `LANE/notes/DOCUMENT_INDEX.md` points to notes about the game and the
     console. Look up one thing at a time. Never read a whole document.
3. Edit the copy (see "What to change").
4. Check it, after every function or two, never only at the end:

   ```sh
   cd LANE && ./mml polish check src/rock_neo/NAME.c --draft SCRATCH/NAME.c
   ```

   It must print `1 of 1 files still build to the verified bytes.` If it
   prints `CHANGED`, undo your last edit and try a smaller one.
5. Add what you learned to `SCRATCH/names.csv` and `SCRATCH/fields.csv`
   (below).

When your list is done, stop and report.

## What to change

| | Do | Do not |
| --- | --- | --- |
| Comment | Two or three plain lines **directly above the function's first line** (nothing between the comment and the function, not even a `typedef`): what it does in the game's terms, and what is still unknown. | Repeat the code in words (`adds 4 to x`). Write a comment you cannot back up. |
| Parameters and locals | Rename `arg0`, `temp_v0`, `var_s1` by role: `actor`, `timer`, `slot`. | Change a type, add or remove a variable, or change the order of declarations. The order of declarations can decide which register a value gets. |
| Fields | Use a struct from a header the file already includes, when it fits. | Edit any header. Invent a struct inside the file for something that other files use too. Write the field in `fields.csv` instead and leave the offset. |
| Functions and data | Keep `func_8003XXXX` and `D_800XXXXX` in the code. Propose the name in `names.csv`. | Rename a function or a global yourself. The lead applies names everywhere at once. |
| Leftovers | Remove a comment that is wrong or says nothing. Keep any form that looks odd (`do { } while (0)`, a second variable for one value, stores in a strange order) and say in a few words that it is there for the match. | "Tidy" such a form away. If the check still passes without it, it may go. |
| The machine translator's line | Remove `Machine translation. Byte-exact, not yet read or named by a person.` together with the edit that adds your comment. | Remove it from a function you did not really read. |

Renaming alone never changes the bytes. When the check says `CHANGED`
you changed a type, a declaration, an expression or a statement.

Many functions already have a comment, written in a hurry while the
function was being matched. Check each one against the code: keep a right
one, fix a wrong one. A wrong comment that looks finished is the worst
thing a file can hold.

**Say what you know and mark what you do not.** "Unknown; called once a
frame from the stage loop" is a good comment. A confident wrong name is
worse than an address, because nobody checks it again.

## What the first wave got wrong

A second reader went through the first 169 names and renamed 29. Each of
these mistakes was made by a careful worker:

- **A word that claims more than the code shows.** "Limited to the rate",
  "always", "only", "reset". Test the edge before you write it: what comes
  back when the gap is smaller than the step?
- **Naming by the first caller.** A function called from a probe's code
  was named `Probe_turn_toward`. It is plain vector arithmetic, and most
  callers are homing shots. Name a function by what it does to its
  arguments. Say who uses it in the comment.
- **Not following a hand-over.** Three names said "run a waiting actor"
  for code that sets the actor's state to 2 and calls the actor's own
  routine. In every routine looked at, state 2 frees the actor. When a
  function passes control on through a state number or a table, read what
  that entry does in two programs before you name it.
- **Leaving out what else it does.** If the function also frees a slot,
  starts a sound, marks a scene as running or damages a block, the `what`
  line says so.
- **Trusting what was already there.** Eleven old comments in 23 files
  were wrong, and a struct field called `texture` held the table of
  animation steps. Check an old comment or field name like any claim.
- **A word of your own for a shared thing.** The object pools have names:
  actor, big actor, shot, player shot, effect, event work, small object.
  They and the other shared words are in [GLOSSARY.md](GLOSSARY.md). Use
  them. "Enemy", "large enemy", "pickup" and "map object" are not in it.
- **A name that does not sit with its siblings.** Pairs are `_alloc` and
  `_free`, `_init` and `_check`, `_set` and `_step`, `_on` and `_off`. The
  16.16 form of a function ends in `_fixed`. The first word is the thing
  the function works on: `Vec_` for points, `Angle_` for angles, `Obj_`
  for any object record, `Pl_` for the player, and the subsystems the
  game names itself (`Sce_`, `Sound_`, `Cd_`, `Camera_`, `Map_`, `Hit_`,
  `Shot_`). `Calc_`, `Chk_` and `Math_` say nothing.

## names.csv: names for functions and data

Header `archive,old,new,what,sure`. One row for each name you propose:

```
rock_neo,func_80031618,Effect_alloc,Takes a free effect slot or returns 0,yes
rock_neo,D_800C356C,Player_weapon_now,Number of the weapon in the player's hand,guess
```

- Style, from the names the game's own code has (`Sound_call2`,
  `Sce_flag_test`, `Obj_work_flag_change`): a subsystem word with a capital,
  then what it does in lower case with underscores.
- No comma inside `what` (use `;` or `and`). A comma there moves every later
  column, and one row of the second wave came out with `sure` set to a word
  of its description.
- `sure` is `yes` only when you read the body and at least two callers and
  they agree. Otherwise `guess`. If you cannot say what it does, write no
  row: the address stays, and that is honest.
- The name must be free:
  `grep -rnw "New_name" LANE/src LANE/include LANE/names | head -1` prints
  nothing.
- A function used in many programs is everybody's vocabulary. See how much
  with `cd LANE && ./mml polish vocabulary --top 40`. Spend your care on
  those.

## fields.csv: what sits where in a struct

Most of the game's code reaches into a few big records through numbers
(`*(s16 *)(actor + 0x56)`). The shared structs that will replace those
numbers are built by the lead from every worker's evidence. Header
`base,offset,type,name,what,seen_in`:

```
actor,0x1C,s32,pos_x,World position X as 16.16 fixed point; func_80030150 rounds it into the s16 at 0x14,func_8002FEA4
actor,0x56,s16,heading,Facing angle; 0x1000 is a full turn (masked with 0xFFF),func_8002FEA4
player,0x428,s32,aim_x,guess: a second position near the first,func_8002FF34
```

These rows show the form. Check them like any other claim before you
repeat them.

`base` says which record the pointer is: `actor` (any object in the world:
enemies, shots, effects, the player seen as an object), `player`
(`PL_WORK`), `game` (`Game_work`), `scene`, `sound`, or a short word of
your own for another record, used the same way every time. Start `what`
with `guess:` when you are not sure. One row for each fact; the same
offset from another function is welcome, because agreement is the proof.

## Limits

- Write only inside `SCRATCH`. Change nothing in `LANE` or in any other
  folder.
- No git command that changes anything (no add, commit, checkout, stash,
  reset). No `./mml verify`, `./mml names apply`, `./mml submit`.
- If one function has taken ten minutes of digging, write what you know,
  mark the rest unknown and go on. Coverage of the list beats one perfect
  function.

## Your report

At most 25 lines, as your last message:

- files finished, and for each: functions in it, functions that now have a
  comment, and the last line the check printed;
- names proposed: how many `yes`, how many `guess`;
- rows in `fields.csv`;
- anything the lead must decide (two names for one thing, a header that is
  wrong, a function whose C looks suspicious);
- what you did not finish, and why.

Count only what the check passed. A draft that does not pass is not done.

## For the owner of the lane

1. Pick files with `./mml polish vocabulary --lane NAME` (most-used names
   first) and `./mml polish status --lane NAME --worst 20`. Give each
   worker files nobody else has, about 25 to 35 functions a sitting, and a
   scratch folder of its own.
2. When a worker reports: copy its drafts over the files in your lane's
   copy, run `./mml polish check` there, read the comments and the names
   of the most-used functions yourself, and commit. Workers never commit.
3. Put the reviewed name rows in `names/YOURLANE.csv`, and keep every
   worker's `fields.csv` for the lead in `names/fields/YOURLANE.csv`. (The
   names tool reads every `.csv` directly inside `names/` as a register.)
   Before you put a name in the register, have a second reader try to
   prove it wrong: [REVIEWER-BRIEF.md](REVIEWER-BRIEF.md).
4. `./mml polish check --all` checks every C file changed since the last
   verified commit, committed or not. Run it before you hand the lane back.

# Reading stage, weapon and support programs: what differs

For a worker who reads functions outside the main program. Everything in
[WORKER-BRIEF.md](WORKER-BRIEF.md) holds. Read it first, then
[STAGE-PRIMER.md](STAGE-PRIMER.md), which says how a stage program is put
together and how its functions are named. This page is what is different
about the work.

## You get a reading list, not whole files

The list has a file, a function, the number of copies, the lines, and
the object the function belongs to (`actor 0x03`, `scene 0x08`, `npc`,
`shared`). The same C often sits in several programs at other addresses,
and each group of copies is read once, by one worker. Your functions are
the ones on your list. A list is dealt by object, so you usually have
all of an enemy or a scene: read its entry and its tables first, then
the rest.

- Edit **only the functions on your list**, and the comment right above
  each. Every other function in the file belongs to another reader, or
  gets its edit from one. Leave it exactly as it is, even if it has no
  comment.
- Edit nothing between functions: no type, no declaration, no `#include`.
  Only whole functions are taken from your copy.
- You still copy the whole file to `SCRATCH`, edit the copy and check the
  copy: `cd LANE && ./mml polish check FILE --draft SCRATCH/NAME.c`. Two
  programs can have a file of the same name, so name your copies after
  the program: `SCRATCH/ST05.c`.

## Your words will be copied into other programs

When the list says a function has copies, your comment and your local
names are written into each copy, with the copy's own names put in by
position.

- Describe what the code does, not the one program you read it in. If
  the wording depends on what a called function does, open one copy in
  another program (`grep -rn "same distinctive line" LANE/src`) and see
  that it still holds there.
- **Do not write a name of the program itself in a comment** unless the
  code of that same function uses that very name. That is every address
  name of a stage or weapon program (`func_80101234`, `D_8010BE8C`) and
  every name the program's own functions and tables have
  (`Actor03_act_tbl`). A copy spells its own names its own way, and a
  name the code does not use cannot be translated: the copy is then left
  without your work. Names of the main program (`Actor_free`,
  `Player_work`, `func_80031618`) are fine: they mean the same
  everywhere. To point at another routine of the same object, say it in
  words: "the init routine", "action 2".
- A type you add inside a function is in that function's scope. Give it
  a plain name (`Life`); it needs no address.

## An old comment is a claim, not evidence

Many functions have a comment from the pass that made them compile.
Those comments were written from one function at a time and some are
wrong. In the pilot two workers repeated one that said a main-program
function queues an object "to be tested by attacks"; it queues it for
the test against solid objects. Before you repeat what a comment says
another function does, look at that function, at `names/claude.csv`
(one line on every named function) or at the notes. If you cannot check
it, leave it out.

## Names

The names that the game's own tables prove are already in the code when
you start: the entry of each kind (`Actor03_main`), its mode routines
(`Actor03_init`, `Actor03_play`, `Actor03_free`, `Actor03_mode3`), its
actions by number (`Actor03_act2`) and its tables. Your part:

- **Put a word where there is a number**, when the code shows what the
  action or mode does: a row with `Actor03_act2` as the old name and
  `Actor03_act_walk` as the new one. Keep the number if you cannot show
  it. A word for a step inside an action goes after it:
  `Actor03_act_walk_turn`.
- **Name the helpers** that still have an address. A helper of one
  object takes the object's first word (`Actor03_shot_spawn`). A helper
  that several objects use is named for what it does, like a
  main-program function.
- **Name data** only when a function on your list shows what it holds.
- Never put a guess about what a thing looks like into a name. That an
  actor is a certain enemy belongs in `what`, with the evidence.

`names.csv` as in the main brief, with the program's folder as the
archive:

```
ST09,Actor03_act2,Actor03_act_walk,Walks toward the target point and goes to action 0 when it is reached,yes
ST09,func_801051C0,Actor03_target_pick,Picks the next patrol point from the placement's script byte,guess
```

- One row for each function on your list that you can name. The copies
  get the same name from the lead, so the name must be true in every
  program the function is in.
- The name must be free in the whole project, as before.

## What the main program already tells you

- Every thing in the world is an object record in one of the pools.
  [GLOSSARY.md](GLOSSARY.md) has the pools, the fields every record
  shares and the words to use. Byte 8 of a record is its mode (which
  routine runs), byte 9 the action, byte 0xA the step inside it.
- `LANE/names/fields/claude.csv` is what earlier readers found at each
  offset of the object, the player and the camera. Look an offset up
  there before you give it a word of your own.
- The weapon programs are read. The glossary has the twelve weapons and
  the words used in them.

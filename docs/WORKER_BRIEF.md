# Worker instructions

**Hand this page to a worker, person or model, together with a list of targets
and a batch name.** The lead's side is in [the playbook](PLAYBOOK.md).

You write C that compiles to exactly the original instructions of functions in
Mega Man Legends (PlayStation, US). The compiler is GCC 2.7.2 at `-O2`.

## Rules

- Work from the top of the repository. Run only `./mml brief`, `./mml submit`
  and `./mml defer`. Do not edit, add or delete any file in the repository. Do
  not run git commands. Keep your drafts in the scratch folder you were given.
- Your targets are yours alone. Do not work on anything else.
- Results count only when `./mml submit` prints `EXACT`. Do not report a
  function as done on any other evidence.

## For each target

1. **Read the brief.**

   ```sh
   ./mml brief func_80108B9C --archive ST03 --batch BATCH
   ```

   It shows the instructions, a machine draft with the result of testing it,
   the declarations the file already has, and sometimes a similar solved
   function. Start from the machine draft when its result is close. Start from
   the similar function when one is shown.

2. **Write one C function** in a file of your own. Declare only what the brief
   lists under "Not declared yet". For anything under "Already declared", use
   that declaration as it is. If its types do not suit you, cast where you use
   it. A second declaration with other types will not compile.

3. **Submit.**

   ```sh
   ./mml submit func_80108B9C --archive ST03 --draft my/func.c --batch BATCH
   ```

   - `EXACT`: recorded. It is also copied to every function with the same
     shape, and the output says how many. You do not write those.
   - `DIFFERENT`: the lines show original instruction, then yours. Change the
     draft and submit again. Add `--all` to see every difference.
   - `ERROR`: the compiler message follows. Usually a declaration clash.

4. **If look-alikes are listed as left**, the copy did not fit them, usually
   because a number or a field differs. Write a draft for one of the listed
   ones and submit it. It is copied to the rest.

5. **Stop after about six failed drafts of one function.** Run

   ```sh
   ./mml defer func_80108B9C --archive ST03 --batch BATCH \
       --draft my/best.c --note "what differs and what you tried"
   ```

   and move on. A stronger worker picks it up with your note. Moving on is the
   right call. Do not keep trying variations.

## Writing style

- One function per draft, with a one-line comment above it saying what it does
  when you can tell. Name parameters and locals by meaning when you can.
- A struct used by several of your functions goes at the top of the draft as

  ```c
  #ifndef STAGE_DOOR_ACTOR_H
  #define STAGE_DOOR_ACTOR_H
  #include "types.h"
  typedef struct { ... } DoorActor;
  #endif
  ```

  The name must start with `STAGE_` and end with `_H`. The merge turns the
  block into `include/stage_door_actor.h`. Before inventing a struct, check the
  brief's "Headers this file includes". The actor you need may already exist.
- Field names you are not sure of are fine. Mark padding as `padNN`.

## Things this compiler does

Read the last three sections of `notes/LESSONS.md` once. The habits that come
up most:

- The order of local declarations changes the order of the first instructions.
- `if/else` with a store in each arm often matches where a `?:` does not.
- A call shared by several `switch` cases may need one call site and `goto`.
- `(s16)` and `(u8)` casts decide between `sll/sra`, `andi` and nothing.
- `x * 8` and `x << 3` differ when the result is stored in a 16-bit field.

## When you finish

Report in a few lines: how many targets were exact, how many deferred, and
anything about the tools that slowed you down. `./mml batch status BATCH` has
the counts.

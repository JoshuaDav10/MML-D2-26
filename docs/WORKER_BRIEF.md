# Worker instructions

**Hand this page to a worker, person or model, together with a list of targets
and a batch name.** The lead's side is in [the playbook](PLAYBOOK.md).

You write C that compiles to exactly the original instructions of functions in
Mega Man Legends (PlayStation, US). The compiler is GCC 2.7.2 at `-O2`.

## Paired sessions

If the lead assigned a pair, export the exact lowercase MML_WORKER value
(claude or codex). Run `./mml pair status --batch NAME` to see both lists.
Take only your own open rows. Shells may forget exports between calls, so
prefix each command with the assignment when needed. Keep scratch files outside
the repository. Both workers share the same batch. Do not run merge or change
tracked files. After your last submit or defer, run `./mml pair done --batch NAME`
once. This closes your slice. Only the lead merges.

## Rules

- Work from the top of the repository. Use `./mml brief`, `./mml submit`,
  `./mml refine`, `./mml defer` and assigned pair commands. Do not edit, add or delete any file in the repository. Do
  not run git commands. Keep your drafts in the scratch folder you were given.
- Your targets are yours alone. Do not work on anything else.
- Batch results require an exact recorded submit (including `refine --submit`). Do not report a
  function as done on any other evidence.

When a short draft is a few instructions off, try one bounded search with
`./mml refine FN --archive STxx --batch NAME --draft FILE --budget 8`.
Read the saved proposal before submitting it. The ordinary batch check still
applies. Skip this for switches, linker errors or a substantially different
function. Leave stage layout work to the lead.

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

## Reading the machine draft

It is a starting point with known flaws.

- It adds byte offsets to typed pointers, as in `arg0 + 0x348`. C multiplies
  that by the size of the struct. Write `(u8 *)arg0 + 0x348`, or a named field.
- It reads padding fields such as `arg0->padE[1]`. Use a real field or a cast.
- It guesses the arguments of functions it has no declaration for, and may pass
  too many or too few.
- A data symbol that seems 4 bytes off is a field of a struct that starts at
  the lower address. Declare one struct and reach both through it.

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
- A stack frame 8 bytes too small wants an unused local, such as `s32 unused[2];`.
- Struct assignment gives the `lwl/lwr` and `swl/swr` copies. Field-by-field
  assignment does not.
- `__builtin_abs(x)` gives `bgez; nop; negu`.
- `a = b = x;` avoids a reload that two separate assignments cause.
- An expression the compiler regroups, such as `x - 2 - (rand() & 1)`, stays in
  order with a cast on the first part: `(u16)(x - 2) - (rand() & 1)`.
- `if/else` with a store in each arm often matches where a `?:` does not.
- A call shared by several `switch` cases may need one call site and `goto`.
- `(s16)` and `(u8)` casts decide between `sll/sra`, `andi` and nothing.
- `x * 8` and `x << 3` differ when the result is stored in a 16-bit field.

## When you finish

Report in a few lines: how many targets were exact, how many deferred, and
anything about the tools that slowed you down. `./mml batch status BATCH` has
the counts.

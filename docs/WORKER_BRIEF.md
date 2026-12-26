# Worker instructions

**Hand this page to a worker, person or model, together with a list of targets
and a batch name.** The lead's side is in [the playbook](PLAYBOOK.md).

You write C that compiles to exactly the original instructions of functions in
Mega Man Legends (PlayStation, US). The compiler is GCC 2.7.2 at `-O2`.

## Paired sessions

If the lead assigned a pair, export the exact lowercase MML_WORKER value
(claude or codex). Run `./mml pair status --batch NAME` to see both lists.
Take only your own open rows. The last column counts look-alike copies. A row
that says `exact` with copies `LEFT` is not finished: see step 4. Shells may forget exports between calls, so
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
applies. Skip this for linker errors or a substantially different function.
Leave stage layout work to the lead. Never move or delete a `RODATA_FILE` or
`RODATA_WORDS` line in a source file.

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
   lists under "Not declared yet". For anything under "Already declared" or
   "Declared further down this file", use that declaration as it is. Your
   draft is pasted at the stub, so a declaration below it clashes just like
   one above. If its types do not suit you, cast where you use it, as in
   `*(s8 *)&D_800C1B60` or `(u8 *)&Player_work`. A second declaration with
   other types will not compile. This was the most common cause of a failed
   draft in the last round, ahead of anything about the code.

3. **Submit.**

   ```sh
   ./mml submit func_80108B9C --archive ST03 --draft my/func.c --batch BATCH --all
   ```

   - `EXACT`: recorded. It is also copied to every function with the same
     shape, and the output says how many. You do not write those.
   - `DIFFERENT`: the lines show original instruction, then yours. Change the
     draft and submit again. `--all` prints every difference.
   - `ERROR`: the compiler message follows. Usually a declaration clash.
   - `conflicting types` for the function you are defining: the file declares
     it another way. First define it exactly as the file does, for example
     `M2C_UNK f(void *arg)` with `#define work ((u8 *)arg)` above it, so that
     you can see the differences. Once the body is exact, submit it with the
     signature you want. The tool then rewrites the old declaration.
   - `too few arguments` from a caller that passes nothing: define yours
     old-style, `M2C_UNK f(work) u8 *work; { ... }`.
   - The tool rewrites an old declaration only when it starts in column 0.
     When the clash is with a declaration inside another function's body, or
     the message is "argument `x' doesn't match prototype", you cannot fix
     it from a draft. Defer the function with the exact draft and one line
     naming the declaration and what it must become. The lead changes it
     after the merge.
   - If `conflicting types` stays although your body should be right, the
     tool may be hiding the differences (docs/PLAYBOOK.md, "Known limits").
     Say so in your report.

   A recorded draft cannot be replaced. Put the comment and the names in
   before the draft that might be exact, not after.

4. **If look-alikes are listed as left**, the copy did not fit them, usually
   because the other file declares a symbol another way or lacks a type. Write
   a draft for one of the listed ones against that file's declarations and
   submit it. It is copied to the rest. The group is done when none is left.

   A draft written this way fits almost any file, so use it for the copy:

   - A name the other file already declares: do not declare it. Call through a
     cast of the function, `((s32 (*)(void *))func_8004B414)(actor)`, and read
     data through a cast of its address, `*(s32 *)&Moji_flag`.
   - A name it declares further down: declare it with empty brackets and the
     right return type, `s32 func_801093EC();`, then call through a cast.
   - A name it does not declare: declare it in full.
   - Put the function's address in the names of your own types.

   Never define the function under another name with `asm("func_X")`, and never
   pin a variable to a register. If the tool will not take the signature you
   need, defer with a note that says so.

5. **Stop after about six failed drafts of one function.** Run

   ```sh
   ./mml defer func_80108B9C --archive ST03 --batch BATCH \
       --draft my/best.c --note "what differs and what you tried"
   ```

   and move on. A stronger worker picks it up with your note, and in the last
   round that second pass landed 27 of 28. Write the note for that reader:
   one specific sentence on what still differs and what you ruled out.

   **Do not generate variants by script.** `submit` refuses a 21st failed
   draft of one function from one worker. That limit is not a target. About
   nineteen in twenty drafts that end up exact get there within six failed ones. One
   worker sent 1,714 scripted variants of one function and none was exact. The
   next worker worked out why the compiler produced the difference and
   recorded it after one failed submit. When a draft is a few instructions
   off, find the cause in the section of `notes/LESSONS.md` named below, then
   change one thing.

   Two cheap checks before deferring a draft that is a few instructions off:

   - Remove any local that only holds an expression (`matrix = part->matrix;`)
     and write the expression at each use. Such a local reorders the loads and
     stores around it.
   - Ask the compiler a narrow question with `./mml lab FILE.c`. It compiles a
     small C file that stands on its own and prints the assembly in
     milliseconds. It records nothing and does not count as a draft.
     For the main program add `--engine`. The file needs its own typedefs
     (`s32`, `u8` and so on) and its own `#define NULL 0`. The output is the
     compiler's, before the assembler: it has no load-delay nops and does not
     show which branch slots were filled. `--passes DIR` keeps the compiler's
     record of every pass and empties DIR first, so give it a folder of its
     own.
   - If the compiler itself dies (`lab` prints nothing, `submit --dry` says
     "died with <Sig"), stop and defer the function with the draft and that
     note. It is a fault of the tool. Do not change the source to get past
     it.

   A bounded sweep is different from scripted variants and is allowed with
   `./mml try`, never with `submit`: one template, three or four named choices
   taken from what the diff shows, at most 200 drafts, sorted by the number of
   differing instructions. Submit only an exact one. `docs/PLAYBOOK.md`,
   "When a draft is a few instructions off", has the measured case.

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

## A draft that fits every copy

When your target has look-alikes, write the draft so that it does not depend
on the file it is in. Then one draft serves every copy.

- Your own struct types and macros carry the function's address as a suffix:
  `Actor_80109664`, `AIM_801099DC`. Undefine each macro after the function.
- Call every function through a cast: `((s32 (*)(void *))func_8004B414)(actor)`.
- Reach data through a cast of its address: `*(u16 *)&D_800B5206`,
  `(void *)&D_800B51C4`.
- Take the argument as `void *arg` and give it a type inside:
  `Actor_80109664 *actor = arg;`.
- A table that the listing reads as `lui at; addu at,at,idx; lw` must be a
  plain typed array. Declare it inside the body.

`./mml twins` then fits the draft to each copy, tries it and records it:

```sh
./mml brief func_801099DC --archive ST0A --batch NAME > lead_brief.txt   # before anything is recorded
./mml twins spec.json --batch NAME --show ST0A/func_801099DC             # try, with the differences
./mml twins spec.json --batch NAME --submit --family ST0A/func_801099DC  # record it and every copy
```

`spec.json` is `{"leader": "ST0A/func_801099DC", "draft": "/path/draft.c",
"decl": {"Sound_call2": "s32 Sound_call2();", "D_800B51C4": "extern u16
D_800B51C4;"}}`. Give `decl` one line for every shared name the draft uses. A
line is added only where a file has no declaration above the function. For a
function with a narrow parameter, such as `s8`, give the full prototype. The
last line of the output, "missing after:", must be empty before you report the
family as done. If a copy is left because a name is "undeclared" or has
"conflicting types", put that declaration as the first line inside the body of
that copy's draft and submit it yourself.

`./mml try` builds from the checkout and `./mml submit` from the batch's copy
of the file, which also holds the other workers' drafts. A draft can pass one
and fail the other on a declaration. **Inside a round, try a draft with
`./mml submit ... --dry` instead.** It is submit's own test in the batch's
copy, it records nothing and it does not count as a failed draft:

```sh
./mml submit func_801099DC --archive ST0A --draft draft.c --batch NAME --all --dry
```

`./mml twins` tries every copy this way and records a copy only after an exact
trial. Three more things that cost drafts in the third split round:

- **A name you are unsure of is declared inside your function body**
  (`extern s16 D_800BAEB0[];`, `void func_8011F208();`). That compiles
  whatever the file or another worker's draft declares further down. The
  brief's "Already declared" list can name something that is declared only
  inside another function's body, and such a name is not visible to you.
  Two limits, both from the fourth split round:
  - It does not compile when a declaration of the same name with another type
    is already visible above your function, in a header or in the file. Then
    leave the declaration out and go through a cast, as shown above.
  - When the name is another function that nobody has matched yet, grep how
    the other functions in the file declare it and use the same return type.
    `submit` refuses a different one. A wrong one would block that function
    for whoever writes it.
- **The brief does not tell you that a function is already recorded.** Before
  you start a function, look for it in `.mml/batches/NAME/results.csv`. The file
  is not there until the batch has its first record.
- **A switch is written in full.** Every case in listing order, identical
  bodies written out each time, empty `case N: break;` for table entries that
  do nothing. The compiler shares only the last statement or two between
  cases, and that is what the listing shows.

## Things this compiler does

Read four sections of `notes/LESSONS.md` once: "WHAT TO WRITE WHEN A DRAFT IS
A FEW INSTRUCTIONS OFF", "A LOOK-UP TABLE FROM WHAT THE LISTING SHOWS TO WHAT
TO WRITE", "SWITCHES ARE ROUTINE, AND MORE LINES FOR THE LOOK-UP TABLE" and
the last one, "THE MAIN PROGRAM, THE ASSEMBLER STEP, AND MORE LINES FOR THE
LOOK-UP TABLE". All are arranged by what the difference list shows:
wrong registers, wrong base pointer, wrong order, branches, arithmetic, frame
size. Look your difference up there before a second guess. The habits that
come up most:

- The order of local declarations changes the order of the first instructions.
- A stack frame 8 bytes too small wants an unused local, such as `s32 unused[2];`.
  First ask whether the original had an `s8` or `s16` local there: a narrow local
  that is also used as a whole number takes 8 bytes of frame and changes which
  register the value is in. Take the dummy out before you try narrow types.
- When arms of a `switch` end alike, write the shared statements out in each
  arm. Which copy the compiler keeps sets the order of the code.
- A real instruction in a delay slot where your draft has `nop`: the function
  is probably `void`.
- When only two registers are swapped, wrap one use of the value that should
  get the lower register in `do { } while (0);`.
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
- Two pointers in the wrong registers: declare them with their initial values
  at the top, in the order the original numbers its saved registers.
- A load on the wrong side of some stores: read it into its own local where
  the original has it. To keep it after stores to globals, make those globals
  fields of one struct.
- A branch delay slot that writes the return register near the end means the
  function is `void`.
- A frame the wrong size with the right code is a local array of the wrong
  length.
- Values that share a register in the listing are one variable. Values in
  different registers are different variables, even when they mean the same.
- A field reached as `OFFSET(actor)` in one place and `OFFSET(work)` in
  another: write `work->field` in both. The compiler uses the actor on the
  first straight path and the work pointer after a join. `x = 0; if (c) { x =
  f(); }` is not a join. `if (c) { x = f(); } else { x = 0; }` is.
- Many wrong registers near the top can come from one swapped operand far
  below. Check the order of every subtraction before anything else.
- Colour words built with OR: the grouping decides the order. Try
  `K | (hi << 16) | (mid << 8) | lo` and its regroupings first.

For a function with a jump table, `brief` prints the table: entry 0 is case 0,
unless the listing adds a constant before the bounds test. Then the lowest
case is minus that constant (`addiu v0,v0,1` before `sltiu`: entry 0 is
case -1).

- Write a plain `switch`. The compiler makes the table and `submit` checks
  where it lands. Do not write the table yourself.
- The table has one entry for every value up to the highest `case` you write.
  When the last entries point at the end of the switch, they still need their
  cases: `case 4: case 5: break;`.
- Case bodies come out in the order you write them. Follow the listing, also
  when it is not ascending.
- Write every case in full, with its own call and stores. The compiler joins
  equal endings by itself, which is what the shared tail in the listing is.
- A body that runs into the next one with no jump is a fall through.
- CHECK LAYOUT on a switch function, with a module a few bytes longer or
  shorter, means the table has the wrong number of entries.

## The main program

Functions of the main program (`--archive rock_neo`) are written the same
way. What differs:

- Most of its files include only `common.h`. Declare every function and data
  symbol you use inside your function body.
- **A global of 8 bytes or less is small data there.** The compiler reaches it
  through `gp` and folds its address into the access. When the listing holds
  the address in a register (`lui`/`addiu`, then an offset), declare the
  global as an array with no size, `extern u16 D_80098A04[];`, or as a larger
  struct, and use `D[0]`. When the listing uses `gp`, declare a plain scalar.
- Never write a string literal or a `float` or `double` constant. Their bytes
  are already in the program's data: use the `D_` symbol from the listing.
- The declared return type of a call changes register choices after it.
  Declare what the callee really returns, also when the result is unused.
- Functions next to each other usually work on one structure. Read the
  matched neighbours in the same file before the first draft.
- Four functions are hand-written assembly in the original and have no C
  form: `func_80017618`, `func_800176A4`, `func_800176DC`, `func_80017734`.
  Defer them if they are on your list.

## Geometry instructions

A function that uses the PlayStation's geometry unit has instructions such as
`lwc2`, `swc2`, `ctc2`, `mtc2`, `mfc2` and command words (`rtps`, `rtpt`,
`nclip`, `avsz3`, `mvmva`). The brief says so at the top of its listing.

- Write them as the SDK's inline macros: an `__asm__ volatile` block for each,
  with `lwc2`/`swc2`/`ctc2` for the moves and a `.word` for the command.
  `src/ST13/ovl0__progbin_r3_st13.bin/Code801002E8.c` and the main program's
  drawing files hold matched examples: grep `gte_`.
- Guard each macro with `#ifndef NAME`, because other drafts in the file
  define the same ones.
- Inside one asm string put `\n` between instructions, not `;`.
- Some places have two `nop`s before a command word and some have none. Follow
  the listing.
- The brief lists data that has "no link name". A draft that declares one of
  those does not link. Reach it through the named neighbour the brief gives,
  with the offset on the symbol: `(Type *)(D_8013A004 - 0x100)`.

## When it is not your C

When a draft has the right length and the only differences are a `nop` beside
`mflo`, `mfhi`, a multiply or a divide, or the operand order of one `addu`
with `$at`, stop. That is the assembler step and no source form changes it.
Defer the function with that note. Six such cases were found by workers and
fixed in the tool.

The same holds for a draft that is one `nop` longer or shorter and equal
everywhere else when lined up by instruction. Three such cases were fixed on
2026-12-26 (`tools/verify/patches/maspx-other.patch`): a load by name followed
by a store of the same register to a gp symbol, a divide followed by a branch
with a filled delay slot, and a 32-bit constant between `mfhi`/`mflo` and the
next multiply. A new one is again the tool's, not yours: defer it with the
lines that differ.

Two functions of the main program went through another assembler in the
original (`ori reg,zero,N` for a small constant). They are named in
`config/other_assembler.txt`, and the assembler step writes that form for
them only. If you meet `ori reg,zero,N` in another function's listing where
your draft has `addiu`, defer it with that note: the list may need its name.

## When you finish

Report in a few lines: how many targets were exact, how many deferred, how
many failed drafts you sent, and anything about the tools that slowed you down.
`./mml batch status BATCH` has the counts. If you learned something about the
compiler that is not in `notes/LESSONS.md`, say it in one line as "this
difference, fixed by this source form". The lead adds it for the next worker.

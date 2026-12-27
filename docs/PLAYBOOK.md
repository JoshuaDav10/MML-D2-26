# The ladder: how to match many functions for little effort

**For a lead (person or model) who wants the most verified functions per hour and
per token.** Commands are explained in [the manual](MANUAL.md). This page is the
method and the measurements behind it.

## The idea

Most of the remaining code is not hard. It is numerous. So every function goes
up a ladder and stops at the first rung that solves it. Each rung costs more
than the one below, and each one starts from what the rung below produced.

| Rung | Who | Cost | Command |
| --- | --- | --- | --- |
| 0 | Machine translation | CPU only | `./mml auto` |
| 0 | Copy to look-alikes | CPU only | automatic, inside `auto` and `submit` |
| 1 | Small or mid model, or a newcomer | low | `./mml brief`, `./mml submit` |
| 2 | Strong model or experienced person | high | same, on what rung 1 deferred |
| 3 | The lead | highest | hard tier, layout changes |

Two rules make it work.

1. **Never write what a machine can produce.** Rung 0 runs first on everything.
2. **Never write the same function twice.** Thousands of functions are the same
   code with different addresses and numbers. An exact draft is copied to every
   look-alike and each copy is tested. Nobody stamps them out by hand.

## Round checklist

Every line is here because skipping it cost time on 2026-12-25. The tool
enforces the ones marked **tool**. The rest are the lead's to do.

1. Start from a clean checkout whose `./mml status` says **VERIFIED**. Run
   `./mml queue`, then `./mml auto` if nothing has run it at this commit.
2. **Start background workers at once, not when asked.** While any batch is
   open, deal lists that cannot collide with it:
   `./mml queue --deal 4 --each 40 --avoid OPENBATCH`. Give each worker
   [the worker instructions](WORKER_BRIEF.md), one list, a role name and a
   scratch folder outside the checkout. Keep four or more running until your
   own part is done, and post progress without being asked.
3. First pass with a mid model. It is the measured default. A list of about
   40 leaders is one worker's sitting.
4. **tool** A worker gets at most 20 failed drafts of one function, then
   `submit` says to park it with `./mml defer`. Do not raise the limit for a
   first-pass worker. Do not let anyone loop variants through `submit`.
5. **Second pass with a strong model on everything parked.** Give it the
   parked drafts in `.mml/batches/NAME/deferred`, their notes and the last
   section of `notes/LESSONS.md`. This landed 27 of 28. It is the best value
   in a round, so never skip it.
   **Then a strong model on the families with the most open copies.** Give
   each worker about eight families of two or more copies, shortest first, the
   note of whoever parked them, and `./mml twins` (see "Second split round").
   Measured at 8,150 tokens a copy for functions of 300 to 1,300 bytes, with
   every family exact. It is cheaper per byte than the first pass.
   **Give the strong model the switch functions and the long singles too, in
   lists of 12 to 14, and the largest ones in lists of 3 or 4.** In the third
   split round 173 of 173 such functions were exact (see "Third split round").
   Hold nothing back for the lead because it is large or has a jump table.
6. Before merging, `./mml pair status` or `./mml batch status`. A group is
   finished when every look-alike copy is recorded, not when its first row
   says exact. Then `./mml batch spread NAME && ./mml batch check NAME`.
7. **tool** One merge per set of files. If two batches changed the same
   files, the merge refuses and prints the fix:
   `./mml batch replay NEW --from A --from B`, then check and merge `NEW`.
8. **Verify, then push. Never the other way round.**
   `./mml batch merge NAME`, `git add -A && ./mml verify --staged`, commit,
   `./mml verify`, `./mml test --linked`, `./mml queue`. The queue also
   rewrites the progress page `.mml/report.html`: the timeline of every
   verified commit and each open function with a difficulty. A merge that fails
   its recheck is undone with `git checkout -- src`, then `git clean -n --
   include` to see the new headers and `-f` to remove them.
9. **Save each worker's report to a file under `.mml/` the moment it
   arrives**, and the lists you have dealt but not started. A usage limit ended
   nine workers in the middle of the third split round. Every one was resumed
   from its own notes and the batch's records, and nothing was lost, because a
   batch keeps every exact submit. The reports are the one thing that lives
   only in the conversation.
10. **A draft of the right length that differs only by a `nop` beside a
   multiply or divide, or by the operand order of one `addu` with `$at`, is
   not the worker's to fix.** It is the assembler step. Have workers park it
   with that note, and fix `tools/maspx` through a patch in
   `tools/verify/patches`, with a test and a full build. Six such cases were
   found and fixed in the fourth split round.
11. **Say the small rules in the prompt, one line each:** only the targets on
   the list, no scripted sweeps of drafts (dry runs included), no git command
   at all (not even `git status`), and before declaring another unmatched
   function, use the return type the file's other functions give it.
12. **Close the round in writing.** Each worker reports any new compiler habit
   as "this difference, fixed by this source form". Add those to the last
   section of `notes/LESSONS.md`, the round's figures to "What is measured so
   far" below, and anything the tool should have stopped to the tool, with a
   test. A lesson that lives only in a chat or in `.mml/` is lost.
13. **When the last functions will not match, look at the tools.** A draft
   that is one nop longer or shorter and equal everywhere else, `ori` where
   the draft has `addiu`, or a crash of the compiler is not a source puzzle.
   Line the draft up by instruction, get a backtrace (`gdb -batch -ex run -ex
   bt --args bin/cc1-27 ...`), fix the tool with a test, and prove the fix
   with a private full build before it is committed. Ten parked drafts in
   rounds five and six were exact unchanged once the assembler step, one
   stage's symbol list and the compiler were fixed.
14. **Run `./mml verify --staged` after any change to a shared header,** also
   when the change only makes one definition compile. A corrected return
   type in `include/rock_neo.h` changed a matched function in another file.
15. **A function boundary is not the lead's to move.** `./mml verify` refuses
   a changed address set, and a boundary change needs the owner's review
   (docs/MANUAL.md). Prepare it instead: changed symbol files and C in a
   private build of the verified commit, saved under `.mml/`, with the rows
   that would change written out. Ask once, with that list.
16. **After a merge, fill the twin locations.** A function matched in one
   stage is still assembly in every other stage that holds the same bytes
   until its C is copied there. `tools/verify/twinfill.py BATCH` does it
   through the batch's own submit and repairs the three usual clashes with
   the target file's declarations (806 of 861 placed over two runs). The
   verified figure counts distinct functions and does not show these: read
   "new stage occurrences" in the verify output.
17. **Sort the leftovers by kind before anyone tries to match them.** A wrong
   cut point, a routine that was assembly in the original, and code the
   list does not have are list questions, not matching problems. Each has a
   recorded answer once the owner approves it
   (`tools/verify/baseline/AMENDMENTS.md`, and
   `tools/verify/propose_amendment.py` to write the rows).
18. **When forms stop helping, read the pass dumps against the compiler's
   source.** `./mml lab --passes DIR FILE` writes them. The scheduler's log
   (`lab.i.sched`, `lab.i.sched2`) says which instruction was picked at each
   step and why, and `lab.i.lreg` gives the numbers behind the register
   order. notes/LESSONS.md has the three rules found this way.
19. **For a run of constant stores in the wrong order, try the statements in
   field order first** (x, y, z), before variables or dummy blocks.
20. **Before anyone says "done", measure what the list leaves out.**
   `tools/verify/scan_unlisted.py` scans the original files for code that no
   listed function covers. A 100% figure is 100% of the list. On 2026-12-26
   the list was complete and 13 programs of the game's own code (weapons and
   support, about 134 functions) were not on it. The README had named them
   as excluded and nobody had sized them. docs/AUDIT-2026-12-26.md.

## One round, step by step

Start from a clean checkout whose `./mml status` says **VERIFIED**.

```sh
./mml queue                      # sort what is left into tiers (.mml/queue.csv)
./mml auto --batch r1            # rung 0. Minutes of CPU, no tokens
./mml batch check r1
./mml batch merge r1             # the only step that edits the checkout
git add -A && ./mml verify --staged
git commit                       # then: ./mml verify
```

Then repeat with workers on what is left:

```sh
./mml queue
# give each worker docs/WORKER_BRIEF.md and its own slice of .mml/queue.csv
./mml batch status r2            # drafts submitted and exact, per worker
./mml batch spread r2            # copy every draft to its look-alikes once more
./mml batch check r2 && ./mml batch merge r2
git add -A && ./mml verify --staged
```

A batch is a private folder, `.mml/batches/NAME`. It holds full copies of the
source files it changed. `submit` tests a draft inside that copy, so a draft is
always tested together with every draft recorded before it in the same file.
Two drafts that disagree about a declaration fail at `submit`, where the author
can still fix it, not at merge. The checkout is untouched until `batch merge`,
so any number of workers share one checkout with no private copies.

When a copy clashes with what the other file already declares, `submit` drops
the draft's own declaration, uses the file's, and keeps the result only if it
is still exact. When a function is defined after an older one-line declaration
of it with other types, that declaration is rewritten to match. Both are safe
because a trial compares the whole stage program, not one function.

Two batches that touch different files can be merged one after the other.
Two batches that changed the **same** file cannot, because a merge writes whole
files and the second one would find its files changed. This happens easily: an
exact draft is copied to look-alikes in other files, so two worker lists with
no function in common still meet. In the round of 2026-12-25 a paired batch
and a background batch shared 18 files. `./mml batch merge` now refuses in that
case and names the other batch. The way through is to record both sets of
drafts again in one batch:

```sh
./mml batch replay all1 --from duo1 --from bg1     # about 7 minutes for 654 drafts
./mml batch check all1 && ./mml batch merge all1
```

Replay sends every saved draft through the ordinary `submit`, in the order it
was first recorded, files side by side. Nothing is trusted from the old batches
except the draft text, and copies are made again. Run it again after fixing a
draft and it only adds what is missing. `--override FOLDER` takes tidied drafts
from `FOLDER/ARCHIVE/FUNCTION.c` in place of the saved ones. Better still, do
not get there: deal background lists with `--avoid OPENBATCH`.

While a batch is open, nobody edits tracked files. `./mml try` refuses to run
when build inputs differ from the verified commit, which would stop every worker.

## Giving out work

`.mml/queue.csv` is sorted by tier, then by **Leverage**: bytes unlocked across
the whole family of look-alikes, per instruction someone has to write. Work from
the top. A 20-instruction function with 20 look-alikes is worth more than a
300-instruction one with none.

- Give each worker a slice of `standard` rows. Slices must not overlap.
- Do not hand out `reuse` rows. They are filled when their leader is solved.
- A worker stops after about six failed drafts of one function and runs
  `./mml defer` with a note. Deferred functions become `hard` in the next queue.
  Grinding on one function is the main way tokens are wasted. A written rule
  did not hold, so `submit` now refuses a 21st failed draft of one function
  from one worker. `MML_SUBMIT_CAP=N` changes the limit for a shell, and 0
  removes it. That is for a lead with a reason, not for a first-pass worker.
- While another batch is open, add `--avoid THATBATCH` to `./mml queue --deal`.
  It holds back every target with a look-alike in a file that batch changed.
- Set `MML_WORKER=name` for each worker. `./mml batch status` then shows drafts
  submitted and exact per worker, which is how the tiers below were measured.

`./mml brief` puts on one page what a worker used to spend its first several
steps finding: the instructions, the machine draft and where it misses, the
closest solved function, and the declarations the file already has for every
symbol the function touches. The last part matters most. In the first parallel
round three workers described the same things three ways, and reconciling about
1,100 declarations took longer than writing the functions.

## What is measured so far

All on 2026-12-25. Each figure is from a clean `./mml verify` or from the
batch's own `results.csv` and `attempts.csv`.

**Rung 0, commit `4b1282d`.** 6,079 distinct functions remained.

| Step | Result |
| --- | --- |
| Leaders in the queue | 3,166 |
| Translated and tested | 2,845. The other 321 have a jump table |
| Exact from their translation | 686, about one in four |
| Copies to look-alikes that fitted | 725 |
| Look-alikes exact from their own translation instead | 77 of 119 |
| **Verified gain** | **1,115 distinct functions, 119,888 bytes** |
| Cost | about 20 minutes of CPU on 12 cores, no model tokens |

For comparison, the round before it (commit `a360e59`) used three strong-model
workers who wrote drafts by hand and copied them with a private script. It
gained 852 functions for about 1.7 million tokens, and the lead then spent
longer reconciling declarations than the workers spent writing.

**Rungs 1 and 2, the round after it.** Four workers, each given 40 leaders
dealt from the top of the queue by `./mml queue --deal 4 --each 40`, so the
slices are comparable. Each used `brief`, `submit` and `defer` and nothing else.
Tokens are the totals the agent harness reported for each worker.

| Worker model | Targets exact | Deferred | Drafts sent | Functions with copies | Bytes | Tokens | Tokens per function |
| --- | --- | --- | --- | --- | --- | --- | --- |
| Small (Haiku 5.5) | 16 of 40 | 24 | 102 | 91 | 15,504 | 343,073 | 3,770 |
| Mid (Sonnet 5.6) | 35 of 40 | 5 | 137 | 263 | 62,180 | 309,536 | 1,176 |
| Mid (Sonnet 5.6) | 37 of 40 | 3 | 410 | 269 | 68,324 | 131,060 | 487 |
| Strong (Opus 5.6) | 39 of 40 | 1 | 111 | 286 | 75,976 | 294,820 | 1,030 |

A last `./mml batch spread` added 14 functions. **Verified gain: 923 distinct
stage functions, 224,876 bytes, for 1,078,489 worker tokens.** That is 188
exact drafts turned into 1,149 copies, at about 1,170 tokens per function. The
round before it came to about 2,000, and its merge needed a custom script and
several passes of declaration fixes. This merge was one command.

What the table says:

- **The small model is not the cheap rung.** It spent the most tokens, solved
  under half its list and unlocked a third of what the others did. Its
  deferrals still need a second worker. One row is thin evidence, but nothing
  here argues for giving it first drafts.
- **Mid and strong models were close on results.** The mid model is the default
  for rung 1. The strong model is for what the mid one defers.
- **One mid worker ran scripted statement-order variations through `submit`**,
  about 200 of its 410 drafts, against the six-draft rule. It finished with the
  fewest tokens. That is worth a proper tool: a local search over statement
  order costs CPU, not tokens.
  **CORRECTION, later the same day:** the next round tested this at scale and
  it did not hold. See "Scripted variation" under the third round below.
- **Leverage ordering did most of the work.** These 160 leaders were 8% of the
  standard tier and held about a third of its unlockable bytes.

**Third round: a paired batch plus seventeen background workers, commit
`16a2ae4`.** Two lead models shared one batch of 40 groups (`./mml pair`).
One ran out of usage part way and the other finished both lists. Meanwhile
seventeen background workers took lists of about 40 leaders from the standard
tier into a second batch: fifteen mid-model first passes and two strong-model
second passes on what those parked. The two batches were replayed into one and
merged with one command.

| | Paired batch | Background batch |
| --- | --- | --- |
| Hand-written drafts that were exact | 56 | 612 (one through `refine`) |
| Copies to look-alikes | 146 | 302 |
| Distinct functions | 146 | 724 |
| Bytes | 49,376 | 209,212 |
| Failed drafts sent | 265 | 3,662 |

**Verified gain: 870 distinct functions, 258,588 bytes.** The project went
from 4,170 to 5,040 of 8,186 functions. Background workers used about 4.75
million tokens by the harness's count, 4.05 million for the fifteen first
passes and 0.70 million for the two second passes. The lead's own tokens were
not measured. Wall clock was about two and a quarter hours.

What this round says:

- **Leverage is nearly used up.** One exact draft became 6.1 functions in the
  second round and 1.5 in the background batch here. Tokens per exact draft
  rose by about a third, from about 5,700 to about 7,800. Tokens per function
  rose more than five times, from about 1,170 to about 6,600. Of the 1,325
  functions left in the standard tier, 105 have a look-alike. Plan the next
  rounds as one function per draft.
- **A first-pass list of about 40 gave 33 to 46 exact drafts** per mid-model
  worker, counting second drafts for look-alikes the copy could not fit.
- **The second pass is the best value.** Two strong-model workers were given
  the parked drafts, the notes and the lessons so far. They landed 27 of 28
  for 0.70 million tokens. The one that read the compiler's own dumps, by
  running `bin/cc1-27` on scratch copies outside the checkout, landed 11 of 11.
- **Scripted variation.** Of the 611 hand drafts in the background batch that
  ended exact, half needed no failed draft at all, 95% needed at most six and
  99% at most twenty. Eleven cases went past twenty and used 2,412 of the
  3,662 failed drafts. The longest was 1,714 scripted variants of
  ST15/func_8010009C by one worker. None was exact. A second-pass worker
  recorded that function after one failed submit. Another loop of 141 variants
  also failed, and the second pass needed 23. A failed draft costs about a
  second of CPU and few tokens, so the loops were cheap in tokens, but one
  worker spent 35 minutes in one and learned nothing the next worker could
  use. Hence the limit in `submit`.
- **Declarations, not code, caused most failed drafts**: a draft declaring a
  symbol the file declares another way further down. `brief` now lists those
  under "Declared further down this file".
- **Two open batches meet through look-alike copies.** 122 of the background
  batch's copies landed in files the paired batch had also changed. See the
  replay command above.
- **The merge had one bug**, found only because the merge rechecks every
  recorded copy in the checkout: it dropped unindented old-style parameter
  lines as repeated declarations (fixed in `7495d0e`, with a test). One file
  of 67 failed, the checkout was restored and the second merge was clean.
  Keep that recheck.
- **A `pair status` row said exact while 18 look-alike copies were missing.**
  The row now counts copies.

Things that were tried and did **not** pay, so nobody needs to try them again:

- **More translator settings.** On 300 functions the plain setting missed,
  `--gotos-only`, `--no-andor`, `--no-casts`, `--reg-vars`, `--no-stack-spill`
  and `--no-unk-inference` together solved one more.
- **Scripted repairs of known translator mistakes** (pointer arithmetic scaled
  by the wrong size, `-1` for `0xFF`, a sign test written as a mask, signed
  reads through padding bytes). Solved two of 300.
- **Looking for a near-identical solved function.** Only about one remaining
  function in eight has a solved function more than 70% alike. `brief` shows
  the closest one when it is close enough, and it is a help, not a method.

- **Looping source variants through `submit`.** Measured in the third round
  above. Two thirds of all failed drafts went into eleven functions.

The pattern: a draft is either exact from the plain translation or it needs a
reader. Blind variation does not close the gap.

### Jump tables, 2026-12-26

(Written on 2026-12-25. The date in the heading is a day ahead.)

One cause blocked every stage function with a `switch`: 299 leaders and 132
look-alike copies in the queue at 9776e5a, 221,340 bytes of leaders. A table
made by the compiler landed in the wrong place and moved every later table.
The fix was a layout change, not 431 separate fixes:

| | |
|---|---|
| Stage programs laid out by `./mml switches --own` | 36 of 36, each byte-identical afterwards |
| File boundaries marked (`RODATA_FILE`) | 159 |
| Runs of words kept between tables (`RODATA_WORDS`) | 26 |
| Hand-written switch functions tried in a scratch tree | 12, 11 exact on the first draft |
| Switch functions verified in C afterwards (batch `sw1`, 6ead415) | 43 distinct, 49 locations, 11,348 bytes |
| How they were made | 21 by hand from 30 submitted drafts, 27 copies, 1 from the machine pass |
| Machine pass over the hard tier | 1 exact of 554 |

What made it cheap: the question was asked of the whole queue ("what single
cause blocks the most functions?") and answered in a throwaway build tree
where one stage rebuilds in two seconds. Every stage was rebuilt there before
anything was changed in the checkout.

### Split round, 2026-12-26

Batch `split1`, from `452678d` to `d61cc90`. The lead took long functions and
the tools. Twelve mid-model workers took 40 short leaders each, in the
background, from `./mml queue --deal 12 --each 40`. Two strong-model workers
then took what those had parked.

| Who | Leaders | Exact | Recorded copies | Bytes of copies | Tokens | Tokens per copy |
| --- | --- | --- | --- | --- | --- | --- |
| 12 mid workers (Sonnet 5.6) | 480 | 458 | 814 | 213,836 | 3,176,885 | 3,900 |
| 2 second-pass workers (Opus 5.6) | 17 parked | 17, one taken out at the merge | 31 | 10,280 | 454,207 | 14,650 |
| Lead (Fable 5.2) | 13 long families | 13 | 104 | 105,256 | not measured | |

**Verified gain: 818 distinct functions, 291,460 bytes, 948 locations.** The
total went from 41.40% to 54.53% of the bytes.

What the round says:

- **The split works.** A third of the bytes came from thirteen functions. A
  mid model would have parked most of them: the shortest was 114 instructions
  and five were switches. None of the 480 short leaders needed the lead. Five
  of them are still parked.
- **Short functions cost more now.** About 3,900 tokens a copy against 1,170 in
  the second round. The queue is deeper, so a leader has fewer look-alikes
  (1.8 copies each here, 6 then) and more of them need a second draft.
- **The second pass cleared all 17.** Every one was a scheduling or register
  puzzle. The first pass had spent its six drafts and written a note saying
  what differed, and that note is what the second pass started from. Keep the
  six-draft rule. It is what makes the second pass cheap.
- **The six-draft rule mostly held.** 1,011 drafts failed, spread over 578
  functions. One worker went past six on three functions, and it was also the
  slowest (93 failed drafts for 41 exact).
- **One merge, one fix-up.** 949 recorded copies merged into 40 files with one
  command and were all exact in the checkout. One was then taken out by hand
  and ten were renamed (see notes/LESSONS.md, the last section).
- **Declaration clashes were again the main cause of failed drafts and of
  copies left over.** The recipe now in docs/WORKER_BRIEF.md removes them.

Tool changes that came out of the workers' reports:

- `submit` could not record a function when the file declared it as
  `M2C_UNK f();` and a caller was written `f();`. A full prototype refused the
  caller. It now changes only the return type and keeps the empty brackets. It
  also reads old-style definitions. Tests are in `test_ladder.py`.
- A look-alike that did not compile was listed with the first warning in the
  output. It is now listed with the error.

Still open, so a worker should know them:

- `./mml try` does not rewrite an earlier declaration. Use `submit` or
  `./mml lab` for a change of return type.
- `./mml brief` fails on a function another worker has already recorded.
- The compiler build writes `double` constants wrongly (see notes/LESSONS.md).

### Second split round, 2026-12-26

Batch `split2`, from `0b60e60` to `3818f61`. Same split as the round before,
plus a third kind of worker that had not been tried: a strong model given
whole families of look-alikes, with a helper that fits one draft to every
copy.

| Who | Given | Exact | Recorded copies | Bytes of copies | Tokens | Tokens per copy | Tokens per byte |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 12 mid workers (Sonnet 5.6), first pass | 480 leaders | 466 | 605 | 148,568 | 3,529,410 | 5,830 | 23.8 |
| 3 strong workers (Opus 5.6) on what was parked | 15 functions | 14 | 22 | 5,936 | 689,327 | 31,300 | 116 |
| 2 strong workers on many-copy families, with the helper | 11 families | 11 | 100 | 28,508 | 305,604 | 3,060 | 10.7 |
| 6 strong workers, second wave of the same | 48 families | 48 | 160 | 118,764 | 1,304,402 | 8,150 | 11.0 |
| Lead (Fable 5.2) | 21 long families | 21 | 134 | 88,128 | not measured | | |

**Verified gain: 795 distinct functions, 318,100 bytes, 1,022 locations.** The
total went from 54.53% to 68.85% of the bytes. "Bytes of copies" counts every
location. The verified figure counts each distinct function once.

What the round says:

- **Families of look-alikes are the cheapest bytes there are, and a strong
  model should take them.** The second wave matched 48 of 48 families of 300
  to 1,300 bytes each in 4 to 12 minutes a worker, at half the first pass's
  cost per byte. Several of these had been parked by the first pass or judged
  too risky by the lead (ST09/func_8011A09C, nine spilled loop variables). Do
  not hold such families back for the lead.
- **The first pass is no longer the cheap part.** 5,830 tokens a copy against
  3,900 in the round before and 1,170 in the one before that. What is left for
  it is longer and has fewer look-alikes. For the next round, give the first
  pass to the strong model with the helper too, and compare.
- **A second pass on single parked functions is the dearest work** (116
  tokens a byte). It is still right for a function with many copies. For a
  single short function that two models have parked, leave it.
- **The strong workers hardly ever sent a wrong draft.** 2 of their 363
  submits were different, because they tried each draft with `./mml try`
  first. The mid workers sent 278 different drafts for 605 exact.
- **The lead's 21 families were 23% of the bytes.** Two were exact on the
  first draft (ST00/func_80103B58, ST00/func_801041B0). The rest were register
  and ordering puzzles, and what settled each is in notes/LESSONS.md, the last
  section.
- **One merge.** 1,021 recorded copies went into 50 files with one command and
  were all exact in the checkout. By hand afterwards: five macros left defined
  by drafts got their `#undef`, and ST06/func_801189B4, parked because a
  caller's draft had declared it `void`, went in with an `s32` declaration.
- **The merge refused at first** because batch `split1` still holds one
  recorded function in a shared file: ST02/func_801020B0, which cannot link
  until the `double` defect is fixed. `--alone` was the right answer here. It
  will be asked again at every merge until that function is settled.

The helper is now a command. It began as a script in the lead's scratch
folder, and six workers patched their own copies of it during the round:

```sh
./mml twins SPEC.json --batch NAME --show ARCHIVE/FUNCTION      # try one copy
./mml twins SPEC.json --batch NAME --submit --family LEADER      # record the leader and every copy
./mml twins SPEC.json --batch NAME --submit --family --plain Sound_call2 LEADER
```

`SPEC.json` names the leader, the file with its draft, and a declaration for
each shared name a file might lack. The command renames the stage's own
functions and data by their position in the two listings, gives each copy the
return type and first parameter its file declares, works out which
declarations that file needs, tries the result and records it. `--plain NAME`
retries what is left with `NAME` called without a cast, for files that declare
it only by use. Fetch the leader's brief before recording the leader:
`./mml brief` refuses a recorded function, and the command keeps its own copy.

Fixed in the command from the workers' reports, each with a test:

- A later prototype or definition with a narrow parameter (`s8 set`) was
  answered with empty brackets, which clash. It is now copied whole.
- An optional `ret` in the spec sets the return type of every copy, for trying
  a function as `void`. An optional `force` list always adds a declaration.
- A failed submit printed nothing. It now prints the error.

Still open:

- A name that an earlier function declares only inside its own body counts as
  declared, and the copy then fails with "undeclared". Put the declaration as
  the first line of the draft's body for that copy.
- A file that declares one function with two prototypes (ScaleMatrix in ST09)
  refuses any declaration above the draft. Declare it inside the body.
- `./mml try` builds from the checkout and `./mml submit` from the batch's
  copy, so a name another worker's draft declared can pass one and fail the
  other.
- A draft of the wrong length shows every later position as different. One
  worker's script lined the two listings up by instruction first. That belongs
  in `./mml try`.
- The first pass still parks a function whose only difference is its return
  type when a caller's draft declared it first.

### Third split round, 2026-12-26

Batch `split3`, from `73e6392` to `57c23d4`. The standard lists went to both
models side by side, and the strong model got everything the queue calls hard:
families, switch functions, long singles.

| Who | Given | Exact | Recorded copies | Bytes of copies | Tokens | Tokens per byte |
| --- | --- | --- | --- | --- | --- | --- |
| 4 mid workers (Sonnet 5.6), standard lists | 160 leaders | 153 | 160 | 41,440 | 703,982 | 17.0 |
| 5 strong workers (Opus 5.6), standard lists | 200 leaders | 199 | 216 | 54,808 | 1,465,030 | 26.7 |
| 6 strong workers on hard families, with the helper | 64 families | 64 | 236 | 72,628 | 1,031,918 | 14.2 |
| 8 strong workers on single switch functions | 106 functions | 106 | 106 | 49,144 | 1,400,567 | 28.5 |
| 5 strong workers on single many-path functions | 60 functions | 60 | 60 | 35,144 | 1,125,257 | 32.0 |
| 2 strong workers on the 7 largest switch functions | 7 functions | 7 | 7 | 15,404 | 354,466 | 23.0 |
| Lead (Fable 5.2) | 1 function | 1 | 1 | 2,868 | not measured | |

**Verified gain: 707 distinct functions, 249,744 bytes, 786 locations.** The
total went from 68.85% to 80.10% of the bytes. Stage code alone is at 91.31%.
About 6.1 million worker tokens, 66 failed submits in 852. Eight functions were
parked. Nine workers were cut off by a usage limit and resumed (s1 to s4, o5
to o8, h1). For four of them (s1, s3, s4, h1) the token count is the one in
the notice after the resume and may leave out the part before it, so the mid
model's 17.0 is too low by an unknown amount. Do not read a ranking of the two
models into the first two rows.

What the round says:

- **Nothing in the stage code is "lead only" any more.** The lists called
  hard came back 237 of 237: every family, every switch function, every long
  single, and 7 functions of 1,500 to 2,700 bytes in about four minutes a
  list. The lead had held 14 large switch functions back and spent most of an
  hour on one. Two workers did seven of them for 354,466 tokens. Deal the
  large ones like the rest.
- **On standard lists the strong model parked 1 of 200 and the mid model 7 of
  160.** Both are good enough for a first pass. What decides between them is
  the second pass the parked ones need, at 116 tokens a byte last round.
- **Families are still the cheapest bytes** (14.2 tokens a byte), and the
  pool is now empty: no family of two or more open copies is left in the
  stage code.
- **Failed submits were not about the code.** 63 of the 66 did not compile
  in the batch's copy of the file and only 3 were a wrong draft. 40 of the 63
  were in the family lists, where the helper submitted copies whose trial had
  given no result (25 from one worker). Most of the rest passed `./mml try`
  in the checkout and met another declaration in the batch. Both causes are
  closed in the tool now (below).
- **The lead's time went to groundwork instead**, which is the right use: the
  patch that splits the main program's 500 unnamed functions into files was
  built and tested while the workers ran, and is the next thing to commit.

Fixed in the tools from the workers' reports, each with a test where the code
can be tested without game files:

- **`./mml submit ... --dry`** runs submit's own test in the batch's copy of
  the file and records nothing. Use it in place of `./mml try` inside a
  round. It also handles a function that must become `void`, which `try`
  refused with "conflicting types".
- **`./mml twins` tries each copy that way,** so its trial and its submit can
  no longer disagree, and it submits a copy only after an exact trial.
  `--strict` is accepted and does nothing.
- `./mml twins` no longer takes a `RODATA_WORDS` line for a declaration, no
  longer copies a declaration from inside another function's body to file
  level when the file has one of its own, prints the compiler's message when
  a submit fails, and heads its last line "not recorded yet" when it was run
  without `--submit`.
- **`./mml map-main`** lists or prepares the split of the main program's
  unnamed assembly blocks into one stub per function, and `./mml map-stages
  --all` does the same for stage blocks that have no dispatcher in them.

Still open in the tools:

- `./mml brief` lists a name as "Already declared" when the only declaration
  is inside another function's body. Declare such a name inside your own
  body.
- `./mml brief` on a function that is already recorded does not say so. Look
  in `.mml/batches/NAME/results.csv`.
- A draft of a different length shows every later position as different.
  `--all` and a look at the first differing line is still the way.
- Copies made by submit keep the leader's address in their type names.
- `./mml twins` does not carry a changed constant from one copy to the next.
  Such a copy is left for a draft of its own.

### Fourth split round, 2026-12-26

Batch `split4`, from `b590675` to `85ff237`. Two things were new: the main
program was dealt for the first time, to the mid model in lists of 42, and
the last stage functions went to the strong model whatever the queue called
them.

| Who | Given | Exact | Recorded copies | Bytes, distinct functions | Tokens | Tokens per byte |
| --- | --- | --- | --- | --- | --- | --- |
| 7 strong workers (Opus 5.6) on single stage switch functions | 89 | 88 | 88 | 84,980 | 1,957,306 | 23.0 |
| 2 strong workers on the 6 largest stage switch functions | 6 | 6 | 6 | 12,652 | 387,275 | 30.6 |
| 3 strong workers on single many-path stage functions | 38 | 37 | 37 | 43,120 | at least 743,044 | |
| 1 strong worker on stage leftovers, 9 locations with geometry instructions | 7 | 7 | 14 | 8,716 | 233,625 | 26.8 |
| 1 strong worker, second pass on parked stage functions | 9 | 9 | 16 | 4,416 | 176,296 | 39.9 |
| 1 mid worker (Sonnet 5.6) on short functions in newly mapped stage blocks | 30 | 29 | 41 | 5,768 | 285,493 | 49.5 |
| 7 mid workers on the main program | 294 | 249 | 280 | 64,152 | at least 1,064,979 | |
| 2 strong workers on long main-program functions | 26 | 23 | 25 | 21,992 | at least 294,421 | |
| Machine translation of the main program, no model | 534 | 37 | 39 | 4,136 | none | |

**Verified gain: 534 distinct functions, 250,796 bytes, 548 locations.** The
total went from 80.10% to 91.40% of the bytes. Stage code is at 99.90%, with 9
functions left. The main program went from 20.85% to 46.45%. At least 5.1
million worker tokens, 8 failed submits in 472. 53 functions were parked. Two
of the 534 went in by hand after the merge (see the first point under "What
the round says"). "At least" marks a count taken from the notice after a
worker was resumed, which may leave out the part before it. Do not read a
price per byte into those rows.

What the round says:

- **The mid model does the main program at about the rate it did stage
  code.** 249 of 294 exact on the first pass, 45 not done, 6 failed submits.
  Most of the parked ones are 2 to 20 words off with a register or order
  puzzle and are second-pass work for the strong model.
- **The stage code is finished as far as workers go.** 147 of 149 stage
  functions given to the strong model were exact, including the six largest
  switch functions, both functions that had waited on the compiler's `double`
  constants, and the first functions with geometry instructions. What is left
  in the stages is one wrong boundary and a few functions that wait for a
  link name or a layout fix.
- **Failed submits are close to gone.** 8 in 472, against 66 in 852 in the
  third round. `submit --dry` did that.
- **Two finished functions were blocked by a neighbour's draft.** A draft
  that declared a still unmatched function with the wrong return type was
  recorded as exact and stopped that function from being recorded later. Both
  were fixed by hand after the merge. `submit` now refuses such a draft.
- **Several workers found the same kind of difference that no source form
  could fix,** a nop next to a multiply or divide, or the operand order of one
  `addu`. It was the assembler step. The lead fixed it while the workers ran.
  In dry tests nine parked drafts then were exact with no change to their
  source, and two more after a small change. A draft of the right length with
  only such differences is a tool problem: park it and say so.
- **Workers break the rules in small ways when a list is long.** One ran
  scripted sweeps of dry runs, two submitted look-alikes that were not on
  their lists, two ran a read-only `git status`. Nothing was damaged. The
  prompts for the next round say each of these in one line.
- **The lead's time went to groundwork again:** the main program's jump-table
  layout, the assembler step, the reader for geometry functions and the two
  tool guards below.

Fixed in the tools from the workers' reports, each with a test:

- **The assembler step** matches the original assembler in six more cases
  (`tools/verify/patches/maspx-pause.patch`, applied by `./mml setup`). The
  list is in notes/LESSONS.md, "The assembler step".
- **`./mml switches --own` lays out the main program's jump tables too.** A
  switch function there is now ordinary work, as in the stages.
- **`./mml brief` reads a function that uses the geometry unit.** The split
  leaves such a function as raw `.word` lines. The brief shows instructions,
  names and labels again, and lists the data that has no link name with its
  nearest named neighbour.
- **`./mml submit` refuses a draft that declares a stub in the same file with
  another return type,** and names the type the file uses.
- **A result of another length is also shown lined up by instruction,** so
  one added instruction is one place and not every position after it. Four
  workers had written their own script for this.

Still open in the tools:

- Each draft with geometry instructions carries its own guarded copy of the
  macros. One shared header should replace them.
- `stage_talk_update.h` declares `Moji_flag` as bytes. Four exact functions
  carry a workaround for it (notes/LESSONS.md, "Still open after this round").
- Data used only by geometry functions has no link name. A draft reaches it
  through a named neighbour plus an offset.
- A machine draft in a main-program brief often does not compile as it is.
- The queue does not yet mark the four functions that are hand-written
  assembly in the original. Do not deal them: rock_neo/func_80017618,
  func_800176A4, func_800176DC, func_80017734.
- `./mml twins` cannot map the copies of a function with geometry
  instructions.

### Fifth split round, 2026-12-26

Batch `split5`, from `bdc4667` to `d54606e`. The rest of the main program,
dealt to the strong model in 22 lists by kind: jump tables (w), geometry
(g), many paths (h), and a second pass on functions parked the day before
(q). The round was stopped once at the usage limit and picked up from the
batch.

| Who | Given | Exact | Tokens |
| --- | --- | --- | --- |
| 13 strong workers (Opus 5.6) that finished and reported | 126 | 102 | 3,812,738 |
| 9 strong workers stopped at the usage limit, and the lead | | 92 | not known |
| Twin fill by script after the merge (stage locations tried) | 861 | 548 | none |

**Verified gain: 194 distinct functions, 156,828 bytes** (193 in the main
program, 1 in a stage), and 549 more stage locations. The total went from
91.40% to 98.46% of the bytes. The main program went from 46.45% to 90.55%.
The 13 reporting workers reported no failed submit. 24 of their 126 were
not matched, 18 of them parked with a note.

What the round says:

- **Stopping at the usage limit lost nothing that was recorded.** The batch
  keeps every exact submit. Write the hand-over note before stopping the
  workers, then stop them: the nine stopped lists and the lead account for
  92 of the 194.
- **Lists by kind work for the strong model too.** Geometry: 20 of 22 at
  about 46,600 tokens a function. Many paths: 55 of 59. Jump tables: 19 of
  21.
- **A second pass pays only while the reason is a source puzzle.** q1 was 8
  of 18, and none of its 10 misses was one: 8 routines written in assembly, 1
  compiler crash, 1 function from another assembler. The one jump-table miss
  (func_8004BDC8, 9,532 bytes) was the assembler step.
- **Four small tool faults cost every worker a little** and were fixed after
  the round (`17ed790`): a brief that named a callee `__gnu_compiled_c`, a
  look-alike copy that kept the leader's type names, `brief` saying "found 0"
  for a function already recorded, and the lined-up view listing call targets
  as different when lengths differ.

### Sixth split round and the close-out, 2026-12-26

Batches `split6` to `split8`, from `17ed790` to `0d8c387`. One function to a
worker where it was long, two or three where short. Then the lead took the
parked ones.

| Who | Given | Exact | Bytes | Tokens | Tokens per byte |
| --- | --- | --- | --- | --- | --- |
| 10 strong workers (Opus 5.6) | 22 | 18 | 14,868 | 1,642,885 | 110.5 |
| Lead: header fix for Sce_flag_on | 1 | 1 | 580 | | |
| Lead: assembler step, drafts unchanged | 8 | 8 | 15,892 | | |
| Lead: one missing stage symbol, draft unchanged | 1 | 1 | 80 | | |
| Lead: compiler crash, draft unchanged | 1 | 1 | 432 | | |
| Lead: second twin fill with repairs (stage locations) | 313 | 258 | | none | |

**Verified gain: 29 distinct functions, 31,852 bytes.** The total went from
98.46% to 99.90% of the bytes: 8,162 of 8,186 functions. The main program is
at 99.54% (1,105 of 1,122), distinct stage code at 99.96% (7,057 of 7,064).

What the round says:

- **The last functions cost two to five times the round-four rates a byte**
  in worker tokens (110 against 23 to 50), and still matched: 18 of 22.
- **Half of the round's bytes came from tool fixes, not from drafts.** Ten
  drafts that workers had finished and parked were exact unchanged after
  three fixes (16,404 bytes). The time to look at the tools is when the
  parked notes start to say "one nop" (checklist line 13).
- **A parked note is worth more when it says what differs.** "One extra nop
  after the last divide, before the stores" led to the rule in one step.
  "Right length, registers differ" did not.
- **24 functions are left and none waits for a draft:** 7 stage rows with a
  wrong boundary, 16 routines written in assembly in the original, and one
  function tuned by hand or written with register variables the rules
  forbid. notes/LESSONS.md, "What is left", has each one. All three kinds
  are questions about the fixed function list, and the owner decides them.

### Close-out of the list, 2026-12-26

From `c953304` to `41197ae`. The owner approved three changes to the fixed
list, and the functions they opened up were matched in batch `split11`.

| Step | Who | Result |
| --- | --- | --- |
| Four wrong cut points corrected (`332a5bd`) | lead | 3 functions matched at once from prepared C |
| Seventeen functions that were assembly in the original counted apart (`a8b5f73`) | lead | main program complete |
| Five blocks of stage code that were filed as data listed (`bca8f12`) | lead | 41 new rows, 25 distinct functions to write |
| Copies of matched functions placed in the new rows | `tools/verify/twinfill.py` | 5 placed, 3 failed on types |
| 16 short stage 18 functions | 2 cheap workers (Sonnet) | 15 exact, 1 parked on a declaration |
| 10 short stage 1B and 0C functions | 1 cheap worker (Sonnet), 177,000 tokens | 9 exact, 1 parked |
| 2 long switch functions (624 and 1,940 bytes) | 1 strong worker (Opus), 209,000 tokens | both drafts exact once the tables were laid out |
| The parked ones, the tables and ST14 func_8010D984 | lead | all exact |

**Verified at `41197ae`: every listed function is C** (8,190 of 8,190,
2,225,448 bytes), and all 10,145 stage locations. The 17 counted apart stay
assembly (1,612 bytes). `./mml test --linked` passes and `./mml queue` is
empty.

What the round says:

- **Ask what kind of thing each leftover is before trying to match it.** The
  24 leftovers of the round before were three kinds of list question, not
  matching problems: wrong cut points, routines that were never C, and code
  the list did not have. Each got its own recorded answer
  (`tools/verify/baseline/AMENDMENTS.md`).
- **Listing more code lowers the percentage first.** It fell from 99.99% to
  99.68% when the five blocks were listed and came back as they were
  matched. Say so before the owner sees the lower figure.
- **The last three puzzles fell to reading the compiler, not to more forms.**
  ST14 func_8010D984 had 22 forms tried before. Reading `adjust_priority`
  and `allocno_compare` named the cause, and fourteen more forms confirmed
  it and settled the registers. notes/LESSONS.md, "Three compiler rules,
  read from the scheduler's source".
- **A worker's "one instruction pair sits too low" is a statement-order
  question first.** ST0C func_80100A40 needed x, y, z in field order.
- **Where `./mml switches --own` declines** ("has file marks, and tables
  outside its piece. Lay it out by hand."), the hand layout was one line a
  stage: start the C file's `.rodata` piece at the first table of its first
  function, and leave anything before that as `rodata`. Check that the next
  table is still a multiple of 8 bytes from the new start. Then
  `./mml verify --staged`; `./mml try` refuses once a yaml has changed.

### Weapons and support, 2026-12-26 and 27

From `6cd4284`. The audit of 2026-12-26 had found the game's own code in 12
weapon programs and the support program outside the list. The owner
approved listing it, and it was matched in batches `arm1` to `arm5`.

| Step | Who | Result |
| --- | --- | --- |
| Layouts, cut check, origins for three load addresses, 176 rows listed (`6cd4284`) | lead | 121 distinct functions to write, 5 more already copies of matched code |
| Machine translation (`./mml auto`, batch `arm1`) | tool | 8 distinct functions |
| 90 short and middle functions, three lists of 30 | 3 cheap workers (Sonnet), 925,000 tokens | 59 exact, 31 parked with a note |
| 15 long or switch functions | 2 strong workers (Opus), 508,000 tokens | 10 exact, 5 parked |
| Weapon data named `W_ADDRESS` (`454e187`), 27 parked weapon drafts sent in again | lead | 23 exact unchanged; the other 4 had a second difference |
| The switch function with its table, 11 small look-alikes of matched functions | lead | all exact |
| 7 parked functions, from the drafts and notes | 1 strong worker (Opus), 290,000 tokens | 6 exact, 1 parked |
| The pause after a load in the assembler step | lead, in a second copy of the repository | 1 function exact, every other program unchanged |
| The last function, by trying 360 statement orders | lead, 13 seconds of compiling | exact |

**Verified: every listed function is C**, the weapon and support programs
included. `./mml status` gives the figures; `./mml test --linked` passes and
`./mml queue` is empty.

What the round says:

- **A second pass from parked drafts is cheap and works.** Six of seven for
  290,000 tokens, with the first worker's draft and one-line note as the
  whole brief. A parked function costs little if its note names the
  difference exactly.
- **One difference repeated across many parked drafts is a tool fault.**
  Twenty-three drafts waited on one naming rule of the assembler step. The
  workers said "not source" in their notes; read the notes together before
  planning a second pass.
- **Count a suspected assembler rule in the original programs before
  changing the step**, and change the step in a second copy of the
  repository while workers use the first. notes/LESSONS.md, 2026-12-27.
- **Search statement orders by machine.** The last function had cost two
  workers most of a budget each. Compiling every order of its six
  independent statements took 13 seconds.
- **Gate a commit on the verification's exit status**, never on a `grep` of
  its output.

## Known limits

- Machine-translated functions are byte-exact but unread. They carry the line
  `Machine translation. Byte-exact, not yet read or named by a person.` and
  reach fields by raw offset through `include/auto_draft.h`. Count them with
  `grep -rc "Machine translation" src`. Naming them is separate, cheaper work.
- A switch function in a stage file is an ordinary target since 2026-12-26
  (see Switches below). In the main executable a jump table still needs its
  own data piece, laid out by hand as notes/LESSONS.md describes.
- A copy is made by swapping symbol names and changed numbers. When a look-alike
  uses a named struct field at a different offset, the copy fails and `submit`
  lists it. Write a second draft for one of the listed ones and it is copied on.
- The function list the percentage is measured against is the July list
  (`tools/verify/baseline/july.csv.gz`, never edited) with recorded
  corrections on top (`amendments.csv`, `by_hand.csv`, and `AMENDMENTS.md`
  for the reason, evidence and approval of each). `./mml verify` still
  refuses any other change to the address set. A correction needs the
  owner's approval.
- Seventeen functions in the main program were assembly in the original and
  stay assembly (`by_hand.csv`). func_8002E3D0 would likely compile with
  file-scope register variables, which the rule against pinning forbids.
- Coverage excludes Sony's library inside the main program and the boot
  program. The 12 weapon programs and the support program are on the list
  since 2026-12-26 and are counted with the stages. The list has only what
  `./mml status` names.
- The verified stage figure counts distinct functions. Every stage location
  is C as well since `41197ae`. Keep it so if code is ever listed again: run
  `tools/verify/twinfill.py` after each merge.
- `./mml submit --all` did not copy an exact draft on to the other stage
  locations with the same bytes in batch `split10`, and its output named
  neither copies nor misses. The worker submitted the draft at each location.
  Not looked into yet.
- `bin/cc1-27` carries one 13-byte fix for a crash of its 64-bit build
  (`tools/verify/toolchain.py`). Other calls without a declaration may still
  cut a pointer: a segfault of the compiler is to be reported, not written
  around.
- `./mml submit` hides the comparison in one case. When the first compile
  fails on "conflicting types" and the retry with the declaration changed
  compiles and differs, it prints the first error, not the differences.
  Until fixed: build a whole file with the declaration changed and use
  `./mml try FUNC --archive X --file FILE --all`.
- `./mml submit` does not retry on "argument `x' doesn't match prototype"
  (an old-style definition under a full prototype), and it rewrites an old
  declaration only when it starts in column 0. A declaration inside another
  function's body is missed. The lead changes the declaration after the
  merge and places the draft by hand.
- `./mml submit --dry` shows no instruction comparison when the link fails
  for a jump table that is still in a data file. Lay the table out first.
- None of these three has a test, and no unmatched function is left to try
  a fix on. Fix them when code is next listed.
- `./mml brief` says "no named jump table" for a switch whose table another
  program's symbol names (SUPPORT func_801D8824, whose table is at
  `SUPPORT_PROGBIN_LOAD_ADDRESS`). It does not say that the link is blocked
  until the function and its table are placed together.
- A macro that an earlier function in the file `#undef`s shows up in a
  draft only as "undefined reference" at link.
- `tools/verify/twinfill.py` left 2 of 14 copies to the lead in batch
  `arm6`: one needed a type from a header the target file did not include,
  and one empty function was called with arguments and needed empty
  brackets.

## Two workers on one verified checkout

Run `./mml setup` after updating from an older checkout. It upgrades only the
known previous maspx hash and verifies the new one. A clean build is required
before starting a queue. The division patch preserves spacing after mflo/mfhi
and lets signed division go through the normal zero and overflow checks.

For a shared machine, the lead starts a fresh batch on a verified commit.

```sh
./mml queue
./mml pair start --batch duo1 --each 20
./mml pair status --batch duo1
```

The assignment file is `.mml/batches/duo1/pair.csv`. Families are assigned as
units. A worker may try another copy within its own family. Each worker uses
a different scratch directory and the same batch. See WORKER_BRIEF.md.
The snippets below illustrate the two shells. Set the role in each shell.

```sh
export MML_WORKER=claude  # use codex in the other shell
./mml pair status --batch duo1
# brief, refine, submit or defer assigned targets
./mml pair done --batch duo1
```

The shared source copies are replaced atomically. Concurrent changes to one
file force another linked check under the file lock. The lead leaves
MML_WORKER unset, inspects open and deferred work, then runs these commands
after both workers signal completion. Stop on a failed check.

```sh
./mml pair status --batch duo1
./mml batch spread duo1 && ./mml batch check duo1 && ./mml batch merge duo1
```

The last column of `pair status` counts the look-alike copies of each group.
`exact` with copies `LEFT` means someone still has to write a draft for one of
the left ones. If one worker stops early, the other may take over its role
name and finish its rows. Background workers on other functions use a second
batch, dealt with `--avoid duo1`. If that batch still ends up in the same
files, replay both into one before merging.

Review the diff and stage only the intended files. Run `./mml verify --staged`,
commit, then run `./mml verify`, `./mml test --linked` and `./mml queue`.
Keep HEAD, the queue and tracked inputs fixed while workers are active.
A done signal means the worker stopped. It does not certify every row.
The files and locks live under the ignored .mml directory. A second machine
cannot join this pair via Git alone.

## Bounded near-miss search

```sh
./mml refine FN --archive STxx --batch NAME --draft /tmp/attempt.c --budget 12
```

Omit --draft for an m2c seed. The budget includes the first compilation.
The search moves nearby declarations or simple stores and tests an omitted
first pointer argument when the main executable has a known two-integer
callee. It scores differing instructions and uses the complete linked image
for acceptance. Results stay in the batch's refined directory. Read best.c.
Use submit for an approved draft or --submit to record and spread a linked
match directly. Exit 1 means the best draft still differs. Try this selectively.
In the first sample, ordering alone closed no previous misses. Combining
argument recovery with ordering closed ST02/80102D54 and ST15/80100FF0
in four trials each. For a function already in C, test an edited complete
source file with `./mml try FN --archive STxx --file FILE`. Submit accepts stubs.

## When a draft is a few instructions off

In this order. Each step is cheaper than the next hand attempt.

1. Look for a local that only holds an expression, and write the expression at
   each use instead. A variable assigned once is moved by the compiler to just
   above its first use, which reorders loads and stores around it.
2. Ask the compiler a narrow question with `./mml lab FILE.c`: a small C file
   that stands on its own, compiled with the real flags, assembly printed in
   milliseconds. Add `--passes DIR` to see the instruction order after each
   scheduling pass when the question is "why is this above that".
3. Sweep a few named choices by script. `./mml try FN --archive STxx --draft
   FILE` takes under a second and prints the number of differing instructions.
   Write the draft once as a template with three or four choices, try every
   combination and sort. 125 drafts took 70 seconds for ST04/func_801094D8
   and seven were exact, after seven hand attempts had failed.
4. `./mml refine` (above) only when the difference is the order of plain
   stores or declarations.

The measured cases are in the last section of notes/LESSONS.md.

## Switches

A function with a `switch` is written, tested and merged like any other
function. `brief` prints its jump tables, `submit` checks that the table the
compiler makes lands where the original has it, and the machine pass tries it.

This works because each stage C file owns the jump tables of its own
functions. Before every build, an unmatched function gets its tables written
at the top of its own listing, so stubs and C functions put their tables in
the same place, in source order. Two macros in the sources keep the rest of
the read-only data in place. Leave both where they are:

- `RODATA_FILE(01);` marks where a file of the original program began. Tables
  below it are aligned from a new start.
- `RODATA_WORDS(D_80100244, "0x..., 0x...");` holds words between two tables
  that no listing accounts for. Delete one only when C code emits those bytes.

The design and its rules are in `tools/verify/stage_rodata.py`.

```sh
./mml switches --own                                  # lead: lay out the tables
./mml switches --batch survey --copies                # decode every table
./mml switches --batch survey --drafts --limit 10     # machine drafts to read
```

**Run `./mml switches --own` after new C files are made in a stage or in the
main program**, for example with `./mml stage-map` or `./mml map-main`. It
needs a clean, verified checkout and a work queue from the same commit,
changes the configurations and sources, and prints the next command
(`git add -A && ./mml verify --staged`). On a stage that is already laid out
it changes nothing. A new stage C file whose tables are not laid out yet still
builds. Its switch functions report CHECK LAYOUT until the command is run.

The survey commands decode tables against the verified image: the address
calculation, the bounds test and the labels inside the function. The survey
lives in `.mml/batches/NAME/switches/COMMIT/`. Treat those files as generated.

The main executable is laid out the same way since the fourth split round
(`./mml switches --own --archive rock_neo`). Its configuration keeps the
`header` line first, and its own functions share one read-only data area with
the library's. Never change a reference or the verifier to accept a miss.

## Further experiments

- Improve copy adaptation across different field layouts.
- Name and type machine translations in small, independently checked batches.
- Put the compiler's own dumps in `brief` for a near miss. The worker that
  read them by hand had the best record of the third round.
- `./mml refine` ran one trial where several were expected. Check it before
  relying on it again.
- Let a recorded draft be replaced by a tidier one that is also exact. Today
  the first exact draft is final within its batch, and replay's `--override`
  is the only way round it.

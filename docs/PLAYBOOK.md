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
| 3 | The lead | highest | hard tier: jump tables, layout changes |

Two rules make it work.

1. **Never write what a machine can produce.** Rung 0 runs first on everything.
2. **Never write the same function twice.** Thousands of functions are the same
   code with different addresses and numbers. An exact draft is copied to every
   look-alike and each copy is tested. Nobody stamps them out by hand.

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
  Grinding on one function is the main way tokens are wasted.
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

**Rung 0, commit `afbb62b`.** 6,079 distinct functions remained.

| Step | Result |
| --- | --- |
| Leaders in the queue | 3,166 |
| Translated and tested | 2,845. The other 321 have a jump table |
| Exact from their translation | 686, about one in four |
| Copies to look-alikes that fitted | 725 |
| Look-alikes exact from their own translation instead | 77 of 119 |
| **Verified gain** | **1,115 distinct functions, 119,888 bytes** |
| Cost | about 20 minutes of CPU on 12 cores, no model tokens |

For comparison, the round before it (commit `78d925f`) used three strong-model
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
- **Leverage ordering did most of the work.** These 160 leaders were 8% of the
  standard tier and held about a third of its unlockable bytes.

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

The pattern: a draft is either exact from the plain translation or it needs a
reader. Blind variation does not close the gap.

## Known limits

- Machine-translated functions are byte-exact but unread. They carry the line
  `Machine translation. Byte-exact, not yet read or named by a person.` and
  reach fields by raw offset through `include/auto_draft.h`. Count them with
  `grep -rc "Machine translation" src`. Naming them is separate, cheaper work.
- For a jump table use the scratch switch check below. Ordinary linked trials
  reuse the old data layout.
- A copy is made by swapping symbol names and changed numbers. When a look-alike
  uses a named struct field at a different offset, the copy fails and `submit`
  lists it. Write a second draft for one of the listed ones and it is copied on.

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

## Switches

```sh
./mml switches --batch survey --copies
./mml switches --batch survey --drafts --limit 10
./mml switches 80111524 --archive ST03 --batch survey
./mml switches 80111524 --archive ST03 --batch survey --check /tmp/attempt.c
```

The first command decodes tables without running m2c. By default only
non-reuse rows are selected. --copies includes remaining distinct siblings.
The named form writes one draft. The survey lives in
`.mml/batches/NAME/switches/COMMIT/`. Treat these files as generated.
The scanner checks the address calculation, bounds test and in-function
labels against a verified image. Repeated case destinations are preserved.
On 2daaac2 all 458 candidates decoded and 439 produced drafts. Drafts carry
zero progress credit. The normal auto pass skips computed jumps.

For a single contiguous stage table, --check rebuilds the program in scratch,
compares the address, size and whole program, and writes exact.diff only on
success. The report prints the log directory. Review the patch before applying
it on a clean checkout outside worker rounds. The full verification sequence
above is still required. Main-game checks, multiple tables, disjoint data
owned by the same file and extra constants may require a manual split.
Use the jump-table notes in notes/LESSONS.md. Keep the surrounding data in
place. Never change a reference or the verifier to accept a miss.

## Further experiments

- Improve copy adaptation across different field layouts.
- Name and type machine translations in small, independently checked batches.

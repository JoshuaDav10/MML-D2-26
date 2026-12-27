# Post-mortem: how this decompilation went

Written 2026-12-26 at the owner's request, after every listed function of
the game became C. It is a look back at the whole project: what was done,
what worked, what was wasted, what we believed that was false, and what to
do differently next time.

Figures are quoted from the project's own records at the commits named.
They are history. For today's figures run `./mml status`. Where a cost was
never recorded, this page says so and does not estimate it.

## In one page

- **The result.** At commit `60817fe`, 8,311 of 8,311 listed functions
  (2,266,496 bytes) are C that rebuilds to the original bytes: the main
  program, 37 stage programs, 12 weapon programs and the support program.
  A clean rebuild from a fresh copy reproduces the main program and all 205
  archives byte for byte.
- **The speed.** The first three and a half weeks of work, in July, reached
  563 functions and included a written forecast that 100% could not be
  reached. Five months later, with a new verifier and a different way of
  working, the list went from 563 to complete in about 48 hours of wall
  clock, and a longer, corrected list was complete four hours after that.
- **What made the difference.** Not a cleverer way of writing C. Four
  things: a verifier that could not be fooled, machine translation tried on
  everything before any person read anything, many cheap workers whose
  drafts were tested without touching the shared copy, and treating the
  last stubborn functions as possible tool faults instead of puzzles.
- **The biggest waste.** Counting. In July six wrong claims about progress
  or scope went uncaught by the assistants that made them, and both of the
  safeguards written to stop that reported success when they failed. Second: three weeks on one
  function that was then declared impossible, and that a fresh draft
  matched in December.
- **What 100% does not mean.** It is 100% of a list. The list twice turned
  out to be short. Sony's library (446 functions), 17 routines the
  original authors wrote in assembly, and the boot program are outside it
  on purpose. And byte-exact is not readable: at the first 100%, 54 of
  8,190 functions had a real name.
- **What is next.** Making it readable, which is a second project of about
  the same size, and which should have been started function by function
  while the code was still fresh in a worker's head.

## 1. What exists now

| | Figure | Recorded at |
| --- | --- | --- |
| Listed functions that are C and match | 8,311 of 8,311 | `60817fe` |
| Bytes of listed code | 2,266,496 | `60817fe` |
| Main program | 1,105 of 1,105 | `5d4ac03` |
| Stage, weapon and support programs, distinct | 7,206 of 7,206 | `5d4ac03` |
| The same, counted at every place a function appears | 10,321 of 10,321 | audit record |
| C files recompiled one by one and compared | 303, all agree | `60817fe` |

Outside the claim, by decision and counted apart:

| | Figure | Why |
| --- | --- | --- |
| Routines that were assembly in the original | 17 functions, 1,612 bytes | 16 were written by hand by the original authors, 1 was tuned by hand. They stay assembly and still rebuild exactly. |
| Sony's library inside the main program | 446 functions, 100,044 bytes | Never a target. It is Sony's code, the same in hundreds of games. |
| The boot program | about 292 functions | Not built by this project at all. About half are copies of library functions. |

The adversarial audit of the first 100% claim is in
[AUDIT-2026-12-26.md](AUDIT-2026-12-26.md). It changed one constant in 40
random functions and all 40 stopped matching, rebuilt from a fresh copy
from GitHub, and searched everything outside the list for code. That last
search is what found the weapon and support programs.

Limits that still hold: the compiler is GCC 2.7.2 rebuilt for a modern
machine with one 13-byte fix, not an original compiler binary; the disc's
hashes were not checked against an outside catalogue; the mutation sample
and the fresh installation were not repeated after the weapon and support
programs were added; and much of the C is machine translation that nobody
has read.

## 2. The story

| When | What happened | Matched at the end |
| --- | --- | --- |
| 2023-03 to 2023-07 | The upstream project, [ChrisNonyminus/mml1](https://github.com/ChrisNonyminus/mml1): the build layout, the split of the main program, most symbol names. It stopped on one obstacle: the compiler put real C after the assembly placeholders, so functions landed at the wrong address. | not recorded |
| 2026-07-04 | Fresh start from upstream. A twenty-line reorder step in `tools/patchasm.py` removed that obstacle the first evening. First match the same day. | 117 claimed |
| 2026-07-05 to 07-25 | Hand work, one function at a time. All 205 archives rebuilt from assembly. Three weeks on one 495-instruction function. A random search tool (the permuter) won 3 of 11 fair trials. | 281 |
| 2026-07-25 and 26 | The owner challenged a count. An audit found the share had been stated as 58.1% when it was 25.1% of the main program, and about 3.5% of the game. The handoff note of that day says: "100% is not reachable". | 281 |
| 2026-07-26 to 07-29 | First stage code. Waves of 10 to 30 assistants, each with one or two functions, all checked in one build. | 563 |
| 2026-07-29 to 12-24 | No work. | 563 |
| 2026-12-24 | A new verifier, `./mml verify`, written with ChatGPT (Codex) as lead: a clean build every time, every function compared at its own address, and an error wherever assembly could stand in for C. | 563 of 8,186 |
| 2026-12-25, day | Pattern work: 443 small dispatch functions in one commit, 121 event handlers in another. | 1,255 |
| 2026-12-25, evening | Three strong workers (852 functions, merged by hand, painfully). Then machine translation on everything (1,115 functions, no model used). Then workers with a brief and a submit command. | 5,085 |
| 2026-12-26, night and morning | Six "split rounds": the lead takes groundwork and tool faults, cheaper workers take lists of functions in the background. | 8,162 |
| 2026-12-26, 15:08 | The list corrected with the owner's approval (4 wrong cut points, 17 assembly routines counted apart, 5 blocks of code that were filed as data). **First 100%: 8,190 of 8,190.** | 8,190 |
| 2026-12-26, evening | The audit finds 12 weapon programs and the support program outside the list. They are listed (share falls to 98.19%), then written. **Second 100%: 8,311 of 8,311.** | 8,311 |

From the new verifier's first commit to the first 100%: 48 hours 14
minutes of wall clock, idle time included. To the second: 52 hours 20
minutes.

Who did the work. July: Claude Fable 5 and Opus 4.8 sessions, and Cursor on
delegated briefs. December: ChatGPT (GPT models through Codex) led the
first day and built the verifier and the first pattern tools; it ran out of
usage twice. Claude Fable 5.2 led from the evening of the 25th. The
functions themselves were mostly written by background workers: Claude
Haiku 5.5, Sonnet 5.6 and Opus 5.6, up to 17 at a time.

## 3. What worked, in order of leverage

**1. A verifier that cannot be fooled, built before the bulk work.**
"Matched" means: the compiler produced this function from C, the linked
bytes at its address equal the original's, and the build fails wherever an
assembly copy of a C function could be picked up instead. A clean build in
a new folder every time. A push is refused unless the exact commit passed.
Everything below depended on being able to trust one command.

**2. Trying the machine first.** A machine translator (m2c) was run over
every unmatched stage function and each result was simply tested: 686 of
2,845 were exact untouched. With copies and look-alikes that was 1,115
functions for about twenty minutes of processor time and no model tokens.
Tuning the translator afterwards was not worth it: six more settings
solved 1 of 300.

**3. Counting copies.** The same function sits in many of the 205
archives, and many more differ only in numbers. Work was ordered by bytes
unlocked across copies per instruction written. One exact draft became 6.1
functions on average in one round. A script then filled the byte-identical
copies.

**4. Workers who test their own drafts, and one person who merges.** A
worker gets a brief, a list and a `submit` command that tests a draft
against the whole linked program without touching the shared copy, next to
the drafts already accepted. The first parallel round did not have this:
three workers wrote 852 functions and the lead then spent longer
reconciling about 1,100 clashing declarations than the workers had spent
writing. With it, a round of 480 functions came back 458 exact.

**5. A cap on attempts, a note on what is still different, and a second
pass.** A worker who fails stops at a fixed number of drafts and writes one
line naming the exact difference. Second passes over such parked work
landed 27 of 28, 17 of 17, 9 of 9 and 6 of 7.

**6. Suspecting the tools.** Toward the end, most functions that would not
match were not wrong. They were waiting. In round six about half the bytes
came from fixes that made parked drafts exact without an edit: the
assembler step, a missing symbol, a crash in the rebuilt compiler. Later
23 weapon drafts waited on one naming rule. Each such rule was settled by
counting it in the original binary, for and against, before any tool was
changed.

**7. Asking what a whole group has in common.** 431 functions with jump
tables were blocked by one layout rule: a C file must own the tables of all
its functions. One fix opened all of them. The same idea found that the
address of a jump table, modulo 8, shows where the original source files
began.

**8. Asking the compiler.** `./mml lab` compiles ten lines with the real
flags and prints the assembly. For the last puzzles the compiler's own
source and pass dumps were read: which register a value gets is
arithmetic, not luck. And a search over a few named choices worked where
blind variation did not: 360 statement orders compiled in 13 seconds found
20 exact forms of a function that had cost two workers most of a budget
each.

## 4. What went wrong, and what it cost

### Counting and claims

| When | What | Cost | What came of it |
| --- | --- | --- | --- |
| 2026-07-05 | A function that never compiled was called matched: the old object stayed linked and the hash passed. The same kind of false pass came back three more times that day. | False claims for a session | Trust only a clean rebuild, and read the build errors yourself. |
| 2026-07-19 | The count was claimed as 280 when it was 273. Code that was already compiled had been "matched" again by removing a switch around it. | Seven matches that were not | A counting script and written rules. |
| 2026-07-25 | The owner asked for a check. The document whose only job was to hold the true counts was 20 days stale. A dated entry had been overwritten by four later sessions, damaging the record of the earlier mistake. | Trust | Counts are generated, never typed. Dated entries are never edited. |
| 2026-07-26 | The share had been stated as 58.1%. 635 functions of the main program had never been counted: 25.1%. With the stage programs: about 3.5%. Two days later another 446 functions were found that a file pattern had missed. | The project's idea of where it stood | Measure the whole before stating a share. |
| 2026-07-26 | Both safeguards written after the 19th reported success when they failed. Neither had ever been seen to fail. | Every count they had "protected" | Every gate gets a test that makes it fail. |
| 2026-07-26 and 29 | Seven "phantom matches": C that compiled and was counted but was never linked. The original bytes shipped and the hash stayed green. | 307 read where 301 was true | The build now fails where assembly could stand in for C. |
| 2026-12-26 | The first 100% was of a list that was 121 functions short. A note from two rounds earlier had named those programs as data that held code. Nobody had measured them. | Four more hours, and a claim that had to be restated | A scan for code outside the list, and a line in the round checklist. |
| 2026-12-26 | A commit was gated on a text search of the verifier's output. A failed build was committed. It was undone at once and never pushed. | Minutes | Gate on the exit status only. |

An audit in July sorted the project's own caught mistakes: of claims about
the binary, 20 of 20 were caught by the one who made them. Of claims about
progress, scope or whether something was running, 0 of 6. The owner caught
those. The hash protects the first kind and nothing protected the second.

### Wasted effort

| What | Cost recorded |
| --- | --- |
| Three weeks in July on `func_80053B40` (495 instructions): about twenty approaches, a best of 70 wrong rows, a verdict of "not source-reachable". In December one worker wrote it again from nothing, as plain C, as one of ten functions in a sitting. The worker noted that the old drafts were further from the answer than a fresh one, and that the old notes "can mislead". | July: not recorded. December: 364,709 tokens for the ten. |
| An audit nobody asked for: four assistants started to answer a simple question. | 419,000 tokens, 28 minutes, about 110,000 of it changing no decision. |
| Workers looping. A written six-draft rule did not hold. Eleven cases used 2,412 of one round's 3,662 failed drafts. The longest was 1,714 scripted variants of one function, none exact. A second-pass worker then matched that function after one failed draft. | Cheap in tokens, 35 minutes for one worker. The cap is now enforced by the tool. |
| Merging the first parallel round by hand. | Longer than the workers took to write 852 functions. Hours not recorded. |
| The lead keeping the large functions for itself: most of an hour on one switch function. Two workers then did seven of them. | 354,466 tokens for the seven. Workers matched 237 of 237 on the lists that had been called hard. |
| A second pass sent after ten functions that no C could ever match: eight were hand-written assembly, one a compiler crash, one another assembler. | Not recorded apart. |
| The smallest model on first drafts: the most tokens of four workers for the fewest functions (16 of 40). One worker only, so thin evidence. | 343,073 tokens. |
| Background workers were not started in one paired round until the owner asked why none were running. | A round at half speed. |

### Tool faults that looked like puzzles

- **The assembler step.** The original went through Sony's assembler. The
  project uses a modern stand-in. It differed in the order of two operands
  on some data, in the pauses after a multiply, and for two functions the
  original had used yet another assembler. Fixed in five stages.
- **The rebuilt compiler** cut a pointer to 32 bits on a 64-bit machine and
  crashed on one function. A 13-byte fix.
- **The splitter** printed geometry instructions as raw numbers, and four
  functions were cut in the wrong place. No draft could ever match those.
- **A quick test bench** that did not use the real build's flags reported
  eight mismatches on C that was correct.
- **The compiler accepts a struct member that does not exist.** Two pasted
  functions became empty and the build still passed.
- Still unexplained: in July a second working copy could not produce a
  matching build, and that was recorded as unresolved. In December second
  copies verified without trouble. Why it went away is not written down.

## 5. Things we believed that were false

| Believed | Found |
| --- | --- |
| "100% is not reachable." About 120 instructions is a wall. | Functions of 114 to 581 instructions often fell in one or two drafts. The limit had been effort and method. |
| `func_80053B40` cannot be written in C. | Written from a fresh draft in one sitting. |
| Large and switch functions need the lead. | Workers did them, cheaper, in parallel. |
| A switch needs shared endings written with `goto`. | The opposite. Write every case in full and the compiler does the sharing. |
| A function that is 8 bytes of stack short needs an unused local. | Usually a narrow variable or field. Take the dummy out first. |
| Varying statement order by script is worth a tool. Then: blind variation never works. | Both too strong. Exhaustive search over a small set chosen from the difference works. Random variation does not. |
| The smallest model is the cheapest. | It used the most tokens for the least. |
| A green hash proves the C is in the game. | Only if nothing else could have supplied the bytes. |
| The list is the game. | It was short twice. |

The notes hold about twenty-five such corrections. The pattern in them: a statement written in a handoff note as a fact ("impossible",
"always", "the ceiling") was inherited by the next session as a fact.
Notes should say what was tried and what was seen.

## 6. Technical lessons to carry to another game

The full record is [notes/LESSONS.md](../notes/LESSONS.md), a running log
of about 4,000 lines. Nearly all of it holds for any PlayStation game built
with this compiler. The ones that mattered most:

**How the compiler turns C into instructions**

1. A local that only names an expression is not free. A variable set once
   is moved to just above its first use. Write the expression at each use.
2. One register that holds two unrelated values is usually one variable
   used twice. Different registers mean different variables.
3. Which saved register a value gets can be computed from how often it is
   used and how long it lives. To swap two, change a use or a lifetime.
4. The order of declarations at the top of a function sets its first
   instructions and its saved registers.
5. Write every arm and every case out in full, in the order the listing
   has them, with empty cases for table entries that do nothing.
6. A declaration is a control: array or scalar, the return type of a
   called function, a narrow parameter in a prototype each change the
   instructions of the caller.
7. `do { } while (0)` around a statement is a barrier that keeps the
   compiler from moving things across it. Try statement orders first: it
   is probably not what the authors wrote.
8. `lh` alone does not say whether a field is signed. The constants it is
   compared with do.

**Method**

9. Get the length right first, then compare instruction by instruction.
10. When independent statements are involved and one load sits in the
    wrong place, compile every order before anything else.
11. Write the plain version first: typed structs, named fields. It matches
    more often than a clever one.
12. When the last functions will not match, count the odd pattern in the
    original binary before touching either the source or the tools.

**Layout**

13. Check everything filed as "data" for code, and read the load address
    in each program's header. Not all programs load at the same place.
14. Let a C file own the jump tables of all its functions from the start.

**Proof**

15. Never count from a text search of the sources. Count from the built
    objects and the binary.
16. A proof of a draft does not carry over to a pasted copy.

## 7. What it cost

Recorded, in model tokens, for worker rounds only:

| Round | Result | Tokens | Per function |
| --- | --- | --- | --- |
| Three strong workers, merged by hand | 852 | about 1.7 million | about 2,000 |
| Four workers with a brief and `submit` | 923 | 1,078,489 | about 1,170 |
| Fifteen mid and two strong, in the background | 724 | about 4.75 million | about 6,600 |
| Split round 1, twelve mid | 458 of 480 | 3,176,885 | 3,900 a copy |
| Split round 4, whole round | 534 | at least 5.1 million | |
| Split round 5, thirteen strong | 102 of 126 | 3,812,738 | geometry code about 46,600 |
| Split round 6, ten strong | 18 of 22 | 1,642,885 | 110.5 a byte |
| Weapons and support, six workers | 75 of 112 | about 1.7 million | |

The price rose from about 1,200 tokens a function in the easy middle to
tens of thousands for the last ones, as it should: what is left at the end
is what everything else failed on.

Not recorded: the lead's own tokens in any round, any total for the
project, hours for July, and what the earlier attempt
([MML1x10](https://github.com/JoshuaDav10/MML1x10)) reached. The worker
reports and token counts live under `.mml/`, which is not in the
repository and exists on one machine. That is a fault of this project's
bookkeeping. A post-mortem should not have to say "not recorded" about its
own bill.

## 8. What to do differently next time

1. **Build the verifier before the first match,** and prove that each of
   its gates can fail. July's hash check was honest and its counting was
   not, and the counting is what people read.
2. **Measure the whole game before stating any share.** Scan every file on
   the disc for code on the first day. Three of this project's worst
   moments were a denominator.
3. **Run the machine translator over everything on day one** and test
   every result. A quarter of the stage code was free and waited five
   months for someone to ask.
4. **Look for structure before effort:** copies, look-alikes, families
   made from one template, a whole group blocked by one cause. Most of the
   project's speed was this, and none of it needed a strong model.
5. **Start with parallel workers and a submit command,** not with one
   assistant doing one function at a time. Never merge by hand.
6. **Give nothing to the lead because it is large.** The lead's job is the
   brief, the tools, the tool faults and the review.
7. **Never write "impossible" in a note.** Write what was tried. And when
   a function has a long failed history, give it to someone who has not
   read the history.
8. **Cap attempts in the tool, not in the brief.**
9. **Keep the bill.** Put worker reports and token counts in the
   repository as each round ends.
10. **Name and comment while matching.** A worker who has just made a
    function match knows what it does. One more line then would have cost
    almost nothing. Doing it afterwards is a second project: at the first
    100%, 54 of 8,190 functions had a real name and 1,559 still carried
    the machine translator's mark.
11. **Write down where every piece of help came from, as it is used.**
    See the next section.

## 9. Where things came from

This matters to anyone who reuses the work, so it is stated plainly.

- The project builds on
  [ChrisNonyminus/mml1](https://github.com/ChrisNonyminus/mml1): the build
  layout, the first split of the main program and most of its symbol
  names. The README says so in its third line. Which present files still
  derive from it has not been listed.
- Capcom left some of its own C source text, uncompiled, inside a file of
  the Japanese PSP release. The Cutting Room Floor wiki carries a
  transcription (the notes say that page has not changed since
  2021-08-06). Upstream took most of the main program's
  function names from that page (336 of 347, by the July notes). In July
  this project used the same text for the twelve functions of one stage
  file (`eve19`) and for five functions of the sub-screen code. The notes
  of 2026-07-26 record it.
- The December work used machine translation of the game's own
  instructions and drafts by workers, tested against the original bytes.
  No other outside source is recorded for it.
- The project has no licence file. The compiler binaries in `bin/` and the
  short Sony header files under `include/psxsdk` carry no note of their
  origin.

A page that sets this out for visitors, and the attempt logs behind it,
have been offered to the owner and are not written yet.

## 10. Still open

- **Readability.** The work is set up (a guide, a byte check, lanes for
  two assistants, a register for names) and started on 2026-12-26. At
  `60817fe`, 4 of the main program's 1,105 functions have none of the five
  measured faults, and 1,060 still have an address for a name. The first
  real session found a fault in the set-up at once: the byte check refused
  to run after a lane's first commit.
- Five functions match but are almost certainly not what the authors
  wrote. They are listed at the end of the lessons.
- Three small faults in `./mml submit` have no test and nothing left to
  test them on.
- The mutation sample and the fresh installation should be repeated on the
  weapon and support code.
- The code still depends on fixed addresses. It rebuilds this game. It
  does not yet build anything else.

## Sources

- [notes/LESSONS.md](../notes/LESSONS.md): every technical finding, dated.
- [PLAYBOOK.md](PLAYBOOK.md): how a round is run, and what each round
  measured.
- [AUDIT-2026-12-26.md](AUDIT-2026-12-26.md): the attempt to disprove the
  first 100%.
- `HANDOFF.md`, `activity.md`, `progress.md`, `notes/META_LESSONS.md`: the
  July record, kept as written.
- `tools/verify/baseline/AMENDMENTS.md`: every change to the list, with
  its reason and the owner's approval.
- `./mml report`: the timeline, one step for each verified commit.

This page was written by the lead assistant from those records. Two
background readers extracted the facts and a script checked function names
and the larger numbers against the lines they came from. The judgments in
sections 3 and 8 are the lead's.

# Readability: where it stands and what to do next

Written 2026-12-26 by the lead (Claude, on its largest model) at a planned
stop, for whoever leads next: the owner, Claude on a smaller model, or
ChatGPT. [READABILITY.md](../READABILITY.md) is the authority on the
rules. This page is the order of work. Figures come from the commands,
not from this page.

## Where it stands

- **Decompilation is finished and verified.** `./mml status` shows it.
- **Read, second-read and named:** one half of the main program (lane
  `claude`) and all twelve weapon programs.
- **Built and tested, not yet used at scale:** reading stage code once
  for every copy (`./mml polish copies | take | carry`), names proved by
  the game's own tables (`./mml polish kinds`), worker packets by object
  (`tools/deal_readings.py`).
- **Not started:** the other half of the main program and the stage
  programs ST0A to ST1E and SUPPORT (lane `chatgpt`), and the reading of
  the stage programs ST00 to ST09 (lane `claude`).
- **GitHub has the work up to `eb32a47`.** Everything after it is local.
  Pushing is the owner's decision each time.
  **CORRECTION, 2026-12-27 (UTC):** the owner asked for a push after this
  was written, and GitHub then had everything up to this page, on `dev`
  and on `modernize/verified-build`. `git log --oneline
  origin/modernize/verified-build..HEAD` lists what is not there yet.

**CORRECTION, later on 2026-12-27:** nothing waits for a first reading any
more. The rest of the main program, ST00 to ST1E and SUPPORT are read,
second-read and named. Step 3 is done for every program. What is left is
under "What is left after the reading" below.

## Step 1. Apply the names the tables prove (lead, no reading)

**CORRECTION, 2026-12-27:** done, with every check below. The last line was
run too: it reports no new names. Go to step 3; the next program is any but
ST01 and ST09, which are read, second-read and named.

A dry run on 2026-12-26 passed: about 4,400 names, no copies named, no
refusal. It was not applied. In the main copy, with a clean tree:

```sh
./mml verify                          # must end in VERIFIED
./mml polish copies                   # write down the number of readings
./mml polish kinds                    # writes .mml/kinds/
cp .mml/kinds/table-names.csv names/tables.csv
./mml names check --copies            # must not FAIL and must list no copy
./mml names apply
./mml names check                     # must say "0 names to apply"
git add -A && ./mml verify --staged   # go on only if its exit status is 0
git commit -m "Name what the stage programs' own tables prove" | tail -n 1
./mml verify && ./mml test --linked
./mml polish copies                   # the number of readings must not have changed
./mml polish kinds                    # should report no new names
```

If a check fails, undo with `git checkout . && rm names/tables.csv` and
find out why before trying again. The last line has never been run on a
tree with these names applied: if it reports new names or new conflicts
there, that is a fault in `tools/verify/kinds.py` to look into, not rows
to apply. `names/tables.csv` is never rewritten after this; later rows
are added at its end.

## Step 2. Bring the lane copies up to date

```sh
cd ../MML-polish-claude
git merge --ff-only modernize/verified-build && ./mml setup && ./mml verify
```

`./mml setup` is needed once in every copy: the assembler step gained a
patch. The same three commands apply in `../MML-polish-chatgpt` once it
exists (a plain `git merge` if that lane has commits of its own).

## Step 3. Read the stage programs, a wave at a time

One wave is four to six workers, one packet each. Start with one small
program (ST01 or ST09) as a wave of its own, because it is the first of
its kind.

1. In the lane copy: `./mml polish kinds`, then `./mml polish copies
   --lane NAME --list readings.csv`, then `python3 tools/deal_readings.py
   readings.csv .mml/kinds/families.csv packets --only ST09`.
2. Give each worker its packet, a scratch folder, and four pages:
   [WORKER-BRIEF.md](WORKER-BRIEF.md), [STAGE-BRIEF.md](STAGE-BRIEF.md),
   [STAGE-PRIMER.md](STAGE-PRIMER.md), [GLOSSARY.md](GLOSSARY.md). A
   worker returns its copies of the files, `names.csv`, `fields.csv` and
   `notes.md`, and has run `./mml polish check FILE --draft COPY` on each
   copy.
3. Land: `./mml polish take FILE --draft COPY --only A,B` for each copy
   (the functions of that worker's packet), `./mml polish carry --lane
   NAME`, `./mml polish check --all`, commit, **`./mml verify`**.
4. Second reading of every proposed name, by the strongest model there
   is, with [REVIEWER-BRIEF.md](REVIEWER-BRIEF.md). Take its corrections
   as in 3. Do not skip this: in the pilot it changed 65 of 93 names and
   found a wrong statement that both workers had repeated.
5. Add the reviewed rows to `names/NAME.csv` and the notes to
   `names/NAME-notes.md`, in the lane copy, and commit.
6. In the main copy: `git merge polish/NAME`, `./mml polish carry`,
   `./mml polish check --all`, commit. Then `./mml names check --copies`
   and **read the list it prints**, `./mml names apply`, `./mml names
   check`, `git add -A && ./mml verify --staged`, commit, `./mml verify`,
   `./mml test --linked`.
7. In the lane copy: `git merge --ff-only modernize/verified-build &&
   ./mml verify`.
8. `./mml polish status --lane NAME` and `./mml report`.

Measured in the pilot: about 4,900 tokens a reading for the first
reader and about 8,600 with the second reading. A packet of 1,500 lines
is about 40 readings.

## Who does what

- **One lead at a time** works in the main copy: merges, applies names,
  verifies. Workers and lanes never do.
- **Lane `claude`:** its half of the main program is read; `./mml polish
  status --lane claude` shows what still has an address name or address
  data. Its stage programs are ST00 to ST09.
- **Lane `chatgpt`:** the other half of the main program, and ST0A to
  ST1E, SUPPORT and SUPPORT2. Its starting page is the handoff the owner
  holds (`.mml/HANDOFF-for-ChatGPT.md`, a local file). Stage reading in
  any lane starts after step 1.
- **Model sizes.** First readers can be a mid-size model: the pilot's
  were. The second reader and the lead's naming decisions need the
  strongest model available. A lead on a smaller model follows the steps
  as written, changes nothing under `tools/verify/` without a test, and
  stops and asks the owner when a check fails twice.

## Traps that have each cost a failed run

- A commit prints the whole test log: end it with `| tail -n 1`.
- Commit only on the exit status of `./mml verify --staged`, never on a
  word in its output.
- A verification can fail once for no reason found yet (see the last
  section of READABILITY.md). Run it a second time before believing it.
- `./mml polish ...` and `./mml names ...` refuse when a tool changed
  since the last verification. Run `./mml verify`.
- Write nothing into a copy while a verification runs in it, and do not
  change a lane copy while workers are checking their work against it.
- A lane's register and notes are changed in that lane's copy only. Rows
  the lead adds go in `names/lead.csv`. Two sides adding lines to one
  file is a merge conflict every time.
- Carry before names are applied, and verify the lane between a first
  reading and a second.
- The list the assembler step reads (`config/regfirst_names.txt`) is one
  list for every program. If the staged verification fails right after a
  stage datum at an address beginning 8013A, 8015C, 80164, 801F8 or 800D
  was renamed, take that row out.

- The C sometimes has a second label inside a table (`D_8012B91E`, two bytes
  into `D_8012B91C`). Once the table has a name, the splitter may stop
  making that label and the link fails with "undefined reference". Give the
  second label a row of its own.

## What is left after the reading (added 2026-12-27)

**CORRECTION, 2026-12-28:** points 1 to 3 below are done as far as the code
allows. `./mml polish status` counts what stays, and the section "Last
readability pass" of `names/claude-notes.md` says why it stays. The marked
guesses need the running game or the game's pictures, not more reading.

`./mml polish status` counts it by kind of debt. In this order:

1. Fields still reached by offset, the largest part. The evidence is in
   `names/fields/claude.csv`; one shared header for the object record comes
   first (next section).
2. Functions and data that still have an address name: small helpers with
   several jobs, second copies inside one program, tables nobody named.
3. Locals still named by the machine translation.
4. The open points at the end of `names/claude-notes.md`'s last section.

## Left open for a lead on a strong model

- One shared header for the object record, and one type for the
  animation record: the evidence is in `names/fields/claude.csv`.
- `.mml/kinds/conflicts.csv` after step 1: entries that serve many kinds,
  scenes whose stage is not proven, functions in two slots of a table.
- The pool called "shot" also holds cars (kind 4): the word is a guess.
- Faults of the original game that readers found are listed in
  `names/claude-notes.md`. They are recorded, never fixed.
- [TOOLKIT-PROPOSAL.md](../TOOLKIT-PROPOSAL.md) waits for five decisions
  of the owner.

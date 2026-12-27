# Checking a worker's names: the reviewer's brief

For a second reader (a model or a person) who checks what a worker of a
lane proposed, before the lead applies any name. Use a reader who did not
do the work, and where possible a different model.

Names are applied across about fifty programs and thousands of call
sites. **Your job is to try to prove each name wrong.**

In the first wave, of 169 names read a second time, 140 stood and 29 were
renamed. Three of those said the opposite of what the code does. 44
one-line descriptions and the comments of about 30 functions were
corrected. That is what this step is for.

You are given:

- `LANE`: a copy of the repository with the worker's edited files in
  place. Read there. Change nothing in it.
- `SCRATCH`: a folder that is yours. Everything you write goes there.
- The worker's `names.csv` (`archive,old,new,what,sure`).

## For each row

1. Read the function body.
2. Read at least two callers, from different programs if they exist:
   `grep -rn "old_name(" LANE/src --include=*.c | head -20`. Several stage
   programs hold copies of the same code, so two callers in two folders
   can be one function. For data, read three places that use it.
3. Judge:
   - Is the `what` line true to the code, and complete enough not to
     mislead? Watch for "limited to", "always", "only", and for a role in
     the story that nobody has shown.
   - Does the name say the same thing without claiming more? `Enemy_` for
     something the player uses too is wrong. So is `Obj_` for something
     only the player's code calls.
   - Does it pair with its siblings (set and step, alloc and free, check
     and init, on and off), and follow the suffixes already in use
     (`_fixed` for the 16.16 form of a function)?
   - Style: a subsystem word with a capital, then what it does in lower
     case with underscores. `Calc_`, `Chk_`, `Math_` are not subsystems.
     The words in use are in [GLOSSARY.md](GLOSSARY.md).
   - Is the comment above the function true? The worker wrote or kept it.

## What to write

- `SCRATCH/review.csv`, header `old,new,verdict,better,reason`, one line
  for each row. `verdict` is `agree`, `rename` (give `better`),
  `downgrade` (keep the name, mark it a guess: the evidence is thin) or
  `reject` (it misleads and you have no better one: the address stays).
  `reason` in at most 25 words, naming what you read.
- `SCRATCH/what.csv`, header `old,what`: a corrected one-line description
  for every row whose `what` is wrong or incomplete. One plain sentence,
  at most 110 characters, no commas.
- Corrected comments, as copies: copy a file from `LANE/src/...` to
  `SCRATCH/NAME.c` and change **comments only**. Keep the address names
  in them. Check each copy:

  ```sh
  cd LANE && ./mml polish check src/rock_neo/NAME.c --draft SCRATCH/NAME.c
  ```

  It must print `1 of 1 files still build to the verified bytes.`

Say what you checked and how far. "Checked for four actors of class 0x20
in three stages, not for the other classes" is the kind of sentence that
makes a comment worth trusting.

## Data names

For a global, "callers" are users: read at least four uses in three
different programs, and list every distinct declaration
(`grep -rhn "\bNAME\b" LANE/src LANE/include | grep extern | sort | uniq -c`).
The name must be true under each of them. A run of globals that are
fields of one record gets one first word and consistent endings.

## Your report

Counts for each verdict, the five disagreements that matter most with
the most-used functions first, the files whose comments you corrected,
and the rows you did not reach.

## For the lead

Settle first whatever two workers named differently (pools, shared
records) and give the reviewers that list to skip. Then apply `rename`
and `what`, mark `downgrade` rows `guess`, drop `reject` rows, copy the
corrected files in, run `./mml polish check`, and only then
`./mml names check`.

# Handoff: making the source readable

Written 2026-12-27 (UTC) by the outgoing lead, for the two who carry on:
**Claude on a smaller model**, and **ChatGPT**. This is the page to start
from. It is short on purpose. The rules are in
[READABILITY.md](../READABILITY.md) and the exact commands, in order, are
in [NEXT-STEPS.md](NEXT-STEPS.md).

## What the task is

The game is fully decompiled: every function is C, and the C rebuilds
the original game byte for byte. That job is finished. Run `./mml status`
to see it.

The C is not yet readable. Most functions are named after their address
(`func_80112A40`), most data likewise (`D_80134F10`), and records are
reached into by number (`*(p + 0x7C)`). The task is to read each
function, work out what it is for, and give it a name, a comment, named
fields and named data.

**One rule decides everything: nothing may change a byte of the build.**
`./mml verify` rebuilds the game and compares it. If it does not end in
`VERIFIED`, the change does not stay.

**What the check cannot catch is a wrong name.** A function named for
walking that starts an attack builds perfectly. So every proposed name
is read a second time by a stronger model before it is applied. On the
first stage code that was read this way, the second reader changed 65 of
93 names.

## Where it stands

Figures come from commands, never from this page:

```sh
./mml status                          # the decompilation: all of it
./mml polish status                   # readability, by kind of debt
./mml polish status --lane claude     # one lane
./mml polish status --lane chatgpt
```

**CORRECTION, 2026-12-27:** the list below is out of date. Every program is
read and second-read, and the names are applied. NEXT-STEPS says what is
left.

In words, on the day this was written:

- **Read and second-read:** the first half of the main program, and all
  twelve weapon programs.
- **Ready but not applied:** names for about a third of the stage
  functions, proved by the game's own tables. Applying them is step 1 of
  NEXT-STEPS and needs no reading.
- **Not started:** the second half of the main program, and nearly all
  of the stage programs. The stage programs are the bulk of the work.
- **GitHub** has everything up to this page.

## Who does what

**CORRECTION, 2026-12-27:** the owner gave both halves to Claude. Every file is
in lane `claude` now (`lanes.csv`), and there is no lane `chatgpt`. The table
below and the section for ChatGPT are how it was planned before that.

Every C file belongs to one lane (`docs/readability/lanes.csv`). A lane
works in its own copy of the repository on its own branch.

| | Lane `claude` | Lane `chatgpt` |
| --- | --- | --- |
| Main program | first half: read. Data names and field names remain. | second half: not started |
| Stage programs | ST00 to ST09 | ST0A to ST1E, SUPPORT, SUPPORT2 |
| Copy of the repository | `../MML-polish-claude` (exists) | `../MML-polish-chatgpt` (to be made, see below) |
| Branch | `polish/claude` | `polish/chatgpt` |

**One lead at a time** works in the main copy
(`/home/X/Documents/MML-D2-26-modernize`, branch
`modernize/verified-build`). Only the lead merges lanes, applies names
and runs the verification there. The lead is the Claude session unless
the owner says otherwise.

## Which model for which job

Measured here for Claude. For ChatGPT the same split by strength
applies; pick by what is current.

| Job | Claude | ChatGPT |
| --- | --- | --- |
| First read of each function (the bulk) | Sonnet | a mid-size model |
| Second read of every proposed name | Opus | the strongest reasoning model |
| Lead: apply names, merge, verify | Opus. Sonnet only if it follows NEXT-STEPS to the letter | the strongest, within its own lane |
| Shared record definitions, leftover oddities | the strongest there is. Leave them if none is available | the same |
| Running builds, listing files | Haiku | the smallest |

- Do not use the smallest models for naming. It was never tried here.
- **Worth trying, not yet tried:** each side second-reads the other's
  names before the lead applies them. Different models make different
  mistakes.
- **The owner's allowance is nearly used up until 1 January 2027.** Keep
  the strong model for second reads. Do first reads on the cheaper one,
  in batches, and stop cleanly when told.

## If you are Claude (the lead)

1. Read this page, then [NEXT-STEPS.md](NEXT-STEPS.md). Do not re-plan.
2. `./mml status`. It must show a verified build. If not, `./mml
   verify`.
3. Do NEXT-STEPS step 1 (apply the table names), then step 2 (bring the
   lane copy up to date), then step 3 (stage reading in waves), starting
   with one small program as a wave of its own.
4. After each wave: `./mml polish status --lane claude`, `./mml report`,
   and a dated entry at the end of `names/claude-notes.md`.

## If you are ChatGPT

1. Read [READABILITY.md](../READABILITY.md), about five minutes. It is
   the authority.
2. Make your copy, once:

   ```sh
   cd /home/X/Documents/MML-D2-26-modernize
   git worktree add ../MML-polish-chatgpt -b polish/chatgpt modernize/verified-build
   cd ../MML-polish-chatgpt
   ln -s /home/X/Documents/MML-D2-26-modernize/disks/us disks/us
   ./mml setup && ./mml verify
   ./mml polish status --lane chatgpt --worst 20
   ```

   `./mml verify` must end in `VERIFIED`. If it does not, stop and say so.
3. Start with your half of the main program, worst files first. Readers
   get [WORKER-BRIEF.md](WORKER-BRIEF.md) and
   [GLOSSARY.md](GLOSSARY.md); the second reader gets
   [REVIEWER-BRIEF.md](REVIEWER-BRIEF.md).
4. Proposed names go into `names/chatgpt.csv`, notes into
   `names/chatgpt-notes.md`, both in your copy only. You do not apply
   names: the lead does, for everyone at once.
5. Stage programs come after the lead has done NEXT-STEPS step 1. Then
   follow NEXT-STEPS step 3 with `--lane chatgpt`.
6. When you stop: `./mml polish check --all`, commit, and report the
   branch `polish/chatgpt` and its last commit.

## Rules that hold for everyone

- **Never push, and never create anything on GitHub, unless the owner
  asks in so many words.** Each push is asked for separately.
- Never commit to or merge into `main`. Never run `make clean`.
- Commit only on the exit status of `./mml verify --staged` (main copy)
  or `./mml polish check --all` (lane copy). End a commit command with
  `| tail -n 1`: a hook prints a long log.
- Edit only files of your lane. A lane's register and notes change only
  in that lane's copy.
- Do not type a count into a document. Name the command that gives it.
- Do not rewrite a dated entry. Add a new one, or a visible CORRECTION.
- Say a thing works only after running it.
- When a check fails twice, stop and tell the owner. Do not work around
  it.
- Faults of the original game that reading turns up are written down,
  never fixed.

## Talking to the owner

The owner is not a decompilation expert. Lead with the answer. Use plain
words. Keep it short. Say what this sitting changed before any total. Say
who did the work (you or your workers). Name at most one catch, and end
with one decision for the owner or with "nothing needed from you".

## Opening messages the owner can paste

For a new Claude session, opened in
`/home/X/Documents/MML-D2-26-modernize`:

> You are the lead of the readability work in this repository. Read
> `docs/readability/HANDOFF.md`, then `docs/readability/NEXT-STEPS.md`,
> and start at step 1. Use Sonnet workers for first reads and one Opus
> second reader per wave. Do not push unless I ask. Tell me in plain
> language what changed when you stop.

For ChatGPT:

> Work in `/home/X/Documents/MML-D2-26-modernize`. Read
> `docs/readability/HANDOFF.md`, section "If you are ChatGPT", and
> `docs/READABILITY.md`. Set up lane `chatgpt` as written and start on
> your half of the main program. Claude is the lead and applies names.
> Do not push, merge, or edit files outside your lane. When you stop,
> report your branch and last commit in plain language.

## Also open, not part of this task

- [SONY-LIBRARY.md](../SONY-LIBRARY.md): a note on the Sony library block
  and why work on it is reusable. A study of it is the owner's to start.
- [TOOLKIT-PROPOSAL.md](../TOOLKIT-PROPOSAL.md) waits for five decisions
  of the owner.

# Making the source readable

The code compiles to the original bytes. Most of it still reads like a
disassembly: functions named by address, fields reached by offset, locals
called `temp_v0`. This page is the standard for fixing that, the order to
do it in, and the way two or more workers do it at once without stepping
on each other. Figures come from `./mml polish status`, never from this
page.

## The one rule

**A readability edit changes no byte of the build.** `./mml polish check`
recompiles the files you touched and compares the whole linked program
with the verified one. It takes about a second a file. Run it after every
edit. `./mml verify` remains the proof for a commit.

## What "readable" means here

A function is done when a reader who has never seen it can say what it
does without the assembly beside them.

| | Before | After |
| --- | --- | --- |
| Name | `func_80031618` | a name for what it does, through the register (below) |
| Comment | none, or the machine translator's mark | what it does in plain words, and what is still unknown |
| Locals and parameters | `temp_v0`, `var_s1`, `arg0` | `shot`, `timer`, `actor` |
| Fields | `*(s16 *)(p + 0x56)`, `M2C_FIELD(p, s16 *, 0x56)` | `actor->timer`, from a struct that names what is known |
| Data | `D_800C356C` | a name, through the register |
| Leftovers | unused `#if` halves, a second name for one symbol, `do { } while (0)` with no reason given | removed, or a comment that says which instruction it buys |

Rules of taste:

- **Say what you know and mark what you do not.** `/* unknown, read by
  func_8003ACF4 */` and a field called `unk_3C` are honest. A confident
  wrong name is worse than an address, because nobody checks it again.
- **A form that exists only to make the compiler produce the original
  instructions stays, with a comment.** `do { } while (0)` around one
  statement, a pointless second variable, stores in an odd order: these
  are the match. Say in a few words what breaks without them.
- **Name by role in the game, not by address or register.** Look at the
  callers, at what the value is compared with, at what the player sees.
- **One name for one thing.** Before naming a field or function, look for
  it in `names/` and in the headers. If two names exist, keep the older
  and note the other in your lane's notes file.
- Keep the machine translator's line
  (`Machine translation. Byte-exact, not yet read or named by a person.`)
  until the function has really been read. Remove it with the edit that
  adds the comment.

`./mml polish status` counts, for every function, which of these are still
open: an address for a name, no comment, machine locals, raw offsets, data
named by address. A function with none is "clear". The count is a floor.
It cannot tell a good comment from an empty one, so review still decides
quality.

## Names go through the register

A function of the main program is called from fifty stage programs, and the
symbol lists that name it for the assembly have to change with the C. So
nobody renames a function or a global by hand. Instead:

1. Add a row to `names/YOURLANE.csv`:
   `archive,old,new,what,sure`, for example
   `rock_neo,func_80031618,Effect_alloc,Takes a free effect slot or returns 0,yes`.
2. Keep using the old name in your code.
3. The lead runs `./mml names apply` between rounds. It renames in every C
   file, header and symbol list, copies a stage function's name to its
   copies in other archives, and refuses when two rows disagree or a name
   is taken. Then `./mml verify --staged`.

`sure` is `yes` or `guess`. A guess is applied too; it can be found again.

**Correcting a name that was applied.** Add a second row whose `old` is the
wrong name and whose `new` is the right one, and leave the first row as it
is. The first row says where the name came from; the second moves it on.
`./mml names apply` renames from the second row and counts the first as
applied.
Locals, parameters and the fields of a struct you define are yours to name
directly.

Style of names, taken from the names the game's own code already has
(`Sub_screen_shift_check`, `Sound_call2`, `Game_work`): a subsystem word
with a capital, then what it does, in lower case with underscores. Data the
same way. Types in capitals as the original has them (`PL_WORK`) or
CamelCase for new ones (`SupportMenu`).

## Lanes: who edits what

`docs/readability/lanes.csv` gives every C file to one lane. See yours with
`./mml polish lanes` and `./mml polish status --lane NAME --worst 20`.

- **Edit only files of your lane.** One file has one owner.
- **Headers.** A header that only your files include is yours. In a header
  that others include, only add (a new struct, a new field name for a gap).
  To rename or retype something already there, write it in
  `names/YOURLANE-notes.md` for the lead. A header change goes in its own
  commit, and `git add -A && ./mml verify --staged` must pass first: a
  header reaches every file that includes it.
- **The lead** owns the register, the symbol lists, the layouts under
  `config/`, the tools and the merges.

Each lane works in its own copy of the repository on its own branch, so
nothing a lane does can break another's build:

```sh
cd /home/X/Documents/MML-D2-26-modernize
git worktree add ../MML-polish-NAME -b polish/NAME modernize/verified-build
cd ../MML-polish-NAME
ln -s /home/X/Documents/MML-D2-26-modernize/disks/us disks/us
./mml setup && ./mml verify        # once; about two minutes
```

Then, for each file or small group of functions:

```sh
./mml polish status --lane NAME --worst 20   # pick a file
# edit it
./mml polish check                           # every C file you changed still builds to the same bytes
git add -A && git commit -m "Read player.c: weapon select and reload"
```

The check compares with the last verified commit. Commits made since
then may change C files, notes and the register, and the check goes on
working. After a header or a tool changes, run `./mml verify` once.
`./mml polish check --all` checks every C file changed since that
verified commit, committed or not.

Commit small and often, only after `polish check` passes. Do not push, do
not merge, do not run `./mml names apply`, do not touch `config/` or
`tools/`. When a sitting ends, run `./mml polish status --lane NAME` and
leave the last lines of its output, plus anything the lead must decide, in
`names/NAME-notes.md`, and commit that too.

The lead merges a lane with `git merge polish/NAME`, runs `./mml names
apply`, `git add -A && ./mml verify --staged`, commits, runs `./mml
verify` and `./mml test --linked`, and tells the lanes to
`git merge modernize/verified-build` before they go on.

### One lane, several hands

The owner of a lane may hand files to background workers. Each worker gets
files nobody else has and a scratch folder, edits copies there, checks
each copy with `./mml polish check FILE --draft COPY`, and writes the
names and struct fields it found to two small lists. Only the owner
commits. The loop and the lists are in
[readability/WORKER-BRIEF.md](readability/WORKER-BRIEF.md).

### Which names first

`./mml polish vocabulary` counts how often the C uses each function and
each piece of data that still has an address for a name, and in how many
programs. A few names carry most of the reading: name those first, and
with the most care. `--lane NAME` shows one lane's share.

## Order of work

1. **The main program first** (`src/rock_neo`). Everything else calls it,
   and its types (the player, an actor, the game state) are what the
   stage code is made of. Names and structs settled here make the stage
   functions readable almost for free. The lanes file deals the main
   program now.
2. **Then the stage, weapon and support programs.** Many functions exist in
   several archives with the same bytes, and many more differ only in
   numbers. Each distinct function is read once, in one place, and the
   result is copied to the others by a tool, as matched C already is
   (`tools/verify/twinfill.py`). That copy step for readable text does not
   exist yet. Build and test it before stage lanes are dealt.
3. **Then the shape of the tree.** Files named by address
   (`Code8002AB70.c`) get names for what they hold, the many small
   `include/stage_*.h` headers written during matching are merged where
   they describe one thing, and a guide to the systems is written from
   what the names now say. File names are in the layouts, so this is the
   lead's.

## What can go wrong, and what catches it

| Risk | Caught by |
| --- | --- |
| An edit changes the code | `./mml polish check`, then `./mml verify` |
| A header change breaks a file in another lane | `./mml verify --staged` before the header commit |
| Two lanes name one thing two ways | `./mml names apply` refuses and prints both rows |
| A name is wrong | nothing mechanical. `sure` says how far to trust it, and review reads the comment against the code |
| A function is "clear" by the count and still unreadable | review. The count is a floor |

## Tried end to end, 2026-12-27

The lane setup above was run once as a new lane would run it, in a fresh
copy made with `git worktree add`: the link to the disc files, `./mml
setup` (7 seconds) and `./mml verify` (`VERIFIED`, 200 seconds with another
build running beside it).

Then, in that copy:

| Step | Result |
| --- | --- |
| A local renamed and commented in `src/rock_neo/Code80014AC0.c` | `./mml polish check`: same bytes |
| Three main-program functions and one stage function with copies in two other archives put in the register | `./mml names apply` changed 8 files: the C, the main symbol list and three stage symbol lists |
| `./mml verify --staged` | passed, figures unchanged |
| A main-program function that stage programs call by name, and main-program data that a weapon program reads by name | `./mml names apply` changed 24 files; `./mml verify --staged` passed, figures unchanged |

The trial's names were not kept. They were chosen to test the tool, not
read from the code.

It found one fault, fixed since: the measure looked for a renamed function
under its old name and called it "not found" until the next verification.

Not tried yet: two lanes merged in one round, and a header shared by two
lanes changed by one of them.

## Added 2026-12-26: faults found when the first real lane started

- The check refused after a lane's first commit, because it wanted a full
  verification of exactly the commit it stood on. The trial above had
  checked before committing and never met this. The check now leans on the
  last verified commit for as long as the commits since then changed no
  header and no build input.
- `--all` and `vocabulary` were added for the owner of a lane (above).

## Added 2026-12-26: what the first wave of a lane showed

Lane `claude`, 23 files and 173 functions of the main program, chosen
because the most other code calls them.

**How it ran.** Four workers (Sonnet) took distinct files and followed
[readability/WORKER-BRIEF.md](readability/WORKER-BRIEF.md). The lead
copied their drafts into the lane's copy, ran the byte check (23 of 23)
and committed. The lead settled the words two workers had chosen
differently, here the eight object pools, and wrote them in
[readability/GLOSSARY.md](readability/GLOSSARY.md). Two reviewers (Opus)
then followed [readability/REVIEWER-BRIEF.md](readability/REVIEWER-BRIEF.md)
on the other 169 names. Only after that did the lane go to the lead for
`./mml names apply`.

**What the second reading found.** 140 names stood and 29 were renamed.
Three of the 29 said the opposite of what the code does, and two pairs
were one name given to two functions by two workers. 44 one-line
descriptions and the comments of about 30 functions were corrected. None
of this changes a byte, so no build check can catch it. A second reader
is the only check a name gets. Do not skip it.

**What it cost.** About 3,700 model tokens a function for the workers and
about 2,900 for the reviewers. The lead's own share was not measured.

**What changed in the procedure.**

- A lane keeps field evidence in `names/fields/LANE.csv`. Any `.csv`
  directly inside `names/` is read as a register.
- A new name must not appear anywhere as a whole word, comments included.
  One stage comment that already said `Camera_work` blocked that name
  until the comment was reworded.
- Shared words are decided once, by the lead, and written in the glossary
  before the reviewers start. The workers' brief now lists the mistakes
  the reviewers caught.
- Raw offsets were left alone on purpose. They wait for one shared header
  for the object record, built from every worker's field evidence.

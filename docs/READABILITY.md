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

## Added 2026-12-26: what the second wave showed

Lane `claude`, the other 71 files and 431 functions of its half of the
main program, and the 80 most-used data of the game.

**How it ran.** Ten workers (Sonnet) on distinct files, one more (Opus) on
the data. The player's file, 3,500 lines, went to two workers who each
edited a whole copy but only their own half; the lead joined the top of
one copy to the bottom of the other at a function boundary and checked
the bytes of the result. Six second readers (Opus) then took two
workers' lists each.

**What the second reading found.** Of 474 names, 363 stood, 99 were
renamed and 12 were marked as guesses. The readers also corrected three
names the first wave had applied, about 180 one-line descriptions and
comments in 27 files. The workers themselves replaced about fifty old
comments that were wrong. An old comment in this code is wrong about one
time in six: treat it as a claim.

**What it cost.** About 8,000 model tokens a function, readers included,
against about 6,500 in the first wave. The files were longer.

**Faults found, and what changed.**

- **The names tool dropped names.** A stage file that got names of its
  own lost the main program's names in the same apply. `./mml names
  check`, run right after the apply, said so before anything was
  committed. The lead now runs it after every apply: it must report
  nothing left to apply.
- **The names tool missed a header.** The support program reaches its
  menu record through a macro in a header, and a program's names went to
  its C files only. The program no longer compiled, and the staged
  verification refused the commit. A header now gets a program's name
  when every program that includes it has a row giving the same name.
- **A build step read a name's spelling.** The step that stands in for
  the original assembler tells data outside the loaded program by how its
  name starts (`D_8015C`, `D_80164`, `D_801F8` and three more). Three of
  the new names were for such data; with them the main program came out
  one instruction different, and the staged verification refused the
  commit again. `./mml names` now refuses such a row. The three names
  wait in `names/claude-notes.md` until that step reads a list instead.
- **One address had two spellings.** Three stage programs pass the title
  task to the task switcher as `D_80013420`, the data-style spelling of
  `func_80013420`. The rename left that spelling behind, and once the
  address had a name the build no longer made the old spelling up for
  the stage program, which then did not link. Both spellings of a
  main-program address now get the name.
- All four faults were in the first register that named data and that
  named anything outside the main program. Expect a new kind of row to
  find a new fault, and apply the first of a kind alone. None of the
  four reached a commit: the check after the apply caught one and the
  staged verification the other three.
- **An applied name can be wrong.** Three were. A later row of the
  register corrects one (see "Names go through the register").
- **Two workers will name the same thing.** Seven data were named twice,
  with the same meaning and different words. The lead settles such words
  before the second readers start and gives them the list; the settled
  words are in the glossary.
- **Data names need their declarations read.** A global is declared again
  in every file that uses it, sometimes as one value and sometimes as a
  vector. A name must be true under every declaration, so none of the
  position names ends in `_x`.
- **A data name inside a stage program has copies.** The copies of a
  stage *function* in sibling programs get its name by themselves. Data
  do not: add a row for each sibling program (ST0C, ST0CB, ST0CC).
- **Some names cannot be applied yet.** The 17 functions that stay
  assembly keep their listed names; six names proposed for them, and the
  three data names above, are written in `names/claude-notes.md` instead.

**Where the lane stands.** Every function in it has been read and carries
a checked comment. What is left in these files is what the next two steps
are for: the shared header that replaces raw offsets with field names,
and names for the data that only one or two files use.

## Added 2026-12-26: the stage code is read once for every copy

The stage, weapon and support programs hold most of the game's
functions, and most of them are there more than once: the same C in
several programs, compiled at other addresses. `./mml polish copies`
counts the readings needed once each group of copies is read once; it is
well under half of the functions.

**What a copy is.** Two functions are copies when their C is the same
once every name that is an address (`func_80101234`, `D_8010BE8C`,
`Actor_80104B40`) is replaced by its rank of appearance. A different
constant makes a different function. The groups are fixed by the text of
the last verified commit.

**Who reads a group.** The lane that owns the file of the group's first
copy, in the order of archive and address. `./mml polish copies --lane
NAME --list OUT.csv` writes that lane's reading list: file, function,
number of copies, lines. A lane leaves alone a function that is not on
its list, even in its own files: the reader's edit will arrive there.

**The unit is one function with the comment right above it.** A stage
file is thousands of lines, so several workers edit copies of one file,
each reading its own functions.

```
./mml polish take FILE --draft COPY --only A,B   # the lead takes a worker's functions from its copy
./mml polish carry --lane NAME                   # every copy in the lane's files gets the same edit
./mml polish check                               # as always, before the commit
```

`take` and `carry` check the bytes of every file they write and leave
out a function that would change them, saying which. `carry` puts each
copy's own addresses back, by rank. It will not carry a unit that names
a stage address the copy has no counterpart for, so **a comment in stage
code does not mention an address name unless the code under it uses that
name**. A local type the reader adds is named after its function
(`Life_80101000`) and gets each copy's own address.

**What `carry` never does.** It never writes over a copy that was edited
on its own. Two copies edited to different results are reported as READ
TWICE and left for the lead. It carries units only: a type or a
declaration outside the functions stays as it is in each file, so a unit
that needs a changed one is left out of the copies by the byte check.

**After a merge** the lead runs `./mml polish carry` without `--lane` in
the main copy, so the copies in the other lane's files get the edit too.
Carry before names are applied: it finds functions by the names of the
last verified commit.

**Stage lanes.** `./mml polish lanes --deal-stages NAME,NAME` dealt whole
programs in name order, weighed by what each lane will read. A program
and the variants named after it (ST03 and ST03B) are in one lane.

Tried on the day it was written: one edited function in the ARM01R
weapon program reached its six copies in four other weapon programs, each
with its own table name, and all five files built to the verified bytes.

## Added 2026-12-26: what the pilot on the weapon programs showed

The twelve weapon programs were read first, as a trial of the method
above on code small enough to check by hand: two workers with a reading
list each, `take`, `carry`, a second reader for the names, a merge, and
`./mml names apply`. The trial went through. What follows is what it
changed.

**What it cost.** Two readers: 378,768 tokens for 78 readings (2,491
lines), which `carry` wrote into 122 more places. One second reader:
295,291 tokens for 93 names. That is about 4,900 tokens a reading before
the second reading and about 8,600 with it, close to the main program's
second wave. A function that has copies costs the same to read as one
that has none.

**Settle the first word before the wave, not after.** The two workers
named the same kind of thing `Weapon4_...` and `Arm08_...`, one by the
weapon's number and one by the folder's. Both were defensible, and 65 of
93 names had to be changed to bring them into one. The lead now writes
the words for a wave down before it starts (`docs/readability/
STAGE-BRIEF.md`, and the glossary for what is settled for good).

**An old comment is a claim, not evidence.** Both workers wrote that
`func_80051BAC` queues an object "to be tested by attacks", because an
old comment said so. It queues it for the test against solid objects.
The second reader found it by reading the function. A statement about
what another function does is checked in that function or in the notes,
or it is left out.

**One reader of the whole set sees what no reader of a part can.** The
workers guessed what each weapon was from how it behaves. The second
reader, who had all twelve programs and the main program, found the
game's own list of weapon names (the debug menu) and with it proved all
twelve. Guesses dropped from 53 of 93 names to 13 of 133.

**Verify the lane between the first reading and a second.** `carry`
compares each copy with the last verified commit. If a second reader's
corrections are taken before the first reading is verified, the copies
that already got the first edit look as if they were edited on their own.
So: land the first reading, commit, `./mml verify`, then take the
corrections and carry again.

**A name with a program's number in it is not for a copy elsewhere.**
`./mml names` gives a stage function's name to its copies in other
programs. That is right for `Obj_move_accel_limited` and wrong for a name
like `Weapon5_...` on code that eight stage programs also hold: there it
was renamed for what it does (`Effect19_fill`). `./mml names check
--copies` lists every name that goes to a copy no row names. The lead
reads that list before each apply.

**A program that holds the same C three times needs three rows.** ARM09R
has three one-line routines equal to the other programs' entry. The tool
refuses one name for three functions of a program, so each got a row and
a name of its own.

**Two sides appending to one file is a merge conflict every time.** The
lead added rows to `names/claude.csv` in the main copy while the lane
added rows to it in the lane copy. Rows the lead adds outside a lane go
in `names/lead.csv`, and a lane's register and notes are changed only in
that lane's copy.

**The assembler step no longer decides what can be named.** Data outside
the loaded program had to keep its address name, because the step that
stands in for the original assembler knew it by that spelling. It now
reads `config/regfirst_names.txt` as well, and `./mml names` writes a
name there when it renames such a datum. Every copy of the repository
needs `./mml setup` once after this change.

## Added 2026-12-26: the stage programs' own tables name a third of their code

A stage program is entered through tables, and the tables are in the
game's bytes: which function is the entry of which object kind, which
routine runs in which mode, which in which action.
[STAGE-PRIMER.md](readability/STAGE-PRIMER.md) describes them.
`./mml polish kinds` reads them and writes, into `.mml/kinds/`:

- `table-names.csv`: rows for the register, to be copied to
  `names/tables.csv`. `Actor03_main` is the entry of actor kind 3,
  `Actor03_init` and `Actor03_play` its mode routines, `Actor03_act2` its
  action 2. No reading is needed and none of it is a guess, but a name
  says only what the table proves: a reader later puts a word where the
  number is.
- `kinds.csv`: every kind of every stage with its entry, kept in the
  repository as [stage-kinds.csv](readability/stage-kinds.csv).
- `families.csv`: the object each stage function belongs to. `python3
  tools/deal_readings.py` cuts a lane's reading list into packets with
  it, so a worker reads one enemy or one scene whole.
- `conflicts.csv`: what no rule names, with the reason.

**A table proves a role only where the table is.** The same C can be the
play routine of one kind in one stage and an action of another kind in
the next. The dry run of these names showed it: an empty function that is
one shot's action 0 would have named the empty function of three weapon
programs. So a name from `names/tables.csv` never goes to a copy, and
`./mml names` now says which copies follow a name at all (the rules are
at `with_copies` in `tools/verify/names.py`).

**Naming must not split the copies.** Two functions used to count as
copies when their C was the same once every address name was replaced by
its rank. Named, they no longer matched. A program's own names are now
read from its symbol list and ranked the same way, so a group stays a
group however far naming has gone in each program.

## Added 2026-12-26: a verification that fails once

One staged verification failed with `MISMATCH: ST0CB.BIN` when only tool
files had changed, and passed when run again with nothing altered. The
cause is not known. If a verification reports a mismatch in a program the
change could not have touched, run it once more. Twice is real. Do not
commit on a guess either way, and add a line here when it is seen again,
with the program it named.

## Added 2026-12-27: what the first stage programs showed

ST01 and ST09 were read by eleven workers and second-read by eight readers.
The loop of [NEXT-STEPS.md](readability/NEXT-STEPS.md) held. What it added:

- **Ten workers can edit one file at once.** Each had whole objects of
  ST09's one C file and its own copy of it. `take` put the functions
  together with no conflict, because the packets shared none.
- **Settle a shared word before the wave.** All ten called the box for the
  map test a hit box. The lead's list of words did not have it.
- **A name with a kind or a scene in it can go to the wrong object.** The
  same C runs a scene's steps in nine programs, and `./mml names` offered
  `Scene17_step_tbl` to eight that hold another scene. `./mml names check
  --copies` lists such names but does not say they are wrong. Compare each
  with `.mml/kinds/families.csv` in the program that gets it, and give the
  exceptions rows of their own in `names/lead.csv`.
- **A second name for one C stops the copying of the first.** Actor 0x67 of
  ST1D is the C of actor 0x37. Once ST1D had rows for it, the tool gave the
  actor 0x37 names to no program without a row. All of them are written out
  in `names/lead.csv` now. Compare the names to apply before and after such
  rows.
- **A function that no list holds can still be edited by two hands.** Four
  one-line routines of ST09 are the same C with different work behind
  them. `carry` says READ TWICE for such a group. That is right: leave them.

## Added 2026-12-27: what reading all stage programs showed

- **Settle words while the wave runs.** Second readers of different programs
  met the same thing under different words. One list of decisions, added to
  every open brief, kept them together; what still slipped through was put
  right when the rows were merged.
- **A carried comment can be true of the code and wrong about the object.**
  Compare the kind numbers in the comments with `.mml/kinds/families.csv`
  after the last carry. 57 comments named another program's kind.
- **An empty function has no comment worth carrying.** Write "Does nothing."
  and no more: every other empty body gets the same line.
- **A name that must not spread goes at the end of `names/tables.csv`**, the
  one file whose names never go to a copy.
- **Two faults of `./mml names` were mended, each with a test.** It refused a
  name that any other stage program had, and it lost track of a first row
  once a correction in another program had moved its name on.

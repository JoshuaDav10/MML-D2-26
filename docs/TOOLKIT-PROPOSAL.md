# Proposal: a separate toolkit for other PlayStation decompilations

Written 2026-12-26 for the owner. **Nothing here has been done.** No
repository was created and nothing was published. This page says what
could move out of this project to help other efforts, what it would take,
and what only the owner can decide.

It rests on a survey of every tool in this repository, made the same day
by reading the code, not by running it.

## The short answer

Yes, the tools and findings could be the core of an open toolkit. The
knowledge and a handful of small tools are ready to share now. The workflow
itself (`./mml`) is tied to this game in about ten deep places and needs a
real piece of work, and a second game to prove it on, before it is honest
to call it general.

## What would go in

### Ready now: knowledge, and small tools with nothing of this game in them

| What | Why another project wants it |
| --- | --- |
| The compiler look-up tables from `notes/LESSONS.md` and `notes/COMPILER_IDIOMS.md` | "The listing shows this, so write that" for GCC 2.7.2 at `-O2`. Nearly every rule is general. They need extracting from examples that use this game's function names. |
| `docs/PLAYBOOK.md` (the round checklist, giving out work, what to do when a draft is a few instructions off, switches) and the two worker briefs | How to run many workers on a matching decompilation, with measurements. |
| [POSTMORTEM.md](POSTMORTEM.md) and `notes/META_LESSONS.md` | What went wrong with counting and claims, which every such project meets. |
| The fixes to the assembler step (`tools/verify/patches/maspx-*.patch`) | Three of the six are plainly general faults of the stand-in assembler against Sony's: divide checks, the pauses after a multiply, a missing pause after a load. The others hold lists that belong to this game. These are best offered to the upstream project (mkst/maspsx) too. |
| `tools/patchasm.py`, `include/include_asm.h`, `include/macro.inc` | Lets real C sit between assembly placeholders in one file with this compiler. This is the obstacle that stopped the upstream project. |
| `./mml lab`, the raw-word re-disassembler, the pinned-download scheme | Ask the compiler a small question; read geometry instructions the splitter left as numbers; install every outside tool by hash and patch it reproducibly. |
| The 13-byte fix to the rebuilt compiler, as a patch and a test | The 64-bit rebuild of this compiler cuts a pointer and crashes. Anyone using it will meet this. |

### After a real piece of work: the workflow

Verification, the work queue, the machine-translation ladder, batches and
`submit` for parallel workers, copies of identical functions, the names
register, the readability measure, the report page with its timeline.

All of it assumes this game's shape. The ten deepest assumptions, from the
survey:

1. Two kinds of program, one main executable and many stage programs that
   repeat each other, are built into the list of functions and everything
   that reads it.
2. Capcom's archive format (a 0x800-byte header, the load address in its
   fourth word).
3. Folder and file names made from archive names.
4. The main program is called `rock_neo` in about a dozen places.
5. Fixed totals as pass conditions (205 archives, 604 parts).
6. The compile steps are written out four times, in the Makefile and in
   three tools, and kept alike by reading each other's text.
7. The assembler fix for operand order holds a list of this game's symbol
   prefixes.
8. Weapon and support programs that load over the main program's memory.
9. The list of functions is a frozen audit from July. There is no command
   that makes a first list for a new game.
10. One region, one disc, one executable hash.

The cure is one project file that states these things, read by every
tool, and one definition of the compile steps. That is a rewrite of the
edges of about 7,700 lines and their 2,600 lines of tests, not a copy.

### Stays here

The archive format, the function list and its amendments, the layouts
under `config/`, the C itself, the timeline's milestones.

## What it would take

| Step | Size | Result |
| --- | --- | --- |
| 1. Knowledge release: extract the look-up tables and guides, strip this game's names from examples, add the post-mortem | Small. Mostly writing. | A repository that is useful the day it opens, with no code risk. |
| 2. Offer the general assembler fixes upstream | Small | Other projects get them without knowing this one exists. |
| 3. Small tools, each with its test, and the pinned-download scheme | Small to medium | A starting kit for a new project. |
| 4. One project file and one compile definition; remove the ten assumptions | Large | `./mml` that can be pointed at another game. |
| 5. A command that makes the first function list for a new game, including the scan for code filed as data | Medium | The thing this project lacked for five months. |
| 6. Prove it on a second game built with the same compiler | Large, and the only real test | Without this, "general" is a claim nobody has checked. |

Steps 1 to 3 do not depend on 4 to 6. They could be done first and stand
alone.

## What must be settled before anything is published

These are facts from the repository. They are not legal advice.

- **This repository has no licence file.** Nothing in it says what others
  may do with it. A toolkit needs one from its first commit.
- **Where the code came from.** The project builds on
  ChrisNonyminus/mml1, which also records no licence here. Files that may
  still derive from it (the Makefile, the archive tools, the splitter
  extensions, the Sony header files) need checking against upstream's
  history before they are given a licence.
- **Things a toolkit must not carry.** The compiler binaries in `bin/`
  (a build of Sony's variant of GCC, with no note of origin), the header
  files under `include/psxsdk` that mirror Sony's, anything from the disc,
  the reference documents that `notes/reference` points to, and the
  folder `.mml/`. Users would supply the compiler themselves, as they
  supply the game.
- **The machine translator** (`tools/m2c`) is a full copy inside this
  repository under the GPL, version 3. A toolkit should download it by
  version, as the other outside tools already are, not include it.
- **What the notes say about Capcom's own source text.** In July a few
  functions were matched with the help of source text that Capcom left on
  a Japanese release and that a public wiki transcribes. The post-mortem
  states this. A knowledge release should be made only from findings about
  the compiler and the method, which do not depend on that text.

## Decisions for the owner

1. Whether to do this at all, and whether steps 1 to 3 alone are enough to
   start.
2. A name, and whether it lives under the owner's account.
3. A licence for the toolkit, and one for this repository.
4. Whether to offer the assembler fixes to the upstream project.
5. Which second game, if step 6 is wanted.

Until the owner says so, nothing is created on GitHub and nothing is sent
to another project.

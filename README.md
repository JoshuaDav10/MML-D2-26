# Mega Man Legends • US PlayStation decompilation

This work builds on [ChrisNonyminus/mml1](https://github.com/ChrisNonyminus/mml1) and builds on my [previous attempt](https://github.com/JoshuaDav10/MML1x10).
The goal is C source that compiles to the original bytes. The project still uses
original assembly and disc data. Code and data can move: you can add to the C, and
the rest follows ([how](docs/SHIFTING.md)).

> **December 30, 2026: the code is shiftable.** A build with nearly everything moved
> to a new place works on a real PlayStation. [What that means and how we know](docs/MILESTONES.md).
>
> **December 28, 2026: it runs on a real PlayStation.** The game built from this
> C was burned to a CD-R and started on a US console.
> [How we did it and how we know](docs/MILESTONES.md).

## Start here

**[Read the contributor manual](docs/MANUAL.md)** for a [command cheat sheet](docs/MANUAL.md#quick-reference),
[a practice exercise](docs/MANUAL.md#your-first-trial) and
[troubleshooting](docs/MANUAL.md#troubleshooting).

To match many functions at once, with or without model workers, follow
**[the playbook](docs/PLAYBOOK.md)**. Start with its
[round checklist](docs/PLAYBOOK.md#round-checklist).

The code matches, and most of it now has names and comments; some of those are
guesses and say so. For how that work was done and shared, read
**[making the source readable](docs/READABILITY.md)**.

For how the project went, what was wasted and what to do differently, read
**[the post-mortem](docs/POSTMORTEM.md)**. A proposal to share the general
tools and findings with other projects is in
[docs/TOOLKIT-PROPOSAL.md](docs/TOOLKIT-PROPOSAL.md); nothing in it has been done.

On a prepared checkout, run these from the project folder.

```sh
./mml doctor
./mml status
```

Doctor checks your tools and local US files. Status shows the last successful
clean build for this checkout. It warns if the source has changed or another
attempt for this commit failed or was interrupted. If you have no report, run
`./mml verify`. Use `./mml test` for quick checks of the scoring rules, even
without a disc. All these commands are local.

## First installation

Use a fresh Linux checkout with Git, Bash, GNU Make, cpp, xxd, coreutils,
diffutils, patch and Python 3.12+ with venv and pip. Install the little-endian
MIPS binutils commands `mipsel-elf-as`, `mipsel-elf-ld`, `mipsel-elf-objcopy`
and `mipsel-elf-objdump`. The tracked compiler in bin/cc1-27 must run on this
host. Tested on x86-64 Linux with Python 3.14. Allow a few GB of temporary
space. The host tools are checked separately from the pinned Python packages.

Most systems do not ship the MIPS binutils under these names. Arch users can get
`mipsel-elf-binutils` from the AUR. Elsewhere, build
[GNU binutils](https://www.gnu.org/software/binutils/) with
`./configure --target=mipsel-elf --disable-nls`, then `make` and `make install`.
We use version 2.45. No MIPS C compiler is needed.

A fresh download from GitHub was tested on December 28, 2026, on the same PC but
sealed off from its other files. With these steps it built the same bytes. Other
systems are untested: please open an issue if a step fails on yours.

1. Run `./mml setup`. This installs the pinned Python packages in .venv,
   downloads three specific upstream tool snapshots, checks their hashes,
   applies the patches in tools/verify/patches and checks the resulting files.
   It refuses to replace unrecognized tool directories. Keep an old checkout
   with modified submodules separate. No environment activation is needed.
2. Use your own US disc. With dumpsxiso from
   [mkpsxiso](https://github.com/Lameguy64/mkpsxiso) installed, run
   `./mml extract /path/to/track1.bin`. It checks Track 1 and the extracted
   files and refuses to replace disks/us. A warning about a gap of 15900 sectors
   at the end is normal: that is Track 2, which holds only silence. Skip extraction if you already have
   [the expected files](disks/README.md).
3. Run `./mml doctor`, `./mml test`, then `./mml verify`.
4. Optional local Git hooks can be enabled with `make install_hooks`. This
   sets core.hooksPath for the repository, shared by linked checkouts.
   Each branch supplies its own hook files. Review any existing hooks first.

For offline setup, `./mml setup --cache /path/to/cache` expects the three
revision-named .tar.gz files listed in tools/verify/toolchain.py and a wheels/
directory with compatible Python packages and their build dependencies.

## Play what the code builds

`./mml disc` builds the C in this folder, uncommitted changes included, and
writes a playable image to `.mml/disc/mml.cue`. Add `--play` to open it in
DuckStation. It needs your own Track 1 beside `disks/us` (or `--track FILE`);
Track 2, a silent sound track, is added when it is there. It takes about two minutes.

- With no change to the C, the image is your original disc, byte for byte.
- Programs may grow or shrink. A file that no longer fits its place on the disc
  moves to the end of the data track, and the disc's directory and the game's own
  table of files follow. How much room each program has, and how to test that
  everything still follows: [docs/SHIFTING.md](docs/SHIFTING.md).
- Data that is not C (text, pictures, models, sound) stays the original's.
- The image holds the game. Share a patch, never the image.

[Mods](mods/README.md) go on a copy of the original game. The first one is a red bandana for Mega Man.

With a CD burner and `cdrdao` installed, `./mml disc --practice` rehearses a
burn on a blank CD-R without writing it, and `./mml disc --burn` writes it.
`--speed` and `--device` change the defaults (8, `/dev/sr0`). A burned disc
needs a console with a modchip or a similar way to start copies.

## Fast experiments on this PC

A full `./mml verify` also saves local linker inputs under its own
.mml/runs/ directory. It always starts from scratch. The fast commands read
those saved inputs and never update the official report.

```sh
./mml targets --archive rock_neo --min-words 30 --limit 5
./mml show func_8001D878
./mml try func_8001D878
./mml try func_80101B70 --archive ST11
```

The two trials above are known-good examples. They compile an entire C file
and link it at the original addresses. The first compares the complete main
executable. The second compares one complete stage program inside an archive.
The fast check includes **only this C file** from your workspace. All other
compiled files come from the verified commit. Header or tool changes need
a staged full build. Repeat `./mml verify` after changing commits.

1. `targets` lists functions with an existing C file that still uses the
   original assembly for that function. These placeholders are called stubs.
   The list groups identical stage bodies and omits stage bodies already
   credited elsewhere. It excludes raw assembly that needs mapping first.
   A short function can still be hard. Pick a mix of sizes for benchmarks.
2. `show` prints the source path, last verified state and original instructions.
   Use a function name or hex address. Add `--archive ST11` when multiple
   stages use the same address. Any old drafts are unverified clues.
3. Edit the source file and run `./mml try NAME`. Alternatively use
   `./mml try NAME --draft /path/to/snippet.c` to replace one INCLUDE_ASM
   in a temporary copy. Include any needed declarations. The original
   source stays untouched. Use `--file /path/to/whole.c` for a full-file
   replacement. Parallel trials use independent temporary directories.
4. **EXACT TRIAL** requires a compiled C body, matching location, size and
   bytes, plus a byte-identical module. **DIFFERENT** lists the first few
   mismatches with the expected instruction on the left and your result on
   the right. **CHECK LAYOUT** means surrounding bytes or placement changed.
   Only the exact result exits successfully. Review the code before adopting
   a draft. You must put any successful temporary edit into the actual source.
5. Stage and verify the integrated change using the daily workflow below.

Run `./mml test --linked` from a clean verified checkout after changing fast
build tools. It runs the quick tests, then independently recompiles each file
that has verified C, selecting one function per file and checking the whole
linked module. The local focus/ folder in each clean run contains game-derived
objects and references. Never publish it. Older focus/ folders may be removed
to reclaim space. Preserve audit.csv and result.json for historical comparisons.

## Daily work

1. Start with `./mml status`. Keep the last passing commit as a comparison.
2. Edit a function and use `git add path/to/file.c` to select the change.
   `./mml verify --staged` previews the staged build. It leaves the last
   official result alone. Keep verifier files in sync with the index.
3. Inspect `git diff --cached`, then commit the change locally. Run
   `./mml verify` with a clean checkout. It rebuilds in a new temporary folder
   every time. Use `./mml verify -j 2` to reduce parallel work on smaller hosts.
4. Read the delta and the list of new addresses in the report. A passing
   rebuild can legitimately add zero C. Record the revision, report and what
   you learned. The optional pre-push hook checks for a pass on the exact tip
   of the branch you are pushing. Nothing here publishes a change automatically.

The original Makefile targets are useful for experiments in a separate local
build tree. Their cached files never contribute to the official result.
The July notes, old audit scripts and generated counts are historical records.
Use this workflow for current measurements.

## What counts

- **Matching** means the main executable, 205 archives and 604 configured
  chunks compare byte for byte with the checked disc files. The archive
  builder starts with original data and replaces configured portions.
  This check covers those files, not a reconstruction of the entire disc.
- **C credit** requires a compiler-emitted function, linked bytes at its
  mapped location and an exact byte match. In the temporary build every
  corresponding assembly fallback is replaced with an assembler error.
  The verifier tests that the assembler rejects one. A matching build
  alone says nothing about readability or the quality of the C.
- **Coverage** counts the main engine and each distinct stage machine-code
  body once. Identical stage bytes can appear in several archives. The
  location count is reported separately. The 12 weapon programs and the
  support program are counted with the stages since 2026-12-26. Sony's
  library and the boot program are excluded.
  [The audit of 2026-12-26](docs/AUDIT-2026-12-26.md) measures both. Percentages by bytes account for
  function size. These numbers cannot predict the amount of time remaining.
  Functions that were assembly in the original game stay assembly and are
  counted apart from these figures. `tools/verify/baseline/by_hand.csv` names
  them and `tools/verify/baseline/AMENDMENTS.md` gives the evidence for each.
- The fixed July reference comes from the audited dev revision `0ebc1b6`.
  The checked-in compressed CSVs contain metadata. Changes to addresses,
  lengths or hashes require a reviewed map update. Lost C credit is an error.
  The previous local passing report is also checked when it is an ancestor.
  A new checkout starts with July only. Review baseline and verifier changes
  independently before trusting new results.

Reports stay local under .mml/runs/. Each successful run saves result.json,
audit.csv, blocked.csv and build.log. The latest verified report is
.mml/latest.json. Failed builds leave a log when the build started. Keep
any evidence you need before removing old run directories.

Use `./mml --help` to list commands.

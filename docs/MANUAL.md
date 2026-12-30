# Mega Man Legends decompilation manual

**US PlayStation edition · The contributor’s guide to `./mml`**

Use this guide to set up a checkout, try a function, interpret a mismatch and prove a change. Start in a terminal at the top of the repository, where the files `mml` and `Makefile` live. All commands run locally.

**Coming back after a break?** Run `./mml status`. If it says **VERIFIED** with no warning above it, go to [Your first trial](#your-first-trial). On a new machine, start with [First installation](#first-installation).

## Quick reference

| I want to… | Run |
| --- | --- |
| Check the last verified result | `./mml status` |
| Install project tools | `./mml setup` |
| Extract my own US disc image | `./mml extract "/path/to/Track 1.bin"` |
| Check tools and disc inputs | `./mml doctor` |
| Test the verification rules | `./mml test` |
| Look for code on the disc that the function list leaves out | `tools/verify/scan_unlisted.py .mml/runs/COMMIT-*/audit.csv` |
| Check that counted functions are built from their C, by changing a sample | `tools/verify/probe_mutations.py .mml/runs/COMMIT-*/audit.csv` |
| See how much of the code a reader can follow, by function and by file | `./mml polish status`, with `--lane NAME --worst 20` for one worker's files |
| Check that a readability edit left every byte alone | `./mml polish check` (the C files that differ from the last commit), or `./mml polish check FILE --draft COPY`, or `./mml polish check --all` (every C file changed since the last verified commit) |
| See which address names the most code would read better for, to name those first | `./mml polish vocabulary`, with `--lane NAME --top 40` |
| See who owns which files in the readability work | `./mml polish lanes` |
| Rename functions and data everywhere from the register in `names/` | `./mml names check`, then `./mml names apply` (the lead) |
| Find unfinished functions | `./mml targets` |
| Find repeated stage dispatchers | `./mml patterns` |
| Sort what is left into work tiers | `./mml queue` |
| See progress over time and what is left, with a difficulty for each function | `./mml report`, then open `.mml/report.html` |
| Solve what a machine can, with no model | `./mml auto --batch r1` |
| Get one page on a function before writing it | `./mml brief func_80108B9C --archive ST03` |
| Test a draft, record it and copy it to look-alikes | `./mml submit func_80108B9C --archive ST03 --draft my.c` |
| Test a draft the way submit would, in the batch's copy of the file, and record nothing | `./mml submit func_80108B9C --archive ST03 --draft my.c --batch NAME --dry` |
| Hand a function to a stronger worker | `./mml defer func_80108B9C --archive ST03 --note "…"` |
| Review, recheck, re-copy or merge recorded drafts | `./mml batch status`, `check`, `spread` or `merge` |
| Join batches that changed the same files | `./mml batch replay NEW --from A --from B` |
| Deal worker lists that stay clear of an open batch | `./mml queue --deal 4 --each 40 --avoid OPENBATCH` |
| Lay out jump tables after new C files are made, in the stages and in the main program | `./mml switches --own`, or one program with `--archive ST03` or `--archive rock_neo` |
| Inspect original instructions | `./mml show func_8001D878` |
| Score a local permuter experiment | `./mml permute score mml_DDE4` |
| Ask the compiler how it treats a small C file | `./mml lab question.c` |
| See the compiler's instruction order after each pass | `./mml lab question.c --passes /tmp/passes` |
| Fit one exact draft to every look-alike in other stage files and record them | `./mml twins spec.json --batch NAME --submit --family ST0A/func_801099DC` |
| Test a saved edit | `./mml try func_8001D878` |
| Specify a stage | `./mml try func_80101B70 --archive ST11` |
| Build a disc image and play it | `./mml disc --play` |
| Check that code and data can still move | `./mml shift` ([guide](SHIFTING.md)) |
| Rehearse a CD burn, then write the CD | `./mml disc --practice`, then `./mml disc --burn` |
| Rehearse the files selected for a commit | `./mml verify --staged` |
| Rebuild and record a clean commit | `./mml verify` |
| Test the fast workflow across all files with verified C | `./mml test --linked` |
| Look up command options | `./mml --help` or `./mml try --help` |

**Which result counts?** Use `try` while editing, `verify --staged` before committing and `verify` after committing. Only a successful clean `verify` updates the official local report.

### Contents

1. [First installation](#first-installation)
2. [Your first trial](#your-first-trial)
3. [Choosing a function](#choosing-a-function)
4. [Testing an edit or draft](#testing-an-edit-or-draft)
5. [Saving and verifying a change](#saving-and-verifying-a-change)
6. [Reading the score](#reading-the-score)
7. [Troubleshooting](#troubleshooting)
8. [Command options and glossary](#command-options-and-glossary)

## First installation

### Check your starting point

Open a checkout containing the `mml` launcher. If you are already somewhere inside that repository, these commands take you to its top folder and identify the current branch.

```sh
cd "$(git rev-parse --show-toplevel)"
git status -sb
./mml --help
```

If you have an older checkout with custom tools or submodules, preserve it. Use a separate checkout of the revision containing this manual. Each working folder has its own setup and local reports.

### Prepare Linux

This workflow has been tested on x86-64 Linux with Python 3.14. You need a few GB of temporary space and these prerequisites.

- Git, Bash, GNU Make, `cpp`, `patch`, `xxd`, `cmp` and `sha1sum`.
- Python 3.12 or newer with `venv` and `pip`.
- Little-endian MIPS binutils providing `mipsel-elf-as`, `mipsel-elf-ld`, `mipsel-elf-objcopy` and `mipsel-elf-objdump`. The historical compiler in `bin/cc1-27` must run on your system. It is GCC 2.7.2 built for a 64-bit host with one 13-byte fix for a crash of that build; `tools/verify/toolchain.py` records the bytes and the hash before the fix, and `tools/verify/test_compiler.py` checks them.
  [The README](../README.md#first-installation) says where to get the MIPS binutils.
- For extraction only, `dumpsxiso` from the mkpsxiso project.

```sh
./mml setup
```

Setup checks the host tools, installs Python packages in `.venv`, downloads three pinned tool versions and applies the project's patches. It checks the downloaded and patched contents. The launcher handles the Python environment for you.

### Supply the original files

Use your own US PlayStation copy. **Choose one route.** Keep game files and extracted data out of Git.

- **Already extracted?** Use the existing `disks/us/` directory or a directory link there. It needs `ROCK_NEO.EXE` and the 205 original `.BIN` archives under `CDDATA/DAT/`. Skip extraction.
- **Have a Track 1 image?** Replace the example path below with yours. Quotes protect spaces in filenames. With no path, the command looks for `disks/mml1.us.track1.bin`.

```sh
./mml extract "/path/to/Track 1.bin"
```

Extraction checks the image and extracted files. A warning about a gap of 15900 sectors at the end is normal: that is Track 2, which holds only silence. The last line should say `OK  Verified extraction`. It refuses to overwrite an existing `disks/us`, including a link. If the folder is already there, try `doctor` first.

### Establish a baseline

Run each line in order. Stop at the first failure and see [Troubleshooting](#troubleshooting).

```sh
./mml doctor
./mml test
git status --short
./mml verify
./mml status
```

Expect four OK checks from `doctor`. An empty `git status --short` means the checkout is clean. Review any changes before verifying. The first clean build also prepares inputs for fast trials. Use `./mml verify -j 2` to limit the build to two workers on a smaller machine.

## Your first trial

This exercise uses a function that already matches. It works on a prepared checkout with a verified current commit.

```sh
./mml show func_8001D878
./mml try func_8001D878
```

The first command identifies `src/rock_neo/scene.c` and shows the original instructions. The second recompiles the entire file, puts it back into the main program and checks the result. Look for **EXACT TRIAL** and **16 linked bytes**.

**Why link the file?** The compiler can leave a memory address unfinished. The linker fills in the address. Checking after that step catches functions that run the right operation on the wrong data.

### Practice finding a mistake

Optional exercise for Bash on Linux. This creates a temporary copy of `scene.c` and changes one array read from element zero to element one. The source in Git stays untouched. The final command **should fail**.

```sh
trial_dir=$(mktemp -d) &&
sed 's/D_80098AB8\[0\]/D_80098AB8[1]/' src/rock_neo/scene.c > "$trial_dir/scene.c" &&
./mml try func_8001D878 --file "$trial_dir/scene.c"
```

Look for **DIFFERENT**. At offset `+0x0004`, the word on the left ends in `8ab8` and the one on the right ends in `8ab9`. The function is the right length, but it reads the next byte. If the example changes in a later revision, first check that the source still contains the expression used by the exercise.

Now test the real file again.

```sh
./mml try func_8001D878
git status --short
```

The original should still pass. You can discard the temporary copy. Neither attempt changed the score.

## Choosing a function

A **stub** is a placeholder in a C file that includes the original assembly. Start with a stub if you want to work on C without first reorganizing the assembly.

```sh
./mml targets --limit 5
./mml targets --archive rock_neo --min-words 30 --limit 5
./mml targets --archive ST11 --limit 5
```

Read each row from left to right. It gives the archive, instruction count, function name and file to open. `rock_neo` is the main executable. Names such as `ST11` identify stage archives. One instruction word is four bytes. The shortest function can still involve unusual hardware behavior.

The queue comes from the last verified commit. Identical stage code appears once, and stage code already credited elsewhere is excluded. Raw assembly that still needs a C file is outside the queue. Editing a file leaves the queue unchanged until a clean verification records the change.

### Inspect a target

```sh
./mml show func_8001DDE4
./mml show 0x80101B70 --archive ST11
```

The first example is a stub in `scene.c` at the time of writing. The second uses a hex address. Different stages can load different code at the same address, so specify the archive when prompted. If a named example has since been solved, choose another entry from `targets`.

## Testing an edit or draft

Choose one of the following three methods. Use the name and path of your own target. An unmodified stub will fail `try` because there is no C implementation to test.

### Edit the project file

Open the path printed by `show`. Find the `INCLUDE_ASM` line for the function. Replace that placeholder with your proposed C definition, save the file and run the trial.

```sh
./mml try func_8001DDE4
```

The label in parentheses describes the **last verified commit**. Seeing `stub` there while testing a new C body is normal. Read the trial result below it.

### Try a snippet without editing the project

Put a proposed function definition and any needed declarations in a separate file. Keep scratch files outside the repository so Git sees a clean checkout. Replace the example path below.

```sh
./mml try func_8001DDE4 --draft "/path/to/snippet.c"
```

The tool replaces one matching `INCLUDE_ASM` in a temporary copy. The surrounding declarations already in the real C file remain available. This requires exactly one matching placeholder. Use the next method for functions that already have a C implementation.

### Try a complete replacement file

```sh
./mml try func_8001D878 --file "/path/to/scene.c"
./mml try func_80101B70 --archive ST11
```

The first example supplies a complete C file. The second checks an existing stage implementation in the working folder. You can add `--archive` to either temporary method. Use only one of `--file` and `--draft` at a time.

**Temporary changes stay temporary.** After a successful experiment, review the code and copy the intended changes into the actual source. Rerun `try` without the temporary option.

### Interpret the result

| Message | Meaning | Next step |
| --- | --- | --- |
| **EXACT TRIAL** | C compiled at the expected address and size. The whole linked executable or stage program agrees. | Review readability and test the integrated change. |
| **DIFFERENT** | One or more instruction positions differ. The left side is the original and the right side is the trial. | Start with the first mismatch. An extra instruction can shift all the following ones. |
| **CHECK LAYOUT** | The function bytes agree, but its location or other bytes in the module changed. | Check neighboring functions, declarations, data and alignment. |
| **FAIL** or compiler error | The tool could not finish a valid comparison. | Read the first specific error above the final message. Fix it before interpreting the result. |

A fast trial recompiles **one file** against the previous clean build. Other edited C files are excluded. For a stage it checks one program inside an archive. If your change spans several files, headers or build settings, use the staged workflow below.

## Map assembly blocks for stage dispatchers

Run `./mml map-stages` on a verified commit to find blocks with byte-indexed
dispatchers that are still in assembly. Add `--archive ST06` to limit the
search. The scanner checks local archive hashes, function bytes and handler
tables. It excludes bodies already available as stubs or credited in C.
Archive copies are listed separately and counted once in the distinct total.

Run `./mml map-stages --patch` on a clean verified tree to prepare a patch
and a candidate CSV under `.mml/maps/`. The same archive filter works here.
The tool checks that the patch applies and leaves the source tree alone.
Each selected assembly block becomes one C file containing assembly placeholders
in address order. This preserves neighboring routines and gives each one
a place to test C. The splitter uses `func_ADDR` for raw `D_ADDR` code labels.
Existing files, gaps, unexpected layouts or changed bytes stop patch generation.

Review the printed patch, then use `git apply --index PATH_TO_MAPPING_DIFF`.
Follow the staged preview and clean verification steps below. Expect zero
new C bytes from mapping alone. After verification, `./mml patterns --test`
checks the newly available candidates. Keep mapping and C replacements in
separate commits so their effects are easy to check.

## Find and test stage dispatchers

Run `./mml patterns` to list eligible stage functions that read one unsigned
byte, use it to select a handler from a table and call that handler. The scan
uses the last verified commit. It looks only at stage functions already mapped
to C stubs. Each pattern must match all 15 instructions except for the field
offset and table address. The offset must be nonnegative and the first table
entry must point to a known function in that stage. A body already credited
in any stage is excluded.

Run `./mml patterns --test` with unchanged sources and build inputs to generate
drafts. The tool uses the same compiler and whole-stage comparison as `./mml try`.
It tests each archive copy independently, then all the drafts for each file
together. A distinct function passes only if all its copies and combined files
pass. A failed trial returns a nonzero exit status.

Each run prints a new private folder under `.mml/patterns/`. Open `results.csv`
for the table address, field offset, first handler and verdicts. Under `src/`
in that folder, find the directory named for the source file without its
extension. It contains the individual C snippets and logs plus `combined.c`
and `combined.log`. The command leaves the project sources and progress report
alone. A match still needs review of the argument types, handler signatures
and field names before integration. Only clean verification earns credit.

## Work through the queue in bulk

For many functions at once, follow [the playbook](PLAYBOOK.md). In short:

```sh
./mml queue
./mml auto --batch r1
./mml batch check r1
./mml batch merge r1
git add -A && ./mml verify --staged
```

`./mml queue` writes `.mml/queue.csv`, one row per distinct unmatched function,
with a tier and a leverage score. It then writes the progress report, described
under [The progress report](#the-progress-report). `./mml auto` translates each one by machine
and keeps the exact results. `./mml brief` and `./mml submit` are for the rest,
by hand or by a worker model following [the worker instructions](WORKER_BRIEF.md).
Each exact draft is copied to every function with the same instruction shape.

Recorded drafts wait in `.mml/batches/NAME`. Nothing in the checkout changes
until `./mml batch merge`, and nothing counts until `./mml verify` passes.

Three guards come from the rounds run so far. `submit` stops one worker after
20 failed drafts of one function and says to `defer` it. `batch merge` refuses
when another batch holds unmerged functions in the same files, and prints the
`batch replay` command that joins them. `brief` lists declarations further
down the file as well as above the function. Before leading a round, read the
[round checklist](PLAYBOOK.md#round-checklist).

Three more come from the fourth split round. `submit` refuses a draft that
declares, with another return type, a function that is still a stub in the
same file, and names the type the file uses. Such a draft used to be recorded
and then blocked the other function. When a draft has another length than the
original, the result adds a list headed "Lined up by instruction", in which
one added instruction is one place and not every position after it. `brief`
reads a function that the split left as raw `.word` lines, because it uses the
geometry unit, back into instructions with names and labels, and lists the
data it uses that has no link name.

## Optional main-game searches

The permuter tries variations of a C function. It needs a clean verified build and
a local decomp-permuter checkout containing the saved experiments. From the
modern checkout run setup **once**, then run the controls.

```sh
./mml permute setup ../MML-D2-26/tools/decomp-permuter
./mml permute test
./mml permute score mml_DDE4
./mml permute run mml_DDE4 -j 2
```

Setup exports upstream revision `70d74f7eff7e` from local Git, applies the
preserved local edits and then the MML updates from `tools/verify/patches`.
It copies each experiment's `base.c` and `settings.toml` into the ignored
`tools/decomp-permuter/` folder. Existing installations are left alone.
Old outputs stay in the original checkout. In the imported 53B40 experiment,
a declaration replaces an obsolete assembly include for the now verified
neighbor 57924. The assembly guard stays on.

Use `score` for a single pass. Add `--file path/to/source.c` to try an alternate
preprocessed candidate with the experiment's declarations. Use `run` for a
foreground search. The default is one worker. Ctrl+C stops the search.
Look for `output-*/source.c` in the experiment folder. The two 53B40 helper
scripts now use these commands. The launcher no longer kills other processes
or starts a detached job.

Each launch takes its target object and global data references from the verified
build. All experiments share the main program's compiler flags and assembly
steps with `./mml try`. The score adds 10 per differing instruction row and
100,000 per extra or missing row. It compares only the selected function and
can ignore branch destinations. **Zero is a lead.** A neighboring change or a
wrong final address can still fail. Review the winning function in context,
then use `./mml try NAME --draft snippet.c` for a stub or `--file` for the complete
project source file. Only clean verification records progress.

The controls compare two independently compiled and linked copies of each
trial, including a correct function, a changed bit mask, a shorter body and
a changed neighbor. They also check compiler failure and a missing symbol,
then run a two-choice search with two workers and link the emitted winner.
Stage overlays still use `./mml try --archive`.

## Saving and verifying a change

Git keeps three versions in play. Your **working copy** is what you have saved. The **staging area** holds the edits selected for your next commit. A **commit** is a local snapshot with an identifier. A commit stays local until someone explicitly publishes it.

| Check | What it reads | Updates the official report? |
| --- | --- | --- |
| `./mml try NAME` | One saved file or temporary candidate, plus verified build inputs | No |
| `./mml verify --staged` | A fresh build of Git's staged snapshot | No |
| `./mml verify` | A fresh build of the current commit in a clean checkout | Yes, on success |
| `./mml status` | The saved report and current Git state | No |
| `./mml report` | The saved report, the work queue and the record of earlier verified commits | No |

### The progress report

`./mml report` writes one page, `.mml/report.html`. Open it in any browser. It
is a single file and loads nothing from the web. `./mml queue` runs it too, so
the page is current after every round.

- **How we got here.** A timeline with one step for each verified commit. Drag
  across the chart, use the slider or press Play to see what was matched and
  when, with the commit messages of each step and a total for each day.
  A diamond marks a milestone, with a few sentences on what happened there.
  Where the list of functions itself grew, the step says by how much: more
  code to match makes the share fall, and nothing was lost. To explain a
  point on the timeline, add a row to `tools/verify/chapters.csv` (commit,
  title, text; no counts in the text) and run `./mml report`.
- **What is left.** Every open function with a difficulty from free to very
  hard, a kind and a note. The list can be searched, filtered and sorted.
  `.mml/report.csv` holds the same list for a spreadsheet.
- **Work the numbers do not show**, such as machine-translated functions that
  nobody has read yet.

The difficulty is a judgment, not a forecast of time. The rules are printed at
the bottom of the page and live in `tools/verify/difficulty.py`. Change the
rules and their printed text together.

The timeline comes from the records `./mml verify` keeps on this machine. Its
numbers are copied to `.mml/history.csv`, which is small, so the timeline
survives when old folders under `.mml/runs` are deleted. A fresh clone starts
its timeline at its first verified commit.

### Review and stage

This example assumes your change is in `scene.c`. Use your own file paths. Select only the changes you intend to keep.

```sh
git status --short
git diff -- src/rock_neo/scene.c
git add -- src/rock_neo/scene.c
git diff --cached
./mml verify --staged
```

Check for **STAGED PREVIEW**. If you edit a file again, stage the new edit and repeat the preview. Stage related headers too. Keep the verifier and input checks in sync with the staging area.

### Commit and prove it

Proceed only after the preview passes and you understand the change. Replace the example message with an accurate description. Check names, types, intent and any unusual compiler workarounds. An exact byte match alone cannot judge readability.

```sh
git commit -m "Describe the function and what changed"
git status --short
./mml verify
./mml status
```

If `git status --short` prints anything, inspect those paths before the clean check. A new commit, even one changing only documentation, needs its own verification for the fast commands. If the build fails after committing, fix the issue in a follow-up change and verify again. The previous passing report remains available.

### Optional contributor checks

`make install_hooks` sets the repository's Git hooks path. This setting is shared across linked working folders. Inspect existing hooks before opting in. The commit hook checks for local files that should stay private, protects historical tables and runs the quick tests. The push hook checks local inputs and that the outgoing branch tip has a current passing report.

For a contribution, record the commit ID, function and archive, the verification outcome, newly credited bytes and any remaining uncertainty. Keep disc images, generated assembly, objects, extracts, local caches and raw build logs out of public submissions.

## Reading the score

Start with `./mml status`. Read the **first line** before trusting the numbers beneath it. A warning can appear above an older successful report.

- **VERIFIED** with no warning means a clean build passed for this commit. Run `doctor` separately to check the inputs on disk today.
- **STALE** means the commit or working files differ from the saved clean state. This is expected while editing.
- **CAUTION** means the latest attempt for this commit failed or was interrupted. The numbers below it belong to the last pass.

### What a match proves

The verifier compares the executable, 205 archives and 604 configured pieces with the US originals. The archive builder retains original data outside the configured pieces. A passing rebuild can coexist with a lot of original assembly.

For C credit the verifier checks that the compiler emitted a function, the linker placed it in the expected range and the bytes match. In the temporary build, trying to use the original assembly fallback for that C function triggers an error.

The main game and distinct stages are counted separately. A stage function appearing in five places can earn five location checks and one distinct body. If you match another copy of an already credited body, you may see a new occurrence and zero new bytes. Coverage excludes SDK, boot, weapons and support code outside the measured map. Functions that were assembly in the original game are counted apart: `tools/verify/baseline/by_hand.csv` names them, `AMENDMENTS.md` beside it gives the evidence for each, and `./mml status` prints them on their own line.

**Since July** compares with the fixed baseline at `0ebc1b6`. A second comparison appears when a prior local passing commit is an ancestor of this one. Check the revision label. Repeating verification of the same commit can give a zero change. Byte coverage measures how much mapped machine code has verified C. It cannot predict hours remaining.

### Where the evidence lives

| Local path | What to look for |
| --- | --- |
| `.mml/latest.json` | Last successful official report, commit, run ID and changes in credit |
| `.mml/last-attempt.json` | Latest official attempt, including its run ID and completion state |
| `.mml/runs/RUN/result.json` | One successful run, including its mode and tool versions |
| `.mml/runs/RUN/audit.csv` | Function names, addresses, sizes, origin and hashes |
| `.mml/runs/RUN/blocked.csv` | Locations where the assembly fallback was disabled |
| `.mml/runs/RUN/build.log` | Diagnostic output if the build started |
| `.mml/runs/RUN/focus/` | Saved inputs for fast local trials from a clean verification |

Replace `RUN` with the run ID in the report. To print the latest report or find the folder for the latest official attempt, run these from the repository root.

```sh
python3 -m json.tool .mml/latest.json
python3 -c 'import json; print(".mml/runs/" + json.load(open(".mml/last-attempt.json"))["run"])'
```

A staged preview prints its own path and leaves the official report alone. Keep the current run and its ledger intact. Old `focus/` folders can be archived separately if disk space is tight. Keep all game-derived files local.

## Troubleshooting

| Symptom | What to do |
| --- | --- |
| `./mml` is missing | Run `git status -sb` and `git rev-parse --show-toplevel`. Open a checkout containing the launcher and run commands from its top folder. |
| Missing host command or compiler | Install the named prerequisite or check its location on your PATH. Confirm the tracked compiler is available. Rerun `./mml setup`. |
| Missing Python package or tool | Run `./mml setup`, then `./mml doctor`. Preserve any locally modified tool directories before moving them aside. |
| Refuses to overwrite `disks/us` | Check the existing extraction or link with `./mml doctor`. A broken link also occupies the path. Preserve the original files. |
| Wrong input bytes or archive count | Check that the source is your US release and the directory contains the expected extraction. Leave the reference hashes intact. |
| No verified commit, missing trial inputs or wrong commit | On a clean checkout, run `./mml verify` once. Reports are local to each working folder. |
| Unknown or ambiguous function | Copy a name from `targets`. For a repeated stage address, add the correct `--archive`. Raw assembly needs mapping first. |
| No independent C body | The original placeholder is still active. Save your C definition or use `--draft`. |
| Expected one INCLUDE_ASM | Check the target and file. If the function already has C, use `--file` or edit the source directly. |
| Build inputs changed | Stage the complete set of related changes, review `git diff --cached`, then run `./mml verify --staged`. |
| Another verification is running | Wait for that verification to finish in this checkout. Fast trials use separate temporary folders. |
| A range, address set or previous ledger changed | Stop claiming progress. Inspect the change and recover the original ledger if needed. Boundary changes require a reviewed map update: an entry in `tools/verify/baseline/AMENDMENTS.md` with the owner's yes, and its rows in `amendments.csv`. |
| A clean build failed | Save the first error and run ID. Inspect the run's log if present. Check `./mml doctor` and retry after fixing the cause. |

If you need help, include the command, commit ID from `git rev-parse --short HEAD`, target, archive and first relevant error. Review snippets for personal paths and game data before sharing.

## Command options and glossary

All commands accept `--help`. Paths such as `/path/to/snippet.c` are examples. Replace capitalized names such as `NAME` and `ARCHIVE` with real values. Brackets below mean optional arguments. Leave the brackets out when typing.

| Syntax | Options and defaults |
| --- | --- |
| `./mml setup [--cache DIR]` | For offline setup, supply the three revision-named `.tar.gz` files listed in `tools/verify/toolchain.py` and a `wheels/` subfolder containing compatible packages and build dependencies. An assembler step installed by an older commit is upgraded in place with the patches in `tools/verify/patches`. A tree that setup does not know is left as it is and reported. |
| `./mml extract [TRACK]` | Optional US Track 1 image. Default is `disks/mml1.us.track1.bin`. |
| `./mml doctor` | Checks the compiler, host commands, Python environment, patched tools and original inputs. |
| `./mml status` | Reads saved results. A missing, stale or interrupted result returns a nonzero exit status. |
| `./mml report` | No options. Needs a verified commit and its work queue. Writes `.mml/report.html`, `.mml/report.csv` and `.mml/history.csv`. Compiles nothing. |
| `./mml twins SPEC.json --batch NAME [--show] [--submit] [--family] [--plain NAME] [--dir DIR] [ARCHIVE/FUNCTION ...]` | Needs an open batch. `SPEC.json` holds `leader`, `draft`, `decl` and optionally `ret` and `force`. Tries each copy with `./mml submit --dry`, in the batch's copy of its file. Records with `./mml submit` only with `--submit`, and only a copy whose trial was exact. Keeps briefs and generated drafts in `.mml/twins/NAME`. See docs/WORKER_BRIEF.md, "A draft that fits every copy". |
| `./mml targets [--archive ARCHIVE] [--min-words N] [--limit N]` | Positive integers. Defaults to one word minimum and twelve rows, shortest first. |
| `./mml map-stages [--archive ARCHIVE] [--patch] [--all]` | Locate eligible assembly segments or prepare a private mapping patch. `--all` takes every unnamed stage assembly block, not only those with a dispatcher in them. |
| `./mml map-main [--patch]` | List the main program's unnamed assembly blocks and the functions in each, or prepare a private patch that gives every function a stub in a C file. The patch adds no C code: verify it staged and expect no change in matched bytes. |
| `./mml patterns [--test]` | List stage dispatchers. Add `--test` to generate and link private drafts for each copy and file. |
| `./mml show NAME [--archive ARCHIVE]` | Accepts a function name or hex address. Shows the verified state and original instructions. |
| `./mml try NAME [--archive ARCHIVE]` | Optionally add either `--draft FILE` or `--file FILE`. Only an exact trial returns success. |
| `./mml verify [--staged] [-j N]` | `--jobs N` also works. Choose 1 to 32 workers. Default is the CPU count capped at six. |
| `./mml test [--linked]` | Quick checks need no game data. The linked sweep also needs a clean verified checkout. It selects one function per file containing verified C, recompiles the file and checks its whole linked module. |

**Archive** — A container of game files. A single stage program is only part of its archive.

**Assembly** — A readable description of the processor's instructions. The goal here is to express their behavior in understandable C that builds to the same bytes.

**Clean build** — A rebuild in a fresh temporary folder. It uses the selected Git snapshot and the checked original inputs.

**Clean checkout** — A working folder with no pending changes or untracked files visible to Git. Ignored local inputs and reports can remain.

**Linker** — The tool that combines compiled files and fills in addresses. A wrong address can change behavior even if the instruction count stays the same.

**Offset** — Distance in bytes from a starting point. In a trial, `+0x0004` means four bytes from the function's start.

**Worktree** — A working folder for a Git repository. Multiple worktrees can share history while keeping separate files, tools and reports.

[Back to quick reference](#quick-reference)

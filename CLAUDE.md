> **Build and progress update.** On this branch the [current workflow](README.md) supersedes the old dev-only, submodule, build, audit and reporting instructions below. Preserve all other project guidance. Use `./mml status` for current results and [the README](README.md) for setup and verification.

# MML Decomp — Project Rules (Claude Code)

Matching decompilation of Mega Man Legends (PSX, US), binary ROCK_NEO.EXE.
Goal: C source that recompiles to a byte-for-byte identical binary.

## Session start — required reading
0. Before leading or joining a round of matching work on this branch: the
   round checklist in `docs/PLAYBOOK.md`, and the last section of
   `notes/LESSONS.md` before writing any C. Both were written from measured
   mistakes of the 2026-12-25 rounds.
1. `HANDOFF.md` — current state and where to pick up.
2. `notes/LESSONS.md` — compiler idioms proven against the hash; read
   BEFORE writing any C.
3. `notes/DOCUMENT_INDEX.md` — index to the reference corpus at
   `notes/reference/` (MIPS R3000 instruction manual, nocash PSXSPX
   hardware spec, official PSYQ SDK docs, PSX asm notes, MML notes).
   CONSULT IT whenever a question involves a MIPS instruction's exact
   semantics, PSX hardware (GPU/GTE/SPU/DMA/CD), or a PSYQ SDK function —
   don't guess from training data. Index-driven lookup only: pull the
   specific file or line range you need, never whole docs into context.

## Build
- Activate venv first: `source .venv/bin/activate` (rabbitizer errors = venv not active)
- Build: `make CPP=cpp`  (main exe + all 205 CDDATA/DAT overlay BINs byte-match)
- Verify main exe: `make CPP=cpp check_rock_neo_only`  (prints OK on byte-for-byte match)
- Verify all overlays: `make CPP=cpp check_overlays`  (prints `205/205 overlays OK`)
- Full check: `make CPP=cpp check`  (main exe sha1 + overlay cmp sweep + per-module sha1)
- Overlay expedition notes: `notes/OVERLAY_EXPEDITION_LESSONS.md` (config work on branch `overlay-expedition`)
- Diff a function: `./diff.py <func>`  (plain mode: built exe vs original via mapfile; do NOT use `-o`/`-e`, no expected/ dir exists)
- Force rebuild: `rm -rf build`  (NEVER `make clean` — it deletes asm/ and assets/)

## Build gotchas (learned the hard way)
- `.c.o` objects are make *intermediate files*: deleting them does NOT force a
  rebuild. After editing pipeline tools (tools/patchasm.py, tools/maspx/…), run:
  `touch src/rock_neo/*.c && rm -f build/rock_neo.elf` then `make CPP=cpp`.
- tools/patchasm.py contains a function-reorder pass: cc1-27 at -O1+ defers all
  compiled C bodies past the top-level INCLUDE_ASM asm blocks; the pass moves
  them back to their in-place `.globl` markers. This is what lets real C sit
  mid-file between INCLUDE_ASM stubs. Don't remove it.
  - Limitation: `static` functions get no `.globl` marker and would stay at the
    end of the file. Avoid `static` (or keep such functions last in the file).
- tools/asm-differ (submodule) carries a LOCAL uncommitted patch for
  Python 3.14 (`ast.Num` → `ast.Constant` in eval_(), ~line 1012).
  `git submodule update --checkout` wipes it; symptom is diff.py failing with
  "Failed to parse --base-shift". See SETUP.md "Stage 1 fixes".

## Environment notes (2026 toolchain)
- Compiler is ./bin/cc1-27 (in-repo). Do NOT install mipsel-elf-gcc (fails on GCC 15, not needed).
- Preprocessor: system `cpp` via the `CPP=cpp` override (required on every make invocation).
- include/macro.inc has added no-op macros (nonmatching/enddlabel/alabel) for modern spimdisasm.

## Private information never goes into Git (owner's rule, 2026-12-27)
- No personal email, real name, chat or transcript, network detail, key or
  password in a file, a commit message or a commit's author. The repository is
  public. Commit with GitHub's no-reply address.
- No new handoffs, plans or session notes: they go in `.mml/`, which Git ignores.
- No game files and no dumps of the game's code or data.
- The hooks in `tools/git-hooks/` check this. Never pass `--no-verify`. If a
  check stops you, remove the value; do not reword around the check.
- Look at what a push would send before pushing.

## Workflow rules
- ALL commits go to the `dev` working branch. NEVER commit to or merge into
  `main` — only the user promotes confirmed work to main.
- One function at a time.
- Track mapped vs matched separately in progress.md. Mapping != matching.
- A function is DONE only when `make CPP=cpp check_rock_neo_only` prints OK
  (full-binary sha1) — not when its diff "looks right".
- Map functions in ascending address order when adding to the splat yaml.
- Update progress.md and activity.md when a function is matched.

## Session start (MANDATORY, before anything else)
`tools/check_docs.sh` runs automatically via the SessionStart hook — read its output.
It is CHEAP (~1s, no rebuild). If no output appeared, the hook is broken; say so.

## Audit tiers — ASK THE USER BEFORE RUNNING ANYTHING ABOVE "cursory"
Three different things get called "the audit". Name which one, state the cost, and let
the user pick. **Default to cursory.** Throughput is the goal; verification protects the
count claims, it is not the work.

| tier | command | cost | when |
|---|---|---|---|
| cursory | `tools/check_docs.sh` | ~1s | session start (automatic); before any doc commit |
| normal | `tools/audit_count.sh` | minutes (clean rebuild) | ONLY before claiming the count changed |
| deep | `tools/adversarial_audit.sh` or a multi-agent Workflow | very expensive | on request, or after a batch of matches |

2026-07-26: a simple question ("how hard are these three stubs?") triggered an unrequested
4-agent workflow — **419k tokens, 28 minutes** — of which ~110k changed no decision. Do not
do that. Reach for a Workflow only when (a) you would otherwise repeat a claim you cannot
cheaply verify, or (b) there is genuine fan-out across many files.

## The function map
`notes/FUNCTION_MAP.md` (generated by `tools/gen_map.py`, gated by `check_docs.sh`) is the
single inventory: every function in the game, exactly once, with a state
(MATCHED / STUB / UNSPLIT / STAGE). Query it instead of grepping:
`tools/gen_map.py --query UNSPLIT --max-insns 20 --leaf`.

## Build landmines (2026-07-26 — both cost a broken build)
- **splat offsets:** `rom_offset = vram - 0x8000F800`, not `- 0x80010000`. Use
  `tools/phase0_split.py`, which has the correct constant. Splat is now safe to re-run.
- **Phantom matches:** a `.c` can compile to a `.o` that `rock_neo.ld` never references —
  census counts it, the binary links the raw asm, and the full hash stays OK because the
  ORIGINAL bytes shipped. Guards are in `census.py` / `gen_map.py`. **A green hash does
  not prove your C is in the binary.**
- `tools/audit_count.sh` deletes the overlay BINs (clean rebuild). Run
  `make CPP=cpp chunks` before pushing or `check_overlays` fails.

## Counts are GENERATED, never typed
`notes/COUNTS.md` is produced by `tools/gen_counts.sh` and byte-diffed by `check_docs.sh`.
`progress.md` and `HANDOFF.md` carry a `<!-- BEGIN GENERATED COUNTS -->` block synced by
`tools/sync_docs.sh`. **Never hand-type a count into any doc** — every hand-written number
in this repo has rotted at least once, and a regex gate cannot catch a phrasing nobody
encoded. Other docs must delegate to `notes/COUNTS.md`; the gate fails them if they restate.

## Progress-counting integrity (MANDATORY — the 2026-07-19 session over-claimed +7 by violating these)
- **The ONLY authoritative matched count is `tools/audit_count.sh`** (clean
  `rm -rf build` + hash + raw cmp + `census.py --matched`, which reads the built
  `.c.o`). NEVER report or reason about the count from a `grep INCLUDE_ASM` — it
  is blind to `#ifdef` guards. game.c and sub_scrn.c `#define
  ACCEPT_REORDERING_BULLSHIT`, so their `#ifndef`-guarded `INCLUDE_ASM` stubs are
  actually compiling the `#else` body and may already match. See LESSONS
  "Counting matched functions — GOTCHA".
- **A "+1 matched" claim requires an authoritative count DELTA**, not "check
  prints OK". Record the baseline count at session start; a gain is
  `end_count − start_count` from `audit_count.sh`. "check OK after my edit" only
  proves the current binary matches — NOT that your change caused it (it may have
  already matched). Un-gating a define-active body is a NO-OP, not a match.
- **When asked to confirm/verify a claim, verify the CLAIM, not an easier
  proxy.** For a match claim, the falsifying question is "would it match WITHOUT
  my change / did it already match?" — check THAT, not just "does it match now?"
- Do not let pressure to show progress lower the verification bar. No number
  ships without `audit_count.sh` behind it.
- **Run `tools/check_docs.sh` at session start and before any commit claiming a count.**
  It is cheap (no rebuild) and fails if progress.md / HANDOFF.md / notes/COUNTS.md have
  drifted from the built objects. A 2026-07-25 audit found THREE stale count claims that
  neither the assistant nor the user had noticed for up to 20 days — including a "verified,
  not aspirational" HANDOFF section that was 5 counts stale, and notes/COUNTS.md (the
  designated reconciliation doc) reading 223/261 against a real 281/203.
- **NEVER retro-edit a dated historical entry.** The same audit found the HANDOFF block
  dated "2026-07-14" had been silently overwritten by four later sessions while keeping its
  original date, partially destroying the audit trail of the one confirmed inflation event
  (its "+3 genuine … both real stubs" against three names is the fingerprint). Append a new
  dated entry instead; correct an old one only by adding a visible CORRECTION line.
- **GENERALIZED (any claim, not just counts):** before asserting that ANYTHING
  works — a match, a script, a watcher/notifier, a tool, a build step — DEMONSTRATE
  it working (run it, trigger its condition, show the output). "I set it up / fixed
  it" is not "I verified it fires." The 2026-07-19 count-inflation and a silently
  broken permuter-watcher were the SAME root cause: asserting a claim instead of
  testing it. Test the claim, then state it.

## Delegation
- Route mechanical work (grep, stub creation, builds, diff runs) to the Haiku
  subagents in .claude/agents/ (function-mapper, build-runner).
- Keep matching-decomp reasoning (reading diffs, writing C) in the main
  strong-model thread.
- Subagents must return summaries and the few relevant lines, not full logs.

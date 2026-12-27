# Decomp Lessons — accumulated compiler & workflow knowledge

Running log of what's been *proven against the hash* (not theorized). Every
future session should read this before matching. Add to it whenever a diff
iteration teaches something; this file is how the project gets smarter.

> **Companion docs (read alongside this one):**
> - `notes/META_LESSONS.md` — how the project learned to MEASURE itself honestly
>   (the 484→1,119→~8,000 denominator saga + portable integrity lessons). Teach from it.
> - `notes/WORK_MAP.md` — measured whole-game scope: ~8,000 unique functions,
>   281 done (~3.5% whole game / 25% main exe / 58% C-slice — name which, always).
> - `notes/STRATEGY.md` — leverage-ordered plan to tackle the ~8,000.
> **Scope fact:** the game is ~8,000 unique functions across ROCK_NEO.EXE (1,119) +
> ~51 stage-program overlays (~7,010 unique, currently all un-decompiled asm but
> byte-identical in the build). See WORK_MAP §7 for the de-dup evidence.

## How knowledge persists between sessions
- `CLAUDE.md` — auto-loaded rules (build commands, gotchas, branch policy).
- This file — compiler idioms and matching tactics, growing per session
  (chronological, with concrete MML symbols/functions = the PROVENANCE).
- `notes/COMPILER_IDIOMS.md` — the PORTABLE distillation: the same idioms
  reorganized by compiler mechanism, game symbols stripped, meant to carry to
  ANY PSX PSY-Q gcc-2.7.2 decomp. When a new idiom here is a property of the
  COMPILER (not this game's data), distill it into that file too.
- `notes/DOCUMENT_INDEX.md` — index to the external reference corpus
  (MIPS R3000 manual, PSXSPX hardware spec, PSYQ SDK docs) at
  `notes/reference/`. Index-driven lookup only; never whole-file pulls.
- `include/rock_neo/*.h` — struct layouts are *executable knowledge*: once a
  field is typed (e.g. MOJI_TASK.script), every later function gets it free.
- `progress.md` / `activity.md` — counters and per-session narrative.
- Git history on `dev` — each commit message records what matched and why.

## Permuter score-0 is NOT a guaranteed byte match (2026-07-14)

**SECOND failure mode (2026-07-25): a scratch zero may not TRANSFER in-tree.**
func_8001F828's permuter reached a genuine score 0 in its workdir, and the winning source
transcribed faithfully into scene.c still produced the SAME 5-row diff in-tree (census
said 282, but raw `cmp` DIFFERED — the hash caught it).
Cause: the permuter workdir's `base.c` is a SIMPLIFIED environment. For F828 it declared
`typedef struct { s8 _a[0x52]; s8 x52; } GAME_WORK;` (0x53 bytes) and only *declared*
`Sce_flag_test`, whereas in scene.c the struct is the full GAME_WORK and Sce_flag_test is
**defined in the same TU**. Those differences change register allocation / delay-slot
filling, so the mutation that wins in scratch is not the mutation that wins in-tree.
**Rule: a permuter workdir must replicate the tree environment as closely as practical**
(real struct definitions, same same-TU callees) or its zeros are only scratch-valid.
When a zero fails to transfer, do NOT hand-tune the transcription — fix the workdir
prelude and re-run. (E4C4/62C6C/57924 DID transfer; they had little or no struct/callee
context, which is why this went unnoticed until F828.)


The decomp-permuter's scorer **normalizes jump/branch targets**, so a candidate with
the WRONG control flow (a `j`/branch to the wrong label) can score **0** while being
byte-different. Real example: func_8001AE6C — permuter reported score 0 for a version
that moved `ret=0` to the wrong arm (`j .L1aee8` instead of `.L1aee4`); it was a FALSE
match (raw `cmp` differed at the `j` target). func_8001E4C4's score-0, by contrast, was
a TRUE match. **Rule: a permuter score-0 is a CANDIDATE, not a match.** Always land it
and gate on `tools/audit_count.sh` (full hash + raw `cmp` byte-identical); REVERT the
false ones. Never commit a permuter result on the score alone. (Same family as the
count-integrity gotcha below: verify the claim, not a proxy.)

## Counting matched functions — GOTCHA (2026-07-19)

**`#define ACCEPT_REORDERING_BULLSHIT` at the top of game.c AND sub_scrn.c**
(since commit df5bec5) makes every `#ifndef ACCEPT_REORDERING_BULLSHIT` guard in
those files take the `#else` **body** branch. So a function that LOOKS stubbed
(`INCLUDE_ASM(...)` visible under `#ifndef`) is actually compiling its C body and
may already be matching. Consequences:
- A naive `grep INCLUDE_ASM` stub census **overcounts stubs** (it can't see the
  define) and makes "un-gating" such a body look like a new match when it's a
  NO-OP. This cost a false +7 COMMITTED count (peak 280 committed, real 273; +10 counting the
never-committed in-session 283). Audit 2026-07-25 found 5 of those 7 phantoms were
banked EARLIER, on 2026-07-12 by 8d2f84f and 4c4c9b8 (both pure un-gates in sub_scrn.c,
which defines the macro) — so the true count entering 07-19 was 271 while docs said 276.
- **The ONLY authoritative matched count is `tools/audit_count.sh`** (which runs
  census AND gates on the full hash + raw cmp; census alone is NOT sufficient —
  it accepted the func_8001F828 false transfer). `tools/census.py --matched` (it
  reads the built `.c.o` intermediates) run AFTER `rm -rf build && make`.
  Corroborate with `make check_rock_neo_only` (OK) + `cmp disks/us/ROCK_NEO.EXE
  build/rock_neo.exe`. Never claim a count from a source grep.
- To find genuinely-stubbed functions, a stub must be BOTH `INCLUDE_ASM` AND not
  shadowed by an active `#else` body (i.e. not under a satisfied `#ifndef`).

## cc1-27 (GCC 2.7.2) codegen facts — verified byte-for-byte

### External techniques from another PSY-Q gcc-2.x decomp (2026-07-25, UNVERIFIED HERE)
Source: NFSHS-PSX-decomp (Caesar0007), commit 545c844 — same toolchain generation.
These are THEIR verified idioms, not yet confirmed against our hash. Test before trusting.

1. **addu operand order via explicit shift-in-expression.** Writing
   `*(int *)((base + (patch_idx << 2)) + 0x14)` (shift inline, base first) makes the
   base `addu` operand 1 — oracle `addu v0,s1,v0`. Contrast `base + patch_idx * 4 + 0x14`,
   which reassociates. Relevant to our Sce_flag_off addressing-order residual.
2. **A returned pointer variable materialises as a reg-to-reg COPY.** `return out;` on a
   pointer param emits `addu v0,s3,zero` at the epilogue ("void->non-void discriminator:
   a dead-base copy to $v0 = the return value"). This is the ONLY documented way we have
   seen to get a deliberate `addu rX,rY,zero` from C — possibly relevant to the
   live-range-split copy genus (53B40 render, func_80042154), though there the copy is
   mid-function, not an epilogue return.
3. **Do NOT let gcc tail-merge duplicate epilogues.** Their oracle keeps TWO separate
   `return 1` blocks; writing one shared return collapses them. (We independently found
   the inverse — a shared goto label PREVENTS a setcc collapse — so both directions are
   levers depending on the target.)
4. **Assignment placed before a branch lands in that branch's delay slot** — "stored in
   the beqz delay slot (even if 0)". We confirmed this works (func_8001F828) BUT it can
   extend the value's live range across a call in the other arm, forcing a callee-saved
   reg + save/restore. Tension is real; see HARVEST_NEARMATCHES func_8001F828.
5. **Loop increment placed last in the body lands in the loop-back branch delay slot.**
6. **Cache a loop-invariant count in a local and reuse it** rather than re-reading.
7. **Tentative definition (no initialiser) puts a symbol in .sdata** so maspsx -G expands
   it to gp-relative — matches our own gprel/.comm finding (LESSONS section 2).


**COMPILER BUG: cc1-27 SEGFAULTS on `break` inside a `do {} while` nested in an `if`**
(2026-07-25, hit while drafting Sce_flag_off). The build fails with
`make: *** [...] Error 139` (SIGSEGV) and NO error message — it looks like a build-system
problem, not a source problem, so it is easy to misdiagnose. Reproducer shape:
```c
if (cond) {
    do { if (*p == t) { *p = 0; break; } p++; } while (p < e);   /* <-- crashes cc1 */
    do { ... same ... } while (p < e);
}
```
**Workaround:** rewrite the loops with explicit labels and `goto` instead of `break`.
That compiles cleanly and produces the same semantics. (Verified: struct-vs-array
declaration of the walked object was NOT the trigger; removing `break` was.)
If you see `Error 139` from a `.c.o` rule with no diagnostic, suspect this first.


**Stack slots follow DECLARATION ORDER** (2026-07-25, func_80053B40). gcc-2.7 assigns
local stack slots in the order locals are declared. A `volatile` local declared before
an aggregate will claim the lower slot and push the aggregate up. Symptom: your struct
local sits at the wrong `N($sp)` and every store to it mismatches. Fix: reorder the
declarations. (Worth 5 rows on 53B40 — moving `RECT rect;` above a volatile.)

**Constants can never be spilled — they are REMATERIALIZED** (2026-07-25). gcc-2.7
attaches `REG_EQUIV` to constant-valued pseudos; under pressure reload re-emits the
`lui/ori` rather than spilling to stack. Consequence: "hoist a constant into a local to
raise register pressure" is a DEAD LEVER — it only trades instructions, it can never
produce stack spills. If you need genuine spills, you need live NON-constant (loaded or
computed) values.

**When does a register-to-register copy survive?** (2026-07-25, the rule that governs
live-range splits). There is no `regmove.c` in 2.7 — copies are eliminated by
`local-alloc.c:combine_regs` (line 1722). It ties the two pseudos (deleting the copy)
iff the SOURCE pseudo is DEAD at the copy insn; `block_alloc` scans FORWARD
(local-alloc.c:1090) so the "destination already has a quantity" escape never applies to
a first assignment. **And `cse` runs earlier and folds any plain `b = a` copy**, which
makes `a` dead — so a plain copy written in C is always deleted. Therefore a surviving
`addu $dst,$src,$zero` in a target usually indicates a RELOAD live-range split (a
compiler-internal artifact under register pressure), not something written in the source.
Look for corroborating evidence: reserved-but-never-touched stack slots in the target's
frame mean reload spilled pseudos whose accesses inheritance later removed.

**Held-pointer vs constant-folded absolute address** (func_8001D394, cd.c,
2026-07-14). Writing `CdMix(D_800AD140 + 0x14)` makes cc1 constant-fold the
symbol+offset into a single absolute address and emit `lui/addiu %hi/%lo(SYM+0x14)`
(here it even re-resolved to the neighbor symbol `&D_800AD154`). To instead make
cc1 HOLD the base symbol in a register and add the offset at runtime
(`addu a0, v1, 0x14` reusing a base loaded early and kept live across a branch),
assign the symbol to a local pointer first and offset THAT:
`u8 *p = D_800AD140; ... CdMix(p + 0x14);`. The local becomes a pseudo that reload
keeps in a register. **This is the lever for the parked BB4C addressing-crux**
(draft emits absolute `sh $v1, D_800...`; reference reuses a held `$s1`=r pointer)
— try a held local pointer for `r` there. Contrast: a bare `SYM + off` used once
gets folded to absolute.


1. **Function emission order**: at -O1+ all compiled C bodies are deferred to
   the end of the TU, after every top-level `__asm__` block. Fixed by the
   reorder pass in `tools/patchasm.py` (moves bodies to their in-place
   `.globl` markers). `static` functions have no marker — avoid `static`.

2. **Global addressing (-G8) — the real mechanism (rewritten 2026-07-04;
   the earlier version of this rule had never actually been exercised)**:
   - cc1 does NOT choose the addressing mode. It emits a bare memory operand
     (`sb $2,foo`) for every global, plus `.extern foo, SIZE` for small
     scalar externs, and delegates the sdata decision to the assembler.
   - Our GAS runs -G0, so by default every bare ref becomes lui/$at
     (2 instructions, address recomputed per access) — never $gp.
   - `tools/gprel.py` (between maspsx and patchasm) closes the gap: a small
     `.extern` symbol that is gp-accessed anywhere in the extracted original
     asm (census of `%gp_rel(` in asm/rock_neo/**/*.s) gets its bare refs
     rewritten to explicit `%gp_rel(sym)($gp)`, and load-delay nops that
     maspsx deleted (it assumed a multi-insn $at expansion) are restored.
     It also drops those `.extern` directives — GAS would otherwise emit a
     COMMON symbol that the linker allocates at a bogus address, silently
     shifting the whole data segment.
   - Declaration style is still the per-TU control:
     `extern u8 foo;` → gp candidate; `extern u8 foo[];` (+ `foo[0]` at use
     sites) → forced lui/$at. A pointer global accessed via lui:
     `extern T *foo[];` and use `foo[0]`.
   - The original binary mixes addressing PER TU for the same symbol:
     D_80098910 is gp-accessed in still-unsplit asm but lui-accessed by
     original game.c — hence game.c declares it as an unsized array. When a
     diff shows gp-vs-lui disagreement, flip the declaration in that TU, not
     the tool.
   - Symptom table: whole-binary pointer shifts after adding an extern ⇒
     COMMON leak (declaration made a small extern the pass didn't approve);
     `relocation truncated R_MIPS_GPREL16` ⇒ gp-rewrote a symbol out of gp
     range (declare it as array).

3. **Swap/temp-variable ordering drives register allocation.** For a byte swap,
   `t = x[a]; x[a] = x[b]; x[b] = t;` matched; the equivalent
   "load both into temps, then store both" form produced mirrored registers
   (addu operand order + which sum lands in a0). Write the *idiomatic* form
   first; only get creative when the diff says so.

4. **Statement order ≈ evaluation order, but the scheduler interleaves.**
   `m->x10 += 0xC; m->script += 1;` emitted lhu/lw/addiu/addiu/sh/sw —
   both statements' loads hoisted together. Don't fight interleaving; match
   the *statement* order to the first-use order in the asm.

5. **Aliasing blocks CSE**: `m->x3E = m->script[1]; m->script += 2;` loads
   `m->script` twice (sb through the struct may alias the pointer field), so
   two back-to-back `lw`s of the same field in asm ≠ a weird source construct.

6. **Return-value-in-delay-slot** (`jr ra` / `addiu v0,zero,N`) is just
   `return N;`. `addu v0,zero,zero` in the slot is `return 0;`.

7. **`li` vs `addiu`**: patchasm already rewrites `li reg,<0xFFFF` to addiu
   (assembler would emit ori otherwise). Existing behavior; keep it.

## Known struct facts
- **MOJI_TASK** (moji.c, arg to the func_8005xxxx family): 0x10 u16, 0x14
  `u8* script` (a script/text stream — most tiny moji funcs advance it),
  0x3E s8, 0x6C s32, 0x72 s8, 0x78 s8. The +N accessor families are script
  opcode handlers, which sizes their operands.
- **GAME_WORK.x53** at 0x53 (u8 counter, func_8001D974 increments it).
- **PL_WORK.rb_parts_sort_data** at 0x454, u8[0x20].
- Cd sentinel: `unknown_Cd_strucptr != &D_800A3A40` = "read not done" (Cd_read_sync2).

## Workflow tactics that worked
- Harvest sibling families together (12 moji accessors in one verified batch).
- One rebuild+hash validates an entire batch AND any refactor of prior
  matches simultaneously — refactoring to structs is cheap, do it early.
- When a function mismatches, the binary diff (`build/rock_neo.diff`)
  isolates WHICH function; then reason about the shape difference (register
  mirroring → reorder temps; extra/missing nop → aliasing or scheduling).

## Verification ritual (anti-hallucination)
- A batch is DONE only when `make CPP=cpp check_rock_neo_only` prints OK.
- Ground truth: `cmp disks/us/ROCK_NEO.EXE build/rock_neo.exe` — direct
  byte comparison, no hashing, no trust required.
- Liveness audit (prove the C is really in the binary): deliberately break a
  matched function (`+1` → `+2`), rebuild — check MUST fail; revert — OK.
  If breaking the C didn't break the build, the C wasn't being compiled in.

## Session 2026-07-04 (evening) additions
- **Global-load vs pointer-store aliasing (func_80057124)**: cc1 will not
  hoist a load of a lui-addressed global above a store through a pointer
  (may-alias). If the target asm loads the global BEFORE the pointer store,
  the source must too: read the global into a local temp first
  (`s32 z = Game_work.zennyCount; m->script2 += 1; m->x40 = z;`).
- **`*p |= x` on a computed address**: writing the deref inline
  (`*(u16*)(C + (i<<7)) |= x`) recomputes the address for the store
  (lui/addiu %lo form). Computing the pointer into a local first
  (`u16 *p = (u16*)(C + (i<<7)); *p |= x;`) materializes the constant once
  via lui/ori and reuses one address register for lhu+sh (func_80012FA4/FC8).
- **diff.py misalignment red herring**: when an upstream function in the same
  file is the wrong size, diff.py's TARGET column for functions after it
  appears to show missing/extra instructions at the top. Check the original
  .s file before "fixing" a function that may already match (func_80058C08).
- **Counting matched functions**: `objdump -t build/src/rock_neo/X.c.o | grep
  -c "F .text"` minus active INCLUDE_ASM stubs (count `.include nonmatchings`
  in preprocessed source). This caught 7 upstream game.c functions that were
  compiled+matching but never counted.

## Session 2026-07-04 (night) additions — proven against the hash
- **Pointer-global declaration depends on USE COUNT in the TU**: the
  `extern T *foo[]; foo[0]` convention only matches functions that touch the
  pointer once (Cd_read_sync2). When a function reads AND writes it
  (read ptr, advance, store back), the array form makes cc1 CSE the array
  base into a register (lui/addiu + lw 0(reg)) — mismatch. Declare a plain
  scalar pointer (`extern CD_CMD *unknown_Cd_strucptr;`) to get bare
  lw/sw per access (GAS lui/$at form, matching the original). The gp census
  keeps scalar decls safe now; COMMON leaks are gone (gprel.py drops every
  small .extern, not just census-approved ones).
- **`volatile` for callback counters**: original vsync_cb stores the
  incremented counter then RELOADS it for the return value. A plain extern
  lets cc1 reuse the register (one lw short). `extern volatile s32 ...`
  reproduces the reload. If a diff shows a "redundant" load after a store
  of the same global, think volatile, not weird source.
- **Ternary vs if/else register choice**: `x = cond ? a : b;` put the temp
  in $a0; separate `if/else` with direct stores cross-jumped into the same
  single-store shape but with $v0 (func_8001997C). If the value register is
  mirrored on an if/else-shaped diff, flip between ternary and if/else.
- **Local init order drives register assignment** (func_8001DEE4): `i` then
  `p` initialized in that order gave i=$v1, p=$v0 matching the original;
  the reverse order mirrored them. Cheap knob before deeper surgery.
- **Statement order vs emission order — sched1/RA/sched2** (func_8005459C):
  cc1 schedules on pseudos, allocates, then schedules again. The matching
  source order (x10=x8; x12+=0xC; x3E=x70; script+=1) emits loads
  x8,x70,script first and pushes x12's store into the delay slot — nothing
  like the statement order. When 2-3 reorderings fail, brute-force ALL
  orderings in a scratch TU through the real pipeline (cpp|cc1|maspsx) and
  compare instruction streams — 4 variants per compile, seconds each,
  exact-match test without touching the tree.
- **MOJI_TASK is a script VM task**: 0x18 = `u8* stack[8]` call stack,
  0xBE = u16 stack pointer (func_80054AB4 is the "return" opcode:
  `m->script = m->stack[--m->xBE];` — the pre-decrement form is REQUIRED;
  two statements would reload xBE through the aliasing store and add an lhu).
- **CD_CMD queue**: unknown_Cd_strucptr points into a 0x10-stride command
  queue; writers fill {cmd, arg0, arg1} and advance the pointer (cmds seen:
  1, 4, 6). Cd_read_sync2's sentinel compare is the queue-drained check.

## Session 2026-07-04 (late night) additions — proven against the hash
- **Empty stack frame = dead local array**: Sce_flag_test allocates/frees an
  8-byte frame it never touches. Reproduced with an unused `u8 buf[8];`
  local — cc1 keeps frame space for local arrays even at -O2 when all real
  computation lives in registers. If a leaf function has `addiu sp,-N` with
  no stores to the frame, add a dead N-byte local array.
- **Param reassignment for in-place shifts**: `srl a0,a0,3` (result back in
  the argument register) comes from literally reassigning the parameter
  (`flagno = (u32)flagno >> 3;`), not from a fresh local.
- **Split computation across a load**: li 0x80 ... lbu ... srav (mask
  computation straddling the array load) = mask computed into a LOCAL in a
  separate statement; the scheduler then hoists the load between li and
  srav. Inline `(0x80 >> (x & 7))` keeps li+sra adjacent — one insn off.
- **Branch sense from the asm**: bgez that jumps TO the store/return-1 block
  = `if (x >= 0) { ...; return 1; } return 0;`. bltz jumping to return-0 is
  NOT equivalent codegen even though it's equivalent C.
- **`m->field += 1` as a call argument** (`f(a, b, m->script += 1)`) passes
  the incremented value straight from the RMW register — no reload. Args
  evaluate right-to-left, so the RMW's load comes first.
- **Struct fields confirmed**: MOJI_TASK stack2[8] @0x4C + u16 xC0 sp
  (script2 mirror of the script call stack); PL_WORK x9 (state id),
  u16 xA (sub-state), key masks x11C/x11E vs x138/x13E, x449; SCENE_WORK
  created (0x800C4C48, size 0xA8): x8/x9 bytes, x10/x18/x1C words, xA4 ptr.

## Session 2026-07-05 (overnight) additions — proven against the hash
- **`.comm` (tentative definition) blocks the gp rewrite — fixed in gprel.py**:
  `u8 Moji_flag[8];` in moji.c emits `.comm Moji_flag,8`. That COMMON is
  INTENTIONAL — splat carves such symbols out of the extracted data
  (89260.scommon.s starts at 0x80098A60, right after Moji_flag's 8 bytes at
  0x80098A58) and the linker's COMMON allocation lands it exactly there. But
  gprel.py only census-checked `.extern` symbols, so bare refs to Moji_flag
  in the defining TU stayed lui/$at (+1 insn per access). gprel.py now also
  treats small `.comm` symbols as census candidates (keeps the directive,
  rewrites the refs). Do NOT replace such a definition with an extern:
  nothing else defines the symbol and the link fails.
- **A 4-byte whole-data shift is not always a COMMON leak**: a C function
  that compiles one instruction short shrinks .text by 4 and shifts every
  data address after it — same symptom table entry, different cause. Check
  the function's own diff (instruction count) before hunting extern decls.
- **Compute-into-locals at the load site to keep values live across stores**
  (func_80054BB4/55CC4): `u8 c = m->x72 + 1; u32 f = m->flags | K;
  u8 *s = m->script2 + 3;` then plain stores afterwards reproduced
  "all three loads up front, stores late, adds between" (three temps live
  simultaneously, const in $a2). Writing `m->x72 = c + 1` at the store site
  instead lets cc1 collapse each temp back into a sequential RMW — different
  schedule, mismatched.
- **Alias-forcing read via adjacent symbol** (func_8001DD88): the original
  does sb D_80098199 THEN lh D_80098198 (the u8 pair read back as s16).
  `*(s16*)&D_80098198` let cc1 hoist the lh above the sb (different symbols
  = no alias). Writing the read as `*(s16*)(&D_80098199 - 1)` — the same
  address, but through the symbol just stored — forces the order and
  assembles to identical bytes (gas folds the -1 into the gp offset).
  volatile did NOT fix this (cc1 2.7 still reordered).
- **Ternary CHAIN puts the value in $v0** (func_8001FB54/FB8C):
  `x = a<0 ? K1 : a<6 ? K2 : ...` produced the compact
  bltz/slt/bnez-with-li-in-delay shape with the value in $v0. The if/else
  ladder version put the value in $a0 with extra j's. (Complements the
  night-session single-ternary lesson where the ternary got $a0 — chains
  behave differently from single ternaries.)
- **Reuse the call-result variable** (func_80019AA4): `v = f(x); if (v)
  v = 0x2D; else v = 0xFFFF;` keeps everything in $v0 and puts the taken
  branch's assignment in the delay slot. A separate result variable
  allocated $v1/$a0 and flipped the branch sense.
- **Parenthesization steers add order** (func_8005753C): `p + (p[1] + 2)`
  adds the constant to the byte BEFORE adding the pointer; `p + p[1] + 2`
  is the mirror. Bytes differ; match the original's addu order.
- **`m->x40 = g; f(0, m->x40, ...)`** (func_80057144): passing the field
  (not the local/global) as the argument reproduces the reload-after-store
  (aliasing forbids forwarding), matching lw x40 right after sw x40.

## Session 2026-07-05 (Opus) additions — proven against the hash
- **A called function's declared RETURN TYPE steers the caller's register
  allocation** (func_80057B70): `func_80043294(...)` is called for effect
  only, then `m->script2 += 1; return 1;`. Declared `void`, cc1 put script2
  in $v0 and needed a load-delay nop before the increment (one insn too
  long). Declared `s32` (its real type), $v0 stays reserved from the call
  return, so script2 lands in $v1 and the `return 1` (`li $v0,1`) fills the
  load-delay slot — exact match. When a leaf has a spurious nop after a
  post-call reload, check whether the callee should be typed non-void.
- **STALE-OBJECT FAKE MATCH — the failure mode the mutation test exists for**
  (func_800605DC): `.c.o` are make *intermediate* files. Converting a
  function from INCLUDE_ASM to C without `touch src/rock_neo/*.c && rm -f
  build/rock_neo.elf` leaves the OLD stub object linked; the hash then passes
  on the STUB, not your C. func_800605DC's C didn't even COMPILE (a `void` vs
  header `unknown_t` type conflict) yet last session's hash was green. ALWAYS
  clean-rebuild before claiming a match, and prefer the liveness mutation
  test (break the C → hash MUST fail). If breaking the C doesn't break the
  build, the C isn't in the binary. The objdump function count can't catch
  this (stale .o still exports the symbol + the stub source line is gone).
- **One symbol, two per-TU views**: Code800133D8_work is `CODE_800133D8_WORK`
  (s16 x0) in game.c (writes `.x0 = 1` as sh) but zeroed as three words in
  func_800133D8. Declaring `extern s32 Code800133D8_work[3];` locally in
  Code800133D8.c gives the three independent `sw $0,sym / sym+4 / sym+8`
  (constant-index global array → separate %hi/%lo per element, no base-reg
  CSE). Don't widen the shared struct to force word stores — it breaks the
  other TU's halfword access. Give each TU the view its codegen needs.
- **Script2 call-stack push mirrors script1** (func_800576C4): the stack2
  (0x4C) / xC0 (sp) / script2 (0x6C) trio behaves exactly like the
  stack/xBE/script trio (func_80057708): `m->stack2[m->xC0++] = m->script2 +
  1; m->script2 = D_8008CBA4[D_80098830]; return 1;`.

## Session 2026-07-05 (Fable, second) additions — proven against the hash
- **Symbol-indexed loads need a SEPARATE offset variable** (func_8001A1FC /
  func_8001A238): `for (i = 0; i < 5; i++, off += 8) if (tbl[off] == key)`
  emits the original's per-iteration `lui $at / addu $at,off / lbu
  %lo(sym)($at)` form (cc1 keeps the symbol+index operand). Deriving the
  offset from the counter (`tbl[i * 8]`) makes cc1 strength-reduce to a
  marching pointer (`la` once + `addu p,8`) — different bytes. Two induction
  variables in the source = symbol-indexed; one = pointer-march.
- **`((u8*)Game_work)[k] == key` gives a clean lbu with NO andi** when `key`
  is declared `s32`. Declaring the param `u8` makes cc1 re-mask it
  (`andi $4,$4,0xff`) even though callers already pass a byte. When the asm
  compares a param raw, the param is int-typed in the source.
- **Casting an s8-array symbol through (u8*) selects lbu** without disturbing
  the same TU's lb accesses of other elements (sound.c reads Game_work[0x53]
  as s8/lb but the 0x1BA table as u8/lbu). No second extern needed.
- **OPEN PROBLEM (CLOSED 2026-07-06: a `switch` on the byte field keeps the
  beq un-inverted — see the switch entry at the end of this file)
  — equality leg in a ternary chain (func_8001FCA4)**: cc1
  tree-folds `(v == 5) ? A : B` and `(v != 5) ? B : A` to the same RTL, and
  jump-opt then inverts the branch (bne→end with B in the delay slot). The
  original has the UN-inverted form (beq→end with A in the delay, then
  j→end with B in the delay). Chain-style ternaries produce legs 1–2
  correctly (value in $v0, bnez/delay); statement-style if/else produces the
  equality leg correctly but breaks legs 1–2 (beq+j shape, value in $a0).
  ~12 forms tried, none combine both. Re-stubbed. If another ==-inside-chain
  function matches later, back-port the trick here.

## Session 2026-07-05 (Fable, MojiTaskExec) additions — proven against the hash
- **Callee-saved register MIRRORING can be an allocno-priority TIE — and the
  tie-break is diagnosable, not guessable (MojiTaskExec).** cc1's global
  allocator (gcc 2.7.2 global.c) orders pseudos by
  `floor_log2(n_refs) * n_refs / live_length` (×10000, integer-truncated);
  ties break toward the LOWER pseudo number (params first). MojiTaskExec's
  `no` param (6 refs / 88) and the CSE'd 0x40000 mask constant (3 refs / 22)
  tie EXACTLY (12·22 = 3·88), so `no` stole $s2 from the mask. Diagnose with
  `cc1 ... -dl` and read `Register N used X times across Y insns` in the
  .lreg dump (pipe the same cpp output the build uses). The fix that matched:
  declare the byte-sized param as `u8` — its QImode entry copy adds one insn
  to the param's live length (88→89), dropping its priority below the
  constant's. Statement splits do NOT work for this (cse folds them before
  flow counts); the perturbing insn must survive cse.
- **`-dl`/`-dg` dumps are usable on cc1-27** and turn register-mirroring
  from trial-and-error into arithmetic: .greg shows allocation order +
  dispositions, .lreg shows per-pseudo refs/live-length and the full RTL.
  Worth reaching for whenever two callee-saved regs are swapped and the
  usual knobs (decl order, locals, ternary/if flips) don't move them.
- **A u8 param that the asm masks with andi at USE sites (not at entry) is
  legal**: `u8 op` arriving in $a2 stays raw; each body use re-masks
  (two andi's here — cc1 did NOT CSE them across the sb to x3E). This
  coexists with the earlier "raw compare ⇒ int param" rule: masked-at-use
  compares ⇒ u8 param.
- **Aliased-pointer table read before a store to the base struct**
  (`s = script_base + *(u16*)(script_base + op*2); m->x44 = script_base;`):
  compute the loaded value into a local BEFORE storing through m — cc1 won't
  hoist the lhu above `m->x44 = ...` itself (may-alias), and the scheduler
  then fills the lhu load-delay slot with the x44 store, matching the original.
- **`f = *(u32*)Moji_flag | K1; ...stores...; *(u32*)Moji_flag = f | (K2 >> no);`**
  reproduces "load+first-or early, shift+second-or late": splitting the OR
  chain across statements pins which constant merges before the stores.
  Writing it as one expression let cc1 reassociate (shift|K1 first) — mismatch.
- **Chained store `m->script2 = m->x48 = s;`** stores x48 then script2 from
  the same register with no reload (separate statements would reload via
  the aliasing rule). Slot-4 fields written as `Moji_work[4].flags` etc.
  reloc to the same bytes as the original's separate D_800BB9C8/D_800BBA8A
  symbols (constant-index into the extern array).
- **ASPSX $at-expansion operand order is PER-SYMBOL, not uniform**
  (func_80012F24): bare-symbol+reg accesses to main.c's D_801F81xx family
  expand `addu $at,REG,$at` (base-reg-first) in the original binary, while
  every other symbol (sound's Game_work+0x1BA, jtbl loads) expands
  `addu $at,$at,REG`. GAS and stock maspsx only produce the latter.
  tools/maspx now has ASPSX_REGFIRST_SYM_PREFIXES ("D_801F8") gating the
  reg-first order for loads AND stores (stores were previously left to GAS
  entirely). If a future function mismatches ONLY in an addu-$at operand
  order, add its symbol prefix to that table — don't hunt C shapes; the
  source form cannot control this (it's an assembler macro).
- **`sh $0,SYM($reg)` / `lw $x,SYM($reg)` (symbol-indexed with variable
  offset) comes from ARRAY INDEXING with a scaled index** (`D_801F8100[n <<
  6]`, `D_801F8108[n << 5]` — cc1 CSEs both scaled offsets into one n<<7
  register). Casting arithmetic (`*(u16*)((u8*)sym + off)`) makes cc1
  compute the address into a real register instead — different bytes.
- **Raw-constant pointers (0x801F8300) use lui/ori, symbols use lui/%hi**:
  `u16 **q = (u16 **)0x801F8300;` reproduces the lui/ori pair; an extern
  symbol declaration would assemble to %hi/%lo with a negative low offset
  (different bytes) when the low half >= 0x8000.
- **Same symbol-indexed slot read TWICE → cc1 CSEs the address (wrong
  bytes); alias the second read through a NEIGHBOR symbol** (func_80012FEC):
  two `D_801F811C[n << 5]` reads made cc1 materialize sym+(n<<7) into a
  register (lui/addiu/addu + two 0(reg) loads). The original keeps both in
  $at symbol-indexed form. Fix: write the second as
  `((u8 **)D_801F8114)[(n << 5) + 2]` — a different symbol+addend is
  different RTL, so no CSE, and %hi/%lo(D_801F8114+8) relocates to the
  same bytes as %lo(D_801F811C). volatile does NOT fix this (address CSE,
  not load CSE).
- **Queue-writer tail order needs an IN-PLACE increment** (Sound_call2):
  with trailing `q->x8 = args[1];` then pointer advance, `D_80098938 = q + 1`
  lets cc1's scheduler hoist the global store above the field store (global
  mem vs q-based mem look independent). `q++; D_80098938 = q;` makes the
  increment clobber q's own register — anti-dependence pins the order.
  Sound_call (no trailing arg loads) matches either way; prefer q++ form.
- **cc1 jump-canonicalization family (func_8001FCA4/FC50/FDE4, all scene
  0x8001FCxx-FDxx)**: when several ternary/if legs assign the same constant,
  cc1-27 cross-jumps them into one li block and/or inverts a beq→store-with-
  value-in-delay into bne→return. No source shape found (ladder, chain,
  goto, arm swaps all canonicalize identically). UPDATE 2026-07-06: a
  `switch` on the value defeats this — FCA4 matched; try switch on FC50/
  FDE4 next (see the switch entry at the end of this file).
- **Negative constant through a narrow ANSI prototype truncates at the CALL
  SITE** (sub_scrn's MojiTaskExec(..., -1)): `u8 op` in the prototype makes
  cc1 emit li a2,0xFF; the original has li a2,-1. Fix: declare the function
  K&R-style (`s32 MojiTaskExec();`) so callers pass default-promoted ints
  raw, while the DEFINITION keeps its ANSI narrow param (whose callee-side
  entry copy can be register-allocation-load-bearing). Mixed K&R decl +
  ANSI def is how the original code behaves.
- **Check for pre-existing gated drafts before writing C**: sub_scrn.c
  carried 10 draft bodies behind `#ifndef ACCEPT_REORDERING_BULLSHIT` from
  before tools/patchasm.py's reorder pass existed; 9 of 10 byte-matched
  once enabled. game.c defines the macro (its drafts were always live).
- **gp-vs-lui disagreement can be PER-FUNCTION, not just per-TU**
  (func_800600CC): sub_scrn.c's matched Sub_screen_rb_parts_set reads
  Moji_flag via $gp, but func_800600CC in the SAME TU needs the 2-insn lui
  form. Only different source expressions explain both: use a raw-address
  deref (*(u32 *)0x80098A58) for the lui-form site — GAS expands the bare
  constant to the identical lui/lw bytes, and gprel.py ignores it.
- **maspsx: bare-constant-address loads need the same delay-nop rules as
  bare-symbol loads**: cc1 emits `lw $2,-2146858192` for constant derefs;
  stock maspsx only nop-checked the symbol form, so the hazard nop before a
  dependent consumer was dropped (function assembled 1 insn short).
  tools/maspx now routes r_source-is-None loads (symbol OR constant) through
  the same branch.
- **A make error can hide behind a passing hash**: if a TU fails to COMPILE,
  make leaves the previous .o and the link/hash can still pass on stale
  bytes (this is how the moji.c K&R-vs-ANSI prototype conflict went
  unnoticed for two batches). Grep the make output for errors (or check
  make's exit status) BEFORE trusting check_rock_neo_only.
- **K&R declaration requires K&R definition when params have default
  promotions**: `s32 f();` + ANSI `s32 f(..., u8 op) {}` is a compile error
  in cc1 (C89 rule). Convert the DEFINITION to old-style
  (`s32 f(no, base, op) s32 no; u8 *base; u8 op; {}`) — cc1 generates
  byte-identical .text to the ANSI definition (entry copy preserved).

## Session 2026-07-05 (Fable, day/batch 10+) additions — proven against the hash
- **setcc (sltu) tail vs branch+li: share the return-0 by goto** (func_8001DE84):
  a function ending `if (x & 8) return 1; return 0;` gets its tail collapsed
  to `sltu $v0,$0,$v0` when the diamond is clean. The original's
  bnez-with-li-1-in-delay + fallthrough-0 shape came from an EARLIER leg
  jumping to the same return-0 (`goto zero;` ... `zero: return 0;`) — the
  extra inbound edge to the 0-store blocks jump.c's store-flag conversion.
  Separate `return 0;` statements do NOT work even though they're equivalent C.
- **Store-order + fn-table-load pinning: three addressing forms behave
  differently** (func_800629F0). Original: sh field1, sh field2, lw
  fntbl[i], la $a0,&struct.
  - RAW-ADDRESS stores (`*(u16 *)0x800C4C14 = a`): right bytes, but the
    scheduler hoists the symbol-indexed lw above them (constant vs symbol
    MEM disambiguates) and sinks one sh to the jalr slot. Mismatch.
  - SAME-SYMBOL field stores (`Debug_work.x4 = a`): order pinned (symbol
    MEM vs variable-indexed symbol MEM can't be disambiguated), but cse
    anchor-CSEs the &Debug_work call arg against a store address
    (la sym+4 ... addiu $a0,-4). Mismatch.
  - NEIGHBOR-SYMBOL stores (`((u16 *)&Scene_work)[-26]` where Scene_work =
    Debug_work+0x38): symbol MEM still pins the lw, and the arg's
    Debug_work ref no longer shares a symbol with the stores, so no anchor.
    %lo(Scene_work-52) assembles to the same bytes as %lo(Debug_work+4).
    Extends the batch-4 neighbor-symbol trick from loads to stores.
- **`p[i + K]` vs `*(p + i + K)` steer the index addu operand order**
  (func_8001319C): the bracketed form emitted addu $v0,$4,$2 (index first),
  the explicit left-assoc pointer arithmetic addu $v0,$v0,$4 (pointer
  first). Same bytes otherwise; flip between them on an addu operand mirror.
- **OPEN PROBLEM — surviving andi 0xFFFF truncations (func_80041EF4)**: the
  original masks two lhu-loaded u16s with andi 0xFFFF when passing one of
  them (if/else-selected) to func_80041F54's int-typed 4th arg. cc1's
  combine elides the masks in every source shape tried (~12): nonzero_bits
  accumulates across multi-set pseudos AND reassigned params (the dead
  entry copy is flow-deleted first), so all defs trace to lhu → provably
  ≤0xFFFF. Verified via -dj/-dc dumps: zero_extends present in .jump,
  gone after combine. A matching source needs a reaching def combine can't
  trace; lb/lw/call results change the bytes. Parked; revisit if another
  function keeps a "redundant" andi.
- **Register-birth family grows (func_8001A6DC, cf. func_80042044)**: when
  a call result must live across a second call whose arg derives from a
  still-live param (`a = f(n); b = f(n + 1);`), cc1 schedules the n+1 arg
  setup above the a=v0 copy, making a's and n's ranges disjoint → they
  share $s0 and the function is 2 insns short (no $s2 save/restore).
  Statement splits, named temps, and K&R protos don't stop the reorder.
- **Scratch TUs must mirror the real include chain**: func_8001E390 was
  drafted against local `void Sce_flag_on(s32);` decls, but rock_neo.h
  (pulled in via game.h) already declares them `unknown_t (unknown_t)` —
  in-tree that's a compile error. The unknown_t (int) prototypes produce
  the same bytes; drop local decls that shadow rock_neo.h ones, and check
  rock_neo.h before declaring any Sce_/Game_/Moji_ function locally.
- **A failed TU can still leave a fresh-looking .o**: the build pipes
  cpp|cc1|maspsx|...|as, so when cc1 errors mid-TU, GAS still assembles the
  truncated stream and writes a PARTIAL .o with a current mtime before make
  aborts. Combined with a stale exe, `check_rock_neo_only` prints OK. After
  any batch land, run the error grep on make output yourself AND check
  `cmp` + artifact mtimes; don't let a subagent's "pass despite error"
  reasoning stand (batch 12's cd.c decl conflict was reported as PASS).
- **Check for pre-existing K&R-era declarations before defining a stub**:
  earlier sessions declared unmatched callees with guessed signatures
  (cd.c's `func_8001D254(s32, s32, u8*)`). The real definition's types
  won the diff; updating the old declaration didn't change the matched
  caller's bytes (constant args). grep the TU for the function name before
  writing the definition.
- **The goto-shared-return trick (func_8001DE84) is a FAMILY tool**: any
  tail of the form `if (cond) return K; return 1-K;` that cc1 collapses to
  sltu/sltiu can be fixed by making the final return a label that an
  EARLIER branch also jumps to (func_8003F224 confirmed). Look for the
  original's fallthrough-into-li + shared epilogue label.
- **`and` operand order follows source operand order** (func_8003F224,
  func_80040224): `pl->field & k` puts k (the older live register) first
  in the emitted and (`and $v0,$k,$field`); `k & pl->field` mirrors it.
  Cheap first knob for a single-insn and mirror.

## Session 2026-07-06 (Fable + Cursor, batch 16 / FCA4) additions — proven against the hash
- **`switch` beats jump-canonicalization on equality legs** (func_800400B8,
  func_800164B4, and now func_8001FCA4 — the parked OPEN PROBLEM above is
  CLOSED): a `switch` on a byte-sized value keeps the ==K leg as an
  UN-inverted beq/beqz with the case body OUT of line (beqz/beq/j ladder),
  where the equivalent if/else or ternary chain gets tree-folded and
  jump-inverted (bnez with the body inline). cc1's switch expander
  (expand_case) emits an explicit compare/branch ladder for small sparse
  case sets, and jump.c does not re-canonicalize those branches. Recipe
  for FCA4: load the field into an s8 local, switch on it, group cases
  0..4 as fallthrough labels onto one body, ==5 leg its own case, default
  the third value; assign to a local and store once after the switch.
  Try `switch` FIRST on any parked jump-canonicalization sibling
  (func_8001FC50, func_8001FDE4, func_800199A4, func_80019918).
- **Switch case-TREE vs range-collapse is steerable by an explicit case**
  (func_8001FC50): `switch` with only cases 1..3 range-collapses to
  slti/blez (one bounds check). Adding an explicit `case 0:` that shares
  the default body forces the balanced case tree — beqz(==0), bltz(<0),
  slti 4 — matching the original's three separate exits.
- **Fallthrough-into-default keeps a shared constant leg un-inverted**
  (func_8001FC50): the inner `if (call() == 0) { out = 0x82; break; }`
  followed by FALLTHROUGH into `default: out = 0x81;` emits
  bnez→(default li in the branch delay slot, retargeted to the store) +
  li/j for the else — the original's exact shape. Writing the same logic
  as `out = call() ? 0x81 : 0x82;` inside the case gets inverted+inlined.
- **A switch may store through a LOCAL then one store after** (all three
  FCxx/FDE4 matches): assign the s16 local in each case, single
  `D_xxx = out;` after the switch. FDE4 shows duplicate constant case
  bodies (4→0xC4, 0xB→0xC4) do NOT get cross-jumped when written as
  separate cases — write them separately if the original has two li's.

## Session 2026-07-06 (Fable, jump-table infrastructure) — proven against the hash
- **Dense-switch jump tables now WORK from C** (func_8001FCE4, first table
  function matched). Mechanism: cc1 emits the table inline as
  `.rdata / .align 3 / $Ln: .word $Lcase...` inside the function body; the
  whole block survives maspsx/gprel/patchasm untouched and GAS maps .rdata
  to a .rodata section in the object. The table entries relocate against
  .text, so if the function's code matches, the table bytes match for free.
- **Placement recipe** (repeat per newly matched table function):
  1. Find the table's ROM range in the extracted rodata (comment column of
     `asm/rock_neo/data/*.rodata.s`, e.g. jtbl_80010920 = ROM 0x1120-0x113F).
  2. Split the rodata asm file around it (800.rodata.s now ends at ROM
     0x1120; 1140.rodata.s carries on) — the carved range comes from the
     C object instead.
  3. In rock_neo.ld, place `<tu>.c.o(.rodata)` between the two asm pieces.
  4. splat yamls updated to match (0x1120/0x1140 rodata subsegments); a
     re-extracted 1120.rodata.s is intentionally not linked (/DISCARD/).
- **Verified live**: full-binary sha1 + cmp on first build; separate
  mutation tests for a case VALUE (code bytes) and a case-to-body REMAPPING
  (table bytes only) both broke the check, restored OK. Map file shows
  scene.c.o .rodata at exactly 0x80010920, size 0x20.
- **Constraints to respect later**: a TU's tables all land in ONE .rodata
  section in FUNCTION ORDER, so a multi-table TU needs its matched table
  functions' original tables to be CONTIGUOUS in rodata (they are, for
  scene's F8DC/F9AC/FCE4 trio) or matched in address-contiguous groups
  with separate carves. The .main SUBALIGN(4) means a carve point that is
  not 8-aligned would fight cc1's `.align 3` — check alignment when carving
  (0x80010920 was 8-aligned; all jtbl starts observed so far are).
- **Switch codegen census for table functions**: sltiu bound + sll 2 +
  lui/addu/lw %lo + jr; case bodies as `j <shared store>` with the li in
  the delay slot. The FCE4 shape (byte switch, s16 local, single gp-half
  store after) is the same source template as the FCA4/FC50/FDE4 ladder
  family — cc1 picks table vs ladder purely by case density (8 dense
  cases → table; ~3-5 sparse → beq ladder).
- **asm/ and rock_neo.ld are GITIGNORED (generated state)** — the rodata
  split (800/1140) and the scene.c.o(.rodata) line in rock_neo.ld exist
  only in the local checkout. The committed source of truth is the splat
  yamls' `- [0x1120, .rodata, scene]` subsegment; anyone re-extracting
  must verify the regenerated rock_neo.ld places scene.c.o(.rodata) at
  0x1120 (splat's leading-dot syntax does this without extracting). A
  fresh clone that runs extraction gets it from the yaml; THIS checkout
  was hand-edited to match without re-running splat.

## Session 2026-07-06 (Fable, multi-table proof: scene F8DC/F9AC) — proven against the hash
- **MULTI-TABLE carve works: 3 jump tables from ONE TU, contiguous.**
  scene.c's func_8001F8DC/F9AC/FCE4 each emit a jump table; all three now
  come from scene.c.o(.rodata) at 0x800108C0 (size 0x80 = 0x30+0x30+0x20,
  in FUNCTION order = ascending table address). 800.rodata.s truncated at
  0x10C0; scene.c.o(.rodata) fills 0x10C0-0x113F; 1140.rodata.s from 0x1140.
  Constraint CONFIRMED: the TU's matched table functions must be
  address-contiguous in rodata (no unmatched asm table interleaved), because
  a TU's .rodata is one contiguous linker chunk. You cannot land just F8DC
  while F9AC's table stays in asm between F8DC's and FCE4's.
- **Case-0 `||` ternary beats the else-precompute (func_8001F9AC — the real
  unlock).** `if (test()!=0) out=A; else out=B;` inside a case makes cc1
  PRECOMPUTE `out=B` before the branch and invert it (jump.c). That extends
  `out`'s live range across the branch insn where the Sce_flag_test result
  is live in $v0, so `out` gets `conflicts: 2` in the .greg dump and is
  denied $v0 — it lands in $v1 and EVERY value store in the function
  mirrors ($v1 not $v0). Rewriting as `out = (test()==0 || test()!=0) ?
  A : B;` keeps `out` in $v0 (no premature def, no cross-branch liveness),
  fixing the whole function. Diagnosis path: `cc1 ... -dg` → read
  `;; N conflicts: ... 2 ...` (2 = $v0) in gccdump.greg; a value pseudo
  that conflicts with $v0 is being held live across a call-return branch.
- **F8DC case 0 uses the goto-shared-store idiom** (LESSONS func_8001DE84):
  two flag-test exits both `goto d0_3C;` where d0_3C does the single
  `D_800981D0 = 0x3C; return;` — the 0x3C loads land in the branch delay
  slots, one shared store. The 0x3D path is its own store+return.
- **gp_rel store shows as a bytecmp "hard mismatch" but is a FALSE POSITIVE**
  (offset unresolved in the scratch TU: `xx0982A7` expected vs `000082A7`
  actual — only the %gp_rel offset differs, base `82A7`/`83A7` matches).
  Confirmed harmless: it resolves at link (FCE4/F8DC/F9AC all matched
  in-tree with exactly these bytecmp flags). When the ONLY remaining
  bytecmp mismatches are gp_rel stores, land it.

## Session 2026-07-06 (Fable, cd sibling campaign for BB4C) — proven against the hash
- **Queue shift-down: field-by-field copy beats struct copy** (func_8001CAAC).
  A CD_CMD command-queue dequeue slides every 16-byte entry down one
  (`*dst = dst[1]`) until cmd==0. A whole-struct copy `*dst = dst[1]`
  strength-reduces to ONE induction variable and comes 2 insns short. Writing
  the four fields individually (`dst->cmd = dst[1].cmd; dst->arg0 =
  dst[1].arg0; ...`) makes cc1 keep a SECOND IV `a1 = &dst->xC` (base+0xC)
  that serves both the source reads (a1[+4..+0x10]) and the dest-tail stores
  (a1[-8..0]) while a2 handles cmd + the loop test — the original's exact
  two-cursor shape. Field copy, not struct copy, for shift loops.
- BB4C callee signatures now pinned: func_8001CAAC is `void(void)`.
- **PARKED — func_8001CB7C (BB4C callee, ~42 insns)**: decrement loop
  `for(i=0x7F;i>0;i--) func_8001D394(i)` then a CdReadyCallback(0)/
  CdSyncCallback(&func_8001CC08)/func_8001D254(9,0,&D_80098A98) arm sequence.
  Two open shape problems: (1) the original hoists `a0=0` (CdReadyCallback's
  arg) into the loop-exit bgtz DELAY SLOT, jumping over the intervening
  D_800AD142/D_8009896C code — a cross-block delay fill I haven't reproduced;
  (2) D_800AD142 is read+written via a SINGLE materialized address
  (`lui;addiu v1;lhu 0(v1);...;sh 0(v1)`), but every source form tried
  (plain `|=`, pointer local, nested-block pointer, split t=*p) emits two
  lui/%lo instead. Needs the address-CSE / array-decl angle next session.
- **PARKED — func_8001CF98 (BB4C callee, ~63 insns)**: byte-clear loop over
  [D_80098B38..D_80098B41] then arm via D_80082CD0[arg] (the [][3] s32 table,
  arg*12 index). Two issues: the clear-loop counter/pointer are register-
  SWAPPED from mine (original: counter=$v1, ptr=$v0; init counter first),
  and the arg*12 index (sll1/addu/sll2) is emitted in a different order.
  Retry with counter declared/initialized before the pointer.

## Session 2026-07-06 (Fable, cd siblings CB7C/CF98) — proven against the hash
- **func_8001CB7C MATCHED**: CD retry re-arm. Two knobs: (1) the flag
  D_800AD142 is read+written (`|= 0x8000`) — declare it `extern u16
  D_800AD142[]` and use `D_800AD142[0] |= 0x8000` so cc1 materializes the
  address ONCE (lui+addiu, then lhu/sh 0(reg)); a plain scalar `u16` emits
  two lui/%lo and mismatches. (2) put `D_8009896C = 0;` BEFORE the `|=` in
  source — the sb schedules between the lhu and sh, matching. The
  CdReadyCallback(0) arg (a0=0) auto-fills the loop-exit bgtz delay slot.
- **CdIntToPos is the PSYQ two-arg `CdIntToPos(int i, CdlLOC *loc)`** — NOT
  a one-arg function. In func_8001CF98 the `lui/addiu a1,&D_80098814`
  BEFORE the CdIntToPos call is its SECOND argument (the CdlLOC out-param),
  not a dead/hoisted store. Declare `void CdIntToPos(s32, u8 *)`. General
  lesson: an arg-register load that lives across a `jal` with no other use
  is almost always that call's argument — check the PSYQ signature before
  calling it a scheduling artifact.
- **PARKED — func_8001CF98 (BB4C callee, ~56 insns)**: structure fully
  understood — byte-clear loop over [D_80098B38..B41] (counter=$v1 init
  first, ptr=$v0), then D_80082CD0[arg] (the [][3] s32 table, arg*12 index
  kept in callee-saved $s0), CdIntToPos([arg][0], &D_80098814),
  D_8009881C=[arg][1], CdReadyCallback(&func_8001D078), func_8001D2BC(6,
  &D_80098814, &D_80098A98). D_80098814 must be `extern u8` + `&D_80098814`
  (scalar) so its address REMATERIALIZES at both call sites; an array decl
  CSEs it into callee-saved $s1 (wrong frame). REMAINING BUG: cc1 emits the
  `D_8009881C = D_80082CD0[arg][1]` load+store TWICE — once hoisted before
  CdIntToPos, once after (3 extra insns, duplicate epilogue). The original
  loads [arg][1] ONCE after the call. Needs -dj/-dc CSE-dump analysis to
  find the source form that stops the duplication. Signature is confirmed
  `void func_8001CF98(s32)` — BB4C is NOT blocked by this.
- **func_8001CF98 MATCHED (2026-07-06)** — resolved the parked duplication.
  The real conflict was between TWO CSEs that pull the temp in opposite
  directions:
  - The value `D_80082CD0[arg][0]` must load ONCE and that one register must
    serve both `D_80098A7C = ...` (the store) AND `CdIntToPos(..., )` (arg0).
    Writing the expression twice (`D_80098A7C = D_80082CD0[arg][0];
    CdIntToPos(D_80082CD0[arg][0], ...)`) makes cc1 load it into two regs
    ($4 for the arg, $3 for the store). Introduce a local `v` used in both
    spots to collapse to one load reused everywhere.
  - The INDEX `arg*12` (`&D_80082CD0[arg]`) must be CSE'd into a callee-saved
    reg and held ACROSS the call, because `[arg][1]` is read after it. But if
    you HOIST the local's init (`s32 v = D_80082CD0[arg][0];` at the
    declaration, i.e. before the intervening statements), cc1 computes the
    offset at the top, keeps raw `arg` in $s0, and RE-derives arg*12 twice.
  - Fix: declare `s32 v;` uninitialized, then ASSIGN `v = D_80082CD0[arg][0];`
    in the body right before its use. The two array accesses ([arg][0] and
    [arg][1]) then sit close together around the call → cc1 CSEs the arg*12
    offset into the callee-saved reg and holds it across the call, matching.
  GENERAL: declaration-init vs in-body-assignment of the same local is a
  scheduling knob — hoisted init computes address math early (breaks
  across-call index CSE); in-body assignment keeps the address a live CSE
  next to its sibling accesses. Distinct from the value-CSE (use a local to
  merge duplicate loads). The two knobs are independent and were both needed.

## Session 2026-07-06 (Fable, PM — moji CALL-opcode harvest) — proven against the hash
- **The moji script CALL-opcode family** (func_800564C8, 56558, 56610, 566CC,
  57184, 5497C, and cousins) all share one shape; use the matched ones as
  templates:
  ```c
  u8 *base = m->x44;
  if (base != 0) MojiTaskExec(m->script[1], base, (u8)(OP_EXPR));
  else           MojiTaskExec(m->script[1], D_8008CACC[IDX_EXPR], 0xFF);
  m->script += 3;
  ```
  Variants only change OP_EXPR / IDX_EXPR: a raw `script[2]`, or the index
  remapped through a byte table (`D_800BE2F8[...]`, `Player_work.remap[...]`).
  When the base!=0 arm biases the op by a constant `-k`, the null arm folds it
  into the table symbol: `D_8008CACC[x - 1]` compiles to base `D_8008CAC8`
  (= CACC − 4). Write the `-k` in BOTH arms; cc1 does the fold.
- **`(s8)m->x71` (and `m->x72` used as an index) forces the signed `lb`.** The
  field is declared u8/s8; whether cc1 emits `lb` vs `lbu` follows the cast at
  the USE site. For the *increment* of the same s8 field, the proven idiom is
  `u8 c = m->x72 + 1; …; m->x72 = c;` which emits `lbu` — so one function can
  read the same field both ways (signed index, unsigned increment).
- **Remap table INSIDE a big struct** (e.g. `Player_work + 0x454`, which is
  within Player_work's 0x5F4 span so the reloc is `Player_work+0x454`): declare
  a byte-view struct with an array field at that offset and index the MEMBER
  (`Player_work.remap454[i]`). This emits per-site `%hi/%lo(Player_work+0x454)`
  + index, exactly like the Game_work.s[idx] BB4C fix. Casting a pointer
  (`((u8*)&Player_work)[0x454+i]`) instead makes cc1 materialize the base with
  a runtime `lui/addiu` (one extra insn) — non-matching.
- **Where a `& 0xFFFF` mask lands is controlled by the C type**: a value saved
  in a callee-saved reg across a call and passed to an int/unknown_t param —
  `s32 v = f() & 0xFFFF; g(v, …);` masks at the STORE (andi then plain move at
  the call, matching func_80055B14). `u16 v = f(); g(v, …);` defers the mask to
  the CALL site (plain move at store, andi at call). Pick the form that matches.
- **if/else arm order = branch layout**: `if (X > 0) A; else B;` makes A the
  fall-through (cc1 emits the inverse test to skip A). If the asm branches TO
  the ">0" block and falls through to the other, invert the source to
  `if (X <= 0) B; else A;`. Cost func_800545C8 one iteration.
- **Store order of chained assignment matters**: `m->a = m->b = X;` stores b
  first (inner), then a. func_80055438 needed script2 stored before x48, so
  write `m->x48 = m->script2 = X;` (script2 is the inner/first store).
- **PARKED genus — join-block constant hoisted into a conditional-branch delay
  slot** (func_80056778): a loop/branch-invariant `lui` (here the `0x402000`
  flags constant, used only after the merge) gets pulled by cc1 into the `bnez`
  delay slot; the original keeps a `nop` there. Reordering the tail statements
  did not stop it. Same family as the giants' constant-hoist allocation puzzle.

## 2026-07-11 (Fable) — func_800557B8: HImode locals, ||-shape, direct returns

Three knobs that turned a +2-insn near-miss into a byte match (all verified
against the hash; the wait-counter trio 545C8/54700/557B8 now share one genus):

- **A `s16` local (HImode) does two things an `s32 local = (s16)cast` does
  not**: (1) it reserves an 8-byte frame temp area (sibling 54700 got the same
  8 bytes implicitly from `m->x4 -= 1`'s in-memory u16 RMW), growing the frame
  0x18→0x20; (2) the load emits `lh $t; addu $pseudo, $t` — a reg copy of the
  load temp into the HImode pseudo — and later arithmetic (`cnt - 1`) reads the
  pseudo while the compare (`blez`) folds onto the load temp. If you see
  lh + addu-copy + an unexplained 8 frame bytes, the source had a short local.
- **`if (A || !B) expire; else dec;` vs `if (!A && B) dec; else expire;`**:
  logically identical, but the `||` form emits blez→then, bnez(B un-inverted)→
  else, then-arm falls through with `j` past the else-arm placed LAST. The `&&`
  form cost +2 insns and inverted the branch senses. When the original's
  second test branches TO the small arm with an un-inverted bnez and the big
  arm falls through, write the condition as `||` with the big arm as `then`.
- **Direct `return k;` in each arm vs accumulating into `ret`**: the `ret`
  local materializes in a callee reg (here $a1) with a final `addu $v0,$a1`
  copy (+1 insn). If the original sets $v0 inside each arm, use direct returns.

## 2026-07-12 (Opus) — moji harvest: 3 giant-class knobs, proven against the hash

From func_80053AA4 / func_80053788 / func_80057C2C (all clean-rebuilt + sha1 OK +
mutation-tested). These control register/addressing/scheduling — the same class
of decision that blocks the giants, so they generalize well beyond moji.

- **AND-of-3 grouping — split a temporary to pin the accumulator.** `x = f & LIT
  & RT` where LIT is a constant mask and RT is a runtime value: cc1 reassociates
  the commutative `&` to `f & (LIT & RT)` (combines the two masks first, `and
  v0,v0,a0; and v1,v1,v0`). The original often wants `(f & LIT) & RT` with `f`
  as the running accumulator (`and v1,v1,a0; and v1,v1,v0`). Force it by
  splitting: `t = f & LIT; x = t & RT;`. (func_80053AA4, the Moji_flag mask.)
- **Mixed array-vs-pointer addressing in a struct-array loop.** In
  `for(i..) { Base[i].field = ...; }`, cc1 emits each store as absolute
  `%lo(Base+off)($at)` (with `$at = %hi + i*stride`). If the original holds a
  per-element base pointer for ONE field but stays absolute for the others,
  write exactly that mix: `T *m = &Base[i]; m->thatField = ...; Base[i].other =
  ...;`. cc1 honors the pointer form for `m->` and the array form for `Base[i]`.
  (func_80053788: script2/0x6C via `m`, flags/x6/x48 array-absolute.)
- **Preheader scheduling knob — for-init comma order → preheader insn order.**
  When a hoisted loop-invariant constant (e.g. a `0x80` shift base) lands on the
  wrong side of an accumulator/walking-pointer init in the loop preheader, make
  the constant a NAMED local and place it in the for-init at the exact comma
  position you want: `for (i=0, mask=0x80, p=Base; i<N; i++)` emits `i`, then
  `mask`, then `p` in that order in the preheader. A plain pre-loop statement
  schedules too early; a bare literal (hoisted) schedules too late. This is a
  real, controllable knob for preheader ordering — relevant to the 53B40
  movable-ranking fight. (func_80057C2C.)
- **Corollary (same fn):** a CONDITIONAL `count++` (incremented inside an `if`
  in the loop) is NOT a loop induction variable, so cc1 cannot strength-reduce
  `Base[count] = ...` into a walking pointer — you must write the walking
  pointer explicitly (`*p++ = ...`). And `u32` vs `s32` loop counter selects
  `sltiu` vs `slti` for the bound test.

## 2026-07-12 (Opus) — func_8001F6C4 (scene): 3 reusable knobs

Small (28-insn) scene function matched clean + mutation-tested. Three knobs, all
generalizable:

- **Call with NO arg-setup + different live values per path = ONE reused
  variable passed as the arg.** The `jal func_8001D7AC` had no preceding a0 load,
  yet a0 held `p[0]` on one path and `p[f+1]` on another. That's a single local
  reassigned along the way and passed at the end: `s32 a = p[0]; if(...){ a =
  p[f+1]; ...} func_8001D7AC(a);`. cc1 keeps `a` in a0 across both paths, so no
  reload appears. When a call takes a "leftover" register that differs per path,
  look for one variable reused as both a compared value and the argument.
- **A "+0xC whole-data shift" was NOT a COMMON leak — the function was 3 insns
  too long.** `.data`/`.bss` follow `.text`, so a function that compiles N insns
  long shifts EVERY data symbol by N*4. All of D_800893BC / D_800C356E/F /
  Game_work read as +0xC purely because my body had 3 extra insns. Confirm the
  function's own instruction count BEFORE hunting extern/COMMON decls (the Ch-5
  symptom-table caveat, seen live).
- **Hoist an unconditionally-safe load ABOVE the branch to fill its delay slot.**
  The original loads `D_800C356F` and computes `f*2` in the `bne` delay slot even
  though `f` is only used in the taken path. Writing `s32 f = D_800C356F[0];`
  BEFORE the `if` (not inside it) makes cc1 hoist the load and fill the delay
  slot with the `sll` — killing the 3 extra insns. A value used in only one arm
  can still be loaded before the branch if the load is side-effect-free.
- **Byte-in-bss symbols accessed via lui/%lo want the ARRAY decl** (`extern u8
  D_800C356E[];`, use `[0]`), not the scalar `extern u8 D_800C356E;` (which emits
  `.extern ,1` and risks the small-scalar COMMON path). Applied to D_800C356E and
  D_800C356F (rock_neo.h decl flipped to `[]`; it was unused elsewhere).

## 2026-07-14 (Opus/Fable) — GCC-source expedition: compiler identity + -dL is readable

Toolchain-forensics facts (directly verified by running the tool — *not* a codegen
match, so not hash-gated; the 53B40 verdict that uses these is still PENDING).

- **cc1-27 is SN-patched, NOT stock FSF gcc-2.7.2.** `./bin/cc1-27` banner:
  `GNU C 2.7.2.SN32.3.7 Build 0001 [AL 1.1, MM 40] BSD Mips` — an SN Systems /
  PSY-Q build (path marker `/home/aaron/sn-2.7.2`), recompiled as a modern x86-64
  Linux ELF. **Implication for source reading:** the public FSF `gcc-2.7.2` source
  (`~/src/gcc-2.7.2/`) is a *baseline for the mechanism only*. Generic optimizer
  passes (loop/cse/global) are usually untouched by SN (whose patches target
  MIPS/PSX codegen + the assembler interface), but you CANNOT assume byte-identity.
  **Ground truth = the actual `-dL`/`-dg` dumps from cc1-27**; where FSF source and
  the dump disagree, trust the dump and suspect an SN patch. (Provenance: Phase 0 of
  the GCC-source expedition, `notes/wip/GCC_SOURCE_PROGRESS.md`.)

- **`-dL` (loop pass) prints movable decisions in PLAIN TEXT — the wall is legible.**
  Adding `-dL` (and `-dg` for reg alloc) to the cc1-27 flags dumps `<base>.c.loop`
  with human-readable per-insn verdicts, e.g.:
  - `Insn 549: possible biv, reg 242, const = 528482416` (that's `0x1F800070`,
    flagged as a candidate basic induction variable)
  - `Insn N: regno R (life L), move-insn savings S not desirable` — rejected hoist
  - `Insn N: regno R (life L), move-insn savings S  moved to M` — accepted hoist
  - `Insn N: regno R (life L), done move-insn matches K` — **this movable was
    MERGED into an earlier identical one (insn K)** — i.e. the value-merge the
    53B40 analysis suspected, made visible. The accept rule keys on `move-insn
    savings` vs desirability and register `life`.
  **How to regenerate the dump for a permuter candidate** (must be the *candidate C*,
  not the shipped TU — a nonmatching func ships as an INCLUDE_ASM stub, so its loop
  pass never runs from the real TU):
  ```
  cpp <CPP_FLAGS from `make -n <obj>`> tools/decomp-permuter/mml_53B40/base.c > base.i
  ./bin/cc1-27 <CC_FLAGS from `make -n <obj>`> -dL -dg -dumpbase base.c base.i -o /dev/null
  # produces base.c.loop (movable text) and base.c.greg (reg alloc)
  ```

- **VERDICT — the 53B40 / BB4C loop-hoist genus is C-REACHABLE, not a toolchain wall.**
  Reading `move_movables`/`combine_movables` gave the exact hoist rule (now the full
  formula lives in `COMPILER_IDIOMS.md §4`): hoist iff
  `threshold*savings*lifetime >= insn_count`, and constants with identical source RTX
  always merge (summing savings+lifetime). Two compile-verified C levers stop the bad
  hoist: (1) route a constant's derefs through one REUSED local → multi-set pseudo →
  never a movable → inline `lui/ori` at each site; (2) a constant the loop pass can't
  hoist (too few uses) must be a PRE-LOOP local to land in a callee-saved reg. 53B40's
  remaining work is ordinary register-placement matching (`$fp`→`$s7` via the extern
  `D_800BB9C8` = Moji_work+0x310 spelling), NOT a compiler mystery. Match not yet
  hash-verified — mechanism proven by compile, ritual pending.

## 2026-07-19/20 (Fable, 53B40 campaign) — proven by structure/dumps (match pending)

- **`include/macro.inc`'s `li` macro DROPPED the low half of big constants**
  (`lui %hi(num)` with no ori) — every in-tree TU inherits it via include_asm.h's
  `.include "macro.inc"`. First hit: cc1-emitted `li $22,-2045222521` (0x86186187
  magic divisor). Now fixed (raw-shift lui + ori branch); full hash + 205/205
  overlays re-verified. Symptom to recognize: scratch-TU (no include) bytes
  differ from in-tree bytes on a lui/ori pair for the same C.
- **MOJI_TASK* pointer subtraction is EXACT division** — magic 0x1A1F58D1
  (196*M ≡ 4 mod 2^32) + `mflo; sra 2`. If target division shows mflo (not
  mfhi+sign-fix), write it as pointer subtraction, never (bytes)/(sizeof).
- **A hoisted address constant occupying a callee-saved reg is killed with a
  per-iteration local** whose movable fails the product test (late chain
  position, savings 1): `last = &SYM;` inside the loop tail — the address
  rematerializes as per-iteration lui/addiu in a CALLER-saved reg.
- **Preheader li order == in-loop first-set order of the movables**, and
  body-top locals are the knob: unconditional single-set locals at the top of
  the do-body (`tst = 0x40000; setflag = 0x40000000; fff = 0xFFFFFF;`) hoist in
  STATEMENT order and decouple site operand order from preheader li order.
  Conditional-arm sets are NEVER hoisted (P1/P2 probes). A pre-loop local
  instead lands before the guard branch and dbr steals it for the delay slot
  (target's slot held the strength-reduce giv init = nothing between the guard
  sltu and branch in the original).
- **combine_movables merges by identical src RTX only for single-set pseudos**:
  a 2-set pp local (assigned at exactly the two hot sites) blocks the merge
  while keeping per-site block-local regs — the anonymous form at ALL sites
  re-merges and re-hoists (verified both directions).
- **The moji inner glyph loop renders for op < 0x84** and calls D_8008AAC4 for
  >= 0x84 — all prior 53B40 drafts had the arms inverted (identical layout,
  ONE branch word differs). And func_8001D494's result is DISCARDED in 53B40
  (the &= store sits in the jal slot; no post-call store). Byte-diff-invisible
  semantic bugs: check branch SENSE against the compare+target, not just arms.
- **Structural-alignment diffing beats raw word-diffing for big functions**:
  scratchpad sdiff.py (SequenceMatcher over normalized opcode+regs of
  mipsel-elf-objdump vs splat .s) turns a 400-mismatch cascade into ~10
  actionable blocks. Rebuild it from GCC_SOURCE_PROGRESS tooth 6 if lost.
- **decomp-permuter workdirs must cd to repo root in compile.sh** (gprel census
  reads asm/rock_neo/**/*.s relative to CWD) — see PERMUTER_GUIDE.md. With a
  correct base its finds are HARVESTABLE (diff its output-*/source.c vs base,
  re-express cleanly, verify, reseed): x12 statement position and an m-alias
  (`mv = m; ... mv->x10 += ...`) each fixed whole scheduling clusters.

## 2026-07-20 (Fable, 53B40 endgame) — permuter epistemology + reload forensics

- **The permuter's weighted score DIVERGES from byte-truth near the endgame.**
  Its differ gives partial credit for alignment, so deleting an instruction that
  incidentally "fixes" >20 register diffs scores as an improvement — the search
  migrates into wrong-LENGTH states that can never reach a byte match, while
  announcing new bests. THE POSITIONAL GATE IS AUTHORITATIVE for accepting any
  candidate: `bytecmp` must show exact word-count parity AND a lower hard count.
  Local scorer patch (length-delta × 100000 fence) + the harvest protocol
  (stop the permuter BEFORE any output cleanup — a race cost a candidate) are in
  PERMUTER_GUIDE.md. First fenced run immediately produced a genuine positional
  improvement after hours of trap-chasing.
- **Permuter device families worth hand-adopting when seen in its diffs** (all
  byte-verified on 53B40): (1) named-constant locals at block tops (the
  tst/setflag/fff family — reorders preheader/li emission); (2) `x = m;` alias
  temps (force a reload/defeat CSE at one site); (3) always-true folded ifs
  with two IDENTICAL arms (`if (Moji_flag) {X} else {X}`) — fold away entirely
  but shift pseudo NUMBERING, which breaks allocno priority ties; (4) statement
  interleaves between a load and a copy (`pr = *X; rect.x = m->x8; prim = pr;`)
  — the intervening statement keeps cse from folding the copy.
- **Probe outcomes are BASE-RELATIVE: a C shape that regressed on an older draft
  can be neutral or a win later.** (The rp-precompute interleave went 37-worse →
  neutral across three base evolutions.) Blacklist probes per-base, not forever.
- **Dead stack bytes are a reload fossil, and the dump names the birthplace.**
  `-dg`'s "Need 1 reg of class X (for insn N)" lines identify the exact insns
  (here: an exact-div's LO→GR shift and a umulsi3_highpart's HI need) where
  reload spills hard regs; a frame reserving untouched slots means the ORIGINAL
  compile had pseudos evicted TO MEMORY at those insns (accesses later removed
  by inheritance). Matching such a frame is about recreating simultaneous-live
  PRESSURE at those insns, not about any single statement — single added locals
  measured neutral five different ways on 53B40 (see the fossil brief).

## 2026-07-26 (stage realm opened: eve19 12/12) — proven against the overlay hash

- **Leaked Capcom source MATCHES the US binary.** `eve19.c`, `sub_scrn.c`, `em1c.c` and
  `EM09_49.c` were left uncompiled in the **JP/PSP** `ST1E.BIN` and are transcribed on
  TCRF (page static since 2021-08-06; the US disc contains none of it — swept all 205
  BINs + the exe). Despite being the JP build, all 12 eve19 functions matched, and
  `check_block` was instruction-for-instruction correct on the FIRST compile. Treat the
  leak as near-verbatim but verify every constant against the target asm.
  Already-mined: upstream transcribed sub_scrn's sort functions and the whole symbol
  table from this page years ago (336 of 347 syms are real Capcom names).
- **cc1-27 DEFAULTS TO BIG-ENDIAN FOR UNALIGNED ACCESS.** It emits `lwl/lwr` and
  `swl/swr` with swapped byte offsets (`lwl base+0 / lwr base+3` instead of the
  little-endian `lwl base+3 / lwr base+0`). Latent for the project's first 301 matches
  because no compiled-C function had ever used an unaligned access — the 176 `lwl`s in
  built engine objects are all INCLUDE_ASM'd original assembly, not compiler output.
  **Fix: add `-mel`.** Verified endian-neutral otherwise (full engine rebuild hashes OK,
  205/205 overlays). Trigger: any struct with alignment 1 (all-char members) being copied.
- **THERE ARE TWO COPIES OF THE COMPILER FLAGS.** `Makefile` `CC_FLAGS` builds the
  engine; `tools/buildoverlay.py` has its own `CC_FLAGS` for overlays. Changing one does
  nothing to the other. This cost several confused rebuild cycles. Both now carry a
  comment naming the other.
- **Array-extern vs scalar-extern decides instruction count** (restating LESSONS §2
  because it was the last blocker on 4 of 12 functions): if the target materializes the
  address — `lui $r,%hi(SYM)` + `addiu $r,$r,%lo(SYM)` then `0($r)` — the extern is an
  UNSIZED ARRAY (`extern u16 SYM[];`, indexed `[0]`). If it uses `%lo(SYM)($r)` directly,
  it is a plain scalar. A held-pointer local (`u16 *fp = &SYM;`) is NOT equivalent and
  made things worse (-2 insns).
- **Overlay rodata can be carved exactly like engine rodata.** Add a named subsegment to
  the archive yaml (`- [0xEC8, .rodata, eve19]`), re-split, and the C file's own
  `.rodata` is linked at that address. Constraint: **all** functions sharing the carved
  region must be converted at once, because gcc emits rodata in first-use order and a
  partial conversion leaves the region incomplete. Back up `asm/` before re-splitting —
  it is gitignored.
- **`check_overlays` reports 205/205 on STALE BINs when the build failed.** `make chunks`
  can exit nonzero and leave the previous BINs in place. ALWAYS read the build exit code
  before believing the gate. Same false-pass class as the 2026-07-05 stale-object bug.
- **`.c.o` under `build/src/<ARCHIVE>/` are make intermediates too.** Touching the `.c`
  is not enough; delete the overlay's `build/<ARCH>.*` artifacts to force a real rebuild.
- **Parallel agents: analysis yes, builds no.** Reading asm, recovering offsets/constants
  and drafting C parallelise cleanly. The build tree and `build/` are shared and the
  verification gate is global, so integration + `make` + hash-check must stay serial in
  one thread. Agents are read-only and return C as text.

## 2026-07-26 (parallel self-verifying agent wave) — 17 matches in one build cycle

- **The harness that worked: producers self-verify, integration stays serial.**
  10 concurrent agents, 2 functions each, every agent proving its own work with
  `tools/bytecmp.sh` before reporting. 18/20 verified; 17 landed in ONE build cycle
  (306 -> 323). The main thread never debugged a function — only integrated.
  `bytecmp` now takes `BYTECMP_OBJ=<path>` so concurrent agents do not clobber each
  other's scratch object; without that they silently corrupt each other's results.
  Agents must be READ-ONLY on the tree (scratch `.c` in /tmp + their own object) —
  the build tree and `build/` are shared and the hash gate is global.
- **⚠️ A SCRATCH TU MUST START WITH `__asm__(".include \"macro.inc\"\n");`**
  In a real build that arrives free via `common.h` -> `include/include_asm.h`.
  `macro.inc` overrides GNU as's builtin `move` (which assembles to `or rd,rs,$zero`,
  0x…25) with `addu \a,\b,$zero` (0x…21). Without the include, ANY scratch TU
  containing a register-to-register move shows **phantom hard mismatches** — one agent
  chased three of them. `tools/bytecmp.sh` and `tools/tryfn.sh` do NOT add it.
  **Past bytecmp verdicts on move-containing functions may have been false failures.**
- **A "small" alias can defeat an unwanted address CSE** (func_8001F158). `Scene_work`
  is 0xA8 bytes, so with -G8 its address is "expensive" and cc1 CSEs it into a register
  (`la $3,Scene_work+164`), costing an instruction and losing a load-delay fill.
  Declaring a 1-byte alias for the same symbol —
  `extern u8 Scene_work_b __asm__("Scene_work");` — makes the address cheap, so cc1
  emits independent bare refs and fills the delay slot, matching the target.
- **Two agents can pick incompatible views of the same symbol in one TU.** In scene.c
  one wanted `#include "rock_neo/player.h"` (`PL_WORK Player_work`) and another needed
  `extern u8 Player_work[]` — and scalar-vs-array extern changes addressing, so they
  cannot coexist. Detect at merge time; land the majority and defer the odd one out
  rather than "fixing" a verified function's source shape on a hunch.
- **Integration hazards, all hit for real:** (1) a prose-stripping heuristic cut inside
  a multi-line comment and left an unterminated `/*` that swallowed later declarations
  — any such stripper must track comment depth; (2) de-duplicating declarations by
  substring match silently dropped needed ones — duplicate compatible `extern`s are
  legal C, so just emit them and let the compiler flag real conflicts.

## 2026-07-26 (grind wave 2: 30 agents) — 27 matches; the integration hazards are the bottleneck

323 -> 350 engine. 30 agents (10 concurrent, 3 internal waves), 1 function each,
29/30 self-verified with bytecmp. 27 landed; 2 pulled at integration.

**Agent verification is now reliable; MY INTEGRATION was the failure surface.** Every
single build failure this wave was mine, not the agents'. Recorded so they are never
re-invented:
1. **Dedup whole DECLARATIONS, never lines.** Line-level dedup deleted the shared
   `typedef struct {` opener that several agents emitted, orphaning the struct bodies.
   Split on `;` at brace depth 0 and dedup the resulting units.
2. **`#define` has no trailing `;`** — a declaration splitter that keys on `;` silently
   drops every macro. Cost a build cycle chasing `OT_LENGTH undeclared`.
3. **Duplicate `typedef` is a C89 ERROR** even when byte-identical (duplicate `extern`
   is fine). Two agents emitting the same struct will not compile.
4. **A declaration the file already has may be defined BELOW the insertion point.**
   `SND_CMD` (sound.c) and `CD_CMD` (cd.c) are declared mid-file. Either hoist the
   existing definition or move the dependent externs down; skipping the decl as
   "already present" produces a parse error at the top of the file.
5. **Two agents can give one function different prototypes** (`void*` vs `GAME_WORK*`).
   Return type steers caller codegen; parameter type usually does not, so keep the
   specific one — but detect it, do not let the compiler find it.

**Two functions verified in scratch but failed in-tree** — the standing warning, now
measured on real cases:
- `func_800137D4`: 172 bytes in-tree vs 188 target (4 insns short). Scratch TU had
  different types in scope than the tree file provides.
- `func_8005ECE0`: needs `jtbl_8001124C`, a jump table living in the asm rodata.
  Splicing the C orphaned the `.L8005ED30..` labels -> undefined references at LINK
  time, not compile time. **Any function whose asm mentions `jtbl_` needs a rodata
  carve first** — check before assigning it to an agent.

**Diagnostic that actually works.** Comparing an unlinked `.o` against target words
flags EVERY function (relocations are unresolved placeholders — it reported 28/28 bad,
all false). Two reliable checks instead: (a) per-function LENGTH from
`objdump -t` vs the target's instruction count — this found the real culprit
immediately; (b) `cmp` the LINKED exe. If `cmp` reports EOF/truncation, some function
is SHORT and everything after it shifted — go straight to the length check.

**cc1-27 allocates bit-fields MSB-first.** `{unsigned addr:24; len:8;}` puts addr in
bits 31..8; the real GPU packet layout needs `{len:8; addr:24;}`. libgpu.h's `P_TAG`
uses the first order and matched for the sub_scrn addPrims tails, while
Code800133D8.c needed the reversed `OT_TAG`. Both verified — pick per site, do not
assume one is universally right.

## Parallel worktrees cannot produce a matching build (2026-07-28) — UNRESOLVED

`CC_FLAGS` carries `-gcoff`, and the **absolute source path is embedded in every C object**.
A git worktree therefore builds a *different binary* from identical sources:

```
/home/X/Documents/MML-D2-26   -> moji.c.o 69420 bytes   exe 825344  (matches)
/home/X/Documents/mml-wt-wt-test -> moji.c.o 69452       exe 825516  (+172)
/home/X/Documents/MML-WT-a1   -> moji.c.o 69444          exe 825516  (+172)
```

Equalising the path LENGTH (27 chars either way) did **not** fix it — still +24 on the
object. `diff <(strings a.o) <(strings b.o)` shows exactly ONE difference: the path string
itself. Assembly objects (`32A38.s.o`) are byte-identical; only C objects differ. First
binary difference is at `0x800`, the start of code — not a trailing debug section.

**Unresolved:** why a same-length path swap changes object size by 24 bytes, and why it
reaches the stripped output at all. If the path genuinely reached the shipped exe we could
never match the retail binary from any path, so something subtler is going on.

**Practical consequence until solved: do NOT run build-gated work in a worktree.** Its
baseline does not match, so nothing it produces can be verified. Read-only analysis in a
worktree is fine. `tools/mkworktree.sh` exists and sets one up correctly in every other
respect; it prints a WARNING and exits nonzero when the baseline fails, so it will not
silently hand you a poisoned tree.

**Worth trying next:** build with debug off to see whether the delta vanishes; check
whether `-fverbose-asm` or the `.comment` section carries the command line; try a worktree
whose path is not merely the same length but sorts identically in the string table.

## 2026-07-29 (Opus, +41 batch: dispatchers + Tier A singles) — hash-gated

- **`p[0]` aliases globals but `p[1..]` does not — GCC 2.7 `MEM_IN_STRUCT_P`.**
  In `expand_expr`'s INDIRECT_REF case cc1-27 sets `MEM_IN_STRUCT_P` when the address
  is a `PLUS_EXPR`, so `p[0]` gets `in_struct=0` while `p[1]`/`p[2]`/… get `in_struct=1`.
  GCC 2.x `true_dependence` then rules "one ref in-struct with a varying address vs one
  not-in-struct with a constant address ⇒ cannot conflict", so loads of scalar externs
  hoist above the `p[1..]` stores but NOT above the `p[0]` store — batching the loads and
  sinking the stores (14 words instead of the target's strictly serialised 16).
  **Fix: give the LOADS the unsized-array spelling** (`extern u8 SYM[]; … = SYM[0];`).
  That sets `MEM_IN_STRUCT_P=1` on the load with a still-constant address, defeating the
  disambiguation the other way and pinning the order. With a constant index the addressing
  bytes are unchanged (`lui %hi` + `lbu/lhu %lo`, zero addend).
  **So the array spelling is an ALIASING knob, not only an addressing knob** — a second,
  independent reason to reach for it beyond READ FIRST §1's address-materialisation rule.
  (func_80036B00.)
- **Flag in `$v1` ⇒ two `return`s; flag in `$v0` ⇒ one accumulator.** The
  single-accumulator form (`s32 v = 0; if (f) v = X; return v;`) and the early-return form
  (`if (!f) return 0; return X;`) are NOT interchangeable, despite two drafts calling them
  "the same genus". When the accumulator loses `$v0` to the flag it costs a trailing
  `move $v0,$v1` in the `jr` delay slot. Read which register the flag load targets and
  pick the shape to match. (func_80039B80 early-return vs func_8005D938.)
- **`tools/bytecmp.sh` scored `%gp_rel` as a HARD mismatch** (its `reloc_re` had
  `%hi|%lo|jal|j|b*` but not `%gp_rel`), so every gp-relative store produced a false
  failure. Three agents hit it independently in one session and six good functions were
  nearly discarded. Fixed 2026-07-29. **Verification pattern worth reusing:** link the
  scratch `.o` at its real VRAM with `_gp = 0x80097864` (`rock_neo.ld`) plus real symbol
  values, `objcopy -O binary`, and diff against the splat comment column. That check is
  strictly stronger than bytecmp — it also validates `%hi`/`%lo` carry arithmetic, which
  bytecmp skips entirely.
- **`phase0_split.py` cannot split a function that starts exactly ON an existing segment
  boundary** — it reports `SKIP … already at a segment boundary` and does nothing. The
  conversion is still trivial by hand: change `- [OFF, asm]` to `- [OFF, c, CodeADDR]` and
  insert `- [OFF+size, asm]` after it (the rest of that raw chunk keeps building as asm).
  Recovered func_80042734 and func_80066714 this way.
- **A SKIP also leaves a PHANTOM `.c` behind** (the tool writes the file before the yaml
  insert). Delete it immediately — census counts it, the linker never references it, and
  the hash stays green because the original bytes shipped.
- **Auto-derive the template parameters from the target asm, don't transcribe them.**
  A generator that parsed each dispatcher's own asm for load type / index offset / table
  symbol got 17/18 first try, and the 18th exposed a documented-but-wrong note
  (func_800153EC is a TWO-arg call — the computed address lands in `$a1`, not `$a0`).

### Conditional-return shapes: a DECISION TABLE (2026-07-29, supersedes the pairwise note above)

There are **three** non-interchangeable C forms for "conditionally return a computed
value". Read which register the flag lands in, then pick:

| target shows | write | wrong choice costs |
|---|---|---|
| flag in `$v0`, result in a *different* reg | accumulator: `s32 r = DEFAULT; if (c) r = X; return r;` | — |
| flag in `$v1`, result in `$v0` | early return: `if (!c) return DEFAULT; return X;` | trailing `move $v0,$v1` |
| flag in `$v0` **and result REUSES `$v0`** (default materialised in the branch *delay slot*) | goto-shared-return: `s32 r; if (c) { r = DEFAULT; goto end; } r = X; end: return r;` | accumulator → `move $v0,$v1`; early return → an extra `j` |

The third case is the giveaway: if the default value appears **in the branch delay slot**,
the flag and the result share one hard register — the flag dies at the branch and the
result is born immediately after. An accumulator initialised *before* the compare has a
live range overlapping the flag, so they cannot share and one spills to `$v1`.
Measured on func_80037C14 (15 insns): accumulator 3 hard, early-return 8 hard, goto 0.

### ASPSX reg-first operand order — the rule, censused (2026-07-29)

`tools/maspx/maspsx/__init__.py:ASPSX_REGFIRST_SYM_PREFIXES` decides whether a
bare-symbol+reg access expands `addu $at,$reg,$at` (reg-first) or `addu $at,$at,$reg`.
Full census of `asm/rock_neo`: **52 reg-first sites / 21 symbols vs 1093 normal-order /
466 symbols.** Two facts that make it mechanical rather than guesswork:
* **No symbol ever uses both orders** — the choice is per-symbol and deterministic.
* Every reg-first symbol is at an address **above the end of the loaded image**
  (0x800D9xxx+) — an absolute/undefined extern. Every normal-order symbol is a real
  in-image symbol (0x8008xxxx/0x8009xxxx). That is the ASPSX rule.
The tuple had only `D_801F8`, covering 5 of 21 symbols; six prefixes were missing, so
the D_8015C family (58 sites) **could not match from any C source**. Now
`("D_801F8","D_8015C","D_8013A","D_80164","D_800D","STAGE_IDX_LOAD_ADDRESS")`, each
checked for collisions against all 466 normal-order symbols (zero false positives, zero
reg-first symbols uncovered), then regression-tested with a forced full recompile.
**If a function mismatches ONLY in an `addu $at` operand order, add its prefix here — no
C shape can fix it.**

## 2026-07-29 (stage/ST03 high-duplicate cluster) — hash-gated on both twins

- **`tools/tryfn.sh` (and therefore `tools/bytecmp.sh`) was missing `-mel`.** The Makefile
  has passed it forever (line 25) because cc1-27 defaults to BIG-endian for UNALIGNED
  access; without it `lwl`/`lwr` and `swl`/`swr` carry swapped byte offsets. So the scratch
  harness silently disagreed with the real build for any function containing an unaligned
  struct copy — ST03 `func_80108648` reported **8 phantom hard mismatches on correct C**.
  Fixed 2026-07-29 (0 mismatches after). **Any scratch harness must be flag-identical to
  the Makefile; when they drift, the harness lies in both directions.**
  Note this is a second instance of the same class as the `%gp_rel` bug found the same day.
- **A 2-byte-aligned struct member is what produces `lwl/lwr` + `swl/swr`.** ST03's
  `PosXYZ {s16 x,y,z,unk6}` at offset 0x14 copied whole (`w->pos = w->homePos;`) emits the
  unaligned pair, not `lw`/`sw`. If you see lwl/lwr, look for a whole-struct assignment of
  a 2-aligned struct — not for hand-written byte shuffling.
- **`lh` vs `lhu` is NOT a signedness signal on the field.** In this file every 16-bit
  field is `s16`, and cc1-27 picks `lhu` whenever the loaded value is only consumed by
  truncating arithmetic (a 16-bit store, a byte store, an `andi`) and `lh` when the full
  value matters (a zero test, or an argument needing sign extension). The same field
  (`angle`, 0x56) appears as both. Chasing `lhu` into a `u16` declaration is a trap.
  Contrast with the *other* rule that IS a signedness signal: a 16-bit value tested after
  arithmetic gives `sll 16` for s16 vs `andi 0xffff` for u16.
- **`w->a = expr; w->b = w->a;` and `w->b = w->a = expr;` are not interchangeable.**
  func_80108828 needed the two-statement form; the chained form ordered the two
  source-value loads differently and swapped `$v0`/`$v1`.
- **A scalar global load hoists above a struct store; an AGGREGATE one does not.** Same
  `MEM_IN_STRUCT_P` machinery as the func_80036B00 entry, seen from the other side:
  `extern s8 SYM; if (SYM == 0)` after a `work->field = …` store lets GCC 2.7 prove no
  alias, hoist the `lb` above the `sh`, and fill the branch delay slot with the store
  instead of the constant — one word short. `extern s8 SYM[]; if (SYM[0] == 0)` restores
  the barrier and reproduces the load-delay `nop`. **Rule: if the target loads a scalar
  global AFTER a pointer store but your build hoists it, make the global an aggregate.**
  (ST03 func_8010A224.)
- **Taking the base pointer into a local changes which register holds a global struct.**
  `PL_WORK *pl = &Player_work; … &pl->x14` keeps the BASE in a callee-saved reg and emits
  `addiu $a1,$s1,0x14`; writing `&Player_work.x14` directly emits a single
  `lui/addiu %hi/%lo(Player_work+0x14)` — one word fewer and no saved reg. The two are
  freely chosen per site, and a function can need BOTH spellings at once: ST03
  func_8010A02C wants `pl->x0` (base in $s2, computed before the call) but direct
  `Player_work.x9`/`.xA` (so cc1 emits $at-based %hi/%lo singles).
- **Read struct fields into `s32` locals to pin long-lived register assignment.** ST03
  func_8010A4EC: inline field reads gave 9 hard mismatches, `s16` locals also 9, `s32`
  locals gave 0 — the wider locals are what keep the two offsets in $a1/$a2 across the
  call and leave $v0 free for the result.
- **`if (a) { if (b) return 1; } return 0;` is the shape cc1 folds back into an `slt`**
  in $v0 with `addu $v0,$zero,$zero` in the delay slot. The accumulator and `&&` forms
  put the accumulator in $a2 and cost a trailing `move`; goto and two-return forms cost
  an extra `j`. (Fourth distinct conditional-return shape — see the decision table.)
- **A three-term sum must stay FLAT and left-to-right, with the constant in the middle.**
  ST03 func_8010C37C: `(work->angle + 0x7D0 + (rand() & 0x3F))` matches;
  `work->angle + ((rand() & 0x3F) + 0x7D0)` attaches the `addiu 0x7D0` to the ANGLE
  register instead of the call-result register — 5 hard mismatches. Distinct from the
  existing parenthesisation/reassociation notes: here both forms are the same tree shape
  to a human, and what moves is which operand the constant folds into. Statement order also
  mattered (timer / angle / routine): putting the routine store first sinks it into the
  `jal` delay slot (17 hard).
- **Only a struct member's OFFSET matters for codegen when it is merely passed by address.**
  Merging several handlers' views into one typedef, an identifier block at 0x38 declared
  `[0x10]` overlapped a real field at 0x46. Declaring it `[0x8]` matched byte-for-byte —
  the asm only does `addiu $a0,$work,0x38`. Shrink such blocks freely to keep a merged
  struct consistent; do NOT widen them and shift later fields.

## 2026-07-29 — COUNT INTEGRITY: stale bulk .s double-counts every carved function

Changing a yaml subsegment from `[OFF, asm]` to `[OFF, c, Name]` makes splat write the new
`nonmatchings/*.s` but **it does not delete the old bulk `OFF.s`**. `gen_map`'s recursive
`asm/**/*.s` glob then sees every function in that range TWICE.

Caught on the ST0C triplet: 645 phantom rows, and 34 real C functions reported as 68 per
archive. **The headline unique-BODY count was completely unaffected** (a duplicate row
carries the same body hash), so nothing in `COUNTS.md` was ever wrong — which is exactly
why this could have sat there indefinitely and later produced a bogus instance-level claim.

Now guarded: `gen_map.py` fails loudly on any duplicate `(archive, function)` key, naming
the affected archives and how to find the stale file. Negative-tested both directions
(recreated the stale file → exit 1; removed it → exit 0).

**Generalised, third instance of the same family this session:** the project's recurring
defect is a *denominator set by what a glob matches rather than by the binary*.
- 484 vs 1119 — glob missed whole files.
- psxsdk 446 — non-recursive glob missed a subdirectory.
- this one — recursive glob counted a stale file twice.
**When a count moves in a way you did not cause, or fails to move when you did cause it,
suspect the glob before the code.** And prefer failing loudly over quiet dedupe: a silent
correction hides the config error that produced it.
- **Source order for a store pair can follow ASCENDING field offset even when the target
  stores DESCENDING — the scheduler does the swap; source order only picks the register.**
  ST0C func_801091B4 emits `sh -1,0x1E` before `sh v1,0x1C`, so writing `x1E = -1;` first
  looks right — it gives 9 hard, because the `lhu` lands in `$v0`, collides with the `-1`
  constant, and a load-delay `nop` appears (13 words vs 12). Writing them in field order
  (x1C then x1E) puts the `lhu` in `$v1`, lets it hoist above the `addiu -1`, and the
  scheduler reorders the two `sh`s itself. An `s16` or `s32` temp for the loaded value is
  also wrong (7 hard) — it loads too early. **The register split is the tell, not the
  store order.**
- **A constant-materialising assignment placed FIRST in an if-body gets stolen into the
  guarding branch's delay slot; a store-first body forces the `nop`.** ST03 func_8010F878
  (near-twin of func_8010C37C): `work->step = 0x14;` must come LAST, because as the first
  statement the `li 0x14` is delay-slot-safe on the taken path and collapses a word, while
  func_8010C37C's timer store in the same position is NOT safe and stays put. So "which
  statement goes first" is decided by whether that statement is delay-slot-safe — not
  simply by which store you want sunk.
- Corollary measured on the same function: `r = rand(); … (angle + 0x7D0 + (r & 0x3F))` is
  byte-identical to the fully inline form, but hoisting the mask into the temp
  (`r = rand() & 0x3F`) is NOT (4 hard) — the `& 0x3F` has to stay inside the sum so the
  `andi` lands after the `li`.

## 2026-07-29 — LANDING IS A TRANSCRIPTION STEP, AND TRANSCRIPTION DROPS CODE

Verified-by-bytecmp C still has to be pasted into a real TU by hand (renaming symbols,
merging structs, adapting field access). That paste is a fresh chance to introduce an
error, and **the per-function proof does not carry over to the pasted copy.**

I lost an `if (work->xD == 0)` guard while landing an agent-verified body into an ST0C
overlay file. Consequences, in the order they appeared:
1. `make chunks` **succeeded** — short-but-valid C compiles fine.
2. `check_overlays` printed **205/205** — because the *previous* run had failed, leaving
   stale BINs. (The documented trap, hit for real: always read the chunks exit code.)
3. Once rebuilt, `cmp` reported **41,209 differing bytes from 0x834 onward** — which reads
   like catastrophe but is just a 20-byte shift: one function 5 words short moves every
   byte after it.

Diagnosis took one step with the right tool: compare each built function's WORD COUNT
against its reference asm. Now `tools/checksizes.py` (negative-tested both ways):

    tools/checksizes.py --overlay ST0C     # or <built.o> <nonmatchings-dir>

**Rules adopted:**
- After landing C by hand, re-verify. Either re-run `bytecmp` on the pasted body or run
  `checksizes.py`. Twice today adaptation changed behaviour: once a helper's `u16` coords
  where the file's struct had a signed `PosXYZ` (caught by re-verifying), once this
  dropped guard (caught only by the build).
- A whole-binary diff of tens of thousands of bytes starting at one offset is a SHIFT, not
  widespread corruption. Find the length error, don't read the byte diff.
- Sizes matching does not prove a byte match; it proves nothing was dropped. Both checks
  have their place.

## 2026-07-29 — cc1-27 ACCEPTS AN UNKNOWN STRUCT MEMBER (K&R member namespace)

The worst failure of the session, because it is silent at every normal checkpoint.

Transplanting solved bodies between overlay C files, I deduped typedefs **by name**. Two
different files both define `WORK`, with different layouts — ST0C's has an `x328` field,
ST03's does not. My dedup kept ST03's. The landed body still said `work->x328`.

**That compiled.** cc1-27 in `-lang-c` mode keeps the pre-ANSI behaviour where struct
member names live in one global namespace, so an unknown member resolves against some other
struct's field instead of erroring. The two affected functions then compiled to **2 words
each (an empty body)** instead of 17.

Detection chain, in the order things looked fine:
- `make chunks` exit 0.
- No compiler error, no warning I noticed.
- The whole-binary `cmp` said "differ: byte 2245" — a shift, uninformative.
- `tools/checksizes.py` named both functions in one second: *reference 17 words, built 2*.

**Rules:**
- **Never dedupe typedefs by NAME across files.** Either give each genus a distinct name, or
  verify the definitions are identical, or prefer the strict superset — and assert the field
  you need is present. I now assert `'x328' in definition` before substituting.
- **A function that builds to 2 words is an empty body.** If a function you wrote compiles
  to `jr ra; nop`, its body was eliminated — suspect a member/type that silently resolved
  elsewhere, not a scheduling problem.
- `checksizes.py` earns its keep: this is the second transcription-class bug in one session
  that it localised instantly and that no other gate caught.

## psxsdk functions are NOT landable yet — writing C there is a guaranteed phantom (2026-07-29)

`config/splat.us.rock_neo.yaml` maps the whole SDK as **one named asm segment**:
`- [0x587F8, asm, psxsdk/code]`. It links as a single object. There is no
`src/rock_neo/psxsdk/` directory and no psxsdk function has ever been matched here.

So a `.c` written for an SDK function **compiles, gets counted by a naive census, and the
linker still ships the original assembly** — the exact phantom-match trap. census's guard
catches it now, but the work is wasted either way.

An agent verified four SDK bodies (`CdMix`, `CdGetSector`, `func_800721C4`, `CdSync`) at 0
hard mismatches and then explicitly **refused to claim they link**, which is the right
call. The templates are banked in `notes/wip/agent_reports/wave_b3_family.md` for whenever
someone carves that segment properly.

Also note `cd.c` already declares `CdMix` returning `void`, which conflicts with the
`return 1` the bytes require — an existing declaration can contradict the target.

## The 8-instruction thin-wrapper family: engine is EXHAUSTED, overlays are the prize

Measured 2026-07-29: **366 occurrences game-wide**, 334 of them one pure pass-through
shape. The "324" figure in `lane_b_drafts.md` is a WHOLE-GAME number and was misread as an
engine number for most of a session.

  engine   : 53 unique thin wrappers — **all 10 landable ones are done**
  overlays : 309 unique — untouched, and this is where the leverage actually is

Consequence: chasing this family inside `ROCK_NEO.EXE` is finished. The remaining 309 live
in stage archives, so they only become reachable as archives are opened. **Six variants are
documented with templates** in `notes/wip/agent_reports/wave_b3_family.md`.

Useful tell for identifying a variant at a glance: when a wrapper has post-call work, it
fills the load-delay slot after `lw $ra` and pushes `addiu $sp` into the `jr` delay slot.
That schedule flip distinguishes the shapes without reading the whole body.

## 2026-12-25 — JUMP-TABLE ALIGNMENT SHOWS WHERE ORIGINAL SOURCE FILES BEGIN

Found while matching the talking-actor update that is repeated across the stage
programs (`include/stage_talk_update.h`). The C matched on the first draft. All the
work was getting its jump table to land in the right place.

**The rule.** cc1 aligns every jump table to 8 bytes (`.align 3`) counted from the start
of *its own file's* read-only data. The stage linker then places each file's data on a
4-byte boundary (`subalign: 4`). So a table's address modulo 8 is a fingerprint of the
file it came from. Two tables whose addresses differ by 4 modulo 8 came from **different
original source files**. The July note above says every table start seen so far was
8-aligned. That is true in the main executable and false in the stage programs.

**What goes wrong.** Put two such tables in one C file and the compiler pads 4 bytes
between them. Everything after moves by 4. The tell: the rebuilt stage program is 4
bytes longer and the first difference is at the very start of the read-only data,
because every code address stored there has shifted.

**The fix.** Split the C file. In the stage yaml add a second `c` subsegment and give
each file its own `.rodata` subsegment. The true boundary is somewhere between the two
table-owning functions. Start the new file at the later one, since that is the first
function known to be on the far side, and say so in a comment. ST06, ST0A, ST0C, ST10
and ST11 were split this way.

**Three more facts that cost time:**

- One C file can own only **one unbroken piece** of read-only data. A function left as
  INCLUDE_ASM keeps its table in the separate assembly data file. So two matched table
  functions with an assembly function's table between them cannot share a C file either.
- Initialized local arrays inside a `static inline` function in a header are written out
  **where the header is read**, not where the function is used. They come before every
  jump table in that file, and a file that includes the header without using it still
  gets the bytes (`include/stage_effect_init.h`). Include such a header only in the file
  that calls it.
- `./mml try` cannot show any of this. It reuses the linker script from the last clean
  build, so a table with no `.rodata` line of its own reports CHECK LAYOUT at best.
  Rebuild the stage in a scratch tree or run `./mml verify --staged`.

**A technique worth reusing.** A `static inline` helper that takes function pointers
compiles to direct calls when the wrapper passes function names. One shared body can
serve many stages that each call their own local routines.

**When splitting a file by hand, check two things.** The new file must carry every
declaration its functions use, and cc1 will not always complain when one is missing
(see the unknown-struct-member entry above). Compare the object before and after
rather than trusting a clean compile.

**CORRECTION 2026-12-26.** For stage programs, "The fix" and the first and third of
the "three more facts" above no longer apply. A stage C file now owns the tables of
all its functions, a file boundary is marked with `RODATA_FILE` instead of splitting
the file, and `./mml try` and `submit` do check where a table lands. See "A STAGE C
FILE OWNS THE JUMP TABLES OF ITS FUNCTIONS" at the end of this file. The alignment
rule itself and the note on headers that write constants still hold.

## 2026-12-25 — PARALLEL WORKERS ON THE STANDARD QUEUE: 852 FUNCTIONS IN ONE PASS

Three worker agents took 54 groups of short and mid-sized stage functions while
the lead matched one hard function. Each worker ran for about ten minutes. All
1,129 copies they recorded passed the clean verification.

**Why it did not collide.** `./mml try NAME --archive X --draft file.c` tests a
draft in memory. It does not edit the checkout. So one copy of the project,
pinned at the last verified commit, can be shared read-only by any number of
workers, and each keeps its drafts in its own folder. The lead is the only one
who edits the real files.

**Work in families.** The queue groups functions by instruction shape. Members
of a family differ only in call targets, data addresses and constants. Solve
the first one, then copy the draft to the others with the symbol names swapped
and test each copy. Members with different constants need a second draft.
About four in five copies came from a copy of another draft.

**The merge is where the work is.** `./mml try` checks one draft against the
file as it stands. It cannot see a clash between two drafts. Putting 1,129
drafts into 54 files gave about 150 conflicting declarations. What settled
nearly all of them:

- Identical repeats of a declaration: keep the first, drop the rest.
- A function now defined in the file: every earlier declaration takes the
  definition's exact signature.
- A function still in assembly that two drafts declare with different struct
  pointers: declare the parameter `void *`. Any view can then be passed.
- Different integer widths for one parameter: use `s32` and let the byte
  comparison decide. It held everywhere this time.
- A struct block repeated in many drafts: move it to one header.

Two clashes needed a person. Two workers had described the same data
differently (a struct in one, a bare pointer in the other), and one engine
handle was an integer to one worker and a pointer to the other. Pick one and
rewrite the other's drafts.

**Check the merge by rebuilding each touched stage program**, not by trusting
the per-draft results. All 36 were exact before the full verification ran.

**Left over.** Copies whose source is still one assembly file (ST18, and
`func_801004BC` in ST03) cannot take a draft yet. One family of 16
(`ST00/func_80119940`) is exact only with a four-line change to the assembler
front end `tools/maspx`: a `div` placed straight after `mflo` is passed through
unexpanded. That tool is checksummed, so the change is the owner's call.

**Compiler habits found today**

- **One call shared by several cases.** Three `switch` cases of the flyer
  update each end with the same call. Written out three times, the compiler
  shares only the call and leaves the argument setup in each case. The
  original shares both, which needs one call site reached by `goto`.
- **The order of two pointer locals sets the order of the opening
  instructions.** Declaring the state pointer before the player pointer moved
  the first load ahead of the address setup and removed a wasted instruction.
- **One engine function, two result widths.** In one stage file the flyer uses
  the whole result word of `func_80031D5C`, while older matched code needs the
  result declared as 16 bits. Our C files are several original files joined
  together, so both can be true. The flyer calls through a typed pointer cast.
- **Absolute value as a macro.** Three calls to the same function with a
  negate on one path come from `ABS(call())`, where the macro repeats the call.
- **Same assignment in both arms.** If a value is loaded right after an
  `if/else` joins, try writing the assignment in both arms. Written once after
  the `if`, the compiler moved it past the next call.
- **`if ((x = f() > 0))`.** A compare result stored where a value was meant.
  Look at what the delay slot stores before assuming the obvious reading.
- **`(4 - x) << 3` stays 16-bit when stored in an `s16`. `* 8` does not.**
- **A ternary stored to a field** often fails where `if/else` with a store in
  each arm matches.
- **`x * 10 / 10` folds away in one expression.** Through a local it stays.
- **A pointer with an `s16` right after it** matched as one struct. As two
  plain variables the compiler reuses the stored pointer and does not reload it.
- **Two returning blocks in the wrong order:** flip which one returns early.

## 2026-12-25 — THE LADDER: MACHINE TRANSLATION FIRST, THEN WORKERS WITH A BRIEF

The method and its measurements are in `docs/PLAYBOOK.md`. What it taught about
the work itself:

- **About one remaining stage function in four is exact straight out of m2c**,
  given the file's own declarations as context. Nobody had tried, because m2c
  output is usually treated as a rough draft to rewrite. Test it before reading it.
- **A translation is exact or it needs a reader.** Other m2c settings and
  scripted repairs of its known mistakes solved 3 of 300 misses. Do not tune it.
- **Order work by what it unlocks.** The 160 highest-leverage leaders, 8% of
  the standard tier, held about a third of its unlockable bytes. Sort by bytes
  across look-alikes per instruction to write, not by size or by address.
- **Test a draft where it will live, next to the drafts already accepted.**
  The batch keeps a full copy of each changed file, so a clash between two
  workers appears when the second one submits and is fixed by its author.
- **One exact trial proves the whole stage program**, because the trial compares
  the linked output, not just the function. A draft that would disturb an
  already matched neighbour is refused on the spot.

**More compiler habits, from the second round of workers**

- A frame 8 bytes too small: add an unused local such as `s32 unused[2];`. A
  single unused `s8` does the same.
- `__builtin_abs(x)` gives `bgez; nop; negu`.
- `a = b = x;` avoids a reload that two assignments cause.
- `x - 2 - (rand() & 1)` is regrouped. `(u16)(x - 2) - (rand() & 1)` is not.
- For `addu v0,s1,v0` before each use, give `work + i * 8` its own local per use.
- `s32 v; v = -(s16)v;` keeps the `sll/sra` pair.
- `p = (*pp)++` gives the extra `move` that `p = *pp; (*pp)++;` does not.
- Linking a drawing primitive into a list wants a struct with a 24-bit
  bitfield for the address. Masks and shifts reload the list pointer.
- A data symbol 4 bytes off from the one in the listing is a field of a struct
  that starts lower. One struct declaration covers both.


## 2026-12-25 — PAIRED ROUND PLUS SEVENTEEN BACKGROUND WORKERS: WHAT TO WRITE WHEN A DRAFT IS A FEW INSTRUCTIONS OFF

The round itself (870 functions, commit `16a2ae4`) and how it was run are in
`docs/PLAYBOOK.md`. This section is the compiler side. Every line was needed by
at least one function that then matched exactly. Look up what your difference
list shows before trying anything else. All of it is GCC 2.7.2 at `-O2 -G0`.

**Declarations. The main cause of a failed submit, not the code.**

- A draft is pasted at the stub's line. Its declarations must agree with every
  declaration of the same name in the file, **below the stub as well as above
  it**, and in the headers. A clash below still reports `conflicting types`.
- When the file declares a name with a type you do not want, keep the file's
  type and convert where you use it: `*(s8 *)&D_800C1B60`, `(u8 *)&Player_work`,
  `((s32 (*)(void *, void *, s32, s32))func_80031BEC)(...)`.
- `conflicting types` on the function you are defining only means the retried
  trial was not exact. The tool rewrites an earlier one-line declaration of
  your function by itself, but keeps that change only for an exact draft. So
  first define it exactly as the file declares it, for example
  `M2C_UNK f(void *arg)` with `#define work ((u8 *)arg)` above it, read the
  difference list, get the body exact, then submit the clean signature.
- A caller already in the file that calls you with no arguments
  (`M2C_UNK f();` then `f();`) needs an old-style definition:
  `M2C_UNK f(work) u8 *work; { ... }`.
- A caller that uses your result (`return f(x);`) needs you to stay
  value-returning. Define it `s32` and write no `return` statement.
- A branch delay slot filled with a write to the return register near the end
  means the function is `void`. A function that returns a value keeps that
  register busy and changes the last branch.
- A parameter prototyped `s16` narrows what you pass. When the original
  computes the value at full width, compute it into an `s32` local first.
- A copy to a look-alike fails when the other file lacks a type or declares a
  symbol another way. Write a draft for one of the listed ones against that
  file's declarations. It is copied to the rest of the group. Type-only headers
  such as `stage_effect_vec.h` are safe to include anywhere. A header that
  declares functions is not.

**The right instructions in the wrong registers.**

- Two pointers set up side by side come out in the wrong registers whatever
  order you assign them. Declare them with their initial values at the top, in
  the order the original numbers its saved registers:
  `u8 *body = actor + 0x308; s16 *pos = (s16 *)(actor + 0x14);`.
- Saved-register copies of the arguments out of order (the fourth saved before
  the first three): the parameters copied late are narrow (`s16`, `u8`), the
  early one is `s32`.
- A value set in both arms of an `if` gets a different register from one
  declared separately inside each arm. Two locals giving the wrong scratch
  register: try one variable for both.
- A value stored to two places and then used: the chained form
  `to = *b = *a = EXPR;` gives a register copy that separate statements do
  not. Try the chain orders early.
- An extra saved register from naming one struct global's fields several
  times: separate scalar externs for the fields avoid it.
- A flag computed with a compare, copied to a saved register and tested later:
  make it an `s8` tested directly. `u8` adds a mask and `s32` loses the copy.
- To keep `work + 0x88` and that plus 4 in two registers when the compiler
  folds them into one: `self = work; do { stores } while (0); work = self;
  matrix = base + 4;`. The loop must not end right after an `if`.
- Result in the return register with temporaries in the other one, as in a box
  test: `if (A && B && ...) return 1; return 0;`. An accumulator or
  `return A && B;` does not do it. `(u16)` bounds give the register copy of
  the argument.
- Use the parameter itself when the original has no copy of it in a local.
- A 16-bit local passed to `rsin` or `rcos` and kept for later is `s16`, not
  `s32`, when the original holds it in the argument register up to the call.

**The right instructions in the wrong order.**

- Source order decides load order. `(A + C) + B` comes out as `A + (B + C)`.
- A load the original does before some stores: read it into its own local
  just before them.
- A load the original keeps after some byte stores to globals: declare those
  bytes as fields of one struct. The compiler moves a table read above scalar
  stores but not above struct-field stores. A read through a cast,
  `*(u16 *)&actor->rot.y`, also stays where it is.
- A pointer the original reads again after a store, or a load it will not
  move above a store: keep the address in one function-level pointer variable
  that is assigned again later (`timer = &A.frame; (*timer)++; ...
  timer = &B.frame;`). The compiler can then no longer prove the two apart.
  Also swap the two independent statements next to it.
- A store to a stack array stays after a load through a pointer that comes
  before it in the source. So `heading = *(s16 *)(work + 0x30); matrix[0] =
  0x1000;` puts that store last before the call.
- Only the order or the registers of constants differ: move whole independent
  stores in the source, first into natural x, y, z field order. The order of
  stores in the output is not the order in the source.
- Two sums built in step come out that way only as four statements:
  `a = p * q; b = p * r; a += s * t; b += s * u;`.
- `do { x = ...; } while (0);` is a scheduling barrier. Constants stay below it.
- An address held in a register for a read-modify-write comes from a local
  pointer assigned just before its use.

**Branches, returns and loops.**

- `x = c ? A : B;` loads B first and overwrites it. For a branch and a jump
  around two loads write `if/else` with the store in both arms.
- An early `return 0` the original keeps inline near the top
  (`bnez; j end; move v0,zero`): write the body first,
  `if (p != NULL) { ...; return p; } return 0;`, with one pointer variable and
  no `result` copy. `if (p == NULL) return 0;` moves that exit to the end.
- Several `return 0;` and `return 1;` tails the original shares: one
  `goto none;` exit.
- A register copy before a call, or a table address loaded late, that you
  lose: repeat the shared tail in both arms (`x = K; flag = v;` in each). The
  compiler merges the copies late.
- Two similar range tests that get merged: write one as `> K` with `goto` and
  the other as `<= K`. The opposite branch sense stops the merge. Two opposite
  clamps that share one compare: write both plainly, one per arm.
- A two-case `switch` that tests case 1 first needs an empty `case 2: break;`.
  A compare order that is off elsewhere: an extra empty case such as
  `case 0xFF: break;` moves the root of the compare tree.
- `do { ... } while (--i >= 0);` and a `for` loop give different delay slots.

**Arithmetic and constants.**

- A signed 16-bit read used in 32-bit arithmetic (`lh` where you get `lhu`):
  read it into an `s32` local first. An `s16` local passed on to an `s16`
  parameter is narrowed a second time (`sll; sra`).
- `lh; sra 5` where you get `lhu; sll 16; sra 21`: write `(x * 0x80) >> 12`,
  not `x >> 5`.
- Colour words built with OR: the grouping decides the order of the `or`s.
  Forms that have each matched: `K | (hi << 16) | (mid << 8) | lo`,
  `((hi << 16) | K | (mid << 8)) | lo`, `(lo | K | (mid << 8)) | (hi << 16)`.
  Try them before anything else. Three `u8` locals for the parts fix the
  register order.
- An OR with a register that holds zero is dropped. Regroup as
  `((v << 8) | K) | u`.
- Table symbols a few bytes apart indexed by the same scaled index are one
  record struct. Declare the real layout and index it. But a symbol that sits
  inside another table, such as hold times stored after the frames, is
  declared on its own (`extern u8 D_xxx[];`), not reached by an offset index.
- The size of a local array sets the frame. A frame 8 bytes too large or too
  small with the right code is a local array of the wrong length.

**When nothing above fits.**

- Read the compiler's own dumps. Run `bin/cc1-27` on a scratch copy of the
  draft outside the checkout. On the hard ones this is cheaper than guessing
  from submit differences. The second-pass worker that did it landed 11 of 11.
- Known dead end: a call's first argument register set up twice in one
  function while the original still reads through the saved register after
  the copy. No statement order fixes it. Defer it.
- Arithmetic on a `double` constant calls the soft-float helpers at
  0x80069xxx. The stage files lack their linker names. Defer it and say so.
- A miss of exactly one leading or trailing `nop`, or a function that falls
  through into the next, is a wrong function boundary. No draft fixes it.
- A listing that sets the stack pointer or uses a `break` is hand-written
  assembly. The one exception met so far: the SDK's `pollhost()`, which is
  `break 1024` inside ordinary C.

**About the work itself.**

- **Reasoning beat variation, measured.** One worker sent 1,714 scripted
  variants of ST15/func_8010009C through `./mml submit` and none was exact.
  The second-pass worker read the compiler's own dumps and recorded it after
  one failed submit. Of 611 hand-written drafts that ended exact, 95% got
  there within six failed drafts and 99% within twenty, while the eleven cases
  that went past twenty used two thirds of all failed submits. `submit` now
  stops a worker at 20 failed drafts of one function.
- **A second pass on parked functions is the best value in the round.** A
  strong model given the parked draft, the note and these lessons landed 27
  of 28. Write the parking note for that reader: one specific sentence on
  what differs and what was ruled out.
- **A recorded draft cannot be replaced.** If you generate variants by
  script, every variant must already carry the function's comment.
- **`pair status` marks a group exact when its first function is recorded.**
  Look-alike copies can still have failed. Three groups in this round had 18
  missing copies behind an "exact" row.
- **Old-style parameter lines belong indented.** The merge once dropped an
  unindented `u8 *actor;` as a repeated declaration. That is fixed, with a
  test, but indented lines were never at risk.

## 2026-12-26 — A STAGE C FILE OWNS THE JUMP TABLES OF ITS FUNCTIONS: A SWITCH IS AN ORDINARY TARGET NOW

CORRECTION 2026-12-25: this section was written on 2026-12-25. The date in its title is a day ahead.

**What was blocked.** Every stage function with a `switch`: 299 leaders and 132
look-alike copies in the queue at 9776e5a. The jump tables of a stage program sit in
read-only data ahead of the code, in the order of the functions that use them. They
were all in one assembly data file. Write one function in C and the compiler emits its
table into the C file's own data, somewhere else, and every later table moves. Each
earlier switch match had needed its own change to the stage layout.

**What changed.** One layout for all of them (`tools/verify/stage_rodata.py`):

- Each C file owns the whole run of tables of its functions (`.rodata` lines in the
  stage yaml, written by `./mml switches --own`).
- Before every build, an unmatched function gets its tables written at the top of its
  own listing. A stub and a C function therefore put their tables in the same place,
  in source order, and replacing one by the other needs no layout change.
- `tools/patchasm.py` sends the compiler's `.rdata` through an assembler macro,
  `rodata_here`. `RODATA_FILE(01);` in the source redefines it, so that the tables
  below go to a section of their own. That is how one of our files holds several
  files of the original program, each 8-aligned from its own start (the rule in the
  2026-12-25 jump-table section above). The linker script gets
  `SORT_BY_NAME(.rodata*)` for each C file.
- `RODATA_WORDS(D_..., "...");` holds words between two tables that no listing
  accounts for. They are constants of functions not yet in C, or padding.

**How it was proven.** In a throwaway tree, all 36 stage programs were rebuilt after
the change and each was byte-identical. Then stubs were replaced by hand-written C:
twelve switch functions, eleven exact on the first draft, each with the whole program
identical. `./mml verify` agrees.

**What to write for a switch function.** All from those twelve:

- A plain `switch` on the byte or word the listing loads before `sltiu`. The number
  in `sltiu` is the highest case plus one.
- **The last entries need their cases.** A table of six entries whose entries 4 and 5
  point at the end of the switch is `case 4: case 5: break;`. Leave them out and the
  table is shorter, the bound in `sltiu` changes and the trial says CHECK LAYOUT.
- Entries in the middle that point at the end need nothing. They are the default.
- **Bodies come out in the order of the source.** If the listing has case 5 first and
  case 0 last, write them in that order (ST04/func_80106A24).
- **Write each case in full.** Repeat the call and the stores in every case. The
  compiler joins equal endings itself. The shared tail in the listing, reached by a
  `j` from each case, is that joining, not a `goto` in the source.
- A body that runs into the next with no `j` is a fall through.
- A value set before the switch and returned after it (`s32 message = 0;`) is what
  an early `addu $s0, $zero, $zero` means.
- Inside a case, the arm of an `if` that the listing puts last is the `else`. When the
  listing branches away on non-zero and has that arm at the end, write
  `if (!test) { A } else { B }` (ST04/func_801053BC).

**Limits and traps.**

- Not the main executable. There a C file's table still needs its own data piece.
- A header whose inline function has initialized local arrays writes those bytes where
  it is first included. In a file with tables it must be included right above the
  function that uses it, not at the top. `./mml switches --own` moved
  `stage_effect_init.h` down in 13 files for this reason. Leave it there.
- String and array constants of a C function are written just before its tables, as
  the original compiler did. If a trial says CHECK LAYOUT and the table has the right
  length, look for a constant the draft adds or lacks.
- After new C files are made in a stage, run `./mml switches --own` again. Until
  then their switch functions report CHECK LAYOUT.
- A C file that already has `RODATA_FILE` marks and gains tables outside its piece is
  refused by the command and must be laid out by hand.

**The general lesson.** 431 queue rows had one cause. It was found by asking what a
whole tier had in common, and removed by changing the layout once. Before working
down a tier function by function, check whether its reason column is one reason.

## 2026-12-25 — THE FIRST 43 SWITCH FUNCTIONS IN C, AND TWO WAYS TO ASK THE COMPILER INSTEAD OF GUESSING

**Result.** Batch `sw1`, verified at 6ead415: 43 distinct switch functions, 49
locations, 11,348 bytes. 21 written by hand, 27 copied to look-alikes, 1 from the
machine pass. `./mml batch status sw1` counted 30 drafts submitted for the 21 exact.
The machine pass over the whole hard tier landed 1 of 554. A machine draft of a switch
function is something to read, not something that lands.

**A local variable the original did not have moves loads and stores.** ST04/func_801094D8
fills a matrix with eight stores and then calls a function with a value read from the
same object. Seven hand drafts all came out ten instructions off: the read sat below
the first three stores instead of above all of them, in the wrong register. Every one
of those drafts had `matrix = part->matrix;` and passed `matrix` to the two calls. The
exact form has no such local. It writes `part->matrix` at each use, and the compiler
keeps it in a saved register by itself.

Why, from the compiler's own record of its passes: before registers are chosen, the
first scheduling pass moves every instruction that sets a variable which is assigned
once in the whole function down to just above its first use. A local pointer is such a
variable. Moving it changes which values are alive at the same time, and with that
their registers and the order of everything nearby.

- When a read or an address calculation sits on the wrong side of a run of stores,
  first remove locals that only hold an expression. Write the expression at each use.
- The opposite also holds. A local assigned in two places is left where the source
  put it.
- `./mml refine` could not find this. It reorders stores and moves declarations. In
  300 trials it went from 10 differing instructions to 8.

**A global whose address the original holds in a register.** The listing has
`lui`/`addiu` once and then `lb 0($a1)` twice. The global must be read as part of an
array or a struct. Reading a plain scalar, with any cast, gives `lb SYMBOL` each time.

- No declaration of it above in the file: declare it inside the function as an array
  and read element 0 (`extern s8 D_800C1B60[];`, ST00/func_80111718).
- The file already declares it as a scalar of another type: read it through a
  one-member struct, `((AreaByte *)&D_800C1B60)->number`, with
  `typedef struct { s8 number; } AreaByte;` in the draft (ST09/func_801178B4).
  This is why a copy of an exact draft can fail to compile in the look-alike's file.
  `submit` lists those. Write them from the brief's declaration lists.

**Sweep source shapes by script before a tenth hand attempt.** `./mml try FN
--archive STxx --draft FILE` takes under a second and prints the number of differing
instructions. For func_801094D8 a short script wrote 125 drafts from four choices
(a local for the value or not, of which type, read at which point, a local for the
pointer or not), tried each and sorted by that number. It took 70 seconds and seven
of the 125 were exact. Choose the axes from what the diff shows. This is a search
over a few named choices, not blind variation.

**Ask the compiler directly: `./mml lab FILE.c`.** It compiles one small C file that
stands on its own, with the real flags, and prints the assembly. Nothing is linked
or recorded and it takes milliseconds. Use it for "does form A or form B make the
compiler do X". The struct rule above came from seven forms tried in one command.
`./mml lab FILE.c --passes DIR` also keeps the compiler's record of every pass and
prints the instruction order after each scheduling pass. That record is how the
rule about single-assignment locals was found, after reasoning about it had failed.

**More habits for switch functions**, on top of the list in the section above:

- When two case bodies differ only in a sign or a constant, write each one out. A
  copy to a mirrored look-alike fails on exactly those constants
  (ST1A/func_80124BE4 and func_80124CBC).
- A value read before the switch and used in several cases is one local read at the
  top (`u8 *other = D_80138038[0];`, ST05/func_8010573C).
- Sparse case numbers (0, 9, 14, 19, 20, 26, 29) are still one plain switch. The
  table has 30 entries and the gaps point at the end.


## 2026-12-26 — THE SPLIT ROUND: WHAT THIRTEEN LONG FUNCTIONS AND 800 SHORT ONES TAUGHT

Batch `split1`, verified at `d61cc90`. Twelve mid-model workers took short
functions, two strong-model workers took what those parked, and the lead took
thirteen families of 114 to 581 instructions. The figures are in
docs/PLAYBOOK.md. This section is what to write. Each rule names the function
it was proved on.

**Long functions are mostly exact on the first or second draft when they are
written the plain way.** Seven of the thirteen needed at most two drafts. What
"plain" means for this compiler:

- **Typed struct views, not raw offsets.** `PlayerHold *player = (PlayerHold
  *)&Player_work;` and named fields. Raw `u8 *` offsets change the order of
  loads and stores and the length (ST03/func_80110E88). The compiler may move a
  load above a store to a struct field or an array element. It will not move it
  above a store through a cast such as `*(s16 *)(actor + 0xB0)`
  (ST09/func_8010D5C0, written as `((s16 *)actor)[0xB0 / 2]`).
- **Follow the base register of each access.** When the listing reaches one
  structure as `0xCA(s4)` in one place and `0x6(s6)` in another, write
  `actor->body.flags` in the first place and `body->flags` in the second
  (ST09/func_8010B084, ST03/func_8010EC54).
- **Write every arm out in full.** When arms of a switch end alike, the
  original wrote the shared statements in each arm. The compiler folds the
  copies, and which copy it keeps sets the order of the code. An earlier copy
  is replaced by a jump into the last one. After that, arms that have become
  alike are folded into the first of them. A shared end written once, a fall
  through, or a `goto` gives another order (ST00/func_8010F9F4,
  ST03/func_80111524, ST03/func_8010EC54, ST05/func_801283B0 with 42 cases
  exact on the second draft).
- **A case label may sit inside another case.** In ST03/func_8010EC54 case 2
  falls into case 3, and case 15 has its own copy of the same countdown. One
  copy shared by a fall from 15 into 3 moved two instructions. A third copy in
  case 2 moved a pointer to another register: every extra use of a variable
  raises its claim on the low saved registers.
- **Statement order is visible.** The order of stores to different fields
  follows the source unless a load is in the way. Try the listing's order
  first, then swap neighbours. ST05/func_80126990 needed its first five
  statements in one of eight orders. A script tried all eight in ten seconds.
- **One variable read once.** A field used in three products is one local read
  before them (`speed = shot->speed;`). Reading the field in each product gives
  three loads, because every store through a pointer makes the compiler forget
  what it loaded (ST06/func_8011B998). The opposite case is in the section
  above: a local that only names an expression moves loads the wrong way.
- **Two instructions on one register are two statements on one variable.**
  `lbu a1; andi a1,a1,0x1f` is `n = watch->object; n &= 0x1F;`
  (ST00/func_80111810, the last of 41 register differences).
- **A register that seems unrelated to its use is a variable used twice.** One
  `n` was first a coordinate and later a bit number. One `obj` held an earlier
  value and then a call result (`obj = (u8 *)before; ...; obj = found;`).
- **Narrow locals cost stack.** An `s8` or `s16` local that is also used as a
  whole number takes 8 bytes of frame and gives the `lb v1; move a2,v1` copy.
  A draft that needs `s32 unused[N]` to reach the frame size is probably
  missing such locals. Take the dummy out before trying narrow types
  (ST00/func_80106B10, ST09/func_8010DD90). `(u8)item` at a call gives the
  copy. `item & 0xFF` does not.
- **Neighbouring tests fold.** `a == 2 || a == 3` becomes one range test.
  `actor->step == 0 && actor->stage == 6` on neighbouring bytes becomes one
  word load and a mask, but only with struct fields and one `&&`, not nested
  `if`s.
- **The first block in the listing is the `if` block.** When the original lays
  the "else" body first, turn the condition round.
- **`x * 10 / 10` in one expression is cancelled.** The original has both.
  Write two statements.
- **An if-chain on a byte field** gives `lbu; andi` and a row of `bne`. A
  switch gives a compare tree. With two case values the compiler tests them in
  order. A third label beside `default` (`case 2: default:`) gives the
  three-way tree (ST05/func_80126990).
- **Absolute value** as `(x) < 0 ? -(x) : (x)` carries the following shift into
  each arm. `__builtin_abs` does not (ST00/func_8010FDD4).
- **Pointer loops.** `for (p = list; p->object != 0xFF; p++)` gives the second
  walking pointer. An index loop gives a counter and a bigger frame.

**When only two registers are swapped.** Found by the second pass on functions
the first pass had parked:

- Wrap one use of the value that should get the lower register in
  `do { } while (0);`. The extra loop weight moves it up. Nest it twice if once
  is not enough (ST05/func_80106098, ST00/func_80105DEC).
- Or reuse one local for several values (ST00/func_80112568: one `word` holds a
  colour, then two position words), or split one into two (ST00/func_8011085C).
- A constant kept in a register across stores is a local of the narrow type
  that is assigned twice (ST02/func_801015B0: `s8` holding 3, later -3).
- A pointer the compiler folds back to its symbol after a join: make the call
  in both arms, `if (area == 0xB) f(7); else f(2);` (ST0B/func_80118B38).
- `addu v0,a1,v0` against `addu v0,v0,a1` on a table read: index an array
  inside a struct through the pointer, or write `*(u8 *)(idx + (s32)table)`.

**Smaller habits from the short functions**, each seen at least twice:

- A real instruction in a delay slot where the draft has `nop`: the function is
  `void`. A value-returning function keeps `v0` busy.
- An empty `case 2: break;` changes the compare tree or the jump table.
- `if (*(s16 *)p) { *(s16 *)p -= 1; }` on memory for counters.
- `v[2] = v[1] = v[0] = K;` for one constant stored three times.
- `a - b >= 0 ? a - b > K : b - a > K` for a distance test without a local.
- `*(u8 *)&D = 0x82` when the listing has `li 130` and the global is signed.
- `(u16)(x * 4) >> 6` for `sll 18; srl 22`.
- Leaving a callee undeclared, or casting it to an `s32`-returning type,
  removes an `sll/sra` after the call.
- Old-style definitions (`f(a) s16 a; { ... }`) when a prototype with a narrow
  parameter cannot be made to agree with the file.

**Look-alikes in files that declare things differently.** Nine of the
thirteen families had copies that did not compile in the other file. One
recipe fixed every one, by script, from the brief's three declaration lists:

- A name under "Already declared": do not declare it. Call through a cast of
  the function, `((s32 (*)(void *))func_8004B414)(actor)`. Read data through a
  cast of its address, `*(s32 *)&Moji_flag`.
- A name under "Declared further down": declare it with empty brackets and the
  right return type, `s32 func_801093EC();`. That agrees with any later
  prototype of pointers and whole numbers. Then call through a cast.
- A name under "Not declared yet": declare it in full.
- Give the draft's own types the function's address in their names.

Try each generated draft with `./mml try` before `submit`. A failed submit
counts against the limit of twenty.

**Do not define a function under another name.** Two workers got round a
clash with `void body(u8 *a) asm("func_X");`. It matches, and the function
then has no definition under its own name. The merge renamed ten of them and
corrected the earlier declarations. The cause was that `submit` could not
change an earlier `M2C_UNK f();` when a caller was written `f();`. It can now
(docs/PLAYBOOK.md, "Split round"). The same goes for `register ... asm("$6")`:
it is not source.

**This build of the compiler writes `double` constants wrongly.**
`-233016.888918016` comes out as `.word 0x1c810c7c, 0`. A function with
floating-point arithmetic cannot match until that is fixed in `bin/cc1-27` or
worked round in the pipeline. ST02/func_801020B0 is parked for this reason.
Its only matching draft passed the constant's bits in a pinned register, and
that is not source. The helpers it calls are the compiler's own
(`func_80069630` converts a whole number to a double, `func_80069038`
multiplies, `func_80069530` converts back).

CORRECTION 2026-12-26, fourth split round: `func_80069038` adds. It does not
multiply. And this no longer blocks a function: ST02/func_801020B0 and three
more matched with explicit calls of these helpers and each constant given as a
`long long`, with no pinned register. See "Source that leaves no instructions"
and "Still open after this round" in the fourth-round section below.

## 2026-12-26 — SECOND SPLIT ROUND: A LOOK-UP TABLE FROM WHAT THE LISTING SHOWS TO WHAT TO WRITE

Batch `split2`, verified at `3818f61`. 795 distinct functions, 1,022
locations. The figures are in docs/PLAYBOOK.md ("Second split round"). This
section is arranged by what the difference list shows. Each line names the
function it was proved on. Lines marked (lead) came from the lead's 21
families, the others from the worker named.

**Start here: write the draft so that it fits every copy.** Own struct types
with the function's address as a suffix (`Actor_80109664`). Every call through
a function-pointer cast (`((s32 (*)(void *))func_8004B414)(actor)`). Data
through a cast of the symbol's address (`*(u16 *)&D_800B5206`). Macros
undefined after the function. Such a draft does not depend on what the file
declares, so `./mml twins` can fit it to every look-alike. The exceptions are
in the two groups on tables and globals below, where the plain declaration is
what matches.

### Which register a value is in

- **A value used in one stretch of straight code and a value used across
  branches are allotted registers at different times.** The first call's result
  sat in `s0` in the original and in `s2` in the draft, with four other saved
  registers moved. The draft reused that variable for an unrelated result in
  another branch. Give each value its own variable: `turn` for the first,
  `hit` for the later one (lead, ST0A/func_801099DC).
- **Values in one register in the listing are one variable. Values in
  different registers are different variables.** One `person` reused for the
  pointer loaded at the top and the later reloads (p9, ST03/func_80103578; p13,
  ST03/func_80102DBC). The other way round, `squareX` and `squareZ` instead of
  one `square` set twice: the reused one is allotted its register first and
  takes the lower one (lead, ST05/func_8012A3A8).
- **Order of the pointer initialisations at the top sets the order of the
  first instructions and of the saved registers.** The last one initialised
  sits next to the first load. Try both orders (lead, ST03/func_8010F474; p11,
  ST00/func_80109F6C: `work` before `player`). The same for counters: declare
  and zero the Z count before the X count (p9, ST09/func_8010F51C).
- **A pointer declared inside each block, not once for the function.** `a0`
  and `v1` were swapped in two like blocks (p12, ST00/func_80109180). A second
  pointer to the same thing in an inner block, `Actor *door = actor;`, when the
  last stores go through another register than the first ones (p11,
  ST0E/func_80109DEC).
- **`#define actor ((Actor *)arg)` instead of a typed local copy** when the
  local copy adds a saved register or the first loads go through `a0` (p6,
  ST03/func_8010E820; p12, ST05/func_8012CFDC).
- **Two registers swapped and nothing else:** `do { mine->gap = n; } while
  (0);` round one use (p8, ST05/func_8012A16C). `do { height = theirs->height;
  } while (0);` followed by the compare puts two loads in the other order
  (same function). `do { ceiling = ground - 0x190; } while (0);` with one `s16
  ground` swaps `a0` and `a1` (w12).
- **Operand order.** `addu v0,s1,v0` against `addu v0,v0,s1` is the order in
  the source: `(work->turn + angle)` (p10, ST09/func_80106FCC). `if (work->rise
  > work->top)` and `top < rise` put the two loads in different registers
  (lead, ST03/func_801125F8). In a range test put the player's angle on the
  left of the first compare (p11, ST0E/func_8010A2A4).
- **Many wrong registers near the top can come from one operand far below.**
  The original was `((b * b) >> 7) - b + 0x400`. The draft had `speed - ((b *
  b) >> 7) + 0x400`, and its temporary took `v1` while another value was alive.
  Check the operand order of every `subu` first (p8, ST05/func_801214A0).
- **A result reused as its own input:** `brake = actor->speed; brake = ((brake
  * ((brake >> 4) + 6)) >> 4) + 0x180;` keeps the speed in `a0` (same
  function).
- **A small local of the right width.** `s16 side` loaded from a byte field
  gives `lbu s1` and a `move v1,s1` before each compare. `u8 side` gives `andi
  v1,s1,0xff` and `s32 side` compares `s1` itself (lead, ST05/func_8012A3A8).
  An `s32` local with `(s16)` at each use removes a `move v1,v0` that an `s16`
  local adds after a call (p9, ST09/func_8010E480). Two `s16` locals for two
  turn results that are multiplied and tested as 16-bit (lead,
  ST0A/func_801099DC).
- **A yes or no value that shares its register with the value tested, zeroed
  in the delay slot:** write the zero arm first. `if (player->holding == 0) {
  held = 0; } else { held = player->held == actor; } if (!held) {`. With `&&`
  the result is in `v1`. With the compare first there is a `j` (lead,
  ST0A/func_80109664).

### Through which pointer a field is reached

- **`work->field`, with `work = &actor->work` set at the top, comes out as
  `OFFSET(actor)` on the first straight path from the entry and as
  `OFFSET(work)` after a join.** Compare-tree cases reached by one branch count
  as the straight path. A jump-table case, a `default` and everything after an
  if/else count as after a join. Write `work->field` everywhere. To force the
  work register, move the statement behind a join (p5, ST09/func_8010F780).
- **"Zero unless" decides whether what follows is a join.** `body = 0; if
  (!(state & 8)) { body = aim(); ... }` and `if (!(state & 8)) { body = aim();
  ... } else { body = 0; }` give the same instructions for the block. After
  the first form the compiler still knows `work` is `actor + 0x2E8` and writes
  `0x32C(actor)`. After the second it writes `0x44(work)`. The label after an
  `if` with no `else` has one way in, and the compiler carries what it knows
  across it (lead, ST0A/func_801099DC).
- **Follow the base register.** One pointer for each vector, `fixed =
  &place->fixed; fixed->x += dx; fixed->z += dz;`, where the listing has x
  through a register and z through its own symbol (p12, ST0B/func_80112004).
  `pos = &actor->pos;` as its own statement at the start of a case gives the
  saved copy the later calls use (lead, ST00/func_80103B58).
- **No pointer at all:** `work->legs[work->leg].field` at each use where the
  listing has `addu a2,v0,v1` (p9, ST00/func_801087D0). A new object reached
  through `work->shot` at every use (p10, ST09/func_801017F0).
- **The element pointer assigned inside the loop,** `spark =
  &jets->sparks[i][j];`. A row pointer set before the loop gives the wrong
  order, and indexing at each use comes out one instruction short (p10,
  ST0A/func_80108794; p13, ST0A/func_80108958 with `slot = (Slot *)(arg1 + ((i
  << 7) + 0x14) + (j << 4))`).
- **Index, do not walk.** `props[n]` with `n++` where the listing has `addu
  at,s4,at` after `move s4,v0`. The compiler makes the walking pointer itself
  (p9, ST09/func_8011A09C). `(cells + (x - left))[(y - top) * width]` gives the
  order of that sum (same function).

### Tables and globals

- **A table read as `lui at; addu at,at,idx; lw lo(at)` is a typed array
  declared plainly,** `extern void (*D_801161A0[])();` or
  `D_8015C008[cell].value`, declared inside the body when the file has it with
  another type. Any cast puts the base in a register (lead; p9,
  ST09/func_8011A09C).
- **A global pointer reloaded after each store, or not reloaded where the
  listing reloads it:** three forms, three results. Plain scalar externs merge
  the reloads. Array indexing, `((T **)D_8011CB30)[5]`, keeps the entry's
  address in a register. Fields of a struct laid over the table,
  `((Cast *)D_8011CB30)->target->angle`, reload each time (p12,
  ST03/func_8010263C). Declared as an array of pointers and read as `[0]`
  keeps three reloads behind the stores (p9, ST03/func_80102224). Declare
  scalar pointer globals with their real type inside the body instead of
  casting their address (p13, ST03/func_80102DBC).
- **One global held in a register:** read it through a one-member struct cast,
  `((Request *)&D_800C356C)->mode` (p10, ST0B/func_80118D40). A byte store that
  must stay before the next table load: `((Flag *)&D_800B55FE)->on = 1` (p13,
  ST0A/func_8010037C).
- **Two symbols one byte apart are one record:** `T[0].a` and `T[i].b` (w9).
  Two neighbouring `s8` fields compared together fold into one halfword load
  only when the struct has 2-byte alignment, so give it an `s16` member (p11,
  ST0E/func_8010A2A4).
- **A byte offset computed once for three arguments:** `n = i * 8 + (kind & 3)
  * 32;` read as `(*(Vec *)(n + (u8 *)TABLE)).x` (p8, ST03/func_801107FC).
  `(Node *)(index * sizeof(Node) + (s32)path)` for `sll a0; addu a0,a0,v0`
  (p8, ST05/func_801214A0).

### Order of loads and stores

- **The order of two stores to different fields is the order in the source,
  and it is often not the order you would guess.** `work->rest = table[...];
  work->flags |= 1;` (lead, ST00/func_80102FC0). `work->timer = ...;
  work->flags |= 8;` (lead, ST00/func_8010388C). The table statement before
  `work->flags &= ~0x20` (p10, ST00/func_80105974). Bytes first, then
  halfwords (p6). `leap->flags &= 0xFFF7` straight after three halfword stores
  and before the byte stores (p12, ST03/func_80106BBC). `actor->routine++`
  last, just before the call (p11, ST03/func_8010C560).
- **Read a table byte right after storing the table pointer:** `work->steps =
  D; work->timer = work->steps[0]; work->count = 7;`. With the count store in
  between, the pointer is reloaded (lead, ST00/func_8010388C).
- **Two `lhu` of one field:** `p->before = p->life; p->life -= damage;` (lead,
  ST00/func_801041B0; p12, ST1A/func_801101F4).
- **`sb v0,AC; lbu a1,AC; sb v0,AD`** is `actor->shown = actor->action = K;
  f(actor, actor->action, 0);` (p8, ST1A/func_80110778). `a = b = v;` stores b,
  then a.
- **A store and a call inside `do { } while (0);`, with the value computed
  before it,** keeps the call's argument set-up out of a load delay slot
  (lead, ST05/func_8010A9EC).
- **An extra copy after a call:** `fixed.y = (pos.y = ground(actor)) << 16`
  (p9, ST00/func_801087D0).
- **Argument order in a call sets the stack slots of two constants:** `color |
  0x4880000, 0x800000, 0` (p12, ST09/func_80100DF4).
- **Locals and spilled values are laid out on the stack in declaration order,
  from low addresses up** (lead; p9, ST09/func_8011A09C).

### Branches and shared code

- **A statement written in both arms of an if/else is folded into one after
  scheduling. One copy written after the join is scheduled in among the stores
  that follow.** Where the listing has the instruction once, after both arms'
  own code, write it in each arm (lead).
- **Calls written in each arm are folded into one call, with the differing
  constant loaded in the branch delay slots.** `Sound_call2(0xA0, &actor->pos)`
  in one arm and `Sound_call2(0xA2, ...)` in the other is what gives `j; li
  a0,0xA2` (lead, ST0A/func_80109664). A whole call written in each arm of a
  speed choice, not a variable for the differing argument (lead,
  ST0A/func_801099DC).
- **Nested if/else whose inner endings look alike are not folded when they
  jump to different labels.** Natural nested source gives the listing's layout
  (lead, ST00/func_801041B0).
- **A constant choice.** `if (stage == 6) next = 0; else next = stage + 2;`
  with two `s32` variables. A `?:` on constants loads the default early. An
  if/else storing a constant in each arm gives `j; li A / li B / store` (lead,
  ST00/func_8010388C). `if (step >= 2) step = 0x10; else step = 0x11;` with
  the store in both arms puts the value in `v0` (p13, ST03/func_80102DBC).
  State 6 or 5 is an if/else with a store in each arm (p9,
  ST03/func_80102224).
- **Plus or minus a constant:** hold it in a variable. `if (d < 0) step = -5;
  else step = 5; x += step;` gives `bgez; li a0,5; li a0,-5`. `+= 5` and `+=
  -5` arms, or a `?:`, give other shapes (lead, ST03/func_801125F8).
- **A shared statement once after the switch, with plain breaks,** where
  copies in each arm would keep `li; sb; j` pairs apart. Both copies of a test
  must have the same form: if only one is inverted, the whole test is folded
  (p11, ST03/func_80105694).
- **The shared call at the end, not in the middle:** `if (!flag) { whole body
  } else { remove(actor); }` instead of an early return (p10,
  ST0E/func_8010C6B4).
- **`a == 0x14 || a == 0x13` became a range test:** write two else-if arms
  with the same store (p11, ST0E/func_80109DEC).
- **Nested switches for a shared exit with signed `slti`:** `switch (action) {
  case 1: switch (phase) { case 4: case 5: case 8: return 1; } break; ... }
  return 0;` (w9).
- **Falling into the next case.** `case 1: if (--timer < 0) { set up } else {
  ...; break; }` runs into case 2 (p10, ST00/func_80105974). Each case falls
  into the next from the if arm and the else arm ends in `break` (p11,
  ST00/func_80109F6C). `goto` to a label at the start of the next case for
  three cases that leave the same way (p10, ST03/func_80101D54; p9,
  ST00/func_801087D0).
- **`switch (x[n]) { case 0: x[n]++;` keeps the state in its register.** `u8
  step = actor[9]; switch (step) { case 0: actor[9] = step + 1;` with an empty
  `case 2:` (w-workers).
- **Empty delay slots after compares:** the function is `void` (p8,
  ST05/func_8012A16C). `li v0,1` in the delay slot of a NULL test can be the
  constant of a store, with the function `void` (p7).

### Arithmetic and widths

- **`|= 0x8000` on an `s16` field gives `li -0x8000; or`. On a `u16` field it
  gives `ori`** (lead, ST09/func_8010CDEC; p11, ST09/func_8010C4A4). `&= ~4` on
  an `s8` flags field gives `li a0,-5; and`, on a `u8` field `andi` (p11,
  ST00/func_80109F6C; p8, ST00/func_80109BD8).
- **`lhu; sra 12` against `lh; sra 16`:** `speedY = (3 - work->timer) << 4`, a
  shift and not `* 0x10`, then pass `actor->speedY * 0x10` (p13,
  ST09/func_80102050; ST03/func_801065F8 with `<< 2`; p8, ST03/func_80106E54
  with `<< 1`). `(x * 0x10) >> 12` for `lh; sra 8` (p6).
- **`lh` kept where a folded expression gives `lhu`:** put the sum in its own
  statement into an `s32` local (lead). `lhu` where the draft has `lh`: the
  field is `u16` (p13, ST09/func_80102B4C).
- **`(u32)-x >> 7` gives `negu; srl`** (lead, ST00/func_8010324C). `(u32)(rsin(a)
  * k) >> 12` for `srl`. A `u32` local with `f <<= 16; f >> 10` (p7).
- **`__builtin_abs(x)` gives `bgez; nop; negu` in place. `((x) < 0 ? -(x) :
  (x))` carries the compare that follows into each arm** (lead,
  ST0C/func_80109974, ST03/func_8010F248).
- **`lb; negu` where `x = -x` gives `lbu`:** `turn *= -1` (p11,
  ST0E/func_8010A2A4).
- **`if (x) x--;`** on an `s16` field gives `lh v0; beqz; move v1,v0; addiu
  v0,v1,-1; sh`. On a `u16` field it gives `lhu; beqz; addiu v0,v0,-1` in the
  delay slot (lead).
- **`s32 count = x - 1; x = count; if ((count << 24) == 0)`** for a byte
  counter tested after its store. `(u16)(angle - 0x10) - ((s8)actor[0xD] <<
  2)`. `((u16 *)p)[off / 2]++`. Store -1 through `*(s8 *)` (w-workers).
- **The box test is two `u32` locals, x and z, computed before the `if`** (p9,
  ST00/func_801087D0).
- **Three field-by-field `s16` copies give three `lhu`/`sh`. Struct assignment
  gives `lwl/lwr`** (lead).
- **Typed `s8` colour fields:** `actor->blue++; actor->color |= 0x8000;` and
  `if (actor->red != 0x10) actor->red += 4;` on the field itself (p7,
  ST09/func_8010C8BC).
- **A scratchpad store through a constant address:** `*(s32 *)0x1F80004C =
  v;`.

### Frame size

- **Check the frame before adding a dummy local.** ST00/func_80102600 needed
  none: the draft's `s32 unused[6]` was the only difference. ST03/func_801125F8
  needed `s32 unused[4]`. ST04/func_801061D8 was closed with `s32 unused[4]`
  and the real local was not found (lead; p9).
- **A frame 16 bytes too small with a lost `lh v0; move v1,v0`:** take the
  local out and write `if (D != 0) { pos.y = D; kind = ...; }` in full in each
  arm (p11, ST0E/func_80109DEC). 8 bytes more with `lh a0; move v1,a0` is an
  `s16` local (p12, ST0B/func_80112004).

### What did not match as source

- Seventeen symbols in the tree, sixteen of them data, carry a second, typed name through `asm`
  (`extern Slot slots[] asm("D_8015C008");`). One was added this round
  (ST06/func_80101A60). They match and they are not what the original wrote.
  Giving those symbols one real type is open work. Do not add more.
- `props = (Prop *)1` in ST09/func_8011A09C is what the listing does. The list
  pointer really starts at 1.

## 2026-12-26 — THIRD SPLIT ROUND: SWITCHES ARE ROUTINE, AND MORE LINES FOR THE LOOK-UP TABLE

Batch `split3`, verified at `57c23d4`. 707 distinct functions, 786 locations,
249,744 bytes. The figures are in docs/PLAYBOOK.md ("Third split round"). Read
this section together with the look-up table of the second split round above:
it adds lines, it does not replace them. Each line names the function it was
proved on and the worker. Everything here is a worker's report of what made
its draft exact; the "why" in a line is the worker's reading unless it says
the pass records were checked.

**Start here.**
- **A function with a jump table is ordinary work now.** 113 of 113 single
  switch functions were exact, 7 of them between 1,500 and 2,700 bytes, and
  about two in three on the first draft that compiled. The form: a plain
  `switch` with every case written in full in listing order, including empty
  `case N: break;` for table entries that do nothing (j1 to j8, b1, b2).
- **Identical case bodies stay written out.** The compiler joins only the
  last statement or two of each case with ONE other case (the first it finds
  with two matching instructions), never whole bodies with their real twin.
  Five cases with the same 27 instructions stay five copies in the listing
  (lead, ST1A/func_8011DE9C; n1, ST17/func_8010A1B4). Stacking labels on one
  body instead changes the use counts and swaps saved registers (j7,
  ST1A/func_8011C870).
- **Try inside the batch with `./mml submit ... --dry`.** It is submit's own
  test in the batch's copy of the file and records nothing. `./mml try`
  builds from the checkout, which lacks what other workers recorded, and that
  difference caused most failed submits of this round ("conflicting types"
  after an exact try) and most "the brief says declared, try says
  undeclared" reports.
- **A name whose declaration you are unsure of goes inside your function
  body.** `extern T D_X;` or `void f();` in the body compiles whatever the
  file declares further down or other workers add (o9, o8, o6, j2, j3, n2).

### Which register a value is in

- **Extra saved register, extra `move` of the argument, first loads through
  `a0`, or two saved registers swapped: reach the argument through a macro.**
  `#define actor ((Actor_X *)arg)` in place of `Actor_X *actor = arg;`, with
  the `#undef` after the function. Reported nine times (h1 ST03/func_8010A914,
  h2 ST04/func_80106F90 and ST00/func_8010C35C, h3 ST09/func_8010BFE4, j3
  ST05/func_8011E334, o6 ST17/func_80104900, o7 ST1B/func_801064E4, n5
  ST1A/func_8011C260, s2).
- **A pointer or constant in `v0` where the listing has `v1` (or the other
  way round) in repeated object blocks.** Two fixes, and which one applies
  shows in the listing. Every block uses the same register: one function-level
  variable reused for all the objects (o7 ST12/func_80100A84, s2, s3, h6
  ST03/func_80104FF4). The registers differ from block to block: a variable
  declared inside each block (j4 ST0A/func_8010162C, o7 ST19/func_80104954, o8
  ST1E/func_8010043C, s1).
- **`s32 turn` declared inside each case** removes an extra `move a0,v0`
  after a call (j5, ST0A/func_8010CE0C).
- **A use that the compiler later deletes still counts.** It counts a
  variable's uses before it folds a load and its sign extension into one
  `lb`. Using the same `s16 age` for an earlier range test and setting it
  again inside raised its priority and put it in the right saved register
  (n4, ST1A/func_8011BDD8, an earlier 12-word miss).
- **`move a1,v1; negu a1,v1` coming out as `negu a1,a1`:** mention the source
  value again after the last use of the result (o5, ST17/func_80113234).
- **A pointer to a global in a scratch register and set up again in each
  case, where the listing keeps it in a saved register:** initialise it in
  its declaration, above the first call (b1, ST0B/func_80116A88). The opposite
  case, `lui/addiu` of a global a few instructions too early: assign it as its
  own statement after the opening struct copies (b1, ST19/func_801158C4).
- **Order of the initialisations at the top**, again: `work` before `player`
  fixed a wrong first-instruction order four more times (j2, j4, j5, n3).

### Through which pointer or address a field is reached

- **A global's address kept in a register across calls or stores:** read it
  through a one-member struct cast, `((Clock *)&D_800C4C58)->frame` (o5, j1
  ST15/func_80100B34, j5 ST15/func_801008BC), or declare it as an array in the
  body and use `[0]` (j5 ST01/func_8010049C, j4 ST1E/func_80100ED4), or
  `s32 *cue = &D_X;` (s1).
- **A store to a global through a register where the listing has `lui at`:**
  reach it as a field at a non-zero offset of the struct below it
  (`D_800B51C4` as `&Player_work + 0x14`) (s2).
- **Negative offsets from a base register are one symbol:** write
  `D_800BBAA8 - 0xC + off` (s4).
- **`lui; ori` of a table base in a saved register beside `D_80164006(s0)`
  loads:** a pointer made from the literal address for the first field,
  `(Rect *)0x80164004 + area`, and the plain symbol array for the others (o6
  ST1E/func_8010011C, o7 ST19/func_801005CC).
- **One field reached through the actor and another through the work
  pointer** is what the source did: write each store through the pointer the
  listing uses (n4, ST1A/func_8010BF50). A field store after an if/else that
  the listing reaches through the work register is ONE store after the
  if/else, not one in each arm (n5, ST17/func_80103108).

### Tables and globals

- **One table read as `lui at; addu at,at,idx` in one place and through a
  register base in another:** the register one is a pointer variable set
  before the loop, the other the plain array (lead, ST1A/func_8011DE9C: `s16
  *table = D_800BBCF8;` beside `D_800BAEB0[n]`). In o6's case a flat `u8 T[]`
  indexed `T[k * 4 + n]` gave the mix and `T[][4]` put the base in a register
  everywhere.
- **`addu` operands the wrong way round on an indexed access.** Make the
  array a member of the actor struct (`actor->joints[n]`), or its elements a
  one-member struct (`struct { s16 life; } armor[4]`), or write the sum
  yourself `((u8 *)(i + (s32)actor))[0x14]` (o5, o8 ST19/func_80104B80, h2
  ST05/func_80129ACC, s1, s2, s4).
- **Several symbols a few bytes apart are one array.** `D_8011C20C` to
  `D_8011C2CC` are elements of `D_8011C204`, walked by an index that starts at
  1, 4, 7, 10 (b1, ST0B/func_80116A88).
- **An 8-byte or 64-byte copy from a read-only constant at the top** is a
  local struct initialised from a global: `Spots spots = D_801000B8;`. Keep
  the file's `RODATA_WORDS` line, which supplies the bytes (j8
  ST0B/func_80101FB4; h1 ST03/func_8010AFC0; h5 ST03/func_801048E0).
- **Register saves mixed in with stores to a local pointer array:** a brace
  initialiser, `zones[5] = {...}` (n5, ST0B/func_80106550).
- **`lui/lhu/sll/or` pairs that pack two halfwords into each argument
  register:** an 8-byte struct of four `s16` passed by value (o9
  ST19/func_80108270, o6 ST19/func_80108DB4, n3 ST19/func_80107DD4).

### Order of loads and stores

- **This compiler moves an independent instruction into the gap after a
  load.** A table address, a constant or the next statement's load can appear
  in the middle of the statement before it. Do not chase it with source
  order first: get types and expression shapes right, and it usually falls
  into place (lead, ST1A/func_8011DE9C, where a loop's table address sits
  between the `lhu` and `addiu` of `count++`).
- **`v0` and `v1` swapped in two neighbouring read-modify-writes:** swap the
  two statements. The usual order is flags first, `step++` last (j1, j2, b2,
  h6 ST10/func_80100E68, h4 ST00/func_80116B28).
- **`lw v0; lw v1; sb v0; sb v1` is one chained assignment,**
  `a->p->kind = a->q[2]->kind = 1;`. It took one function from 373
  differences to 16 (b2, ST06/func_80105D20). Chains also give doubled stores
  in a fixed order: `v[0] = v[2] = v[1] = x;` stores 1, 2, 0 (s2, j7, n5).
- **A load that the compiler moves above earlier stores, or stores that sink
  below a copy:** make the neighbouring stores fields of one struct laid over
  the first global (o7 ST19/func_80111B1C, h3 ST0B/func_8011285C, o9
  ST17/func_8010F0D8), or store through a struct field in place of a scalar
  cast (h5, n3 ST05/func_801137AC, s2, s3). The other direction, a load that
  must NOT move: read through a raw cast (o9 ST19/func_80104D38, n4
  ST1A/func_801066A0).
- **A value loaded after stores that the listing loads before them:** read it
  into a local first (`u16 ground`, `roll`, `dim`, the last call argument)
  (h5 ST00/func_8010B4B0, j6 ST14/func_8010CB98, n3 ST0B/func_8010CEE0, n1
  ST05/func_80118DE0).
- **`do { } while (0);` moves a boundary without new code.** Around a call it
  keeps argument set-up below the stores before it (s3). Between a call and
  the next statement it keeps a `lui` out of the load gap (s4). Around the
  whole body of an `if` it changed two saved pointers (o5,
  ST19/func_8010601C).
- **Two counters stepped side by side:** `life = p->life - 1; p->frame++;
  p->life = life;` with a `u16` local (o9 ST17/func_801064E4, h3
  ST0A/func_80108D90).
- **A position changed by two amounts is two statements:** `x -= 0xC;
  x -= r & 7;`, `f -= 2; f -= r;` (h3, h6 ST0A/func_80108C88, s1). A colour
  word built in three statements on the field itself (n5,
  ST1A/func_8012A374). `hit |= K; hit |= damage;` (b2).

### Branches, switches and shared code

- **Table entries that share the out-of-range path** are `default: case A:
  case B:` on one body (lead, ST1A/func_8011DE9C).
- **A store shared by several arms: once after the switch, or in every arm?**
  Look at how the arms end. Several `j`s after a one-instruction store, with
  `default` entering on the next store in its delay slot: write that next
  store ONCE after the switch (n2, ST0B/func_8010B914 and func_8010D288).
  Every arm ending in its own copy: write it in every arm.
- **Arms merged into one shared `sb`, 12 bytes short, or the arms of the last
  if/else inverted:** write the short case BEFORE the `default` whose arm ends
  the same way (`case 5: routine = 3; break; default: ...`). The earlier copy
  becomes a jump into the later one (h3 ST00/func_8010A9C8, h4
  ST00/func_80107B48).
- **A whole case folded into another, 16 bytes short:** write the test in
  each of those cases with the same sense (n3, ST05/func_80119188).
- **Two labels of a table that share the END of another case**
  (10 jumps into the middle of 20, 11 and 21 share its tail): write two like
  pairs, `case 10: ...; case 11: count++; break;` and `case 20: ...; case 21:
  count++; break;`. The compiler joins them (j2, ST05/func_8012656C).
- **Entry 0 of the table pointing straight at a shared increment at the
  end:** one increment after the switch, `case 0: break;`, and `return` in
  each failed test (j5, ST05/func_80104E08).
- **The compare tree has one test too many or too few:** add or separate
  empty cases. `case 0xFF: break;` moved the tree's start from 0 to 11 (h1
  ST04/func_80100594); `case 2: break;` (s3, s1); two labels on one body for
  `slti; beqz; bltz` (h2 ST04/func_801055F0); `switch (i) { case 1: case 2:
  case 3: }` where `i > 0 && i < 4` folds to one range test (o5); nested
  `if (x != 5) if (x != 6)` for two `beq`s where `&&` gives `addiu -5;
  sltiu 2` (s3); `if (k >= 0) { if (k < 2) ... }` for `bltz; slti` (s3).
- **A sparse choice tested value by value in ascending order** is an else-if
  chain with the call in each arm, not a switch (j8 ST17/func_8010761C, b1
  ST1A/func_80114E90).
- **`beqz`/`bnez` with the two constants the wrong way round:** invert the
  test. `x = side == 0 ? -1 : 1`, `!(flags & 0x400) ? 8 : 0x18` (j8, n2, j2,
  h2). `heading = 0xC00; if (bit) heading = 0x400;` in an `s16` local where
  both `?:` and if/else load the other constant first (n5,
  ST14/func_8010D374).
- **A global loaded twice where the draft loads it once:** `!(flags & 0x80)
  && (flags & 1)` in place of `(flags & 0x81) == 1`. The compiler folds the
  tests to the same mask and compare and still reloads for the next statement
  (n1 ST1A/func_8010358C, n2 ST1A/func_80104CE8).
- **`return 1` inside, `return 0` at the end** in place of a `result`
  variable fixed wrong registers in a five-copy family (h5,
  ST05/func_8012897C). A plain `switch (kind) { case A: case B: case C: return
  0; } return 1;` fixed the branch layout of 24 copies (h3,
  ST03/func_8010A45C).

### Loops

- **A branch to the continue point whose delay slot is filled from the
  target (`addiu v0,i,1`), or a function one instruction too long:** write
  `i = 0; do { ...; i++; } while (i < N);` in place of `for`. A `for` leaves
  a loop-test note after the continue label and the delay-slot pass then
  treats every branch there as taken (n3 ST05/func_80115E98, the worker read
  reorg.c; j1 ST17/func_8011606C).
- **A constant hoisted out of retry loops, with extra saved registers:** a
  label and `if (tries < 16) goto again;` in place of `do/while` (n5,
  ST1A/func_8011CB80). A rotated loop where the listing tests at the top and
  jumps back is also a `goto` loop (s3, o8 ST17/func_8010A7E4).
- **A constant loaded too late at a loop start, or in the wrong order with
  another:** hold it in a local set just before the loop (n4
  ST0B/func_80105118, b2, n5 ST1A/func_8011C260).
- **Counters zeroed or stepped in the wrong order:** `for (i = 0, count = 0;
  ...)`, `zone++, i++`, `object++, i++` (j2, n3, o8, n2).
- **A separate walking pointer in a short loop:** `for (i = 0, ray =
  work->rays; ...; i++, ray++)` (o7, n4, n2).

### Arithmetic and widths

- **`lh; sra N` on a table entry or field, where the draft gives `lhu; sll
  16; sra 16+N`:** the source is a fixed-point product, `(x * 0x100) >> 12`
  for `sra 4`, `(x * 0x40) >> 12` for `sra 6`, `(x * 0x10) >> 12` for
  `sra 8`. Plain `x >> N` is narrowed to a 16-bit shift when the result is
  stored in an `s16`. Reported five times (lead ST1A/func_8011DE9C, b2
  ST1A/func_8011A8A8, o9, n2, j8, all on sine and cosine tables).
- **The compiler moves a constant across a sum.** `(a - K) + b` in the
  source comes out as `a + (b - K)`, and `a + (b - K)` comes out as
  `(a - K) + b`. So `addiu` on the loaded field and then `addu` with the call
  result is written `angle += f() - 0x40;` (lead, ST1A/func_8011DE9C, 30
  instructions in ten cases).
- **An extra `sll/sra` or `move` after a call that returns `s16`:** call it
  through a cast to an `s32`-returning type, into an `s32` (j4
  ST1A/func_8011DCD8, s1, s3). The same for an argument narrowed by an `s8` or
  `u8` prototype: call through a cast with `s32` parameters (n2, n1, s4).
- **A negative byte constant as `li 160` where the listing has `li -96`,** or
  `andi 0xfd` where it has `li -3; and`: the field is `s8`. Store through
  `*(s8 *)`, `*(s8 *)p &= ~2`, `-= 0x80` on an `s8` field (j2, j4, j5, s1, s2).
  The other way round, `li 255` where a machine draft gave `li -1`: store
  through `u8 *` (s4, s3).
- **`lhu` where the listing has `lh` (or the reverse) before a shift or in a
  call argument:** `(a - b) << 4`, not `* 16` (b2); the sum in its own `s32`
  local and the mask in the call (j2); a `u16` local for `lhu`, since `s32`
  gives `lh` (h5).
- **`sra` and later `sltiu` on one register:** one `s32` variable compared
  with an unsigned constant, `n < 4u` (o6). A cast to `u32` before `>>` gives
  `srl` (n3).
- **`__builtin_abs(wanted - current) > 0x20` on two `s16` parameters** gives
  `move a3,a1; sll a1; sra a1`. `if (d < 0) d = -d` does not (h2,
  ST0A/func_8010B710, 16 copies).
- **`*Moji_flag & 0x200000` on a `u8[8]` declaration is always 0** and the
  block is dropped. Read it as `*(s32 *)&Moji_flag` (h1, ST03/func_8010A914, 11
  copies; the earlier note "a switch adds a frame" on this family was wrong).

### Frame size

- **A frame 8 or 16 bytes larger than the locals explain, together with
  `lh v0; move v1,v0`,** is an `s16` field tested and changed in one `if`:
  `if (x != 0) x--;`, `if (*timer < K) (*timer)++;`. Each costs 8 bytes. No
  dummy local is needed (j5 ST05/func_80111F80 and ST0A/func_80103C58, j7
  ST0A/func_80103A3C). Two `s8` locals did the same in h3's
  ST09/func_8010BFE4.
- **Still carrying `s32 unused[4]`:** ST03/func_8010AFC0 (h1),
  ST03/func_8010CD68 (h3), ST03/func_8010B444 (h4), ST1A/func_8011DCD8 (j4),
  ST06/func_80105D20 (b2). Try the line above on them.

### Source that leaves no instructions

- **A shift pair the compiler should have simplified, in two different
  registers,** was an if/else whose two arms are identical. The test computes
  the first shift in an earlier block, the compiler folds the arms and deletes
  the test, and nothing of the `if` shows in the listing (n5,
  ST06/func_8011EEBC, parked twice before).
- **A function that must be `void`.** `li v0,1` missing from a delay slot, or
  a `nop` where the draft has `lui v0`, means the draft returns a value the
  original does not (h6 ST00/func_80113FEC, s4, j8 ST0B/func_80101FB4, n5).
  The other way round, `li v0,1` in the delay slot of a loop-end branch means
  it returns 1 (n5).
- **`move a0,s0` where the listing has a `nop` before a call:** the original
  called it with no arguments (h3, ST03/func_8010CD68 and ST03/func_8010E198).

### Still open after this round

- ST17/func_80114060 (o7) and ST19/func_8010FCD4 (s1) keep a zero in `s7` and
  OR it into primitive words; every `page = 0` the workers tried was folded
  away. One puzzle, two functions. The line on deleted source above is the
  first thing to try.
- Wrong function boundaries: ST13/func_8010D928 and ST13/func_8010D9F8 (same
  defect as ST14/func_8010D984 and func_8010D9F8). ST13/func_801138C0 needs a
  link symbol `D_800B5321` that ST13 does not have.
- Parked without a finding: ST0D/func_80100F00, ST17/func_8011696C,
  ST19/func_80104124.
- Two exact drafts whose form may not be the original's: ST17/func_80113234
  ends with `amount = z; ... pos.z += amount;` only to keep a register copy,
  and ST1D/func_80102B54 casts one of two equal indexes to `u8` to keep them
  apart.

## 2026-12-26 — FOURTH SPLIT ROUND: THE MAIN PROGRAM, THE ASSEMBLER STEP, AND MORE LINES FOR THE LOOK-UP TABLE

Batch `split4`, verified at `85ff237`. 534 distinct functions, 548 locations,
250,796 bytes, 344 of the locations in the main program (rock_neo). The
figures are in docs/PLAYBOOK.md ("Fourth split round"). 24 workers. Read this
section together with the look-up tables of the second and third rounds
above: it adds lines, it does not replace them. A line with
"Again" is an older lesson with new examples. Each line names the function it
was proved on. Where a report names no function, the worker's tag is given
instead: m1 to m7, mh1 and mh2 worked on the main program, all others on stage
programs. Everything here is a worker's report of what made its draft exact,
except "The assembler step", the list of command words and the note on
`rawwords.py`, which come from the lead.

**Start here.**
- **Run `./mml submit ... --dry` before every real submit.** 8 of 472 real
  submits failed in this round. `./mml try` tests without the batch's recorded
  drafts, so it can say EXACT where submit reports "conflicting types"
  (rock_neo/func_8003B540).
- **Before declaring another unmatched function inside your body, grep how the
  other functions in the file declare it, and use the same return type.**
  A wrong type compiles as long as the other function is a stub, so the draft
  was recorded as EXACT and blocked the other function later. Two finished
  functions were blocked this way (ST17/func_80105A0C, rock_neo/func_8003B540)
  and went in by hand after the merge. `submit` now refuses such a draft when
  the other function is a stub in the same file, and names the type to use.
- **In the main program a scalar of 8 bytes or less is small data.** Listing
  holds its address in a register: declare it as an array or a larger type.
  Listing uses gp: declare it as a plain scalar. See "The main program".
- **The declared return type of a call changes later register choices.**
  Declare the real return type even when the result is unused. See "Calls and
  declarations".
- **A switch table needs every table entry written as a case,** also the empty
  ones and the ones that share the default path. See "Branches, switches and
  shared code".
- **An odd register is usually one variable reused for two meanings.** Look
  for a value that dies before the other one starts, and give both the same
  variable. See "Which register a value is in".
- **Get the length right first.** With a wrong length every later data address
  is listed as different, and one inserted instruction shows as about 200
  differences when lines are compared by position. Use the lined-up view (j11,
  j15; ST1E/func_8010320C).
- **Right length, and the only differences are the operand order of an
  `addu at` or a nop beside mflo/mfhi/mult/div: stop.** That is the assembler
  step, not the C. See "The assembler step".

### The main program

- **`sh sym` or another direct access where the listing has the address of a
  small global in a register** (seen 3 times): with -G8 a global of 8 bytes or
  less is small data and its address folds into the access. Declare it as an
  incomplete array, `extern u16 D[];`, or as a large type (rock_neo; m4, m6,
  mh1).
- **A gp-relative access where the listing has none:** a table pointer that is
  not gp-relative in the original must be an array, `extern T *D_X[];` and
  then `D_X[0]`. The reverse also holds: a global that the listing reaches
  through gp, such as D_800986D0, is a plain scalar, `extern s32 D_X;`
  (rock_neo; m5).
- **Later loads move past the store of a gp-relative word:** declare the word
  as a one-member struct (rock_neo; m3).
- **8 extra frame bytes with an `s8` global read inside arithmetic:** read it
  through a one-member struct or as `D[0]` (rock_neo/func_80019210).
- **An address such as `&Player_work+0x6E` folds where the listing builds it
  in a register:** look for a small type declared earlier in the file. An
  automatic draft's `extern M2C_UNK Player_work;` changes how later functions
  form addresses. With a large struct declaration a lab compile gave the
  listing exactly (rock_neo/func_8005DA78, parked until that declaration is
  retyped).
- **Game_work and Player_work are not declared in most files:** declare them
  inside the body (rock_neo; m7).
- **Stores or copies in camera code in the wrong order, or extra stores:** the
  camera work struct is at D_800A3958 and its fields show up as separate `D_`
  symbols. Declare the whole work area as one struct (rock_neo; m4). A camera
  field reached at a negative offset from another field also means one large
  extern struct (rock_neo; mh2).
- **Record tables at constant addresses** (0x8013A004, 0x801F6048, 0x8015C012)
  come out right as literal addresses (rock_neo; m4).
- **`addu $at,reg,$at` on a symbol access:** the assembler step expands some
  symbols register-first (D_8015C, D_801F8, D_8013A, D_80164, D_800D,
  STAGE_IDX_LOAD_ADDRESS). Those need an extern symbol array in the draft, not
  a cast of a constant address (rock_neo; m3).
- **Drawing code keeps its working struct in scratchpad RAM.** The base is
  0x1F800100 in rock_neo/func_80023EA8, func_8002466C, func_80024F30 and
  func_80025900, and 0x1F800130 in func_80021B14, func_8002235C and
  func_80022A94. Shared words: 0x1F800070 is the next primitive, 0x1F800074
  the shift (u8), 0x1F80003C the ordering table.
- **Work memory at 0x1F800000 is written partly through a struct pointer and
  partly through constant addresses,** even for the same field. Follow the
  listing (rock_neo; mh1).
- **A scratchpad copy loop is strength-reduced the wrong way round:** go
  through a struct at the fixed address, `((Scratch *)0x1F800100)->v[i]`
  (rock_neo/func_80024E94, func_80024D4C).
- **Missing reloads of scratchpad values:** read them through a struct
  pointer's members (rock_neo/func_8004B414).
- **The machine drafts in the brief often do not compile here.** Seen: "called
  object is not a function" for function tables, `sp` undeclared, and a parse
  error for a function that is only a nop (rock_neo; m1).
- **Look for an already matched sibling in the same file first.**
  rock_neo/func_80021B14 supplied most of the source forms for func_8002235C.

### The assembler step

The project's copy of the assembler emulator (tools/maspx) differed from the
original assembler in six ways. All six are fixed by one patch,
`tools/verify/patches/maspx-pause.patch`, which `./mml setup` applies to an
installed copy. The proof is the full build: with the patched step everything
that matched before is still identical, and the parked drafts named below
became exact in dry tests. The tests are in `tools/verify/test_division.py`.

- **(1) A store to a plain numeric address above 32767 with a base register**
  adds the base register first, `addu at,reg,at` (ST05/func_80111898).
- **(2) A load from such an address** does the same, whatever the registers
  (rock_neo/func_80023EA8, func_80024F30, func_80025900, func_80026B04).
- **(3) Two instructions must pass between mflo/mfhi and the next multiply or
  divide,** also when that is multu or divu (rock_neo/func_800640F0; the
  original listing of rock_neo/func_8005BFC0 shows `mfhi; nop; nop; multu`).
- **(4) The same pause applies after the mflo/mfhi that a divide ends with**
  (rock_neo/func_8005DF4C, func_8002D404, Swing_Camera2). There is no extra
  nop after a divide when the next instruction is a load or store by name,
  because that starts with `lui $at` (rock_neo/Swing_Camera2 ends
  `mflo v0; lui at; sb v0`).
- **(5) Unsigned remainder is written out like unsigned divide,** with mfhi
  (rock_neo/func_8005BF10).
- **(6) `lwl`, the left half of an unaligned load,** from a symbol that is
  expanded base-register-first uses the same order as its `lwr`
  (rock_neo/func_80037890).
- **Rule for workers.** When a draft has the right length and the only
  differences are `addu at,X,at` against `addu at,at,X`, or a missing or extra
  nop next to mflo/mfhi/mult/div, it is the assembler step, not the C. Stop,
  park the draft with a note, and tell the lead. Workers found all six this
  way.

### Geometry instructions

- **A listing made of raw `.word` lines is a function that uses the geometry
  unit.** The split leaves it that way because the pinned splitter reads plain
  R3000 only. The brief now reads the words again (`tools/verify/rawwords.py`)
  and shows instructions, names and labels.
- **Write the geometry instructions in C as the SDK's inline macros:**
  `__asm__ volatile` blocks with `lwc2`, `swc2`, `ctc2` and a `.word` for each
  command. Macros written this way: gte_SetRotMatrix, gte_SetTransMatrix,
  gte_ldv0, gte_rt, gte_rtps, gte_stlvnl, gte_stsxy (n9). They assemble and
  match in stage programs and in the main program (n9, mh1).
- **Command words used in the game's own code:** rtps 0x4A180001, rtpt
  0x4A280030, mvmva forms 0x4A480012, 0x4A486012 and 0x4A49E012, dpcs
  0x4A780010, nclip 0x4B400006, avsz3 0x4B58002D, avsz4 0x4B68002E.
- **An extra `nop` between two asm blocks:** put "\n", not ";", between the
  instructions inside one asm string. The assembler step reads a joined line
  as one load (n9).
- **Nops before a command word:** some places have two and some have none.
  Follow the listing (mh1).
- **Guard each macro with `#ifndef`,** because several drafts land in one file
  (mh1). Each draft still carries its own copy of the macros. One shared
  header is still to do.
- **"Undefined reference" on data that only such functions use:** that data
  has no link name (D_80139F04, D_800BBE50). Use a named neighbour plus an
  offset, and put the offset on the symbol: `(Type *)(D_8013A004 - 0x100)`
  with D_8013A004 as `u8[]`, or `(D_800BBE48 + 2)[i]` with D_800BBE48 as
  `u32[]`. An offset inside the index, `[i - 32]`, compiles to a real
  subtraction (mh1; the nearest-symbol rule also from mh2).
- **A routine table whose own address has no link name** (D_8011E914,
  D_8011E5CC, D_8011C928): reach it through the data symbol 16 or 32 bytes
  below it, for example `struct { s16 offsets[2][4]; void (*routines[6])(); }
  D_8011E904` or `D_8011C918[0x10 + routine * 4]`, with a comment (n9, eight
  stage functions).

### Calls and declarations

- **A product or another value lands in the wrong register after a call** (two
  reports): change the declared return type of the call. `mflo` reloaded into
  the wrong register was fixed by declaring `Swing_Camera2` as returning
  `s32`, not `void` (n7). `mflo t1; addu v0,a2,t1` where the draft had
  `mflo v0` was fixed by calling the earlier function through an
  `s32`-returning cast although its result is unused (j12). In the main
  program a local prototype also fixes the return type for later drafts in the
  file (m4).
- **"Conflicting types" from a declaration inside the body:** the body form
  does not compile when a declaration of the same name with another type is
  already visible above the function, for example `Moji_flag` in
  stage_talk_update.h (b3, j12; j12 counts it as the third report). This
  corrects the third round's "whatever the file declares further down": it
  holds for declarations below, not above.
- **"Conflicting types" or "too few arguments" on a call in a main-program
  file:** call through a cast, `((s32 (*)())ratan2)(a, b)`. The batch's copy
  of the file already holds other drafts' declarations (rock_neo; m2).
- **A name the brief lists under "Declared further down this file" is
  undeclared at the stub,** even through a cast. Each needs a declaration
  inside the body (j9). A type that the file includes only below the stub is
  not visible either. Declaring the symbol in the body with your own struct
  type compiled (n6). A prototype further down the file also binds the draft
  (rock_neo; m6).
- **An exact dry run turns into "too few arguments" on the real submit:** a
  recorded look-alike in the same file calls the function with no arguments.
  Use an old-style definition (ST18/func_80101644, ST18/func_801019CC). An
  old-style `M2C_UNK` definition also made a draft agree with an
  empty-parameter declaration (ST1A/func_8012AE60).
- **A draft whose return type is its own struct** works before that function's
  definition in the file and gives "conflicting types" after it. Drop the
  declaration and cast the result (rock_neo; mh2, on the look-alike
  func_800267AC).
- **`submit --dry` prints only the conflicting-types error and no
  differences** when the return type clashes and the draft is not yet exact.
  Test with the file's own return type first (j12).
- **`'W4A' redefined` or `'W4S' redefined` on every trial:** drafts in the
  file define the same macro without `#undef` (ST09/Code80100330.c;
  ST00/Code80100324.c defines W4S twice, a harmless warning).
- **The `andi` of a masked argument should land in the call's delay slot:**
  give the callee a `u16` prototype, pass the unmasked value, and test
  `(hit & 0xFFFF) <= 0x7FFF`, not `(u16)hit` (rock_neo; m3).
- **A filled delay slot where the original has a `nop`:** pass the argument,
  `Close_EVE_WORK(actor)`. A call that shows no argument set-up can still be
  `f(actor)` in the source, because the incoming `a0` is still there
  (ST18/func_80101CE8). Parameters still in a0 to a3 at a call are passed
  straight through (rock_neo; mh2).
- **A first argument returned in `v0`:** the function returns a struct
  (rock_neo; m2).
- **A stack `s32` parameter read with `lhu`:** copy it to an `s16` local
  (rock_neo; m2).
- **The doubled call of an absolute value** is a macro around the call,
  `(x) < 0 ? -(x) : (x)` (ST0A/func_8010D2F4). With a shift:
  `(TURN < 0 ? -TURN : TURN) >> 3` with TURN a macro for the call
  (ST0D/func_80108040).
- Again: no arguments in the source when the delay slot of the call has a
  `nop` (ST1A/func_8011D240, the call of func_80031518).
- Again: call an `s16` function through an `s32`-returning cast to remove an
  extra `sll` or a late `move a0,v0` (ST05/func_801126CC, into an `s16` local;
  j13, for a result only tested `< 0`).

### Which register a value is in

- **The same odd or saved register holds two unrelated values** (seen 6
  times): one variable is reused. Examples: the reach, the cell and the block
  number are one `s32` whose last use is the third call argument
  (rock_neo/func_80020BB4); a value in a saved register in a case with no
  calls is the loop counter of another case (rock_neo/func_80019210); one
  `s32` local for the message number and the saved yaw (n6); one variable as
  signed and then unsigned halfword (rock_neo; m2); one `s16 angle` also for
  the final turn value (ST0A/func_8010DD20); a parameter variable that later
  holds another pointer (rock_neo; mh2).
- **A value computed too late, next to its use:** compute it into a variable
  that is also a later loop index. A variable assigned twice is not moved down
  to its use (ST0B/func_801058E4).
- **Extra `move a0,v0` after each call, or `move s0,v0` after a turn call.**
  Again: declare `turn` inside each case (ST0A/func_8010E590 as `s32`,
  ST08/func_80102498 as `s16`).
- **`move a0,v0; ...; move a1,a0` after `rand()`:** one `s16 roll = rand();`.
  A 32-bit local collapses to one register (j9).
- **`lhu` or `move` against `lh` plus `slt` on a height value:** make the
  local and the callee's return `s32`, not `s16` (rock_neo; m1).
- **`lbu t3; move v0,t3` on a spilled flag:** make the flag `s8`
  (ST1D/func_80111D78). `move v0,s1` before `bnez`: an `s8 done` flag set in
  each arm and tested directly (n8).
- **`lbu v1; bnez v1; li v0,2` in the wrong register:** a switch with
  `case 0`, an explicit `case 2` and a `default` whose body is identical to
  case 2. The deleted test still moves the register (n8).
- **The switch value in the wrong register or sign-extended in place:**
  `s8 state = ...;` with `s32 kind = ...;` (rock_neo; m4). `andi` copy before
  a switch on a flag byte: hold the value in an `s16` local (rock_neo; m7).
- **One angle read twice, as `lhu` and `lh`, and merged by the draft:** a
  `u16 angle` local built in three statements beside a second plain read of
  the `s16` global (j13). A byte read in case 2 needed its own `u8` local
  (ST19/func_80107898).
- **An angle changed in place in one saved register:** three statements,
  `angle += a; angle -= b; angle &= 0xFFF;`, with `b` a `u16` field
  (ST0A/func_8010CFE8).
- **Two saved registers swapped (actor and position):** nest `if (whole) { if
  (hit) {...} else Sound(pos); } else Sound(pos);` in place of `&&` with one
  else. The extra copy is folded later but its use of `pos` still counts
  (ST17/func_8010DD10).
- **Two long-lived variables with swapped registers (t9 and s0):** they tie on
  allocation priority. Assign the one that should lose earlier (rock_neo;
  mh1).
- **The product or first colour part in the wrong register:** build the colour
  in separate statements, `color = a; color |= b; color |= c;`
  (ST1A/func_80123260).
- **`v0` and `v1` swapped, address against value, in six equal cases:** one
  function-level `total`, used as `total = X; total += paid; X = total;`
  (ST06/func_8010E4C4).
- **`v0` and `v1` swapped on a table look-up:** declare the table pointer
  local before the index local (rock_neo; m2). A table index in the wrong
  register: a local declared inside the block (ST17/func_801121CC).
- **Wrong registers and 8 bytes too long:** remove the `hit` local and write
  `work->hits[i].hit` at each use (ST05/func_8011DA0C).
- **Constants 1 and 3 in swapped registers:** write shape, kind, colour, count
  in that order in every case (ST17/func_80105A0C).
- **Extra saved registers or a hoisted address:** declare both pointers with
  initial values at the top (rock_neo/func_80047DD8).
- **An extra saved register from a typed copy of the argument.** Again:
  `#define actor ((T *)arg)` (rock_neo; m5).
- **One `nop` too many and register saves out of order at the top.** Again:
  declare `work = &actor->work` before `player = &Player_work`
  (ST0A/func_801043F8).
- **A dead `move v1,v0` before a return:**
  `if (result == 0) { return result; } return result;` (rock_neo; m5).
- **`lw v0; lw v1; move a1,v0; slt v0,a1,v1` for a maximum:**
  `m = b <= a ? a : b`. An `if`, or `a >= b ? a : b`, loses the move
  (rock_neo; mh1).
- **The yaw and limit registers swapped in one arm:** read the yaw into a
  local inside a doubled
  `do { do { yaw = actor->yaw; } while (0); } while (0);`, then
  `diff = yaw - (s16)(angle - 0x1000);`. This may not be the original form
  (n6).

### Through which pointer or address a field is reached

- **A global's address in a register, a load that moves above a store, or a
  mode byte read again after stores.** Again: go through a one-member struct
  cast, `((Pad *)&D_800C0F96)->held = 0` (ST17/func_801161C8,
  ST1A/func_80119CA0, ST1A/func_8011A488, ST1A/func_80127AE4,
  ST17/func_80114060; also mh1 for a global reloaded after a store into the
  ordering table, and m4 for a store through a parameter pointer).
- **The byte D_800B51B9 kept in a saved register and used as `s1 - 9`:** index
  from the struct below it, `((u8 *)&Player_work)[9]++`, not the separate
  symbol (ST05/func_80101420). The same with all three bytes as
  `((u8 *)&Player_work)[n]` and `[0] &= 0xFC` before `[0x76] = 0`
  (ST06/func_80103438).
- **`&Player_work` set up again in `a0` at each call:** write `&Player_work`
  directly in the calls and use a `player` local for the fields only
  (ST19/func_80112D00).
- **`lui/addiu` of a global's address into a saved register around repeated
  calls (an abs macro):** declare it as an array and use `D[0]` or `D[1]`. A
  struct field gives `lui/lh` each time (rock_neo; mh1).
- **A global reached through a pointer in the listing:**
  `u8 *count = &D_800C4C4D;` (ST1E/func_801031D8). An address load in the
  wrong place: a block-local `count` pointer in each arm with
  `next = *count - 1` (n7).
- **An extra pointer register for `elem->field` passed to a call:**
  `elem = &D[i]` inside the loop, not `elem++`, and the flags byte in an
  `s32 flags` local (rock_neo/func_80029B10, func_80029A38).
- **A child pointer in its own register where the original advances the
  argument's register:** `node += ...` on the parameter itself, with the count
  read into a local first (rock_neo/func_80023CF0, func_80024D4C).
- **One address word loaded twice, or its address held across a loop:** write
  the full `*(u32 **)0x1F80003C + ...` expression at each use (rock_neo; mh2).
- **Missing `addiu a1,a0,0x20; addu a1,s0,a1`:** set
  `point = &work->points[i];` inside the loop (ST17/func_8010C994).
- **A 16-byte copy that should use only two data registers:** copy through
  `*(Vec *)&scalar_s32` (rock_neo; m4). When the source address of a struct
  copy and later stores must not share a register, declare the three targets
  as separate scalars and copy from `*(Vec *)&D_first` (rock_neo; m3).
- **Reads through `a0` where the listing uses `s0`:** the compiler renames
  actor to `a0` when actor dies at the call. Keep it alive with
  `if (actor != NULL) { blast = NULL; }` right after the call. This does
  nothing at run time and is probably not the original form
  (ST0A/func_8010B444, 8 locations).

### Tables and globals

- **Neighbouring pointer globals loaded above stores to the work struct**
  (seen 3 times): they are one array. `extern u16 *D_80131B84[];`, read as
  `[0]` to `[3]` (ST05/func_8011EC1C) and as elements 2 to 4
  (ST05/func_8011EFF8). As fields of one struct laid over D_800B51C4
  (ST1A/func_8011D240).
- **`addu` operands the wrong way round on an indexed access** (seen 7 times).
  Again: make the array a member of the actor struct, `obj->pos[i]` (rock_neo;
  m2, m3). New forms: index the global array directly,
  `D_80131A74[cue * 2 - 1]`, with no pointer local (ST05/func_8011DFD4);
  `((Actor *)((u8 *)body + (side << 5)))->hands[0]`, where `* 32` swaps the
  operands (ST1D/func_8010AF10); put the scaled index in a local, then
  `base + offset` (rock_neo/func_8005C8A4);
  `(u32 *)((id >> 4) * 4 + (s32)base)` (rock_neo; m4); `(slot + j)[0x101]`,
  not `slot[0x101 + j]` (rock_neo; m7).
- **`sll 7` on `side - 1` where the draft has `sll 4; addu; sll 3`:** a
  two-dimensional table `T[][16]` read as `T[side - 1][i]`
  (ST0E/func_8010C1C0).
- **`D_8015C000` does not link in ST1D,** and the machine draft and brief use
  STAGE_IDX_LOAD_ADDRESS for 0x8015C000 (n8).
- **Separate walking pointers for a table of 4-byte rows:** a real 2D array or
  struct member, `T[i][k]` (rock_neo/func_80018534).
- **Table rows where element 0 goes through a pointer and the rest are
  absolute:** `(*out)[k] = ...; out++;`, and reuse that pointer variable in
  the following loop (rock_neo; m5).
- **Loads indexed by `n * 8` off several symbols:** `u8 n = ++actor[9];` and
  `(&D_X)[n * 8]`-style access to each symbol (rock_neo; m5).
- **8 extra frame bytes with no visible spill at a two-word table entry:**
  read `D[i].first` and `D[i].second` of a struct, not `D[i * 2]` and
  `D[i * 2 + 1]` (rock_neo; mh1).
- **A table's address constant built separately in each arm:** write the whole
  statement in both arms, with no pointer variable (rock_neo; mh1).
- **`symbol(reg)` addressing after a search loop:** `goto found;` out of the
  loop and the field stores on `A[i+2]` after the label. One reduced index
  reused after the loop: `n = i + 2` set in the loop and `((s32 *)&D[n])[k]`
  (rock_neo; m7).
- **`lwl/lwr` copy of 8 or 12 bytes:** assign a struct that holds a `u8` array
  (rock_neo; m2). A 7-byte copy done with `lw/lh/lb`:
  `__builtin_memcpy(&dst, src, 7)` (rock_neo; m7).
- **"Claim bit" helpers over a pool:** read the flags into a local before the
  loop, index the entry as base + i inside the loop, and write
  `((T *)&D)->bits = D | (0x80000000U >> i)`. The release helper is
  `(u32)(ptr - base) / size` with `u32` flag words, which gives the `multu`
  sequence (rock_neo; m2).
- **A read-modify-write of a table word with the wrong register order:**
  `saved = table[bank]; saved[i] = (saved[i] & ~mask) | bits;` with the shift
  expression repeated inline (rock_neo; m4).

### Order of loads and stores

- **The masks 0xFF000000 and 0xFFFFFF loaded in the wrong order when linking a
  primitive** (seen 3 times): use a 24/8 bit field struct,
  `{unsigned next:24; unsigned length:8;}`, not explicit masks
  (ST1A/func_8012AE60; rock_neo, mh1 and mh2). A tag stored twice,
  `sw length; sw next|length`: the plain length store first, then the bit
  field assignment (rock_neo; mh2).
- **A global load hoisted above a tag store or out of a loop:** write the tag
  as `*(u32 *)prim = tag`, not through the struct field (rock_neo; m7, mh2).
- **A fixed-point block with one coordinate computed too early** (seen 3
  times): try the order of the assignments. x, z, y was right in
  ST1A/func_8011D240 and ST08/func_80105718. In ST05/func_8011B0B4 it was x,
  y, z with the zero stores before the last constant store.
- **A constant loaded ahead of a run of global stores belongs to the first
  store in the source.** Make `D_800C356C = 2;` the first store although the
  listing shows it in the middle (ST00/func_801010C4, ST12/func_80100D88). The
  same for a constant 2 loaded too late (ST05/func_801060D4).
- **Two stores swapped:** follow the listing's store order
  (ST17/func_8010C36C). Before a call, `timer = 0xB` before `actor[0xAC] = 0`
  (ST09/func_80105F58). Two pairs in rock_neo/func_80047EC8 needed the reverse
  of the output order.
- **Two byte stores of -1 swapped:** in a chain the last name is stored first,
  `x147 = x143 = -1` (ST0D/func_80102C00). Another chain:
  `lifeMax = lifeShown = life = ...` (ST05/func_801139EC).
- **Constants shared across two groups of stores:** store all four `next`
  fields, then all four current fields, not `a = b = K` pairs (j10).
- **`v0` and `v1` swapped in two neighbouring read-modify-writes.** Again:
  flags first, step or routine last (ST0D/func_80101644, ST1A/func_8011A080;
  `actor->step++` last in case 11 of ST1A/func_80115B48). The reverse was
  right once, `step++` before the two `options` statements
  (ST1A/func_8011A488). On two bytes, the `&=` before the `y++` (rock_neo;
  m4).
- **Field stores in the wrong order around a global `count++`:** the order
  that matched was z, angle, kind, height, `count++`
  (rock_neo/Model_Shadow_Trans, func_8002C8CC). A queue push stores the
  element first: `arr[count] = v; count++;`, not `arr[count++] = v;`
  (rock_neo; m3).
- **`lbu` of a counter before `lw` of the frame pointer:**
  `count = x[n]; frame = ..; count--; x[n] = count;` (rock_neo; m3). `sb`
  scheduled after a following shift: `do { step = --D.count; } while (0);`,
  then use `step` (rock_neo; mh1).
- **A load scheduled after `or`/`sh` that should come before:** read it into a
  local before the statement that precedes its store (rock_neo/func_8002CA10).
  A table load before the player load: put the table field in a local before
  the subtraction (rock_neo; m7).
- **`lhu v1` before `sh v0` after a call:**
  `angle = f(); from.w = actor->angle; to.w = angle;` (ST05/func_8011D1E0).
- **The second of two loads moved above a scratchpad store.** Again: read that
  field through a raw cast, `*(u16 *)((u8 *)actor + 0x332)`
  (ST19/func_80103B3C, ST19/func_80105818).
- **Loads of the next global pointer moved above `sh zero,0xA(p)`:** make the
  field `u8 step, phase` and store through `*(s16 *)&p->step = 0`. With an
  `s16` field the same cast is folded away (j15).
- **Stores at constant addresses with loads that must not be hoisted.** Again:
  wrap the first stores in `do { } while (0);` (rock_neo/func_8004B3C0).
- **A store in the `jal` delay slot:** write `work->delay = 5;` before the
  sound call (ST05/func_80112B58).
- **`li s3,1` three instructions too early:** set the flag after the call that
  it follows in the listing (ST1C/func_80103178). A global pointer loaded
  before the compares: a local set before the switch, `shown = D_800C4C78;`
  (n9).
- **`0x20 - t` computed too early:** write the expression at each use, with no
  local (j10).
- **`sllv` not ahead of `blez`:** `mask = (1 << shift) - 1;` in its own local
  before the `if` (rock_neo/func_8005D0FC, func_8005CEFC). `sra` once in the
  `blez` delay slot where the draft had it in both arms: `near = gap >> 6;`
  before the `if (gap > 0)` (j12).
- **`lw` of an indexed word landing after the shift-count math:**
  `word = saved[id >> 4];` before the switch (rock_neo; m4).
- **The life value reloaded too late in the last test:** `life <= unit * 57`,
  not `unit * 57 >= life` (ST1A/func_8011ED6C). Timer load order:
  `--work->timer * from + (span - timer) * to` (ST14/func_8010CDB0).
- **`u16` field loads not grouped:** `++`/`--` in place of `+= 1` (rock_neo;
  m5).
- **Loads before a stack store at a loop start:** read the bounds into locals
  first, then the store, then `for (z = startZ; ...)` (rock_neo; mh1).
- **Primitive words in this order matched:** 1, 2, 4, 6, 3, 5, 7, 8, 9, with
  the colour as `0x2E404040 - shade * 0x40404 - (fade / 8) * 0x10101`
  (ST06/func_801216D8).

### Branches, switches and shared code

- **A table that is short, a compare tree where a table should be, or an extra
  test** (seen 5 times). Again: write every table entry, also the empty ones.
  Empty `case 0: break;` for `addiu v1,v0,-1` before `sltiu` (j11);
  `case 1: break;` (ST17/func_80109334); `case 2: break;`
  (ST18/func_80100CF0); `case 20: break;` (ST05/func_8012AB24). A frame switch
  had all ten cases ascending with identical bodies written out
  (ST17/func_80103E6C).
- **A compare tree in the listing where the draft makes a table:** an extra
  `case 0xFF: break;`. The far value makes the range sparse
  (ST03/func_80100BF8).
- **Table entries that share the out-of-range path.** Again: `default:` with
  those cases on one body (ST06/func_80117290 with 2, 3 and 5;
  ST1A/func_8011CE4C with 0; ST1A/func_8011DA38 with 0, and
  `case 6: case 7: case 8: break;` at the end). In the main program
  `case 0: default:` placed first also fixed a tree rooted at the wrong value
  (rock_neo; m5) and the order of the cases (rock_neo; m4).
- **Cases that fall into each other:** `case 100` into `case 30`
  (ST1A/func_801146D8), case 3 first and into `case 0: 1: 4: 5: 6:`
  (ST06/func_801107A0), and `if (!ready) break;` before falling into the next
  case (ST05/func_801052D8).
- **`beq 1; beqz; beq 2` where the draft has an extra `slti`:** the switch
  value must be unsigned, `*(u32 *)&Moji_flag & 0xFF` (j15) or a `u32`
  parameter (rock_neo/func_8005C150).
- **The zero arm first** (seen 3 times): `bgtz` where the listing has `blez`
  with the arms swapped is `if (timer <= 0) { timer = 0; substep = 4; } else {
  timer--; }` (ST05/func_8011A194), and `if (x == 0) {...} else x--;`
  (rock_neo/func_80015428, func_80017ED0).
  `if (!Sce_flag_test(0x1A)) p[0x44E] = 0; else p[0x44E] = 1;` kept an arm
  from taking the shared zero store (ST03/func_80100524).
- **`beqz`/`bnez` with two constants swapped.** Again: invert the test.
  `side != 4 ? 0x300 : 0x200` (ST1A/func_8012751C), `high == 0 ? 0x1C : 0x38`
  (ST05/func_8011B8F8).
- **A two-valued call argument with the wrong branch sense or delay slot:**
  two calls, `if (x == 0) f(0, ..); else f(4, ..);` (rock_neo; m3), or both
  calls with `port == 0` first (rock_neo; m7).
- **`move a0,s2` in both arms before a shared call:** write the call in each
  arm (ST0B/func_801048FC). Two arms sharing one call and a shared tail: write
  the following code in both arms with an early return, so that the compiler
  merges it (rock_neo; m5).
- **One instruction short at an if/else, a constant in `v1` where `v0` is
  wanted, or a table offset computed again after the arms join** (seen 4
  times): write the following store in both arms, not once after them and not
  with `?:` (ST17/func_80104498, ST17/func_80111AB8, ST05/func_80113E6C;
  rock_neo, m1). For ST17/func_80111AB8, 5 of 10 tested forms were exact, so
  the original spelling is not certain.
- **The same two constants stored in two arms come out wrong from a
  variable:** `if { a = b = 0x6208; } else { a = b = 0x4208; }` (rock_neo;
  m5).
- **Fields reached through the actor where the listing uses the work pointer,
  and a frame 8 bytes too big:** if/else with a store in each arm in place of
  `?:`, with `s16 hit` (n8).
- **Two `beq`s in a row where the listing has `bne` to the next test:**
  `if (x == 1) ... else if (x == 0x1E)` in place of an inner switch
  (ST17/func_80106B70). A row of separate `if (scene->clock == N)` tests in
  each case (ST19/func_801141F4).
- **A field loaded in each arm instead of once before the branch:**
  `heading += slow == 1 ? 2 : 8;` (ST0B/func_8010BBA0).
- **A shared `event[4]++` laid out in the middle:** in case 2,
  `if (test == 0) { ... } else { event[4]++; }` (ST03/func_80100990).
- **Walk and arrive halves inverted:** put the walk arm first
  (ST1D/func_80101904). A kind that is reloaded: an else-if chain on
  `TABLE[point].kind` with the full block in each arm, one arm joining its
  position test with `&&` (ST1D/func_8010101C).
- **An odd `j / j; li` pair after the texture-scroll block:**
  `if (scroll == 0) x = K; else x -= n;`, tested again after the draw
  (ST0B/func_80117F30).
- **A failure exit or return tail in the wrong place** (seen 3 times): use
  `goto`. `goto done` after each failure (ST06/func_8010F8B0);
  `goto check; ... goto none;` with `return 0` last (rock_neo/func_800482A8);
  `if (x < w) { ...; if (z < h) goto found; } return 0; found:`
  (rock_neo/func_80048BEC, func_80048C60, func_80048D08); `goto none;` to a
  label after `return -1;` (rock_neo; m4).
- **`beqz; andi (delay); j; move v1,0`:** `if (!(f & 2)) r &= 1; else r = 0;`
  (rock_neo/func_80050808, func_80050A24).
- **A range test:** `step >= 2 && step < 5` for `addiu -2; sltiu 3`
  (ST05/func_80103B10). `(u32)k >= 7 || (u32)k < 4` folds into one test: write
  `if ((u32)k > 6) goto x; if ((u32)k <= 3) { x: ... }` (rock_neo; m5).
- **`face = 0` in the wrong delay slot:** `case 0: face = 0; break;` first in
  the switch (rock_neo/func_8005C9BC).
- **All vertex stores in a drawing switch:** write all eight in every arm,
  `case 2:` stacked on `default`, and the tpage store right after clut. The
  compiler merged only the common suffix (ST1E/func_8010320C). In
  ST1E/func_80102FD8, `line++; wait = 0;` is written out in both arms.
- **Two copies of `step = default` that do not merge:** one assignment after
  the if/else and a `goto` past it from the arm that set the value (rock_neo;
  mh1). Two identical arm tails that do get merged and should not:
  `do { } while (0)` round the statement in one arm only prevented it partly
  (rock_neo; m3).
- **One store after the switch.** Again: `sub-step = 0` once after it, with
  `case 6: case 9:` before `default` (ST09/func_801059D4).

### Loops

- **One instruction too long, or a delay slot filled from the continue
  point.** Again: `i = 3; do { ...; i++; } while (i < 9);`, not `for`
  (ST17/func_8010E164; j15 with `s16 i = 0;`).
- **Two loop-start constants in the wrong order.** Again: set one in a local
  just before the loop, `white = 0x4210;` (ST1A/func_80119714; n6). An OR with
  a constant kept outside the inner loop: assign it to a variable in the outer
  loop body (rock_neo; mh2).
- **A loop counter replaced by a pointer compare:** set `n = 0;` before the
  `if (a || b)` that guards the loop, then
  `do { ...; n += 2; } while (n < 4);` (n8). A walking pointer set up before
  the guard: `cells[j]` indexing and `j = 0; found = 0;` before the loop
  (rock_neo/func_8004B1E0).
- **An extra walking pointer in a short loop:** lengthen the source with a
  store repeated in both arms before it. The loop of 114 instructions was just
  short enough for the compiler to make the pointer, and the duplicate is
  folded later (ST05/func_80113E6C).
- **Pointers strength-reduced from a counter:** `base + i * 0x200` in the call
  arguments, not walking pointers (rock_neo/func_8001786C). A quad pointer
  turned into a `ptr+0x22` register: `next = quad + 1; ... quad = next;`
  (rock_neo/func_80018534).
- **A palette loop constant placed before the pointer set-up:** index as
  `D[i - 0x2000]` with a separate counter (rock_neo/func_80017944).
- **A loop pointer split into two registers, p and p-4:** repeat the pointer
  increments with `continue` on one early path, not `goto next`. This also
  fixed swapped saved registers of loop pointers (rock_neo; mh2).
- **An out-of-line "skip" block at the end of a loop:** `goto skip` to a label
  after the main body (rock_neo; mh2).
- **A loop that tests at the top:** `for (;;) { if (cond) break; ... }`.
  Constants hoisted into saved registers. Again: a `goto` retry in place of
  `for (;;)` (rock_neo; m7).
- **A loop end computed again inside the loop:**
  `while ((s32)&table[i] < (s32)&table[0x10])` (rock_neo; mh2).
- **An extra `mflo` and move in a digit loop:** a separate quotient local,
  assigned back at the end of the loop (rock_neo; mh1).
- **A loop with a per-step angle:** `i * step - jitter`, not an accumulator
  (rock_neo; m3).
- **Pointer and counter increments in the wrong order at a loop's end.**
  Again: both in the `for` step, `x++, column++` (rock_neo; mh1).

### Arithmetic and widths

- **The compiler moves a constant across a sum** (seen 8 times). Again: write
  the grouping that is not in the listing, `y - (f() - 0x400)`
  (ST06/func_801180F8), `x - (t - 0x200)` (n8),
  `((facing << 10) + 0x800) + (side << 11)` (ST00/func_8011216C,
  ST09/func_80119074). Or stop the regrouping: the part with the constant as
  its own statement in a local, `height = f() - 0x200;` (n6),
  `spread = (rand() & 0x3FF) + 0x800;` (ST0A/func_8010D6C0), `b - 0x1000` in a
  local (rock_neo; m4), `x + 1` in a local, which helped only partly
  (rock_neo; m5). An `(s16)` cast on the inner part also worked (n6).
- **`(y + 0x40)` regrouped as -0x40, where a `(u16)` cast did not stop it:**
  `height = y + 0x40; rise = playerY - height;` with a `u16` local. An `s32`
  local gives `lh`, not `lhu` (ST06/func_801177D0). `(roll & 0xF) + 0x1900`
  regrouped: an `s16` local for the sum, set in each arm (j9).
- **`lh; sra N` on a table entry.** Again: a fixed-point product,
  `(table[n] * 0x10) >> 12` or `* 0x40` (reported by j11, j12 and n7, no
  function named).
- **`lbu; sll 24; sra 18` where the listing has `lb; sll 6`:** `side * 64`,
  not `side << 6` (ST05/func_8011B534, ST17/func_801039E0). The other way
  round, `lbu; sll 24; sra 20` where the draft gives `lb; sll 4`:
  `(s32)(*work->ip++ << 24) >> 20` (j14).
- **`lhu; sll 16; sra 25`:** `(pos.x >> 9) >= table[i].left` written inline
  (ST05/func_8011A9EC). `lhu; sll; sra` round a division by 10:
  `(s16)(life / 10) * 9` (ST1A/func_80119320).
- **`sltiu` where the listing has `lhu; andi 0xFFF; slti`:** read the angle as
  `*(s16 *)` before the mask (ST05/func_8010301C).
- **Three `lh` reads of position fields:** `*(s32 *)(actor + 0x34) >> 16`, in
  the order 0x34, 0x38, 0x30 (ST07/func_80104B34).
- **`lb` where the listing has `lbu`:** `(u8)actor->glow * 0x421`
  (ST18/func_801010FC). The `lh` plus `lw` pair: `s32 hit` tested as
  `(s16)hit` (ST1D/func_80100920). `lh` of a high half: `x = y >> 16` on an
  `s32`; a cast gives `lhu` (rock_neo; mh2).
- **`andi` where `sll 24` is wanted:**
  `count = x - 1; x = count; if ((count << 24) == 0)` (ST18/func_80100EFC,
  ST18/func_80101014).
- **`lhu` where `lh` is wanted, with `a1` and `v1` swapped:**
  `switch (actor[0xA])` with no local, a position struct, and `s32` x and z
  temporaries read before the stores (ST18/func_80101A40).
- **`sll 24; bgez` and `sll 3; bgez`:** `(s32)(id << 24) < 0` with a `u16`
  local copied from an `s32` parameter, and `(s32)(x << 3) < 0` (rock_neo;
  mh1).
- **`lui/ori 0x7FFFFFFF; sltu` where the draft gives `bgez`** (two reports):
  write the sign tests as unsigned compares, `(u32)(x << 24) < 0x80000000`,
  both of two neighbouring ones (rock_neo; mh1, mh2).
- **`srl n; andi 1` where a one-bit field test gives `andi mask`:**
  `!((said >> n) & 1)` and `said |= 1 << n` (n6). `srl` where the draft has
  `sra`: `(u32)value >> 14` (rock_neo; m2).
- **Operands of `mult` swapped:** `time * 0x70000 * time`, not
  `time * (time * 0x70000)` (ST1A/func_8011D240). Two products in the wrong
  order: `t * -K2 + a * K1`, not `a * K1 - t * K2` (ST05/func_801032A0). A
  constant multiply and then a shift: hold the constant in a variable,
  multiply in one statement, shift and OR in another (rock_neo; m2).
- **Operands of `and` or of a compare swapped:** swap them in the source
  (rock_neo/func_80051970). `a[1] > b[1]` and `b[1] < a[1]` differ, and
  `limit > 0x1000 - turn` is not `0x1000 - turn < limit` (rock_neo; m2).
- **`x` updated in place and recomputed wrongly:** pass `x - len + 1` and
  `x - len` as expressions, not `x -= len` (rock_neo/func_8005CEFC).
- **12 bytes short:** `(options << 9) & 0xE00`, not `(options & 7) << 9`, and
  `variant &= 0x1F` before the rot.y store (ST05/func_801139EC).
- **`rsin((s8)phase << 6)`** was the form in ST18/func_80101AE4. `rsin`/`rcos`
  called with the result unused, with `lh/sh` of the same field, is
  `pos.x += rsin(a) * 0;` (ST05/func_80125880).
- **A clamp with the wrong branch sense:** `x = x > 8 ? 0x80 : x << 4` (n6).
  `negu` in a branch delay slot: `return (turn > 0x800) ? -step : step;`
  (rock_neo; m2).
- **`li 255` or `lbu` where the original has `li -1` or `lb`** (seen 3 times).
  Again: the byte is `s8`, `*(s8 *)p = -1` (rock_neo; m2, m4, m7).

### Frame size

- **Extra frame bytes from an `s16` field tested and changed** (seen 4 times).
  Again: 8 bytes each, no dummy local. 24 bytes are three fields
  (ST05/func_8011A194), 56 bytes are seven (ST1A/func_8011B4B4).
  `if (rise > 8) rise -= 4;` does it too (ST06/func_80116DD4), and so does
  `<<= 4` on the field in place of `*= 16`, with `lh v0; move v1,v0`
  (ST06/func_8011837C).
- **`s16` locals** gave the 0x48 frame in ST1E/func_80102FD8.
- **Stack words that also live in registers:** separate scalars whose
  addresses are taken, not an array (rock_neo; mh1). Their stack order is the
  order in which the addresses are first taken. Arrays take their place at
  their declaration (rock_neo; mh1, mh2).
- **An unused gap in the frame:** check for an extra split pointer or a
  caller-saved register before adding an unused array (rock_neo; mh2). One
  function was made exact with an unused `s32 unused[2];`
  (rock_neo/func_80027678).

### Source that leaves no instructions

- **Seven of the nine second-pass functions hold source that does nothing at
  run time:** a dead `if`, an if/else with identical arms, or a
  `do { } while (0)`. They are byte-exact and commented, but probably not what
  the original author wrote. Only ST19/func_8010FCD4 and ST17/func_80114060
  are free of it (p1).
- **`double` constants, which cc1 writes wrongly:** call the soft-float
  helpers explicitly and give each constant as a `long long`,
  `func_80069530(func_80069038(func_80069630(x), bits))` (ST06/func_80106B98,
  ST02/func_801020B0, ST07/func_80104B34, ST1A/func_80102CC8). To get the
  constant loaded before `move a0,v0`, hold it in a local and put a dead
  `if (actor != NULL) { left = 0; }` between the assignment and the call. The
  dead variable must be really used elsewhere. With only one constant that is
  not enough: use an if/else with identical arms of two statements each,
  `player = NULL; amount = K;`. These tests do nothing at run time.
- **Zero in `s7` ORed into primitive words:** `u8 u = 0x40, v = 0;` before a
  real do/while loop, and words written as `(v << 8) | 0x3D480000 | u`. This
  closes the two-function puzzle of the third round (ST19/func_8010FCD4,
  ST17/func_80114060). In the same work, a kept `andi 0xffff` came from a
  value computed from an `s32` variable that is reassigned later
  (ST19/func_8010FCD4).
- **`li a0; ori; move a1; jal; sb` in that order:** if/else with identical
  arms, `exit = 1; marked = flags | 1; param = 0;`, then
  `actor[0xA] = marked; func_80101548(exit, param);`. Probably not the
  original form (ST0D/func_80100F00).
- **An extra `addu a0,v0`:** set `offset = &D_800C1C86` in both arms of an
  identical if/else, then `scroll = offset`. Probably not the original form
  (ST17/func_8011696C).
- **`s2` and `s3` swapped:** `do { ... } while (0)` round only the aiming
  block, `if (actor[0xB] == 0) {...}`. Uses inside a loop count double, which
  lifts actor above work. Probably not the original form (ST19/func_80104124).
- **An `if (source[3] == 0)` whose two arms are the same statement,**
  `actor->pos.y = -0x400;`, made ST17/func_80115C24 exact.
  `actor->variant == 1` as the condition also matches, so the original form is
  not known.
- **The Player_work address loaded after the next `lbu`:**
  `do { player = ...; } while (0);`. This may not be the original form (n6).
- **`li v0,K` missing from branch delay slots.** Again: the function is `void`
  (ST0D/func_8010390C).

### Still open after this round

- **The type of `Moji_flag`** (four reports). stage_talk_update.h declares
  `u8 Moji_flag[8]`, and the original most likely had a word. Four exact
  functions carry a workaround: `s32 slot = 0;` at the top and
  `Moji_flag[slot]` (ST08/func_801018CC, ST08/func_801105AC), an if/else with
  identical arms (ST05/func_80104774), and a struct laid over D_800989FC
  (ST06/func_8010E4C4). Change the declaration and test these four again.
- **Hand-written assembly in the original, not to be dealt again:**
  rock_neo/func_80017618 (switches sp to a scratchpad stack and jumps into
  func_800176DC), func_800176A4 (branches back to its own entry),
  func_800176DC (an eight-register copy loop, entered by a jump from
  func_80017618), func_80017734 (a leaf that saves ra and uses t6 to t9).
  rock_neo/func_800175F8, just before them, is a lone nop with no `jr ra`:
  padding or a wrong boundary, not a function.
- **cc1-27 crashes on rock_neo/func_80028DE0.** The second loop needs
  `i--; actor = &D[i];` at the top of the loop with code after the loop, and
  that form gives a segfault. There is no crash with `-fno-delayed-branch`. In
  `submit --dry` the crash shows only as "died with <Sig...". Another worker
  got round a cc1 crash by changing the source form (m2).
- **`ori reg,zero,N` for two loop counts** in rock_neo/func_8002DE5C, where
  the draft gives `addiu`. It is not known whether this is a source form or an
  assembler rule.
- **Wrong boundary at ST18/func_80100B60.** It is only an epilogue and belongs
  to the routine before it.
- **Parked with register or order puzzles, m1 and m2:** rock_neo/func_80017B24
  (9 words), func_800194C4 (35 words), func_80023E1C (`s0` and `s1` swapped;
  two look-alikes), func_800272D0 (5 words short), func_8002D320
  (`andi a2,t0,0xff` before `srl a0,t0,8`), func_80031DCC (18 positions, pitch
  in `s0` and range in `s1`).
- **Parked, m3:** rock_neo/func_80031E60 (register puzzle), func_80031F84 (4
  words), func_80033F04 (692 against 696), func_8003545C (20 words),
  func_80035724 (448 of 452, unmerged tails of if-arms, frame 0x38),
  func_80037534 (two walking pointers).
- **Parked, m4:** rock_neo/func_80038648 (4 words), func_800399EC (13 words,
  order of the return-0 arm), func_80039E50 (6 words), func_8003A264 (5 words,
  gp load hoisted), func_80039FAC (8 words; the original holds Scene_work+1 in
  a register and the draft folds it because Scene_work is small data;
  D_800C4C49 does not link).
- **Parked, m5:** rock_neo/func_80045CE8 (argument copies at the top,
  `a2,a3,a1` into `s5,s0,s7`), func_80046438 and its near-twin func_800465C8
  (`slt v1,v1,v0; beqz v1` for posY < floor), func_80047228 (`addu v1,v1,v0`,
  row pointer plus line*16, before the last load).
- **Parked, m6:** rock_neo/func_8004E304 and func_8004EF90 (registers of four
  edge values; the original loads `a3`, `a2`, `a1`, `v1`, then subtracts and
  sign-extends in place), func_8005BFC0 (288 of 292, constant-divide
  multiplies in another order; the 4 bytes may be the pause of assembler
  point 3, so test it again with the patched step before changing the draft), func_8005CCF4 (516 of 520; the original loads
  the D_80089EAC address and 0x7FFF into `a2` and `a3` before reading the
  weapon number).
- **Parked, m7:** rock_neo/func_80063BC8 (first byte stored through the symbol
  although `&D_800987B0` is in `t0`), func_800679B8 and func_80067B7C (the missing
  nops between mfhi and multu were the assembler step: with the patch the
  lengths agree, 452 and 404 bytes, and 86 and 51 positions still differ, the
  registers of the time total and the 0x88888889 constant), func_80067E6C (46 positions, walking pointers of
  the second loop). func_8005DA78 waits for the Player_work declaration.
- **rock_neo/func_80030EE8** was parked for the assembler step: no nops
  between an expanded div's mflo and the following div, where the original has
  two. Tested again with the patch it is 480 of 484 bytes: one nop is still
  missing, after the last divide and before the stores of the results. It is
  not known yet whether that one is the assembler step or the draft.
- **rock_neo/func_80029B94** is a look-alike of func_80029B10 that differs by
  1 word (m1).
- **func_80069038 adds.** The first-round lesson above says it multiplies.
  The three exact functions that call it only make sense as an addition: each
  constant is a step in 16.16 fixed point (-233016.888918016 is -3.5556), and a
  product would not fit the field. The helper's own instructions were not
  read. A CORRECTION line is added under the old lesson.
- **Three drafts were found by scripted sweeps of dry runs,** against the
  rules: rock_neo/func_80066764, func_80067884 and func_80067D10 (m7). The
  lead read them after the merge. They are ordinary C. func_80067D10 keeps an
  unused `s32 unused[2];` for the frame size.

## 2026-12-26 — FIFTH AND SIXTH SPLIT ROUNDS: THE REST OF THE MAIN PROGRAM, THREE TOOL FAULTS THAT LOOKED LIKE SOURCE PUZZLES, AND WHAT IS LEFT

Batches `split5` to `split8`, verified at `0d8c387`. 223 distinct functions
and 188,680 bytes since the fourth round, all but two of them in the main
program (rock_neo). The figures are in docs/PLAYBOOK.md ("Fifth split round",
"Sixth split round and the close-out"). 23 workers reported: g1 to g4 on
functions with geometry instructions, h1 to h7, w2, w3, w5 and q1 in round
five, r1 to r10 in round six. Read this section together with the look-up
tables of the second, third and fourth rounds above: it adds lines, it does
not replace them. Each line names the function it was proved exact on and the
worker's tag. "(lab only)" marks a line seen in `./mml lab` and not in an
exact result. "The assembler step", "The compiler itself", "Function
boundaries" and "What is left" come from the lead.

**Start here.**
- **When the last functions will not match, suspect the tools before the
  source.** Nine finished drafts were parked on a nop, on `ori` against
  `addiu`, or on a compiler crash. None of them needed another line of C:
  three rules of the assembler step were wrong, two functions had gone
  through another assembler in the original, and the 64-bit build of the
  compiler had a pointer cut to 32 bits. See the three lead sections below.
- **A callee's declared return type is part of every caller.** Declaring
  `Sce_flag_on` as `void` in the shared header, to make its own definition
  compile, changed a matched function in another file (func_80057A24:
  `lw v1; sw v1` became `lw v0; nop; sw v0`). The fix was to take the
  declaration out of the header and declare it `void` only in scene.c, so
  every other file sees no prototype, as before. Run `./mml verify --staged`
  after any change to a header.
- **One odd register is usually one variable reused for two meanings.** The
  fourth round said it; these rounds proved it on a dozen more functions. See
  "Which register a value is in".
- **Which register a saved value gets follows a number you can read.**
  Priority is floor(log2(uses)) * uses / length of life. `./mml lab --passes
  DIR` writes it: the numbers are in `lab.i.lreg`, the order of allotment in
  `lab.i.greg` under "regs to allocate". Uses inside a loop count more
  (h3, h5, r3). Products of a multiply are allotted in the global pass even
  when they live in one block (r4).
- **A `u8` parameter is two registers.** `void f(u8 *actor, u8 side)` keeps
  the raw argument in one saved register and the byte in another
  (`addu s2,s1,zero`). `side & 2` reads the first and `side & 1` after a join
  reads the second. No extra variable is needed (ST14/func_8010D984, lab
  only; see "Function boundaries").

### The assembler step

Four more rules, found by lining up parked drafts by instruction. They are in
`tools/verify/patches/maspx-other.patch` and `maspx-root.patch`, with tests in
`tools/verify/test_division.py`. Eight parked drafts became exact unchanged
(15,892 bytes): func_8004BDC8, func_80038894, func_80054E54, func_8002DEEC,
func_800679B8, func_80067B7C, func_8005BFC0, func_8002DE5C.

- **A load by name followed by a store of the same register to a gp symbol
  needs its nop.** The step saw that the store "uses $at" and dropped the nop,
  but `tools/gprel.py` later turns the store into a gp form that does not use
  `$at`. The step now leaves a mark and gprel puts the nop back
  (func_80038894, func_80054E54, func_8004BDC8).
- **A divide followed by a branch with a filled delay slot needs its nop.**
  The step looked at the next line, found `.set noreorder`, and decided no
  instruction followed (func_8004BDC8; w3 found the line).
- **A 32-bit constant between `mfhi`/`mflo` and the next multiply is two
  instructions already.** `li` of a value that needs `lui` and `ori` fills
  both places, so no nop is added. A 16-bit `li` is one instruction and gets
  one nop (func_800679B8, func_80067B7C, func_8005BFC0; r6 and r10 found it).
- **Two functions went through another assembler.** func_8002DE5C and
  func_8002DEEC have `ori reg,zero,N` where every other function has
  `addiu reg,zero,N`, and for a load at a constant address plus a register
  they put the whole address into `$at` (`lui; ori; addu at,at,reg; lw 0(at)`)
  where the rest folds the low half into the load. No source form gives
  either. They are named in `config/other_assembler.txt`, and the step writes
  those two forms for them and for no other function. This answers the open
  point of the fourth round ("`ori reg,zero,N` for two loop counts").
- **Tell a nop puzzle from a source puzzle by lining up, not by length.** The
  old stop rule said "right length". A draft that is one nop longer or shorter
  and equal everywhere else is the same case (w3, r6, r10). The worker brief
  says so now.

### The compiler itself

- **`bin/cc1-27` crashed where the delayed-branch pass moves an add of a
  constant from the top of a loop into the branch slot** and must put the
  opposite add on the way out. It is GCC 2.7.2 built for a 64-bit host:
  reorg.c calls `negate_rtx` with no declaration in sight, so the returned
  pointer was cut to 32 bits. A backtrace under gdb named the line in one
  step. The fix is 13 bytes in the binary, recorded in
  `tools/verify/toolchain.py` and checked by `tools/verify/test_compiler.py`.
  A full build with the fixed compiler changed nothing that was matched, and
  func_80028DE0 (432 bytes) was exact with the draft q1 had parked untested.
- **A compiler crash is a tool fault. Report it with the draft; do not write
  around it.** Before the fix, `./mml lab` printed nothing on a crash and
  `submit --dry` cut the message to "died with <Sig". Two workers changed
  their source form to get past a crash (m2 in round four, q1), and q1 marked
  four neighbours "probably hand-written" partly because the forms that would
  have settled it crashed.
- **The other two calls of `negate_rtx` in the binary keep the whole
  pointer.** Other functions called without a declaration may still be cut.
  The sign is the same: a segfault with a 32-bit-looking address in the
  backtrace.

### Function boundaries

- **A call left over from another stage's layout can split a function in the
  map.** ST13 and ST14 each call 0x8010D9F8 sixteen times. In those two
  stages that address is the middle of another function, so the splitter
  started a function there. ST03 and ST03B have a boundary 4 bytes early: the
  nop in the `jr ra` slot of func_8010D3E4 was given to the next function.
  ST18/func_80100B60 is the last five instructions of a routine whose start
  lies in a block filed as data.
- **The fixed function list does not let a boundary move.** `./mml verify`
  fails with "address set changed, reconcile boundaries first", and
  docs/MANUAL.md says a boundary change needs a reviewed map update. That is
  the owner's decision, so nothing was changed. The corrected symbol files,
  the C and the notes are in `.mml/bounds-prepared/`.
- **Test a boundary change in a private build first.** Copy the changed
  symbol files and C over a private tree of the verified commit and build
  that. With `func = 0xADDR; // type:func size:0xN` for the real function and
  `other = 0xADDR; // ignore:true` for the false start, ST13/func_8010D928
  (268 bytes), ST03 and ST03B func_8010D3E4 (32) and func_8010D404 (188)
  build byte-identical from C. The false-start name stays in the stage's
  symbol list, because the stage build hands every line of it to the linker
  and the sixteen calls still need the address.
- **ST14/func_8010D984 (172 bytes) is one instruction placement off.** With
  `(u8 *actor, u8 side)` every register agrees. The original copies the byte
  after the first call (`beqz v1` slot) and the draft before it (`jal` slot).
  The scheduler keeps source order when all costs are 1, so the copy was
  after the call in the original source, yet it sits in a saved register as if
  it were live across a call. Not solved. The forms tried are in
  `.mml/bounds-prepared/drafts/st14-forms/` (`d984_y1.c` is the closest).

### The main program

- **To keep the address of a small global in a register, the compiler must
  not think it cheap.** Declare a string at its real size
  (`extern char D_800979A4[8]`) and assign it to a local at two places in the
  loop (func_8001246C, h6; the second assignment leaves no code and may not
  be original).
- **`lui` where a scalar gives gp:** `extern s32 Moji_flag[];` with `[0]`
  (func_80063C30, h5); a constant address, `*(u32 *)0x80098A58`, where a
  header declares the name small (func_800158F0, w5; Sub_screen_rb_parts_calc,
  r8); or a struct one word below, declared in the body, `D_80098A54.flag`
  (func_8005ECE0, r6).
- **`sw sym; la s1,sym; addiu a1,s1,-4`:** an 8-byte struct `{s32 x, y;}`,
  `&D.y` taken after the store, `&D` passed (func_80052674, h5).
- **A global struct whose field is read with `lui; lw sym+off` at every use,
  also across calls:** a block-local pointer to the struct. **The field's
  address held in a register:** `Global.field` (func_8005F3D0, func_8005F608,
  r7).
- cd.c reaches small plain scalars with `lui`. `tools/gprel.py` picks gp only
  for symbols the original listing reaches through gp (w5).

### Geometry instructions

- **More macros that match:** gte_ldsz3 (mtc2 $17 to $19), gte_ldsz4 ($16 to
  $19), gte_stszotz (`mfc2 $12,$19; nop; sra 2; sw`), gte_stsxy3_gt3 with
  offsets 8, 20, 32. gte_lddp is given the address 0x1F8000EC (g2, g3;
  func_8002831C, g1).
- **In a mesh loop `count--` goes after gte_nclip,** or after gte_rtpt when
  the nclip is conditional, and before gte_stopz (g2).
- **A constant stays in the loop when the loop is longer.** Vertex numbers
  written as `(c & 0xFF0000) >> 16` and `(c & 0xFF000000) >> 24`
  (func_80027D94, g1), or a `u8 kind = code >> 5` local (func_8002D50C, g4).
- **`order + near - depth - 1`, not `&order[near - depth - 1]`.** Grey as
  `color = (shade << 8) | 0x24000000;` then `(shade | color) | (shade << 16)`
  (func_80027F78, g1). `0x2E000000 | (s << 16) | (s << 8) | s` in that order
  (func_8002CBDC, g3).

### Calls and declarations

- **A callee declared `void` elsewhere whose result is used:** call it
  through an `s32` cast (func_8005EC34 and func_8004B414 as callees;
  func_80015FE8, w5; h7).
- **Again: the declared return type changes the caller.** See "Start here".
  When the header's type is wrong for the definition, remove the header line
  and declare the function in its own file (Sce_flag_on, lead).
- **A draft must agree with a later declaration in the same file.** Two
  boundary drafts failed "conflicting types" on a declaration further down
  (`void func(void *);`, `M2C_UNK func(s32, s32);`). Keep the file's
  signature and copy the argument into a typed local on the first line.

### Which register a value is in

- **`subu v0,v1,v0` against `subu v0,v0,v1`, with the `mflo` registers
  shifted:** the result variable is assigned twice further down. Reuse the
  difference locals (func_800441CC, r4).
- **Add uses that leave no code.** A `while` with `part++; continue;`
  repeated on the early path in place of a `for` (func_80048EA4,
  func_800497CC, func_8004AF28, h3). The same store written in both arms
  (func_80052B04, h5). A discarded call result kept in the inner counter
  (func_8003AD14, r3).
- **Fewer uses of a counter:** `i = 0; if (n > 0) do { } while (...)` in
  place of `for` (func_8002FA38, h1; it may then need an unused local for the
  frame, and is probably not original).
- **One variable for several jobs:** one `used`/`actor`/`i` for four loops
  (func_80052528, h5), one `ptr` plus the parameter with swapped roles
  (func_80064CB8, h5), one variable for the sector pointer and the copy
  destination (func_8001BB4C, w5), one `face` for the triangle list and then
  the quad list (func_8002B644, g3), one `digit` for all five table indexes
  (func_8005BFC0, r6).
- **Separate variables where the listing has separate registers:** a pointer
  per pair of blocks (Obj_work_flag_change, h1), the object pointer declared
  inside each block with one counter for the function (func_8002F420, h1).
- **`andi; move`:** shift the packed argument in place, `packed >>= 24;`,
  between `count1 = packed & 0xFF` and `count = count1` (func_80046B34, h3).
- **A copy that must not merge:** `kind &= 0xFF; shape = kind;` with an `s32`
  parameter and a narrow copy (func_8004A060, w2).
- **`*out++ = X; out++;`, not `*out = X; out += 2;`** (func_800329D4, r2).
  `u32` against `u8` locals changes order: a register set once and not `u8`
  is moved down to its use (func_8002D320, q1).
- **A mask loses `v0` when it also lives in another block:** reuse one `bits`
  variable (func_8001AEF0, r1). To keep one constant in `v1`, split its
  stores around the stores of other constants (func_80019DE0, r1).
- **`move v0,v1`:** `s32 selected` with `x4[0] = selected; if ((x4[1] =
  selected) != 0) x4[1] = selected + 1;` (func_80060618, r8). An `s32` local
  for a part or weapon number, not `u8`, removes an `andi`
  (Sub_screen_rb_parts_calc, func_80060618, r8).

### Through which pointer or address a field is reached

- **A field at a non-zero offset of a struct at a fixed address folds into
  the access. Offset 0 can be held in a register** (func_80049470, h3;
  func_80052B04, h5). `u16 *root = (u16 *)0x1F800120; root[0..2]` gives
  `0(reg)` for the first and direct addresses for the rest (func_800329D4,
  r2).
- **`(*(T **)0x1F800070)++`, or `quad = (*(Quad **)0x1F800070)++;`,** gives
  the extra copy of the pointer (func_80053B40, h6; func_800272D0, q1).
- **No walking pointer:** write `[k + j]` at every use and keep no index
  local (func_8003AD14, r3). `s16 table[]` read as `[(i + 1) * 4]` is not
  reduced to a walking pointer, `i * 4 + 4` is (func_800272D0, q1).
  `joint = (Joint *)(arg + (i * 4 + 0xF8))` inside the loop, with
  `scales[i + 1].x` (func_80033598, h1).
- **`addu at,at,idx; sb lo(sym+1)`:** an array of structs, `D[i].id`
  (func_8002E7A8, h1).
- **An object reached through base+0x58:** `player = &Player_work2; if
  (index == 0) player--;` (func_8002EA50, h1).
- **`((Scratch *)0x1F800100)->light[n]` keeps the header loads below the
  scratchpad stores** (func_80025874, h1).

### Tables and globals

- **A rectangle as an array with no size,** `x` set through a pointer, the
  other fields as their own symbols, the neighbours as one-member structs or
  a union (func_8001BB4C, w5).
- **A one-member struct `{s8 count;}` for a step counter** fixes register and
  order (func_800194C4, q1).
- **A global's address is moved out of a loop unless it is held in a user
  variable that is set in conditional code and used in more than one block**
  (func_8002EA50, h1).
- **`la s3` and `la s0` read at -2 and 0:** two walking pointers, one at
  `D_80098AFC - 4` (func_8001AEF0, r1). An 8-byte table: counter `i` with
  `offset = i * 8` inside the loop (func_80019DE0, r1).

### Order of loads and stores

- **A load-delay nop where the draft has an unrelated store:** write that
  store last in the source (func_80030EE8, lead).
- **A value that lives across calls can be scheduled above an earlier call.**
  Assign it after the call (func_800325D4, h1). `page = 0;` just before a
  call puts it in the call's delay slot (func_8001246C, h6).
- **The scheduler keeps source order unless an instruction with a cost above
  1 is involved** (a load, a multiply, a divide). So where two plain
  instructions stand in the listing is where they stood in the source (lead,
  from sched.c: priority, then dependence on the instruction just placed,
  then original order).
- **Read through a plain pointer, not a struct field, to keep a load below
  stores to constant addresses:** the compiler takes the struct access as
  independent and moves it (func_800329D4, r2). The reverse,
  `*(u32 *)packet` in place of the field (func_8002D50C, g4).
- **`diff - pitch > speed`, not `speed < diff - pitch`** (func_8003EEC0, h7).
  `y + (t >> 4) - (t + 0xF0)` for `addiu a1,-240; subu` (func_8001BB4C, w5).
  `ammo = x - 1;` in its own local (func_8005CCF4, r6).
- **`do { room = reach * span; } while (0);` keeps an `mflo` from sinking,**
  and a variable set once is scheduled differently from one set in many
  places (func_8004BDC8, w3).

### Branches, switches and shared code

- **Table entry 0 is not always case 0.** A constant added before the bounds
  test means the lowest case is minus that constant, here case -1
  (func_80067174, w5). The worker brief said "entry 0 is case 0" and is
  corrected.
- **Short arms merge only if the label before the shared call already
  existed** (from jump.c). To keep arms apart, write the following call in
  every arm, in an inner if/else too (func_80047354, w2).
- **Constants loaded ahead of the block that uses them were set in an earlier
  block.** Set them in both equal arms of an `if` (func_8005CCF4, r6;
  probably not original).
- **A store written in each of three if/else arms keeps an address in a
  register** (func_8002B2C8, g3). `visible |= 3` in every arm (func_8003C88C,
  h7).
- **`if (w == 8) level = X; else level = 0;`, not a preset and an `if`**
  (func_80034EB8, g4). `if (a && b) return 1; return 0;`, not
  `return a && b;` (func_8004BDC8, w3). One result set per arm, not two
  returns (func_8004E490, func_8004E750, h3). `if (test) n = 3; else n = 2;`
  moves a later `li a0` earlier (Sub_screen_rb_parts_calc, r8).
- **`c ? A : B` gives `beq` with B in the slot. `!c ? B : A` gives `bne` with
  A in the slot** (ST14/func_8010D984, lab only).
- **`if (k == 1 || k == 2)` gives `addiu -1; sltiu 2`** where a switch does
  not (func_8003AD14, r3). A `switch` with case 0x1C00 first for
  `beq 0x1800; bne 0x1C00` (func_8001246C, h6). A `u32` switch value gives
  `sltiu` in the compare tree (func_8006430C, r9).
- **Absolute value as `(x) < 0 ? -(x) : (x)` makes the join forget loaded
  values, so they are loaded again** (func_8004EF90, r5).
  `__builtin_abs(x) > K` and `(z < 0 ? -z : z) > K` differ in shape
  (func_80049C54, h3).

### Loops

- **A listing that counts down may be an upward `for`.** The sign is the end
  value left in the counter's register (func_80063334, h6).
- **`i = 0;` as its own statement before the pointer load,** and one variable
  per use (`to`, `from`) for a second loop (func_8002D0D0, h1).

### Arithmetic and widths

- **`(u16)(a * 2 - b)`, not `& 0xFFFF`,** for `lhu`/`lh` (func_80029C18, g2).
  A whole table read written twice inline, no local (func_8002A160, g2).
- **`x & 0x80000000` keeps the constant in a register, `(s32)x < 0` does
  not** (func_80053B40, h6).
- **`lbu; sb` of the same field: `bright += 0`** (func_80055CFC, h6).
  `*(s16 *)&pl->x116` for `ori v0,zero,0xfc00` (func_8003CD4C, w5).
- **`lw; sll 8; sra 16` beside an `lb` of the same word:** bit fields of 8,
  16 and 8 bits (func_8002EA50, h1).
- **`&table[buf][length - 1]` with `s32 length = 0x1000;`, not `[0xFFF]`**
  (func_800137D4, q1).
- **Read a halfword once into an `s32 word`, then `& 0xFF` and `>> 8`.**
  Sign-extend into an `s32` local before calls and shift after. Store a tag
  plainly and then the whole tag with an explicit mask: a bit field gives one
  store or a read back (func_8006430C, r9).

### Frame size

- **A pointer-difference range test,
  `(u32)order - *(u32 *)0x1F80003C < 0x2000`, leaves 8 frame bytes for each
  test** (func_800289A0, g1).
- **Block-scoped pointers add frame bytes:** a `T *t = &D[i]` in each store
  block gave the 24 bytes (func_80017B24, q1).
- **8 bytes each:** an unsigned `for` counter (g1), an `s16` local loaded
  from memory, which also shows as `lh; move` (func_8004BDC8, w3),
  `s8 step; step++` (func_80063C30, h5), testing or masking an `s8` field
  itself (func_80042B58, w2).
- **A merge of bits across two words,
  `((*in & 0xFF000000) >> 24) | ((in[1] & 0xF) << 8)`, gives a large frame
  with no dummy local** (func_800329D4, r2).
- With arrays and scalars whose address is taken, the scalars come after the
  arrays (g4).

### Source that leaves no instructions

New uses only. `do { } while (0)` for the order of saved registers
(func_8004920C, h3; func_80052674, func_80052B04, h5; func_80060618, r8). An
unused local (func_80051F08, r5; func_8002831C, func_80028F90, g1). Every one
of these is exact and possibly not what the original said. They are the first
things to look at again in a readability pass.

### Twin locations

- **A function matched in one stage is not yet matched in every stage that
  holds the same bytes.** After the round-five merge, 866 stage locations in
  65 distinct functions were still assembly although byte-identical C existed
  elsewhere. `.mml/split5-lists/twinfill.py` copied the C through the normal
  submit path: 548 exact, 313 not placed. The 313 fail on declarations
  ("conflicting types", "too few arguments to function `func_80031824'"),
  not on the code. The verified figure counts distinct functions, so these
  do not change it. They are ordinary work for the cheap model.
- **Added the same day: a second fill with three repairs placed 258 of the
  313** (`tools/verify/twinfill.py`, batch `split9`). A type the target file
  lacks is brought along with the function. A callee the target file declares
  with more parameters is called through a cast with the return type the
  twin's file gives it, `((void (*)())func_80031824)(...)`. A function the
  target file calls before it is defined, and so declares as returning int,
  is defined `s32` in place of `void`. None of the three changed an
  instruction in any of the 258. 55 are left: the copied C names a struct
  member the target's type lacks (`routine_0`, 20 of them), defines
  `struct WORK` a second time (8), or differs by one to three instructions
  (12).
- **Added after that: the 55 are placed too** (`c953304`, batch `split10`,
  one cheap worker). A copy that clashes with a shared type does not need the
  type: `*(s8 *)&Game_work == 3` for `Game_work.routine_0`,
  `work[0x34B]--` for a named field, the number for an undeclared constant,
  and `void f(void *arg) { u8 *work = arg; ...` where the file declares the
  function another way. All 13 functions were exact at every location with
  such a draft.

### What is left

24 functions, 2,292 bytes. None of them waits for a C draft.

- **Seven stage rows with a wrong boundary** (680 bytes): ST14 func_8010D984
  and func_8010D9F8, ST13 func_8010D928 and func_8010D9F8, ST03 (and its copy
  ST03B) func_8010D3E4 and func_8010D400, ST18 func_80100B60. See "Function
  boundaries".
- **Sixteen routines written in assembly in the original** (628 bytes),
  0x800175D8 to 0x8001786B in the main program, one source file by the look
  of it. They save and replace `sp` (func_800175D8, func_800175FC,
  func_80017618, func_80017668), copy memory with loops that branch to their
  own entry and change the argument registers in place (func_800176A4,
  func_800176DC, func_80017734), use registers in an order this compiler
  never picks in a leaf (func_8001782C, func_800177F8) or leave a nop in a
  slot the compiler always fills (func_80017820, func_800177CC,
  func_800177E0). func_80017860 is `break 1,6; jr ra`. func_800175F8,
  func_80017614 and func_80017680 are lone nops between them. Tried again
  with the fixed compiler: `do { *p = 0; } while (p++ != end);` gives the
  loop of func_800177CC plus one copy (`move v0,a0`) and the operands of the
  `bne` the other way round, and `for (;;)` with a `break` tests before the
  first store. No C form was found for any of the sixteen.
- **func_8002E3D0** (984 bytes), between the two other-assembler functions.
  g4's evidence: `t7 + 0x200` is not folded to a constant, no loop has a
  walking pointer, and `t8 = clut << 16` is set and never read, which this
  compiler deletes for every ordinary variable. Either the function was
  tuned by hand in the compiler's output, or its file had register variables
  at file scope (`register ... asm("$15")`), which the project rule against
  pinning forbids. A lab version with such variables gives most of the
  registers and is not exact (`.mml/split5-reports/g4.md`). The owner
  decides.
- **Not in the count at all:** stage code filed as data. ST18 block 0x800
  (2,912 bytes), ST1B 0xa1c (1,420), ST0C, ST0CB and ST0CC 0x92c (2,692
  each). Adding it is also a change to the fixed list.
- **Carried over:** the type of `Moji_flag`; one shared header for the
  geometry macros; D_80098AC4 is declared two ways (func_80052674,
  func_80051F08) because `tools/gprel.py` turns `D_80098AC0+4` into a gp
  form (h5, r5).

## 2026-12-26 — CLOSE-OUT: THE LIST CORRECTED, CODE THAT WAS FILED AS DATA, AND THREE COMPILER RULES THAT ENDED THE LAST PUZZLES

From `bca8f12` to `41197ae`, batch `split11` and lead work. Every function on
the corrected list is C at `41197ae`. Seventeen functions that were assembly
in the original are counted apart (`tools/verify/baseline/by_hand.csv`).
`./mml status` gives the figures.

### The fixed list can be corrected, with a record

- **The July list stays as it is. Corrections sit on top of it**, one row
  each, in `tools/verify/baseline/amendments.csv`. The reason, the evidence
  and the owner's approval for each are in
  `tools/verify/baseline/AMENDMENTS.md`. A correction cannot drop a listed
  address, overlap another row, remove verified C or count anything as C.
  `tools/verify/test_compare.py` holds those rules.
- **How to prepare one:** make the change in a private build, run
  `./mml verify --staged` (it fails at the list check and still leaves
  `audit.csv` in the newest `.mml/runs/` folder), then
  `tools/verify/propose_amendment.py AUDIT.csv ID` prints the rows.
- **A function that was assembly in the original is not a decompilation
  target.** It goes in `by_hand.csv` with the evidence, keeps its bytes, and
  is reported on its own line. It must not be built from C.

### Code that was filed as data

- **Five stage programs began with code that the layout called read-only
  data** (ST18, ST1B, ST0C and its two copies). The sign: the "data" starts
  with a jump table whose targets lie inside the block itself, and words such
  as `27bdffe8` (`addiu sp,sp,-0x18`) follow it.
- **Listing it:** change the block to `c` in the stage's yaml, add the
  function symbols, put `INCLUDE_ASM` lines in the C file, and add the rows as
  a correction. A private build with the blocks typed `asm` shows the new rows
  before anything tracked changes.
- **Placeholders went above the file's own type definitions**, so drafts for
  them had to stand alone (their own typedefs, access by offset). The twin
  fill failed there for the same reason ("parse error before `*'").

### Three compiler rules, read from the scheduler's source

Each was found by reading `sched.c` and `global.c` of GCC 2.7.2 next to the
pass dumps (`./mml lab --passes DIR FILE`), not by trying forms.

- **First scheduling pass: an instruction that starts the life of a register
  set once is placed directly above its first user.** `adjust_priority` gives
  it the block's top priority the moment it becomes ready. A register that is
  set twice does not get this, and keeps its source position among its
  equals. In `lab.i.sched` the line reads
  `ready list at T-2: 8 (7f000001) 16 (7f000001)`: both raised, so the later
  one in the source wins.
  *ST14 func_8010D984:* the original copies the `u8` parameter after the
  call's result is taken (`move v1,v0; beqz v1; move s2,s1`). That needs the
  result variable to be set twice. Source: hand the pointer to a second
  variable at the end of both arms of the inner `if`, and take it back after
  the join. A copy and its return inside one run of code are removed as
  doing nothing. Across a join they survive until allocation, where both
  variables get the same register and the copies vanish.
- **Which saved register a value gets: the order is `floor(log2(refs)) *
  refs / length`**, highest first, where length is the number of
  instructions the value lives across (`lab.i.lreg`: "Register 72 used 4
  times across 30 insns"). References inside a loop count double. When two
  values are a few percent apart and come out swapped (`s0` and `s1`
  exchanged everywhere, nothing else wrong), put one statement that uses the
  right one inside `do { } while (0);`. ST14 func_8010D984 needed this after
  the three copies above lengthened `actor`'s life from 27 to 30.
- **Second scheduling pass: among ready instructions of equal priority it
  takes stores first, then loads, then the rest, and a load is never placed
  directly above a store.** Bottom-up, so "takes first" means "ends up
  lowest". A constant load or a pointer load whose users come late therefore
  floats up past whole runs of `li; store; store`, and stops at the first
  pair whose `li` came before it after the first pass.
  *ST0C func_80100A40:* `lw a2,D_801129A0; li a1,-1` sat five lines too low.
  The cure was the statement order: assign x, then y (the `-1`), then z, as a
  person would write a position. Before trying anything else on a run of
  constant stores, put the statements in field order.

### Smaller rules from this round

- **A `u8` parameter whose caller does not narrow the argument:** define the
  function old-style (`f(actor, side) u8 *actor; u8 side; {`) and declare it
  with empty brackets. A prototype with `u8` makes the caller add
  `andi a1,a1,0xff`. An `s32` parameter with a local `u8 side = arg1;` swaps
  the two parameter copies at the top.
- **Three halfword fields copied to three word fields shifted left 16:** read
  them into `s32 x, y, z` first, then store (s1, ST18 func_801004C8).
- **A constant loaded before a multiply and held in an argument register
  until a `jal` slot:** hold it in a variable and pass it as one more
  argument (s1, ST18 func_80100318). The source then says something the
  original likely did not: flagged for the readability pass.
- **A constant shared by two stores is loaded too late or into the wrong
  register:** move the first store that uses it to the top of its block. The
  scheduler still emits the store where it was (o1).
- **A `beqz` slot takes the `i - 1` from the loop's end:** write
  `i = 3; do { } while (--i >= 0);` in place of `for` (o1).
- **`D_800C356C++` matched where `D_800C356C += 1` did not** (s3, ST0C
  func_801008FC). Try the other spelling before anything larger.

### Source flagged for the readability pass

Exact, and written in a way the original authors likely did not. Both say
so in a comment in the source:
ST14 func_8010D984 (second pointer variable, loop that runs once) and
ST18 func_80100318 (three tests of `actor`, an empty `if`/`else`, one extra
argument to `RotMatrixY`).

ST18 func_8010081C got its C and its comment as a copy of func_801007C0. The
comment says "first face animation script" and may mean the second. Nobody
has checked.

## 2026-12-27 — WEAPONS AND SUPPORT: THREE LOAD ADDRESSES, TWO TOOL FAULTS THAT LOOKED LIKE SOURCE, AND STATEMENT ORDER BEFORE BARRIERS

(Dated by the verification records, which are in UTC. The commits carry
local time and say 2026-12-26.)

From `6cd4284` to the commit that adds this section, batches `arm1` to
`arm5`. The 12 weapon programs and the support program were listed (176
locations, 121 distinct functions to write) and are C throughout.
`./mml status` gives the figures.

### Programs that load somewhere else

- **Word 3 of a program chunk's header is its load address.** Stages load at
  0x80100000, the weapon programs at 0x800D8800 and the support program at
  0x801D8000. `tools/verify/origins.py` reads each program's origin from its
  layout, and the audit checks it against that header word. Any tool that
  assumed the stage address was wrong for these 14.
- **Before listing a block of unlisted code, check the cuts by script:** no
  branch crosses a cut, every function ends in a return, and no function is
  two joined. All 176 passed. The groundwork was then one commit with
  placeholders, verified before any worker started.

### When many parked drafts differ in the same single instruction, it is a tool

Twenty-three first-pass drafts were parked with one difference each, always
the same: `addu $at,$at,reg` where the original has `addu $at,reg,$at`, or
the reverse. Three workers reported it as "not source". They were right.

- **The operand order of that `addu` is decided by the symbol's name** in
  the assembler step (`ASPSX_REGFIRST_SYM_PREFIXES`). The weapon programs'
  own data lies at 0x800D8800 to 0x800DA000, and a name `D_800D…` is on
  that list for the main program. Counted in the original weapon code: 50
  places put `$at` first on such data and none put the register first.
  **Cure: the weapon programs' own data is named `W_ADDRESS`**, in each
  program's symbol list. No tool changed. All 23 drafts were exact
  without another edit.
- **A multiply result, one plain load, then the next multiply:** the
  original always has one `nop` after the load. Our step added none when
  the multiply did not read the load (ARM10R func_800D8D08, twice).
  `tools/verify/patches/maspx-load.patch`.
- **How to settle a suspected assembler rule: count it in the programs.**
  The built programs of a verified run are the originals, byte for byte
  (`.mml/runs/COMMIT-*/focus/build/*.elf.bin` and `rock_neo.exe`). Decode
  the words, find every place the pattern occurs, and count the cases for
  and against the rule. For the pause it was 112 for and none against, in
  45 distinct programs, and took a 30-line script. Change the step only
  with that count in the commit message, then run the full verification:
  every other program must still match.
- **Change a tool in a second copy of the repository while workers are
  using the first** (`git worktree add`, the link to the disc files,
  `./mml setup`, `./mml verify --staged` there, then `git cherry-pick` when
  the workers are done and `./mml setup` again to upgrade the installed
  step). A tool edit in the workers' checkout stops their trials.

### A jump table that another program's symbol names

SUPPORT func_801D8824 switches through twelve words at 0x801D8000, the very
first words of the program. The main program's symbol list calls that
address `SUPPORT_PROGBIN_LOAD_ADDRESS`, so the listing shows no `jtbl_`
name and `./mml brief` says "no named jump table".

- `./mml switches --own` was right to start the C file's read-only data
  there. Its build failed because the function was still a placeholder,
  and a placeholder cannot bring a table of that name with it.
- **Place such a function and its table in one commit.** Until then the
  table stays in the plain `rodata` piece.
- The lead first read those words as a table of entry points and said so in
  commit `34aaee0`. The correction is in `5a9d484`. Worker h1 found it by
  reading what the function does with the words.

### Statement order before barriers

SUPPORT func_801D85D4 was two instructions off for two workers: a halfword
load and a constant in each other's place. Both kept the loads low with an
empty `do { } while (0);` and tried forms around it for most of a budget.

- **No barrier was needed. Three stores were in another order.** The
  original zeroes two fields and then stores -0x150 to the third. With that
  order the loads stay where the original has them.
- **How it was found: every order was compiled.** A 60-line script wrote
  each order of the six middle statements into the draft, ran `./mml lab`
  on it, and compared the instruction list with the original's. 360 orders
  took 13 seconds; 20 are exact, all with the constant store after the two
  zeros.
- **Rule: when statements do not depend on each other and a draft is off by
  where a load or a constant sits, search their orders by machine before
  writing another form by hand.** And when a draft holds only with an empty
  loop, take the loop out and search the orders first.
- One other function was matched with an empty loop this round, SUPPORT
  func_801D8CC8. It may fall the same way and is listed below.

### More lines for the look-up table (what the listing shows, what to write)

- `move a0,s0` missing from the first `beqz` slot, a `li` there instead:
  `if (a) X; else if (f()) X; else {...}`, not `a || f()`.
- `lbu; addiu; sb; sll 24; beqz`: `--*(s8 *)p == 0`.
- `x - ((r & 0xF) + 0x10)` folded by the compiler: put the bracket in a
  local. `y + (n * 12 + 0x60)` regrouped: the same, in a local declared in
  that block. One function-wide local gets the wrong register.
- `addiu` on `rand() & 0x1F` done before the other operand is loaded: write
  `*(s16 *)p + 0x80 + (rand() & 0x1F)`, not `+ ((rand() & 0x1F) + 0x80)`.
- A load of a global floats above a store: read the global as `D[0]` of an
  array, or declare the destinations `extern u16 D[];` and store to `D[0]`.
  A load from a fixed address (0x1F800002) stuck below stores to an object:
  write those stores as struct fields, not `*(u16 *)(p + 0xAE)`.
- A reload or `sll` missing after a store on one branch: use the same
  symbol for that store and the later read, not a `*(&base + off)` alias.
- `ori v0,s0,1; andi v1,v0,0xff`: one `s32` variable assigned twice, then
  `(u8)`.
- `srl` where `(v * 15) >> 3` stored to `s16` gives `sra`:
  `(u32)(v * 15) >> 3`. `srl` in both arms of an absolute value:
  `ABS_BY_SIGN(x * K) >> 8` with no unsigned cast around it.
- The `lbu` of a field must come before the `lbu` of a global in a compare:
  write `field > global`, not `global < field`.
- A loop's `break` block placed far after the loop: the compiler moves it to
  the first unconditional jump after the loop. Write the if/else after the
  loop with the shared call in both arms, which makes one.
- A global's address held in a register (`lui/addiu`, then `0(s0)`): take
  `u8 *step = &D_x;` and use `*step`. `la v1,sym; lbu 0(v1); sb 0(v1)` where
  `x++` gives direct addresses: reach it as a member of a declared struct
  or an array element (`((s16 *)&D)[5]--`). A cast struct
  `(*(T *)&D).f--` always gives direct addresses.
- A global reloaded right after its store: put `x--` and `x++` in the two
  arms of an `if`, not one store after a `?:`. `bnez; li 27; li 3; sb` in
  v0: store in each arm; a local or `?:` puts the value in v1.
- A table-index load too late among index arithmetic: build the offset in
  one variable set several times, `offset = T[..]; offset <<= 1; offset +=
  row << 3;`. `*= 2` does not do it, `<<= 1` does.
- The last two loads of a run of field copies sit too early: write the
  stores in field order and `step++`, not `step += 1`.
- A colour from one level: `K | (s << 16) | (s << 8) | s` gives
  `sll 16; sll 8; or K` in the original's order.
- GPU packet link: 24-bit bit fields (`quad->next = head->next; head->next
  = (u32)quad;`) gave the original's loads and registers. Masks did not.
- A word-aligned 4-byte record on the stack read as bytes:
  `struct { u8 f[4]; } r; *(s32 *)&r = table[i][0];`.
- Extra walking pointers in a loop over structs: `part = &parts[i];` as the
  first line of the body, with `T *parts = (T *)ADDR;` outside.
  `&((T *)ADDR)[i]` does not work.
- An `i * 2` table index turned into a walking pointer with the table's
  address in a saved register: the loop is too short for the compiler to
  leave the address in. `lab.i.loop` shows the decision. A longer body
  (a copy through a local, a store in each arm) is folded away later and
  keeps the address in. Flagged below.
- `&table[buf][0xFFF]` folded into the base: use a variable
  `length = 0x1000` and `[length - 1]`, as `game.c` does.
- `move v1,v0; bnez v1` after a call, with the result not used again in
  sight: the result has a second test whose two arms are the same call. The
  arms merge late and only the copy remains. Flagged below.

### Mistakes of the lead, and what replaces them

- `./mml verify --staged | grep … && git commit` committed a build that had
  failed: the pipe hides the exit status. **Gate the commit on the command
  itself:** `if ./mml verify --staged > LOG 2>&1; then git commit …; fi`.
  The commit was undone at once and was never pushed.
- New tool files left untracked made `./mml verify` refuse to run after a
  merge. Commit tools, or build them in another copy, before a merge is due.

### Source flagged for the readability pass

Exact, and written in a way the original authors likely did not. Each says
so in a comment in the source:
ARM13R func_800D8A88 (a second test of the hit result with the same call in
both arms), SUPPORT func_801D9388 (a store through a local and the table
read again in both arms), and SUPPORT func_801D8CC8 (an empty loop between a
block copy and the loads after it; try the statement orders).

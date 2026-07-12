# func_80053B40 — reconcile + push-to-0 progress (bg/53b40-reconcile)

Resume bytecmp command (run from MAIN checkout, venv active):
```
cd /home/X/Documents/MML-D2-26 && source .venv/bin/activate
CPP=cpp tools/bytecmp.sh func_80053B40 .claude/worktrees/agent-a6786f513ddba61bd/notes/wip/53b40_draft.c 2>&1 | tail -8
```
(This worktree is tool-poor — asm/ and tools/maspx live only in the main
checkout. bytecmp auto-finds asm/rock_neo/nonmatchings/moji/ from main; point
it at the WORKTREE draft path above.)

## STEP 1 — RECONCILE VERDICT: **CASCADE, not regression** (2026-07-12)

Both drafts in 53b40_draft.c history are salvage; there is no pre-salvage dev
draft (file was born at commit d9982f6). The two salvage points measured:

| draft | commit | Moji_flag idiom | hard mismatches |
|-------|--------|-----------------|-----------------|
| prior salvage | d9982f6 | `extern u32 Moji_flag[]; Moji_flag[0]` | **455** |
| current (HEAD) | 4d77f3e (eba6103) | `extern u8 Moji_flag[8]; *(u32*)Moji_flag` | **426** |

The eba6103 salvage is an IMPROVEMENT (-29), NOT a regression. The commit's
"movable set now 5; wrong by 0x1F800070<->0x40000000 swap ONLY" framing was
describing the remaining *conceptual* blocker, NOT claiming a low count. 426 is
the correct current baseline; keep the current draft.

### Why 426 despite "one swap": it CASCADES the whole prologue/tail
The 0x1F800070<->0x40000000 saved-reg swap forces a 6th callee-saved reg
($s8/$fp) to be saved+restored for the hoisted 0x1F800070 address. That:
- changes the frame from the required 0x50 to 0x40 in the draft, AND
- draft emits MORE words than the reference (500 vs 495 — the extra $fp
  save/restore pair + inline `li 0x40000000` at the two blocks that lost $s7).

Consequence: EVERY stack-relative store/load offset shifts, so all prologue
saves ([3]-[13]), all epilogue restores, and every spill offset in the 522-insn
body mismatch. That single structural fault is what inflates the count to 426.

Diagnostic proof (bytecmp indices, expected vs actual):
- `[0]`  expected `B0FFBD27` (addiu $sp,-0x50) vs actual `C0FFBD27` (-0x40).
- `[3]`  expected `4800BFAF` ($ra@0x48) vs actual `3800BFAF` ($ra@0x38).
- `[28]` expected `71005026` (addiu $s0,$s2,0x71 = the +0x71 2nd base ptr) vs
         actual `801F033C` (lui $3,0x1F80 - the hoisted OTPTR address).
- `[30]` expected `0040173C` (lui $s7,0x4000 -> 0x40000000) vs
         actual `801F143C` (lui $s4,0x1F80 -> 0x1F800070). <- THE SWAP, verbatim.

=> Fixing the single movable-ranking issue (keep 0x1F800070 inline so
0x40000000 takes $s7) should collapse the bulk of the 426 at once.

## Current best count: **426** (baseline, current committed draft)

## STEP 2 — push toward 0
Plan (from 53B40_ANALYSIS.md): demote 0x1F800070 below 0x40000000 in cc1's
loop.c move_movables ranking so it is NOT hoisted into a 6th saved reg. The
original keeps 0x1F800070 as fresh `lui/ori` at all 4 sites.

### Attempts log
(to be filled as I iterate)

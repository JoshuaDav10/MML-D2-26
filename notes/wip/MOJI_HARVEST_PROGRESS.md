# MOJI HARVEST PROGRESS (bg/moji-harvest)

Background agent harvesting small moji.c stubs into matches.
Branch: `bg/moji-harvest` (off dev HEAD 3fe98cf). NEVER push; foreground re-gates.

## Worktree setup notes (for resume)
This is an isolated worktree. Build inputs are UNTRACKED in git and were copied
from the main repo `/home/X/Documents/MML-D2-26`:
- submodules tools/maspx, tools/splat, tools/asm-differ (git submodule init
  failed on pinned asm-differ commit; copied dirs from main instead)
- disks/us, assets/, asm/, rock_neo.ld
Baseline `make CPP=cpp check_rock_neo_only` = OK before any edits.
Activate venv: `source /home/X/Documents/MML-D2-26/.venv/bin/activate`

## Verify recipe (every function)
```
touch src/rock_neo/*.c && rm -f build/rock_neo.elf && make CPP=cpp build_rock_neo_only 2>&1 | grep -iE 'error:|Error [0-9]'
make CPP=cpp check_rock_neo_only   # must print OK
```

## MATCHED (committed)
- func_8005A598 — script2 range-select + x44 offset-table jump. Idiom: the
  in-range test must be written as the POSITIVE `if` body to get the target's
  arm order (both `slt`+`bnez` jump to the same s[4] block as fall-through-else):
  `if (s2[1] <= lim && lim <= s2[2]) b=s2[3]; else b=s2[4];`. Game_work.x60 is
  a SIGNED s16 read at raw offset — game.h places it wrong (0x58) and as u16,
  so use `*(s16*)((u8*)&Game_work + 0x60)` (signed lh + slt). Store order in
  the table arm: `base=m->x44; m->xC2=b; m->x48=m->script2=base+((u16*)base)[b];`
  (near-clone of matched func_80055438).

## ATTEMPTED + REVERTED
(none yet)

## REMAINING INCLUDE_ASM STUBS (moji.c) — smallest first
46 func_80053AA4, 48 func_80053788, 48 func_80058C28, 50 func_80056778(PARKED-giant genus),
53 func_80057924, 55 func_800548C4, 55 func_80058DEC, 58 func_80057744, 59 func_80059660,
62 func_8005958C, 65 func_80057C2C, 73 func_80059D20, 76 func_8005851C, 77 func_800554E4,
83 func_800563A8, 84 func_8005861C, 84 func_80058AEC, 85 func_8005AB78, 85 func_8005B85C,
86 func_80055688, 87 func_80054450, 87 func_800577FC, 88 func_80056280, 91 func_800572C8,
92 func_80057408, 94 func_80057574, 108 func_8005B454, 115 func_80059728, 119 func_80057E50,
131 func_80059B44, 132 func_800592FC, 142 func_80055868, 146 func_8005BCE4, 154 func_8005A634,
167 func_8005B5D8, 174 func_80054BEC, 175 func_800598C8, 204 func_8005A874, 204 func_8005B98C,
209 func_800587F8, 257 func_80056D10, 266 func_80055CFC, 271 func_80058F18,
(SKIP per prompt: 80053B40, 80056778, 80056820, 80057FF8, 80059E74, 8005ACA8,
 80054E54 — giants/parked/owned by others)

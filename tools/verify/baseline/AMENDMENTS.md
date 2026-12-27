# Corrections to the fixed function list

`july.csv.gz` is the list of functions every verified figure is measured
against. It was written once, at `0ebc1b6`, and is never edited. Where the
list itself is wrong, the correction is recorded here and in
`amendments.csv`, and `./mml verify` applies it on top of the July list.

Rules, enforced by `tools/verify/compare.py` (`amend`) and its tests:

- A correction cuts listed code another way, or lists code that had been
  filed as data, or both. It never drops a listed address: every address of
  a row it removes is in a row it adds. The rows it adds overlap no other
  listed row.
- It can never remove a row that was verified C and never grants C. A row it
  adds counts as assembly until a build proves it is C, and its bytes are
  checked against the disc like every other row.
- Each correction needs the owner's yes, a reason and evidence, written
  below. Append new entries. Do not edit old ones.

To prepare one: stage the change to the stage's symbol list or layout, run
`./mml verify --staged` (it will refuse the build but leaves `audit.csv` in
its run folder), then run `tools/verify/propose_amendment.py AUDIT.csv ID`
and review what it prints.

## 2026-12-26: four functions cut in the wrong place

Approved by the owner on 2026-12-26. Seven listed rows become six, and one
of the six has the same bytes as a function already counted, so the number
of distinct functions goes from 8,186 to 8,183 and the bytes from 2,220,248
to 2,220,216.

The splitter starts a function wherever a call lands. In these stages a call
lands inside a function, so the list cut that function in two. No C function
compiles to half a function, so the rows could never be matched as listed.

| id | Listed in July | Corrected | Evidence |
| --- | --- | --- | --- |
| `cut-ST13` | func_8010D928 (208 bytes), func_8010D9F8 (60) | func_8010D928 (268) | Sixteen calls to 0x8010D9F8 are left over from another stage's layout. One frame set up at 0x8010D928 is torn down after 0x8010D9F8. C for the whole function builds byte-identical. |
| `cut-ST14` | func_8010D984 (116), func_8010D9F8 (56) | func_8010D984 (172) | The same sixteen calls. One frame spans both rows. Not yet C: one instruction is placed differently. |
| `cut-ST03`, `cut-ST03B` | func_8010D3E4 (28), func_8010D400 (192) | func_8010D3E4 (32), func_8010D404 (188) | The cut was 4 bytes early: the instruction at 0x8010D400 is the nop in the delay slot of func_8010D3E4's `jr ra`. C for both functions builds byte-identical. ST03B holds the same bytes as ST03. |

The false starts stay in each stage's symbol list as plain addresses
(`// ignore:true`), because the stage build hands every line of that list to
the linker and the calls still need the address.

## 2026-12-26: seventeen functions that were assembly in the original

Approved by the owner on 2026-12-26. These rows stay in the list and stay
assembly. `by_hand.csv` names them, and the verified figures count them
apart: they are in neither side of "functions in C out of functions", and
`./mml status` prints them on a line of their own. The checker refuses a
listed row whose bytes differ from the list or that a build produced from C.
If a C form is ever found for one, take it off the list.

**Sixteen routines written in assembly** (`written`, 628 bytes),
0x800175D8 to 0x8001786B in the main program, one source file by the look
of it. This compiler cannot have produced them:

| Functions | Evidence |
| --- | --- |
| func_800175D8, func_800175FC, func_80017618, func_80017668 | They save and replace `sp`. C has no way to say that. |
| func_800176A4, func_800176DC, func_80017734 | Loops that copy memory, branch back to their own entry and change the argument registers in place. |
| func_8001782C, func_800177F8 | Leaf routines that use registers in an order this compiler never picks. |
| func_80017820, func_800177CC, func_800177E0 | A nop sits in a delay slot this compiler always fills. The nearest C, `do { *p = 0; } while (p++ != end);`, gives one more instruction and the branch operands the other way round. |
| func_80017860 | `break 1,6` followed by `jr ra`. |
| func_800175F8, func_80017614, func_80017680 | A lone nop between two of the routines above, listed as a function. |

**One function no C form reproduces** (`tuned`, 984 bytes): func_8002E3D0.
It adds `0x200` to a register where this compiler folds the constant, no
loop has a walking pointer, and it sets `t8 = clut << 16` and never reads
it, which this compiler deletes for every ordinary variable. Either the
compiler's output was tuned by hand, or the file had register variables at
file scope (`register ... asm("$15")`). The project rule against pinning a
register forbids the second, and a trial with such variables was close but
not exact, so which of the two it was is not known. The owner chose to keep
the rule and leave the function as assembly.

Effect on the figures: the main program goes from 1,105 of 1,122 functions
to 1,105 of 1,105, with 17 functions (1,612 bytes) counted apart.

## 2026-12-26: stage code that had been filed as data

Approved by the owner on 2026-12-26. Five blocks at the start of a stage's
code were typed `rodata` in the stage layout, so their functions were in no
figure. Disassembly shows each block is code from its first instruction to
its last: function prologues, `jr ra` returns and calls throughout, and a
build with the blocks typed as code is byte-identical.

| id | Stage | Block (file offset) | Rows added | Bytes |
| --- | --- | --- | --- | --- |
| `code-ST18` | ST18 | 0x804 to 0x1360 | 21 | 2,928 |
| `code-ST1B` | ST1B | 0xA1C to 0xFA8 | 8 | 1,420 |
| `code-ST0C`, `code-ST0CB`, `code-ST0CC` | ST0C and its two copies | 0x92C to 0x13B0 | 4 each | 2,692 each |

`code-ST18` also removes one listed row. func_80100B60 (20 bytes) was the
last five instructions of func_80100AE8, whose first 120 bytes lay in the
block. The row added for func_80100AE8 (140 bytes) covers it. The word at
0x80100000 in ST18 is data and stays data.

Effect on the figures: 41 rows are added and one removed. The three ST0C
stages hold the same bytes and eight of the new rows already have the
bytes of a matched function, so the number of distinct functions that can be
C goes from 8,166 to 8,190 and the bytes from 2,218,604 to 2,225,448. The
percentage goes down until the new functions are matched: it was measuring
less code than the stages hold.

## 2026-12-26: the weapon programs and the support program

Approved by the owner on 2026-12-26, in answer to the audit of that day
(`docs/AUDIT-2026-12-26.md`): "do both". The 12 weapon programs
(`ARM01R` to `ARM13R`, there is no program in `ARM04R`) and the support
program (`SUPPORT`, and `SUPPORT2` with the same bytes) had their whole
program typed `data` in their layouts, so their functions were in no
figure. They are the game's own code, built by the same compiler as the
stages.

Evidence: each program is one word or a run of jump tables, then code from
the first function prologue to the last return, then data. The splitter
found 176 functions. A check of every cut found no branch that crosses
one, no function without a return at its end and no second function hidden
inside one. A build with the code typed as code is byte-identical for all
14 archives.

A weapon program loads at `0x800D8800` and the support program at
`0x801D8000`, not at the stage address. The audit now reads each
program's address from its layout and checks it against the chunk header
(`tools/verify/origins.py`).

| id | Program | Rows added | Bytes |
| --- | --- | --- | --- |
| `code-ARM01R` | ARM01R | 6 | 1,088 |
| `code-ARM02R` | ARM02R | 5 | 2,052 |
| `code-ARM03R` | ARM03R | 6 | 1,556 |
| `code-ARM05R` | ARM05R | 12 | 3,500 |
| `code-ARM06R` | ARM06R | 9 | 2,188 |
| `code-ARM07R` | ARM07R | 4 | 1,060 |
| `code-ARM08R` | ARM08R | 6 | 2,248 |
| `code-ARM09R` | ARM09R | 18 | 3,828 |
| `code-ARM10R` | ARM10R | 8 | 2,644 |
| `code-ARM11R` | ARM11R | 6 | 2,172 |
| `code-ARM12R` | ARM12R | 7 | 1,912 |
| `code-ARM13R` | ARM13R | 5 | 1,792 |
| `code-SUPPORT` | SUPPORT | 42 | 15,712 |
| `code-SUPPORT2` | SUPPORT2 | 42 | 15,712 |

Effect on the figures: 176 rows are added and none removed. The rows are
counted with the stage code, since they are built and matched the same
way; the printed label becomes "Stage, weapon, support". 126 of the
functions are distinct (41,500 bytes) and 5 of those already have the
bytes of a matched function. The percentage goes down until the new
functions are matched: it was measuring less code than the disc holds.

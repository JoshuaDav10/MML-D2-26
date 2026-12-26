# Corrections to the fixed function list

`july.csv.gz` is the list of functions every verified figure is measured
against. It was written once, at `32f68d5`, and is never edited. Where the
list itself is wrong, the correction is recorded here and in
`amendments.csv`, and `./mml verify` applies it on top of the July list.

Rules, enforced by `tools/verify/compare.py` (`amend`) and its tests:

- A correction either cuts one stretch of listed code another way, and then
  covers exactly the same addresses, or lists code that had been filed as
  data, and then touches no listed row.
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

#include "common.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_80101094[])(u8 *);

extern u8 D_80100C88[];
extern u8 D_80100CC8[];
extern u8 D_80100CCC[];
extern u8 D_80100CD0[];
extern u8 D_80100CD4[];
extern u8 D_80100D58[];

/* Points the scene system's scratchpad slots at this stage's tables. */
void func_80100030(void) {
    *(u8 **)0x1F800058 = D_80100C88;
    *(u8 **)0x1F80005C = D_80100CC8;
    *(u8 **)0x1F800060 = D_80100CCC;
    *(u8 **)0x1F800064 = D_80100CD0;
    *(u8 **)0x1F800068 = D_80100CD4;
    *(u8 **)0x1F80006C = D_80100D58;
}

INCLUDE_ASM("config/overlay/splat.us.ST01/../../../asm/ST01/ovl0__PROGBIN_R3_ST01.BIN/nonmatchings/Code80100030", func_80100098);
INCLUDE_ASM("config/overlay/splat.us.ST01/../../../asm/ST01/ovl0__PROGBIN_R3_ST01.BIN/nonmatchings/Code80100030", func_801001EC);
INCLUDE_ASM("config/overlay/splat.us.ST01/../../../asm/ST01/ovl0__PROGBIN_R3_ST01.BIN/nonmatchings/Code80100030", func_8010022C);
INCLUDE_ASM("config/overlay/splat.us.ST01/../../../asm/ST01/ovl0__PROGBIN_R3_ST01.BIN/nonmatchings/Code80100030", func_801002BC);
INCLUDE_ASM("config/overlay/splat.us.ST01/../../../asm/ST01/ovl0__PROGBIN_R3_ST01.BIN/nonmatchings/Code80100030", func_801002C4);
INCLUDE_ASM("config/overlay/splat.us.ST01/../../../asm/ST01/ovl0__PROGBIN_R3_ST01.BIN/nonmatchings/Code80100030", func_801002CC);
INCLUDE_ASM("config/overlay/splat.us.ST01/../../../asm/ST01/ovl0__PROGBIN_R3_ST01.BIN/nonmatchings/Code80100030", func_801002D4);
INCLUDE_ASM("config/overlay/splat.us.ST01/../../../asm/ST01/ovl0__PROGBIN_R3_ST01.BIN/nonmatchings/Code80100030", func_801002DC);
INCLUDE_ASM("config/overlay/splat.us.ST01/../../../asm/ST01/ovl0__PROGBIN_R3_ST01.BIN/nonmatchings/Code80100030", func_801002E4);
INCLUDE_ASM("config/overlay/splat.us.ST01/../../../asm/ST01/ovl0__PROGBIN_R3_ST01.BIN/nonmatchings/Code80100030", func_80100400);
INCLUDE_ASM("config/overlay/splat.us.ST01/../../../asm/ST01/ovl0__PROGBIN_R3_ST01.BIN/nonmatchings/Code80100030", func_8010045C);
INCLUDE_ASM("config/overlay/splat.us.ST01/../../../asm/ST01/ovl0__PROGBIN_R3_ST01.BIN/nonmatchings/Code80100030", func_8010049C);
INCLUDE_ASM("config/overlay/splat.us.ST01/../../../asm/ST01/ovl0__PROGBIN_R3_ST01.BIN/nonmatchings/Code80100030", func_801006A0);
INCLUDE_ASM("config/overlay/splat.us.ST01/../../../asm/ST01/ovl0__PROGBIN_R3_ST01.BIN/nonmatchings/Code80100030", func_801006A8);
INCLUDE_ASM("config/overlay/splat.us.ST01/../../../asm/ST01/ovl0__PROGBIN_R3_ST01.BIN/nonmatchings/Code80100030", func_8010080C);

void func_801008C0(u8 *work) {
    D_80101094[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST01/../../../asm/ST01/ovl0__PROGBIN_R3_ST01.BIN/nonmatchings/Code80100030", func_801008FC);
INCLUDE_ASM("config/overlay/splat.us.ST01/../../../asm/ST01/ovl0__PROGBIN_R3_ST01.BIN/nonmatchings/Code80100030", func_80100920);
INCLUDE_ASM("config/overlay/splat.us.ST01/../../../asm/ST01/ovl0__PROGBIN_R3_ST01.BIN/nonmatchings/Code80100030", func_80100A70);

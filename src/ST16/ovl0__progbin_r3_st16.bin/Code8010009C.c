#include "common.h"

typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  x4;       /* 0x04 - event step */
} EVE_WORK;

void func_8001DDE4(s32);

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_80103BAC[])(u8 *);
extern void (*D_80103C5C[])(u8 *);
extern void (*D_80103F88[])(u8 *);

INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_8010009C);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_8010010C);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80100270);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80100280);

void func_801002D4(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DDE4(49);
        evp->x4++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80100320);

void func_80100328(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DDE4(50);
        evp->x4++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80100374);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801003D8);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80100424);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80100498);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801004D0);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80100560);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801005E4);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80100668);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801006A8);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80100970);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801009D4);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80100A08);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80100A74);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80100A7C);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80100B24);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80100BDC);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80100C44);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80100C84);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80100F60);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80100F68);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801010CC);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801010D4);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801011B4);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80101210);

void func_80101264(u8 *work) {
    D_80103BAC[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801012A0);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801014A4);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801014CC);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801014F4);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_8010163C);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801016B0);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80101770);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80101790);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801017F4);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801017FC);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80101804);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80101B20);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80101B88);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80101C4C);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80101CE0);

void func_80101CE8(u8 *work) {
    D_80103C5C[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80101D24);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80101F34);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80101F5C);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80101F84);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80101FAC);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80101FD4);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_8010211C);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80102190);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_8010223C);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_8010225C);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801022C0);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80102404);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_8010244C);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801024B8);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801026CC);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80102730);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80102788);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801028C8);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_8010291C);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_8010299C);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801029E4);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801029F8);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80102BEC);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80102C50);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80102C58);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80102C98);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80102CF4);

void func_80102D80(u8 *work) {
    D_80103F88[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80102DBC);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80102E58);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80102EC0);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801030B4);

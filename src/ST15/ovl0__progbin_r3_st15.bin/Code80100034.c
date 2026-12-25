#include "common.h"

typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  x4;       /* 0x04 - event step */
} EVE_WORK;

void func_8001DDE4(s32);

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_8010318C[])(u8 *);

INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80100034);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_8010009C);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80100200);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80100210);

void func_80100264(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DDE4(74);
        evp->x4++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_801002B0);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_801002B8);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_8010031C);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_801003A0);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_801004A0);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_801004EC);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80100534);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_8010055C);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80100610);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80100758);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_801007B8);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_801007E0);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_801008BC);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80100A84);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80100AF4);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80100B34);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80100CC8);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80100D24);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80100D80);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80100EA8);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80100FF0);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80101064);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_801010B0);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_801010FC);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80101148);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_801011B8);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_801011FC);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80101258);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_801012B4);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_801013DC);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80101524);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_801015A0);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_801015EC);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80101638);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_801016E4);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80101730);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_8010177C);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_801017C8);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80101814);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80101898);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_8010191C);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_8010198C);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_801019D0);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80101A20);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80101A6C);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80101AB8);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80101B20);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80101B64);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80101B8C);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80101B94);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80101C40);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80101C90);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80101D4C);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80101DB4);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80101DF8);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80101E80);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80101F3C);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80101FA4);

void func_80102080(u8 *work) {
    D_8010318C[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_801020BC);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80102158);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_801021C0);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_801023B4);

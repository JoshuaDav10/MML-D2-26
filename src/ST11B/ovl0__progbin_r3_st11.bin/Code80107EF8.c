#include "common.h"
#include "stage_effect_init.h"

/* Split from Code801000B4.c. Jump tables are aligned to 8 bytes from the
 * start of each original source file, and the tables on either side of
 * this point are aligned differently. The original boundary lies after
 * func_801045E4 and no later than func_80107EF8. */

typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  x4;       /* 0x04 - "already fired" latch, set to 0xFF */
} EVE_WORK;
typedef struct ENEMY_WORK {
    u8      pad0[0x8];
    u8      routine;             /* 0x008 */
    u8      pad9[0xB - 0x9];
    u8      step;                /* 0x00B */
    s8      timer;               /* 0x00C frame counter */
    u8      padD[0x38 - 0xD];
    u8      name[0x8];           /* 0x038 identifier block (passed by address) */
    u8      pad40[0x46 - 0x40];
    s16     unk46;               /* 0x046 */
    u8      pad48[0x54 - 0x48];
    s16     speed;               /* 0x054 clamped to 0x400 */
    s16     angle;               /* 0x056 facing (12-bit) */
    u8      pad58[0x66 - 0x58];
    s16     targetAngle;         /* 0x066 */
} ENEMY_WORK;
s32  Sce_flag_test(s32 id);
extern void (*D_8010E14C[])(u8 *);
extern void (*D_8010E26C[])(u8 *);
extern s32  func_80048C60(void *);
extern u8   D_800B51C4[];

void func_80107EF8(StageEffect *effect) {
    initStageEffect(effect);
}

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code80107EF8", func_80108188);

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code80107EF8", func_801081EC);

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code80107EF8", func_801082D0);

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code80107EF8", func_80108324);

void func_80108394(u8 *work) {
    D_8010E14C[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code80107EF8", func_801083D0);

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code80107EF8", func_80108688);

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code80107EF8", func_801086F4);

void func_8010881C(ENEMY_WORK *work) {
    if (func_80048C60(work->name) == func_80048C60(D_800B51C4)) {
        if (!Sce_flag_test(0x7B1)) {
            work->routine++;
            work->step = 0;
        }
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code80107EF8", func_80108888);

void func_801089AC(EVE_WORK *evp) {
}
void func_801089B4(EVE_WORK *evp) {
}
INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code80107EF8", func_801089BC);

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code80107EF8", func_80108A08);

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code80107EF8", func_80108CB8);

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code80107EF8", func_80108DA4);

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code80107EF8", func_80109034);

void func_80109050(u8 *work) {
    D_8010E26C[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code80107EF8", func_8010908C);

INCLUDE_ASM("config/overlay/splat.us.ST11B/../../../asm/ST11B/ovl0__progbin_r3_st11.bin/nonmatchings/Code80107EF8", func_801090A8);

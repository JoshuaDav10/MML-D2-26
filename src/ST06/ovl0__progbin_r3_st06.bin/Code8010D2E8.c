#include "common.h"
#include "stage_talk_update.h"

/* Split from Code801004B4.c. Jump tables are aligned to 8 bytes from the
 * start of each original source file, and the tables on either side of
 * this point are aligned differently. The original boundary lies after
 * func_8010CAD8 and no later than func_8010D2E8. */

extern void (*D_80125198[])(u8 *);
extern void (*D_801251A4[])(u8 *);
extern void (*D_801251CC[])(u8 *);

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010D2E8", func_8010D2E8);

void func_8010D7E8(UpdateActor *);
s32 func_8010D8A4(UpdateActor *);

void func_8010D680(UpdateActor *actor) {
    updateTalkingActor(actor, func_8010D7E8, func_8010D8A4, 0x48);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010D2E8", func_8010D7E8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010D2E8", func_8010D8A4);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010D2E8", func_8010D9D4);

void func_8010DA68(u8 *work) {
    D_80125198[work[0x8]](work);
}

void func_8010DAA4(u8 *work) {
    D_801251A4[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010D2E8", func_8010DAE0);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010D2E8", func_8010DBF4);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010D2E8", func_8010DD0C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010D2E8", func_8010DD70);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010D2E8", func_8010DE88);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010D2E8", func_8010DF30);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010D2E8", func_8010DF94);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010D2E8", func_8010E048);

void func_8010E0E0(u8 *work) {
    D_801251CC[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010D2E8", func_8010E11C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010D2E8", func_8010E234);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010D2E8", func_8010E34C);

#include "common.h"
#include "stage_talk_update.h"
#include "stage_flyer_update.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_80117060[])(u8 *);
extern void (*D_801170B8[])(u8 *);

void func_8010A594(u8 *work) {
    D_80117060[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code8010A594", func_8010A5D0);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code8010A594", func_8010A788);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code8010A594", func_8010A8D4);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code8010A594", func_8010A8F4);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code8010A594", func_8010A914);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code8010A594", func_8010A9A8);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code8010A594", func_8010AA28);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code8010A594", func_8010AB8C);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code8010A594", func_8010ACFC);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code8010A594", func_8010AEEC);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code8010A594", func_8010AFC0);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code8010A594", func_8010B2CC);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code8010A594", func_8010B370);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code8010A594", func_8010B444);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code8010A594", func_8010B63C);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code8010A594", func_8010B6D0);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code8010A594", func_8010B7DC);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code8010A594", func_8010B858);

void func_8010B930(u8 *work) {
    D_801170B8[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code8010A594", func_8010B96C);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code8010A594", func_8010BA38);
void func_8010BA38(UpdateActor *);
void func_8010C224(UpdateActor *, s32);
void func_8010C204(UpdateActor *, s32);
u8 func_8010C3F0(UpdateActor *, u32 *);
void func_8010C0B4(UpdateActor *, u32);
void func_8010C13C(UpdateActor *);
void func_8010C37C(UpdateActor *, u32);

void func_8010BB0C(UpdateActor *actor) {
    updateWanderingFlyer(actor, func_8010BA38, func_8010C224, func_8010C204,
                         func_8010C3F0, func_8010C0B4, func_8010C13C,
                         func_8010C37C);
}

s32 func_8010C24C(UpdateActor *);

void func_8010BF4C(UpdateActor *actor) {
    updateTalkingActor(actor, func_8010BA38, func_8010C24C, 0x2A);
}

INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code8010A594", func_8010C0B4);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code8010A594", func_8010C13C);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code8010A594", func_8010C204);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code8010A594", func_8010C224);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code8010A594", func_8010C24C);

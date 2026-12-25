#include "common.h"
#include "stage_actor_update.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_80104228[])(u8 *);
extern void (*D_80104258[])(u8 *);
extern void (*D_801042A8[])(u8 *);
extern void (*D_80104344[])(u8 *);
extern void (*D_801043A0[])(u8 *);
extern void (*D_8010440C[])(u8 *);
extern void (*D_8010441C[])(u8 *);
extern void (*D_80104428[])(u8 *);
extern void (*D_80104440[])(u8 *);
extern void (*D_80104454[])(u8 *);
extern void (*D_8010446C[])(u8 *);

INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_8010001C);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_8010008C);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_801001D0);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_801001E0);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_80100234);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_801002B0);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_80100360);

void func_801003E8(u8 *work) {
    D_80104228[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_80100424);

extern ActorParams D_80103CCC[];
s32 func_80102D50(struct ACTOR_WORK *, s16, s32);
void func_80102BA8(UpdateActor *);
extern void (*D_80104234[])(UpdateActor *);

void func_801005E4(UpdateActor *actor) {
    ActorParams *params = &D_80103CCC[actor->kind];
    UpdateState *state = &actor->state;

    if (!(func_80102D50((struct ACTOR_WORK *)actor, 0, state->range) & 0xFF)) {
        return;
    }
    saveActorPose(actor);
    if (state->flags & 2) {
        func_80102BA8(actor);
    }
    D_80104234[actor->step](actor);

    finishActorUpdate(actor, state, params);
}

INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_801007A0);

void func_801007C0(u8 *work) {
    D_80104258[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_801007FC);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_8010086C);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_801008E0);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_80100948);

void func_80100964(u8 *work) {
    D_801042A8[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_801009A0);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_801009F8);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_80100B5C);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_80100C40);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_80100C68);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_80100CE4);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_80100D60);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_80100DC4);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_80100EAC);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_80100F68);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_8010100C);

void func_80101050(u8 *work) {
    D_80104344[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_8010108C);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_801010C0);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_8010122C);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_80101400);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_80101530);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_80101558);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_80101600);

void func_8010168C(u8 *work) {
    D_801043A0[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_801016C8);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_80101724);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_8010194C);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_80101AEC);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_80101B14);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_80101BBC);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_80101C20);

void func_80101C70(u8 *work) {
    D_8010440C[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_80101CAC);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_80101D98);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_80101E6C);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_80101F10);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_80101F94);

void func_80102058(u8 *work) {
    D_8010441C[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_80102094);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_80102180);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_80102254);

void func_80102318(u8 *work) {
    D_80104428[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_80102354);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_801024A8);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_801024F8);

void func_8010255C(u8 *work) {
    D_80104440[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_80102598);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_801026F8);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_80102780);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_80102838);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_80102890);

void func_80102964(u8 *work) {
    D_80104454[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_801029A0);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_80102A88);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_80102B08);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_80102BA8);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_80102C10);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_80102CB0);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_80102CC0);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_80102D00);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_80102D50);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_80102DF8);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_80102E3C);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_80102F50);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_80102FD0);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_80103178);

void func_80103400(u8 *work) {
    D_8010446C[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_8010343C);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_8010345C);
INCLUDE_ASM("config/overlay/splat.us.ST1C/../../../asm/ST1C/ovl0__progbin_r3_st1c.bin/nonmatchings/Code8010001C", func_801034C8);

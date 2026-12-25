#include "common.h"
#include "stage_actor_update.h"
#include "stage_talk_update.h"
#include "stage_flyer_update.h"

typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  x4;       /* 0x04 - event step */
} EVE_WORK;

typedef struct SCE_TBL {
    u32  num;
    u8  *list;
} SCE_TBL;

void func_8001DF10(SCE_TBL *st);
extern SCE_TBL D_8010D938;
extern SCE_TBL D_8010D8C0;
extern SCE_TBL D_8010D8E0;
extern SCE_TBL D_8010D900;
extern SCE_TBL D_8010D928;
extern SCE_TBL D_8010D8C8;
extern SCE_TBL D_8010D8E8;
extern SCE_TBL D_8010D908;
extern SCE_TBL D_8010D8D0;
extern SCE_TBL D_8010D8F0;
extern SCE_TBL D_8010D910;
extern SCE_TBL D_8010D8D8;
extern SCE_TBL D_8010D8F8;
extern SCE_TBL D_8010D918;

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_8010E4B4[])(u8 *);
extern void (*D_8010E4E4[])(u8 *);
extern void (*D_8010E534[])(u8 *);
extern void (*D_8010E5D0[])(u8 *);
extern void (*D_8010E62C[])(u8 *);
extern void (*D_8010E698[])(u8 *);
extern void (*D_8010E6A8[])(u8 *);
extern void (*D_8010E6B4[])(u8 *);
extern void (*D_8010E6CC[])(u8 *);
extern void (*D_8010E6E0[])(u8 *);
extern void (*D_8010E910[])(u8 *);
extern void (*D_8010E92C[])(u8 *);
extern void (*D_8010EA5C[])(u8 *);
extern void (*D_8010EB24[])(u8 *);
extern void (*D_80113E48[])(u8 *);
extern void (*D_80113E50[])(u8 *);

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801007A8);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80100818);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80100A20);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80100A6C);

void func_80100B30(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_8010D938);
        evp->x4++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80100B84);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80100C68);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80100CE4);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80100CEC);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80100CF4);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80100CFC);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80100D68);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80100D70);

void func_80100D78(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_8010D8C0);
        evp->x4 = 0xFF;
    }
}

void func_80100DC4(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_8010D8E0);
        evp->x4 = 0xFF;
    }
}

void func_80100E10(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_8010D900);
        evp->x4 = 0xFF;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80100E5C);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80100E64);

void func_80100EE8(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_8010D928);
        evp->x4 = 0xFF;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80100F34);

void func_80100F3C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_8010D8C8);
        evp->x4 = 0xFF;
    }
}

void func_80100F88(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_8010D8E8);
        evp->x4 = 0xFF;
    }
}

void func_80100FD4(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_8010D908);
        evp->x4 = 0xFF;
    }
}

void func_80101020(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_8010D8D0);
        evp->x4 = 0xFF;
    }
}

void func_8010106C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_8010D8F0);
        evp->x4 = 0xFF;
    }
}

void func_801010B8(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_8010D910);
        evp->x4 = 0xFF;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80101104);

void func_80101120(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_8010D928);
        evp->x4 = 0xFF;
    }
}

void func_8010116C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_8010D8D8);
        evp->x4 = 0xFF;
    }
}

void func_801011B8(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_8010D8F8);
        evp->x4 = 0xFF;
    }
}

void func_80101204(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_8010D918);
        evp->x4 = 0xFF;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80101250);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80101340);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801013A0);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80101400);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801014E4);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010155C);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010157C);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80101724);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801017B0);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801017E8);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801018AC);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801018E8);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80101920);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80101984);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80101A1C);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80101A9C);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80101AF8);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80101B30);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80101C00);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80101C70);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80101CB0);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80101EFC);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80101FBC);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010208C);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80102148);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010218C);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801021BC);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80102294);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801022D4);

void func_801024E4(u8 *work) {
    D_8010E4B4[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80102520);

extern ActorParams D_8010DF58[];
s32 func_80104E4C(struct ACTOR_WORK *, s16, s32);
void func_80104CA4(UpdateActor *);
extern void (*D_8010E4C0[])(UpdateActor *);

void func_801026E0(UpdateActor *actor) {
    ActorParams *params = &D_8010DF58[actor->kind];
    UpdateState *state = &actor->state;

    if (!(func_80104E4C((struct ACTOR_WORK *)actor, 0, state->range) & 0xFF)) {
        return;
    }
    saveActorPose(actor);
    if (state->flags & 2) {
        func_80104CA4(actor);
    }
    D_8010E4C0[actor->step](actor);

    finishActorUpdate(actor, state, params);
}

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010289C);

void func_801028BC(u8 *work) {
    D_8010E4E4[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801028F8);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80102968);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801029DC);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80102A44);

void func_80102A60(u8 *work) {
    D_8010E534[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80102A9C);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80102AF4);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80102C58);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80102D3C);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80102D64);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80102DE0);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80102E5C);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80102EC0);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80102FA8);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80103064);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80103108);

void func_8010314C(u8 *work) {
    D_8010E5D0[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80103188);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801031BC);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80103328);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801034FC);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010362C);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80103654);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801036FC);

void func_80103788(u8 *work) {
    D_8010E62C[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801037C4);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80103820);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80103A48);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80103BE8);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80103C10);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80103CB8);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80103D1C);

void func_80103D6C(u8 *work) {
    D_8010E698[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80103DA8);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80103E94);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80103F68);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010400C);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80104090);

void func_80104154(u8 *work) {
    D_8010E6A8[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80104190);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010427C);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80104350);

void func_80104414(u8 *work) {
    D_8010E6B4[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80104450);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801045A4);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801045F4);

void func_80104658(u8 *work) {
    D_8010E6CC[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80104694);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801047F4);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010487C);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80104934);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010498C);

void func_80104A60(u8 *work) {
    D_8010E6E0[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80104A9C);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80104B84);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80104C04);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80104CA4);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80104D0C);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80104DAC);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80104DBC);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80104DFC);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80104E4C);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80104EF4);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80104FE4);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80105078);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801050E8);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80105108);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80105178);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801051F4);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80105290);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801052F8);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010533C);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80105408);
void func_80105408(UpdateActor *);
void func_80105BF4(UpdateActor *, s32);
void func_80105BD4(UpdateActor *, s32);
u8 func_80105DC0(UpdateActor *, u32 *);
void func_80105A84(UpdateActor *, u32);
void func_80105B0C(UpdateActor *);
void func_80105D4C(UpdateActor *, u32);

void func_801054DC(UpdateActor *actor) {
    updateWanderingFlyer(actor, func_80105408, func_80105BF4, func_80105BD4,
                         func_80105DC0, func_80105A84, func_80105B0C,
                         func_80105D4C);
}

s32 func_80105C1C(UpdateActor *);

void func_8010591C(UpdateActor *actor) {
    updateTalkingActor(actor, func_80105408, func_80105C1C, 0x2A);
}

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80105A84);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80105B0C);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80105BD4);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80105BF4);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80105C1C);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80105D4C);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80105DC0);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80105E30);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80105E94);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80105F30);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80105FC4);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010603C);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801060AC);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801060F8);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010617C);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801061E4);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80106228);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80106284);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801062D0);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010631C);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80106368);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801063B4);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80106400);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010644C);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80106498);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801064E4);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801065AC);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80106604);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801066F4);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80106810);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80106A34);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80106A54);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80106AB0);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80106AFC);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80106B48);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80106B94);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80106BE0);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80106C2C);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80106D08);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80106D54);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80106DBC);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80106E14);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80106F04);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010706C);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80107114);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80107244);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80107334);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80107434);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010748C);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010756C);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010758C);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80107668);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801076BC);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80107820);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801079A0);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801079C0);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80107D1C);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80107DCC);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80107FA4);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80107FB4);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801081E0);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80108424);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801084A0);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80108558);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801085E4);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80108654);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801087C4);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80108820);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010887C);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801089A4);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80108AEC);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80108B9C);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80108BE8);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80108C34);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80108C80);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80108CCC);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80108D3C);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80108D94);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80108E2C);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80108EDC);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80109028);

void func_80109048(u8 *work) {
    D_8010E910[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80109084);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801090D0);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80109104);

void func_80109120(u8 *work) {
    D_8010E92C[work[0x4e3]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010915C);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80109228);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801092C8);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80109358);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801093EC);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80109420);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010947C);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801094D8);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80109600);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80109748);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801097F8);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80109844);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801098A4);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801098F0);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010993C);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80109988);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80109AC8);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80109B14);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80109B84);

void func_80109BF0(u8 *work) {
    D_8010EA5C[work[0x3]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80109C2C);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80109D74);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80109E8C);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010A054);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010A074);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010A1A8);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010A220);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010A380);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010A528);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010A934);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010AA54);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010AAC0);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010AB68);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010ACB0);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010AD68);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010AEC0);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010AF7C);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010AF9C);

void func_8010B278(u8 *work) {
    D_8010EB24[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010B2B4);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010B56C);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010B5D8);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010B700);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010B76C);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010B890);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010B898);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010B8A0);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010B8E8);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010B998);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010B9DC);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010BB34);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010BD54);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010BDFC);

void func_8010BE80(u8 *work) {
    D_80113E48[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010BEBC);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010BFA8);

void func_8010C1C0(u8 *work) {
    D_80113E50[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010C1FC);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010C208);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010C244);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010C3EC);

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
extern SCE_TBL D_80114EC8;
extern SCE_TBL D_80114ED0;
extern SCE_TBL D_80114ED8;
extern SCE_TBL D_80114EE0;

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_80114F50[])(u8 *);
extern void (*D_801154C0[])(u8 *);
extern void (*D_80115EF0[])(u8 *);
extern void (*D_80115F20[])(u8 *);
extern void (*D_80115F70[])(u8 *);
extern void (*D_8011600C[])(u8 *);
extern void (*D_80116068[])(u8 *);
extern void (*D_801160D4[])(u8 *);
extern void (*D_801160E4[])(u8 *);
extern void (*D_801160F0[])(u8 *);
extern void (*D_80116108[])(u8 *);
extern void (*D_8011611C[])(u8 *);

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80100314);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_8010037C);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801004E4);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80100530);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80100584);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_8010058C);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801006D4);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801006DC);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801006E4);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801006EC);

void func_801006F4(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_80114EC8);
        evp->x4 = 0xFF;
    }
}

void func_80100740(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_80114ED0);
        evp->x4 = 0xFF;
    }
}

void func_8010078C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_80114ED8);
        evp->x4 = 0xFF;
    }
}

void func_801007D8(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_80114EE0);
        evp->x4 = 0xFF;
    }
}

void func_80100824(u8 *work) {
    D_80114F50[work[0x4]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80100860);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80100A7C);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80100B98);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80100DD0);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80100DD8);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80100DE0);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80100DE8);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80100E34);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80100E80);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80100EE0);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80100EE8);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80100EF0);

void func_80101178(u8 *work) {
    D_801154C0[work[0x4]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801011B4);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80101394);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801014B0);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801015D4);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_8010162C);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801017F0);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801018B0);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_8010198C);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801019B0);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80101A78);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80101BB4);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80101DA8);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80101DF4);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80101F80);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80102204);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80102224);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80102290);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80102460);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80102658);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801029CC);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80102B50);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80102DA8);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80102E8C);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80102F58);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80103028);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80103098);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80103168);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80103384);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801034B4);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80103530);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80103630);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_8010387C);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801038EC);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80103A3C);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80103C58);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80103E24);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80103FE4);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80104030);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80104154);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801043B8);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801043D8);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801043F8);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80104740);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_8010490C);

void func_80104A18(u8 *work) {
    D_80115EF0[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80104A54);

extern ActorParams D_80115994[];
s32 func_80107380(struct ACTOR_WORK *, s16, s32);
void func_801071D8(UpdateActor *);
extern void (*D_80115EFC[])(UpdateActor *);

void func_80104C14(UpdateActor *actor) {
    ActorParams *params = &D_80115994[actor->kind];
    UpdateState *state = &actor->state;

    if (!(func_80107380((struct ACTOR_WORK *)actor, 0, state->range) & 0xFF)) {
        return;
    }
    saveActorPose(actor);
    if (state->flags & 2) {
        func_801071D8(actor);
    }
    D_80115EFC[actor->step](actor);

    finishActorUpdate(actor, state, params);
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80104DD0);

void func_80104DF0(u8 *work) {
    D_80115F20[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80104E2C);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80104E9C);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80104F10);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80104F78);

void func_80104F94(u8 *work) {
    D_80115F70[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80104FD0);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80105028);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_8010518C);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80105270);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80105298);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80105314);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80105390);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801053F4);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801054DC);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80105598);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_8010563C);

void func_80105680(u8 *work) {
    D_8011600C[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801056BC);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801056F0);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_8010585C);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80105A30);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80105B60);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80105B88);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80105C30);

void func_80105CBC(u8 *work) {
    D_80116068[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80105CF8);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80105D54);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80105F7C);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_8010611C);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80106144);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801061EC);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80106250);

void func_801062A0(u8 *work) {
    D_801160D4[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801062DC);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801063C8);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_8010649C);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80106540);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801065C4);

void func_80106688(u8 *work) {
    D_801160E4[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801066C4);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801067B0);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80106884);

void func_80106948(u8 *work) {
    D_801160F0[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80106984);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80106AD8);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80106B28);

void func_80106B8C(u8 *work) {
    D_80116108[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80106BC8);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80106D28);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80106DB0);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80106E68);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80106EC0);

void func_80106F94(u8 *work) {
    D_8011611C[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80106FD0);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801070B8);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80107138);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801071D8);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80107240);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801072E0);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801072F0);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80107330);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80107380);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80107428);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80107634);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80107700);
void func_80107700(UpdateActor *);
void func_80107EEC(UpdateActor *, s32);
void func_80107ECC(UpdateActor *, s32);
u8 func_801080B8(UpdateActor *, u32 *);
void func_80107D7C(UpdateActor *, u32);
void func_80107E04(UpdateActor *);
void func_80108044(UpdateActor *, u32);

void func_801077D4(UpdateActor *actor) {
    updateWanderingFlyer(actor, func_80107700, func_80107EEC, func_80107ECC,
                         func_801080B8, func_80107D7C, func_80107E04,
                         func_80108044);
}

s32 func_80107F14(UpdateActor *);

void func_80107C14(UpdateActor *actor) {
    updateTalkingActor(actor, func_80107700, func_80107F14, 0x2A);
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80107D7C);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80107E04);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80107ECC);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80107EEC);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80107F14);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80108044);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801080B8);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80108128);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_8010818C);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80108228);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_801082BC);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80108334);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80108478);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80108624);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_80108630);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80100314", func_8010866C);

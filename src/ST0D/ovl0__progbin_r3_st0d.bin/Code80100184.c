#include "common.h"
#include "stage_actor_update.h"

typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  x4;       /* 0x04 - event step */
} EVE_WORK;

typedef struct SCE_TBL {
    u32  num;
    u8  *list;
} SCE_TBL;

void func_8001DF10(SCE_TBL *st);
void func_80100BA4(int);
extern SCE_TBL D_8010C798;
extern SCE_TBL D_8010C7A8;
extern SCE_TBL D_8010C7B8;
extern SCE_TBL D_8010C7C8;

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_8010C840[])(u8 *);
extern void (*D_8010CF54[])(u8 *);
extern void (*D_8010E1E4[])(u8 *);
extern void (*D_8010E214[])(u8 *);
extern void (*D_8010E264[])(u8 *);
extern void (*D_8010E300[])(u8 *);
extern void (*D_8010E35C[])(u8 *);
extern void (*D_8010E3C8[])(u8 *);
extern void (*D_8010E3D8[])(u8 *);
extern void (*D_8010E3E4[])(u8 *);
extern void (*D_8010E3FC[])(u8 *);
extern void (*D_8010E410[])(u8 *);
extern void (*D_8010E4D4[])(u8 *);
extern void (*D_8010E7A4[])(u8 *);
extern void (*D_8011244C[])(u8 *);
extern void (*D_80112464[])(u8 *);
extern void (*D_801124CC[])(u8 *);
extern void (*D_801124D8[])(u8 *);
extern void (*D_801124E4[])(u8 *);

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80100184);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801001EC);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80100358);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801003A4);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801003F8);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80100454);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801004D8);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80100534);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801005B8);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80100668);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801006EC);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010072C);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801007B0);

void func_80100834(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_8010C798);
        func_80100BA4(3);
        evp->x4++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80100890);

void func_801008E4(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_8010C798);
        func_80100BA4(3);
        evp->x4++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80100940);

void func_80100994(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_8010C7A8);
        func_80100BA4(3);
        evp->x4++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801009F0);

void func_80100A44(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_8010C7B8);
        func_80100BA4(3);
        evp->x4++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80100AA0);

void func_80100AF4(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_8010C7C8);
        func_80100BA4(3);
        evp->x4++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80100B50);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80100BA4);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80100D54);

void func_80100DB4(u8 *work) {
    D_8010C840[work[0x4]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80100DF0);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80100F00);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80101034);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80101110);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80101118);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801011BC);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801011C4);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801011CC);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80101268);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010129C);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801012DC);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010134C);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010146C);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801014A8);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801014F0);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80101548);

void func_80101608(u8 *work) {
    D_8010CF54[work[0x4]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80101644);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801019B4);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80101A60);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80101BE0);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80101BE8);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80101C64);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80101D3C);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80101E04);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80101E74);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80101F14);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80102068);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80102168);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80102210);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80102628);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010283C);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80102864);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010288C);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801029D4);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80102AD4);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80102B14);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80102C00);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80102F88);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80103474);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80103690);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801036B8);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801036E0);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80103828);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010390C);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80103C90);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80103CB8);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80103D74);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80103DB0);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80103EDC);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80103FF4);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80104184);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801042D0);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80104444);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80104800);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010494C);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80104A48);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80104BE0);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80104C9C);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80104F40);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80105058);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801050E8);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801053C4);

void func_801053CC(u8 *work) {
    D_8010E1E4[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80105408);

extern ActorParams D_8010DC88[];
s32 func_80107D34(struct ACTOR_WORK *, s16, s32);
void func_80107B8C(UpdateActor *);
extern void (*D_8010E1F0[])(UpdateActor *);

void func_801055C8(UpdateActor *actor) {
    ActorParams *params = &D_8010DC88[actor->kind];
    UpdateState *state = &actor->state;

    if (!(func_80107D34((struct ACTOR_WORK *)actor, 0, state->range) & 0xFF)) {
        return;
    }
    saveActorPose(actor);
    if (state->flags & 2) {
        func_80107B8C(actor);
    }
    D_8010E1F0[actor->step](actor);

    finishActorUpdate(actor, state, params);
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80105784);

void func_801057A4(u8 *work) {
    D_8010E214[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801057E0);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80105850);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801058C4);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010592C);

void func_80105948(u8 *work) {
    D_8010E264[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80105984);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801059DC);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80105B40);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80105C24);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80105C4C);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80105CC8);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80105D44);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80105DA8);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80105E90);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80105F4C);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80105FF0);

void func_80106034(u8 *work) {
    D_8010E300[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80106070);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801060A4);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80106210);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801063E4);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80106514);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010653C);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801065E4);

void func_80106670(u8 *work) {
    D_8010E35C[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801066AC);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80106708);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80106930);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80106AD0);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80106AF8);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80106BA0);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80106C04);

void func_80106C54(u8 *work) {
    D_8010E3C8[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80106C90);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80106D7C);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80106E50);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80106EF4);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80106F78);

void func_8010703C(u8 *work) {
    D_8010E3D8[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80107078);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80107164);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80107238);

void func_801072FC(u8 *work) {
    D_8010E3E4[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80107338);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010748C);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801074DC);

void func_80107540(u8 *work) {
    D_8010E3FC[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010757C);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801076DC);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80107764);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010781C);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80107874);

void func_80107948(u8 *work) {
    D_8010E410[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80107984);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80107A6C);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80107AEC);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80107B8C);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80107BF4);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80107C94);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80107CA4);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80107CE4);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80107D34);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80107DDC);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80107EF8);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80108040);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80108468);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801085AC);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80108758);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80108764);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801087A0);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801088C8);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80108A8C);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80108C48);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80108D10);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80108DBC);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80108EC4);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80108FEC);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80109114);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80109204);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80109324);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801093C8);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80109498);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010957C);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010964C);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80109714);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80109834);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80109944);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80109A38);

void func_80109BB0(u8 *work) {
    D_8010E4D4[work[0x8]](work);
}

void func_80109BEC(u8 *work) {
    D_8010E7A4[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80109C28);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80109CC4);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80109D2C);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80109F20);

void func_80109FD4(u8 *work) {
    D_8011244C[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010A010);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010A0C0);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010A190);

void func_8010A20C(u8 *work) {
    D_80112464[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010A248);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010A2EC);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010A4CC);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010A670);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010A748);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010A7D4);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010A9CC);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010AA54);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010AB1C);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010ABDC);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010AC80);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010ACC0);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010AEAC);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010AF28);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010AF94);

void func_8010B010(u8 *work) {
    D_801124CC[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010B04C);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010B08C);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010B27C);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010B29C);

void func_8010B508(u8 *work) {
    D_801124D8[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010B544);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010B6E8);

void func_8010B97C(u8 *work) {
    D_801124E4[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010B9B8);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010BB48);

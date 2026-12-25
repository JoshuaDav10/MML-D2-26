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
extern SCE_TBL D_80112F90;
extern SCE_TBL D_80112F70;

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_80113228[])(u8 *);
extern void (*D_8011330C[])(u8 *);
extern void (*D_80113874[])(u8 *);
extern void (*D_801138A4[])(u8 *);
extern void (*D_801138F4[])(u8 *);
extern void (*D_80113990[])(u8 *);
extern void (*D_801139EC[])(u8 *);
extern void (*D_80113A58[])(u8 *);
extern void (*D_80113A68[])(u8 *);
extern void (*D_80113A74[])(u8 *);
extern void (*D_80113A8C[])(u8 *);
extern void (*D_80113AA0[])(u8 *);
extern void (*D_80113AAC[])(u8 *);
extern void (*D_80113AB4[])(u8 *);
extern void (*D_80113AC4[])(u8 *);
extern void (*D_80113B30[])(u8 *);
extern void (*D_80113FC4[])(u8 *);
extern void (*D_80113FF8[])(u8 *);
extern void (*D_801140FC[])(u8 *);
extern void (*D_80114134[])(u8 *);
extern void (*D_80114160[])(u8 *);
extern void (*D_80114178[])(u8 *);
extern void (*D_80114214[])(u8 *);
extern void (*D_80114224[])(u8 *);
extern void (*D_80114394[])(u8 *);
extern void (*D_8011833C[])(u8 *);
extern void (*D_8011847C[])(u8 *);
extern void (*D_80118508[])(u8 *);

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010031C);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80100384);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80100578);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801005F0);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80100690);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80100708);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80100724);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80100788);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801008D8);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80100984);

void func_80100A48(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_80112F90);
        evp->x4 = 0xFF;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80100A94);

void func_80100B48(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_80112F70);
        evp->x4 = 0xFF;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80100B94);

void func_80100C48(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_80112F70);
        evp->x4 = 0xFF;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80100C94);

void func_80100D48(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_80112F70);
        evp->x4 = 0xFF;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80100D94);

void func_80100E48(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_80112F70);
        evp->x4 = 0xFF;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80100E94);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80100F48);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80100FFC);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801010B0);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010116C);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80101228);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80101280);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80101360);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80101404);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80101424);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80101478);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80101508);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010159C);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80101604);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80101798);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80101858);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801018CC);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80101F84);

void func_80101FA4(u8 *work) {
    D_80113228[work[0x4]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80101FE0);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801020C4);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80102158);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801021D8);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80102320);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80102328);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801023A4);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80102498);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80102A24);

void func_80102B58(u8 *work) {
    D_8011330C[work[0x4]](work);
}

void func_80102B94(u8 *work) {
    D_80113874[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80102BD0);

extern ActorParams D_80113318[];
s32 func_801054FC(struct ACTOR_WORK *, s16, s32);
void func_80105354(UpdateActor *);
extern void (*D_80113880[])(UpdateActor *);

void func_80102D90(UpdateActor *actor) {
    ActorParams *params = &D_80113318[actor->kind];
    UpdateState *state = &actor->state;

    if (!(func_801054FC((struct ACTOR_WORK *)actor, 0, state->range) & 0xFF)) {
        return;
    }
    saveActorPose(actor);
    if (state->flags & 2) {
        func_80105354(actor);
    }
    D_80113880[actor->step](actor);

    finishActorUpdate(actor, state, params);
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80102F4C);

void func_80102F6C(u8 *work) {
    D_801138A4[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80102FA8);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80103018);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010308C);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801030F4);

void func_80103110(u8 *work) {
    D_801138F4[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010314C);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801031A4);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80103308);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801033EC);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80103414);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80103490);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010350C);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80103570);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80103658);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80103714);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801037B8);

void func_801037FC(u8 *work) {
    D_80113990[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80103838);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010386C);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801039D8);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80103BAC);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80103CDC);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80103D04);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80103DAC);

void func_80103E38(u8 *work) {
    D_801139EC[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80103E74);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80103ED0);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801040F8);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80104298);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801042C0);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80104368);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801043CC);

void func_8010441C(u8 *work) {
    D_80113A58[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80104458);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80104544);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80104618);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801046BC);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80104740);

void func_80104804(u8 *work) {
    D_80113A68[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80104840);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010492C);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80104A00);

void func_80104AC4(u8 *work) {
    D_80113A74[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80104B00);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80104C54);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80104CA4);

void func_80104D08(u8 *work) {
    D_80113A8C[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80104D44);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80104EA4);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80104F2C);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80104FE4);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010503C);

void func_80105110(u8 *work) {
    D_80113AA0[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010514C);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80105234);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801052B4);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80105354);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801053BC);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010545C);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010546C);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801054AC);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801054FC);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801055A4);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80105718);

void func_80105B60(u8 *work) {
    D_80113AAC[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80105B9C);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80105C2C);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80105D54);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80105F1C);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801060C0);

void func_80106218(u8 *work) {
    D_80113AB4[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80106254);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80106428);

void func_801066D8(u8 *work) {
    D_80113AC4[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80106714);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80106770);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010683C);
void func_8010683C(UpdateActor *);
void func_80107028(UpdateActor *, s32);
void func_80107008(UpdateActor *, s32);
u8 func_801071F4(UpdateActor *, u32 *);
void func_80106EB8(UpdateActor *, u32);
void func_80106F40(UpdateActor *);
void func_80107180(UpdateActor *, u32);

void func_80106910(UpdateActor *actor) {
    updateWanderingFlyer(actor, func_8010683C, func_80107028, func_80107008,
                         func_801071F4, func_80106EB8, func_80106F40,
                         func_80107180);
}

s32 func_80107050(UpdateActor *);

void func_80106D50(UpdateActor *actor) {
    updateTalkingActor(actor, func_8010683C, func_80107050, 0x2A);
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80106EB8);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80106F40);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80107008);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80107028);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80107050);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80107180);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801071F4);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80107264);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801072C8);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80107364);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801073F8);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80107470);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80107560);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80107620);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801076BC);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801077AC);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80107AE4);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80107B80);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80107C70);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80107D70);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80107DC8);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80107EA8);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80107EC8);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80107FA4);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80107FF8);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80108040);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80108180);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801082F0);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801084C0);

void func_80108540(u8 *work) {
    D_80113B30[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010857C);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010859C);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80108608);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010876C);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801088EC);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010890C);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80108C68);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80108D18);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80108EF0);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80108F00);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010912C);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80109370);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801093EC);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801094A4);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80109530);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801095A0);

void func_80109710(u8 *work) {
    D_80113FC4[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010974C);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801099DC);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80109B1C);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80109B3C);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80109B44);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80109B7C);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80109BF8);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80109DF4);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80109FBC);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010A148);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010A418);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010A54C);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010A6F0);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010A7E4);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010A8E8);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010A8F0);

void func_8010A910(u8 *work) {
    D_80113FF8[work[0x3]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010A94C);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010AA94);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010ABAC);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010AD74);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010AD94);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010AEC8);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010AF40);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010B0A0);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010B248);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010B654);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010B774);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010B7E0);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010B888);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010B9D0);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010BA88);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010BBE0);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010BC9C);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010BCBC);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010BD3C);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010BDC0);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010BECC);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010C0E4);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010C268);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010C37C);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010C3D8);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010C4AC);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010C544);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010C670);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010C784);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010CB24);

void func_8010CB78(u8 *work) {
    D_801140FC[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010CBB4);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010CE6C);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010CED8);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010D000);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010D06C);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010D190);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010D198);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010D1A0);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010D260);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010D3BC);

void func_8010D474(u8 *work) {
    D_80114134[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010D4B0);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010D600);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010D908);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010DE88);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010DED4);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010DF3C);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010DFE8);

void func_8010E028(u8 *work) {
    D_80114160[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010E064);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010E114);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010E1E4);

void func_8010E260(u8 *work) {
    D_80114178[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010E29C);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010E340);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010E520);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010E6C4);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010E79C);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010E828);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010EA20);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010EAA8);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010EB70);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010EC30);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010ECD4);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010ED14);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010EF00);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010EF7C);

void func_8010EFE8(u8 *work) {
    D_80114214[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010F024);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010F23C);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010F274);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010F324);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010F32C);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010F3DC);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010F6C4);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010F900);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010FB38);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010FCD0);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010FD94);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010FE78);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010FFB0);

void func_80110084(u8 *work) {
    D_80114224[work[0x3]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801100C0);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80110150);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80110314);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801103A8);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80110434);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801104C8);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801105AC);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80110A54);

void func_80110BA0(u8 *work) {
    D_80114394[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80110BDC);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80110C28);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80110CC0);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80110D44);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80110DB0);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80110EA8);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80110FE4);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80111108);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80111248);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80111370);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80111420);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8011154C);

void func_80111608(u8 *work) {
    D_8011833C[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80111644);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801116E0);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80111748);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8011193C);

void func_801119F0(u8 *work) {
    D_8011847C[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80111A2C);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80111B08);

void func_80111D24(u8 *work) {
    D_80118508[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80111D60);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80111E3C);

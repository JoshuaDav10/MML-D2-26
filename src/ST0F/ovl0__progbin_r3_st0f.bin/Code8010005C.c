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
extern SCE_TBL D_80105848;
extern SCE_TBL D_80105850;
extern SCE_TBL D_80105858;
extern SCE_TBL D_80105890;
extern SCE_TBL D_80105898;
extern SCE_TBL D_801058C8;
extern SCE_TBL D_801058D0;
extern SCE_TBL D_801058D8;

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_80105EBC[])(u8 *);
extern void (*D_80105EEC[])(u8 *);
extern void (*D_80105F3C[])(u8 *);
extern void (*D_80105FD8[])(u8 *);
extern void (*D_80106034[])(u8 *);
extern void (*D_801060A0[])(u8 *);
extern void (*D_801060B0[])(u8 *);
extern void (*D_801060BC[])(u8 *);
extern void (*D_801060D4[])(u8 *);
extern void (*D_801060E8[])(u8 *);

INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_8010005C);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_801000CC);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80100210);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_8010025C);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_801002FC);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80100354);

void func_8010035C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_80105848);
        evp->x4 = 0xFF;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_801003A8);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80100400);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80100458);

void func_80100460(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_80105850);
        evp->x4 = 0xFF;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_801004AC);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_801004D4);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_8010052C);

void func_80100534(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_80105858);
        evp->x4 = 0xFF;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80100580);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_801005D8);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80100630);

void func_80100638(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_80105858);
        evp->x4 = 0xFF;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80100684);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_801006DC);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80100734);

void func_8010073C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_80105890);
        evp->x4 = 0xFF;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80100788);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_801007E0);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80100838);

void func_80100840(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_80105890);
        evp->x4 = 0xFF;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_8010088C);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_801008E4);

void func_8010093C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_80105898);
        evp->x4 = 0xFF;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80100988);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_801009E0);

void func_80100A38(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_80105898);
        evp->x4 = 0xFF;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80100A84);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80100ADC);

void func_80100B34(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_801058C8);
        evp->x4 = 0xFF;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80100B80);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80100BD8);

void func_80100C30(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_801058D0);
        evp->x4 = 0xFF;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80100C7C);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80100CD4);

void func_80100D2C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_801058D8);
        evp->x4 = 0xFF;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80100D78);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80100DD0);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80100E3C);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80100F54);

void func_80100F74(u8 *work) {
    D_80105EBC[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80100FB0);

extern ActorParams D_80105960[];
s32 func_801038DC(struct ACTOR_WORK *, s16, s32);
void func_80103734(UpdateActor *);
extern void (*D_80105EC8[])(UpdateActor *);

void func_80101170(UpdateActor *actor) {
    ActorParams *params = &D_80105960[actor->kind];
    UpdateState *state = &actor->state;

    if (!(func_801038DC((struct ACTOR_WORK *)actor, 0, state->range) & 0xFF)) {
        return;
    }
    saveActorPose(actor);
    if (state->flags & 2) {
        func_80103734(actor);
    }
    D_80105EC8[actor->step](actor);

    finishActorUpdate(actor, state, params);
}

INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_8010132C);

void func_8010134C(u8 *work) {
    D_80105EEC[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80101388);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_801013F8);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_8010146C);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_801014D4);

void func_801014F0(u8 *work) {
    D_80105F3C[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_8010152C);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80101584);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_801016E8);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_801017CC);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_801017F4);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80101870);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_801018EC);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80101950);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80101A38);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80101AF4);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80101B98);

void func_80101BDC(u8 *work) {
    D_80105FD8[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80101C18);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80101C4C);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80101DB8);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80101F8C);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_801020BC);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_801020E4);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_8010218C);

void func_80102218(u8 *work) {
    D_80106034[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80102254);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_801022B0);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_801024D8);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80102678);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_801026A0);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80102748);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_801027AC);

void func_801027FC(u8 *work) {
    D_801060A0[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80102838);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80102924);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_801029F8);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80102A9C);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80102B20);

void func_80102BE4(u8 *work) {
    D_801060B0[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80102C20);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80102D0C);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80102DE0);

void func_80102EA4(u8 *work) {
    D_801060BC[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80102EE0);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80103034);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80103084);

void func_801030E8(u8 *work) {
    D_801060D4[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80103124);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80103284);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_8010330C);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_801033C4);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_8010341C);

void func_801034F0(u8 *work) {
    D_801060E8[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_8010352C);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80103614);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80103694);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80103734);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_8010379C);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_8010383C);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_8010384C);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_8010388C);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_801038DC);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80103984);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80103A74);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80103C28);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80103CD8);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80103E08);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80103E70);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80103F60);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_801040E0);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80104264);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_801043CC);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80104490);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_801045C0);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80104798);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_801047D8);

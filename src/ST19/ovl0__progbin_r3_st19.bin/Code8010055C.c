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
void func_8001E20C(s8);
extern SCE_TBL D_801171A8;
extern SCE_TBL D_80117188;
extern SCE_TBL D_801171B0;
extern SCE_TBL D_80117190;
extern SCE_TBL D_801171B8;
extern SCE_TBL D_80117198;
extern SCE_TBL D_801171C8;
extern SCE_TBL D_801171A0;

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_80117794[])(u8 *);
extern void (*D_801177C4[])(u8 *);
extern void (*D_80117814[])(u8 *);
extern void (*D_801178B0[])(u8 *);
extern void (*D_8011790C[])(u8 *);
extern void (*D_80117978[])(u8 *);
extern void (*D_80117988[])(u8 *);
extern void (*D_80117994[])(u8 *);
extern void (*D_801179AC[])(u8 *);
extern void (*D_801179C0[])(u8 *);
extern void (*D_80117EBC[])(u8 *);
extern void (*D_8011804C[])(u8 *);
extern void (*D_80118094[])(u8 *);
extern void (*D_80118164[])(u8 *);
extern void (*D_8011822C[])(u8 *);
extern void (*D_80118264[])(u8 *);
extern void (*D_80118290[])(u8 *);
extern void (*D_801182A8[])(u8 *);
extern void (*D_801182EC[])(u8 *);
extern void (*D_80118348[])(u8 *);
extern void (*D_80118480[])(u8 *);
extern void (*D_80118488[])(u8 *);
extern void (*D_80118494[])(u8 *);
extern void (*D_80118510[])(u8 *);
extern void (*D_80119D20[])(u8 *);
extern void (*D_80119D50[])(u8 *);
extern void (*D_8011A3A8[])(u8 *);

INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010055C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801005CC);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80100780);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801007CC);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80100820);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801008F0);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010094C);

void func_80100954(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_801171A8);
        evp->x4 = 0xFF;
    }
}

void func_801009A0(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_80117188);
        evp->x4 = 0xFF;
    }
}

void func_801009EC(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_801171B0);
        evp->x4 = 0xFF;
    }
}

void func_80100A38(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_80117190);
        evp->x4 = 0xFF;
    }
}

void func_80100A84(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_801171B8);
        evp->x4 = 0xFF;
    }
}

void func_80100AD0(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_80117198);
        func_8001E20C(10);
        func_8001E20C(11);
        evp->x4 = 0xFF;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80100B2C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80100C6C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80100CD0);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80100D34);

void func_80100DDC(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_801171C8);
        evp->x4 = 0xFF;
    }
}

void func_80100E28(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_801171A0);
        evp->x4 = 0xFF;
    }
}

void func_80100E74(u8 *work) {
    D_80117794[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80100EB0);

extern ActorParams D_80117238[];
s32 func_801037DC(struct ACTOR_WORK *, s16, s32);
void func_80103634(UpdateActor *);
extern void (*D_801177A0[])(UpdateActor *);

void func_80101070(UpdateActor *actor) {
    ActorParams *params = &D_80117238[actor->kind];
    UpdateState *state = &actor->state;

    if (!(func_801037DC((struct ACTOR_WORK *)actor, 0, state->range) & 0xFF)) {
        return;
    }
    saveActorPose(actor);
    if (state->flags & 2) {
        func_80103634(actor);
    }
    D_801177A0[actor->step](actor);

    finishActorUpdate(actor, state, params);
}

INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010122C);

void func_8010124C(u8 *work) {
    D_801177C4[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80101288);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801012F8);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010136C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801013D4);

void func_801013F0(u8 *work) {
    D_80117814[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010142C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80101484);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801015E8);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801016CC);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801016F4);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80101770);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801017EC);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80101850);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80101938);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801019F4);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80101A98);

void func_80101ADC(u8 *work) {
    D_801178B0[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80101B18);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80101B4C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80101CB8);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80101E8C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80101FBC);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80101FE4);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010208C);

void func_80102118(u8 *work) {
    D_8011790C[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80102154);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801021B0);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801023D8);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80102578);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801025A0);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80102648);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801026AC);

void func_801026FC(u8 *work) {
    D_80117978[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80102738);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80102824);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801028F8);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010299C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80102A20);

void func_80102AE4(u8 *work) {
    D_80117988[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80102B20);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80102C0C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80102CE0);

void func_80102DA4(u8 *work) {
    D_80117994[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80102DE0);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80102F34);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80102F84);

void func_80102FE8(u8 *work) {
    D_801179AC[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80103024);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80103184);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010320C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801032C4);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010331C);

void func_801033F0(u8 *work) {
    D_801179C0[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010342C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80103514);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80103594);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80103634);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010369C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010373C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010374C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010378C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801037DC);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80103884);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801039B8);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80103B3C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80104104);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80104124);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801044B4);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80104548);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010464C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801046A0);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80104954);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80104B80);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80104D38);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80104E94);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80104F04);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80104F34);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80104FE8);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010514C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80105154);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010522C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801052E8);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010533C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80105390);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801053B8);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80105408);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80105474);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010556C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80105818);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80105E10);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80105E30);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010601C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80106238);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801064A0);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801066C0);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801067D0);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80106860);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80106A8C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80106AC0);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80106ADC);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80106CF4);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80107040);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80107090);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801070FC);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010714C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80107178);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010720C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801073C4);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801073CC);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801074A4);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80107560);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801075B4);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80107608);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80107630);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010767C);

void func_801076E8(u8 *work) {
    D_80117EBC[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80107724);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80107898);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80107DD4);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80108018);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80108038);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80108044);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010806C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801080C0);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80108270);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80108374);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801085A4);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801086F0);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80108750);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010896C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80108CAC);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80108D18);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80108DB4);

void func_80108F20(u8 *work) {
    D_8011804C[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80108F5C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80109304);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010977C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80109784);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801097A8);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801097D8);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801097E0);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80109834);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80109854);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80109874);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010991C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801099CC);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80109A38);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80109B18);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80109BB4);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80109D78);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80109FE0);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010A04C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010A08C);

void func_8010A0BC(u8 *work) {
    D_80118094[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010A0F8);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010A1EC);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010A298);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010A6D8);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010A78C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010A86C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010A924);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010ABC0);

void func_8010AEBC(u8 *work) {
    D_80118164[work[0x3]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010AEF8);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010B040);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010B158);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010B320);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010B340);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010B474);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010B4EC);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010B64C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010B7F4);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010BC00);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010BD20);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010BD8C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010BE34);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010BF7C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010C034);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010C18C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010C248);

void func_8010C268(u8 *work) {
    D_8011822C[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010C2A4);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010C55C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010C5C8);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010C6F0);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010C75C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010C880);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010C888);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010C890);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010C950);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010CAAC);

void func_8010CB64(u8 *work) {
    D_80118264[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010CBA0);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010CCF0);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010CFF8);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010D578);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010D5C4);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010D62C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010D6D8);

void func_8010D718(u8 *work) {
    D_80118290[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010D754);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010D804);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010D8D4);

void func_8010D950(u8 *work) {
    D_801182A8[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010D98C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010DA30);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010DC10);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010DDB4);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010DE8C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010DF18);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010E110);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010E198);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010E260);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010E320);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010E3C4);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010E404);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010E5F0);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010E66C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010E6D8);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010E764);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010E798);

void func_8010E7B8(u8 *work) {
    D_801182EC[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010E7F4);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010E93C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010E99C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010EAA4);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010EB10);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010EC34);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010ED08);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010ED28);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010ED94);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010EE8C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010EFC8);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010F0EC);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010F22C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010F354);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010F404);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010F530);

void func_8010F5EC(u8 *work) {
    D_80118348[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010F628);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010F8B8);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010F91C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010FA00);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010FA54);

void func_8010FAC4(u8 *work) {
    D_80118480[work[0x3]](work);
}

void func_8010FB00(u8 *work) {
    D_80118488[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010FB3C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010FBF4);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010FC58);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010FCD4);

void func_8010FE88(u8 *work) {
    D_80118494[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010FEC4);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010FFB0);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010FFF8);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80110040);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801100AC);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80110200);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80110220);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80110380);

void func_801103A0(u8 *work) {
    D_80118510[work[0x4]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801103DC);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80110630);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801106C4);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801108C8);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801109C0);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80110AB8);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80110AC0);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80110BD0);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80110C88);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80110CCC);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80110D14);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80110DAC);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80110DF0);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80110E44);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80110F00);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80110F44);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80110FE0);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80111024);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801110B4);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80111144);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8011119C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8011122C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8011125C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801113C4);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80111458);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80111564);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80111634);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801117A8);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801119DC);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80111A78);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80111B1C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80111C08);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80111C6C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80111D50);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80111DE4);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80111E84);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80111EC0);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80111EFC);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80111FE4);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80112048);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80112328);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801123F8);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80112464);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8011251C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80112544);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801125AC);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801126CC);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80112738);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8011277C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801128E8);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801129C8);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80112A10);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80112A38);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80112A60);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80112A88);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80112ADC);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80112B04);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80112BD8);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80112CC0);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80112D00);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80113048);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80113134);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801131F0);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8011327C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80113350);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801133E0);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80113460);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801134E4);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80113548);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801135FC);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801136DC);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80113708);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801137F0);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80113874);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80113930);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801139E4);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80113A2C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80113B78);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80113BDC);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80113C30);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80113CEC);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80113D78);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80113E04);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80113E90);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80113F24);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80113FA0);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8011400C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80114078);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801140E4);

void func_801141B8(u8 *work) {
    D_80119D20[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801141F4);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80114668);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80114690);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801146B8);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80114800);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80114864);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80114920);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801149BC);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80114A38);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80114AEC);

void func_80114BA0(u8 *work) {
    D_80119D50[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80114BDC);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80114CC0);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80114DAC);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80114E60);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80114FC4);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80115008);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80115154);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801151B8);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8011520C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80115260);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801152BC);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80115310);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80115318);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80115320);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80115328);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801153D4);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801153DC);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80115480);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8011551C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801155C0);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80115634);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801156B8);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80115734);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80115764);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801157D0);

void func_80115888(u8 *work) {
    D_8011A3A8[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801158C4);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80116038);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80116060);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80116088);

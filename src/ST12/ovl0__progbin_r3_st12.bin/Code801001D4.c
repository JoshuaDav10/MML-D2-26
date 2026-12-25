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
extern SCE_TBL D_80108798;
extern SCE_TBL D_801087A0;

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_80108B68[])(u8 *);
extern void (*D_80109140[])(u8 *);
extern void (*D_80109170[])(u8 *);
extern void (*D_801091C0[])(u8 *);
extern void (*D_8010925C[])(u8 *);
extern void (*D_801092B8[])(u8 *);
extern void (*D_80109324[])(u8 *);
extern void (*D_80109334[])(u8 *);
extern void (*D_80109340[])(u8 *);
extern void (*D_80109358[])(u8 *);
extern void (*D_8010936C[])(u8 *);
extern void (*D_801093F4[])(u8 *);

INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801001D4);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_8010023C);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801003B8);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801003C8);

void func_80100468(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_80108798);
        evp->x4++;
    }
}

void func_801004BC(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_801087A0);
        evp->x4++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80100510);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801005BC);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80100664);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_8010070C);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801007B4);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80100828);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80100878);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80100880);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80100910);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80100A74);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80100A7C);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80100A84);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80100B60);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80100BF8);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80100C7C);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80100CC4);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80100D48);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80100D88);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80101034);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801010A0);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801011C4);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80101298);

void func_801012B8(u8 *work) {
    D_80108B68[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801012F4);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801015AC);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80101618);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80101740);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801017AC);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801018D0);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801018D8);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801018E0);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801018E8);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801019E4);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801019EC);

void func_80101B08(u8 *work) {
    D_80109140[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80101B44);

extern ActorParams D_80108BE4[];
s32 func_80104470(struct ACTOR_WORK *, s16, s32);
void func_801042C8(UpdateActor *);
extern void (*D_8010914C[])(UpdateActor *);

void func_80101D04(UpdateActor *actor) {
    ActorParams *params = &D_80108BE4[actor->kind];
    UpdateState *state = &actor->state;

    if (!(func_80104470((struct ACTOR_WORK *)actor, 0, state->range) & 0xFF)) {
        return;
    }
    saveActorPose(actor);
    if (state->flags & 2) {
        func_801042C8(actor);
    }
    D_8010914C[actor->step](actor);

    finishActorUpdate(actor, state, params);
}

INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80101EC0);

void func_80101EE0(u8 *work) {
    D_80109170[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80101F1C);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80101F8C);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80102000);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80102068);

void func_80102084(u8 *work) {
    D_801091C0[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801020C0);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80102118);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_8010227C);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80102360);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80102388);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80102404);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80102480);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801024E4);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801025CC);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80102688);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_8010272C);

void func_80102770(u8 *work) {
    D_8010925C[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801027AC);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801027E0);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_8010294C);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80102B20);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80102C50);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80102C78);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80102D20);

void func_80102DAC(u8 *work) {
    D_801092B8[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80102DE8);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80102E44);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_8010306C);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_8010320C);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80103234);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801032DC);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80103340);

void func_80103390(u8 *work) {
    D_80109324[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801033CC);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801034B8);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_8010358C);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80103630);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801036B4);

void func_80103778(u8 *work) {
    D_80109334[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801037B4);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801038A0);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80103974);

void func_80103A38(u8 *work) {
    D_80109340[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80103A74);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80103BC8);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80103C18);

void func_80103C7C(u8 *work) {
    D_80109358[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80103CB8);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80103E18);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80103EA0);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80103F58);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80103FB0);

void func_80104084(u8 *work) {
    D_8010936C[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801040C0);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801041A8);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80104228);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801042C8);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80104330);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801043D0);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801043E0);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80104420);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80104470);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80104518);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801045E4);
void func_801045E4(UpdateActor *);
void func_80104DD0(UpdateActor *, s32);
void func_80104DB0(UpdateActor *, s32);
u8 func_80104F9C(UpdateActor *, u32 *);
void func_80104C60(UpdateActor *, u32);
void func_80104CE8(UpdateActor *);
void func_80104F28(UpdateActor *, u32);

void func_801046B8(UpdateActor *actor) {
    updateWanderingFlyer(actor, func_801045E4, func_80104DD0, func_80104DB0,
                         func_80104F9C, func_80104C60, func_80104CE8,
                         func_80104F28);
}

s32 func_80104DF8(UpdateActor *);

void func_80104AF8(UpdateActor *actor) {
    updateTalkingActor(actor, func_801045E4, func_80104DF8, 0x2A);
}

INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80104C60);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80104CE8);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80104DB0);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80104DD0);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80104DF8);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80104F28);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80104F9C);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_8010500C);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80105070);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_8010510C);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801051A0);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80105218);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80105308);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80105408);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80105460);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80105540);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80105560);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_8010563C);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80105690);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801057F4);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80105974);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80105994);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80105CF0);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80105DA0);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80105F78);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80105F88);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801061B4);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801063F8);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80106474);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_8010652C);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801065B8);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80106628);

void func_80106798(u8 *work) {
    D_801093F4[work[0x3]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801067D4);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_8010691C);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80106A34);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80106BFC);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80106C1C);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80106D50);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80106DC8);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80106F28);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801070D0);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801074DC);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801075FC);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80107668);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80107710);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80107858);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80107910);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80107A68);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80107B24);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80107B44);

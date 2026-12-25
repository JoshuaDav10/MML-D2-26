#include "common.h"
#include "stage_actor_update.h"
#include "stage_spawn_actor.h"
#include "stage_npc.h"
#include "stage_npc_actor.h"
#include "stage_talk_update.h"
#include "stage_anim_actor.h"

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

extern u8 D_80104840[];
extern u8 D_801049C0[];
extern u8 D_801049DC[];
extern u8 D_80104A24[];
extern u8 D_80104A28[];
extern u8 D_80104A2C[];
extern u8 D_800B5320;

/* Points the scene system's scratchpad slots at this stage's tables. */
void func_8010005C(void) {
    *(u8 **)0x1F800058 = D_80104840;
    *(u8 **)0x1F80005C = D_801049C0;
    *(u8 **)0x1F800060 = D_801049DC;
    *(u8 **)0x1F800064 = D_80104A24;
    *(u8 **)0x1F800068 = D_80104A28;
    *(u8 **)0x1F80006C = D_80104A2C;
    D_800B5320 = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_801000CC);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80100210);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_8010025C);

extern SCE_TBL D_80105860;

/* Runs the event script once, then marks the event as finished. */
void func_801002FC(EVE_WORK *event) {
    switch (event->x4) {
    case 0:
    case 1:
        func_8001DF10(&D_80105860);
        event->x4 = 0xFF;
        break;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80100354);

void func_8010035C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_80105848);
        evp->x4 = 0xFF;
    }
}

extern SCE_TBL D_80105868;

/* Runs the event script once, then marks the event as finished. */
void func_801003A8(EVE_WORK *event) {
    switch (event->x4) {
    case 0:
    case 1:
        func_8001DF10(&D_80105868);
        event->x4 = 0xFF;
        break;
    }
}

extern SCE_TBL D_80105888;

/* Runs the event script once, then marks the event as finished. */
void func_80100400(EVE_WORK *event) {
    switch (event->x4) {
    case 0:
    case 1:
        func_8001DF10(&D_80105888);
        event->x4 = 0xE1;
        break;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80100458);

void func_80100460(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_80105850);
        evp->x4 = 0xFF;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_801004AC);

extern SCE_TBL D_801058A0;

/* Runs the event script once, then marks the event as finished. */
void func_801004D4(EVE_WORK *event) {
    switch (event->x4) {
    case 0:
    case 1:
        func_8001DF10(&D_801058A0);
        event->x4 = 0xE1;
        break;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_8010052C);

void func_80100534(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_80105858);
        evp->x4 = 0xFF;
    }
}

extern SCE_TBL D_80105870;

/* Runs the event script once, then marks the event as finished. */
void func_80100580(EVE_WORK *event) {
    switch (event->x4) {
    case 0:
    case 1:
        func_8001DF10(&D_80105870);
        event->x4 = 0xFF;
        break;
    }
}

extern SCE_TBL D_801058A0;

/* Runs the event script once, then marks the event as finished. */
void func_801005D8(EVE_WORK *event) {
    switch (event->x4) {
    case 0:
    case 1:
        func_8001DF10(&D_801058A0);
        event->x4 = 0xE1;
        break;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80100630);

void func_80100638(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_80105858);
        evp->x4 = 0xFF;
    }
}

extern SCE_TBL D_80105870;

/* Runs the event script once, then marks the event as finished. */
void func_80100684(EVE_WORK *event) {
    switch (event->x4) {
    case 0:
    case 1:
        func_8001DF10(&D_80105870);
        event->x4 = 0xFF;
        break;
    }
}

extern SCE_TBL D_801058A0;

/* Runs the event script once, then marks the event as finished. */
void func_801006DC(EVE_WORK *event) {
    switch (event->x4) {
    case 0:
    case 1:
        func_8001DF10(&D_801058A0);
        event->x4 = 0xE1;
        break;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80100734);

void func_8010073C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_80105890);
        evp->x4 = 0xFF;
    }
}

extern SCE_TBL D_80105878;

/* Runs the event script once, then marks the event as finished. */
void func_80100788(EVE_WORK *event) {
    switch (event->x4) {
    case 0:
    case 1:
        func_8001DF10(&D_80105878);
        event->x4 = 0xFF;
        break;
    }
}

extern SCE_TBL D_801058A0;

/* Runs the event script once, then marks the event as finished. */
void func_801007E0(EVE_WORK *event) {
    switch (event->x4) {
    case 0:
    case 1:
        func_8001DF10(&D_801058A0);
        event->x4 = 0xE1;
        break;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80100838);

void func_80100840(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_80105890);
        evp->x4 = 0xFF;
    }
}

extern SCE_TBL D_80105878;

/* Runs the event script once, then marks the event as finished. */
void func_8010088C(EVE_WORK *event) {
    switch (event->x4) {
    case 0:
    case 1:
        func_8001DF10(&D_80105878);
        event->x4 = 0xFF;
        break;
    }
}

extern SCE_TBL D_801058A8;

/* Runs the event script once, then marks the event as finished. */
void func_801008E4(EVE_WORK *event) {
    switch (event->x4) {
    case 0:
    case 1:
        func_8001DF10(&D_801058A8);
        event->x4 = 0xE1;
        break;
    }
}

void func_8010093C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_80105898);
        evp->x4 = 0xFF;
    }
}

extern SCE_TBL D_80105880;

/* Runs the event script once, then marks the event as finished. */
void func_80100988(EVE_WORK *event) {
    switch (event->x4) {
    case 0:
    case 1:
        func_8001DF10(&D_80105880);
        event->x4 = 0xFF;
        break;
    }
}

extern SCE_TBL D_801058A8;

/* Runs the event script once, then marks the event as finished. */
void func_801009E0(EVE_WORK *event) {
    switch (event->x4) {
    case 0:
    case 1:
        func_8001DF10(&D_801058A8);
        event->x4 = 0xE1;
        break;
    }
}

void func_80100A38(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_80105898);
        evp->x4 = 0xFF;
    }
}

extern SCE_TBL D_80105880;

/* Runs the event script once, then marks the event as finished. */
void func_80100A84(EVE_WORK *event) {
    switch (event->x4) {
    case 0:
    case 1:
        func_8001DF10(&D_80105880);
        event->x4 = 0xFF;
        break;
    }
}

extern SCE_TBL D_801058B0;

/* Runs the event script once, then marks the event as finished. */
void func_80100ADC(EVE_WORK *event) {
    switch (event->x4) {
    case 0:
    case 1:
        func_8001DF10(&D_801058B0);
        event->x4 = 0xE1;
        break;
    }
}

void func_80100B34(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_801058C8);
        evp->x4 = 0xFF;
    }
}

extern SCE_TBL D_801058E0;

/* Runs the event script once, then marks the event as finished. */
void func_80100B80(EVE_WORK *event) {
    switch (event->x4) {
    case 0:
    case 1:
        func_8001DF10(&D_801058E0);
        event->x4 = 0xFF;
        break;
    }
}

extern SCE_TBL D_801058B8;

/* Runs the event script once, then marks the event as finished. */
void func_80100BD8(EVE_WORK *event) {
    switch (event->x4) {
    case 0:
    case 1:
        func_8001DF10(&D_801058B8);
        event->x4 = 0xE1;
        break;
    }
}

void func_80100C30(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_801058D0);
        evp->x4 = 0xFF;
    }
}

extern SCE_TBL D_801058E8;

/* Runs the event script once, then marks the event as finished. */
void func_80100C7C(EVE_WORK *event) {
    switch (event->x4) {
    case 0:
    case 1:
        func_8001DF10(&D_801058E8);
        event->x4 = 0xFF;
        break;
    }
}

extern SCE_TBL D_801058C0;

/* Runs the event script once, then marks the event as finished. */
void func_80100CD4(EVE_WORK *event) {
    switch (event->x4) {
    case 0:
    case 1:
        func_8001DF10(&D_801058C0);
        event->x4 = 0xE1;
        break;
    }
}

void func_80100D2C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_801058D8);
        evp->x4 = 0xFF;
    }
}

extern SCE_TBL D_801058F0;

/* Runs the event script once, then marks the event as finished. */
void func_80100D78(EVE_WORK *event) {
    switch (event->x4) {
    case 0:
    case 1:
        func_8001DF10(&D_801058F0);
        event->x4 = 0xFF;
        break;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80100DD0);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80100E3C);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80100F54);

void func_80100F74(u8 *work) {
    D_80105EBC[work[0x8]](work);
}

extern u8 D_80105EB0[];
void func_8002F9C4(s32, s32);
void func_80101170(UpdateActor *);

/* Sets up a new townsperson: settings for its kind, home position and angle,
 * activity range and first routine, then runs one update. */
void func_80100FB0(SpawnActor *actor) {
    SpawnState *state = &actor->state;

    actor->flags |= 2;
    if (actor->param) {
        func_8002F9C4((s32)actor, (s32)&actor->param);
    } else {
        func_8002F9C4((s32)actor, 0);
    }
    if (actor->kind == 0x26) {
        actor->x158 = 0x01D701D7;
        actor->x15C.word = 0x1D7;
    } else if (actor->kind == 0x24 || actor->kind == 0x30 ||
               actor->kind == 0x42 || actor->kind == 0x53 ||
               actor->kind == 0x5C || actor->kind == 0x44) {
        actor->x158 = 0x021A021A;
        actor->x15C.word = 0x21A;
    } else if (actor->kind == 0x5E) {
        actor->x158 = 0x020001C0;
        actor->x15C.word = 0x180;
    } else {
        actor->x158 = 0x02000200;
        actor->x15C.word = 0x200;
    }
    actor->x15C.halves.high = 0x4210;
    state->mode = 2;
    state->timer = 0;
    if (actor->options & 0x10) {
        state->range = 10000;
    } else {
        state->range = 5000;
    }
    state->home = actor->pos;
    state->homeAngle = actor->angle;
    actor->table = D_80105EB0;
    actor->speed = 0;
    actor->x58 = 0;
    actor->x44 = 0;
    actor->x48 = 0;
    actor->x6E = 0;
    actor->xB0 = 0;
    actor->xB2 = 0;
    actor->x78 = 0;
    actor->routine = 1;
    actor->xA = 0;
    actor->xB = 0;
    actor->step = actor->options & 7;
    func_800322A8(actor, 0, 0);
    func_80101170((UpdateActor *)actor);
}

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

extern u8 D_80105EFC[][16];

s32 func_8010383C(u8 kind);
s32 rand(void);

/* Starts the idle action and picks a random wait from the actor's table row. */
void func_80101388(StageNpc *npc) {
    u8 *waits = D_80105EFC[npc->param0 & 3];

    npc->action = func_8010383C(npc->kind);
    npc->timer = waits[rand() & 0xF];
    npc->step++;
}

s32 func_8010379C(u8 kind);

/* When the wait ends, starts the next action and sets how long it lasts. */
void func_801013F8(StageNpc *npc) {
    if (--npc->timer == 0) {
        if (npc->kind == 0x49) {
            npc->timer = 120;
        } else {
            npc->timer = 1;
        }
        npc->action = func_8010379C(npc->kind);
        npc->step++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_8010146C);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_801014D4);

void func_801014F0(u8 *work) {
    D_80105F3C[work[0xa]](work);
}

s32 func_8010388C(void *, s32);

/* Resets the route counters and sets the walking speed. */
void func_8010152C(StageNpc *npc) {
    npc->x35C = 0;
    npc->x366 = npc->param0 * 8;
    npc->x35E = npc->x366;
    npc->speedX = func_8010388C(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->step++;
}

extern u8 D_80105F68[], D_80105FA8[], D_80105FC8[];
s32 func_8010384C(u8 kind);

/* Picks a patrolling actor's next move at random: walk, stand, or turn round.
 * The options select one of four tables of choices. */
void func_80101584(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *delays = D_80105FA8;
    u8 *choices = D_80105F68 + (actor->options & 0x30);
    u8 choice = choices[rand() & 0xF];

    switch (choice) {
    case 0:
        actor->action = func_8010384C(actor->kind);
        actor->speed = func_8010388C(actor, 1);
        break;
    case 1:
        delays += 0x10;
        actor->action = func_8010383C(actor->kind);
        break;
    default:
        if (state->lane == state->limit) {
            choice = 0xFF;
        } else {
            actor->action = func_8010384C(actor->kind);
            if (state->returning != 0) {
                actor->targetAngle = state->homeAngle;
            } else {
                actor->targetAngle = (state->homeAngle + 0x800) & 0xFFF;
            }
            delays = D_80105FC8;
        }
        break;
    }
    state->timer = delays[rand() & 0xF];
    if (choice != 0xFF) {
        actor->phase += choice + 1;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_801016E8);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_801017CC);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_801017F4);

s16 func_80031D5C(s16 target, s16 current, s16 step);

/* Turns towards the target angle, then waits 20 frames in the idle action. */
void func_80101870(StageNpc *npc) {
    s16 turn = func_80031D5C(npc->targetAngle, npc->angle, 0x40);

    if (turn == 0) {
        npc->timer = 20;
        npc->action = func_8010383C(npc->kind);
        npc->step++;
    }
    npc->angle = (npc->angle + turn) & 0xFFF;
}

/* When the wait ends, starts the next action with a 70 frame timer. */
void func_801018EC(StageNpc *npc) {
    if (--npc->timer == 0) {
        npc->action = func_8010379C(npc->kind);
        npc->timer = 70;
        npc->step++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80101950);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80101A38);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80101AF4);

/* When the animation ends, starts the turning action and moves to step 8. */
void func_80101B98(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->step = 8;
        npc->action = func_8010384C(npc->kind);
    }
}

void func_80101BDC(u8 *work) {
    D_80105FD8[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80101C18);

extern u8 D_80105FF4[], D_80106004[];

/* Picks a patrolling actor's next move at random: walk on, stand, or look behind.
 * D_80106004 holds sixteen delays for each. */
void func_80101C4C(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *delays = D_80106004;

    switch (D_80105FF4[rand() & 0xF]) {
    case 0:
        if (state->lane == 0) {
            actor->phase += 1;
        } else {
            actor->phase += 2;
        }
        if (actor->options & 8) {
            actor->speed = func_8010388C(actor, 2);
            actor->action = 2;
        } else {
            actor->speed = func_8010388C(actor, 1);
            actor->action = func_8010384C(actor->kind);
        }
        delays = D_80106004;
        break;
    case 1:
        actor->action = func_8010383C(actor->kind);
        delays += 0x10;
        actor->phase += 3;
        break;
    case 2:
        actor->action = func_8010384C(actor->kind);
        delays += 0x20;
        state->laneAngle = (actor->rot.y + 0x800) & 0xFFF;
        actor->phase += 4;
        break;
    }
    state->timer = delays[rand() & 0xF];
}

void func_8002FEA4(NpcActor *, s16, s16, s16);

/* Walks one step of a patrol. The position is reset at either end of the line so
 * that errors do not build up. */
void func_80101DB8(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;

    if (state->reversed == 0 && state->returning == 0 && state->stepsLeft == state->limit) {
        actor->rot.y = state->homeAngle;
        actor->pos = state->home;
        actor->fixed.x = actor->pos.x << 16;
        actor->fixed.y = actor->pos.y << 16;
        actor->fixed.z = actor->pos.z << 16;
    } else if (state->reversed != 0 && state->returning == 0 && state->stepsLeft == 1) {
        actor->rot.y = (state->homeAngle + 0x800) & 0xFFF;
        actor->pos = state->home;
        actor->fixed.x = actor->pos.x << 16;
        actor->fixed.y = actor->pos.y << 16;
        actor->fixed.z = actor->pos.z << 16;
    }
    func_8002FEA4(actor, actor->speed, 0, 0);
    if (--state->stepsLeft == 0) {
        actor->targetAngle = (actor->rot.y + 0x800) & 0xFFF;
        state->lane = 1 - state->lane;
        actor->phase = 1;
    } else if (--state->timer == 0) {
        actor->phase = 1;
    } else if ((u8)func_801038DC((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
        actor->action = func_8010383C(actor->kind);
        state->timer = 60;
        actor->phase = 6;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80101F8C);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_801020BC);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_801020E4);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_8010218C);

void func_80102218(u8 *work) {
    D_80106034[work[0xa]](work);
}

/* Sets the walking speed and reads the route limits from the parameters. */
void func_80102254(StageNpc *npc) {
    npc->speedX = func_8010388C(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->x35C = npc->param0 * 16;
    npc->x35E = npc->param1 * 16;
    npc->step++;
}

extern u8 D_80106050[], D_80106060[], D_80106070[], D_80106080[], D_80106090[];

/* Picks the next thing a wandering actor does (walk on, stand, run home or turn)
 * from random tables, and how long it lasts. */
void func_801022B0(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;
    u8 *choices;
    u8 *runChances;
    u8 *delays;
    u8 choice;
    u16 x;
    u16 z;

    if (actor->kind == 0x2A) {
        choices = D_80106060;
        runChances = D_80106080;
        delays = D_80106090;
    } else {
        choices = D_80106050;
        runChances = D_80106070;
        delays = D_80106090;
    }
    choice = choices[rand() & 0xF];
    switch (choice) {
    case 0:
        if ((actor->options & 8) || runChances[rand() & 0xF]) {
            actor->action = 2;
            actor->speed = func_8010388C(actor, 2);
        } else {
            actor->action = func_8010384C(actor->kind);
            actor->speed = func_8010388C(actor, 1);
        }
        break;
    case 1:
        actor->action = func_8010383C(actor->kind);
        break;
    case 2:
        x = actor->pos.x - state->home.x + (state->width >> 1);
        z = actor->pos.z - state->home.z + (state->depth >> 1);
        if (x < state->width && z < state->depth) {
            actor->speed = func_8010388C(actor, 1);
            actor->action = 2;
        } else {
            choice = 0xFF;
        }
        break;
    default:
        actor->targetAngle = rand() & 0xFFF;
        actor->action = func_8010384C(actor->kind);
        state->nextPhase = 1;
        break;
    }
    state->timer = delays[rand() & 0xF];
    if (choice != 0xFF) {
        actor->phase += choice + 1;
    }
}

/* Walks a wandering actor forward and turns it round at the edge of its area.
 * It stops when the player is in the way. */
void func_801024D8(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;

    if ((u8)func_801038DC((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
        if (actor->kind == 0x2A) {
            state->savedPhase = actor->phase;
            state->savedAction = actor->action;
            actor->phase = 6;
        } else {
            actor->phase = 1;
        }
        return;
    }
    func_8002FEA4(actor, actor->speed, 0, 0);
    if (actor->pos.x > state->home.x + state->width) {
        actor->pos.x = state->home.x + state->width;
        actor->phase = 5;
        state->nextPhase = 2;
        actor->targetAngle = 0x1000 - actor->rot.y;
        state->timer += 10;
    } else if (actor->pos.x < state->home.x - state->width) {
        actor->pos.x = state->home.x - state->width;
        actor->phase = 5;
        state->nextPhase = 2;
        actor->targetAngle = 0x1000 - actor->rot.y;
        state->timer += 10;
    }
    if (actor->pos.z > state->home.z + state->depth) {
        actor->pos.z = state->home.z + state->depth;
        actor->phase = 5;
        actor->targetAngle = (0x800 - actor->rot.y) & 0xFFF;
        state->nextPhase = 2;
        state->timer += 10;
    } else if (actor->pos.z < state->home.z - state->depth) {
        actor->pos.z = state->home.z - state->depth;
        actor->phase = 5;
        actor->targetAngle = (0x800 - actor->rot.y) & 0xFFF;
        state->nextPhase = 2;
        state->timer += 10;
    }
    actor->fixed.x = actor->pos.x << 16;
    actor->fixed.y = actor->pos.y << 16;
    actor->fixed.z = actor->pos.z << 16;
    if (--state->timer == 0) {
        actor->phase = 1;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80102678);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_801026A0);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80102748);

/* Prepares a half turn, after which step 1 follows. */
void func_801027AC(StageNpc *npc) {
    npc->targetAngle = (npc->angle + 0x800) & 0xFFF;
    npc->action = func_8010384C(npc->kind);
    npc->x366 = 1;
    npc->step = 5;
}

void func_801027FC(u8 *work) {
    D_801060A0[work[0x34b]](work);
}

s32 func_80063BC8(void *, s32, s32, s32);

/* Starts a conversation: remembers the pose to return to and sets the turn rate
 * to an eighth of the angle to the player. */
void func_80102838(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = func_8010383C(actor->kind);
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80102924);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_801029F8);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80102A9C);

u8 func_80102A9C(NpcActor *actor);

/* Turns back to the angle held before the conversation, then resumes the old
 * action and routine. */
void func_80102B20(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = func_80031D5C(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || func_80102A9C(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

void func_80102BE4(u8 *work) {
    D_801060B0[work[0x34b]](work);
}

/* Starts a conversation: remembers the pose to return to and sets the turn rate
 * to an eighth of the angle to the player. */
void func_80102C20(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = func_8010383C(actor->kind);
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80102D0C);

/* Turns back to the angle held before the conversation, then resumes the old
 * action and routine. */
void func_80102DE0(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = func_80031D5C(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || func_80102A9C(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

void func_80102EA4(u8 *work) {
    D_801060BC[work[0x34b]](work);
}

/* Starts a conversation. If the player is not in front, the actor takes a turning
 * step first and uses its second voice line. */
void func_80102EE0(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;
    u8 voice;

    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    if ((u8)func_801038DC((struct ACTOR_WORK *)actor, 0xFA, 0xC8)) {
        actor->action = func_8010383C(actor->kind);
        state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        state->step++;
        voice = actor->voice;
    } else {
        /* This keeps the result of the comparison, not the turn itself. */
        if ((state->turnRate = func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x20) > 0)) {
            actor->action = 3;
        } else {
            actor->action = 4;
        }
        state->step = 4;
        voice = actor->voice + 1;
    }
    func_80063BC8(&actor->pos, 0, 0, voice);
}

extern s8 D_800987B0[];

/* Once D_800987B0 clears, picks the closing action and advances the talk. */
void func_80103034(StageNpc *npc) {
    NpcTalk *talk = &npc->talk;

    if (D_800987B0[0] == 0) {
        talk->flags &= ~4;
        if (talk->turnRate != 0) {
            npc->action = 5;
        } else {
            npc->action = 6;
        }
        talk->step++;
    }
}

/* When the animation ends, leaves the talk and enters the next routine. */
void func_80103084(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->action = func_8010383C(npc->kind);
        npc->action = npc->talk.arrivalAction;
        npc->talk.flags |= 2;
        npc->routine = npc->nextRoutine & 7;
    }
}

void func_801030E8(u8 *work) {
    D_801060D4[work[0x34b]](work);
}

extern s32 D_800A396C;
s32 func_80031198(ActorVector *, ActorVector *);
void func_80039FAC(ActorFixed *, s32, s32, s32);

/* Starts a conversation with the player held still and the camera aimed at the
 * speaker. */
void func_80103124(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;
    ActorFixed target;
    ActorVector pos;

    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    player->flags &= ~2;
    /* Going through `player` here would change the code. */
    ((NpcPlayer *)&Player_work)->routine = 0x10;
    ((NpcPlayer *)&Player_work)->step = 0;
    pos = actor->pos;
    target.x = actor->pos.x;
    target.y = actor->pos.y - 0x30;
    target.z = actor->pos.z;
    func_80039FAC(&target, 0x100, func_80031198(&pos, &player->pos), D_800A396C + 0x6C);
    actor->action = func_8010383C(actor->kind);
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    state->step++;
}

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

extern void (*D_801060F4[])(AnimActor *);

/* Saves the previous pose, runs the current routine, then draws the shadow and
 * steps the animation. The first call only counts itself and does not animate. */
void func_80103984(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_801060F4[actor->routine](actor);
    if (actor->flags & 2) {
        func_8002C8CC((UpdateActor *)actor, 0x30, 0x200, 0);
    }
    if (actor->phase != 0) {
        func_80032488((UpdateActor *)actor);
    } else {
        actor->phase++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80103A74);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80103C28);

extern NpcActor *D_800B5334;
extern s32 D_800A396C;
extern ActorFixed D_801061A0;

/* If this is the actor the player is talking to, holds the player still, aims the
 * camera at the actor's head and returns 1. */
s32 func_80103CD8(UpdateActor *update) {
    NpcActor *actor = (NpcActor *)update;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    if (D_800B5334 == actor) {
        actor->targetAngle = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        player->flags &= ~2;
        player->xBD |= 0x40;
        player->x184 = 0;
        D_801061A0.x = actor->head.x;
        D_801061A0.y = actor->head.y - 0x20;
        D_801061A0.z = actor->head.z;
        func_80039FAC(&D_801061A0, 0x100, func_80031198(&player->pos, &actor->pos) + 0x800, D_800A396C);
        return 1;
    }
    return 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80103E08);

extern void (*D_8010612C[])(AnimActor *);

/* Saves the previous pose, runs the current routine, then draws the shadow and
 * steps the animation. The first call only counts itself and does not animate. */
void func_80103E70(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_8010612C[actor->type](actor);
    if (actor->flags & 2) {
        func_8002C8CC((UpdateActor *)actor, 0x30, 0x200, 0);
    }
    if (actor->step != 0) {
        func_80032488((UpdateActor *)actor);
    } else {
        actor->step++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80103F60);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_801040E0);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80104264);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_801043CC);

extern NpcActor *D_800B5334;
extern s32 D_800A396C;
extern ActorFixed D_801061B0;

/* If this is the actor the player is talking to, holds the player still, aims the
 * camera at the actor's head and returns 1. */
s32 func_80104490(UpdateActor *update) {
    NpcActor *actor = (NpcActor *)update;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    if (D_800B5334 == actor) {
        actor->targetAngle = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        player->flags &= ~2;
        player->xBD |= 0x40;
        player->x184 = 0;
        D_801061B0.x = actor->head.x;
        D_801061B0.y = actor->head.y - 0x20;
        D_801061B0.z = actor->head.z;
        func_80039FAC(&D_801061B0, 0x100, func_80031198(&player->pos, &actor->pos) + 0x800, D_800A396C);
        return 1;
    }
    return 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_801045C0);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_80104798);
INCLUDE_ASM("config/overlay/splat.us.ST0F/../../../asm/ST0F/ovl0__progbin_r3_st0f.bin/nonmatchings/Code8010005C", func_801047D8);

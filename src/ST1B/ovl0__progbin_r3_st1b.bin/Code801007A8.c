#include "common.h"
#include "stage_actor_update.h"
#include "stage_talk_update.h"
#include "stage_flyer_update.h"
#include "stage_spawn_actor.h"
#include "stage_npc.h"
#include "stage_npc_actor.h"
#include "stage_flying_actor.h"
#include "stage_anim_actor.h"
#include "stage_spinning_actor.h"
#include "stage_script_state.h"
#include "stage_face_cue.h"
#include "stage_path_actor.h"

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

extern u8 D_8010C608[];
extern u8 D_8010C79C[];
extern u8 D_8010C7B8[];
extern u8 D_8010C80C[];
extern u8 D_8010C810[];
extern u8 D_8010C884[];
extern u8 D_800B5320;

/* Points the scene system's scratchpad slots at this stage's tables. */
void func_801007A8(void) {
    *(u8 **)0x1F800058 = D_8010C608;
    *(u8 **)0x1F80005C = D_8010C79C;
    *(u8 **)0x1F800060 = D_8010C7B8;
    *(u8 **)0x1F800064 = D_8010C80C;
    *(u8 **)0x1F800068 = D_8010C810;
    *(u8 **)0x1F80006C = D_8010C884;
    D_800B5320 = 0;
}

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

extern u8 D_8010E4A8[];
void func_8002F9C4(s32, s32);
void func_801026E0(UpdateActor *);

/* Sets up a new townsperson: settings for its kind, home position and angle,
 * activity range and first routine, then runs one update. */
void func_80102520(SpawnActor *actor) {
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
    actor->table = D_8010E4A8;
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
    func_801026E0((UpdateActor *)actor);
}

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

extern u8 D_8010E4F4[][16];

s32 func_80104DAC(u8 kind);

/* Starts the idle action and picks a random wait from the actor's table row. */
void func_801028F8(StageNpc *npc) {
    u8 *waits = D_8010E4F4[npc->param0 & 3];

    npc->action = func_80104DAC(npc->kind);
    npc->timer = waits[rand() & 0xF];
    npc->step++;
}

s32 func_80104D0C(u8 kind);

/* When the wait ends, starts the next action and sets how long it lasts. */
void func_80102968(StageNpc *npc) {
    if (--npc->timer == 0) {
        if (npc->kind == 0x49) {
            npc->timer = 120;
        } else {
            npc->timer = 1;
        }
        npc->action = func_80104D0C(npc->kind);
        npc->step++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801029DC);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80102A44);

void func_80102A60(u8 *work) {
    D_8010E534[work[0xa]](work);
}

s32 func_80104DFC(void *, s32);

/* Resets the route counters and sets the walking speed. */
void func_80102A9C(StageNpc *npc) {
    npc->x35C = 0;
    npc->x366 = npc->param0 * 8;
    npc->x35E = npc->x366;
    npc->speedX = func_80104DFC(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->step++;
}

extern u8 D_8010E560[], D_8010E5A0[], D_8010E5C0[];
s32 func_80104DBC(u8 kind);

/* Picks a patrolling actor's next move at random: walk, stand, or turn round.
 * The options select one of four tables of choices. */
void func_80102AF4(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *delays = D_8010E5A0;
    u8 *choices = D_8010E560 + (actor->options & 0x30);
    u8 choice = choices[rand() & 0xF];

    switch (choice) {
    case 0:
        actor->action = func_80104DBC(actor->kind);
        actor->speed = func_80104DFC(actor, 1);
        break;
    case 1:
        delays += 0x10;
        actor->action = func_80104DAC(actor->kind);
        break;
    default:
        if (state->lane == state->limit) {
            choice = 0xFF;
        } else {
            actor->action = func_80104DBC(actor->kind);
            if (state->returning != 0) {
                actor->targetAngle = state->homeAngle;
            } else {
                actor->targetAngle = (state->homeAngle + 0x800) & 0xFFF;
            }
            delays = D_8010E5C0;
        }
        break;
    }
    state->timer = delays[rand() & 0xF];
    if (choice != 0xFF) {
        actor->phase += choice + 1;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80102C58);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80102D3C);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80102D64);

/* Turns towards the target angle, then waits 20 frames in the idle action. */
void func_80102DE0(StageNpc *npc) {
    s16 turn = func_80031D5C(npc->targetAngle, npc->angle, 0x40);

    if (turn == 0) {
        npc->timer = 20;
        npc->action = func_80104DAC(npc->kind);
        npc->step++;
    }
    npc->angle = (npc->angle + turn) & 0xFFF;
}

/* When the wait ends, starts the next action with a 70 frame timer. */
void func_80102E5C(StageNpc *npc) {
    if (--npc->timer == 0) {
        npc->action = func_80104D0C(npc->kind);
        npc->timer = 70;
        npc->step++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80102EC0);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80102FA8);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80103064);

/* When the animation ends, starts the turning action and moves to step 8. */
void func_80103108(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->step = 8;
        npc->action = func_80104DBC(npc->kind);
    }
}

void func_8010314C(u8 *work) {
    D_8010E5D0[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80103188);

extern u8 D_8010E5EC[], D_8010E5FC[];

/* Picks a patrolling actor's next move at random: walk on, stand, or look behind.
 * D_8010E5FC holds sixteen delays for each. */
void func_801031BC(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *delays = D_8010E5FC;

    switch (D_8010E5EC[rand() & 0xF]) {
    case 0:
        if (state->lane == 0) {
            actor->phase += 1;
        } else {
            actor->phase += 2;
        }
        if (actor->options & 8) {
            actor->speed = func_80104DFC(actor, 2);
            actor->action = 2;
        } else {
            actor->speed = func_80104DFC(actor, 1);
            actor->action = func_80104DBC(actor->kind);
        }
        delays = D_8010E5FC;
        break;
    case 1:
        actor->action = func_80104DAC(actor->kind);
        delays += 0x10;
        actor->phase += 3;
        break;
    case 2:
        actor->action = func_80104DBC(actor->kind);
        delays += 0x20;
        state->laneAngle = (actor->rot.y + 0x800) & 0xFFF;
        actor->phase += 4;
        break;
    }
    state->timer = delays[rand() & 0xF];
}

void func_8002FEA4(void *, s16, s16, s16);

/* Walks one step of a patrol. The position is reset at either end of the line so
 * that errors do not build up. */
void func_80103328(NpcActor *actor) {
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
    } else if ((u8)func_80104E4C((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
        actor->action = func_80104DAC(actor->kind);
        state->timer = 60;
        actor->phase = 6;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801034FC);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010362C);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80103654);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801036FC);

void func_80103788(u8 *work) {
    D_8010E62C[work[0xa]](work);
}

/* Sets the walking speed and reads the route limits from the parameters. */
void func_801037C4(StageNpc *npc) {
    npc->speedX = func_80104DFC(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->x35C = npc->param0 * 16;
    npc->x35E = npc->param1 * 16;
    npc->step++;
}

extern u8 D_8010E648[], D_8010E658[], D_8010E668[], D_8010E678[], D_8010E688[];

/* Picks the next thing a wandering actor does (walk on, stand, run home or turn)
 * from random tables, and how long it lasts. */
void func_80103820(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;
    u8 *choices;
    u8 *runChances;
    u8 *delays;
    u8 choice;
    u16 x;
    u16 z;

    if (actor->kind == 0x2A) {
        choices = D_8010E658;
        runChances = D_8010E678;
        delays = D_8010E688;
    } else {
        choices = D_8010E648;
        runChances = D_8010E668;
        delays = D_8010E688;
    }
    choice = choices[rand() & 0xF];
    switch (choice) {
    case 0:
        if ((actor->options & 8) || runChances[rand() & 0xF]) {
            actor->action = 2;
            actor->speed = func_80104DFC(actor, 2);
        } else {
            actor->action = func_80104DBC(actor->kind);
            actor->speed = func_80104DFC(actor, 1);
        }
        break;
    case 1:
        actor->action = func_80104DAC(actor->kind);
        break;
    case 2:
        x = actor->pos.x - state->home.x + (state->width >> 1);
        z = actor->pos.z - state->home.z + (state->depth >> 1);
        if (x < state->width && z < state->depth) {
            actor->speed = func_80104DFC(actor, 1);
            actor->action = 2;
        } else {
            choice = 0xFF;
        }
        break;
    default:
        actor->targetAngle = rand() & 0xFFF;
        actor->action = func_80104DBC(actor->kind);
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
void func_80103A48(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;

    if ((u8)func_80104E4C((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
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

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80103BE8);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80103C10);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80103CB8);

/* Prepares a half turn, after which step 1 follows. */
void func_80103D1C(StageNpc *npc) {
    npc->targetAngle = (npc->angle + 0x800) & 0xFFF;
    npc->action = func_80104DBC(npc->kind);
    npc->x366 = 1;
    npc->step = 5;
}

void func_80103D6C(u8 *work) {
    D_8010E698[work[0x34b]](work);
}

s32 func_80063BC8(void *, s32, s32, s32);

/* Starts a conversation: remembers the pose to return to and sets the turn rate
 * to an eighth of the angle to the player. */
void func_80103DA8(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = func_80104DAC(actor->kind);
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80103E94);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80103F68);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010400C);

u8 func_8010400C(NpcActor *actor);

/* Turns back to the angle held before the conversation, then resumes the old
 * action and routine. */
void func_80104090(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = func_80031D5C(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || func_8010400C(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

void func_80104154(u8 *work) {
    D_8010E6A8[work[0x34b]](work);
}

/* Starts a conversation: remembers the pose to return to and sets the turn rate
 * to an eighth of the angle to the player. */
void func_80104190(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = func_80104DAC(actor->kind);
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010427C);

/* Turns back to the angle held before the conversation, then resumes the old
 * action and routine. */
void func_80104350(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = func_80031D5C(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || func_8010400C(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

void func_80104414(u8 *work) {
    D_8010E6B4[work[0x34b]](work);
}

/* Starts a conversation. If the player is not in front, the actor takes a turning
 * step first and uses its second voice line. */
void func_80104450(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;
    u8 voice;

    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    if ((u8)func_80104E4C((struct ACTOR_WORK *)actor, 0xFA, 0xC8)) {
        actor->action = func_80104DAC(actor->kind);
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
void func_801045A4(StageNpc *npc) {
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
void func_801045F4(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->action = func_80104DAC(npc->kind);
        npc->action = npc->talk.arrivalAction;
        npc->talk.flags |= 2;
        npc->routine = npc->nextRoutine & 7;
    }
}

void func_80104658(u8 *work) {
    D_8010E6CC[work[0x34b]](work);
}

extern s32 D_800A396C;
s32 func_80031198(void *, void *);
void func_80039FAC(ActorFixed *, s32, s32, s32);

/* Starts a conversation with the player held still and the camera aimed at the
 * speaker. */
void func_80104694(NpcActor *actor) {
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
    actor->action = func_80104DAC(actor->kind);
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    state->step++;
}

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

void func_80105108(u8 *work);
void func_80105290(u8 *work);

/* Runs the setup on the first frame and the update on every frame. */
void func_801052F8(u8 *work) {
    if (work[0x8] == 0) {
        func_80105108(work);
    }
    func_80105290(work);
}

extern void (*D_8010E700[])(UpdateActor *);

/* Save the previous pose, run the handler for this kind of actor and draw its shadow. */
void func_8010533C(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_8010E700[actor->pad3[0]](actor);
    if (actor->flags & 2) {
        func_8002C8CC(actor, 12, 0x200, 0);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80105408);
void func_80105408(UpdateActor *);
void func_80105BF4(UpdateActor *, s32);
void func_80105BD4(UpdateActor *, s32);
u8 func_80105DC0(FlyingActor *actor, u32 *height);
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

extern NpcActor *D_800B5334;
extern s32 D_800A396C;
extern ActorFixed D_80113E64;

/* If this is the actor the player is talking to, holds the player still, aims the
 * camera at the actor's head and returns 1. */
s32 func_80105C1C(UpdateActor *update) {
    NpcActor *actor = (NpcActor *)update;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    if (D_800B5334 == actor) {
        actor->targetAngle = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        player->flags &= ~2;
        player->xBD |= 0x40;
        player->x184 = 0;
        D_80113E64.x = actor->head.x;
        D_80113E64.y = actor->head.y - 0x20;
        D_80113E64.z = actor->head.z;
        func_80039FAC(&D_80113E64, 0x100, func_80031198(&player->pos, &actor->pos) + 0x800, D_800A396C);
        return 1;
    }
    return 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80105D4C);

void func_80031824(void *actor);
s32 func_80048DAC(s16 *position);
s32 func_8004B414(FlyingActor *actor);

/* Moves the actor and reports its height through `height`. Returns 1 when the
 * new position is outside the map and the actor was removed. */
u8 func_80105DC0(FlyingActor *actor, u32 *height) {
    func_8002FEA4(actor, actor->speedX, actor->speedY, 0);
    if (func_80048DAC(&actor->x)) {
        func_80031824(actor);
        return 1;
    }
    *height = func_8004B414(actor);
    return 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80105E30);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80105E94);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80105F30);

/* Removes the actor when it falls too far below the ground. Otherwise applies
 * gravity, moves it and updates its animation unless the move removed it. */
void func_80105FC4(FlyingActor *actor) {
    u32 height = (s16)func_80048E6C((u8 *)actor) - 2000;

    if (actor->y < height) {
        func_80031824(actor);
    }
    actor->speedY -= 0x10;
    if (!func_80105DC0(actor, &height)) {
        func_80032488(actor);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010603C);

/* On the first step, starts animation 1 and advances. */
void func_801060AC(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 1, 0);
        actor[0xA]++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801060F8);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010617C);

void func_8010603C(u8 *work);
void func_8010617C(u8 *work);

/* Runs the setup on the first frame and the update on every frame. */
void func_801061E4(u8 *work) {
    if (work[0x8] == 0) {
        func_8010603C(work);
    }
    func_8010617C(work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80106228);

/* On the first step, starts animation 21 and advances. */
void func_80106284(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 21, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 22 and advances. */
void func_801062D0(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 22, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 23 and advances. */
void func_8010631C(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 23, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 24 and advances. */
void func_80106368(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 24, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 25 and advances. */
void func_801063B4(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 25, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 29 and advances. */
void func_80106400(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 29, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 26 and advances. */
void func_8010644C(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 26, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 27 and advances. */
void func_80106498(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 27, 0);
        actor[0xA]++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801064E4);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801065AC);

extern void (*D_8010E788[])(AnimActor *);

/* Saves the previous pose, runs the current routine, then draws the shadow and
 * steps the animation. The first call only counts itself and does not animate. */
void func_80106604(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_8010E788[actor->routine](actor);
    if (actor->flags & 2) {
        func_8002C8CC((UpdateActor *)actor, 0x30, 0x200, 0);
    }
    if (actor->step != 0) {
        func_80032488((UpdateActor *)actor);
    } else {
        actor->step++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801066F4);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80106810);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80106A34);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80106A54);

/* On the first step, starts animation 20 and advances. */
void func_80106AB0(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 20, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 21 and advances. */
void func_80106AFC(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 21, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 22 and advances. */
void func_80106B48(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 22, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 23 and advances. */
void func_80106B94(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 23, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 26 and advances. */
void func_80106BE0(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 26, 0);
        actor[0xA]++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80106C2C);

/* On the first step, starts animation 25 and advances. */
void func_80106D08(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 25, 0);
        actor[0xA]++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80106D54);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80106DBC);

extern void (*D_8010E7B0[])(AnimActor *);

/* Saves the previous pose, runs the current routine, then draws the shadow and
 * steps the animation. The first call only counts itself and does not animate. */
void func_80106E14(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_8010E7B0[actor->routine](actor);
    if (actor->flags & 2) {
        func_8002C8CC((UpdateActor *)actor, 0x30, 0x200, 0);
    }
    if (actor->phase != 0) {
        func_80032488((UpdateActor *)actor);
    } else {
        actor->phase++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80106F04);
INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010706C);

extern NpcActor *D_800B5334;
extern s32 D_800A396C;
extern ActorFixed D_80113E74;

/* If this is the actor the player is talking to, holds the player still, aims the
 * camera at the actor's head and returns 1. */
s32 func_80107114(UpdateActor *update) {
    NpcActor *actor = (NpcActor *)update;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    if (D_800B5334 == actor) {
        actor->targetAngle = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        player->flags &= ~2;
        player->xBD |= 0x40;
        player->x184 = 0;
        D_80113E74.x = actor->head.x;
        D_80113E74.y = actor->head.y - 0x20;
        D_80113E74.z = actor->head.z;
        func_80039FAC(&D_80113E74, 0x100, func_80031198(&player->pos, &actor->pos) + 0x800, D_800A396C);
        return 1;
    }
    return 0;
}

extern void (*D_8010E7C0[])(AnimActor *);

/* Saves the previous pose, runs the current routine, then draws the shadow and
 * steps the animation. The first call only counts itself and does not animate. */
void func_80107244(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_8010E7C0[actor->routine](actor);
    if (actor->flags & 2) {
        func_8002C8CC((UpdateActor *)actor, 0xC, 0x200, 0);
    }
    if (actor->xB != 0) {
        func_80032488((UpdateActor *)actor);
    } else {
        actor->xB++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80107334);

void func_8010758C(SpinningActor *actor);

/* Spins the actor. When the timer runs out, switches to routine 3. */
void func_80107434(SpinningActor *actor) {
    actor->angle = (actor->angle + actor->turnRate) & 0xFFF;
    if (--actor->timer == 0) {
        actor->routine = 3;
        actor->step = 0;
    }
    func_8010758C(actor);
}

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

extern ScriptState D_80113E94;

s32 func_8002D404(u8, s32, s32, s32);
void func_8002D320(void *, s32, s32);

/* Restarts the current animation script and applies its first entry. */
void func_801087C4(u8 *actor) {
    s32 value;

    D_80113E94.frame = 0;
    value = func_8002D404(*D_80113E94.entry, 0x2A, 0x33, 6);
    func_8002D320(*(void **)(actor + 0x88), 0x110010, value);
}

extern ScriptState D_80113E9C;

/* Restarts the current animation script and applies its first entry. */
void func_80108820(u8 *actor) {
    s32 value;

    D_80113E9C.frame = 0;
    value = func_8002D404(*D_80113E9C.entry, 0x2A, 0x33, 6);
    func_8002D320(*(void **)(actor + 0x88), 0x130012, value);
}

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_8010887C);

struct SCENE_WORK;
extern struct SCENE_WORK Scene_work;
extern FaceCue *D_80113EA4, *D_80113EA8;
extern u8 *D_8010E864[], *D_8010E870[];
extern ScriptState D_80113E94, D_80113E9C;
void func_8010887C(void *);

/* Start the next frame list of either track when its cue comes up, then update the face. */
void func_801089A4(void *actor) {
    CueScene *scene = (CueScene *)&Scene_work;

    if (*(u8 *)&D_80113EA4->scene != 0xFF && D_80113EA4->scene == scene->scene &&
        D_80113EA4->time == scene->time) {
        D_80113E94.entry = D_8010E864[D_80113EA4->frames];
        func_801087C4(actor);
        D_80113EA4++;
    }
    if (*(u8 *)&D_80113EA8->scene != 0xFF && D_80113EA8->scene == scene->scene &&
        D_80113EA8->time == scene->time) {
        D_80113E9C.entry = D_8010E870[D_80113EA8->frames];
        func_80108820(actor);
        D_80113EA8++;
    }
    func_8010887C(actor);
}

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80108AEC);

/* On the first step, starts animation 16 and advances. */
void func_80108B9C(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 16, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 17 and advances. */
void func_80108BE8(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 17, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 18 and advances. */
void func_80108C34(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 18, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 19 and advances. */
void func_80108C80(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 19, 0);
        actor[0xA]++;
    }
}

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

extern ScriptState D_80113EAC;

/* Restarts the current animation script and applies its first entry. */
void func_80109420(u8 *actor) {
    s32 value;

    D_80113EAC.frame = 0;
    value = func_8002D404(*D_80113EAC.entry, 0x33, 0x37, 5);
    func_8002D320(*(void **)(actor + 0x88), 0x110010, value);
}

extern ScriptState D_80113EB4;

/* Restarts the current animation script and applies its first entry. */
void func_8010947C(u8 *actor) {
    s32 value;

    D_80113EB4.frame = 0;
    value = func_8002D404(*D_80113EB4.entry, 0x33, 0x37, 5);
    func_8002D320(*(void **)(actor + 0x88), 0x130012, value);
}

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_801094D8);

struct SCENE_WORK;
extern struct SCENE_WORK Scene_work;
extern FaceCue *D_80113EBC, *D_80113EC0;
extern u8 *D_8010E990[], *D_8010E9A0[];
extern ScriptState D_80113EAC, D_80113EB4;
void func_801094D8(void *);

/* Start the next frame list of either track when its cue comes up, then update the face. */
void func_80109600(void *actor) {
    CueScene *scene = (CueScene *)&Scene_work;

    if (*(u8 *)&D_80113EBC->scene != 0xFF && D_80113EBC->scene == scene->scene &&
        D_80113EBC->time == scene->time) {
        D_80113EAC.entry = D_8010E990[D_80113EBC->frames];
        func_80109420(actor);
        D_80113EBC++;
    }
    if (*(u8 *)&D_80113EC0->scene != 0xFF && D_80113EC0->scene == scene->scene &&
        D_80113EC0->time == scene->time) {
        D_80113EB4.entry = D_8010E9A0[D_80113EC0->frames];
        func_8010947C(actor);
        D_80113EC0++;
    }
    func_801094D8(actor);
}

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80109748);

/* On the first step, starts animation 1 and advances. */
void func_801097F8(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 1, 0);
        actor[0xA]++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80109844);

/* On the first step, starts animation 3 and advances. */
void func_801098A4(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 3, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 4 and advances. */
void func_801098F0(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 4, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 5 and advances. */
void func_8010993C(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 5, 0);
        actor[0xA]++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1B/../../../asm/ST1B/ovl0__progbin_r3_st1b.bin/nonmatchings/Code801007A8", func_80109988);

/* On the first step, starts animation 6 and advances. */
void func_80109AC8(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 6, 0);
        actor[0xA]++;
    }
}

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

extern PathPoint D_8010EA98[];

s32 func_800302E4(PathPoint *from, PathPoint *to);

/* Faces the next path point and stores the length of the segment to it. */
void func_8010A1A8(PathActor *actor) {
    actor->angle = func_80031198(&actor->pos, &D_8010EA98[actor->pathIndex]) & 0xFFF;
    actor->step = 1;
    actor->remaining = actor->distance =
        func_800302E4(&D_8010EA98[actor->pathIndex - 1], &D_8010EA98[actor->pathIndex]);
}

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

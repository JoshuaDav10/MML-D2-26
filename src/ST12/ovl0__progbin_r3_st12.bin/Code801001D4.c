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

extern u8 D_80107E38[];
extern u8 D_80107FC4[];
extern u8 D_80107FE0[];
extern u8 D_80108034[];
extern u8 D_8010804C[];
extern u8 D_80108050[];

/* Points the scene system's scratchpad slots at this stage's tables. */
void func_801001D4(void) {
    *(u8 **)0x1F800058 = D_80107E38;
    *(u8 **)0x1F80005C = D_80107FC4;
    *(u8 **)0x1F800060 = D_80107FE0;
    *(u8 **)0x1F800064 = D_80108034;
    *(u8 **)0x1F800068 = D_8010804C;
    *(u8 **)0x1F80006C = D_80108050;
}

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

extern u8 D_80109134[];
void func_8002F9C4(s32, s32);
void func_80101D04(UpdateActor *);

/* Sets up a new townsperson: settings for its kind, home position and angle,
 * activity range and first routine, then runs one update. */
void func_80101B44(SpawnActor *actor) {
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
    actor->table = D_80109134;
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
    func_80101D04((UpdateActor *)actor);
}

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

extern u8 D_80109180[][16];

s32 func_801043D0(u8 kind);

/* Starts the idle action and picks a random wait from the actor's table row. */
void func_80101F1C(StageNpc *npc) {
    u8 *waits = D_80109180[npc->param0 & 3];

    npc->action = func_801043D0(npc->kind);
    npc->timer = waits[rand() & 0xF];
    npc->step++;
}

s32 func_80104330(u8 kind);

/* When the wait ends, starts the next action and sets how long it lasts. */
void func_80101F8C(StageNpc *npc) {
    if (--npc->timer == 0) {
        if (npc->kind == 0x49) {
            npc->timer = 120;
        } else {
            npc->timer = 1;
        }
        npc->action = func_80104330(npc->kind);
        npc->step++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80102000);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80102068);

void func_80102084(u8 *work) {
    D_801091C0[work[0xa]](work);
}

s32 func_80104420(void *, s32);

/* Resets the route counters and sets the walking speed. */
void func_801020C0(StageNpc *npc) {
    npc->x35C = 0;
    npc->x366 = npc->param0 * 8;
    npc->x35E = npc->x366;
    npc->speedX = func_80104420(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->step++;
}

extern u8 D_801091EC[], D_8010922C[], D_8010924C[];
s32 func_801043E0(u8 kind);

/* Picks a patrolling actor's next move at random: walk, stand, or turn round.
 * The options select one of four tables of choices. */
void func_80102118(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *delays = D_8010922C;
    u8 *choices = D_801091EC + (actor->options & 0x30);
    u8 choice = choices[rand() & 0xF];

    switch (choice) {
    case 0:
        actor->action = func_801043E0(actor->kind);
        actor->speed = func_80104420(actor, 1);
        break;
    case 1:
        delays += 0x10;
        actor->action = func_801043D0(actor->kind);
        break;
    default:
        if (state->lane == state->limit) {
            choice = 0xFF;
        } else {
            actor->action = func_801043E0(actor->kind);
            if (state->returning != 0) {
                actor->targetAngle = state->homeAngle;
            } else {
                actor->targetAngle = (state->homeAngle + 0x800) & 0xFFF;
            }
            delays = D_8010924C;
        }
        break;
    }
    state->timer = delays[rand() & 0xF];
    if (choice != 0xFF) {
        actor->phase += choice + 1;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_8010227C);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80102360);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80102388);

/* Turns towards the target angle, then waits 20 frames in the idle action. */
void func_80102404(StageNpc *npc) {
    s16 turn = func_80031D5C(npc->targetAngle, npc->angle, 0x40);

    if (turn == 0) {
        npc->timer = 20;
        npc->action = func_801043D0(npc->kind);
        npc->step++;
    }
    npc->angle = (npc->angle + turn) & 0xFFF;
}

/* When the wait ends, starts the next action with a 70 frame timer. */
void func_80102480(StageNpc *npc) {
    if (--npc->timer == 0) {
        npc->action = func_80104330(npc->kind);
        npc->timer = 70;
        npc->step++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801024E4);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801025CC);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80102688);

/* When the animation ends, starts the turning action and moves to step 8. */
void func_8010272C(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->step = 8;
        npc->action = func_801043E0(npc->kind);
    }
}

void func_80102770(u8 *work) {
    D_8010925C[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801027AC);

extern u8 D_80109278[], D_80109288[];

/* Picks a patrolling actor's next move at random: walk on, stand, or look behind.
 * D_80109288 holds sixteen delays for each. */
void func_801027E0(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *delays = D_80109288;

    switch (D_80109278[rand() & 0xF]) {
    case 0:
        if (state->lane == 0) {
            actor->phase += 1;
        } else {
            actor->phase += 2;
        }
        if (actor->options & 8) {
            actor->speed = func_80104420(actor, 2);
            actor->action = 2;
        } else {
            actor->speed = func_80104420(actor, 1);
            actor->action = func_801043E0(actor->kind);
        }
        delays = D_80109288;
        break;
    case 1:
        actor->action = func_801043D0(actor->kind);
        delays += 0x10;
        actor->phase += 3;
        break;
    case 2:
        actor->action = func_801043E0(actor->kind);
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
void func_8010294C(NpcActor *actor) {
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
    } else if ((u8)func_80104470((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
        actor->action = func_801043D0(actor->kind);
        state->timer = 60;
        actor->phase = 6;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80102B20);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80102C50);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80102C78);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80102D20);

void func_80102DAC(u8 *work) {
    D_801092B8[work[0xa]](work);
}

/* Sets the walking speed and reads the route limits from the parameters. */
void func_80102DE8(StageNpc *npc) {
    npc->speedX = func_80104420(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->x35C = npc->param0 * 16;
    npc->x35E = npc->param1 * 16;
    npc->step++;
}

extern u8 D_801092D4[], D_801092E4[], D_801092F4[], D_80109304[], D_80109314[];

/* Picks the next thing a wandering actor does (walk on, stand, run home or turn)
 * from random tables, and how long it lasts. */
void func_80102E44(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;
    u8 *choices;
    u8 *runChances;
    u8 *delays;
    u8 choice;
    u16 x;
    u16 z;

    if (actor->kind == 0x2A) {
        choices = D_801092E4;
        runChances = D_80109304;
        delays = D_80109314;
    } else {
        choices = D_801092D4;
        runChances = D_801092F4;
        delays = D_80109314;
    }
    choice = choices[rand() & 0xF];
    switch (choice) {
    case 0:
        if ((actor->options & 8) || runChances[rand() & 0xF]) {
            actor->action = 2;
            actor->speed = func_80104420(actor, 2);
        } else {
            actor->action = func_801043E0(actor->kind);
            actor->speed = func_80104420(actor, 1);
        }
        break;
    case 1:
        actor->action = func_801043D0(actor->kind);
        break;
    case 2:
        x = actor->pos.x - state->home.x + (state->width >> 1);
        z = actor->pos.z - state->home.z + (state->depth >> 1);
        if (x < state->width && z < state->depth) {
            actor->speed = func_80104420(actor, 1);
            actor->action = 2;
        } else {
            choice = 0xFF;
        }
        break;
    default:
        actor->targetAngle = rand() & 0xFFF;
        actor->action = func_801043E0(actor->kind);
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
void func_8010306C(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;

    if ((u8)func_80104470((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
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

INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_8010320C);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80103234);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801032DC);

/* Prepares a half turn, after which step 1 follows. */
void func_80103340(StageNpc *npc) {
    npc->targetAngle = (npc->angle + 0x800) & 0xFFF;
    npc->action = func_801043E0(npc->kind);
    npc->x366 = 1;
    npc->step = 5;
}

void func_80103390(u8 *work) {
    D_80109324[work[0x34b]](work);
}

s32 func_80063BC8(void *, s32, s32, s32);

/* Starts a conversation: remembers the pose to return to and sets the turn rate
 * to an eighth of the angle to the player. */
void func_801033CC(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = func_801043D0(actor->kind);
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801034B8);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_8010358C);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80103630);

u8 func_80103630(NpcActor *actor);

/* Turns back to the angle held before the conversation, then resumes the old
 * action and routine. */
void func_801036B4(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = func_80031D5C(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || func_80103630(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

void func_80103778(u8 *work) {
    D_80109334[work[0x34b]](work);
}

/* Starts a conversation: remembers the pose to return to and sets the turn rate
 * to an eighth of the angle to the player. */
void func_801037B4(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = func_801043D0(actor->kind);
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801038A0);

/* Turns back to the angle held before the conversation, then resumes the old
 * action and routine. */
void func_80103974(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = func_80031D5C(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || func_80103630(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

void func_80103A38(u8 *work) {
    D_80109340[work[0x34b]](work);
}

/* Starts a conversation. If the player is not in front, the actor takes a turning
 * step first and uses its second voice line. */
void func_80103A74(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;
    u8 voice;

    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    if ((u8)func_80104470((struct ACTOR_WORK *)actor, 0xFA, 0xC8)) {
        actor->action = func_801043D0(actor->kind);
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
void func_80103BC8(StageNpc *npc) {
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
void func_80103C18(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->action = func_801043D0(npc->kind);
        npc->action = npc->talk.arrivalAction;
        npc->talk.flags |= 2;
        npc->routine = npc->nextRoutine & 7;
    }
}

void func_80103C7C(u8 *work) {
    D_80109358[work[0x34b]](work);
}

extern s32 D_800A396C;
s32 func_80031198(void *, void *);
void func_80039FAC(ActorFixed *, s32, s32, s32);

/* Starts a conversation with the player held still and the camera aimed at the
 * speaker. */
void func_80103CB8(NpcActor *actor) {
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
    actor->action = func_801043D0(actor->kind);
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    state->step++;
}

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

extern void (*D_80109378[])(UpdateActor *);

/* Save the previous pose, run the handler for this kind of actor and draw its shadow. */
void func_80104518(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_80109378[actor->pad3[0]](actor);
    if (actor->flags & 2) {
        func_8002C8CC(actor, 12, 0x200, 0);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_801045E4);
void func_801045E4(UpdateActor *);
void func_80104DD0(UpdateActor *, s32);
void func_80104DB0(UpdateActor *, s32);
u8 func_80104F9C(FlyingActor *actor, u32 *height);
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

extern NpcActor *D_800B5334;
extern s32 D_800A396C;
extern ActorFixed D_8010E55C;

/* If this is the actor the player is talking to, holds the player still, aims the
 * camera at the actor's head and returns 1. */
s32 func_80104DF8(UpdateActor *update) {
    NpcActor *actor = (NpcActor *)update;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    if (D_800B5334 == actor) {
        actor->targetAngle = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        player->flags &= ~2;
        player->xBD |= 0x40;
        player->x184 = 0;
        D_8010E55C.x = actor->head.x;
        D_8010E55C.y = actor->head.y - 0x20;
        D_8010E55C.z = actor->head.z;
        func_80039FAC(&D_8010E55C, 0x100, func_80031198(&player->pos, &actor->pos) + 0x800, D_800A396C);
        return 1;
    }
    return 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80104F28);

void func_80031824(void *actor);
s32 func_80048DAC(s16 *position);
s32 func_8004B414(FlyingActor *actor);

/* Moves the actor and reports its height through `height`. Returns 1 when the
 * new position is outside the map and the actor was removed. */
u8 func_80104F9C(FlyingActor *actor, u32 *height) {
    func_8002FEA4(actor, actor->speedX, actor->speedY, 0);
    if (func_80048DAC(&actor->x)) {
        func_80031824(actor);
        return 1;
    }
    *height = func_8004B414(actor);
    return 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_8010500C);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80105070);
INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_8010510C);

/* Removes the actor when it falls too far below the ground. Otherwise applies
 * gravity, moves it and updates its animation unless the move removed it. */
void func_801051A0(FlyingActor *actor) {
    u32 height = (s16)func_80048E6C((u8 *)actor) - 2000;

    if (actor->y < height) {
        func_80031824(actor);
    }
    actor->speedY -= 0x10;
    if (!func_80104F9C(actor, &height)) {
        func_80032488(actor);
    }
}

extern void (*D_80109394[])(AnimActor *);

/* Saves the previous pose, runs the current routine, then draws the shadow and
 * steps the animation. The first call only counts itself and does not animate. */
void func_80105218(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_80109394[actor->routine](actor);
    if (actor->flags & 2) {
        func_8002C8CC((UpdateActor *)actor, 0xC, 0x200, 0);
    }
    if (actor->xB != 0) {
        func_80032488((UpdateActor *)actor);
    } else {
        actor->xB++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST12/../../../asm/ST12/ovl0__progbin_r3_st12.bin/nonmatchings/Code801001D4", func_80105308);

void func_80105560(SpinningActor *actor);

/* Spins the actor. When the timer runs out, switches to routine 3. */
void func_80105408(SpinningActor *actor) {
    actor->angle = (actor->angle + actor->turnRate) & 0xFFF;
    if (--actor->timer == 0) {
        actor->routine = 3;
        actor->step = 0;
    }
    func_80105560(actor);
}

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

extern PathPoint D_80109430[];

s32 func_800302E4(PathPoint *from, PathPoint *to);

/* Faces the next path point and stores the length of the segment to it. */
void func_80106D50(PathActor *actor) {
    actor->angle = func_80031198(&actor->pos, &D_80109430[actor->pathIndex]) & 0xFFF;
    actor->step = 1;
    actor->remaining = actor->distance =
        func_800302E4(&D_80109430[actor->pathIndex - 1], &D_80109430[actor->pathIndex]);
}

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

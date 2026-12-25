#include "common.h"
#include "stage_effect_init.h"
#include "stage_actor_update.h"
#include "stage_spawn_actor.h"
#include "stage_npc.h"
#include "stage_npc_actor.h"
#include "stage_talk_update.h"
#include "stage_hazard.h"
#include "stage_path_actor.h"
#include "stage_falling_part.h"
#include "stage_treasure_event.h"
#include "stage_channel_pair.h"
#include "stage_wide_face_anim.h"
#include "stage_face_track.h"
#include "stage_face_anim.h"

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

extern u8 D_80116514[];
extern u8 D_801166A4[];
extern u8 D_801166D4[];
extern u8 D_8011671C[];
extern u8 D_8011679C[];
extern u8 D_801167A0[];
extern u8 D_800B5320;

/* Points the scene system's scratchpad slots at this stage's tables. */
void func_8010055C(void) {
    *(u8 **)0x1F800058 = D_80116514;
    *(u8 **)0x1F80005C = D_801166A4;
    *(u8 **)0x1F800060 = D_801166D4;
    *(u8 **)0x1F800064 = D_8011671C;
    *(u8 **)0x1F800068 = D_8011679C;
    *(u8 **)0x1F80006C = D_801167A0;
    D_800B5320 = 0;
}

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

extern u8 D_80117788[];
void func_8002F9C4(s32, s32);
void func_80101070(UpdateActor *);

/* Sets up a new townsperson: settings for its kind, home position and angle,
 * activity range and first routine, then runs one update. */
void func_80100EB0(SpawnActor *actor) {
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
    actor->table = D_80117788;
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
    func_80101070((UpdateActor *)actor);
}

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

extern u8 D_801177D4[][16];

s32 func_8010373C(u8 kind);
s32 rand(void);

/* Starts the idle action and picks a random wait from the actor's table row. */
void func_80101288(StageNpc *npc) {
    u8 *waits = D_801177D4[npc->param0 & 3];

    npc->action = func_8010373C(npc->kind);
    npc->timer = waits[rand() & 0xF];
    npc->step++;
}

s32 func_8010369C(u8 kind);

/* When the wait ends, starts the next action and sets how long it lasts. */
void func_801012F8(StageNpc *npc) {
    if (--npc->timer == 0) {
        if (npc->kind == 0x49) {
            npc->timer = 120;
        } else {
            npc->timer = 1;
        }
        npc->action = func_8010369C(npc->kind);
        npc->step++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010136C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801013D4);

void func_801013F0(u8 *work) {
    D_80117814[work[0xa]](work);
}

s32 func_8010378C(void *, s32);

/* Resets the route counters and sets the walking speed. */
void func_8010142C(StageNpc *npc) {
    npc->x35C = 0;
    npc->x366 = npc->param0 * 8;
    npc->x35E = npc->x366;
    npc->speedX = func_8010378C(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->step++;
}

extern u8 D_80117840[], D_80117880[], D_801178A0[];
s32 func_8010374C(u8 kind);

/* Picks a patrolling actor's next move at random: walk, stand, or turn round.
 * The options select one of four tables of choices. */
void func_80101484(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *delays = D_80117880;
    u8 *choices = D_80117840 + (actor->options & 0x30);
    u8 choice = choices[rand() & 0xF];

    switch (choice) {
    case 0:
        actor->action = func_8010374C(actor->kind);
        actor->speed = func_8010378C(actor, 1);
        break;
    case 1:
        delays += 0x10;
        actor->action = func_8010373C(actor->kind);
        break;
    default:
        if (state->lane == state->limit) {
            choice = 0xFF;
        } else {
            actor->action = func_8010374C(actor->kind);
            if (state->returning != 0) {
                actor->targetAngle = state->homeAngle;
            } else {
                actor->targetAngle = (state->homeAngle + 0x800) & 0xFFF;
            }
            delays = D_801178A0;
        }
        break;
    }
    state->timer = delays[rand() & 0xF];
    if (choice != 0xFF) {
        actor->phase += choice + 1;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801015E8);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801016CC);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801016F4);

s16 func_80031D5C(s16 target, s16 current, s16 step);

/* Turns towards the target angle, then waits 20 frames in the idle action. */
void func_80101770(StageNpc *npc) {
    s16 turn = func_80031D5C(npc->targetAngle, npc->angle, 0x40);

    if (turn == 0) {
        npc->timer = 20;
        npc->action = func_8010373C(npc->kind);
        npc->step++;
    }
    npc->angle = (npc->angle + turn) & 0xFFF;
}

/* When the wait ends, starts the next action with a 70 frame timer. */
void func_801017EC(StageNpc *npc) {
    if (--npc->timer == 0) {
        npc->action = func_8010369C(npc->kind);
        npc->timer = 70;
        npc->step++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80101850);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80101938);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801019F4);

/* When the animation ends, starts the turning action and moves to step 8. */
void func_80101A98(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->step = 8;
        npc->action = func_8010374C(npc->kind);
    }
}

void func_80101ADC(u8 *work) {
    D_801178B0[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80101B18);

extern u8 D_801178CC[], D_801178DC[];

/* Picks a patrolling actor's next move at random: walk on, stand, or look behind.
 * D_801178DC holds sixteen delays for each. */
void func_80101B4C(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *delays = D_801178DC;

    switch (D_801178CC[rand() & 0xF]) {
    case 0:
        if (state->lane == 0) {
            actor->phase += 1;
        } else {
            actor->phase += 2;
        }
        if (actor->options & 8) {
            actor->speed = func_8010378C(actor, 2);
            actor->action = 2;
        } else {
            actor->speed = func_8010378C(actor, 1);
            actor->action = func_8010374C(actor->kind);
        }
        delays = D_801178DC;
        break;
    case 1:
        actor->action = func_8010373C(actor->kind);
        delays += 0x10;
        actor->phase += 3;
        break;
    case 2:
        actor->action = func_8010374C(actor->kind);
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
void func_80101CB8(NpcActor *actor) {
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
    } else if ((u8)func_801037DC((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
        actor->action = func_8010373C(actor->kind);
        state->timer = 60;
        actor->phase = 6;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80101E8C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80101FBC);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80101FE4);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010208C);

void func_80102118(u8 *work) {
    D_8011790C[work[0xa]](work);
}

/* Sets the walking speed and reads the route limits from the parameters. */
void func_80102154(StageNpc *npc) {
    npc->speedX = func_8010378C(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->x35C = npc->param0 * 16;
    npc->x35E = npc->param1 * 16;
    npc->step++;
}

extern u8 D_80117928[], D_80117938[], D_80117948[], D_80117958[], D_80117968[];

/* Picks the next thing a wandering actor does (walk on, stand, run home or turn)
 * from random tables, and how long it lasts. */
void func_801021B0(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;
    u8 *choices;
    u8 *runChances;
    u8 *delays;
    u8 choice;
    u16 x;
    u16 z;

    if (actor->kind == 0x2A) {
        choices = D_80117938;
        runChances = D_80117958;
        delays = D_80117968;
    } else {
        choices = D_80117928;
        runChances = D_80117948;
        delays = D_80117968;
    }
    choice = choices[rand() & 0xF];
    switch (choice) {
    case 0:
        if ((actor->options & 8) || runChances[rand() & 0xF]) {
            actor->action = 2;
            actor->speed = func_8010378C(actor, 2);
        } else {
            actor->action = func_8010374C(actor->kind);
            actor->speed = func_8010378C(actor, 1);
        }
        break;
    case 1:
        actor->action = func_8010373C(actor->kind);
        break;
    case 2:
        x = actor->pos.x - state->home.x + (state->width >> 1);
        z = actor->pos.z - state->home.z + (state->depth >> 1);
        if (x < state->width && z < state->depth) {
            actor->speed = func_8010378C(actor, 1);
            actor->action = 2;
        } else {
            choice = 0xFF;
        }
        break;
    default:
        actor->targetAngle = rand() & 0xFFF;
        actor->action = func_8010374C(actor->kind);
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
void func_801023D8(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;

    if ((u8)func_801037DC((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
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

INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80102578);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801025A0);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80102648);

/* Prepares a half turn, after which step 1 follows. */
void func_801026AC(StageNpc *npc) {
    npc->targetAngle = (npc->angle + 0x800) & 0xFFF;
    npc->action = func_8010374C(npc->kind);
    npc->x366 = 1;
    npc->step = 5;
}

void func_801026FC(u8 *work) {
    D_80117978[work[0x34b]](work);
}

s32 func_80063BC8(void *, s32, s32, s32);

/* Starts a conversation: remembers the pose to return to and sets the turn rate
 * to an eighth of the angle to the player. */
void func_80102738(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = func_8010373C(actor->kind);
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80102824);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_801028F8);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010299C);

u8 func_8010299C(NpcActor *actor);

/* Turns back to the angle held before the conversation, then resumes the old
 * action and routine. */
void func_80102A20(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = func_80031D5C(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || func_8010299C(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

void func_80102AE4(u8 *work) {
    D_80117988[work[0x34b]](work);
}

/* Starts a conversation: remembers the pose to return to and sets the turn rate
 * to an eighth of the angle to the player. */
void func_80102B20(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = func_8010373C(actor->kind);
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80102C0C);

/* Turns back to the angle held before the conversation, then resumes the old
 * action and routine. */
void func_80102CE0(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = func_80031D5C(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || func_8010299C(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

void func_80102DA4(u8 *work) {
    D_80117994[work[0x34b]](work);
}

/* Starts a conversation. If the player is not in front, the actor takes a turning
 * step first and uses its second voice line. */
void func_80102DE0(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;
    u8 voice;

    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    if ((u8)func_801037DC((struct ACTOR_WORK *)actor, 0xFA, 0xC8)) {
        actor->action = func_8010373C(actor->kind);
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
void func_80102F34(StageNpc *npc) {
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
void func_80102F84(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->action = func_8010373C(npc->kind);
        npc->action = npc->talk.arrivalAction;
        npc->talk.flags |= 2;
        npc->routine = npc->nextRoutine & 7;
    }
}

void func_80102FE8(u8 *work) {
    D_801179AC[work[0x34b]](work);
}

extern s32 D_800A396C;
s32 func_80031198(void *, void *);
void func_80039FAC(ActorFixed *, s32, s32, s32);

/* Starts a conversation with the player held still and the camera aimed at the
 * speaker. */
void func_80103024(NpcActor *actor) {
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
    actor->action = func_8010373C(actor->kind);
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    state->step++;
}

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

extern u8 D_80118058[], D_80118064[];
s32 func_80049C24(void *);
void func_800341BC(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);

/* Choose the look, size, strength and lifetime of a hazard from its options. */
void func_80109BB4(Hazard *hazard) {
    hazard->flags |= 0x22;
    hazard->spin = 0;
    if (!(hazard->options & 1)) {
        hazard->u = 0x40;
        hazard->v = 0x80;
        if (!(hazard->options & 0x10)) {
            hazard->color = 0x2C808080;
        } else {
            hazard->color = 0x2C6060C0;
        }
        hazard->texture = 0x3D08000E;
    } else {
        if (!(hazard->options & 8)) {
            hazard->u = D_80118058[0];
            hazard->v = D_80118058[1];
        } else {
            hazard->u = D_80118064[0];
            hazard->v = D_80118064[1];
        }
        hazard->color = 0x2C808080;
        hazard->texture = 0x3D48000E;
    }
    hazard->drawX = hazard->pos.x;
    hazard->drawY = hazard->pos.y;
    hazard->drawZ = hazard->pos.z;
    if (!(hazard->options & 2)) {
        hazard->radius = 0x20;
        if (!(hazard->options & 0x10)) {
            hazard->power = 4;
        } else {
            hazard->power = 0x20;
        }
    } else {
        hazard->radius = 0x10;
        hazard->power = 8;
    }
    if (hazard->options & 0x20) {
        hazard->lifetime = 75;
    } else {
        hazard->lifetime = 240;
    }
    hazard->x10 = 0;
    hazard->x78 = 0;
    hazard->hit = 0;
    func_800341BC(&hazard->pos, hazard->radius, 0, 0xA000, hazard->x1, &hazard->hit,
                  hazard->power | 0x8000000, 0, 0x80);
    if (func_80049C24(hazard)) {
        hazard->routine = 2;
    } else {
        hazard->routine++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_80109D78);

u8 *func_80031618(void);
void func_800318D8(void *work);
void func_8010A04C(u8 *work, u8 *spawned);
void func_8010A08C(u8 *work, u8 *spawned);

/* Spawns one object, set up by the kind in the low bit of 0x0F, then closes. */
void func_80109FE0(u8 *work) {
    u8 *spawned = func_80031618();

    if (spawned != 0) {
        if (work[0xF] & 1) {
            func_8010A04C(work, spawned);
        } else {
            func_8010A08C(work, spawned);
        }
    }
    work[0] = 0;
    func_800318D8(work);
}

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

extern PathPoint D_801181A0[];

s32 func_800302E4(PathPoint *from, PathPoint *to);

/* Faces the next path point and stores the length of the segment to it. */
void func_8010B474(PathActor *actor) {
    actor->angle = func_80031198(&actor->pos, &D_801181A0[actor->pathIndex]) & 0xFFF;
    actor->step = 1;
    actor->remaining = actor->distance =
        func_800302E4(&D_801181A0[actor->pathIndex - 1], &D_801181A0[actor->pathIndex]);
}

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

extern s16 D_801182C0[];
void func_80031A4C(void *);
void func_8007BAC8(s32, void *);
void func_8007BE08(s32, void *);
void RotMatrixY(s32, void *);
void func_8010E198(FallingPart *);

/* Drop a part from above. While it falls it wobbles, and when it lands it
 * hands control back to its owner and goes away. */
void func_8010DF18(FallingPart *part) {
    FallingPart *owner = part->owner;
    s16 landingY;

    switch (part->step) {
    case 0:
        part->fallSpeed = 0x200000;
        part->step = 1;
        part->height.fixed = part->y << 16;
        /* fallthrough */
    case 1:
        if ((owner->xC & 0xFFFF00) == 0x100100) {
            func_8010E198(owner);
        }
        part->step++;
        /* fallthrough */
    case 2:
        landingY = owner->y - 0x50;
        part->height.fixed -= part->fallSpeed;
        part->fallSpeed -= 0x40000;
        part->y = part->height.part.high;
        if (landingY < part->y) {
            owner->x3 = 0;
            owner->routine = 1;
            owner->step = 0;
            owner->height.fixed = 0;
            owner->fallSpeed = 0;
            func_8002F9C4(owner, &owner->x3);
            owner->matrix[0] = 0x1000;
            owner->matrix[1] = 0;
            owner->matrix[2] = 0x1000;
            owner->matrix[3] = 0;
            owner->matrix[4] = 0x1000;
            owner->matrix[5] = 0;
            owner->matrix[6] = 0;
            owner->matrix[7] = 0;
            func_8007BAC8(0, owner->matrix);
            RotMatrixY(owner->count << 6, owner->matrix);
            func_8007BE08(0, owner->matrix);
            func_80031A4C(part);
        } else {
            part->matrix[0] = 0x1000;
            part->matrix[1] = 0;
            part->matrix[2] = 0x1000;
            part->matrix[3] = 0;
            part->matrix[4] = 0x1000;
            part->matrix[5] = 0;
            part->matrix[6] = 0;
            part->matrix[7] = 0;
            func_8007BE08(D_801182C0[owner->count & 7], part->matrix);
            RotMatrixY(((s8 *)part)[0xF] << 6, part->matrix);
            owner->count++;
        }
        break;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010E110);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010E198);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010E260);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010E320);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010E3C4);

s32 func_80042238(void *);
void func_80042314(void *);
void func_8005C150(s32, s32, s32, s32);
void Sce_flag_on(s32);
s32 func_8010E66C(TreasureEvent *);

/* Hold the player, hand over what the object contains (or say that it is
 * empty) and release the player when the message closes. */
void func_8010E404(TreasureEvent *event) {
    EventPlayer *player = (EventPlayer *)&Player_work;
    s32 zenny;

    switch (event->step) {
    case 0:
        if (func_80042238(player)) {
            player->routine = 3;
            player->step = 0;
            player->x448 = 0x30;
            player->xC = 0;
            event->step++;
        }
        break;
    case 1:
        if ((u8)func_8010E66C(event)) {
            if (event->contents == 0) {
                func_80063BC8(&event->pos, 2, 0, event->amount);
            } else if (event->contents != 1) {
                if (event->contents & 0x80) {
                    /* The original scales the amount by ten and straight back. */
                    zenny = (((event->contents & 0x7F) << 8) | (u8)event->amount) * 10;
                    func_8005C150(1, 1, zenny / 10, 0);
                    Sce_flag_on(event->flag + 0x400);
                } else if (event->amount != -1) {
                    func_8005C150(1, 0, (u8)event->amount, 0);
                    Sce_flag_on(event->flag + 0x400);
                } else {
                    func_8005C150(1, 2, 0, 0);
                }
            }
        } else {
            func_8005C150(1, 2, 0, 0);
        }
        event->step++;
        break;
    case 2:
        if (!(*(u32 *)Moji_flag & 0x8000000)) {
            func_80042314(player);
            player->x184 = 0;
            player->flags |= 2;
            event->routine = 1;
            event->step = 0;
        }
        break;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010E5F0);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010E66C);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010E6D8);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010E764);
INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010E798);

void func_8010E7B8(u8 *work) {
    D_801182EC[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010E7F4);

void func_80031988(void *work);
void func_8010E7F4(u8 *work);

/* Kind 1 has its own update. Other kinds update until step 2 closes them. */
void func_8010E93C(u8 *work) {
    if (work[0x3] == 1) {
        func_8010E7B8(work);
    } else if (work[0x8] != 2) {
        func_8010E7F4(work);
    } else {
        func_80031988(work);
    }
}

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

void func_8010F628(StageEffect *effect) {
    initStageEffect(effect);
}

/* Fades and grows the effect until its counter runs out, then closes it. */
void func_8010F8B8(StageEffect *effect) {
    if (--effect->xA.bytes.high == 0) {
        func_80031988(effect);
    } else {
        effect->color += 0xFFDFDFE0;
        effect->x24 += 8;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST19/../../../asm/ST19/ovl0__progbin_r3_st19.bin/nonmatchings/Code8010055C", func_8010F91C);

/* Shrinks and fades the effect, and closes it once its size reaches zero. */
void func_8010FA00(StageEffect *effect) {
    s16 size = effect->x24;

    if (size <= 0) {
        func_80031988(effect);
    } else {
        effect->x24 = size - 8;
        effect->color -= effect->x26;
    }
}

/* Fades and resizes the effect until its counter runs out, then closes it. */
void func_8010FA54(StageEffect *effect) {
    if (effect->x9 == 0) {
        func_80031988(effect);
    } else {
        effect->color += 0xFFF5F5F6;
        effect->x24 += effect->variant;
        effect->x9--;
    }
}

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

extern s16 D_800C3564;
extern s16 D_800C3562;
extern s16 D_800C3560;
extern s16 D_800C356A;
extern s8 D_800C356C;
extern u8 D_800C356D;
extern u8 D_800C356E;
extern u8 D_800C356F;
extern u8 D_800C3570;
extern u8 D_800C3571;

/* Requests sound sequence `index` of bank 7 and resets the playback state. */
void func_80111FE4(u8 index) {
    D_800C356C = -1;
    D_800C356E = 7;
    D_800C356F = index;
    D_800C3564 = 0;
    D_800C3562 = 0;
    D_800C3560 = 0;
    D_800C356A = 0;
    D_800C356D = 0;
    D_800C3571 = 0xFF;
    D_800C3570 = 0xFF;
}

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

extern s32 D_80119AE0[];
extern s32 D_80119B60[];

/* Resets both channels and selects their scripts by index. */
void func_801139E4(s32 unused, ChannelPair *channels, s32 index) {
    channels->first.timer = 0;
    channels->first.step = 0;
    channels->second.timer = 0;
    channels->second.step = 0;
    channels->second.current = -1;
    channels->first.current = -1;
    channels->firstScript = D_80119AE0[index];
    channels->secondScript = D_80119B60[index];
}

s32 func_8002D404(s32, s32, s32, s32);
void func_8002D320(void *, s32, s32);

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_80113A2C(u8 *actor, WideFaceAnim *face) {
    s16 next;

    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x3FFF) {
        if (next == 0x7FFF) {
            face->track[0].index = 0;
        } else {
            face->track[0].index++;
        }
    }
    face->track[0].frame = face->frames[0][face->track[0].index];
    if (face->track[0].frame != face->track[0].prevFrame) {
        func_8002D320(*(void **)(actor + 0x88), 0x10000F,
                      func_8002D404(face->track[0].frame, 0x33, 0x37, 5));
    }
    face->track[0].prevFrame = face->track[0].frame;

    next = face->frames[1][face->track[1].index + 1];
    if (next != 0x3FFF) {
        if (next == 0x7FFF) {
            face->track[1].index = 0;
        } else {
            face->track[1].index++;
        }
    }
    face->track[1].frame = face->frames[1][face->track[1].index];
    if (face->track[1].frame != face->track[1].prevFrame) {
        func_8002D320(*(void **)(actor + 0x88), 0x120011,
                      func_8002D404(face->track[1].frame, 0x33, 0x37, 5));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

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

extern s32 D_80119CCC[];

void func_80114668(s32 unused, s8 *entry, s32 index) {
    entry[0xE] = 0;
    entry[0xC] = 0;
    entry[0xD] = -1;
    *(s32 *)(entry + 4) = D_80119CCC[index];
}

extern s32 D_80119D00[];

void func_80114690(s32 unused, s8 *entry, s32 index) {
    entry[0x11] = 0;
    entry[0xF] = 0;
    entry[0x10] = -1;
    *(s32 *)(entry + 8) = D_80119D00[index];
}

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_801146B8(u8 *actor, FaceAnim *face) {
    s8 next;

    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[0].index = 0;
        } else {
            face->track[0].index++;
        }
    }
    face->track[0].frame = face->frames[0][face->track[0].index];
    if (face->track[0].frame != face->track[0].prevFrame) {
        func_8002D320(*(void **)(actor + 0x88), 0x10000F,
                      func_8002D404(face->track[0].frame, 0x33, 0x37, 5));
    }
    face->track[0].prevFrame = face->track[0].frame;

    next = face->frames[1][face->track[1].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[1].index = 0;
        } else {
            face->track[1].index++;
        }
    }
    face->track[1].frame = face->frames[1][face->track[1].index];
    if (face->track[1].frame != face->track[1].prevFrame) {
        func_8002D320(*(void **)(actor + 0x88), 0x120011,
                      func_8002D404(face->track[1].frame, 0x33, 0x37, 5));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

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

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_80115008(u8 *actor, WideFaceAnim *face) {
    s16 next;

    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x3FFF) {
        if (next == 0x7FFF) {
            face->track[0].index = 0;
        } else {
            face->track[0].index++;
        }
    }
    face->track[0].frame = face->frames[0][face->track[0].index];
    if (face->track[0].frame != face->track[0].prevFrame) {
        func_8002D320(*(void **)(actor + 0x88), 0x110010,
                      func_8002D404(face->track[0].frame, 0x2A, 0x40, 6));
    }
    face->track[0].prevFrame = face->track[0].frame;

    next = face->frames[1][face->track[1].index + 1];
    if (next != 0x3FFF) {
        if (next == 0x7FFF) {
            face->track[1].index = 0;
        } else {
            face->track[1].index++;
        }
    }
    face->track[1].frame = face->frames[1][face->track[1].index];
    if (face->track[1].frame != face->track[1].prevFrame) {
        func_8002D320(*(void **)(actor + 0x88), 0x130012,
                      func_8002D404(face->track[1].frame, 0x2A, 0x40, 6));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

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

extern s32 D_8011A308[];

void func_80116038(s32 unused, s8 *entry, s32 index) {
    entry[0x11] = 0;
    entry[0xF] = 0;
    entry[0x10] = -1;
    *(s32 *)(entry + 8) = D_8011A308[index];
}

extern s32 D_8011A378[];

void func_80116060(s32 unused, s8 *entry, s32 index) {
    entry[0xE] = 0;
    entry[0xC] = 0;
    entry[0xD] = -1;
    *(s32 *)(entry + 4) = D_8011A378[index];
}

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_80116088(u8 *actor, FaceAnim *face) {
    s8 next;

    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[0].index = 0;
        } else {
            face->track[0].index++;
        }
    }
    face->track[0].frame = face->frames[0][face->track[0].index];
    if (face->track[0].frame != face->track[0].prevFrame) {
        func_8002D320(*(void **)(actor + 0x88), 0x110010,
                      func_8002D404(face->track[0].frame, 0x2A, 0x40, 6));
    }
    face->track[0].prevFrame = face->track[0].frame;

    next = face->frames[1][face->track[1].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[1].index = 0;
        } else {
            face->track[1].index++;
        }
    }
    face->track[1].frame = face->frames[1][face->track[1].index];
    if (face->track[1].frame != face->track[1].prevFrame) {
        func_8002D320(*(void **)(actor + 0x88), 0x130012,
                      func_8002D404(face->track[1].frame, 0x2A, 0x40, 6));
    }
    face->track[1].prevFrame = face->track[1].frame;
}


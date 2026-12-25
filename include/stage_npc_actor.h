#ifndef STAGE_NPC_ACTOR_H
#define STAGE_NPC_ACTOR_H

#include "stage_actor_update.h"

/* Townsperson actor. The block at 0x348 is private to the running routine, so
 * each routine reads it through its own view. */
typedef struct {
    u16 flags;
    u8 savedAction;
    u8 step;
    s16 savedAngle;
    s16 turnRate;
} NpcTalkState;

/* Walks back and forth along a line of `limit` steps. */
typedef struct {
    u8 talk[8];
    s16 timer;
    s16 homeAngle;
    ActorVector home;
    s16 returning;
    s16 lane;
    s16 stepsLeft;
    s16 reversed;
    s16 laneAngle;
    s16 limit;
} NpcPatrolState;

/* Wanders inside a width by depth area around its home position. */
typedef struct {
    u8 talk[8];
    s16 timer;
    s16 homeAngle;
    ActorVector home;
    s16 width;
    s16 depth;
    s16 savedPhase;
    s16 savedAction;
    s16 pad1C;
    s16 nextPhase;
} NpcWanderState;

typedef struct {
    u8 flags, x1, kind, x3;
    u8 pad4[0x8 - 0x4];
    u8 routine, step, phase, xB;
    u8 voice, options;
    u8 padE[0x14 - 0xE];
    ActorVector pos;
    ActorFixed fixed;
    u8 pad2C[0x44 - 0x2C];
    s16 speed;
    u8 pad46[0x54 - 0x46];
    ActorVector rot;
    u8 pad5C[0x64 - 0x5C];
    s16 targetAngle;
    u8 pad66[0xAC - 0x66];
    u8 action;
    u8 padAD[0x180 - 0xAD];
    ActorVector head;
    u8 pad188[0x348 - 0x188];
    union {
        NpcTalkState talk;
        NpcPatrolState patrol;
        NpcWanderState wander;
    } state;
} NpcActor;

typedef struct {
    u8 flags;
    u8 pad1[0x9 - 0x1];
    u8 routine, step;
    u8 padB[0x14 - 0xB];
    ActorVector pos;
    u8 pad1C[0xBD - 0x1C];
    u8 xBD;
    u8 padBE[0x184 - 0xBE];
    s32 x184;
} NpcPlayer;

/* Evaluates its argument twice, so a call in it runs twice. */
#define NPC_ABS(x) ((x) < 0 ? -(x) : (x))

#endif

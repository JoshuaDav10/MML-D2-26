#ifndef STAGE_ACTOR_UPDATE_H
#define STAGE_ACTOR_UPDATE_H

#include "types.h"

/* Partial actor layout shared by stage updates. The vector copies require
 * halfword alignment, while the fixed-point block is copied as four words. */
typedef struct {
    s16 x, y, z, pad;
} ActorVector;

typedef struct {
    s32 x, y, z, pad;
} ActorFixed;

typedef struct {
    u16 flags;
    u8 pad2[0x20 - 2];
    u16 range;
} UpdateState;

typedef struct {
    u8 flags, x1, kind;
    u8 pad3[0x8 - 0x3];
    u8 routine, step;
    u8 padA[0xD - 0xA];
    u8 options;
    u8 padE[0x14 - 0xE];
    ActorVector pos;
    ActorFixed fixed;
    ActorVector prevPos;
    ActorFixed prevFixed;
    /* Speeds used by the engine's move routine. A negative rise goes up. */
    s16 forward, rise;
    u8 pad48[0x54 - 0x48];
    /* rot.y is the 12-bit facing angle. */
    ActorVector rot, prevRot;
    s16 turnRate, targetAngle;
    u8 pad68[0x74 - 0x68];
    u8 airborne;
    u8 pad75[0xA4 - 0x75];
    /* Current animation command, see SEQ_CUR in src/rock_neo/Code800322A8.c. */
    u8 seq0;
    s8 seqTick;
    u8 seq2;
    s8 seqCode;
    u8 padA8[0xAC - 0xA8];
    u8 action, prevAction;
    u8 padAE[0x15E - 0xAE];
    u16 color;
    u8 pad160[0x348 - 0x160];
    UpdateState state;
} UpdateActor;

typedef struct {
    s32 a, b, c;
} ActorParams;

struct ACTOR_WORK;
s32 Obj_ground_height_get(u8 *);
void Obj_anim_set(void *, s32, s32);
void Obj_anim_step(UpdateActor *);
void Shadow_queue_obj(UpdateActor *, s32, s32, s32);
void Obj_solid_add(UpdateActor *, s32, s32, s32);

static inline void saveActorPose(UpdateActor *actor) {
    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->color = 0x4210;
}

static inline void finishActorUpdate(UpdateActor *actor, UpdateState *state, ActorParams *params) {
    s32 y;

    if (!(actor->options & 0x20)) {
        y = Obj_ground_height_get((u8 *)actor);
        actor->pos.y = y;
        actor->fixed.y = (u32)y << 16;
    }
    if (actor->prevAction != actor->action) {
        Obj_anim_set(actor, actor->action, 0);
    } else {
        Obj_anim_step(actor);
    }
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, params->a, params->b, params->c);
    }
    /* Passing a conditional expression here changes the branch layout. */
    if (state->flags & 2) {
        Obj_solid_add(actor, 1, -1, 0);
    } else {
        Obj_solid_add(actor, 3, -1, 0);
    }
}

#endif

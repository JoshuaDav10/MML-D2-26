#ifndef STAGE_ST03_WALKER_H
#define STAGE_ST03_WALKER_H

#include "stage_actor_update.h"
typedef struct {
    u16 flags;
    u16 pad2;
    s16 timer;
    u8 pad6[0x34 - 6];
    u32 range;
} St03WalkState;
typedef struct {
    u8 pad0[9];
    u8 step;
    u8 phase;
    u8 padB;
    s8 xC;
    u8 padD[0x14 - 0xD];
    ActorVector pos;
    ActorFixed fixed;
    ActorVector prevPos;
    ActorFixed prevFixed;
    s16 forward;
    u8 pad46[0x54 - 0x46];
    ActorVector rot;
    u8 pad5C[0x66 - 0x5C];
    u16 turn;
    u8 pad68[0x80 - 0x68];
    u32 x80;
    u8 pad84[0xAC - 0x84];
    u8 action, prevAction;
    u8 padAE[0x348 - 0xAE];
    St03WalkState state;
    u32 x37C_pad;
} St03Walker;

void Obj_move_by_heading(void *, s32, s32, s32);
s32 Obj_map_collide(void *);
s32 Obj_ground_height_get(u8 *);

/* Snaps to the floor, undoing the move on a drop and turning back on a wall. */
static inline void st03WalkGround(St03Walker *actor) {
    s32 hit;
    s32 y;

    hit = Obj_map_collide(actor);
    y = Obj_ground_height_get((u8 *)actor);
    actor->pos.y = y;
    actor->fixed.y = y << 16;
    if (actor->pos.y - actor->prevPos.y > 0x10) {
        actor->step = 0xC;
        *(u16 *)&actor->phase = 0;
        actor->pos = actor->prevPos;
        actor->fixed = actor->prevFixed;
    } else if (hit & 0xF00) {
        actor->rot.y = (actor->rot.y + 0x800) & 0xFFF;
    }
}

#endif

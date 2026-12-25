#ifndef STAGE_ANIM_ACTOR_H
#define STAGE_ANIM_ACTOR_H

#include "types.h"

/* Start of an actor whose update saves its last pose and then runs a routine. */
typedef struct {
    s16 x, y, z, pad;
} AnimVector;

typedef struct {
    s32 x, y, z, pad;
} AnimFixed;

typedef struct {
    u8 flags, x1, kind, type;
    u8 pad4[0x8 - 0x4];
    u8 routine, step, phase, xB;
    u8 padC[0x14 - 0xC];
    AnimVector pos;
    AnimFixed fixed;
    AnimVector prevPos;
    AnimFixed prevFixed;
    u8 pad44[0x54 - 0x44];
    AnimVector rot, prevRot;
} AnimActor;

#endif

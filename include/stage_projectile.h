#ifndef STAGE_PROJECTILE_H
#define STAGE_PROJECTILE_H

#include "stage_actor_update.h"

/* Partial layout of a flying shot. */
typedef struct {
    u8 flags, x1;
    u8 pad2[0x8 - 0x2];
    u8 routine, step;
    u8 frame, lifetime;
    u8 padC;
    s8 power, trailTimer;
    u8 padF[0x14 - 0xF];
    ActorVector pos;
    ActorFixed fixed;
    ActorVector prevPos;
    ActorFixed prevFixed;
    s16 speedX, speedY, speedZ;
    u8 pad4A[0x90 - 0x4A];
    u16 trailX, trailY, trailZ;
    u8 u, v;
    u16 radius, spin;
    s32 hit;
} Projectile;

/* Partial layout of the puff left behind a shot. */
typedef struct {
    u8 flags, x1, type, kind;
    u8 pad4[0xC - 0x4];
    u8 variant;
    u8 padD[0x1C - 0xD];
    u16 x, y, z;
} TrailEffect;

#endif

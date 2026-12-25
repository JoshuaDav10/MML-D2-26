#ifndef STAGE_FLYING_ACTOR_H
#define STAGE_FLYING_ACTOR_H

#include "types.h"

/* Partial actor that moves under its own speed until it hits something. */
typedef struct {
    u8 pad0[0x14];
    s16 x, y, z, pad1A;
    u8 pad1C[0x44 - 0x1C];
    s16 speedX, speedY;
} FlyingActor;

#endif

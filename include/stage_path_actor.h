#ifndef STAGE_PATH_ACTOR_H
#define STAGE_PATH_ACTOR_H

#include "types.h"

typedef struct {
    s16 x, y, z, pad;
} PathPoint;

/* Partial actor that walks between the points of a path. */
typedef struct {
    u8 pad0[0x9];
    u8 step;
    u8 padA[0x14 - 0xA];
    PathPoint pos;
    u8 pad1C[0x56 - 0x1C];
    s16 angle;
    u8 pad58[0xDC - 0x58];
    s32 distance;
    s32 remaining;
    u8 padE4[0xEC - 0xE4];
    u8 pathIndex;
} PathActor;

#endif

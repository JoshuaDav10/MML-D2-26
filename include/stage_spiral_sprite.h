#ifndef STAGE_SPIRAL_SPRITE_H
#define STAGE_SPIRAL_SPRITE_H

#include "types.h"
typedef struct {
    s16 start;
    s16 radius;
    s16 angle;
    s16 height;
} StageSpiralSprite;
typedef struct { s16 x, y, z, pad; } StageSpiralPoint;
typedef struct {
    u8 pad00[0x14];
    u16 x, y, z;
    u8 pad1A[268 - 0x1A];
} StageSpiralPart;
typedef struct {
    u8 pad00[0x60];
    StageSpiralPart *parts;
    u8 pad64[0x72 - 0x64];
    s8 age[24];
} StageSpiralOwner;

#endif

#ifndef STAGE_SINK_EFFECT_H
#define STAGE_SINK_EFFECT_H

#include "types.h"
typedef struct {
    u8 pad0, u0, pad2, v0, pad4, u1, pad6, v1, pad8[4];
} SinkPrim;

typedef struct {
    u8 pad0[8];
    u8 mode;
    u8 pad9[2];
    u8 count;
    s8 dir;
    u8 padD[0x18 - 0xD];
    s32 matrix[8];
    u8 pad38[0x44 - 0x38];
    SinkPrim *prims;
} SinkEffect;

#endif

#ifndef STAGE_SPAWN_117A74_H
#define STAGE_SPAWN_117A74_H

#include "types.h"
typedef struct {
    u8 flags, pad1, kind, variant, state, pad5[7];
    u8 xC, xD, xE, xF;
    u8 pad10[4];
    s16 x, y, z, pad1A;
    s32 fx, fy, fz;
    u8 pad28[0x2E];
    s16 angle;
} Spawn117A74;

#endif

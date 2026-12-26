#ifndef STAGE_CHASER_80111264_H
#define STAGE_CHASER_80111264_H

#include "types.h"
typedef struct { s16 x, y, z, pad; } Vec_80111264;
typedef struct {
    u8 pad00[4];
    u16 flags;
    u16 random;
    s16 count;
    u8 pad0A[0x38 - 0xA];
    u32 distance;
} Body_80111264;

#endif

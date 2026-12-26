#ifndef STAGE_POS_80102F5C_H
#define STAGE_POS_80102F5C_H

#include "types.h"
typedef struct {
    u8 pad0[0x14];
    s16 x, y, z;
    u8 pad1A[2];
    s32 fx, fy, fz;
    u8 pad28[0x2E];
    s16 angle;
} Mover80102F5C;

#endif

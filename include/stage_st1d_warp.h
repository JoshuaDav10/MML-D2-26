#ifndef STAGE_ST1D_WARP_H
#define STAGE_ST1D_WARP_H

#include "types.h"
typedef struct { u16 x, y, z, angle; u8 mode, pad; } WarpTarget;
typedef struct {
    u16 x, y, z, pad06[2], angle;
    s8 state; u8 x0D, map, mode, x10, x11;
} WarpRequest;

#endif

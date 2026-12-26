#ifndef STAGE_W5_MOVER_801112C0_H
#define STAGE_W5_MOVER_801112C0_H

#include "types.h"
typedef struct {
    u8 pad0[8]; u8 state; u8 pad9; u8 frame; u8 life; u8 padC[8];
    s16 x, y, z, pad1A; s32 fx, fy, fz; u8 pad28[0x1C];
    s16 vx, vy, vz, pad4A, ax, ay, az; u8 pad52[0x5A]; s16 ox, oy, oz;
} Mover_801112C0;

#endif

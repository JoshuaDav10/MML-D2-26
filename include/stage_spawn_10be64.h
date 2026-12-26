#ifndef STAGE_SPAWN_10BE64_H
#define STAGE_SPAWN_10BE64_H

#include "types.h"
typedef struct {
    u8 flags;
    u8 pad1[7];
    u8 routine;
    u8 pad9;
    u8 padA[3];
    u8 done;
    s8 kind;
    u8 padF;
    s32 speed;
    s16 x, y, z, pad1A;
    s32 fx, fy, fz, pad28;
    s16 homeX, homeY, homeZ, pad32;
    s32 homeFx, homeFy;
    u8 pad3C[8];
    s16 x44, x46, x48, pad4A;
    s16 x4C, x4E, x50, pad52;
    s16 rx, ry, rz, pad5A;
    s16 homeRx, homeRy, homeRz, pad62;
    s16 radius;
    u8 pad66[0x12];
    s32 x78;
} Spawned10BE64;

#endif

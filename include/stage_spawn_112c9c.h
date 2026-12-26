#ifndef STAGE_SPAWN_112C9C_H
#define STAGE_SPAWN_112C9C_H

#include "types.h"
typedef struct {
    u8 flags;
    u8 pad1[7];
    u8 routine;
    u8 pad9[4];
    s8 done, kind;
    u8 padF;
    void *table;
    s16 x, y, z, pad1A;
    s32 fx, fy, fz, pad28;
    s16 homeX, homeY, homeZ, pad32;
    s32 homeFx, homeFy, homeFz, pad40;
    s16 speed, sink, x48, pad4A;
    s16 x4C, x4E, x50, pad52;
    u16 rx, ry, rz, pad5A;
    u16 homeRx, homeRy, homeRz, pad62;
    s16 radius;
    u8 pad66[0x78 - 0x66];
    s32 x78;
    u8 pad7C[0x158 - 0x7C];
    s32 scaleXY, scaleZ_pad;
} Spawned112C9C;

#endif

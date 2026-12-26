#ifndef STAGE_ST1D_ORBIT_H
#define STAGE_ST1D_ORBIT_H

#include "types.h"
typedef struct { u16 x, z, dx, dz, pad; } OrbitPoint;
typedef struct {
    u8 pad00[0x14];
    s16 x, y, z, pad1A;
    s32 fixedX, fixedY, fixedZ;
    u8 pad28[0x56 - 0x28];
    u16 angle; u8 pad58[0x420 - 0x58];
    s16 centerX; u8 pad422[2];
    s16 centerZ; u16 turn;
    s16 orbit, radius;
    u8 pad42C[0x438 - 0x42C];
    u8 point;
} OrbitActor;

#endif

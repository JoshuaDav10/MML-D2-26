#ifndef STAGE_SPAWN_POINT_H
#define STAGE_SPAWN_POINT_H

#include "types.h"
typedef struct {
    u8 pad0[8];
    s16 x, y, z;
    u8 padE[4];
    u16 angle;
} SpawnPoint;
typedef struct {
    s16 vx, vy, vz, pad;
} ShortVec4;
typedef struct {
    s32 vx, vy, vz, pad;
} LongVec4;

#endif

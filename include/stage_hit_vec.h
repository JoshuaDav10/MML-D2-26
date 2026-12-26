#ifndef STAGE_HIT_VEC_H
#define STAGE_HIT_VEC_H

#include "types.h"
typedef struct {
    s16 vx, vy, vz, pad;
} HitShortVec;
typedef struct {
    s32 vx, vy, vz, pad;
} HitLongVec;
typedef struct {
    s16 m[3][3];
    s32 t[3];
} HitMatrix;

#endif

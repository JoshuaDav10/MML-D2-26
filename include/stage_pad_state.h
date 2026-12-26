#ifndef STAGE_PAD_STATE_H
#define STAGE_PAD_STATE_H

#include "types.h"
typedef struct {
    s16 vx, vy, vz, pad;
} PadShortVec;
typedef struct {
    s32 vx, vy, vz, pad;
} PadLongVec;

#endif

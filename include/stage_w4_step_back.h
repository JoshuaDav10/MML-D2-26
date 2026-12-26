#ifndef STAGE_W4_STEP_BACK_H
#define STAGE_W4_STEP_BACK_H

#include "types.h"
typedef struct { s16 x, y, z, pad; } StepBackSVec;
typedef struct { s32 x, y, z, pad; } StepBackVec;
typedef struct {
    u8 pad0[9];
    u8 sub;
    u8 step;
    u8 padB;
    u8 padC[8];
    StepBackSVec pos;
    StepBackVec fpos;
    StepBackSVec prevPos;
    StepBackVec prevFpos;
} StepBackActor;

#endif

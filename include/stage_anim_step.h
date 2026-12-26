#ifndef STAGE_ANIM_STEP_H
#define STAGE_ANIM_STEP_H

#include "types.h"
typedef struct {
    u8 frame;
    u8 time;
    u8 x2;
    s8 next;
    s32 data;
} StageAnimStep;
typedef struct {
    u8 pad0[0x94];
    StageAnimStep *steps;
    StageAnimStep *step;
    u8 pad9C[8];
    s32 current;
} StageAnimActor;

#endif

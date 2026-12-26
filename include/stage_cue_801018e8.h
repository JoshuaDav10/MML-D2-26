#ifndef STAGE_CUE_801018E8_H
#define STAGE_CUE_801018E8_H

#include "types.h"
typedef struct { u8 pad0[9]; u8 state; u8 step; } Model_801018E8;
typedef struct {
    u8 pad0[0x10];
    s32 timer;
    u8 pad14[0x1C];
    Model_801018E8 *second;
    Model_801018E8 *first;
} Scene_801018E8;

#endif

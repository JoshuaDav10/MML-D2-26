#ifndef STAGE_CUE_80100998_H
#define STAGE_CUE_80100998_H

#include "types.h"
typedef struct {
    u8 flags;
    u8 pad1[8];
    u8 state;
    u8 step;
    u8 padB[0x11];
    s32 y;
    u8 pad20[0x36];
    s16 angle;
} Model_80100998;
typedef struct {
    u8 pad0[0x10];
    s32 timer;
    u8 pad14[0x30];
    Model_80100998 *first;
    u8 pad48[8];
    Model_80100998 *second;
} Scene_80100998;

#endif

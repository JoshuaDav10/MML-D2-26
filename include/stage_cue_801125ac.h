#ifndef STAGE_CUE_801125AC_H
#define STAGE_CUE_801125AC_H

#include "types.h"
typedef struct {
    u8 pad0[9];
    u8 state;
    u8 step;
    u8 padB[0x101];
    u8 left;
    u8 pad10D[0xB];
    u8 right;
} Model_801125AC;
typedef struct {
    u8 pad0[0x10];
    s32 timer;
    u8 pad14[0x14];
    Model_801125AC *model;
} Scene_801125AC;

#endif

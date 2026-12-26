#ifndef STAGE_TASK_SLOT_H
#define STAGE_TASK_SLOT_H

#include "types.h"
typedef struct {
    u16 state;
    u16 timer;
    u8 pad4[4];
    u32 thread;
    u8 padC[4];
    s32 stack;
    u8 pad14[0x44 - 0x14];
    s32 gp;
    u8 pad48[0x70 - 0x48];
    u8 callbacks;
    u8 pad71[0x80 - 0x71];
} TaskSlot;

#endif

#ifndef STAGE_WORK_10AD08_H
#define STAGE_WORK_10AD08_H

#include "types.h"
typedef struct {
    u16 state, pad2;
    s16 timer, pad6, x8;
    u8 padA[0x14 - 0xA];
    s32 hit;
    u8 pad18[0x3C - 0x18];
    u16 event;
} Work10AD08;

#endif

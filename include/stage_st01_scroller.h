#ifndef STAGE_ST01_SCROLLER_H
#define STAGE_ST01_SCROLLER_H

#include "types.h"
typedef struct {
    u8 pad0[0xA];
    u8 state;
    u8 padB;
    s8 timerA;
    s8 timerB;
    u8 padE[6];
    s16 x;
    s16 y;
} ScrollerSt01;

#endif

#ifndef STAGE_SWINGER_8010C1C4_H
#define STAGE_SWINGER_8010C1C4_H

#include "types.h"
typedef struct {
    u8 pad0[9];
    u8 step;
    u8 padA[2];
    s8 timer;
    u8 flag;
    u8 padE[0x36];
    u16 pitch;
    u16 yaw;
    u8 pad48[0x64];
    u8 action;
} Swinger_8010C1C4;

#endif

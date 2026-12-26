#ifndef STAGE_WORK_1078B8_H
#define STAGE_WORK_1078B8_H

#include "types.h"
typedef struct {
    s16 timer, pad2;
    s32 x4, x8;
    u8 padC[0x14 - 0xC];
    s32 x14, x18;
    u8 pad1C[0x24 - 0x1C];
    u8 buf[0x10];
    s8 *first;
    s8 *second;
} Work1078B8;

#endif

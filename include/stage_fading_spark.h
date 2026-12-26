#ifndef STAGE_FADING_SPARK_H
#define STAGE_FADING_SPARK_H

#include "types.h"
typedef struct {
    u8 pad0[0xE];
    s8 life, speed;
    u8 pad10[0x18 - 0x10];
    s32 color;
    s16 x, y, z, pad22;
    s16 size;
} FadingSpark;

#endif

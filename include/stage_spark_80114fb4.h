#ifndef STAGE_SPARK_80114FB4_H
#define STAGE_SPARK_80114FB4_H

#include "types.h"
typedef struct {
    u8 pad0[8];
    u8 routine;
    u8 pad9[0xF];
    s32 color;
    u16 x, y, z;
    u8 pad22[6];
    u16 vx, vy, vz, gravity;
    s16 life;
} Spark80114FB4;

#endif

#ifndef STAGE_DEBRIS_PART_H
#define STAGE_DEBRIS_PART_H

#include "types.h"
typedef struct {
    u8 pad0[0x14];
    s16 x;
    s16 y;
    s16 z;
    u8 pad1A[2];
    s32 xFixed;
    s32 yFixed;
    s32 zFixed;
    u8 pad28[0x2C];
    s16 rotX;
    s16 rotY;
    s16 rotZ;
} DebrisPart;

#endif

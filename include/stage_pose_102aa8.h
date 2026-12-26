#ifndef STAGE_POSE_102AA8_H
#define STAGE_POSE_102AA8_H

#include "types.h"
typedef struct {
    u8 pad0[8];
    u8 mode, step;
    u8 padA[0xBD - 0xA];
    u8 flags;
    u8 padBE[0x428 - 0xBE];
    s32 posX, posY, posZ;
    u8 pad434[0x438 - 0x434];
    s16 x, y, z, pad43E;
    s16 aimX, aimY, aimZ;
    u8 pad446[2];
    u8 x448;
} Pose102AA8;

#endif

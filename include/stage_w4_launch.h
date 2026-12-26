#ifndef STAGE_W4_LAUNCH_H
#define STAGE_W4_LAUNCH_H

#include "types.h"
typedef struct {
    u8 pad0[9];
    u8 sub;
    u8 step;
    u8 padB[0x39];
    s16 velX;
    s16 velY;
    u8 pad48[6];
    s16 accel;
    u8 pad50[0x24];
    s8 busy;
} LaunchActor;

#endif

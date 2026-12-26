#ifndef STAGE_PLAYER_POSE_H
#define STAGE_PLAYER_POSE_H

#include "types.h"
typedef struct {
    u8 flags0;
    u8 pad1[7];
    u8 mode;
    u8 step;
    u8 padA[0x74 - 0xA];
    u8 x74;
    u8 pad75;
    u8 x76;
    u8 pad77[0xBD - 0x77];
    u8 flagsBD;
    u8 padBE[0x428 - 0xBE];
    s32 posX;
    s32 posY;
    s32 posZ;
    u8 pad434[4];
    s16 x;
    s16 y;
    s16 z;
    u8 pad43E[2];
    s16 aimX;
    s16 aimY;
    s16 aimZ;
    u8 pad446[2];
    u8 timer;
} PosePlayer;

#endif

#ifndef STAGE_CUTSCENE_PLAYER_H
#define STAGE_CUTSCENE_PLAYER_H

#include "types.h"
typedef struct {
    u8 pad0[8];
    u8 mode;
    u8 step;
    u8 padA[0xBD - 0xA];
    u8 flags;
    u8 padBE[0x428 - 0xBE];
    s32 velX;
    s32 velY;
    s32 velZ;
    u8 pad434[4];
    s16 rotX;
    s16 rotY;
    s16 rotZ;
    u8 pad43E[2];
    s16 aimX;
    s16 aimY;
    s16 aimZ;
    u8 pad446[2];
    u8 timer;
} CutscenePlayer;

#endif

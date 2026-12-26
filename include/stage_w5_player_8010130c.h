#ifndef STAGE_W5_PLAYER_8010130C_H
#define STAGE_W5_PLAYER_8010130C_H

#include "types.h"
typedef struct {
    u8 pad0[8];
    u8 mode;
    u8 step;
    u8 padA[0xBD - 0xA];
    u8 flags;
    u8 padBE[0x428 - 0xBE];
    s32 posX, posY, posZ;
    u8 pad434[4];
    s16 x, y, z, pad43E;
    s16 aimX, aimY, aimZ, pad446;
    u8 x448;
} Player_8010130C;

#endif

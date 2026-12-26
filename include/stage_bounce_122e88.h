#ifndef STAGE_BOUNCE_122E88_H
#define STAGE_BOUNCE_122E88_H

#include "types.h"
typedef struct {
    u8 flags;
    u8 pad1[9];
    u8 state;
    u8 padB[9];
    s16 out[4];
    s32 posX, posY, posZ;
    u8 pad28[0x1C];
    s16 velX, velY, velZ;
    s16 pad4A;
    s16 accX, accY, accZ;
    u8 pad52[4];
    u16 angle;
    u8 pad58[0xE];
    s16 spin;
    u8 pad68[0x54];
    u16 bits;
} Bouncer122E88;

#endif

#ifndef STAGE_SPAWN_80117BF0_H
#define STAGE_SPAWN_80117BF0_H

#include "types.h"
typedef struct { s16 x, y, z, w; } Vec80117BF0;
typedef struct {
    u16 flags;
    u8 pad2[0xA];
    u16 timer;
    u8 padE[0x76];
    u8 *child;
    u16 count;
} Extra80117BF0;

#endif

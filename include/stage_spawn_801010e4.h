#ifndef STAGE_SPAWN_801010E4_H
#define STAGE_SPAWN_801010E4_H

#include "types.h"
typedef struct {
    u8 pad0;
    u8 kind;
    u8 variant;
    u8 pad3[5];
    s32 param;
    s16 x, y, z;
    u16 angle;
} Spawn_801010E4;
typedef struct { Spawn_801010E4 spawn[2]; } List_801010E4;

#endif

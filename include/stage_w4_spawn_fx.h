#ifndef STAGE_W4_SPAWN_FX_H
#define STAGE_W4_SPAWN_FX_H

#include "types.h"
typedef struct {
    u8 active;
    u8 pad1;
    u8 type;
    u8 param;
    u8 pad4[2];
    u8 flags;
    u8 pad7[5];
    u8 owner;
    u8 slot;
} SpawnFx;

#endif

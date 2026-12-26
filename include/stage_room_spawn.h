#ifndef STAGE_ROOM_SPAWN_H
#define STAGE_ROOM_SPAWN_H

#include "types.h"
typedef struct {
    s8 flags;
    u8 kind, type, variant, param4, param5, pad6, angle;
    s8 value8;
    u8 value9, valueA, valueB;
    u16 x, y, z;
    u8 pad12[2];
} RoomSpawn;
typedef struct {
    u8 pad0[0x14];
    s16 x, y, z;
    u8 pad1A[2];
    s32 posX, posY, posZ;
} RoomActor;

#endif

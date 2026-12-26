#ifndef STAGE_DIVER_MAIN_80117290_H
#define STAGE_DIVER_MAIN_80117290_H

#include "types.h"
#include "stage_actor_update.h"
typedef struct {
    u16 flags, seed;
    u8 pad4[0xA - 0x4];
    s16 xA;
    u16 xC, xE;
    ActorVector body;
    u8 x18[0x38 - 0x18];
    s16 homeX, homeY, homeZ, homeW;
    u8 pad40[0x58 - 0x40];
    ActorVector left;
    u8 x60[8];
    ActorVector right;
    u8 x70[8];
    s32 hits;
    u8 pad7C[0x82 - 0x7C];
    u16 x82;
} DiverWork_80117290;

#endif

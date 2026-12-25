#ifndef STAGE_HAZARD_H
#define STAGE_HAZARD_H

#include "stage_actor_update.h"

/* Partial layout of a harmful effect that can hit actors around it. */
typedef struct {
    u8 flags, x1;
    u8 pad2[0x8 - 0x2];
    u8 routine;
    u8 pad9[2];
    u8 lifetime;
    u8 padC[2];
    s8 power;
    u8 options;
    s32 x10;
    ActorVector pos;
    u8 pad1C[0x78 - 0x1C];
    s32 x78;
    u8 pad7C[0x88 - 0x7C];
    u32 texture, color;
    s16 drawX, drawY, drawZ;
    u8 u, v;
    u16 radius, spin;
    u8 pad9C[0xBC - 0x9C];
    s32 hit;
} Hazard;

#endif

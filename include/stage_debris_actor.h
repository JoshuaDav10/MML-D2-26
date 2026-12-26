#ifndef STAGE_DEBRIS_ACTOR_H
#define STAGE_DEBRIS_ACTOR_H

#include "types.h"
typedef struct {
    u8 flags; u8 pad01[2]; u8 variant; u8 pad04[4];
    u8 state; u8 step; u8 pad0A[10];
    u16 x, y, z; u8 pad1A[0x2A];
    s16 velX, velY, velZ; u8 pad4A[4];
    u16 gravity; u8 pad50[4];
    u16 rotX, rotY, rotZ; u8 pad5A[0x14];
    u16 life; u8 pad70[8];
    u32 unk78; u8 pad7C[0xC];
    u32 tpage; u32 color; u8 pad90[0];
    u16 oldX, oldY, oldZ;
    u8 width; u8 height;
    u16 size;
} DebrisActor;

#endif

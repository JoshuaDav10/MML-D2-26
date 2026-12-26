#ifndef STAGE_ESCORT_801039E0_H
#define STAGE_ESCORT_801039E0_H

#include "types.h"
typedef struct {
    u8 pad0[0xA];
    u8 phase, step;
    s8 place;
    u8 padD[0x14 - 0xD];
    s16 x, y, z, w;
    s32 fixedX, fixedY, fixedZ, fixedW;
    u8 pad2C[0x44 - 0x2C];
    s16 speedX, speedY, speedZ;
} EscortActor_801039E0;

typedef struct {
    u8 pad0[0x9];
    u8 routine;
    u8 padA[0xE - 0xA];
    s8 cue;
} EscortLeader_801039E0;

typedef struct {
    EscortLeader_801039E0 *leader;
    u16 flags;
    u16 x6;
    u8 pad8[0xE - 0x8];
    s16 timer;
    s16 wait;
    s16 x12, x14, x16;
    u8 pad18[0x1C - 0x18];
    u16 x1C;
} EscortWork_801039E0;

#endif

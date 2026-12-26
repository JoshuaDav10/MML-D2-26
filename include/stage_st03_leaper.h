#ifndef STAGE_ST03_LEAPER_H
#define STAGE_ST03_LEAPER_H

#include "stage_actor_update.h"
typedef struct {
    u8 pad0[8];
    u8 routine;
    u8 pad9[0x64 - 9];
    s16 angle;
    u8 pad66[0x9C - 0x66];
    s32 x9C;
    s32 xA0;
} St03LeapChild;
typedef struct {
    u16 flags;
    u16 pad2;
    s16 timer;
    u16 blink;
    s16 x8;
    u8 padA[0x38 - 0xA];
    St03LeapChild *child;
} St03LeapState;
typedef struct {
    u8 flags;
    u8 pad1[8];
    u8 step;
    u8 phase;
    u8 padB;
    s8 xC;
    u8 padD[0x44 - 0xD];
    s16 forward, rise;
    u8 pad48[0x54 - 0x48];
    ActorVector rot;
    u8 pad5C[0x6E - 0x5C];
    s16 x6E;
    u8 pad70[0xAC - 0x70];
    u8 action;
    u8 padAD[0x110 - 0xAD];
    u8 x110;
    u8 pad111[0x348 - 0x111];
    St03LeapState state;
} St03Leaper;

#endif

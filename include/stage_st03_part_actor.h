#ifndef STAGE_ST03_PART_ACTOR_H
#define STAGE_ST03_PART_ACTOR_H

#include "types.h"
typedef struct {
    u8 pad0[8];
    u8 routine;
    u8 pad9[0x64 - 9];
    s16 angle;
    u8 pad66[0x9C - 0x66];
    s32 x9C;
    s32 xA0;
} St03Child;
typedef struct {
    u16 flags;
    u16 pad2;
    s16 timer;
    u8 pad6[2];
    s16 x8;
    u8 padA[0x38 - 0xA];
    St03Child *child;
} St03PartState;
typedef struct {
    u8 pad0[0xA];
    u8 phase;
    u8 padB;
    u8 xC;
    u8 padD[0x56 - 0xD];
    u16 angle;
    u8 pad58[0x66 - 0x58];
    u16 turn;
    u8 pad68[0xAC - 0x68];
    u8 action;
    u8 padAD[0x348 - 0xAD];
    St03PartState state;
} St03PartActor;

#endif

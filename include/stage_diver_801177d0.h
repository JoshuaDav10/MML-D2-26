#ifndef STAGE_DIVER_801177D0_H
#define STAGE_DIVER_801177D0_H

#include "types.h"
#include "stage_actor_update.h"
typedef struct {
    u8 pad0[0xA];
    u8 phase;
    u8 padB[0xD - 0xB];
    u8 nextRoutine;
    u8 padE[0x14 - 0xE];
    ActorVector pos;
    ActorFixed fixed;
    u8 pad2C[0x4C - 0x2C];
    s16 speed, rise;
    u8 pad50[0x56 - 0x50];
    s16 angle;
    u8 pad58[0xA6 - 0x58];
    s8 cue, animState;
    u8 padA8[0xAC - 0xA8];
    u8 action;
} DiverActor_801177D0;

typedef struct {
    u16 flags;
    s16 x2;
    s16 timer;
    u8 pad6[0xC - 0x6];
    s16 wait;
    u8 padE[0x38 - 0xE];
    ActorVector target;
    ActorFixed targetFixed;
    ActorVector goal;
    u8 pad58[0x88 - 0x58];
    s16 x88;
} DiverWork_801177D0;

#endif

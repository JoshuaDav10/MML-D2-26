#ifndef STAGE_HOP_ACTOR_H
#define STAGE_HOP_ACTOR_H

#include "types.h"

typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 timer, pad6, x8;
} HopState;

/* Partial layout of an actor that hops backwards. */
typedef struct {
    u8 pad0[0xA];
    u8 step;
    u8 padB[0x44 - 0xB];
    s16 speedX, speedY;
    u8 pad48[0xAC - 0x48];
    u8 action;
    u8 padAD[0x110 - 0xAD];
    u8 x110;
    u8 pad111[0x348 - 0x111];
    HopState state;
} HopActor;

#endif

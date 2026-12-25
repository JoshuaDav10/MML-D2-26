#ifndef STAGE_TREASURE_EVENT_H
#define STAGE_TREASURE_EVENT_H

#include "stage_actor_update.h"

/* Player fields used while an event holds the player still. */
typedef struct {
    u8 flags;
    u8 pad1[0x8 - 0x1];
    u8 routine, step;
    u8 padA[0xC - 0xA];
    s32 xC;
    u8 pad10[0x184 - 0x10];
    s32 x184;
    u8 pad188[0x448 - 0x188];
    u8 x448;
} EventPlayer;

/* Partial layout of an object the player can open. */
typedef struct {
    u8 pad0[0x8];
    u8 routine, step;
    u8 padA[0xC - 0xA];
    s8 flag, contents, amount;
    u8 padF[0x38 - 0xF];
    ActorVector pos;
} TreasureEvent;

#endif

#ifndef STAGE_PLAYER_HOLD_H
#define STAGE_PLAYER_HOLD_H

#include "types.h"
/* The part of the player record that an actor the player can pick up reads and writes. */
typedef struct {
    u8 pad0[0x71];
    s8 flags71;
    u8 pad72[0x4B];
    u8 flagsBD;
    u8 padBE[0xC6];
    void *held; /* 0x184: the actor the player is holding */
} PlayerHold;

#endif

#ifndef STAGE_SWAP_116528_H
#define STAGE_SWAP_116528_H

#include "types.h"
typedef struct { u16 h0, h2, h4, h6; } Clip116528;
typedef struct {
    u8 pad0[0x340];
    Clip116528 *cur, *next;
    u16 first, zero, second;
    u8 pad34E[0x351 - 0x34E];
    u8 frame, slot;
} Swap116528;

#endif

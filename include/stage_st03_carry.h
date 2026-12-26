#ifndef STAGE_ST03_CARRY_H
#define STAGE_ST03_CARRY_H

#include "stage_actor_update.h"
typedef struct {
    u16 flags;
    u16 pad2;
    s16 timer;
    u16 pad6;
    s16 x8;
    u8 padA[0x38 - 0xA];
    UpdateActor *child;
} St03CarryState;

#endif

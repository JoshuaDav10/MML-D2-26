#ifndef STAGE_PAIR_80111564_H
#define STAGE_PAIR_80111564_H

#include "types.h"
typedef struct {
    u8 flags;
    u8 pad1[8];
    u8 state;
    u8 step;
} Part_80111564;
typedef struct {
    u8 pad0[0x10];
    s32 timer;
    u8 pad14[0x18];
    Part_80111564 *first;
    Part_80111564 *second;
} Scene_80111564;

#endif

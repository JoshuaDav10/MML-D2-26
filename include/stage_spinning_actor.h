#ifndef STAGE_SPINNING_ACTOR_H
#define STAGE_SPINNING_ACTOR_H

#include "types.h"

/* Partial actor that spins at a fixed rate for a set time. */
typedef struct {
    u8 pad0[0x8];
    u8 routine, step;
    u8 padA[0x56 - 0xA];
    s16 angle;
    u8 pad58[0x66 - 0x58];
    s16 turnRate;
    u8 pad68[0x34C - 0x68];
    s16 timer;
} SpinningActor;

#endif

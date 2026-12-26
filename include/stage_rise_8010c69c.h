#ifndef STAGE_RISE_8010C69C_H
#define STAGE_RISE_8010C69C_H

#include "types.h"
typedef struct {
    u8 pad0[4];
    u8 *effect;
    u8 pad8[0x14 - 8];
    u16 flags;
    u8 pad16[0x28 - 0x16];
    s16 delay;
} Rise_8010C69C;

#endif

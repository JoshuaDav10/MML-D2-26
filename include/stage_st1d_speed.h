#ifndef STAGE_ST1D_SPEED_H
#define STAGE_ST1D_SPEED_H

#include "types.h"
typedef struct {
    u8 pad00[0xB], xB, xC, pad0D[0x44 - 0xD];
    u16 x44; u8 pad46[0x426 - 0x46];
    u16 x426; u8 pad428[8];
    s16 x430;
} SpeedFields;

#endif

#ifndef STAGE_W11_SPOKES_H
#define STAGE_W11_SPOKES_H

#include "types.h"
typedef struct { s16 x, y, z, pad; } Vec16_8010FBD0;
typedef struct { u8 pad0[0x14]; u8 *effect; Vec16_8010FBD0 pos[6]; } Spokes_8010FBD0;

#endif

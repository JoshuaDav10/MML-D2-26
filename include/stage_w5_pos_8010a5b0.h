#ifndef STAGE_W5_POS_8010A5B0_H
#define STAGE_W5_POS_8010A5B0_H

#include "types.h"
typedef struct { s16 x, y, z, w; } Pos_8010A5B0;
typedef struct { u8 pad0[0x14]; s16 x, y, z, w; s32 fx, fy, fz; } Actor_8010A5B0;

#endif

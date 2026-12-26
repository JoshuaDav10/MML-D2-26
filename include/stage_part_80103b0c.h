#ifndef STAGE_PART_80103B0C_H
#define STAGE_PART_80103B0C_H

#include "types.h"
typedef struct { u8 pad0[9]; u8 anim; u8 frame; u8 pad0B[2]; u8 flag; } Part80103B0C;
typedef struct { u8 pad0[5]; u8 step; u8 pad6[0xA]; s32 timer; u8 pad14[0x14]; Part80103B0C *part; } Work80103B0C;

#endif

#ifndef STAGE_W5_SPAWN_80110150_H
#define STAGE_W5_SPAWN_80110150_H

#include "types.h"
typedef struct { u16 x; u16 z; u8 kind; u8 variant; } Spot_80110150;
typedef struct { Spot_80110150 *spots; u8 count; u8 pad5[3]; } Group_80110150;

#endif

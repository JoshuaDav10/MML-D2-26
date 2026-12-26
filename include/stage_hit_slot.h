#ifndef STAGE_HIT_SLOT_H
#define STAGE_HIT_SLOT_H

#include "types.h"
typedef struct { s16 x, y, z, w; } HitVec;
typedef struct { u32 hit; s32 pad4; HitVec push; } HitSlot;

#endif

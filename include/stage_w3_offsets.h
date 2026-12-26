#ifndef STAGE_W3_OFFSETS_H
#define STAGE_W3_OFFSETS_H

#include "types.h"
typedef struct { s16 x, y, z; } W3Short3;
typedef struct { W3Short3 from, to; s32 first, second; } W3OffsetPair;

#endif

#ifndef STAGE_TRAIL_WORK_H
#define STAGE_TRAIL_WORK_H

#include "types.h"
typedef struct { s32 data; u8 a; u8 b; u16 c; u8 pad08[8]; } TrailPoint;
typedef struct { TrailPoint point[8]; } TrailRow;
typedef struct {
    u8 type;
    u8 alpha;
    u8 owner;
    u8 count;
    u8 length[4];
    u8 pad08[3];
    u8 step;
    s32 timer;
    s32 color;
    TrailRow row[1];
} TrailWork;

#endif

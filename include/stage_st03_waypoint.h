#ifndef STAGE_ST03_WAYPOINT_H
#define STAGE_ST03_WAYPOINT_H

#include "types.h"
typedef struct {
    u16 x, y, z, speed;
    u32 radius;
    s32 turnRate;
} WaypointSt03;

#endif

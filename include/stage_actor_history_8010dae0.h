#ifndef STAGE_ACTOR_HISTORY_8010DAE0_H
#define STAGE_ACTOR_HISTORY_8010DAE0_H

#include "types.h"
typedef struct { s16 x, y, z; } Angles8010DAE0;
typedef struct {
    u8 flags;
    u8 pad1[8];
    u8 state9;
    u8 padA[3];
    u8 stateD;
    s8 anim;
    u8 padF;
    s32 timer;
    s16 x, y, z, pad1A;
    s32 fx, fy, fz, pad28;
    s16 oldX, oldY, oldZ, pad32;
    s32 oldFx, oldFy, oldFz, pad40;
    s16 speed, accel, turn48, pad4A;
    s16 v4C, v4E, v50, pad52;
    s16 rx, ry, rz, pad5A;
    s16 oldRx, oldRy, oldRz, pad62;
    s16 scale;
    u8 pad66[0x12];
    s32 link;
} Actor8010DAE0;

#endif

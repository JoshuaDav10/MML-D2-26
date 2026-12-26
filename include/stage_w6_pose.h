#ifndef STAGE_W6_POSE_H
#define STAGE_W6_POSE_H

#include "types.h"
typedef struct { s16 x, y, z, w; } W6SV;
typedef struct { s32 x, y, z, w; } W6LV;
typedef struct {
    u8 pad0[0x14];
    W6SV pos;
    W6LV fixed;
    W6SV prevPos;
    W6LV prevFixed;
    u8 pad44[0x10];
    W6SV rot;
    W6SV prevRot;
} W6Posed10BDC0;

#endif

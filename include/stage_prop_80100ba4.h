#ifndef STAGE_PROP_80100BA4_H
#define STAGE_PROP_80100BA4_H

#include "types.h"
typedef struct { s16 x, y, z, w; } Vec_80100BA4;
typedef struct {
    u8 active; u8 pad1; u8 kind; u8 model; u8 pad4[8]; u8 step; u8 mode; u8 padE[6];
    s16 x, y, z; s16 pad1A; s32 fx, fy, fz; u8 pad28[0x2C]; s16 rotX, rotY, rotZ;
} Prop_80100BA4;

#endif

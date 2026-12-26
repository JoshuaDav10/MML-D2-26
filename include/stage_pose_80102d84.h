#ifndef STAGE_POSE_80102D84_H
#define STAGE_POSE_80102D84_H

#include "types.h"
typedef struct { s16 x, y, z, pad; } Short_80102D84;
typedef struct { s32 x, y, z, pad; } Long_80102D84;
typedef struct {
    u8 flags;
    u8 pad01[7];
    u8 routine;
    u8 pad09[0x14 - 9];
    Short_80102D84 pos;
    Long_80102D84 fixed;
    Short_80102D84 prevPos;
    Long_80102D84 prevFixed;
    u8 pad44[0x54 - 0x44];
    Short_80102D84 rot;
    Short_80102D84 prevRot;
    u8 pad64[0x15E - 0x64];
    u16 tint;
} Actor_80102D84;

#endif

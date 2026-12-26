#ifndef STAGE_W5_STAR_H
#define STAGE_W5_STAR_H

#include "types.h"
typedef struct { u8 active; u8 kind; s16 depth; u8 size; u8 r, g, b; } W5Star;
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad2;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad3;
} W5Quad;
typedef struct { u32 addr : 24; u32 len : 8; } W5Tag;

#endif

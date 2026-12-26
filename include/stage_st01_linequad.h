#ifndef STAGE_ST01_LINEQUAD_H
#define STAGE_ST01_LINEQUAD_H

#include "types.h"
typedef struct {
    u32 tag;
    u32 rgbc;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} LineQuadSt01;
typedef struct {
    u32 addr : 24;
    u32 len : 8;
} PrimTagSt01;

#endif

#ifndef STAGE_FLASH_PRIM_H
#define STAGE_FLASH_PRIM_H

#include "types.h"
typedef struct {
    u32 addr : 24;
    u32 len : 8;
} PrimLink;
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 w, h;
} FlashTile;
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, pad1;
    s16 x1, y1;
    u8 r2, g2, b2, pad2;
    s16 x2, y2;
} GlowTriangle;

#endif

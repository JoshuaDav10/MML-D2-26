#ifndef STAGE_AREA_TEX_H
#define STAGE_AREA_TEX_H

#include "types.h"
typedef struct { u8 u, v, w, h; u32 clut; } AreaTex;
typedef struct {
    u8 u0, v0, u1, v1;
    u16 width, height;
    s32 image, address, data;
} PictureScratch;

#endif

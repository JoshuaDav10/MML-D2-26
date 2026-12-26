#ifndef STAGE_ST0F_TABLES_H
#define STAGE_ST0F_TABLES_H

#include "types.h"
typedef struct { u8 u, v, w, h; u32 data; } RectSt0F;
typedef struct { u8 bytes[0x28]; } LayoutSt0F;
typedef struct { u8 bytes[8]; } EntrySt0F;
typedef struct {
    u8 u0, v0, u1, v1;
    u16 width, height;
    s32 image, address, data;
} PictureScratch;

#endif

#ifndef STAGE_PICTURE_8010023C_H
#define STAGE_PICTURE_8010023C_H

#include "types.h"
typedef struct {
    u8 u0, v0, u1, v1;
    s16 width, height;
    s32 image;
    s32 address;
} PictureScratch_8010023C;
typedef struct {
    u8 x, y, w, h;
    s32 image;
} PictureRect_8010023C;
typedef struct {
    u8 data[0x28];
} PictureEntry_8010023C;
typedef struct { s8 on; } Flag_8010023C;

#endif

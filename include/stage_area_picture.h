#ifndef STAGE_AREA_PICTURE_H
#define STAGE_AREA_PICTURE_H

#include "types.h"
typedef struct {
    u8 x;
    u8 y;
    u8 w;
    u8 h;
    s32 image;
} StageAreaPicture;
typedef struct {
    u8 u0, v0, u1, v1;
    u16 width, height;
    s32 image, address, data;
} PictureScratch;

#endif

#ifndef STAGE_AREA_IMAGE_H
#define STAGE_AREA_IMAGE_H

#include "types.h"
typedef struct {
    u8 u, v, width, height;
    s32 address;
} AreaImage;
typedef struct {
    u8 u0, v0, u1, v1;
    u16 width, height;
    s32 image, address, data;
} PictureScratch;

#endif

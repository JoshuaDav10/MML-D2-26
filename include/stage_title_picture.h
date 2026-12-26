#ifndef STAGE_TITLE_PICTURE_H
#define STAGE_TITLE_PICTURE_H

#include "types.h"
typedef struct { u8 u, v, width, height; u32 image; } StagePicture;
typedef struct { u8 u0, v0, u1, v1; u16 width, height; u32 image, address; u32 data; } PictureScratch;

#endif

#ifndef STAGE_AREA_SPRITE_H
#define STAGE_AREA_SPRITE_H

#include "types.h"
typedef struct {
    s8 area;
    u8 page;
    u8 column;
    u8 row;
    s16 clutX;
    s16 clutY;
} AreaSpriteImage;
typedef struct {
    u8 width;
    u8 height;
    u8 offsetY;
    u8 offsetX;
} AreaSpriteSize;

#endif

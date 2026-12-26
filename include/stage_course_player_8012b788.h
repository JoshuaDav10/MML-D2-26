#ifndef STAGE_COURSE_PLAYER_8012B788_H
#define STAGE_COURSE_PLAYER_8012B788_H

#include "types.h"
typedef struct {
    u8 pad00[0x14];
    s16 x;
    s16 y;
    s16 z;
    u8 pad1A[0x2C - 0x1A];
    s16 prevX;
    s16 prevY;
    s16 prevZ;
} CoursePlayer8012B788;

#endif

#ifndef STAGE_GRAB_VEC_H
#define STAGE_GRAB_VEC_H

#include "types.h"
typedef struct { s16 x, y, z, pad; } GrabVec8011085C;
typedef struct { s32 v[4]; } GrabBlock8011085C;
typedef struct {
    u8 pad00[0x14];
    GrabVec8011085C pos;
    GrabBlock8011085C block;
    u8 pad2C[0x2A];
    s16 heading;
} GrabPlayer8011085C;

#endif

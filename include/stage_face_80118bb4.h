#ifndef STAGE_FACE_80118BB4_H
#define STAGE_FACE_80118BB4_H

#include "types.h"
typedef struct {
    u8 frame;
    u8 prev;
    s8 index;
} Track_80118BB4;
typedef struct {
    s8 *frames[2];
    Track_80118BB4 track[2];
} Face_80118BB4;

#endif

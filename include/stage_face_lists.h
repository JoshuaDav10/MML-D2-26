#ifndef STAGE_FACE_LISTS_H
#define STAGE_FACE_LISTS_H

#include "types.h"
typedef struct {
    u8 frame;
    u8 prev;
    s8 index;
} StageFaceListTrack;

typedef struct {
    u8 pad00[4];
    s8 *frames[2];
    StageFaceListTrack track[2];
} StageFaceLists;

#endif

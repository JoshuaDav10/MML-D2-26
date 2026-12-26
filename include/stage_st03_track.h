#ifndef STAGE_ST03_TRACK_H
#define STAGE_ST03_TRACK_H

#include "types.h"
typedef struct {
    u8 frame, time;
} St03TrackStep;
typedef struct {
    u8 pad0[8];
    void *data;
    u8 padC[4];
} St03TrackWork;

#endif

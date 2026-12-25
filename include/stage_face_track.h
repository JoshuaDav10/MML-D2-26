#ifndef STAGE_FACE_TRACK_H
#define STAGE_FACE_TRACK_H

#include "types.h"

/* Position inside one list of frames. */
typedef struct {
    s8 frame, prevFrame, index;
} FaceTrack;

#endif

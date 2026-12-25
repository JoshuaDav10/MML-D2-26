#ifndef STAGE_WIDE_FACE_ANIM_H
#define STAGE_WIDE_FACE_ANIM_H

#include "types.h"

/* Position inside one list of frames. */
typedef struct {
    s16 frame, prevFrame, index;
} WideFaceTrack;

/* Two frame lists. In a list 0x3FFF holds the last frame and 0x7FFF restarts. */
typedef struct {
    WideFaceTrack track[2];
    s16 *frames[2];
} WideFaceAnim;

#endif

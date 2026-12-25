#ifndef STAGE_SMALL_FACE_ANIM_H
#define STAGE_SMALL_FACE_ANIM_H

#include "types.h"

/* Two frame lists. In a list 0x7E holds the last frame and 0x7F restarts. */
typedef struct {
    s8 *frames[2];
    FaceTrack track[2];
} SmallFaceAnim;

#endif

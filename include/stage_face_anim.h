#ifndef STAGE_FACE_ANIM_H
#define STAGE_FACE_ANIM_H

#include "types.h"

/* Two frame lists. In a list 0x7E (0x3F for some actors) holds the last frame and 0x7F restarts. */
typedef struct {
    u8 pad0[4];
    s8 *frames[2];
    FaceTrack track[2];
} FaceAnim;

#endif

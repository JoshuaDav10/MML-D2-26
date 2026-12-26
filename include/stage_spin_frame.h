#ifndef STAGE_SPIN_FRAME_H
#define STAGE_SPIN_FRAME_H

#include "types.h"

/* Texture corner for one frame of a four-frame spin. */
typedef struct {
    u8 u;
    u8 v;
    u8 pad[2];
} SpinFrame;

#endif

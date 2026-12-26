#ifndef STAGE_GLOW_FRAME_H
#define STAGE_GLOW_FRAME_H

#include "types.h"

/* Texture corner and size for one frame of a four-frame glow. */
typedef struct {
    u8 u;
    u8 v;
    s16 size;
} GlowFrame;

#endif

#include "common.h"

extern s8 D_800A3962[];

/* True while a camera move is still blending (the camera's blend counter is not yet negative).
   Scripts wait for this to drop before going on. */
s32 Camera_in_move(void) {
    return D_800A3962[0] >= 0;
}

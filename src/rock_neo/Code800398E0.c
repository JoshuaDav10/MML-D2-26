#include "common.h"

extern s8 Camera_swing;

/* Gives the camera a vertical jolt of `strength` (kept as a byte; 0 or less is ignored). Each frame
   the camera target is moved up by it, and it wears off by 10 a frame (on a view that does not follow
   the player the shift stays). Used for explosions and hard hits. */
void Camera_swing_set(s32 strength) {
    if (strength > 0) {
        Camera_swing = strength;
    }
}

#include "common.h"

extern s32 Camera_pitch;
extern s32 Camera_distance;
extern s8 Camera_blend;
extern s8 Camera_aim_state;
extern s32 Camera_height;
extern s8 Camera_locked;

/* Drops any camera move, aiming view or lock at once: distance 0x200, pitch 0x30, height 0x96. The
   target and angle stay. The player code calls it when a hit makes the player flinch or fall. */
void Camera_aim_cancel(void) {
    Camera_pitch = 0x30;
    Camera_distance = 0x200;
    Camera_blend = -1;
    Camera_aim_state = 0;
    Camera_height = 0x96;
    Camera_locked = 0;
}

#include "common.h"
#include "rock_neo/player.h"

extern s32 Camera_pitch;
extern s32 D_80097D2C;
extern s32 D_800A3964;
extern s8 D_800A3962;

/* Puts the camera's distance (and the follow distance D_80097D2C) back to 0x200 and pitch to 0x30,
   ends any move, and clears player byte 0x44D, which turns on the follow camera's distance test. */
void Camera_distance_reset(void) {
    Camera_pitch = 0x30;
    D_80097D2C = 0x200;
    D_800A3964 = 0x200;
    D_800A3962 = -1;
    Player_work.x44C[1] = 0;
}

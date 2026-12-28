#include "common.h"
#include "rock_neo/player.h"

extern s32 Camera_pitch;
extern s32 Camera_follow_distance;
extern s32 Camera_distance;
extern s8 Camera_blend;

/* Puts the camera's distance (and the follow distance Camera_follow_distance) back to 0x200 and pitch to 0x30,
   ends any move, and clears player byte 0x44D, which turns on the follow camera's distance test. */
void Camera_distance_reset(void) {
    Camera_pitch = 0x30;
    Camera_follow_distance = 0x200;
    Camera_distance = 0x200;
    Camera_blend = -1;
    Player_work.camera_distance_test = 0;
}

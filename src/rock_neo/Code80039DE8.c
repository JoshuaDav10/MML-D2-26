#include "common.h"
#include "rock_neo/player.h"
#include "rock_neo/scene.h"

extern s32 Camera_follow_distance;
extern s32 Camera_shot_saved_active;
extern s32 Camera_shot_saved_number;

/* Puts back the two scene bytes Camera_shot_start saved and resets the follow distance, but, unlike
   Camera_shot_end, starts no camera move. Nothing found calls it. */
void Camera_shot_end_hold(void) {
    Camera_follow_distance = 0x200;
    Player_work.camera_distance_test = 0;
    Scene_work.number = Camera_shot_saved_number;
    Scene_work.active = Camera_shot_saved_active;
}

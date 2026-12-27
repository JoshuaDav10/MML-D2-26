#include "common.h"
#include "rock_neo/player.h"
#include "rock_neo/scene.h"

extern s32 D_80097D2C;
extern s32 D_80098670;
extern s32 D_80098674;

/* Puts back the two scene bytes Camera_shot_start saved and resets the follow distance, but, unlike
   Camera_shot_end, starts no camera move. Nothing found calls it. */
void Camera_shot_end_hold(void) {
    D_80097D2C = 0x200;
    Player_work.x44C[1] = 0;
    Scene_work.number = D_80098674;
    Scene_work.active = D_80098670;
}

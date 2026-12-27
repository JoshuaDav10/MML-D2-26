#include "common.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
extern s32 Camera_follow_distance;
extern s8 Camera_locked;
extern s8 Camera_blend;
extern s32 Camera_distance;
extern s32 Camera_angle;
extern s32 Camera_pitch;
extern s32 Camera_target;
extern s32 Camera_target_y;
extern s32 Camera_target_z;
extern s32 Camera_height;
extern s32 Camera_from_target;
extern s32 Camera_from_target_y;
extern s32 Camera_from_target_z;
extern s32 Camera_to_target;
extern s32 Camera_to_target_y;
extern s32 Camera_to_target_z;
extern M2C_UNK Player_work;

/* Snaps the game camera to its normal view behind the player, with no move in progress: the current,
   old and new targets all become the player's position. */
void Camera_reset(void) {
    Camera_pitch = 0x30;
    Camera_follow_distance = 0x200;
    Camera_distance = 0x200;
    Camera_blend = -1;
    Camera_locked = 0;
    M2C_FIELD(&Player_work, s8 *, 0x44D) = 0;
    Camera_height = 0x96;
    Camera_to_target = (s32) M2C_FIELD(&Player_work, s16 *, 0x14);
    Camera_from_target = (s32) M2C_FIELD(&Player_work, s16 *, 0x14);
    Camera_target = (s32) M2C_FIELD(&Player_work, s16 *, 0x14);
    Camera_to_target_y = (s32) M2C_FIELD(&Player_work, s16 *, 0x16);
    Camera_from_target_y = (s32) M2C_FIELD(&Player_work, s16 *, 0x16);
    Camera_target_y = (s32) M2C_FIELD(&Player_work, s16 *, 0x16);
    Camera_to_target_z = (s32) M2C_FIELD(&Player_work, s16 *, 0x18);
    Camera_from_target_z = (s32) M2C_FIELD(&Player_work, s16 *, 0x18);
    Camera_target_z = (s32) M2C_FIELD(&Player_work, s16 *, 0x18);
    Camera_angle = M2C_FIELD(&Player_work, s16 *, 0x56) + 0x800;
}


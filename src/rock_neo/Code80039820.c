#include "common.h"
#include "rock_neo/part_kinds.h"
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
    ((PLAYER_CAMERA *)&Player_work)->camera_distance_test = 0;
    Camera_height = 0x96;
    Camera_to_target = (s32) ((PLAYER_CAMERA *)&Player_work)->pos_x;
    Camera_from_target = (s32) ((PLAYER_CAMERA *)&Player_work)->pos_x;
    Camera_target = (s32) ((PLAYER_CAMERA *)&Player_work)->pos_x;
    Camera_to_target_y = (s32) ((PLAYER_CAMERA *)&Player_work)->pos_y;
    Camera_from_target_y = (s32) ((PLAYER_CAMERA *)&Player_work)->pos_y;
    Camera_target_y = (s32) ((PLAYER_CAMERA *)&Player_work)->pos_y;
    Camera_to_target_z = (s32) ((PLAYER_CAMERA *)&Player_work)->pos_z;
    Camera_from_target_z = (s32) ((PLAYER_CAMERA *)&Player_work)->pos_z;
    Camera_target_z = (s32) ((PLAYER_CAMERA *)&Player_work)->pos_z;
    Camera_angle = ((PLAYER_CAMERA *)&Player_work)->heading + 0x800;
}


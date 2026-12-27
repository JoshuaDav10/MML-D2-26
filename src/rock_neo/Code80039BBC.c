#include "common.h"

/* Keep these routines in link order. */
/* Sets the camera's current target, distance, angle and pitch. Nothing found calls it. */
void Camera_view_set(void *target, s32 distance, s32 angle, s32 pitch) {
    typedef struct { s32 x, y, z, pad; } Vector_80039BBC;
    extern Vector_80039BBC Camera_target;
    extern s32 Camera_distance;
    extern s32 Camera_angle;
    extern s32 Camera_pitch;

    Camera_target = *(Vector_80039BBC *)target;
    Camera_distance = distance;
    Camera_angle = angle;
    Camera_pitch = pitch;
}

/* Sets the second view (target, distance, angle, pitch) that Camera_view_mix_set mixes into the camera's
   own. Nothing found calls it. */
void Camera_view_base_set(void *target, s32 distance, s32 angle, s32 pitch) {
    typedef struct { s32 x, y, z, pad; } Vector_80039BBC;
    extern Vector_80039BBC Camera_second_target;
    extern s32 Camera_second_distance;
    extern s32 Camera_second_angle;
    extern s32 Camera_second_pitch;

    Camera_second_target = *(Vector_80039BBC *)target;
    Camera_second_distance = distance;
    Camera_second_angle = angle;
    Camera_second_pitch = pitch;
}

/* Sets the view a camera move starts from. A stage calls it right after Camera_shot_end, so that
   the way back starts at a chosen view. */
void Camera_view_from_set(void *target, s32 distance, s32 angle, s32 pitch) {
    typedef struct { s32 x, y, z, pad; } Vector_80039BBC;
    extern Vector_80039BBC Camera_from_target;
    extern s32 Camera_from_distance;
    extern s32 Camera_from_angle;
    extern s32 Camera_from_pitch;

    Camera_from_target = *(Vector_80039BBC *)target;
    Camera_from_distance = distance;
    Camera_from_angle = angle;
    Camera_from_pitch = pitch;
}

/* Sets the camera's offsets: a vector (its Y is the height above the player) and values added to
   distance, angle and pitch (the added distance was not seen to be read). Nothing found calls it. */
void Camera_view_add_set(void *target, s32 distance, s32 angle, s32 pitch) {
    typedef struct { s32 x, y, z, pad; } Vector_80039BBC;
    extern Vector_80039BBC Camera_add_target;
    extern s32 Camera_add_distance;
    extern s32 Camera_add_angle;
    extern s32 Camera_add_pitch;

    Camera_add_target = *(Vector_80039BBC *)target;
    Camera_add_distance = distance;
    Camera_add_angle = angle;
    Camera_add_pitch = pitch;
}

/* Sets the view a camera move ends at. Nothing found calls it. */
void Camera_view_to_set(void *target, s32 distance, s32 angle, s32 pitch) {
    typedef struct { s32 x, y, z, pad; } Vector_80039BBC;
    extern Vector_80039BBC Camera_to_target;
    extern s32 Camera_to_distance;
    extern s32 Camera_to_angle;
    extern s32 Camera_to_pitch;

    Camera_to_target = *(Vector_80039BBC *)target;
    Camera_to_distance = distance;
    Camera_to_angle = angle;
    Camera_to_pitch = pitch;
}

/* Shifts the targets a camera move starts from and ends at by an s16 offset, not the current one.
   The game loop uses it when it shifts the camera and the objects by the same amount. */
void Camera_move_shift(void *offset) {
    typedef struct { s32 x, y, z, pad; } Vector_80039D38;
    typedef struct { s32 v; } Word_80039D38;
    typedef struct { s16 x, y, z, pad; } SVector_80039D38;
    extern Vector_80039D38 Camera_from_target;
    extern Word_80039D38 Camera_to_target;
    extern Word_80039D38 Camera_to_target_y;
    extern Word_80039D38 Camera_to_target_z;

    Camera_from_target.x += ((SVector_80039D38 *)offset)->x;
    Camera_from_target.y += ((SVector_80039D38 *)offset)->y;
    Camera_from_target.z += ((SVector_80039D38 *)offset)->z;
    Camera_to_target.v += ((SVector_80039D38 *)offset)->x;
    Camera_to_target_y.v += ((SVector_80039D38 *)offset)->y;
    Camera_to_target_z.v += ((SVector_80039D38 *)offset)->z;
}


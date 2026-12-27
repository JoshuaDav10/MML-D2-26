#include "common.h"

/* Keep these routines in link order. */
/* Sets the camera's current target, distance, angle and pitch. Nothing found calls it. */
void Camera_view_set(void *target, s32 distance, s32 angle, s32 pitch) {
    typedef struct { s32 x, y, z, pad; } Vector_80039BBC;
    extern Vector_80039BBC D_800A39A0;
    extern s32 D_800A3964;
    extern s32 D_800A3968;
    extern s32 Camera_pitch;

    D_800A39A0 = *(Vector_80039BBC *)target;
    D_800A3964 = distance;
    D_800A3968 = angle;
    Camera_pitch = pitch;
}

/* Sets the second view (target, distance, angle, pitch) that Camera_view_mix_set mixes into the camera's
   own. Nothing found calls it. */
void Camera_view_base_set(void *target, s32 distance, s32 angle, s32 pitch) {
    typedef struct { s32 x, y, z, pad; } Vector_80039BBC;
    extern Vector_80039BBC D_800A39D0;
    extern s32 D_800A3988;
    extern s32 D_800A398C;
    extern s32 D_800A3990;

    D_800A39D0 = *(Vector_80039BBC *)target;
    D_800A3988 = distance;
    D_800A398C = angle;
    D_800A3990 = pitch;
}

/* Sets the view a camera move starts from. A stage calls it right after Camera_shot_end, so that
   the way back starts at a chosen view. */
void Camera_view_from_set(void *target, s32 distance, s32 angle, s32 pitch) {
    typedef struct { s32 x, y, z, pad; } Vector_80039BBC;
    extern Vector_80039BBC D_800A39C0;
    extern s32 D_800A397C;
    extern s32 D_800A3980;
    extern s32 D_800A3984;

    D_800A39C0 = *(Vector_80039BBC *)target;
    D_800A397C = distance;
    D_800A3980 = angle;
    D_800A3984 = pitch;
}

/* Sets the camera's offsets: a vector (its Y is the height above the player) and values added to
   distance, angle and pitch (the added distance was not seen to be read). Nothing found calls it. */
void Camera_view_add_set(void *target, s32 distance, s32 angle, s32 pitch) {
    typedef struct { s32 x, y, z, pad; } Vector_80039BBC;
    extern Vector_80039BBC D_800A39B0;
    extern s32 D_800A3970;
    extern s32 D_800A3974;
    extern s32 D_800A3978;

    D_800A39B0 = *(Vector_80039BBC *)target;
    D_800A3970 = distance;
    D_800A3974 = angle;
    D_800A3978 = pitch;
}

/* Sets the view a camera move ends at. Nothing found calls it. */
void Camera_view_to_set(void *target, s32 distance, s32 angle, s32 pitch) {
    typedef struct { s32 x, y, z, pad; } Vector_80039BBC;
    extern Vector_80039BBC D_800A39E0;
    extern s32 D_800A3994;
    extern s32 D_800A3998;
    extern s32 D_800A399C;

    D_800A39E0 = *(Vector_80039BBC *)target;
    D_800A3994 = distance;
    D_800A3998 = angle;
    D_800A399C = pitch;
}

/* Shifts the targets a camera move starts from and ends at by an s16 offset, not the current one.
   The game loop uses it when it shifts the camera and the objects by the same amount. */
void Camera_move_shift(void *offset) {
    typedef struct { s32 x, y, z, pad; } Vector_80039D38;
    typedef struct { s32 v; } Word_80039D38;
    typedef struct { s16 x, y, z, pad; } SVector_80039D38;
    extern Vector_80039D38 D_800A39C0;
    extern Word_80039D38 D_800A39E0;
    extern Word_80039D38 D_800A39E4;
    extern Word_80039D38 D_800A39E8;

    D_800A39C0.x += ((SVector_80039D38 *)offset)->x;
    D_800A39C0.y += ((SVector_80039D38 *)offset)->y;
    D_800A39C0.z += ((SVector_80039D38 *)offset)->z;
    D_800A39E0.v += ((SVector_80039D38 *)offset)->x;
    D_800A39E4.v += ((SVector_80039D38 *)offset)->y;
    D_800A39E8.v += ((SVector_80039D38 *)offset)->z;
}


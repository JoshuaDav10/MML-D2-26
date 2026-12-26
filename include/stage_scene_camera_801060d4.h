#ifndef STAGE_SCENE_CAMERA_801060D4_H
#define STAGE_SCENE_CAMERA_801060D4_H

#include "types.h"
typedef struct {
    u8 pad0[0x10];
    s32 x, y, z;
    u8 pad1C[0x40 - 0x1C];
    s32 turn, tilt, distance;
} SceneCamera_801060D4;

typedef struct {
    s16 angle;
} Facing_801060D4;

typedef struct {
    s8 mode;
} Request_801060D4;

#endif

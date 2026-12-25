#ifndef STAGE_CAMERA_ACTOR_H
#define STAGE_CAMERA_ACTOR_H

#include "types.h"

typedef struct {
    s16 x, y, z, pad;
} CameraVector;

typedef struct {
    s32 x, y, z, pad;
} CameraTarget;

typedef struct {
    u8 pad0[0x14];
    CameraVector pos;
    u8 pad1C[0x54 - 0x1C];
    CameraVector rot;
    u8 pad5C[0x64 - 0x5C];
    s16 targetAngle;
    u8 pad66[0x180 - 0x66];
    CameraVector head;
} CameraActor;

typedef struct {
    u8 flags;
    u8 pad1[0x14 - 0x1];
    CameraVector pos;
    u8 pad1C[0xBD - 0x1C];
    u8 xBD;
    u8 padBE[0x184 - 0xBE];
    s32 x184;
} CameraPlayer;

/* Evaluates its argument twice, so a call in it runs twice. */
#define CAMERA_ABS(x) ((x) < 0 ? -(x) : (x))

#endif

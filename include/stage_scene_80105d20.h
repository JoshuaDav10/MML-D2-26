#ifndef STAGE_SCENE_80105D20_H
#define STAGE_SCENE_80105D20_H

#include "types.h"
typedef struct {
    s16 x, y, z, pad;
} Vec_80105D20;

typedef struct {
    s32 x, y, z, pad;
} Fixed_80105D20;

/* An actor posed by the scene. */
typedef struct {
    u8 flags, pad1, pad2, kind;
    u8 pad4[0x8 - 4];
    u8 routine, step;
    u8 padA[0xC - 0xA];
    u8 script, request, motion;
    u8 padF[0x14 - 0xF];
    Vec_80105D20 pos;
    Fixed_80105D20 fixed;
    u8 pad2C[0x44 - 0x2C];
    s16 speed;
    u8 pad46[0x54 - 0x46];
    Vec_80105D20 rot;
} Actor_80105D20;

/* The scene task. */
typedef struct {
    u8 active;
    u8 pad1[0x4 - 1];
    u8 phase;
    u8 pad5[0x8 - 5];
    u8 done;
    u8 pad9;
    u8 ready, skip;
    u8 padC[0x24 - 0xC];
    Actor_80105D20 *partner;
    Actor_80105D20 *parts[5];
} Scene_80105D20;

/* The player, with the camera's place behind the common actor part. */
typedef struct {
    Actor_80105D20 actor;
    u8 pad5C[0xBD - 0x5C];
    u8 control;
    u8 padBE[0x428 - 0xBE];
    Fixed_80105D20 eyeFixed;
    Vec_80105D20 eye;
    Vec_80105D20 eyeRot;
    u8 zoom;
} Player_80105D20;

typedef struct {
    s8 mode;
} Fade_80105D20;

#endif

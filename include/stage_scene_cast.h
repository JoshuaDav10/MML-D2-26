#ifndef STAGE_SCENE_CAST_H
#define STAGE_SCENE_CAST_H

#include "types.h"

/* The running scene, as its actors read it. */
typedef struct {
    u8 pad0[9];
    u8 cut;
    u8 padA[6];
    s32 frame;
} SceneClock;

/* An actor that plays a part in a scene. */
typedef struct {
    u8 pad0[8];
    u8 routine;
    u8 step;
    u8 padA[0xA];
    s16 x;
    s16 y;
    s16 z;
    s16 pad1A;
    s32 fixedX;
    s32 fixedY;
    s32 fixedZ;
    u8 pad28[0x2E];
    s16 turn;
    u8 pad58[0x4C];
    u8 frame;
    u8 padA5[2];
    s8 hold;
    u8 padA8[4];
    u8 action;
    u8 prevAction;
    u8 padAE[0xB0];
    s16 color;
} SceneCast;

/* The face of a scene actor, with the start frame of its next action. */
typedef struct {
    s16 timer;
    s16 startFrame;
    s8 *frames[2];
    u8 tracks[6];
    s8 shadow;
} SceneFace;

#endif

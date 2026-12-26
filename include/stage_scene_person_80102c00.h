#ifndef STAGE_SCENE_PERSON_80102C00_H
#define STAGE_SCENE_PERSON_80102C00_H

#include "types.h"
typedef struct {
    u8 flags;
    u8 pad1[0x8 - 0x1];
    u8 routine, step;
    u8 padA[0x44 - 0xA];
    s16 speedX, speedY, speedZ;
    u8 pad4A[0xA4 - 0x4A];
    u8 frame;
    u8 padA5[0xA7 - 0xA5];
    s8 animState;
    u8 padA8[0xAC - 0xA8];
    u8 action, shownAction;
    u8 padAE[0x143 - 0xAE];
    s8 x143;
    u8 pad144[0x147 - 0x144];
    s8 x147;
} ScenePerson_80102C00;

typedef struct {
    u8 pad0[0x4];
    u16 cue;
    u8 pad6[0x8 - 0x6];
    u16 finished;
    /* 0x9 is read as the low half's upper byte: the page of the scene. */
    u8 padA[0x10 - 0xA];
    s32 timer;
} SceneClock_80102C00;

#endif

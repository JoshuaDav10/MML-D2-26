#ifndef STAGE_SCENE_EVENT_801052D8_H
#define STAGE_SCENE_EVENT_801052D8_H

#include "types.h"
typedef struct {
    u8 opcode;
    u8 pad1[3];
    void (*run)(void *);
} SceneStep_801052D8;

typedef struct {
    u8 active;
    u8 pad1[0x6 - 0x1];
    u8 step;
    u8 pad7[0xC - 0x7];
    s32 timer;
    u8 pad10[0xA4 - 0x10];
    SceneStep_801052D8 *script;
} SceneEvent_801052D8;

typedef struct {
    u8 pad0[0x8];
    u8 routine, step;
    u8 padA[0xBD - 0xA];
    u8 xBD;
    u8 padBE[0x428 - 0xBE];
    s32 spotX, spotY, spotZ, spotW;
    u8 x438[8];
    s16 rotX, rotY, rotZ, rotW;
    s8 x448;
} ScenePlayer_801052D8;

#endif

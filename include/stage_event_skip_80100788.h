#ifndef STAGE_EVENT_SKIP_80100788_H
#define STAGE_EVENT_SKIP_80100788_H

#include "types.h"
typedef struct {
    u8 flags;       /* 0x00 */
    u8 pad1[5];
    u8 state;       /* 0x06 */
    u8 pad7[2];
    u8 routine;     /* 0x09 */
    s16 phase;      /* 0x0A */
    u8 padC[8];
    s32 pos[3];     /* 0x14 */
} EventActor_80100788;
typedef struct {
    u8 kind;        /* 0x00 */
    u8 pad1[3];
    void (*run)(void *); /* 0x04 */
} EventStep_80100788;
typedef struct {
    u8 active;      /* 0x00 */
    u8 pad1[5];
    u8 step;        /* 0x06 */
    u8 pad7[5];
    s32 timer;      /* 0x0C */
    u8 pad10[0x94];
    EventStep_80100788 *script; /* 0xA4 */
} EventTask_80100788;
typedef struct {
    u8 pad0[8];
    u8 routine;     /* 0x08 */
    u8 stage;       /* 0x09 */
    u8 padA[0xA];
    s32 pos[3];     /* 0x14 */
    u8 pad20[0x9D];
    u8 status;      /* 0xBD */
    u8 padBE[0x36A];
    s32 place[3];   /* 0x428 */
    u8 pad434[4];
    s32 cell[2];    /* 0x438 */
    s16 rotX;       /* 0x440 */
    s16 rotY;       /* 0x442 */
    s16 rotZ;       /* 0x444 */
    s16 pad446;
    u8 motion;      /* 0x448 */
} EventPlayer_80100788;

#endif

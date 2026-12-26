#ifndef STAGE_CIRCLE_80103E6C_H
#define STAGE_CIRCLE_80103E6C_H

#include "types.h"
typedef struct {
    u8 pad0[4];
    u16 flags;      /* 0x04 */
    u16 kind;       /* 0x06 */
    u8 pad8[6];
    s16 frame;      /* 0x0E */
    s16 unk10;      /* 0x10 */
    u8 pad12[4];
    s16 accel;      /* 0x16 */
    s16 widen;      /* 0x18 */
    s16 radius;     /* 0x1A */
    s16 angle;      /* 0x1C */
    s16 turn;       /* 0x1E */
} CircleBody_80103E6C;
typedef struct {
    u8 pad0[0xA];
    u8 routine;     /* 0x0A */
    u8 step;        /* 0x0B */
    u8 padC[2];
    s8 phase;       /* 0x0E */
    s8 ready;       /* 0x0F */
    u8 pad10[4];
    s16 x, y, z;    /* 0x14 */
    s16 pad1A;
    s32 fixedX, fixedY, fixedZ; /* 0x1C */
    u8 pad28[4];
    s16 beforeX;    /* 0x2C */
    u8 pad2E[0x16];
    s16 side;       /* 0x44 */
    s16 pad46;
    s16 speedZ;     /* 0x48 */
    u8 pad4A[0x36];
    u32 distance;   /* 0x80 */
} CircleActor_80103E6C;

#endif

#ifndef STAGE_SWAY_80104498_H
#define STAGE_SWAY_80104498_H

#include "types.h"
typedef struct {
    u8 pad0[4];
    u16 flags;      /* 0x04 */
    u16 kind;       /* 0x06 */
    u8 pad8[6];
    s16 frame;      /* 0x0E */
    u8 pad10[2];
    s16 accelX;     /* 0x12 */
    s16 accelY;     /* 0x14 */
    s16 accelZ;     /* 0x16 */
    u8 pad18[2];
    s16 mirrored;   /* 0x1A */
    u8 pad1C[4];
    s16 homeX;      /* 0x20 */
    s16 homeY;      /* 0x22 */
    s16 homeZ;      /* 0x24 */
} SwayBody_80104498;
typedef struct {
    u8 pad0[0xB];
    u8 step;        /* 0x0B */
    u8 padC[8];
    s16 x, y, z;    /* 0x14 */
    s16 pad1A;
    s32 fixedX, fixedY, fixedZ; /* 0x1C */
    u8 pad28[0x1C];
    s16 speedX, speedY, speedZ; /* 0x44 */
    u8 pad4A[0x36];
    u32 distance;   /* 0x80 */
} SwayActor_80104498;

#endif

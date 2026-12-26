#ifndef STAGE_SPINNER_80125880_H
#define STAGE_SPINNER_80125880_H

#include "types.h"
typedef struct { s16 x, y, z, pad; } SpinPos_80125880;
typedef struct {
    u8 pad0[4];
    s16 matrix[16];         /* 0x04 */
    SpinPos_80125880 place; /* 0x24 */
} SpinPart_80125880;
typedef struct {
    u8 pad0;
    u8 number;      /* 0x01 */
    u8 pad2;
    u8 kind;        /* 0x03 */
    u8 pad4[5];
    u8 routine;     /* 0x09 */
    u8 padA;
    u8 broken;      /* 0x0B */
    s8 life;        /* 0x0C */
    u8 padD;
    s8 shake;       /* 0x0E */
    s8 talk;        /* 0x0F */
    u8 pad10[4];
    SpinPos_80125880 pos; /* 0x14 */
    u8 pad1C[0x28];
    s16 speed;      /* 0x44 */
    u8 pad46[0xE];
    s16 pitch;      /* 0x54 */
    s16 yaw;        /* 0x56 */
    s16 roll;       /* 0x58 */
    u8 pad5A[0xA];
    s16 drag;       /* 0x64 */
    u8 pad66[0x22];
    SpinPart_80125880 part; /* 0x88 */
    u8 padB4[8];
    s32 hit;        /* 0xBC */
    u8 padC0[0xC];
    u32 spin;       /* 0xCC */
} SpinActor_80125880;

#endif

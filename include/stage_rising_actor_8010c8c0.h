#ifndef STAGE_RISING_ACTOR_8010C8C0_H
#define STAGE_RISING_ACTOR_8010C8C0_H

#include "types.h"
typedef struct {
    s16 x, y, z, pad;
} RisingPos_8010C8C0;
typedef struct {
    u8 kind;        /* 0x00 */
    u8 pad1;
    u8 group;       /* 0x02 */
    u8 number;      /* 0x03 */
    u8 pad4[4];
    u8 state;       /* 0x08 */
    u8 phase;       /* 0x09 */
    u8 size;        /* 0x0A */
    u8 padB[0x2D];
    RisingPos_8010C8C0 pos; /* 0x38 */
} RisingEffect_8010C8C0;
typedef struct {
    u8 pad0[4];
    RisingEffect_8010C8C0 *effects[3]; /* 0x04 */
    u8 pad10[4];
    u16 flags;      /* 0x14 */
} RisingWork_8010C8C0;
typedef struct {
    s16 height;     /* 0x00 */
    s16 pad2;
    s16 color;      /* 0x04 */
    s16 pad6;
} RisingPart_8010C8C0;
typedef struct {
    u8 pad0[0xA];
    u8 step;        /* 0x0A */
    u8 padB[9];
    RisingPos_8010C8C0 pos; /* 0x14 */
    u8 pad1C[4];
    s32 fixedY;     /* 0x20 */
    u8 pad24[0x20];
    s16 speedX;     /* 0x44 */
    s16 speedY;     /* 0x46 */
    u8 pad48[0x38];
    u32 distance;   /* 0x80 */
    u8 pad84[0x23];
    s8 trigger;     /* 0xA7 */
    u8 padA8[0xB6];
    s16 turn;       /* 0x15E */
    u8 pad160[0x22];
    RisingPart_8010C8C0 parts[4]; /* 0x182 */
} RisingActor_8010C8C0;

#endif

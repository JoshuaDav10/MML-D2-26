#ifndef STAGE_RETURN_HOP_8011B534_H
#define STAGE_RETURN_HOP_8011B534_H

#include "types.h"
typedef struct { s16 x, y, z, pad; } HopPos_8011B534;
typedef struct {
    u16 flags;      /* 0x00 */
    u16 pad2;
    s16 timer;      /* 0x04 */
    u8 pad6[0xB8];
    s16 fromYaw;    /* 0xBE */
    u8 padC0[6];
    s16 toYaw;      /* 0xC6 */
    s16 path[4];    /* 0xC8 */
    s16 result[4];  /* 0xD0 */
    u8 padD8[0x15];
    u8 fromSpot;    /* 0xED */
    u8 toSpot;      /* 0xEE */
    s8 side;        /* 0xEF */
} HopWork_8011B534;
typedef struct {
    u8 pad0[0xA];
    u8 stage;       /* 0x0A */
    u8 step;        /* 0x0B */
    u8 padC[8];
    HopPos_8011B534 pos; /* 0x14 */
    u8 pad1C[0x28];
    s16 speed;      /* 0x44 */
    u8 pad46[0x10];
    s16 yaw;        /* 0x56 */
    u8 pad58[0x4F];
    s8 animEnd;     /* 0xA7 */
    u8 padA8[4];
    u8 anim;        /* 0xAC */
    u8 padAD[0x17];
    HopPos_8011B534 before; /* 0xC4 */
    u8 padCC[0x374];
    HopWork_8011B534 work; /* 0x440 */
} HopActor_8011B534;

#endif

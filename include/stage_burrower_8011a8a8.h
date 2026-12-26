#ifndef STAGE_BURROWER_8011A8A8_H
#define STAGE_BURROWER_8011A8A8_H

#include "types.h"
typedef struct {
    s16 x, y, z, pad;
} Vec_8011A8A8;

typedef struct {
    s32 x, y, z, pad;
} Fixed_8011A8A8;

typedef struct {
    u8 flags, pad1, kind;
    u8 pad3[0xA - 3];
    u8 step;
    u8 padB[0xF - 0xB];
    u8 options;
    u8 pad10[0x14 - 0x10];
    Vec_8011A8A8 pos;
    Fixed_8011A8A8 fixed;
    u8 pad2C[0x4E - 0x2C];
    s16 height;
    u8 pad50[0x54 - 0x50];
    Vec_8011A8A8 rot;
    u8 pad5C[0x64 - 0x5C];
    s16 turnStep, turn;
    u8 pad68[0xA7 - 0x68];
    s8 seqCode;
    u8 padA8[0xAC - 0xA8];
    u8 action;
    u8 padAD[0x180 - 0xAD];
    /* The fourth value of each joint is its colour. */
    Vec_8011A8A8 joints[16];
} Actor_8011A8A8;

/* State kept behind the common actor part. */
typedef struct {
    u16 flags;
    s16 pad2;
    s16 timer, shakes;
    s16 power;
    u8 padA[0x50 - 0xA];
    s16 depth;
    u8 x52, x53;
    u8 pad54[0x78 - 0x54];
    s16 delay, called;
} Work_8011A8A8;

typedef struct {
    u8 type, pad1, x2, x3;
    u8 pad4[0xC - 4];
    u8 xC, xD, xE;
    u8 padF[0x38 - 0xF];
    Vec_8011A8A8 pos;
} Effect_8011A8A8;

#endif

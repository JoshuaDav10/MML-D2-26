#ifndef STAGE_BIG_WALKER_8011A9EC_H
#define STAGE_BIG_WALKER_8011A9EC_H

#include "types.h"
typedef struct { s16 x, y, z, color; } WalkerPos_8011A9EC;
typedef struct { s32 x, y, z, w; } WalkerFixed_8011A9EC;
typedef struct { s8 left, top, right, bottom; } WalkerZone_8011A9EC;
typedef struct {
    u16 flags;      /* 0x00 */
    s16 random;     /* 0x02 */
    u8 pad4[0xDC];
    s32 distance;   /* 0xE0 */
    u8 padE4[8];
    u8 playerZone;  /* 0xEC */
    u8 zone;        /* 0xED */
} WalkerWork_8011A9EC;
typedef struct {
    u8 pad0[8];
    u8 mode;        /* 0x08 */
    u8 pad9[0xB];
    WalkerPos_8011A9EC pos;         /* 0x14 */
    WalkerFixed_8011A9EC fixed;     /* 0x1C */
    WalkerPos_8011A9EC oldPos;      /* 0x2C */
    WalkerFixed_8011A9EC oldFixed;  /* 0x34 */
    u8 pad44[0x10];
    WalkerPos_8011A9EC rot;         /* 0x54 */
    WalkerPos_8011A9EC oldRot;      /* 0x5C */
    u8 pad64[0x1C];
    s32 distance;   /* 0x80 */
    u8 pad84[0x20];
    u8 blend;       /* 0xA4 */
    u8 padA5[7];
    u8 anim;        /* 0xAC */
    u8 oldAnim;     /* 0xAD */
    u8 padAE[0xD2];
    WalkerPos_8011A9EC parts[14];   /* 0x180 */
    u8 pad1F0[0x250];
    WalkerWork_8011A9EC work;       /* 0x440 */
} WalkerActor_8011A9EC;

#endif

#ifndef STAGE_WALKER_HITS_8011DA0C_H
#define STAGE_WALKER_HITS_8011DA0C_H

#include "types.h"
typedef struct { s16 x, y, z, color; } WalkerPart_8011DA0C;
typedef struct {
    s32 hit;
    s32 pad4[3];
} WalkerHit_8011DA0C;
typedef struct {
    u16 flags;      /* 0x00 */
    u8 pad2[8];
    s16 headDamage; /* 0x0A */
    u8 padC[4];
    WalkerHit_8011DA0C hits[9]; /* 0x10 */
    u8 padA0[0x4D];
    u8 zone;        /* 0xED */
} WalkerWork_8011DA0C;
typedef struct {
    u8 pad0[2];
    u8 kind;        /* 0x02 */
    u8 pad3[6];
    u8 routine;     /* 0x09 */
    s16 step;       /* 0x0A */
    u8 padC[8];
    s16 pos[4];     /* 0x14 */
    u8 pad1C[0x52];
    s16 life;       /* 0x6E */
    u8 pad70[4];
    s8 weapon;      /* 0x74 */
    u8 pad75[0x3D];
    s16 lifeBefore; /* 0xB2 */
    u8 padB4[0xCC];
    WalkerPart_8011DA0C parts[14]; /* 0x180 */
    u8 pad1F0[0x250];
    WalkerWork_8011DA0C work;      /* 0x440 */
} WalkerActor_8011DA0C;

#endif

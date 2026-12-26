#ifndef STAGE_BOSS_LIFE_8011ED6C_H
#define STAGE_BOSS_LIFE_8011ED6C_H

#include "types.h"
typedef struct {
    s32 kind;
    s32 damage;
} BossHit_8011ED6C;
typedef struct {
    u8 pad0[4];
    BossHit_8011ED6C hits[18]; /* 0x04 */
    u8 pad94[4];
    s16 timer;      /* 0x98 */
    u8 pad9A[0x42];
    u32 said;       /* 0xDC, one bit for each cry already given */
} BossWork_8011ED6C;
typedef struct {
    u8 pad0[9];
    u8 routine;     /* 0x09 */
    u8 step;        /* 0x0A */
    u8 phase;       /* 0x0B */
    u8 padC[8];
    s16 pos[4];     /* 0x14 */
    u8 pad1C[0x52];
    s16 life;       /* 0x6E */
    u8 pad70[0x40];
    s16 maxLife;    /* 0xB0 */
    s16 lifeBefore; /* 0xB2 */
    u8 padB4[0xAA];
    s16 color;      /* 0x15E */
    u8 pad160[0x2E0];
    BossWork_8011ED6C work; /* 0x440 */
} BossActor_8011ED6C;

#endif

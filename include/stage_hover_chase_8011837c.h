#ifndef STAGE_HOVER_CHASE_8011837C_H
#define STAGE_HOVER_CHASE_8011837C_H

#include "types.h"
typedef struct {
    s16 x, y, z, pad;
} ChasePos_8011837C;
typedef struct {
    u16 flags;      /* 0x00 */
    u16 status;     /* 0x02 */
    s16 phase;      /* 0x04 */
    u8 pad6[6];
    u16 delay;      /* 0x0C */
    u8 padE[0x42];
    ChasePos_8011837C target; /* 0x50 */
    u8 pad58[0x20];
    s32 contact;    /* 0x78 */
    u8 pad7C[4];
    u16 lift;       /* 0x80 */
    u8 pad82[6];
    u16 level;      /* 0x88 */
} ChaseWork_8011837C;
typedef struct {
    u8 pad0[0xA];
    u8 step;        /* 0x0A */
    u8 padB[2];
    u8 action;      /* 0x0D */
    u8 padE[6];
    ChasePos_8011837C pos; /* 0x14 */
    u8 pad1C[0x30];
    s16 speed;      /* 0x4C */
    s16 rise;       /* 0x4E */
    u8 pad50[6];
    s16 yaw;        /* 0x56 */
    u8 pad58[0x28];
    u32 distance;   /* 0x80 */
    u8 pad84[0x28];
    u8 anim;        /* 0xAC */
    u8 padAD[0x393];
    ChaseWork_8011837C work; /* 0x440 */
} ChaseActor_8011837C;

#endif

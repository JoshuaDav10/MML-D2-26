#ifndef STAGE_BOSS_START_80119320_H
#define STAGE_BOSS_START_80119320_H

#include "types.h"
typedef struct { s16 x, y, z, color; } BossPart_80119320;
typedef struct { u8 pad0[3]; s8 hold; } BossJoint_80119320;
typedef struct {
    u8 kind;        /* 0x00 */
    u8 pad1;
    u8 routine;     /* 0x02 */
    u8 pad3[3];
    u8 flags;       /* 0x06 */
    u8 pad7[5];
    u8 owner;       /* 0x0C */
    u8 joint;       /* 0x0D */
} BossShield_80119320;
typedef struct {
    s16 flags;      /* 0x00 */
    s16 pad2;
    s32 unk4;       /* 0x04 */
    s32 unk8;       /* 0x08 */
    s32 unkC;       /* 0x0C */
    s32 pad10[2];
    s32 unk18;      /* 0x18 */
    s32 unk1C;      /* 0x1C */
    s32 pad20[2];
    u8 sight[0x2A]; /* 0x28 */
    u8 unk52;       /* 0x52 */
    u8 unk53;       /* 0x53 */
    s32 unk54;      /* 0x54 */
    BossShield_80119320 *shields[4]; /* 0x58 */
    s32 pad68[2];
    s16 unk70;      /* 0x70 */
    u8 unk72;       /* 0x72 */
    u8 unk73;       /* 0x73 */
    s32 *lifeSteps; /* 0x74 */
    s16 unk78;      /* 0x78 */
    s16 unk7A;      /* 0x7A */
    u8 unk7C;       /* 0x7C */
    u8 unk7D;       /* 0x7D */
    u8 unk7E;       /* 0x7E */
    u8 unk7F;       /* 0x7F */
} BossWork_80119320;
typedef struct {
    u8 flags;       /* 0x00 */
    u8 number;      /* 0x01 */
    u8 kind;        /* 0x02 */
    u8 pad3[5];
    u8 mode;        /* 0x08 */
    u8 routine;     /* 0x09 */
    s16 step;       /* 0x0A */
    s32 padC;
    s32 unk10;      /* 0x10 */
    u8 pad14[0x30];
    s32 speedX;     /* 0x44 */
    s32 speedZ;     /* 0x48 */
    u8 pad4C[8];
    s16 pitch;      /* 0x54 */
    s16 yaw;        /* 0x56 */
    s16 roll;       /* 0x58 */
    u8 pad5A[0xA];
    s32 unk64;      /* 0x64 */
    u8 pad68[6];
    s16 life;       /* 0x6E */
    u8 pad70[8];
    s32 unk78;      /* 0x78 */
    u8 pad7C[0x34];
    s16 maxLife;    /* 0xB0 */
    s16 lifeBefore; /* 0xB2 */
    u8 padB4[0x44];
    BossJoint_80119320 joints[24]; /* 0xF8 */
    s32 unk158;     /* 0x158 */
    s32 unk15C;     /* 0x15C */
    u8 pad160[0x20];
    BossPart_80119320 parts[16];   /* 0x180 */
    u8 pad200[0x240];
    BossWork_80119320 work;        /* 0x440 */
} BossActor_80119320;

#endif

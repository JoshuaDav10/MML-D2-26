#ifndef STAGE_WALKER_8010C0A0_H
#define STAGE_WALKER_8010C0A0_H

#include "types.h"
typedef struct {
    s16 x, y, z, pad;
} Vec_8010C0A0;

typedef struct {
    s32 x, y, z, pad;
} Fixed_8010C0A0;

/* One damage area: the hit word is filled in by the collision pass. */
typedef struct {
    s32 hit;
    s32 pad4[3];
} Slot_8010C0A0;

typedef struct {
    u8 pad0[0x1C];
    u16 x, y, z;
} Flame_8010C0A0;

/* State kept behind the common actor part. */
typedef struct {
    u16 flags;
    u16 random;
    u8 pad4[0xA - 4];
    s16 delay;
    Vec_8010C0A0 pos;
    s32 hit;
    u8 pad18[0x40 - 0x18];
    s16 wait;
    u16 turn;
    u8 pad44[0x46 - 0x44];
    s16 armor;
    Vec_8010C0A0 leftPos;
    s32 leftHit[2];
    Vec_8010C0A0 rightPos;
    s32 rightHit[4];
    Fixed_8010C0A0 fixed;
    u8 *leftPart, *rightPart;
    u8 pad88[0x90 - 0x88];
    Slot_8010C0A0 slots[5];
    u8 padE0[0xE8 - 0xE0];
    Flame_8010C0A0 *flames[2];
    s16 soundTimer;
    u16 notices;
    s16 maxArmor;
    u8 padF6[0xF8 - 0xF6];
    s16 health;
} Work_8010C0A0;

typedef struct {
    u8 flags, group, kind;
    u8 pad3[0x9 - 0x3];
    u8 state;
    s16 step;
    u8 padC;
    u8 nextState;
    u8 padE;
    u8 options;
    u8 pad10[0x14 - 0x10];
    Vec_8010C0A0 pos;
    Fixed_8010C0A0 fixed;
    Vec_8010C0A0 prevPos;
    Fixed_8010C0A0 prevFixed;
    s16 moveX, moveY, moveZ;
    u8 pad4A[0x54 - 0x4A];
    Vec_8010C0A0 rot, prevRot;
    u8 pad64[0x6E - 0x64];
    s16 life;
    u8 pad70[0xAC - 0x70];
    u8 action, prevAction;
    u8 padAE[0xB0 - 0xAE];
    s16 maxLife;
    u8 padB2[0x180 - 0xB2];
    Vec_8010C0A0 joints[15];
} Actor_8010C0A0;

typedef struct {
    u8 type, pad1, x2, x3;
    u8 pad4[0xC - 4];
    u8 xC, xD;
    u8 padE[0x38 - 0xE];
    Vec_8010C0A0 pos;
} Effect_8010C0A0;

#endif

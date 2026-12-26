#ifndef STAGE_CHARGE_80106550_H
#define STAGE_CHARGE_80106550_H

#include "types.h"
typedef struct { s16 x, y, z, pad; } Short_80106550;
typedef struct { s32 x, y, z, pad; } Long_80106550;
typedef struct {
    u16 flags;
    u16 pad02;
    s16 timer;
    u16 pad06;
    s16 count;
    u8 pad0A[0x14 - 0xA];
    u32 hit;
    u8 pad18[0x44 - 0x18];
    s16 speed;
} Body_80106550;
typedef struct {
    u8 pad000[0x14];
    Short_80106550 pos;
    Long_80106550 fixed;
    Short_80106550 prevPos;
    Long_80106550 prevFixed;
    u8 pad044[0x348 - 0x44];
    Body_80106550 body;
} Actor_80106550;

#endif

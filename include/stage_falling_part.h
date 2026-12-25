#ifndef STAGE_FALLING_PART_H
#define STAGE_FALLING_PART_H

#include "types.h"

/* Partial layout of a part that drops onto its owner and bounces. */
typedef struct FallingPart {
    u8 flags, x1, x2, x3;
    u8 pad4[0x8 - 0x4];
    u8 routine, step, xA, count;
    u32 xC;
    u8 pad10[0x18 - 0x10];
    s32 matrix[8];
    u16 x38;
    s16 y;
    u8 pad3C[0x44 - 0x3C];
    struct FallingPart *owner;
    union {
        s32 fixed;
        struct { u16 low, high; } part;
    } height;
    s32 fallSpeed;
} FallingPart;

#endif

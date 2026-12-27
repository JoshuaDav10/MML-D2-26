#ifndef STAGE_A3_MENU_H
#define STAGE_A3_MENU_H

#include "types.h"

typedef struct { s16 x, y, z, pad; } A3Pos;
typedef struct {
    u8 kind, b1, b2, model;
    u8 pad04[4];
    u8 count;
    u8 pad09[3];
    u8 pad0C[0xC];
    s32 matrix[8]; /* 0x18: a turning matrix, reached here as whole words */
    A3Pos pos;
    s32 color;
    u8 pad44[0xC];
} A3MenuObj;

#endif

#ifndef STAGE_BACK_8011650C_H
#define STAGE_BACK_8011650C_H

#include "types.h"
typedef struct { s16 x, y, z, pad; } Short_8011650C;
typedef struct { s32 x, y, z, pad; } Long_8011650C;
typedef struct {
    u8 pad00[9];
    u8 step;
    u8 state;
    u8 pad0B[0x14 - 0xB];
    Short_8011650C pos;
    Long_8011650C fixed;
    Short_8011650C prevPos;
    Long_8011650C prevFixed;
    u8 pad44[0x56 - 0x44];
    u16 angle;
    u8 pad58[0xD6 - 0x58];
    u16 heading;
} Actor_8011650C;

#endif

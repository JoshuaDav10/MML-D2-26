#ifndef STAGE_W7_8011D830_H
#define STAGE_W7_8011D830_H

#include "types.h"
typedef struct { s16 x; s16 y; s16 z; s16 pad; } Vec8011D830;
typedef struct { Vec8011D830 pos; u8 pad8[0x10]; } Part8011D830;
typedef struct {
    u8 pad0[8];
    u16 key;
    u8 padA[6];
    u8 trail[8][0x10];
    u8 last[0x20];
    Vec8011D830 pos;
} Work8011D830;
typedef struct {
    u8 pad0;
    u8 group;
    u8 type;
    u8 pad3[0x53];
    s16 angle;
    u8 pad58[0x130 - 0x58];
    Part8011D830 lower[4];
    u8 pad190[0x440 - 0x190];
} Actor8011D830;
typedef struct {
    u8 pad0[0x198];
    Part8011D830 upper[4];
} Upper8011D830;

#endif

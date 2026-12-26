#ifndef STAGE_REPEAT_8011F5A0_H
#define STAGE_REPEAT_8011F5A0_H

#include "types.h"

typedef struct {
    u16 held;
    u16 previous;
    u8 pad04[6];
    s16 count;
    u8 pad0C[4];
    u16 value;
} Repeat_8011F5A0;
typedef struct {
    u8 pad000[0x500];
    Repeat_8011F5A0 input;
} Actor_8011F5A0;

#endif

#ifndef STAGE_DEBRIS_80105830_H
#define STAGE_DEBRIS_80105830_H

#include "types.h"
typedef struct {
    s16 pos[4];
    s16 speed[4];
    u16 angle[4];
    s16 spin[4];
    u8 model;
    u8 pad21[3];
} DebrisPath_80105830;

#endif

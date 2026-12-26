#ifndef STAGE_FIND_OBJECT_H
#define STAGE_FIND_OBJECT_H

#include "types.h"
typedef struct {
    s8 active;
    u8 pad1;
    u8 type;
    u8 pad3;
    u8 kind;
    u8 pad5[0x3BB];
} StageFindObject;

#endif

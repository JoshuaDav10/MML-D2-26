#ifndef STAGE_W6_SLOT_H
#define STAGE_W6_SLOT_H

#include "types.h"
typedef struct W6Slot101A60 {
    u8 flags;
    u8 pad1[3];
    void (*run)(struct W6Slot101A60 *);
    u8 pad8[4];
} W6Slot101A60;

#endif

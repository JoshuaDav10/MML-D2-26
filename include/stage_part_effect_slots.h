#ifndef STAGE_PART_EFFECT_SLOTS_H
#define STAGE_PART_EFFECT_SLOTS_H

#include "types.h"
typedef struct {
    u8 pad00[0x68];
    u8 *effects[4];
} StagePartEffectSlots;

#endif

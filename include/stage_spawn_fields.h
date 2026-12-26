#ifndef STAGE_SPAWN_FIELDS_H
#define STAGE_SPAWN_FIELDS_H

#include "types.h"
typedef struct {
    u8 pad00[0x340];
    u32 unk340, unk344;
    u8 pad348[0xC];
    u32 unk354;
    u8 pad358[0xE];
    u16 unk366;
} SpawnFields;

#endif

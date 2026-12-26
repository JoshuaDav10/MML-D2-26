#ifndef STAGE_ST03_MODEL_SET_H
#define STAGE_ST03_MODEL_SET_H

#include "types.h"
typedef struct { u8 id; u8 pad1[0x13]; } St03ModelEntry;
typedef struct { u32 count; St03ModelEntry *entries; } St03ModelSet;

#endif

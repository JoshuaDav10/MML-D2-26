#ifndef STAGE_EVENT_SLOT_H
#define STAGE_EVENT_SLOT_H

#include "types.h"
/* One 12-byte record of the event table. Only its first word is known. */
typedef struct {
    s32 value;
    s32 unk4;
    s32 unk8;
} EventSlot;

#endif

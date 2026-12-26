#ifndef STAGE_SEQ_SLOT_H
#define STAGE_SEQ_SLOT_H

#include "types.h"
typedef struct {
    s16 handle;
    s8 kind;
    s8 priority;
    u8 sepIndex;
    u8 keep;
    s16 code;
} StageSeqSlot;

#endif

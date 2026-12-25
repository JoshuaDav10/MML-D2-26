#ifndef STAGE_SEQUENCE_WORK_H
#define STAGE_SEQUENCE_WORK_H

#include "types.h"

/* Partial work that replays a sequence of entries, one after a set delay. */
typedef struct {
    u8 pad0[0xC];
    s8 delay;
    s8 timer;
} SequenceWork;

#endif

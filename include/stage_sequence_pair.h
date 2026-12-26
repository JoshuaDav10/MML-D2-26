#ifndef STAGE_SEQUENCE_PAIR_H
#define STAGE_SEQUENCE_PAIR_H

#include "types.h"
typedef struct {
    u8 step;
    s8 current;
    u8 wait;
} SequenceCursor;

/* Two sequences read side by side. */
typedef struct {
    void *data[2];            /* 0x0 */
    SequenceCursor cursor[2]; /* 0x8 */
} SequencePair;

#endif

#ifndef STAGE_BLINK_STATE_H
#define STAGE_BLINK_STATE_H

#include "types.h"
typedef struct {
    s8 *list0;
    s8 *list1;
    u8 value0;
    u8 value0Copy;
    s8 index0;
    u8 value1;
    u8 value1Copy;
    s8 index1;
} StageBlinkState;

#endif

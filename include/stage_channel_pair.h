#ifndef STAGE_CHANNEL_PAIR_H
#define STAGE_CHANNEL_PAIR_H

#include "types.h"

/* Two playback channels and the scripts they run. */
typedef struct {
    s16 step, current, timer;
} Channel;

typedef struct {
    Channel first, second;
    s32 firstScript, secondScript;
} ChannelPair;

#endif

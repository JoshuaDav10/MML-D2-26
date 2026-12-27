#include "common.h"

extern s32 Text_arg_time;

/* Stores the time (in frames) that the next message prints. */
void Text_arg_time_set(s32 frames) {
    Text_arg_time = frames;
}

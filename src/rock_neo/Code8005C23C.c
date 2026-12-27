#include "common.h"

extern s32 Text_arg_count[];

/* Stores the two-digit number that the next message prints. */
void Text_arg_count_set(s32 count) {
    Text_arg_count[0] = count;
}

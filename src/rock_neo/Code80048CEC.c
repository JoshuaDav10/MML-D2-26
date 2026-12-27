#include "common.h"


/* Returns the cell id at an index of the current map grid (pointer at scratchpad 0x48). */
s16 func_80048CEC(s32 index) {
    return (*(s16 **)0x1F800048)[index];
}

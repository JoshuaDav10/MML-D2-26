#include "common.h"


/* Returns the cell id at an index of the current map grid (pointer at scratchpad 0x48). */
s16 Map_cell_id_get(s32 index) {
    return (*(s16 **)0x1F800048)[index];
}

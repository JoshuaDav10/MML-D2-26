#include "common.h"

/* Keep these routines in link order. */
/* Index of the map cell (0x200 units square) under a position in the area's cell grid.
 * Returns 0 outside the grid, which is also the index of the first cell. */
s32 Map_cell_index_get(s16 *pos) {
    u16 width;
    u32 x;
    u32 z;

    x = ((pos[0] + 0x8000) >> 9) - *(u8 *)0x1F800040;
    width = *(u16 *)0x1F800044;
    if (x < width) {
        z = ((pos[2] + 0x8000) >> 9) - *(u8 *)0x1F800041;
        if (z < *(u16 *)0x1F800046) {
            goto found;
        }
    }
    return 0;
found:
    return x + z * width;
}

/* Entry of the area's cell grid under a position, or 0 outside the grid. A positive entry
 * is a map block number and a negative one a floor tile. */
s32 Map_cell_get(s16 *pos) {
    u32 x;
    u32 z;
    u16 width;

    x = ((pos[0] + 0x8000) >> 9) - *(u8 *)0x1F800040;
    width = *(u16 *)0x1F800044;
    if (x < width) {
        z = ((pos[2] + 0x8000) >> 9) - *(u8 *)0x1F800041;
        if (z < *(u16 *)0x1F800046) {
            goto found;
        }
    }
    return 0;
found:
    return *((*(s16 **)0x1F800048 + x) + z * width);
}


#include "common.h"

/* Keep these routines in link order. */
/* Returns the cell id under a position in the map grid of one area of the loaded stage (the first argument is the
 * area number, though it is called layer here), or 0 outside that grid. */
s32 Map_area_cell_get(s32 layer, s16 *pos) {
    extern u8 Map_area_grids[];
    extern u8 D_80164005[];
    extern u8 D_80164006[];
    extern u8 D_80164007[];
    extern u8 D_80164008[];
    u8 width;
    u32 x;
    u32 z;

    layer *= 8;
    x = ((pos[0] + 0x8000) >> 9) - Map_area_grids[layer];
    width = D_80164006[layer];
    if (x < width) {
        z = ((pos[2] + 0x8000) >> 9) - D_80164005[layer];
        if (z < D_80164007[layer]) {
            goto found;
        }
    }
    return 0;
found:
    return *((*(s16 **)&D_80164008[layer] + x) + z * width);
}

/* Returns -1 when a position is outside the current map grid and 0 when it is inside. */
s32 Map_outside_check(s16 *pos) {
    if ((u32)(((pos[0] + 0x8000) >> 9) - *(u8 *)0x1F800040) < *(u16 *)0x1F800044) {
        if ((u32)(((pos[2] + 0x8000) >> 9) - *(u8 *)0x1F800041) < *(u16 *)0x1F800046) {
            goto inside;
        }
    }
    return -1;
inside:
    return 0;
}

/* Returns the low 12 bits of the attribute word of the map cell under a position; 0 when the cell id is not
 * positive. */
s32 Map_cell_attr_get(s16 *pos) {
    typedef struct {
        u16 pad0[3];
        u16 attr;
        u16 pad8[2];
    } Cell_80048E18;
    s32 Map_cell_get();
    s32 cell;

    cell = Map_cell_get(pos);
    if (cell > 0) {
        return (*(Cell_80048E18 **)0x1F80004C)[cell].attr & 0xFFF;
    }
    return 0;
}


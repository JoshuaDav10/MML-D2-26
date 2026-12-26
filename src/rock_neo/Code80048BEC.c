#include "common.h"

/* Keep these routines in link order. */
/* Returns the map cell index under a position, or 0 when it is outside the grid. */
s32 func_80048BEC(s16 *pos) {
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

/* Returns the map cell value under a position, or 0 when it is outside the grid. */
s32 func_80048C60(s16 *pos) {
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


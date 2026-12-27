#include "common.h"

/* Keep these routines in link order. */
/* Map collision: notes at scratchpad 0xFF which way the move was pushed back on X (1 positive, 2 not). If X
 * was already noted it also clears the halfword at scratchpad 0x106. */
void Map_push_x_mark(s16 *push) {
    u8 *flags = (u8 *)0x1F8000FF;

    if (*flags & 3) {
        *(u16 *)0x1F800106 = 0;
    }
    if (*push > 0) {
        *flags = 1;
    } else {
        *flags = 2;
    }
}

/* Map collision: the same for Z (4 positive, 8 not), clearing the halfword at scratchpad 0x10A. */
void Map_push_z_mark(s16 *push) {
    u8 *flags = (u8 *)0x1F8000FF;

    if (*flags & 0xC) {
        *(u16 *)0x1F80010A = 0;
    }
    if (push[2] > 0) {
        *flags = 4;
    } else {
        *flags = 8;
    }
}


#include "common.h"

/* Keep these routines in link order. */
/* Records which side of a surface was touched. */
void func_80050B74(s16 *slope) {
    u8 *flags = (u8 *)0x1F8000FF;

    if (*flags & 3) {
        *(u16 *)0x1F800106 = 0;
    }
    if (*slope > 0) {
        *flags = 1;
    } else {
        *flags = 2;
    }
}

/* Records which side of a surface was touched, for the depth axis. */
void func_80050BB4(s16 *slope) {
    u8 *flags = (u8 *)0x1F8000FF;

    if (*flags & 0xC) {
        *(u16 *)0x1F80010A = 0;
    }
    if (slope[2] > 0) {
        *flags = 4;
    } else {
        *flags = 8;
    }
}


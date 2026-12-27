#include "common.h"

/* Records the direction of a vertical push in the contact byte at 0x1F8000FF: 0x10 and returns 0 when the
   push is toward +y (down); otherwise 0x20 and returns 1. */
s32 Map_push_y_mark(u8 *push)
{
    if (*(s16 *)(push + 0x2) > 0) {
        *(u8 *)0x1F8000FF = 0x10;
        return 0;
    }
    *(u8 *)0x1F8000FF = 0x20;
    return 1;
}

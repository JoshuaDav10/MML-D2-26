#include "common.h"

/* Turns an object's id byte (offset 1) into its class, which says the pool it lives in:
   0 player, 0x10 player shot, 0x20 actor, 0x40 large actor, 0x60 effect, 0x80 small,
   0xC0 event work, 0xE0 the 0x50-byte pool. Ids 0xA0-0xBF count as 0x80. */
s32 func_8002FE74(u32 id)
{
    if (id < 0x20) {
        id = id & 0x10;
    } else {
        id = id & 0xE0;
        if (id == 0xA0) {
            id = 0x80;
        }
    }
    return id;
}

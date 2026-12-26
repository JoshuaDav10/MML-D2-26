#include "common.h"

/* True when either of two state bytes of the actor is set. */
s32 func_8004324C(u8 *actor) {
    if ((*(s8 *)(actor + 0x174) & 0xC0) || *(s8 *)(actor + 0x177) != 0) {
        return 1;
    }
    return 0;
}


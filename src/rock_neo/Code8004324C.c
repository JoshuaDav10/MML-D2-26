#include "common.h"

/* True while the player cannot drop what the arms are doing: an arm is out (bits 0xC0 of byte 0x174)
   or a repeated shot is waiting (byte 0x177). */
s32 func_8004324C(u8 *player) {
    if ((*(s8 *)(player + 0x174) & 0xC0) || *(s8 *)(player + 0x177) != 0) {
        return 1;
    }
    return 0;
}


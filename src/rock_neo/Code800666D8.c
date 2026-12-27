#include "common.h"

extern void (*D_8008FD20[])(void);

/* Mode 1 of the memory card menu, saving: runs the routine for the menu's step (byte 5). Returns 0. */
s32 func_800666D8(s8 *menu) {
    D_8008FD20[menu[0x5]]();
    return 0;
}

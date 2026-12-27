#include "common.h"

extern void (*D_8008FD20[])(void);

/* Mode 2 of the memory card menu, loading: the same code as mode 1, with the same step table; the steps look at the
 * mode. Returns 0. */
s32 func_80066714(s8 *menu) {
    D_8008FD20[menu[0x5]]();
    return 0;
}

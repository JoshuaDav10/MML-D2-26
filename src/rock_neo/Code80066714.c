#include "common.h"

extern void (*Card_menu_step_tbl[])(void);

/* Mode 2 of the memory card menu, loading: the same code as mode 1, with the same step table; the steps look at the
 * mode. Returns 0. */
s32 Card_menu_load_run(s8 *menu) {
    Card_menu_step_tbl[menu[0x5]]();
    return 0;
}

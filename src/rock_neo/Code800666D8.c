#include "common.h"

extern void (*Card_menu_step_tbl[])(void);

/* Mode 1 of the memory card menu, saving: runs the routine for the menu's step (byte 5). Returns 0. */
s32 Card_menu_save_run(s8 *menu) {
    Card_menu_step_tbl[menu[0x5]]();
    return 0;
}

#include "common.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
/* Runs the memory card menu for one frame: stores arg and the pad state in its record and calls the routine
 * of the menu's mode. The caller adds the result to its own step: non-zero once the menu is done. */
void Card_menu_run(s32 arg)
{
    extern u8 Card_menu_work[];
    extern u16 D_80098912[];
    extern s8 D_80098914[];
    extern u16 D_80098918[];
    extern u16 D_8009891A[];
    extern u16 Pad_held;
    extern u16 Pad_pressed;
    extern void (*Card_menu_mode_tbl[])();

    D_80098912[0] = arg;
    D_8009891A[0] = Pad_pressed;
    D_80098918[0] = Pad_held;
    Card_menu_mode_tbl[D_80098914[0]](Card_menu_work);
}

M2C_UNK Card_menu_save_run(void *);
M2C_UNK Card_menu_load_run(void *);
M2C_UNK Card_menu_rows_init();

/* Mode 0 of the memory card menu: sets up the file rows and goes to mode 1 (save) when the caller's arg is non-zero,
 * to mode 2 (load) when it is 0, running that mode's first step at once. */
void Card_menu_init(void *menu) {
    M2C_FIELD(menu, s16 *, 0) = 1;
    if (M2C_FIELD(menu, u16 *, 2) == 0) {
        M2C_FIELD(menu, s8 *, 4) = 2;
        M2C_FIELD(menu, s8 *, 5) = 0;
        M2C_FIELD(menu, s16 *, 6) = 0;
        Card_menu_rows_init();
        Card_menu_load_run(menu);
        return;
    }
    M2C_FIELD(menu, s8 *, 4) = 1;
    M2C_FIELD(menu, s8 *, 5) = 0;
    M2C_FIELD(menu, s16 *, 6) = 0;
    Card_menu_rows_init();
    Card_menu_save_run(menu);
}


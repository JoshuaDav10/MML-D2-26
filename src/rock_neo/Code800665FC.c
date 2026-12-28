#include "common.h"
#include "rock_neo/part_kinds.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
/* Runs the memory card menu for one frame: stores arg and the pad state in its record and calls the routine
 * of the menu's mode. The caller adds the result to its own step: non-zero once the menu is done. */
void Card_menu_run(s32 arg)
{
    extern u8 Card_menu_work[];
    extern u16 Card_menu_kind[];
    extern s8 Card_menu_mode[];
    extern u16 Card_menu_pad_held[];
    extern u16 Card_menu_pad_pressed[];
    extern u16 Pad_held;
    extern u16 Pad_pressed;
    extern void (*Card_menu_mode_tbl[])();

    Card_menu_kind[0] = arg;
    Card_menu_pad_pressed[0] = Pad_pressed;
    Card_menu_pad_held[0] = Pad_held;
    Card_menu_mode_tbl[Card_menu_mode[0]](Card_menu_work);
}

void Card_menu_save_run(void *);
void Card_menu_load_run(void *);
void Card_menu_rows_init();

/* Mode 0 of the memory card menu: sets up the file rows and goes to mode 1 (save) when the caller's arg is non-zero,
 * to mode 2 (load) when it is 0, running that mode's first step at once. */
void Card_menu_init(CARD_MENU *menu) {
    ((CARD_MENU *)menu)->open = 1; /* the menu is running */
    if (menu->save_asked == 0) {
        menu->mode = 2;
        menu->step = 0;
        ((CARD_MENU *)menu)->unk_6 = 0;
        Card_menu_rows_init();
        Card_menu_load_run(menu);
        return;
    }
    menu->mode = 1;
    menu->step = 0;
    ((CARD_MENU *)menu)->unk_6 = 0;
    Card_menu_rows_init();
    Card_menu_save_run(menu);
}


#include "common.h"

extern s16 Card_menu_work;
extern s32 D_80098914;

/* Closes the memory card menu: clears its open flag, mode and step. */
void Card_menu_reset(void) {
    Card_menu_work = 0;
    D_80098914 = 0;
}

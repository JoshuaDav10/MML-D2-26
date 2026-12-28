#include "common.h"

typedef struct { s16 open; u8 pad2[2]; s32 mode; /* 0x4: a byte, with the step after it */ } OBJ66;

/* Mode 3 of the memory card menu: clears the record's open flag, mode and step and reports that the menu is over. */
s32 Card_menu_end(OBJ66 *menu) {
    menu->open = 0;
    menu->mode = 0;
    *(u8 *)&menu->mode = 0;
    return 1;
}

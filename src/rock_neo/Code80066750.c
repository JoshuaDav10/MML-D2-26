#include "common.h"

typedef struct { s16 x0; u8 pad2[2]; s32 x4; } OBJ66;

/* Mode 3 of the memory card menu: clears the record's open flag, mode and step and reports that the menu is over. */
s32 func_80066750(OBJ66 *menu) {
    menu->x0 = 0;
    menu->x4 = 0;
    *(u8 *)&menu->x4 = 0;
    return 1;
}

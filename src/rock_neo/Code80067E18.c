#include "common.h"

extern s32 D_800BE428;
extern s32 D_800BE42C;
extern s32 D_800BE430;
extern s32 D_800BE434;

/* Sets four words at 0x800BE428 to their new-game values (0x3F00, 0x18, 0x80, 0). Their use is unknown. */
void Sce_new_game_words_set(void) {
    D_800BE428 = 0x3F00;
    D_800BE42C = 0x18;
    D_800BE430 = 0x80;
    D_800BE434 = 0;
}

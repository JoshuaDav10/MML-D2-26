#include "common.h"

void Sce_flag_on(s32 id);

/* New game: sets story flag 0x4C0, which is owning weapon 0. */
void Pl_start_weapon_give(void) {
    Sce_flag_on(0x4C0);
}

#include "common.h"
#include "rock_neo/obj_work.h"

extern void (*Effect8A_mode_tbl[])(void);

/* Entry of effect kind 0x8A (a sprite animation): runs the routine for the effect's mode (byte 8). */
void Effect8A_main(EFFECT_WORK *effect) {
    Effect8A_mode_tbl[effect->mode]();
}

#include "common.h"
#include "rock_neo/obj_work.h"

extern void (*Effect81_mode_tbl[])(void);

/* Entry of effect kind 0x81 (a model that grows and darkens): runs the routine for the effect's mode (byte 8). */
void Effect81_main(EFFECT_WORK *effect) {
    Effect81_mode_tbl[effect->mode]();
}

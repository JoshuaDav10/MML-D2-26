#include "common.h"
#include "rock_neo/obj_work.h"

extern void (*Effect84_mode_tbl[])(void);

/* Entry of effect kind 0x84 (a sparkle): runs the routine for the effect's mode (byte 8). */
void Effect84_main(EFFECT_WORK *effect) {
    Effect84_mode_tbl[effect->mode]();
}

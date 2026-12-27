#include "common.h"
#include "rock_neo/obj_work.h"

extern void (*Effect88_mode_tbl[])(void);

/* Entry of effect kind 0x88 (an explosion): runs the routine for the effect's mode (byte 8). */
void Effect88_main(EFFECT_WORK *effect) {
    Effect88_mode_tbl[effect->mode]();
}

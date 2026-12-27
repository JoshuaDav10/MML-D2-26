#include "common.h"
#include "rock_neo/obj_work.h"

extern void (*Effect82_mode_tbl[])(void);

/* Entry of effect kind 0x82 (a short animated sprite): runs the routine for the effect's mode (byte 8). */
void Effect82_main(EFFECT_WORK *effect) {
    Effect82_mode_tbl[effect->mode]();
}

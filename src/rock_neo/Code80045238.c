#include "common.h"
#include "rock_neo/obj_work.h"

extern void (*Effect85_mode_tbl[])(void);

/* Entry of effect kind 0x85 (particles): runs the routine for the effect's mode (byte 8). */
void Effect85_main(EFFECT_WORK *effect) {
    Effect85_mode_tbl[effect->mode]();
}

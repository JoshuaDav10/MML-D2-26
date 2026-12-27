#include "common.h"

extern s8 D_800BBD84[];

/* Lights the blinking mark on the life gauge and leaves it on (value 2; value 1, which sight probes write while they
 * see the player, lasts one draw). */
void Hud_alert_mark_hold(void) {
    D_800BBD84[0] = 2;
}

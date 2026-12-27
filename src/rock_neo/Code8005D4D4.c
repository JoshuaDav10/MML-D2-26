#include "common.h"

extern s8 Hud_alert_mark_state[];

/* Lights the blinking mark on the life gauge and leaves it on (value 2; value 1, which sight probes write while they
 * see the player, lasts one draw). */
void Hud_alert_mark_hold(void) {
    Hud_alert_mark_state[0] = 2;
}

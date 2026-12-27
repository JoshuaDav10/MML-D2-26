#include "common.h"

extern s8 Hud_alert_mark_state;
extern s8 Weapon1_refill_wait;

/* Sets byte 0xC of the life gauge panel to 0: the blinking alert mark is off. */
void Hud_alert_mark_off(void) { Hud_alert_mark_state = 0; }

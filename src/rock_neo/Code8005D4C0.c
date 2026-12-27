#include "common.h"

extern s8 Hud_alert_mark_state;

/* Sets byte 0xC of the life gauge panel to 1: its blinking alert mark shows for one draw. Stage
   code calls it every frame an enemy sees or chases the player. */
void Hud_alert_mark_once(void) { Hud_alert_mark_state = 1; }

#include "common.h"

extern s8 Hud_alert_mark_state;
extern s8 Weapon1_refill_wait;

/* Restarts the wait of the weapon gauge panel before weapon 1's ammo is filled up again. */
void Weapon1_refill_wait_reset(void) { Weapon1_refill_wait = 0; }

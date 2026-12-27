#include "common.h"

extern s8 Hud_alert_mark_state;
extern s8 D_800BBDAB;

/* Restarts the wait of the weapon gauge panel before weapon 1's ammo is filled up again. */
void Weapon1_refill_wait_reset(void) { D_800BBDAB = 0; }

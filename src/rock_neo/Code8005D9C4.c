#include "common.h"

extern u8 Hud_shield_broken[];
void Pl_shield_restore(void);

/* Repairs the life shield and brings it back up if it is down (the Shield Repair item). */
void Pl_shield_repair(void) {
    Hud_shield_broken[0] = 0;
    Pl_shield_restore();
}

#include "common.h"

extern u8 Hud_shield_broken;

/* Returns whether the life shield is broken, whatever the invulnerable timer says. The sub screen asks it before it
 * uses the Shield Repair item. */
u8 Pl_shield_broken_get(void) {
    return Hud_shield_broken;
}

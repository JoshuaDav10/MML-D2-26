#include "common.h"

extern u8 D_800BBD87;

/* Returns whether the life shield is broken, whatever the invulnerable timer says. The sub screen asks it before it
 * uses the Shield Repair item. */
u8 Pl_shield_broken_get(void) {
    return D_800BBD87;
}

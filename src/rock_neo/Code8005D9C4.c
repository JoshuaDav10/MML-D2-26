#include "common.h"

extern u8 D_800BBD87[];
void Pl_shield_restore(void);

/* Repairs the life shield and brings it back up if it is down (the Shield Repair item). */
void Pl_shield_repair(void) {
    D_800BBD87[0] = 0;
    Pl_shield_restore();
}

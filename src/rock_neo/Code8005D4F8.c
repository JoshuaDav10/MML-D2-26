#include "common.h"

extern u8 D_800BBD85[];
extern u8 D_800BBD81;

/* Drops the life shield when it is fully up: the life gauge changes to red over 28 frames (state 2, then 1).
 * While the shield is down, hits take life. */
void Pl_shield_drop(void)
{
    if (D_800BBD85[0] == 0) {
        D_800BBD85[0] = 2;
        D_800BBD81 = 0x1C;
    }
}

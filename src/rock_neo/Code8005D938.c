#include "common.h"

extern u8  D_800BBD87;
extern s16 D_800BBD94;

/* Returns whether the life shield is broken; 0 while the invulnerable timer runs. */
s32 Pl_shield_broken_check(void) {
    if (D_800BBD94 > 0) {
        return 0;
    }
    return D_800BBD87;
}

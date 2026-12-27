#include "common.h"

extern u8  Hud_shield_broken;
extern s16 Pl_invulnerable_timer;

/* Returns whether the life shield is broken; 0 while the invulnerable timer runs. */
s32 Pl_shield_broken_check(void) {
    if (Pl_invulnerable_timer > 0) {
        return 0;
    }
    return Hud_shield_broken;
}

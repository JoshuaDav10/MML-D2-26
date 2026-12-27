#include "common.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
M2C_UNK Pl_shield_drop();
extern s8 Hud_shield_broken;
extern s16 Pl_invulnerable_timer;

/* Breaks the life shield: it goes down and stays down until it is repaired. The player's hit code uses it for strong
 * hits (bit 0x40000000) and when life is 0. Nothing while the invulnerable timer runs. */
void Pl_shield_break(void) {
    if (Pl_invulnerable_timer <= 0) {
        Hud_shield_broken = 1;
        Pl_shield_drop();
    }
}


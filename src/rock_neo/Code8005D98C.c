#include "common.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
M2C_UNK Pl_shield_drop();
extern s8 D_800BBD87;
extern s16 D_800BBD94;

/* Breaks the life shield: it goes down and stays down until it is repaired. The player's hit code uses it for strong
 * hits (bit 0x40000000) and when life is 0. Nothing while the invulnerable timer runs. */
void Pl_shield_break(void) {
    if (D_800BBD94 <= 0) {
        D_800BBD87 = 1;
        Pl_shield_drop();
    }
}


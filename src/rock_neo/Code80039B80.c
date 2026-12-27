#include "common.h"

extern u8 D_800A3960;
extern s32 D_800A396C;

/* Returns the camera's pitch while an aiming view or the far zoom is on (D_800A3960), else 0. Weapon
 * and stage programs use it as the up or down angle of what the player fires.
 *
 * For the match: keep the early return; one result variable costs an extra move. */
s32 func_80039B80(void) {
    if (D_800A3960 == 0) {
        return 0;
    }
    return D_800A396C;
}

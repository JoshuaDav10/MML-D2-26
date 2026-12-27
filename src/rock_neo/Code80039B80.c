#include "common.h"

extern u8 Camera_aim_state;
extern s32 Camera_pitch;

/* Returns the camera's pitch while an aiming view or the far zoom is on (Camera_aim_state), else 0. Weapon
 * and stage programs use it as the up or down angle of what the player fires.
 *
 * For the match: keep the early return; one result variable costs an extra move. */
s32 Camera_aim_pitch(void) {
    if (Camera_aim_state == 0) {
        return 0;
    }
    return Camera_pitch;
}

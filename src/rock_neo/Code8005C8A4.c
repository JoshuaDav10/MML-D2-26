#include "common.h"

/* Keep these routines in link order. */
/* State 0 of the weapon gauge panel: while weapon 1 (the MegaMan Buster) is the one in player byte 0x171, sets its
   ammo back to the maximum each time 17 frames pass, or every frame at bullet level 7. Each shot of weapon 1 starts
   the count again. */
void Weapon1_ammo_refill(void *arg) {
    extern s32 Player_work;
    s32 Weapon_ammo_max_get();
    u8 *panel = arg;
    u8 *player = (u8 *)&Player_work;
    s32 ammo_max;
    s32 delay;

    ammo_max = Weapon_ammo_max_get(player, 1);
    delay = *(s8 *)(player + *(s8 *)(player + 0x171) * 8 + 0x4F5) != 7 ? 0x11 : 0;
    if (*(s8 *)(player + 0x171) == 1) {
        if (*(s16 *)(player + 0x502) == 0) {
            if (ammo_max < 2) {
                return;
            }
        } else if (ammo_max <= 0) {
            return;
        }
        if (++panel[0xF] >= delay) {
            panel[0xF] = 0;
            {
                s32 slot = *(s8 *)(player + 0x171) * 8;
                *(s16 *)(player + slot + 0x4FA) = ammo_max;
            }
        }
    }
}


#include "common.h"

/* Keep these routines in link order. */
/* Retargets the selected weapon slot after the choice has been held long enough. */
void func_8005C8A4(void *arg) {
    extern s32 Player_work;
    s32 Weapon_ammo_max_get();
    u8 *watch = arg;
    u8 *player = (u8 *)&Player_work;
    s32 target;
    s32 limit;

    target = Weapon_ammo_max_get(player, 1);
    limit = *(s8 *)(player + *(s8 *)(player + 0x171) * 8 + 0x4F5) != 7 ? 0x11 : 0;
    if (*(s8 *)(player + 0x171) == 1) {
        if (*(s16 *)(player + 0x502) == 0) {
            if (target < 2) {
                return;
            }
        } else if (target <= 0) {
            return;
        }
        if (++watch[0xF] >= limit) {
            watch[0xF] = 0;
            {
                s32 slot = *(s8 *)(player + 0x171) * 8;
                *(s16 *)(player + slot + 0x4FA) = target;
            }
        }
    }
}


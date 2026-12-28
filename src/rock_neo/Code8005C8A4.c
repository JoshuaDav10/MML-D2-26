#include "common.h"
#include "rock_neo/part_kinds.h"
#include "rock_neo/player_work.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
/* State 0 of the weapon gauge panel: while weapon 1 (the MegaMan Buster) is weapon_left_no, sets its
   ammo back to the maximum each time 17 frames pass, or every frame at bullet level 7. Each shot of weapon 1 starts
   the count again. */
void Weapon1_ammo_refill(WEAPON_GAUGE_PANEL *arg) {
    extern s32 Player_work;
    s32 Weapon_ammo_max_get();
    WEAPON_GAUGE_PANEL *panel = arg;
    PLAYER_WORK *player = (u8 *)&Player_work;
    s32 ammo_max;
    s32 delay;

    ammo_max = Weapon_ammo_max_get(player, 1);
    delay = player->weapon_data[player->weapon_left_no].bullet_level != 7 ? 0x11 : 0;
    if (player->weapon_left_no == 1) {
        if (player->weapon_data[1].ammo == 0) {
            if (ammo_max < 2) {
                return;
            }
        } else if (ammo_max <= 0) {
            return;
        }
        if (++panel->refill_timer >= delay) {
            panel->refill_timer = 0;
            {
                s32 slot = player->weapon_left_no * 8;
                ((PLAYER_WEAPON_ROW *)((u8 *)player + slot))->ammo = ammo_max;
            }
        }
    }
}


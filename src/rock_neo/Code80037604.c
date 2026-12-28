#include "common.h"
#include "rock_neo/part_kinds.h"
#include "rock_neo/player.h"

extern u8 *Weapon_level_tbl[];

/* The most ammo a weapon holds at its current bullet level (column 1 of its level table);
   0x7FFF means unlimited. */
s16 Weapon_ammo_max_get(PL_WORK *player, s32 weapon) {
    u8 *rows = Weapon_level_tbl[weapon];
    s8 level = player->weapon_data[weapon].bullet_level;
    return ((WEAPON_LEVEL *)rows)[level].ammo_max;
}

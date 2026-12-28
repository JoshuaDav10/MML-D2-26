#include "common.h"
#include "rock_neo/part_kinds.h"
#include "rock_neo/player.h"

extern u8 *Weapon_level_tbl[];

/* The range of a weapon at its current distance level (column 2 of its level table). Most shot
   code uses it as the number of frames a shot lasts; weapon 7 uses it as a reach and weapon 10 as
   a speed. */
s16 Weapon_range_get(PL_WORK *player, s32 weapon) {
    u8 *rows = Weapon_level_tbl[weapon];
    s8 level = player->weapon_data[weapon].dist_level;
    return ((WEAPON_LEVEL *)rows)[level].range;
}

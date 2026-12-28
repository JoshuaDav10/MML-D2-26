#include "common.h"
#include "rock_neo/part_kinds.h"
#include "rock_neo/player.h"

extern u8 *Weapon_level_tbl[];

/* The repeat value of a weapon at its current repeat level (column 3 of its level table). The
   player's firing code adds it to the animation frame it waits for before the next shot. */
s16 Weapon_repeat_get(PL_WORK *player, s32 weapon) {
    u8 *rows = Weapon_level_tbl[weapon];
    s8 level = player->weapon_data[weapon].repeat_level;
    return ((WEAPON_LEVEL *)rows)[level].repeat_value;
}

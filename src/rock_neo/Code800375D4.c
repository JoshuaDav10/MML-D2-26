#include "common.h"
#include "rock_neo/player.h"

extern u8 *D_80089EAC[];

/* The attack value of a weapon at its current attack level, from column 0 of its level table
   (D_80089EAC). Shots pass it on in their hit sphere or capsule. */
s16 Weapon_attack_get(PL_WORK *player, s32 weapon) {
    u8 *rows = D_80089EAC[weapon];
    s8 level = player->weapon_data[weapon].attack_level;
    return *(s16 *)(rows + level * 8);
}

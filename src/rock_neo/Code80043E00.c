#include "common.h"

/* Keep these routines in link order. */
/* Spawns a hit effect of the given kind at the actor's position. */
void func_80043E00(u8 *actor, s32 kind) {
    extern u8 *Effect_alloc();
    u8 *child = Effect_alloc();

    if (child != 0) {
        child[0] = 9;
        child[2] = 0x82;
        *(u16 *)(child + 0x1C) = *(u16 *)(actor + 0x14);
        *(u16 *)(child + 0x1E) = *(u16 *)(actor + 0x16);
        *(u16 *)(child + 0x20) = *(u16 *)(actor + 0x18);
        child[3] = 1;
        child[0xC] = kind;
    }
}

/* Draws the shot's trail with the player's weapon colour. */
void func_80043E78(u8 *actor) {
    extern u8 Player_work[];
    extern s32 Weapon_attack_get();
    void Hit_capsule_add();
    s32 width;
    s32 color;

    width = *(u16 *)(actor + 0x98);
    color = Weapon_attack_get(Player_work, 1);
    if (*(s8 *)(actor + 0xC) != 0) {
        Hit_capsule_add(actor + 0x14, width, actor + 0x2C, width, 0x200, 0x6000, actor[1], actor + 0xC4, color | 0x8000000, 0, 0x80);
    } else {
        Hit_capsule_add(actor + 0x14, width, actor + 0x2C, width, 0x200, 0x4000, actor[1], actor + 0xC4, color | 0x8000000, 0, 0x80);
    }
}


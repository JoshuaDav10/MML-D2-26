#include "common.h"
#include "rock_neo/obj_work.h"
#include "rock_neo/shot_kinds.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
/* Spawns effect kind 0x82 (variant 1) where the weapon 1 shot hits; a shot that runs out of range makes
   none. not_object is 0 when the shot touched an object and 1 otherwise; it is stored at 0xC of the effect. */
void Weapon1_hit_effect_spawn(SHOT_WORK *shot, s32 not_object) {
    extern u8 *Effect_alloc();
    EFFECT_WORK *effect = Effect_alloc();

    if (effect != 0) {
        effect->flags = 9;
        effect->kind = 0x82;
        effect->x = (u16)shot->x;
        effect->y = (u16)shot->y;
        effect->z = (u16)shot->z;
        effect->variant = 1;
        effect->xC = not_object;
    }
}

/* Adds the weapon 1 shot's attack for this frame as a capsule from its position to the previous one
   (radius at 0x98). Byte 0xC of the shot picks the value 0x6000 or 0x4000 for the hit list; its
   meaning is not known. */
void Weapon1_shot_hit_add(WEAPON1_WORK *shot) {
    extern u8 Player_work[];
    extern s32 Weapon_attack_get();
    void Hit_capsule_add();
    s32 radius;
    s32 attack;

    radius = (u16)shot->sprite_size;
    attack = Weapon_attack_get(Player_work, 1);
    if (shot->owner != 0) {
        Hit_capsule_add(&shot->x, radius, &shot->prev_x, radius, 0x200, 0x6000, shot->id, &shot->hit_word, attack | 0x8000000, 0, 0x80);
    } else {
        Hit_capsule_add(&shot->x, radius, &shot->prev_x, radius, 0x200, 0x4000, shot->id, &shot->hit_word, attack | 0x8000000, 0, 0x80);
    }
}


#include "common.h"
#include "rock_neo/shot_kinds.h"
#include "rock_neo/obj_work.h"
#include "auto_draft.h"

/* A weapon program's entry, called each frame for its shot: runs the routine for
   the shot's mode (byte 8), then hands the shot to Obj_mover_add, which queues it
   to be tested against the solid objects of the frame. A touch comes back in the
   shot's word at 0x7C. */
void Weapon_shot_run_queued(void *record) {
    extern s32 Weapon2_shot_mode_tbl[];
    void Obj_mover_add();
    u8 *shot = record;

    ((void (*)())Weapon2_shot_mode_tbl[shot[8]])(shot);
    Obj_mover_add(shot);
}

#include "types.h"
extern u8 Player_work[];
void RotMatrixYXZ(void *, void *);
void ScaleMatrix(void *, void *);
void Obj_model_set(void *, s32);
void Sound_call2(s32, void *);
s32 rand(void);
void Weapon2_shot_effect_spawn(WEAPON2_WORK *actor, s32 variant);
void ApplyMatrix(void *, void *, void *);
extern s8 Player_weapon2_repeat_level, Player_weapon2_special_level;
extern u8 Weapon2_shot_box[];
void Homing_slot_free(s32);
s32 Weapon_range_get(void *, s32);
s32 Camera_aim_pitch(void);

typedef struct { s16 x, y, z, pad; } Vec16_800D8854;
typedef struct { s32 x, y, z, pad; } Vec32_800D8854;
typedef struct { u16 lo; s16 hi; } Halves_800D8854;

typedef struct {
    u8 flags, x1, kind, opts;
    u8 pad4[2];
    u8 x6;
    u8 pad7;
    u8 routine;
    u8 pad9[2];
    u8 xB;
    u8 padC;
    s8 aim;
    u8 padE[6];
    Vec16_800D8854 pos;
    Vec32_800D8854 fixed;
    Vec16_800D8854 prevPos;
    Vec32_800D8854 prevFixed;
    s16 speedX, speedY, speedZ;
    u8 pad4A[2];
    s16 accelX, accelY, accelZ;
    u8 pad52[0x64 - 0x52];
    u16 yaw, pitch;
    u8 pad68[0x78 - 0x68];
    u8 *x78;
    s16 x7C;
    u8 pad7E[0x8C - 0x7E];
    u8 matrix[0x20];
    s16 drawX, drawY, drawZ;
    u8 padB2[2];
    u32 color;
    u8 padB8[0xC4 - 0xB8];
    s32 xC4, xC8;
} Shot_800D8854;

/* Turns the aim a little off, by a random even number on each of two axes. */
#define SPREAD_800D8854(mask, half) \
    rot.x += ((rand() & (mask)) - (half)) * 2; \
    rot.y += ((rand() & (mask)) - (half)) * 2

/* First frame of a weapon 2 shot (the Machine Buster). With bit 0x40 of
   `opts` clear it is the player's: the homing slot is given back and the pitch is
   the aiming camera's; with the bit set it was fired by other code with its own
   pitch. Yaw and pitch are then thrown off at random: more at a higher special
   level of the weapon (Player_weapon2_special_level) for the player's, a fixed amount otherwise.
   From repeat level 3 (Player_weapon2_repeat_level) the player's shot is faster. A shot with the
   bit set also starts 1.75 frames of travel ahead. It sets the hit box, the life
   from the distance level, makes the effect and the first attack and starts
   sound 0x120.
   The switch has a `case 2` beside `default`: with only two case values the
   compiler tests them one after the other, and the original has the three-way
   tree (the middle value first).
   The order of the first five statements and of the three stores into `dir`
   is the original's: both show in the order of the instructions. */
void Weapon2_shot_init(Shot_800D8854 *shot) {
    Vec16_800D8854 rot;
    Vec32_800D8854 dir;
    u8 *matrix;

    shot->flags |= 6;
    shot->xC4 = 0;
    shot->xC8 = 0;
    shot->x78 = Weapon2_shot_box;
    shot->x6 |= 0x20;
    if (shot->opts & 0x40) {
        rot.x = shot->pitch;
    } else {
        Homing_slot_free(shot->aim);
        rot.x = Camera_aim_pitch();
    }
    rot.y = shot->yaw & 0xFFF;
    rot.z = 0;
    if (shot->opts & 0x40) {
        SPREAD_800D8854(7, 4);
    } else {
        switch (Player_weapon2_special_level) {
        case 0:
            SPREAD_800D8854(3, 2);
            break;
        case 1:
            SPREAD_800D8854(7, 4);
            break;
        case 2:
        default:
            SPREAD_800D8854(0xF, 8);
            break;
        }
    }
    matrix = shot->matrix;
    RotMatrixYXZ(&rot, matrix);
    dir.y = 0x1000;
    dir.z = 0x1000;
    dir.x = 0x1000;
    ScaleMatrix(matrix, &dir);
    rot.x = 0;
    rot.y = 0;
    rot.z = -0x1000;
    ApplyMatrix(matrix, &rot, &dir);
    if (!(shot->opts & 0x40) && Player_weapon2_repeat_level >= 3) {
        shot->speedX = (u32)(dir.x * 15) >> 1;
        shot->speedY = (u32)(dir.y * 15) >> 1;
        shot->speedZ = (u32)(dir.z * 15) >> 1;
    } else {
        shot->speedX = (u32)(dir.x * 25) >> 2;
        shot->speedY = (u32)(dir.y * 25) >> 2;
        shot->speedZ = (u32)(dir.z * 25) >> 2;
    }
    shot->accelX = 0;
    shot->accelY = 0;
    shot->accelZ = 0;
    shot->x7C = 0;
    if (shot->opts & 0x40) {
        shot->fixed.x += shot->speedX * 0x1C0;
        shot->fixed.y += shot->speedY * 0x1C0;
        shot->fixed.z += shot->speedZ * 0x1C0;
    }
    shot->drawX = shot->pos.x = ((Halves_800D8854 *)&shot->fixed.x)->hi;
    shot->drawY = shot->pos.y = ((Halves_800D8854 *)&shot->fixed.y)->hi;
    shot->drawZ = shot->pos.z = ((Halves_800D8854 *)&shot->fixed.z)->hi;
    shot->prevFixed = shot->fixed;
    shot->prevPos = shot->pos;
    shot->color = 0x02808080;
    Obj_model_set(shot, 0);
    shot->xB = Weapon_range_get(Player_work, 2);
    shot->routine++;
    Weapon2_shot_effect_spawn(shot, 0);
    Weapon2_shot_hit_add(shot);
    Sound_call2(0x120, &shot->pos);
}

typedef struct { s32 x, y, z, w; } Fixed4_800D8C4C;
typedef struct { s16 x, y, z, w; } Short4_800D8C4C;

/* One frame of a weapon 2 shot. A hit (of its own test, or the word at 0x7C
   that a touch with a solid object sets) frees it and makes the end effect. Else it
   keeps the old position, counts down the life at 0xB (freed without an effect
   when that was 0), moves by its velocity and adds its attack. Bit 0x40 of
   byte 3 means the record is from the shot pool, not the player's. */
void Weapon2_shot_fly(WEAPON2_WORK *shot) {
    s32 Shot_hit_check();
    void Shot_free();
    void Pl_shot_free();
    u8 life;

    if (Shot_hit_check(shot, 0) || shot->solid_hit != 0) {
        if (shot->variant & 0x40) {
            Shot_free(shot);
        } else {
            Pl_shot_free(shot);
        }
        Weapon2_shot_effect_spawn(shot, 1);
        return;
    }
    *(Fixed4_800D8C4C *)&shot->prev_x_fixed = *(Fixed4_800D8C4C *)&shot->x_fixed;
    *(Short4_800D8C4C *)&shot->prev_x = *(Short4_800D8C4C *)&shot->x;
    life = shot->range_timer;
    shot->range_timer = life + 0xFF;
    if (life != 0) {
        shot->x_fixed += shot->speed_x << 8;
        shot->y_fixed += shot->speed_y << 8;
        shot->z_fixed += shot->speed_z << 8;
        shot->draw_x = shot->x = M2C_FIELD(shot, u16 *, 0x1E);
        shot->draw_y = shot->y = M2C_FIELD(shot, u16 *, 0x22);
        shot->draw_z = shot->z = M2C_FIELD(shot, u16 *, 0x26);
    } else {
        if (shot->variant & 0x40) {
            Shot_free(shot);
        } else {
            Pl_shot_free(shot);
        }
        return;
    }
    Weapon2_shot_hit_add(shot);
}

extern s8 Player_weapon_left_no;
s32 Weapon_attack_get(void *, s32);
void Hit_capsule_add();

/* Adds this frame's attack of a weapon 2 shot: a capsule of radius 0x20 from
   the position (0x14) to the point as far ahead of it as the old position (0x2C)
   is behind. The value is the weapon's attack, or 0x1000 while the weapon number
   at Player_weapon_left_no is 0. A shot with bit 0x40 of byte 3 uses its own value and hit
   mask; else the mask is 0x6000 when the owner byte at 0xC is not 0 and 0x4000
   when it is. */
void Weapon2_shot_hit_add(WEAPON2_WORK *shot)
{
    s16 ahead[4];
    s32 attack = Weapon_attack_get(Player_work, 2);

    ahead[0] = shot->x * 2 - (u16)shot->prev_x;
    ahead[1] = shot->y * 2 - (u16)shot->prev_y;
    ahead[2] = shot->z * 2 - (u16)shot->prev_z;
    if (Player_weapon_left_no == 0) {
        attack = 0x1000;
    }
    if (shot->variant & 0x40) {
        attack = 0x8000005;
        Hit_capsule_add(ahead, 0x20, &shot->x, 0x20, 0x200, 0xA000, shot->id, &shot->hit_word, attack, 0, 0x80);
    } else if (shot->owner != 0) {
        Hit_capsule_add(ahead, 0x20, &shot->x, 0x20, 0x200, 0x6000, shot->id, &shot->hit_word, attack | 0x8000000, 0, 0x80);
    } else {
        Hit_capsule_add(ahead, 0x20, &shot->x, 0x20, 0x200, 0x4000, shot->id, &shot->hit_word, attack | 0x8000000, 0, 0x80);
    }
}

/* Makes an effect of kind 0x85 at the shot, carrying the shot's velocity and a
   sideways angle (yaw plus or minus a quarter turn, or 0xFFFF for none) picked
   by byte 3 of the shot. `variant` is 0 when the shot is fired and 1 when it
   hits. Probably the ejected casing or the sparks. */
void Weapon2_shot_effect_spawn(WEAPON2_WORK *shot, s32 variant) {
    extern u8 *Effect_alloc();
    EFFECT_WORK *effect = Effect_alloc();

    if (effect != 0) {
        effect->flags = 1;
        effect->kind = 0x85;
        effect->x = shot->x;
        effect->y = shot->y;
        effect->z = shot->z;
        M2C_FIELD(effect, s16 *, 0x30) = shot->speed_x;
        M2C_FIELD(effect, s16 *, 0x32) = shot->speed_y;
        M2C_FIELD(effect, s16 *, 0x34) = shot->speed_z;
        if (shot->variant == 0x40) {
            M2C_FIELD(effect, s32 *, 0x40) = (shot->aim_yaw + 0x400) & 0xFFF;
            effect->variant = variant + 0x10;
        } else if (shot->variant == 0x41) {
            M2C_FIELD(effect, s32 *, 0x40) = (shot->aim_yaw - 0x400) & 0xFFF;
            effect->variant = variant + 0x10;
        } else if (shot->variant == 0x42) {
            M2C_FIELD(effect, s32 *, 0x40) = 0xFFFF;
            effect->variant = variant + 0x10;
        } else {
            M2C_FIELD(effect, s32 *, 0x40) = (shot->aim_yaw + 0x400) & 0xFFF;
            effect->variant = variant;
        }
    }
}


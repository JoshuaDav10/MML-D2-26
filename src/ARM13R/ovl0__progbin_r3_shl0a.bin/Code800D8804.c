#include "common.h"
#include "rock_neo/obj_work.h"
#include "auto_draft.h"

/* A weapon program's entry, called each frame for its shot: runs the routine for
   the shot's mode (byte 8), then hands the shot to Obj_mover_add, which queues it
   to be tested against the solid objects of the frame. A touch comes back in the
   shot's word at 0x7C. */
void Weapon_shot_run_queued(void *record) {
    extern s32 Weapon10_bomb_mode_tbl[];
    void Obj_mover_add();
    u8 *shot = record;

    ((void (*)())Weapon10_bomb_mode_tbl[shot[8]])(shot);
    Obj_mover_add(shot);
}

#include "types.h"
typedef struct { s32 x, y, z, w; } Fixed4_800D8854;
typedef struct { s16 x, y, z, w; } Short4_800D8854;
typedef struct { s32 x, y, z, w; } Vector_800D8854;
typedef struct { s16 m[3][3]; s32 t[3]; } Matrix_800D8854;

/*
 * First frame of a weapon 10 bomb (the Grand Grenade): throws it along its yaw at 0x64, at the
 * camera's pitch less 0x80 (a smaller pitch points higher), with the weapon's range value as its
 * speed and gravity 0x200. The weapon's attack level picks its sprite word and radius; every level
 * has the same. Adds its first attack and plays sound 0x12F.
 */
void Weapon10_bomb_init(SHOT_WORK *shot) {
    void Homing_slot_free();
    s32 Camera_aim_pitch();
    s32 Weapon_range_get();
    void RotMatrixYXZ();
    void ApplyMatrix();
    void Sound_call2();
    extern u8 Player_work[];
    extern u8 Weapon10_bomb_box[];
    extern u16 Weapon10_radius_tbl[];
    extern s32 W_800D8F20[];
    extern s8 D_800B56F4;
    Short4_800D8854 dir;
    Vector_800D8854 vec;
    Matrix_800D8854 matrix;
    s32 speed;
    s32 colour;

    shot->flags |= 0xA;
    shot->enable |= 0x20;
    Homing_slot_free((s8)shot->xD);
    M2C_FIELD(shot, s32 *, 0xC4) = 0;
    M2C_FIELD(shot, s32 *, 0xC8) = 0;
    shot->body_box = Weapon10_bomb_box;
    dir.x = Camera_aim_pitch() - 0x80;
    dir.y = M2C_FIELD(shot, u16 *, 0x64) & 0xFFF;
    dir.z = 0;
    RotMatrixYXZ(&dir, &matrix);
    dir.x = 0;
    dir.y = 0;
    dir.z = -0x1000;
    ApplyMatrix(&matrix, &dir, &vec);
    dir.x = vec.x;
    dir.y = vec.y;
    dir.z = vec.z;
    speed = Weapon_range_get(Player_work, 0xA);
    shot->speed_x = (dir.x * speed) >> 4;
    shot->speed_y = (dir.y * speed) >> 4;
    shot->speed_z = (dir.z * speed) >> 4;
    M2C_FIELD(shot, Short4_800D8854 *, 0xA4) = dir;
    M2C_FIELD(shot, s16 *, 0x4C) = 0;
    M2C_FIELD(shot, s16 *, 0x4E) = 0x200;
    M2C_FIELD(shot, s16 *, 0x50) = 0;
    colour = W_800D8F20[D_800B56F4];
    M2C_FIELD(shot, u32 *, 0x8C) = 0x2C808080;
    M2C_FIELD(shot, u16 *, 0x90) = shot->x = M2C_FIELD(shot, u16 *, 0x1E);
    M2C_FIELD(shot, u16 *, 0x92) = shot->y = M2C_FIELD(shot, u16 *, 0x22);
    M2C_FIELD(shot, u16 *, 0x94) = shot->z = M2C_FIELD(shot, u16 *, 0x26);
    M2C_FIELD(shot, u32 *, 0x88) = colour;
    *(Fixed4_800D8854 *)&shot->prev_x_fixed = *(Fixed4_800D8854 *)&shot->x_fixed;
    *(Short4_800D8854 *)&shot->prev_x = *(Short4_800D8854 *)&shot->x;
    M2C_FIELD(shot, u8 *, 0x96) = 0;
    M2C_FIELD(shot, u8 *, 0x97) = 0;
    M2C_FIELD(shot, u16 *, 0x98) = Weapon10_radius_tbl[D_800B56F4];
    M2C_FIELD(shot, s16 *, 0x7C) = 0;
    shot->xB = 0;
    shot->act = 0;
    shot->mode++;
    Weapon10_bomb_hit_add(shot);
    Sound_call2(0x12F, &shot->x);
}

#include "stage_a3_vec.h"
s32 Shot_hit_check();
void Weapon10_blast_ring_spawn();
void Sound_call2();
void Pl_shot_free();
void Weapon10_bomb_hit_add();

/* One frame of the bomb: blows up with sound 0x130 when it hits an object or the map; else falls
   on, steps the sprite through eight frame byte pairs and hits along its path. */
void Weapon10_bomb_fly(SHOT_WORK *shot)
{
    extern struct { u8 first; u8 second; } Weapon10_frame_uv_tbl[];
    s32 unused[8]; /* the original frame has 32 bytes that nothing uses */
    s32 hit;
    s32 pair_no;

    hit = Shot_hit_check(shot, 0x40);
    if (hit != 0 || M2C_FIELD(shot, s16 *, 0x7C) != 0) {
        /* Both arms are the same call. The original keeps the hit result in a
           register of its own, which this second test of it gives. */
        if (hit == 0x7FFF) {
            Weapon10_blast_ring_spawn(shot);
        } else {
            Weapon10_blast_ring_spawn(shot);
        }
        Sound_call2(0x130, &shot->x);
        Pl_shot_free(shot);
        return;
    }
    *(A3Vec *)&shot->prev_x_fixed = *(A3Vec *)&shot->x_fixed;
    *(A3SVec *)&shot->prev_x = *(A3SVec *)&shot->x;
    shot->speed_y += (u16)shot->accel_y;
    shot->x_fixed += shot->speed_x << 8;
    shot->z_fixed += shot->speed_z << 8;
    shot->y_fixed += shot->speed_y << 8;
    M2C_FIELD(shot, u16 *, 0x90) = shot->x = M2C_FIELD(shot, u16 *, 0x1E);
    M2C_FIELD(shot, u16 *, 0x92) = shot->y = M2C_FIELD(shot, u16 *, 0x22);
    M2C_FIELD(shot, u16 *, 0x94) = shot->z = M2C_FIELD(shot, u16 *, 0x26);
    pair_no = ++shot->xB & 7;
    hit = Weapon10_frame_uv_tbl[pair_no].first;
    M2C_FIELD(shot, u8 *, 0x96) = hit;
    M2C_FIELD(shot, u8 *, 0x97) = Weapon10_frame_uv_tbl[pair_no].second;
    Weapon10_bomb_hit_add(shot);
}

typedef struct { s16 x, y, z, w; } Pos_800D8BE8;

/* Makes the blasts: one at the shot and a ring of 4 around it, or with an attack level above 0
   a different middle one and a wider ring of 8. */
void Weapon10_blast_ring_spawn(SHOT_WORK *shot) {
    extern u8 *Effect_alloc();
    extern s32 rcos();
    extern s32 rsin();
    extern s8 D_800B56F4;
    EFFECT_WORK *effect;
    s32 i;

    if (D_800B56F4 == 0) {
        effect = Effect_alloc();
        if (effect != 0) {
            effect->flags = 5;
            effect->kind = 0x80;
            effect->variant = 2;
            effect->xD = 1;
            effect->xE = 1;
            M2C_FIELD(effect, Pos_800D8BE8 *, 0x38) = *(Pos_800D8BE8 *)&shot->x;
        }
        for (i = 0; i < 4; i++) {
            effect = Effect_alloc();
            if (effect != 0) {
                effect->flags = 5;
                effect->kind = 0x80;
                effect->variant = 2;
                effect->xD = 0;
                effect->xE = 1;
                M2C_FIELD(effect, s16 *, 0x38) = (u16)shot->x + (rcos(i << 10) * 150 >> 12);
                M2C_FIELD(effect, s16 *, 0x3C) = (u16)shot->z + (rsin(i << 10) * 150 >> 12);
                M2C_FIELD(effect, s16 *, 0x3A) = shot->y;
            }
        }
    } else {
        effect = Effect_alloc();
        if (effect != 0) {
            effect->flags = 5;
            effect->kind = 0x80;
            effect->variant = 2;
            effect->xD = 2;
            effect->xE = 1;
            M2C_FIELD(effect, Pos_800D8BE8 *, 0x38) = *(Pos_800D8BE8 *)&shot->x;
        }
        for (i = 0; i < 8; i++) {
            effect = Effect_alloc();
            if (effect != 0) {
                effect->flags = 5;
                effect->kind = 0x80;
                effect->variant = 2;
                effect->xD = 1;
                effect->xE = 1;
                M2C_FIELD(effect, s16 *, 0x38) = (u16)shot->x + (rcos(i << 9) * 250 >> 12);
                M2C_FIELD(effect, s16 *, 0x3C) = (u16)shot->z + (rsin(i << 9) * 250 >> 12);
                M2C_FIELD(effect, s16 *, 0x3A) = shot->y;
            }
        }
    }
}

extern u8 Player_work[];
s32 Weapon_attack_get(void *, s32);
void Hit_capsule_add();

/* Adds the shot's hit capsule from its position back to last frame's, with the radius at 0x98; a
   set byte at 0xC changes the hit group to 0x6000. The attack is read for weapon 1 (the MegaMan
   Buster), although this program takes its range for weapon 10: probably a slip of the original. It
   draws nothing. */
void Weapon10_bomb_hit_add(SHOT_WORK *shot)
{
    s32 radius = M2C_FIELD(shot, u16 *, 0x98);
    s32 attack = Weapon_attack_get(Player_work, 1);

    if ((s8)shot->xC != 0) {
        Hit_capsule_add(&shot->x, radius, &shot->prev_x, radius, 0x200, 0x6000, shot->id, (u8 *)shot + 0xC4, attack | 0x88000000, 0, 0x80);
    } else {
        Hit_capsule_add(&shot->x, radius, &shot->prev_x, radius, 0x200, 0x4000, shot->id, (u8 *)shot + 0xC4, attack | 0x88000000, 0, 0x80);
    }
}


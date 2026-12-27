#include "common.h"
#include "rock_neo/shot_kinds.h"
#include "rock_neo/obj_work.h"
#include "auto_draft.h"

/* Runs one frame of a weapon's player shot: calls the routine that the table
   holds for the shot's mode (byte 8). */
void Weapon_shot_run(u8 *shot) {
    extern void (*Weapon12_shield_mode_tbl[])();

    Weapon12_shield_mode_tbl[shot[8]](shot);
}


typedef struct { s16 vx, vy, vz, pad; } Sv_800D8840;
typedef struct { s32 vx, vy, vz, pad; } Vec_800D8840;
typedef struct { s32 x, y, z, w; } Fix_800D8840;

/* First frame of weapon 12 (the Shield Arm): aims it along the camera's pitch and the player's
   heading, starts it 4 frames of travel ahead of the muzzle, sizes it by the weapon's special
   level, and plays sound 0x134. */
void Weapon12_shield_init(WEAPON12_WORK *shot) {
    extern void Homing_slot_free();
    extern s16 Camera_aim_pitch();
    extern void RotMatrixYXZ();
    extern void ScaleMatrix();
    extern void ApplyMatrix();
    extern void Obj_model_set();
    extern void Weapon12_shield_hit_add();
    extern void Sound_call2();
    extern u8 Player_weapon12_special_level;
    extern u16 Player_heading;
    extern Sv_800D8840 Player_muzzle_pos;
    extern u8 Weapon12_shield_box[];
    extern s32 Weapon12_shield_scale_tbl[];
    Sv_800D8840 dir;
    Sv_800D8840 muzzle;
    Vec_800D8840 vec;
    u8 *matrix;

    shot->body_box = Weapon12_shield_box;
    shot->guard_hit_word = 0;
    M2C_FIELD(shot, s32 *, 0xC0) = 0;
    shot->hit_word = 0;
    M2C_FIELD(shot, s32 *, 0xC8) = 0;
    shot->flags |= 6;
    shot->enable |= 0x20;
    Homing_slot_free(shot->homing_slot);
    shot->special_level = Player_weapon12_special_level;
    dir.vx = Camera_aim_pitch();
    matrix = &shot->draw_matrix[0];
    dir.vy = Player_heading & 0xFFF;
    dir.vz = 0;
    RotMatrixYXZ(&dir, matrix);
    vec.vx = vec.vy = vec.vz = Weapon12_shield_scale_tbl[shot->special_level];
    ScaleMatrix(matrix, &vec);
    dir.vx = 0;
    dir.vy = 0;
    dir.vz = -0x1000;
    ApplyMatrix(matrix, &dir, &vec);
    shot->speed_x = (u32)(vec.vx * 5) >> 1;
    shot->speed_y = (u32)(vec.vy * 5) >> 1;
    shot->speed_z = (u32)(vec.vz * 5) >> 1;
    muzzle = Player_muzzle_pos;
    shot->x_fixed = (muzzle.vx << 16) + (shot->speed_x << 10);
    shot->y_fixed = (muzzle.vy << 16) + (shot->speed_y << 10);
    shot->z_fixed = (muzzle.vz << 16) + (shot->speed_z << 10);
    shot->draw_x = shot->x = M2C_FIELD(shot, s16 *, 0x1E);
    shot->draw_y = shot->y = M2C_FIELD(shot, s16 *, 0x22);
    shot->draw_z = shot->z = M2C_FIELD(shot, s16 *, 0x26);
    *(Fix_800D8840 *)&shot->prev_x_fixed = *(Fix_800D8840 *)&shot->x_fixed;
    *(Sv_800D8840 *)&shot->prev_x = *(Sv_800D8840 *)&shot->x;
    shot->draw_color = 0x2808080;
    Obj_model_set(shot, 0);
    Weapon12_shield_hit_add(shot);
    Sound_call2(0x134, &shot->x);
    shot->mode++;
}

#include "types.h"
typedef struct { s32 x, y, z, w; } Fixed4_800D8A88;
typedef struct { s16 x, y, z, w; } Short4_800D8A88;
typedef struct { s32 x, y, z, w; } Vector_800D8A88;

/*
 * One frame while the shield is held: re-aims it at the muzzle and costs one unit of ammo (0x7FFF is
 * unlimited). The player's byte at 0x44C gets bit 0 while a record of the shot pool is near in front
 * (the main program then makes the player invincible), and bits 0 and 1 when this shot's own hit words
 * show flags 0x0C000000 (bit 1 pushes the player back). Ends with sound 0x135.
 */
void Weapon12_shield_step(WEAPON12_WORK *shot) {
    u8 Weapon_fire_stop_check();
    u8 Weapon12_shot_near_check();
    void Sound_call2();
    void Pl_shot_free();
    s32 Camera_aim_pitch();
    void RotMatrixYXZ();
    void ScaleMatrix();
    void ApplyMatrix();
    void Weapon12_shield_hit_add();
    extern u8 Player_shield_request[];
    extern s16 Player_weapon12_ammo[];
    extern u16 Player_heading;
    extern Short4_800D8A88 Player_muzzle_pos;
    extern s32 Weapon12_shield_scale_tbl[];
    Short4_800D8A88 angle;
    Short4_800D8A88 muzzle;
    Vector_800D8A88 vec;
    u8 *model_part;
    u8 *matrix;
    s16 ammo;

    model_part = (u8 *)shot + 0x88;
    if (Weapon_fire_stop_check(shot) == 0) {
        shot->draw_color = 0x2808080;
        if ((u32)shot->hit_word & 0x0C000000) {
            shot->draw_color = 0x2E0E0E0;
            Player_shield_request[0] |= 3;
        } else if (Weapon12_shot_near_check(shot) != 0) {
            Player_shield_request[0] |= 1;
        }
        ammo = Player_weapon12_ammo[0];
        if (ammo != 0) {
            goto running;
        }
    }
    Sound_call2(0x135, &shot->x);
    Pl_shot_free(shot);
    return;
running:
    if (ammo != 0x7FFF) {
        Player_weapon12_ammo[0] = ammo - 1;
    }
    matrix = &shot->draw_matrix[0];
    angle.x = Camera_aim_pitch();
    angle.y = Player_heading & 0xFFF;
    angle.z = 0;
    RotMatrixYXZ(&angle, matrix);
    vec.x = vec.y = vec.z = Weapon12_shield_scale_tbl[shot->special_level];
    ScaleMatrix(matrix, &vec);
    angle.x = 0;
    angle.y = 0;
    angle.z = -0x1000;
    ApplyMatrix(matrix, &angle, &vec);
    shot->speed_x = (u32)(vec.x * 5) >> 1;
    shot->speed_y = (u32)(vec.y * 5) >> 1;
    shot->speed_z = (u32)(vec.z * 5) >> 1;
    muzzle = Player_muzzle_pos;
    shot->x_fixed = (muzzle.x << 16) + (shot->speed_x << 10);
    shot->y_fixed = (muzzle.y << 16) + (shot->speed_y << 10);
    shot->z_fixed = (muzzle.z << 16) + (shot->speed_z << 10);
    *(u16 *)(model_part + 0x24) = shot->x = M2C_FIELD(shot, u16 *, 0x1E);
    *(u16 *)(model_part + 0x26) = shot->y = M2C_FIELD(shot, u16 *, 0x22);
    *(u16 *)(model_part + 0x28) = shot->z = M2C_FIELD(shot, u16 *, 0x26);
    *(Fixed4_800D8A88 *)&shot->prev_x_fixed = *(Fixed4_800D8A88 *)&shot->x_fixed;
    *(Short4_800D8A88 *)&shot->prev_x = *(Short4_800D8A88 *)&shot->x;
    Weapon12_shield_hit_add(shot);
}

/*
 * Whether a held weapon must stop: 0 while the key of the weapon at 0x170 is down and an arm of the
 * player is still busy firing, else 1.
 */
s32 Weapon_fire_stop_check(void) {
    s32 Pl_arm_busy_check();
    extern u8 Player_work[];
    extern u16 Player_keys_held;
    extern u16 Player_key_weapon_right;

    if ((Player_keys_held & Player_key_weapon_right) && Pl_arm_busy_check(Player_work) != 0) {
        return 0;
    }
    return 1;
}

void Hit_sphere_add();

/* Adds two hit spheres at one point 4 frames of travel ahead: one in group 0 with attack value 1 and
   one in group 0x4000, sized by the byte at 0xF; then clears the hit words. It draws nothing. */
void Weapon12_shield_hit_add(WEAPON12_WORK *shot)
{
    extern s32 Weapon12_shield_radius_tbl[];
    s16 point[4];

    point[0] = (shot->x_fixed + (shot->speed_x << 10)) >> 16;
    point[1] = (shot->y_fixed + (shot->speed_y << 10)) >> 16;
    point[2] = (shot->z_fixed + (shot->speed_z << 10)) >> 16;
    Hit_sphere_add(point, Weapon12_shield_radius_tbl[shot->special_level], 0, 0, shot->id, &shot->hit_word, 0x2000001, 0, 0x80);
    Hit_sphere_add(point, Weapon12_shield_radius_tbl[shot->special_level], 0, 0x4000, shot->id, &shot->guard_hit_word, 0x28000001, 0, 0x80);
    shot->guard_hit_word = 0;
    M2C_FIELD(shot, s32 *, 0xC0) = 0;
    shot->hit_word = 0;
    M2C_FIELD(shot, s32 *, 0xC8) = 0;
}

typedef struct { s16 vx, vy, vz, pad; } Sv_800D8E8C;
typedef struct { s32 vx, vy, vz, pad; } Vec_800D8E8C;
typedef struct { s8 active; u8 pad1[0x13]; Sv_800D8E8C pos; u8 pad1C[0xF0]; } Object_800D8E8C;

/* 1 if a live record of Shot_pool is within 1000 units of the player and inside an arc around the
   player's heading; the byte at 0xF sets how wide the arc is. */
s32 Weapon12_shot_near_check(WEAPON12_WORK *shot) {
    extern Object_800D8E8C Shot_pool[];
    extern Sv_800D8E8C Player_pos;
    extern Sv_800D8E8C Player_pitch;
    extern s32 Weapon12_shield_arc_tbl[];
    extern s32 ratan2();
    Sv_800D8E8C player_pos;
    Sv_800D8E8C player_rot;
    Sv_800D8E8C other_pos;
    Vec_800D8E8C delta;
    Object_800D8E8C *object;
    s32 half_arc;
    u32 i;
    u32 angle;
    u32 high;
    u32 low;

    player_pos = Player_pos;
    player_rot = Player_pitch;
    half_arc = Weapon12_shield_arc_tbl[shot->special_level];
    for (i = 0; i < 0x20; i++) {
        object = &Shot_pool[i];
        if (object->active == 0) {
            continue;
        }
        other_pos = object->pos;
        delta.vx = player_pos.vx - other_pos.vx;
        if ((u32)(delta.vx + 2000) > 4000) {
            continue;
        }
        delta.vy = player_pos.vy - other_pos.vy;
        if ((u32)(delta.vy + 2000) > 4000) {
            continue;
        }
        delta.vz = player_pos.vz - other_pos.vz;
        if ((u32)(delta.vz + 2000) > 4000) {
            continue;
        }
        if ((u32)(delta.vx * delta.vx + delta.vy * delta.vy + delta.vz * delta.vz) > 999999) {
            continue;
        }
        angle = ratan2(delta.vx, delta.vz) & 0xFFF;
        high = (player_rot.vy + half_arc) & 0xFFF;
        if (high < player_rot.vy || player_rot.vy < (low = (player_rot.vy - half_arc) & 0xFFF)) {
            if (angle < high || ((player_rot.vy - half_arc) & 0xFFF) < angle) {
                return 1;
            }
        } else {
            if (angle < high && low < angle) {
                return 1;
            }
        }
    }
    return 0;
}


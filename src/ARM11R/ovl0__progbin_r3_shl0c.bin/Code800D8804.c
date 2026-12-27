#include "common.h"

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
void Weapon12_shield_init(u8 *shot) {
    extern void Homing_slot_free();
    extern s16 Camera_aim_pitch();
    extern void RotMatrixYXZ();
    extern void ScaleMatrix();
    extern void ApplyMatrix();
    extern void Obj_model_set();
    extern void Weapon12_shield_hit_add();
    extern void Sound_call2();
    extern u8 D_800B5708;
    extern u16 Player_heading;
    extern Sv_800D8840 D_800B5578;
    extern u8 Weapon12_shield_box[];
    extern s32 Weapon12_shield_scale_tbl[];
    Sv_800D8840 dir;
    Sv_800D8840 muzzle;
    Vec_800D8840 vec;
    u8 *matrix;

    *(u8 **)(shot + 0x78) = Weapon12_shield_box;
    *(s32 *)(shot + 0xBC) = 0;
    *(s32 *)(shot + 0xC0) = 0;
    *(s32 *)(shot + 0xC4) = 0;
    *(s32 *)(shot + 0xC8) = 0;
    shot[0] |= 6;
    shot[6] |= 0x20;
    Homing_slot_free(*(s8 *)(shot + 0xD));
    shot[0xF] = D_800B5708;
    dir.vx = Camera_aim_pitch();
    matrix = shot + 0x8C;
    dir.vy = Player_heading & 0xFFF;
    dir.vz = 0;
    RotMatrixYXZ(&dir, matrix);
    vec.vx = vec.vy = vec.vz = Weapon12_shield_scale_tbl[*(s8 *)(shot + 0xF)];
    ScaleMatrix(matrix, &vec);
    dir.vx = 0;
    dir.vy = 0;
    dir.vz = -0x1000;
    ApplyMatrix(matrix, &dir, &vec);
    *(s16 *)(shot + 0x44) = (u32)(vec.vx * 5) >> 1;
    *(s16 *)(shot + 0x46) = (u32)(vec.vy * 5) >> 1;
    *(s16 *)(shot + 0x48) = (u32)(vec.vz * 5) >> 1;
    muzzle = D_800B5578;
    *(s32 *)(shot + 0x1C) = (muzzle.vx << 16) + (*(s16 *)(shot + 0x44) << 10);
    *(s32 *)(shot + 0x20) = (muzzle.vy << 16) + (*(s16 *)(shot + 0x46) << 10);
    *(s32 *)(shot + 0x24) = (muzzle.vz << 16) + (*(s16 *)(shot + 0x48) << 10);
    *(s16 *)(shot + 0xAC) = *(s16 *)(shot + 0x14) = *(s16 *)(shot + 0x1E);
    *(s16 *)(shot + 0xAE) = *(s16 *)(shot + 0x16) = *(s16 *)(shot + 0x22);
    *(s16 *)(shot + 0xB0) = *(s16 *)(shot + 0x18) = *(s16 *)(shot + 0x26);
    *(Fix_800D8840 *)(shot + 0x34) = *(Fix_800D8840 *)(shot + 0x1C);
    *(Sv_800D8840 *)(shot + 0x2C) = *(Sv_800D8840 *)(shot + 0x14);
    *(s32 *)(shot + 0xB4) = 0x2808080;
    Obj_model_set(shot, 0);
    Weapon12_shield_hit_add(shot);
    Sound_call2(0x134, shot + 0x14);
    shot[8]++;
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
void Weapon12_shield_step(u8 *shot) {
    u8 Weapon_fire_stop_check();
    u8 Weapon12_shot_near_check();
    void Sound_call2();
    void Pl_shot_free();
    s32 Camera_aim_pitch();
    void RotMatrixYXZ();
    void ScaleMatrix();
    void ApplyMatrix();
    void Weapon12_shield_hit_add();
    extern u8 D_800B55FC[];
    extern s16 D_800B570A[];
    extern u16 Player_heading;
    extern Short4_800D8A88 D_800B5578;
    extern s32 Weapon12_shield_scale_tbl[];
    Short4_800D8A88 angle;
    Short4_800D8A88 muzzle;
    Vector_800D8A88 vec;
    u8 *model_part;
    u8 *matrix;
    s16 ammo;

    model_part = shot + 0x88;
    if (Weapon_fire_stop_check(shot) == 0) {
        *(u32 *)(shot + 0xB4) = 0x2808080;
        if (*(u32 *)(shot + 0xC4) & 0x0C000000) {
            *(u32 *)(shot + 0xB4) = 0x2E0E0E0;
            D_800B55FC[0] |= 3;
        } else if (Weapon12_shot_near_check(shot) != 0) {
            D_800B55FC[0] |= 1;
        }
        ammo = D_800B570A[0];
        if (ammo != 0) {
            goto running;
        }
    }
    Sound_call2(0x135, shot + 0x14);
    Pl_shot_free(shot);
    return;
running:
    if (ammo != 0x7FFF) {
        D_800B570A[0] = ammo - 1;
    }
    matrix = shot + 0x8C;
    angle.x = Camera_aim_pitch();
    angle.y = Player_heading & 0xFFF;
    angle.z = 0;
    RotMatrixYXZ(&angle, matrix);
    vec.x = vec.y = vec.z = Weapon12_shield_scale_tbl[*(s8 *)(shot + 0xF)];
    ScaleMatrix(matrix, &vec);
    angle.x = 0;
    angle.y = 0;
    angle.z = -0x1000;
    ApplyMatrix(matrix, &angle, &vec);
    *(u16 *)(shot + 0x44) = (u32)(vec.x * 5) >> 1;
    *(u16 *)(shot + 0x46) = (u32)(vec.y * 5) >> 1;
    *(u16 *)(shot + 0x48) = (u32)(vec.z * 5) >> 1;
    muzzle = D_800B5578;
    *(s32 *)(shot + 0x1C) = (muzzle.x << 16) + (*(s16 *)(shot + 0x44) << 10);
    *(s32 *)(shot + 0x20) = (muzzle.y << 16) + (*(s16 *)(shot + 0x46) << 10);
    *(s32 *)(shot + 0x24) = (muzzle.z << 16) + (*(s16 *)(shot + 0x48) << 10);
    *(u16 *)(model_part + 0x24) = *(u16 *)(shot + 0x14) = *(u16 *)(shot + 0x1E);
    *(u16 *)(model_part + 0x26) = *(u16 *)(shot + 0x16) = *(u16 *)(shot + 0x22);
    *(u16 *)(model_part + 0x28) = *(u16 *)(shot + 0x18) = *(u16 *)(shot + 0x26);
    *(Fixed4_800D8A88 *)(shot + 0x34) = *(Fixed4_800D8A88 *)(shot + 0x1C);
    *(Short4_800D8A88 *)(shot + 0x2C) = *(Short4_800D8A88 *)(shot + 0x14);
    Weapon12_shield_hit_add(shot);
}

/*
 * Whether a held weapon must stop: 0 while the key of the weapon at 0x170 is down and an arm of the
 * player is still busy firing, else 1.
 */
s32 Weapon_fire_stop_check(void) {
    s32 Pl_arm_busy_check();
    extern u8 Player_work[];
    extern u16 D_800B52CC;
    extern u16 D_800B52EC;

    if ((D_800B52CC & D_800B52EC) && Pl_arm_busy_check(Player_work) != 0) {
        return 0;
    }
    return 1;
}

void Hit_sphere_add();

/* Adds two hit spheres at one point 4 frames of travel ahead: one in group 0 with attack value 1 and
   one in group 0x4000, sized by the byte at 0xF; then clears the hit words. It draws nothing. */
void Weapon12_shield_hit_add(u8 *shot)
{
    extern s32 Weapon12_shield_radius_tbl[];
    s16 point[4];

    point[0] = (*(s32 *)(shot + 0x1C) + (*(s16 *)(shot + 0x44) << 10)) >> 16;
    point[1] = (*(s32 *)(shot + 0x20) + (*(s16 *)(shot + 0x46) << 10)) >> 16;
    point[2] = (*(s32 *)(shot + 0x24) + (*(s16 *)(shot + 0x48) << 10)) >> 16;
    Hit_sphere_add(point, Weapon12_shield_radius_tbl[*(s8 *)(shot + 0xF)], 0, 0, shot[1], shot + 0xC4, 0x2000001, 0, 0x80);
    Hit_sphere_add(point, Weapon12_shield_radius_tbl[*(s8 *)(shot + 0xF)], 0, 0x4000, shot[1], shot + 0xBC, 0x28000001, 0, 0x80);
    *(s32 *)(shot + 0xBC) = 0;
    *(s32 *)(shot + 0xC0) = 0;
    *(s32 *)(shot + 0xC4) = 0;
    *(s32 *)(shot + 0xC8) = 0;
}

typedef struct { s16 vx, vy, vz, pad; } Sv_800D8E8C;
typedef struct { s32 vx, vy, vz, pad; } Vec_800D8E8C;
typedef struct { s8 active; u8 pad1[0x13]; Sv_800D8E8C pos; u8 pad1C[0xF0]; } Object_800D8E8C;

/* 1 if a live record of Shot_pool is within 1000 units of the player and inside an arc around the
   player's heading; the byte at 0xF sets how wide the arc is. */
s32 Weapon12_shot_near_check(u8 *shot) {
    extern Object_800D8E8C Shot_pool[];
    extern Sv_800D8E8C Player_pos;
    extern Sv_800D8E8C D_800B5204;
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
    player_rot = D_800B5204;
    half_arc = Weapon12_shield_arc_tbl[*(s8 *)(shot + 0xF)];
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


#include "common.h"
#include "rock_neo/obj_work.h"
#include "auto_draft.h"

/* A weapon program's entry, called each frame for its shot: runs the routine for
   the shot's mode (byte 8), then hands the shot to Obj_mover_add, which queues it
   to be tested against the solid objects of the frame. A touch comes back in the
   shot's word at 0x7C. */
void Weapon_shot_run_queued(void *record) {
    extern s32 Weapon3_shot_mode_tbl[];
    void Obj_mover_add();
    u8 *shot = record;

    ((void (*)())Weapon3_shot_mode_tbl[shot[8]])(shot);
    Obj_mover_add(shot);
}

#include "types.h"
typedef struct { s32 x, y, z, w; } Fixed4_800D8854;
typedef struct { s16 x, y, z, w; } Short4_800D8854;
typedef struct { s32 x, y, z, w; } Vector_800D8854;
typedef struct { s16 m[3][3]; s32 t[3]; } Matrix_800D8854;

/* First frame of a weapon 3 shot (the Powered Buster): it points along the
   aiming camera's pitch and the yaw at 0x64, starts at rest and keeps half the
   unit direction as its acceleration. It sets the hit box, the sprite and the
   attack radius (by the weapon's attack level, D_800B56BC), gives back the
   homing slot and starts sound 0x122. */
void Weapon3_shot_init(SHOT_WORK *shot) {
    void Homing_slot_free();
    s32 Camera_aim_pitch();
    void RotMatrixYXZ();
    void ApplyMatrix();
    void Sound_call2();
    extern u8 Weapon3_shot_box[];
    extern u8 Weapon3_radius_tbl[];
    extern s8 D_800B56BC;
    Short4_800D8854 dir;
    Short4_800D8854 angle;
    Vector_800D8854 aimed;
    Matrix_800D8854 matrix;

    shot->flags |= 2;
    shot->enable |= 0x20;
    Homing_slot_free((s8)shot->xD);
    M2C_FIELD(shot, s32 *, 0xC4) = 0;
    M2C_FIELD(shot, s32 *, 0xC8) = 0;
    shot->body_box = Weapon3_shot_box;
    angle.x = Camera_aim_pitch();
    angle.y = M2C_FIELD(shot, u16 *, 0x64) & 0xFFF;
    angle.z = 0;
    RotMatrixYXZ(&angle, &matrix);
    dir.x = 0;
    dir.y = 0;
    dir.z = -0x1000;
    ApplyMatrix(&matrix, &dir, &aimed);
    dir.x = aimed.x;
    dir.y = aimed.y;
    dir.z = aimed.z;
    shot->speed_x = 0;
    shot->speed_y = 0;
    shot->speed_z = 0;
    M2C_FIELD(shot, Short4_800D8854 *, 0xA4) = dir;
    shot->accel_x = dir.x / 2;
    shot->accel_y = dir.y / 2;
    shot->accel_z = dir.z / 2;
    M2C_FIELD(shot, u32 *, 0x88) = 0x3D08000E;
    M2C_FIELD(shot, u32 *, 0x8C) = 0x2C808080;
    M2C_FIELD(shot, u16 *, 0x90) = shot->x = M2C_FIELD(shot, u16 *, 0x1E);
    M2C_FIELD(shot, u16 *, 0x92) = shot->y = M2C_FIELD(shot, u16 *, 0x22);
    M2C_FIELD(shot, u16 *, 0x94) = shot->z = M2C_FIELD(shot, u16 *, 0x26);
    *(Fixed4_800D8854 *)&shot->prev_x_fixed = *(Fixed4_800D8854 *)&shot->x_fixed;
    *(Short4_800D8854 *)&shot->prev_x = *(Short4_800D8854 *)&shot->x;
    M2C_FIELD(shot, u8 *, 0x96) = 0x80;
    M2C_FIELD(shot, u8 *, 0x97) = 0x80;
    M2C_FIELD(shot, u16 *, 0x98) = Weapon3_radius_tbl[D_800B56BC];
    M2C_FIELD(shot, s16 *, 0x7C) = 0;
    shot->xB = 0;
    shot->act = 0;
    shot->mode++;
    if (shot->step != 0) {
        M2C_FIELD(shot, u16 *, 0x32) = M2C_FIELD(shot, u16 *, 0x1A) = 0x6208;
    } else {
        M2C_FIELD(shot, u16 *, 0x32) = M2C_FIELD(shot, u16 *, 0x1A) = 0x4208;
    }
    Weapon3_shot_hit_add(shot);
    Sound_call2(0x122, &shot->x);
}

#include "stage_a3_vec.h"
extern u8 Player_work[];
s32 Shot_hit_check();
s32 Weapon_range_get(void *, s32);
void Pl_shot_free();
void Swing_Camera2();
void Weapon3_blast_spawn();
void Weapon_puff_spawn();

/* One frame of a weapon 3 shot. On a hit (block damage 0x20) it makes a blast,
   shakes the camera and is freed. Else it speeds up for its first 15 frames,
   flickers between two sprite frames, moves, adds its attack and leaves a puff
   on every other frame. It is freed without a blast when its age reaches the
   range from the distance level. */
void Weapon3_shot_fly(SHOT_WORK *shot)
{
    s32 unused[8]; /* the original frame has 32 bytes that nothing uses */
    u8 age;

    if (Shot_hit_check(shot, 0x20) || M2C_FIELD(shot, s16 *, 0x7C) != 0) {
        Weapon3_blast_spawn(shot);
        Swing_Camera2(0x14, 0x64, 0xFA0, &shot->x);
        Pl_shot_free(shot);
        return;
    }
    *(A3Vec *)&shot->prev_x_fixed = *(A3Vec *)&shot->x_fixed;
    *(A3SVec *)&shot->prev_x = *(A3SVec *)&shot->x;
    if (shot->xB < 0xF) {
        shot->speed_x += (u16)shot->accel_x;
        shot->speed_y += (u16)shot->accel_y;
        shot->speed_z += (u16)shot->accel_z;
    }
    age = shot->xB;
    shot->xB = age + 1;
    if (age < Weapon_range_get(Player_work, 3)) {
        if (shot->xB & 1) {
            M2C_FIELD(shot, u8 *, 0x96) = 0xA0;
            M2C_FIELD(shot, u8 *, 0x97) = 0x60;
        } else {
            M2C_FIELD(shot, u8 *, 0x96) = 0x80;
            M2C_FIELD(shot, u8 *, 0x97) = 0x80;
        }
        shot->x_fixed += shot->speed_x << 8;
        shot->y_fixed += shot->speed_y << 8;
        shot->z_fixed += shot->speed_z << 8;
        M2C_FIELD(shot, s32 *, 0x8C) = 0x2C808080;
        M2C_FIELD(shot, u16 *, 0x90) = shot->x = M2C_FIELD(shot, u16 *, 0x1E);
        M2C_FIELD(shot, u16 *, 0x92) = shot->y = M2C_FIELD(shot, u16 *, 0x22);
        M2C_FIELD(shot, u16 *, 0x94) = shot->z = M2C_FIELD(shot, u16 *, 0x26);
    } else {
        Pl_shot_free(shot);
        return;
    }
    Weapon3_shot_hit_add(shot);
    if (shot->xB & 1) {
        Weapon_puff_spawn(shot);
    }
}

typedef struct { s16 x, y, z, w; } Pos_800D8C6C;

/* Makes a blast effect (kind 0x80, variant 2, set to attack) at the shot's
   position; the weapon's attack level (D_800B56BC) picks from Weapon3_blast_row_tbl the
   byte at 0xD, the row of the blast's size and attack in the main program. */
void Weapon3_blast_spawn(SHOT_WORK *shot) {
    extern u8 *Effect_alloc();
    extern s8 D_800B56BC;
    extern u8 Weapon3_blast_row_tbl[];
    EFFECT_WORK *blast = Effect_alloc();

    if (blast != 0) {
        blast->flags = 5;
        blast->kind = 0x80;
        blast->variant = 2;
        blast->xD = Weapon3_blast_row_tbl[D_800B56BC];
        blast->xE = 1;
        M2C_FIELD(blast, Pos_800D8C6C *, 0x38) = *(Pos_800D8C6C *)&shot->x;
    }
}

/* Makes an effect of kind 0x83, variant 1 (a puff) at the object's position. */
void Weapon_puff_spawn(u8 *shot) {
    u8 *Effect_alloc();
    EFFECT_WORK *puff = Effect_alloc();

    if (puff != 0) {
        puff->flags = 1;
        puff->kind = 0x83;
        puff->variant = 1;
        M2C_FIELD(puff, u16 *, 0x1C) = *(u16 *)(shot + 0x14);
        M2C_FIELD(puff, u16 *, 0x1E) = *(u16 *)(shot + 0x16);
        M2C_FIELD(puff, u16 *, 0x20) = *(u16 *)(shot + 0x18);
    }
}

s32 Weapon_attack_get(void *, s32);
void Hit_capsule_add();

/* Adds this frame's attack of the shot: a capsule from the position (0x14) to
   the old position (0x2C) with the radius kept at 0x98 and the weapon's attack
   value. The hit mask is 0x6000 when the owner byte at 0xC is not 0 and 0x4000
   when it is. */
void Weapon3_shot_hit_add(SHOT_WORK *shot)
{
    s32 radius = M2C_FIELD(shot, u16 *, 0x98);
    s32 attack = Weapon_attack_get(Player_work, 3);

    if ((s8)shot->xC != 0) {
        Hit_capsule_add(&shot->x, radius, &shot->prev_x, radius, 0x200, 0x6000, shot->id, (u8 *)shot + 0xC4, attack | 0x88000000, 0, 0x80);
    } else {
        Hit_capsule_add(&shot->x, radius, &shot->prev_x, radius, 0x200, 0x4000, shot->id, (u8 *)shot + 0xC4, attack | 0x88000000, 0, 0x80);
    }
}


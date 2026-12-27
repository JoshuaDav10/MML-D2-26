#include "common.h"
#include "rock_neo/obj_work.h"
#include "auto_draft.h"

/* A weapon program's entry, called each frame for its shot: runs the routine for
   the shot's mode (byte 8), then hands the shot to Obj_mover_add, which queues it
   to be tested against the solid objects of the frame. A touch comes back in the
   shot's word at 0x7C. */
void Weapon_shot_run_queued(void *record) {
    extern s32 Weapon6_shot_mode_tbl[];
    void Obj_mover_add();
    u8 *shot = record;

    ((void (*)())Weapon6_shot_mode_tbl[shot[8]])(shot);
    Obj_mover_add(shot);
}

#include "types.h"
typedef struct { s16 x, y, z, w; } Short4_800D8854;
typedef struct { s32 x, y, z, w; } Vector_800D8854;
typedef struct { s16 m[3][3]; s32 t[3]; } Matrix_800D8854;

/* Fires weapon 6 (the Spread Buster), its first frame: this shot goes straight
   ahead and two more are made 0x80 to each side, plus a random 0 to 0x1F. A
   special level (D_800B56D8) of 1 adds a pair at 0x100, of 2 or more another at
   0x180. The pitch is the aiming camera's. Gives back the homing slot and
   starts sound 0x12A. */
void Weapon6_spread_fire(SHOT_WORK *shot) {
    void Homing_slot_free();
    s32 Camera_aim_pitch();
    u8 *Pl_shot_alloc();
    s32 rand();
    void Weapon6_shot_init();
    void Sound_call2();
    extern s8 D_800B56D8;
    s8 *level;
    Short4_800D8854 dir;
    Short4_800D8854 angle;
    Vector_800D8854 aimed;
    Matrix_800D8854 matrix;
    u8 *child;

    Homing_slot_free((s8)shot->xD);
    angle.x = Camera_aim_pitch();
    Weapon6_shot_init(shot, angle.x, M2C_FIELD(shot, s16 *, 0x64));
    child = Pl_shot_alloc();
    if (child != 0) {
        Weapon6_shot_copy(shot, child);
        Weapon6_shot_init(child, angle.x, M2C_FIELD(shot, s16 *, 0x64) + 0x80 + (rand() & 0x1F));
    }
    child = Pl_shot_alloc();
    if (child != 0) {
        Weapon6_shot_copy(shot, child);
        Weapon6_shot_init(child, angle.x, M2C_FIELD(shot, s16 *, 0x64) - 0x80 + (rand() & 0x1F));
    }
    level = &D_800B56D8;
    if (*level > 0) {
        child = Pl_shot_alloc();
        if (child != 0) {
            Weapon6_shot_copy(shot, child);
            Weapon6_shot_init(child, angle.x, M2C_FIELD(shot, s16 *, 0x64) + 0x100 + (rand() & 0x1F));
        }
        child = Pl_shot_alloc();
        if (child != 0) {
            Weapon6_shot_copy(shot, child);
            Weapon6_shot_init(child, angle.x, M2C_FIELD(shot, s16 *, 0x64) - 0x100 + (rand() & 0x1F));
        }
        if (*level >= 2) {
            child = Pl_shot_alloc();
            if (child != 0) {
                Weapon6_shot_copy(shot, child);
                Weapon6_shot_init(child, angle.x, M2C_FIELD(shot, s16 *, 0x64) + 0x180 + (rand() & 0x1F));
            }
            child = Pl_shot_alloc();
            if (child != 0) {
                Weapon6_shot_copy(shot, child);
                Weapon6_shot_init(child, angle.x, M2C_FIELD(shot, s16 *, 0x64) - 0x180 + (rand() & 0x1F));
            }
        }
    }
    Sound_call2(0x12A, &shot->x);
}

#include "stage_a3_vec.h"
s32 Shot_hit_check();
void Pl_shot_free();
void Weapon6_blast_spawn();
void Weapon6_shot_hit_add();

/* One frame of a weapon 6 shot: on a hit (block damage 0x20) it makes a blast and
   is freed. Else it moves under gravity, adds its attack and steps through six
   sprite frames; it is freed after 90 frames. */
void Weapon6_shot_fly(SHOT_WORK *shot)
{
    extern struct { s32 first; s32 second; } Weapon6_frame_uv_tbl[];
    s32 unused[8]; /* the original frame has 32 bytes that nothing uses */
    u8 age;

    if (Shot_hit_check(shot, 0x20) || M2C_FIELD(shot, s16 *, 0x7C) != 0) {
        Weapon6_blast_spawn(shot);
        Pl_shot_free(shot);
        return;
    }
    *(A3Vec *)&shot->prev_x_fixed = *(A3Vec *)&shot->x_fixed;
    *(A3SVec *)&shot->prev_x = *(A3SVec *)&shot->x;
    M2C_FIELD(shot, s16 *, 0x7C) = 0;
    shot->speed_x += (u16)shot->accel_x;
    shot->speed_y += (u16)shot->accel_y;
    shot->speed_z += (u16)shot->accel_z;
    age = shot->xB;
    shot->xB = age + 1;
    if (age < 0x5A) {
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
    Weapon6_shot_hit_add(shot);
    if (++shot->act >= 6) {
        shot->act = 0;
    }
    M2C_FIELD(shot, u8 *, 0x96) = Weapon6_frame_uv_tbl[shot->act].first;
    M2C_FIELD(shot, u8 *, 0x97) = Weapon6_frame_uv_tbl[shot->act].second;
}

typedef struct { s16 x, y, z, w; } Pos_800D8C2C;

/* Makes a blast effect (kind 0x80, variant 2, set to attack) at the shot's
   position; the byte at 0xD, the row of the blast's size and attack in the main
   program, is the weapon's attack level (D_800B56D4) held at 2 or less. */
void Weapon6_blast_spawn(SHOT_WORK *shot) {
    extern u8 *Effect_alloc();
    extern s8 D_800B56D4;
    EFFECT_WORK *blast = Effect_alloc();
    s32 size;

    if (blast != 0) {
        blast->flags = 5;
        blast->kind = 0x80;
        blast->variant = 2;
        size = D_800B56D4;
        if (size >= 3) {
            size = 2;
        }
        blast->xD = size;
        blast->xE = 1;
        M2C_FIELD(blast, Pos_800D8C2C *, 0x38) = *(Pos_800D8C2C *)&shot->x;
    }
}

/* Does nothing. */
void func_800D8CB8() {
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

/* Adds this frame's attack of a weapon 6 shot: a capsule of radius 0x20 from the
   position (0x14) to the old position (0x2C). The hit mask is 0x6000 when the
   owner byte at 0xC is not 0 and 0x4000 when it is. */
void Weapon6_shot_hit_add(SHOT_WORK *shot) {
    s32 Weapon_attack_get();
    void Hit_capsule_add();
    extern u8 Player_work[];
    s32 attack = Weapon_attack_get(Player_work, 6);

    if ((s8)shot->xC != 0) {
        Hit_capsule_add(&shot->x, 0x20, &shot->prev_x, 0x20, 0x200, 0x6000, shot->id, (u8 *)shot + 0xC4,
                      attack | 0x88000000, 0, 0x80);
    } else {
        Hit_capsule_add(&shot->x, 0x20, &shot->prev_x, 0x20, 0x200, 0x4000, shot->id, (u8 *)shot + 0xC4,
                      attack | 0x88000000, 0, 0x80);
    }
}

#include "stage_a3_vec.h"

/* Starts another shot as a copy of this one: live flag, kind, owner, both forms
   of the position and the yaw. */
void Weapon6_shot_copy(SHOT_WORK *shot, u8 *extra)
{
    extra[0] = 1;
    extra[2] = shot->kind;
    extra[0xC] = shot->xC;
    *(A3SVec *)(extra + 0x14) = *(A3SVec *)&shot->x;
    *(A3Vec *)(extra + 0x1C) = *(A3Vec *)&shot->x_fixed;
    *(u16 *)(extra + 0x64) = M2C_FIELD(shot, u16 *, 0x64);
}

typedef struct { s16 vx, vy, vz, pad; } Sv_800D8E44;
typedef struct { s32 vx, vy, vz, pad; } Vec_800D8E44;
typedef struct { s16 m[3][3]; s32 t[3]; } Mat_800D8E44;
typedef struct { s32 first, second; } Frame_800D8E44;

/* Sets up one weapon 6 shot at the given pitch and yaw. The aim is raised by a
   random 0x10 to 0x1F (a smaller pitch points higher), the speed is the
   distance level's value plus 0 to 0x1F, and gravity is 0x200. It also sets the
   hit box and the sprite, starts the old position at the shot itself, goes to
   mode 1 and adds the first attack. */
void Weapon6_shot_init(SHOT_WORK *shot, s32 pitch, s32 yaw) {
    extern s32 rand();
    extern void RotMatrixYXZ();
    extern void ApplyMatrix();
    extern s32 Weapon_range_get();
    extern void func_800D8CB8();
    extern u8 Weapon6_shot_box[];
    extern Frame_800D8E44 Weapon6_frame_uv_tbl[];
    extern u8 Player_work[];
    Sv_800D8E44 dir;
    Sv_800D8E44 angles;
    Vec_800D8E44 aimed;
    Mat_800D8E44 matrix;
    u32 speed;
    s32 lift;

    shot->body_box = Weapon6_shot_box;
    M2C_FIELD(shot, s32 *, 0xC4) = 0;
    M2C_FIELD(shot, s32 *, 0xC8) = 0;
    shot->flags |= 2;
    shot->enable |= 0x20;
    lift = (rand() & 0xF) + 0x10;
    angles.vx = pitch - lift;
    angles.vy = yaw & 0xFFF;
    angles.vz = 0;
    RotMatrixYXZ(&angles, &matrix);
    dir.vx = 0;
    dir.vy = 0;
    dir.vz = -0x1000;
    ApplyMatrix(&matrix, &dir, &aimed);
    dir.vx = aimed.vx;
    dir.vy = aimed.vy;
    dir.vz = aimed.vz;
    speed = Weapon_range_get(Player_work, 6);
    speed += rand() & 0x1F;
    shot->speed_x = (dir.vx * speed) >> 4;
    shot->speed_y = (dir.vy * speed) >> 4;
    shot->speed_z = (dir.vz * speed) >> 4;
    M2C_FIELD(shot, Sv_800D8E44 *, 0xA4) = dir;
    shot->accel_x = 0;
    shot->accel_y = 0x200;
    shot->accel_z = 0;
    M2C_FIELD(shot, s32 *, 0x88) = 0x3D48000E;
    M2C_FIELD(shot, s32 *, 0x8C) = 0x2C808080;
    M2C_FIELD(shot, s16 *, 0x90) = shot->x = M2C_FIELD(shot, s16 *, 0x1E);
    M2C_FIELD(shot, s16 *, 0x92) = shot->y = M2C_FIELD(shot, s16 *, 0x22);
    M2C_FIELD(shot, s16 *, 0x94) = shot->z = M2C_FIELD(shot, s16 *, 0x26);
    *(Vec_800D8E44 *)&shot->prev_x_fixed = *(Vec_800D8E44 *)&shot->x_fixed;
    *(Sv_800D8E44 *)&shot->prev_x = *(Sv_800D8E44 *)&shot->x;
    M2C_FIELD(shot, u8 *, 0x96) = Weapon6_frame_uv_tbl[0].first;
    M2C_FIELD(shot, u8 *, 0x97) = Weapon6_frame_uv_tbl[0].second;
    M2C_FIELD(shot, s16 *, 0x98) = 0x18;
    shot->xB = 0;
    func_800D8CB8(shot, &matrix);
    shot->act = 0;
    shot->mode++;
    if (shot->step != 0) {
        M2C_FIELD(shot, s16 *, 0x32) = M2C_FIELD(shot, s16 *, 0x1A) = 0x6208;
    } else {
        M2C_FIELD(shot, s16 *, 0x32) = M2C_FIELD(shot, s16 *, 0x1A) = 0x4208;
    }
    Weapon6_shot_hit_add(shot);
}


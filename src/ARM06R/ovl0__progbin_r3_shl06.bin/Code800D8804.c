#include "common.h"

/* A weapon program's entry, called each frame for its shot: runs the routine for
   the shot's mode (byte 8), then hands the shot to func_80051BAC, which queues it
   to be tested against the solid objects of the frame. A touch comes back in the
   shot's word at 0x7C. */
void Weapon_shot_run_queued(void *record) {
    extern s32 Weapon6_shot_mode_tbl[];
    void func_80051BAC();
    u8 *shot = record;

    ((void (*)())Weapon6_shot_mode_tbl[shot[8]])(shot);
    func_80051BAC(shot);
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
void Weapon6_spread_fire(u8 *shot) {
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

    Homing_slot_free(*(s8 *)(shot + 0xD));
    angle.x = Camera_aim_pitch();
    Weapon6_shot_init(shot, angle.x, *(s16 *)(shot + 0x64));
    child = Pl_shot_alloc();
    if (child != 0) {
        Weapon6_shot_copy(shot, child);
        Weapon6_shot_init(child, angle.x, *(s16 *)(shot + 0x64) + 0x80 + (rand() & 0x1F));
    }
    child = Pl_shot_alloc();
    if (child != 0) {
        Weapon6_shot_copy(shot, child);
        Weapon6_shot_init(child, angle.x, *(s16 *)(shot + 0x64) - 0x80 + (rand() & 0x1F));
    }
    level = &D_800B56D8;
    if (*level > 0) {
        child = Pl_shot_alloc();
        if (child != 0) {
            Weapon6_shot_copy(shot, child);
            Weapon6_shot_init(child, angle.x, *(s16 *)(shot + 0x64) + 0x100 + (rand() & 0x1F));
        }
        child = Pl_shot_alloc();
        if (child != 0) {
            Weapon6_shot_copy(shot, child);
            Weapon6_shot_init(child, angle.x, *(s16 *)(shot + 0x64) - 0x100 + (rand() & 0x1F));
        }
        if (*level >= 2) {
            child = Pl_shot_alloc();
            if (child != 0) {
                Weapon6_shot_copy(shot, child);
                Weapon6_shot_init(child, angle.x, *(s16 *)(shot + 0x64) + 0x180 + (rand() & 0x1F));
            }
            child = Pl_shot_alloc();
            if (child != 0) {
                Weapon6_shot_copy(shot, child);
                Weapon6_shot_init(child, angle.x, *(s16 *)(shot + 0x64) - 0x180 + (rand() & 0x1F));
            }
        }
    }
    Sound_call2(0x12A, shot + 0x14);
}

#include "stage_a3_vec.h"
s32 Shot_hit_check();
void Pl_shot_free();
void Weapon6_blast_spawn();
void Weapon6_shot_hit_add();

/* One frame of a weapon 6 shot: on a hit (block damage 0x20) it makes a blast and
   is freed. Else it moves under gravity, adds its attack and steps through six
   sprite frames; it is freed after 90 frames. */
void Weapon6_shot_fly(u8 *shot)
{
    extern struct { s32 first; s32 second; } Weapon6_frame_uv_tbl[];
    s32 unused[8]; /* the original frame has 32 bytes that nothing uses */
    u8 age;

    if (Shot_hit_check(shot, 0x20) || *(s16 *)(shot + 0x7C) != 0) {
        Weapon6_blast_spawn(shot);
        Pl_shot_free(shot);
        return;
    }
    *(A3Vec *)(shot + 0x34) = *(A3Vec *)(shot + 0x1C);
    *(A3SVec *)(shot + 0x2C) = *(A3SVec *)(shot + 0x14);
    *(s16 *)(shot + 0x7C) = 0;
    *(u16 *)(shot + 0x44) += *(u16 *)(shot + 0x4C);
    *(u16 *)(shot + 0x46) += *(u16 *)(shot + 0x4E);
    *(u16 *)(shot + 0x48) += *(u16 *)(shot + 0x50);
    age = shot[0xB];
    shot[0xB] = age + 1;
    if (age < 0x5A) {
        *(s32 *)(shot + 0x1C) += *(s16 *)(shot + 0x44) << 8;
        *(s32 *)(shot + 0x20) += *(s16 *)(shot + 0x46) << 8;
        *(s32 *)(shot + 0x24) += *(s16 *)(shot + 0x48) << 8;
        *(s32 *)(shot + 0x8C) = 0x2C808080;
        *(u16 *)(shot + 0x90) = *(u16 *)(shot + 0x14) = *(u16 *)(shot + 0x1E);
        *(u16 *)(shot + 0x92) = *(u16 *)(shot + 0x16) = *(u16 *)(shot + 0x22);
        *(u16 *)(shot + 0x94) = *(u16 *)(shot + 0x18) = *(u16 *)(shot + 0x26);
    } else {
        Pl_shot_free(shot);
        return;
    }
    Weapon6_shot_hit_add(shot);
    if (++shot[9] >= 6) {
        shot[9] = 0;
    }
    shot[0x96] = Weapon6_frame_uv_tbl[shot[9]].first;
    shot[0x97] = Weapon6_frame_uv_tbl[shot[9]].second;
}

typedef struct { s16 x, y, z, w; } Pos_800D8C2C;

/* Makes a blast effect (kind 0x80, variant 2, set to attack) at the shot's
   position; the byte at 0xD, the row of the blast's size and attack in the main
   program, is the weapon's attack level (D_800B56D4) held at 2 or less. */
void Weapon6_blast_spawn(u8 *shot) {
    extern u8 *Effect_alloc();
    extern s8 D_800B56D4;
    u8 *blast = Effect_alloc();
    s32 size;

    if (blast != 0) {
        blast[0] = 5;
        blast[2] = 0x80;
        blast[3] = 2;
        size = D_800B56D4;
        if (size >= 3) {
            size = 2;
        }
        blast[0xD] = size;
        blast[0xE] = 1;
        *(Pos_800D8C2C *)(blast + 0x38) = *(Pos_800D8C2C *)(shot + 0x14);
    }
}

/* Does nothing. */
void func_800D8CB8() {
}

/* Makes an effect of kind 0x83, variant 1 (a puff) at the object's position. */
void Weapon_puff_spawn(u8 *shot) {
    u8 *Effect_alloc();
    u8 *puff = Effect_alloc();

    if (puff != 0) {
        puff[0] = 1;
        puff[2] = 0x83;
        puff[3] = 1;
        *(u16 *)(puff + 0x1C) = *(u16 *)(shot + 0x14);
        *(u16 *)(puff + 0x1E) = *(u16 *)(shot + 0x16);
        *(u16 *)(puff + 0x20) = *(u16 *)(shot + 0x18);
    }
}

/* Adds this frame's attack of a weapon 6 shot: a capsule of radius 0x20 from the
   position (0x14) to the old position (0x2C). The hit mask is 0x6000 when the
   owner byte at 0xC is not 0 and 0x4000 when it is. */
void Weapon6_shot_hit_add(u8 *shot) {
    s32 Weapon_attack_get();
    void Hit_capsule_add();
    extern u8 Player_work[];
    s32 attack = Weapon_attack_get(Player_work, 6);

    if (*(s8 *)(shot + 0xC) != 0) {
        Hit_capsule_add(shot + 0x14, 0x20, shot + 0x2C, 0x20, 0x200, 0x6000, shot[1], shot + 0xC4,
                      attack | 0x88000000, 0, 0x80);
    } else {
        Hit_capsule_add(shot + 0x14, 0x20, shot + 0x2C, 0x20, 0x200, 0x4000, shot[1], shot + 0xC4,
                      attack | 0x88000000, 0, 0x80);
    }
}

#include "stage_a3_vec.h"

/* Starts another shot as a copy of this one: live flag, kind, owner, both forms
   of the position and the yaw. */
void Weapon6_shot_copy(u8 *shot, u8 *extra)
{
    extra[0] = 1;
    extra[2] = shot[2];
    extra[0xC] = shot[0xC];
    *(A3SVec *)(extra + 0x14) = *(A3SVec *)(shot + 0x14);
    *(A3Vec *)(extra + 0x1C) = *(A3Vec *)(shot + 0x1C);
    *(u16 *)(extra + 0x64) = *(u16 *)(shot + 0x64);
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
void Weapon6_shot_init(u8 *shot, s32 pitch, s32 yaw) {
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

    *(u8 **)(shot + 0x78) = Weapon6_shot_box;
    *(s32 *)(shot + 0xC4) = 0;
    *(s32 *)(shot + 0xC8) = 0;
    shot[0] |= 2;
    shot[6] |= 0x20;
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
    *(s16 *)(shot + 0x44) = (dir.vx * speed) >> 4;
    *(s16 *)(shot + 0x46) = (dir.vy * speed) >> 4;
    *(s16 *)(shot + 0x48) = (dir.vz * speed) >> 4;
    *(Sv_800D8E44 *)(shot + 0xA4) = dir;
    *(s16 *)(shot + 0x4C) = 0;
    *(s16 *)(shot + 0x4E) = 0x200;
    *(s16 *)(shot + 0x50) = 0;
    *(s32 *)(shot + 0x88) = 0x3D48000E;
    *(s32 *)(shot + 0x8C) = 0x2C808080;
    *(s16 *)(shot + 0x90) = *(s16 *)(shot + 0x14) = *(s16 *)(shot + 0x1E);
    *(s16 *)(shot + 0x92) = *(s16 *)(shot + 0x16) = *(s16 *)(shot + 0x22);
    *(s16 *)(shot + 0x94) = *(s16 *)(shot + 0x18) = *(s16 *)(shot + 0x26);
    *(Vec_800D8E44 *)(shot + 0x34) = *(Vec_800D8E44 *)(shot + 0x1C);
    *(Sv_800D8E44 *)(shot + 0x2C) = *(Sv_800D8E44 *)(shot + 0x14);
    shot[0x96] = Weapon6_frame_uv_tbl[0].first;
    shot[0x97] = Weapon6_frame_uv_tbl[0].second;
    *(s16 *)(shot + 0x98) = 0x18;
    shot[0xB] = 0;
    func_800D8CB8(shot, &matrix);
    shot[9] = 0;
    shot[8]++;
    if (shot[0xA] != 0) {
        *(s16 *)(shot + 0x32) = *(s16 *)(shot + 0x1A) = 0x6208;
    } else {
        *(s16 *)(shot + 0x32) = *(s16 *)(shot + 0x1A) = 0x4208;
    }
    Weapon6_shot_hit_add(shot);
}


#include "common.h"

/* The entry of weapon 9 (the Blade Arm): the low seven bits of the byte at 3 say which part of the
   weapon this shot is (0 the blade on the arm; 1 a flying piece; 2 a sprite) and that part's
   routine runs. Clears the top bit first. */
void Weapon9_run(u8 *shot)
{
    extern void (*Weapon9_part_tbl[])();

    shot[3] &= 0x7F;
    Weapon9_part_tbl[shot[3]](shot);
}

/* Runs one frame of a weapon's player shot: calls the routine that the table
   holds for the shot's mode (byte 8). */
void Weapon9_blade_run(u8 *shot) {
    extern void (*Weapon9_blade_mode_tbl[])();

    Weapon9_blade_mode_tbl[shot[8]](shot);
}

typedef struct { s32 x, y, z, w; } Fix_800D8884;
typedef struct { s16 x, y, z, w; } Pos_800D8884;

/* First frame of the blade (part 0): drops its homing slot, puts it on the right weapon's muzzle,
   loads its model, adds the first hit capsule, plays sound 0x12E and gives it 13 frames. */
void Weapon9_blade_init(u8 *shot) {
    extern u8 Weapon9_shot_box[];
    extern void Homing_slot_free();
    extern void Weapon9_blade_pos_set();
    void Obj_model_set();
    extern void Weapon9_blade_hit_add();
    extern void Sound_call2();

    *(u8 **)(shot + 0x78) = Weapon9_shot_box;
    *(s32 *)(shot + 0xBC) = 0;
    *(s32 *)(shot + 0xC0) = 0;
    *(s32 *)(shot + 0xC4) = 0;
    *(s32 *)(shot + 0xC8) = 0;
    shot[0] |= 6;
    shot[6] |= 0x20;
    Homing_slot_free(*(s8 *)(shot + 0xD));
    Weapon9_blade_pos_set(shot);
    *(Fix_800D8884 *)(shot + 0x34) = *(Fix_800D8884 *)(shot + 0x1C);
    *(Pos_800D8884 *)(shot + 0x2C) = *(Pos_800D8884 *)(shot + 0x14);
    *(s32 *)(shot + 0xB4) = 0x2808080;
    Obj_model_set(shot, shot + 3);
    Weapon9_blade_hit_add(shot);
    Sound_call2(0x12E, shot + 0x14);
    shot[0xF] = 0xD;
    shot[0xE] = 0;
    shot[8] = 1;
}

#include "types.h"
typedef struct { s32 x, y, z, w; } Fixed4_800D896C;
typedef struct { s16 x, y, z, w; } Short4_800D896C;

/*
 * One frame of the blade (part 0): stays on the muzzle and hits, and ends after its count at 0xF.
 * With 9 frames left it sets off the sprite part and, when the weapon's distance level is above 0,
 * the flying piece. With 10 to 8 left it also hits a short way ahead of the player.
 */
void Weapon9_blade_step(u8 *shot) {
    void Pl_shot_free();
    void Weapon9_wave_spawn();
    void Weapon9_blade_pos_set();
    void Weapon9_blade_hit_add();
    void Weapon9_near_hit_add();
    extern s8 D_800B56EE;
    s8 left;

    left = --shot[0xF];
    if (left == 0) {
        Pl_shot_free(shot);
        return;
    }
    if (left == 9) {
        if (D_800B56EE != 0) {
            Weapon9_wave_spawn(shot);
        }
        Weapon9_sprite_spawn(shot);
    }
    *(Fixed4_800D896C *)(shot + 0x34) = *(Fixed4_800D896C *)(shot + 0x1C);
    *(Short4_800D896C *)(shot + 0x2C) = *(Short4_800D896C *)(shot + 0x14);
    Weapon9_blade_pos_set(shot);
    Weapon9_blade_hit_add(shot);
    if ((u32)(shot[0xF] - 8) < 3) {
        Weapon9_near_hit_add(shot);
    }
}

/* Runs one frame of a weapon's player shot: calls the routine that the table
   holds for the shot's mode (byte 8). */
void Weapon9_wave_run(u8 *shot) {
    extern void (*Weapon9_wave_mode_tbl[])();

    Weapon9_wave_mode_tbl[shot[8]](shot);
}

#include "stage_a3_vec.h"
extern u8 Player_work[];
extern A3SVec D_800B5578;
s32 Camera_aim_pitch();
void RotMatrixYXZ();
void ScaleMatrix();
void Obj_model_set();
s32 Weapon_range_get(void *, s32);
void Weapon9_wave_hit_add();
void Weapon9_aim_velocity_set();

/* First frame of the flying piece (part 1): turns its model to the camera's pitch and the player's
   heading with a fixed roll, sends it from the muzzle at speed 0x32, and gives it range / 50 frames
   to fly. */
void Weapon9_wave_init(u8 *shot)
{
    extern u8 Weapon9_shot_box[];
    A3SVec rotation;
    A3Vec scale;
    s32 range;

    *(u8 **)(shot + 0x78) = Weapon9_shot_box;
    *(s32 *)(shot + 0xC4) = 0;
    *(s32 *)(shot + 0xC8) = 0;
    shot[0] |= 6;
    shot[6] |= 0x20;
    rotation.x = *(s16 *)(shot + 0x54) = Camera_aim_pitch();
    rotation.y = *(u16 *)(shot + 0x56) = *(u16 *)(Player_work + 0x56);
    rotation.z = *(s16 *)(shot + 0x58) = 0x680;
    RotMatrixYXZ(&rotation, shot + 0x8C);
    scale.x = scale.y = scale.z = 0x200;
    ScaleMatrix(shot + 0x8C, &scale);
    Weapon9_aim_velocity_set(shot + 0x44, 0x32);
    *(A3SVec *)(shot + 0x14) = D_800B5578;
    *(A3SVec *)(shot + 0xAC) = *(A3SVec *)(shot + 0x14);
    *(s32 *)(shot + 0x1C) = *(s16 *)(shot + 0x14) << 16;
    *(s32 *)(shot + 0x20) = *(s16 *)(shot + 0x16) << 16;
    *(s32 *)(shot + 0x24) = *(s16 *)(shot + 0x18) << 16;
    *(A3Vec *)(shot + 0x34) = *(A3Vec *)(shot + 0x1C);
    *(A3SVec *)(shot + 0x2C) = *(A3SVec *)(shot + 0x14);
    *(s32 *)(shot + 0xB4) = 0x2808080;
    Obj_model_set(shot, shot + 3);
    Weapon9_wave_hit_add(shot);
    shot[0xE] = 4;
    range = Weapon_range_get(Player_work, 9);
    shot[8] = 1;
    shot[0xF] = range / 50;
}

typedef struct { s32 x, y, z, w; } Fix_800D8C64;
typedef struct { s16 x, y, z, w; } Pos_800D8C64;

/* One frame of the flying piece: moves it by its velocity and hits. Goes to mode 2, where it fades,
   when its frames run out or it touches an object or the map. */
void Weapon9_wave_fly(u8 *shot) {
    extern s32 Shot_hit_check();
    void Weapon9_wave_hit_add();

    if (--*(s8 *)(shot + 0xF) == 0) {
        shot[8] = 2;
    } else if (Shot_hit_check(shot, 0) != 0) {
        shot[8] = 2;
    } else {
        *(Fix_800D8C64 *)(shot + 0x34) = *(Fix_800D8C64 *)(shot + 0x1C);
        *(Pos_800D8C64 *)(shot + 0x2C) = *(Pos_800D8C64 *)(shot + 0x14);
        *(s32 *)(shot + 0x1C) += *(s16 *)(shot + 0x44) << 8;
        *(s32 *)(shot + 0x20) += *(s16 *)(shot + 0x46) << 8;
        *(s32 *)(shot + 0x24) += *(s16 *)(shot + 0x48) << 8;
        *(s16 *)(shot + 0xAC) = *(s16 *)(shot + 0x14) = *(s16 *)(shot + 0x1E);
        *(s16 *)(shot + 0xAE) = *(s16 *)(shot + 0x16) = *(s16 *)(shot + 0x22);
        *(s16 *)(shot + 0xB0) = *(s16 *)(shot + 0x18) = *(s16 *)(shot + 0x26);
        Weapon9_wave_hit_add(shot);
    }
}

typedef struct { s16 x, y, z, w; } Short4_800D8D68;
typedef struct { s32 x, y, z, w; } Vector_800D8D68;

/*
 * One frame of the flying piece fading out: it gets darker and shorter along its z axis by the count
 * at 0xE, and is freed when the count reaches 0.
 */
void Weapon9_wave_fade(u8 *shot) {
    void Pl_shot_free();
    u8 *matrix = shot + 0x8C;
    Short4_800D8D68 angle;
    Vector_800D8D68 scale;
    s32 step;
    s8 left;

    step = *(s8 *)(shot + 0xE);
    *(u32 *)(shot + 0xB4) = 0x2000000 | ((step << 5) << 16) | ((step << 5) << 8) | (step << 5);
    angle.x = *(u16 *)(shot + 0x54);
    angle.y = *(u16 *)(shot + 0x56);
    angle.z = *(u16 *)(shot + 0x58);
    RotMatrixYXZ(&angle, matrix);
    scale.x = scale.y = 0x200;
    scale.z = (*(s8 *)(shot + 0xE) << 4) + 0x100;
    ScaleMatrix(matrix, &scale);
    left = --shot[0xE];
    if (left == 0) {
        Pl_shot_free(shot);
    }
}

/* Runs one frame of a weapon's player shot: calls the routine that the table
   holds for the shot's mode (byte 8). */
void Weapon9_sprite_run(u8 *shot) {
    extern void (*Weapon9_sprite_mode_tbl[])();

    Weapon9_sprite_mode_tbl[shot[8]](shot);
}

/* First frame of the sprite (part 2): sets its draw words and size, and the first of its frame byte
   pairs. The meaning of the words at 0x88 to 0x9A is not fully known. */
void Weapon9_sprite_init(u8 *shot)
{
    extern struct { u8 first; u8 second; } Weapon9_frame_uv_tbl[];

    shot[8] = 1;
    shot[0xD] = 0;
    *(s32 *)(shot + 0x88) = 0x3D48002C;
    *(s32 *)(shot + 0x8C) = 0x2E808080;
    shot[0] |= 0x22;
    shot[0x96] = Weapon9_frame_uv_tbl[*(s8 *)(shot + 0xD)].first;
    shot[0x97] = Weapon9_frame_uv_tbl[*(s8 *)(shot + 0xD)].second;
    *(s16 *)(shot + 0x98) = 0x60;
    *(s16 *)(shot + 0x9A) = 0xB;
}

typedef struct { u8 first, second; } Frame_800D8EDC;

/* One frame of the sprite: takes the next pair of frame bytes and frees the shot on the sixth. */
void Weapon9_sprite_step(u8 *shot) {
    extern Frame_800D8EDC Weapon9_frame_uv_tbl[];
    extern void Pl_shot_free();

    shot[0xD]++;
    shot[0x96] = Weapon9_frame_uv_tbl[*(s8 *)(shot + 0xD)].first;
    shot[0x97] = Weapon9_frame_uv_tbl[*(s8 *)(shot + 0xD)].second;
    if (*(s8 *)(shot + 0xD) >= 6) {
        Pl_shot_free(shot);
    }
}

typedef struct { s16 m[3][3]; s32 t[3]; } Matrix_800D8F50;
typedef struct { s32 x, y, z, w; } Vector_800D8F50;

/*
 * The blade's hit for one frame: builds the shot's matrix on the player's part 4 (guess: the weapon
 * arm) and adds a hit capsule from a point out along that matrix's y axis to the shot's position.
 * The weapon's attack level sets its length and width. It draws nothing itself.
 */
void Weapon9_blade_hit_add(u8 *shot) {
    s32 Weapon_attack_get();
    void func_8007AC28();
    void ApplyMatrix();
    void Hit_capsule_add();
    extern u8 Player_work[];
    extern Matrix_800D8F50 D_800B53F8;
    extern s32 Weapon9_blade_length_tbl[];
    extern s32 Weapon9_blade_radius_tbl[];
    extern s32 W_800D9798[][2];
    extern s32 W_800D979C[][2];
    s32 level;
    s32 attack;
    u8 *matrix;
    Matrix_800D8F50 arm_matrix;
    A3SVec tip;
    A3SVec muzzle;
    Vector_800D8F50 vec;

    level = *(s8 *)(Player_work + 0x53C);
    attack = Weapon_attack_get(Player_work, 9);
    arm_matrix = D_800B53F8;
    muzzle = D_800B5578;
    matrix = shot + 0x8C;
    *(s32 *)(shot + 0x8C) = 0x1000;
    *(s32 *)(shot + 0x90) = 0;
    *(s32 *)(shot + 0x94) = 0x1000;
    *(s32 *)(shot + 0x98) = 0;
    *(s32 *)(shot + 0x9C) = 0x1000;
    *(s32 *)(shot + 0xA0) = 0;
    *(s32 *)(shot + 0xA4) = 0;
    *(s32 *)(shot + 0xA8) = 0;
    vec.x = vec.y = vec.z = 0x1000;
    ScaleMatrix(matrix, &vec);
    func_8007AC28(&arm_matrix, matrix);
    tip.x = 0;
    tip.y = 0x1000;
    tip.z = 0;
    ApplyMatrix(matrix, &tip, &vec);
    tip.x = (vec.x * 0x50) >> 4;
    tip.y = (vec.y * 0x50) >> 4;
    tip.z = (vec.z * 0x50) >> 4;
    vec.x = (muzzle.x << 16) + (tip.x << 8) * Weapon9_blade_length_tbl[level];
    vec.y = (muzzle.y << 16) + (tip.y << 8) * Weapon9_blade_length_tbl[level];
    vec.z = (muzzle.z << 16) + (tip.z << 8) * Weapon9_blade_length_tbl[level];
    tip.x = vec.x >> 16;
    tip.y = vec.y >> 16;
    tip.z = vec.z >> 16;
    vec.x = W_800D979C[level][0] + 0x1000;
    vec.z = W_800D979C[level][0] + 0x1000;
    vec.y = W_800D9798[level][0] + 0x1000;
    ScaleMatrix(matrix, &vec);
    Hit_capsule_add(&tip, Weapon9_blade_radius_tbl[level], shot + 0x14, Weapon9_blade_radius_tbl[level], 0x200, 0x4000, shot[1],
                  shot + 0xBC, attack | 0x28000000, 0, 0x80);
    *(s32 *)(shot + 0xBC) = 0;
    *(s32 *)(shot + 0xC0) = 0;
}

extern s8 D_800B56EC;
s32 Weapon_attack_get(void *, s32);
void Hit_capsule_add();

/* An extra hit capsule for one frame, from 60 to 120 units ahead of the player along the aim and 80
   units above the player's position. The weapon's attack level sets its width. It draws nothing. */
void Weapon9_near_hit_add(u8 *shot)
{
    extern s32 Weapon9_near_radius_tbl[];
    A3SVec direction, end, start;
    A3Vec origin;
    s32 width;
    s32 attack;

    origin = *(A3Vec *)(Player_work + 0x1C);
    origin.y -= 0x500000;
    width = Weapon9_near_radius_tbl[D_800B56EC];
    attack = Weapon_attack_get(Player_work, 9);
    Weapon9_aim_velocity_set(&direction, 0x3C);
    end.x = (origin.x + (direction.x << 9)) >> 16;
    end.y = (origin.y + (direction.y << 9)) >> 16;
    end.z = (origin.z + (direction.z << 9)) >> 16;
    start.x = (origin.x + (direction.x << 8)) >> 16;
    start.y = (origin.y + (direction.y << 8)) >> 16;
    start.z = (origin.z + (direction.z << 8)) >> 16;
    Hit_capsule_add(&end, width, &start, width, 0x200, 0x4000, shot[1], shot + 0xC4, attack | 0x28000000, 0, 0x80);
    *(s32 *)(shot + 0xC4) = 0;
    *(s32 *)(shot + 0xC8) = 0;
}

/* Adds the flying piece's hit capsule, narrow at the front (its position) and wide at last frame's
   position, with an attack picked by the weapon's attack level. It draws nothing. */
void Weapon9_wave_hit_add(u8 *shot) {
    extern s32 Weapon9_wave_attack_tbl[];
    void Hit_capsule_add();
    s8 level = *(u8 *)&D_800B56EC;

    Hit_capsule_add(shot + 0x14, 8, shot + 0x2C, 0x5C, 0x200, 0x4000, shot[1], shot + 0xC4,
                  Weapon9_wave_attack_tbl[level] | 0x08000000, 0, 0x80);
    *(s32 *)(shot + 0xC4) = 0;
    *(s32 *)(shot + 0xC8) = 0;
}

/* Takes a new player shot for the flying piece (part 1) of this weapon and notes this shot's id in
   its byte at 0xC. */
void Weapon9_wave_spawn(u8 *shot) {
    u8 *Pl_shot_alloc();
    u8 *piece = Pl_shot_alloc();

    if (piece != 0) {
        piece[0] = 1;
        piece[2] = shot[2];
        piece[3] = 1;
        piece[0xC] = shot[1];
    }
}

extern A3SVec D_800B5558;
u8 *Pl_shot_alloc();

/* Takes a new player shot for the sprite (part 2), placed 100 units along the aim from the first
   joint of the player. */
void Weapon9_sprite_spawn(u8 *shot)
{
    A3SVec direction, base;
    A3Vec position;
    u8 *sprite;

    base = D_800B5558;
    Weapon9_aim_velocity_set(&direction, 0x64);
    position.x = (base.x << 16) + (direction.x << 8);
    position.y = (base.y << 16) + (direction.y << 8);
    position.z = (base.z << 16) + (direction.z << 8);
    sprite = Pl_shot_alloc();
    if (sprite != 0) {
        sprite[0] = 1;
        sprite[2] = shot[2];
        sprite[3] = 2;
        sprite[0xC] = shot[1];
        *(s16 *)(sprite + 0x90) = position.x >> 16;
        *(s16 *)(sprite + 0x92) = position.y >> 16;
        *(s16 *)(sprite + 0x94) = position.z >> 16;
    }
}

typedef struct { s16 x, y, z, w; } Pos_800D9570;

/* Puts the shot on the muzzle of the weapon at Player_work 0x170: both forms of its position and the
   copy at 0xAC. */
void Weapon9_blade_pos_set(u8 *shot) {
    Pos_800D9570 muzzle;

    muzzle = *(Pos_800D9570 *)&D_800B5578;
    *(s32 *)(shot + 0x1C) = muzzle.x << 16;
    *(s32 *)(shot + 0x20) = muzzle.y << 16;
    *(s32 *)(shot + 0x24) = muzzle.z << 16;
    *(s16 *)(shot + 0xAC) = *(s16 *)(shot + 0x14) = muzzle.x;
    *(s16 *)(shot + 0xAE) = *(s16 *)(shot + 0x16) = muzzle.y;
    *(s16 *)(shot + 0xB0) = *(s16 *)(shot + 0x18) = muzzle.z;
}

typedef struct { s16 x, y, z, w; } Short4_800D9608;
typedef struct { s32 x, y, z, w; } Vector_800D9608;
typedef struct { s16 m[3][3]; s32 t[3]; } Matrix_800D9608;

/* Writes the velocity of the given speed along the player's aim: the camera's pitch and the player's
   heading. Nothing random in it. */
void Weapon9_aim_velocity_set(s16 *velocity, s32 speed) {
    void ApplyMatrix();
    extern u16 Player_heading;
    Matrix_800D9608 matrix;
    Short4_800D9608 dir;
    Vector_800D9608 vec;

    dir.x = Camera_aim_pitch();
    dir.y = Player_heading;
    dir.z = 0;
    RotMatrixYXZ(&dir, &matrix);
    vec.x = vec.y = vec.z = 0x1000;
    ScaleMatrix(&matrix, &vec);
    dir.x = 0;
    dir.y = 0;
    dir.z = -0x1000;
    ApplyMatrix(&matrix, &dir, &vec);
    velocity[0] = (vec.x * speed) >> 4;
    velocity[1] = (vec.y * speed) >> 4;
    velocity[2] = (vec.z * speed) >> 4;
}


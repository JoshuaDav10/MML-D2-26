#include "common.h"
#include "rock_neo/player_work.h"
#include "rock_neo/obj_work.h"
#include "rock_neo/shot_kinds.h"
#include "auto_draft.h"

/* The entry of weapon 9 (the Blade Arm): the low seven bits of the byte at 3 say which part of the
   weapon this shot is (0 the blade on the arm; 1 a flying piece; 2 a sprite) and that part's
   routine runs. Clears the top bit first. */
void Weapon9_run(SHOT_WORK *shot)
{
    extern void (*Weapon9_part_tbl[])();

    shot->variant &= 0x7F;
    Weapon9_part_tbl[shot->variant](shot);
}

/* Runs one frame of a weapon's player shot: calls the routine that the table
   holds for the shot's mode (byte 8). */
void Weapon9_blade_run(SHOT_WORK *shot) {
    extern void (*Weapon9_blade_mode_tbl[])();

    Weapon9_blade_mode_tbl[shot->mode](shot);
}

typedef struct { s32 x, y, z, w; } Fix_800D8884;
typedef struct { s16 x, y, z, w; } Pos_800D8884;

/* First frame of the blade (part 0): drops its homing slot, puts it on the right weapon's muzzle,
   loads its model, adds the first hit capsule, plays sound 0x12E and gives it 13 frames. */
void Weapon9_blade_init(WEAPON9_WORK *shot) {
    extern u8 Weapon9_shot_box[];
    extern void Homing_slot_free();
    extern void Weapon9_blade_pos_set();
    void Obj_model_set();
    extern void Weapon9_blade_hit_add();
    extern void Sound_call2();

    shot->body_box = Weapon9_shot_box;
    shot->state.hit_word = 0;
    shot->state.hit_word_second = 0;
    shot->state.hit_word_third = 0;
    shot->state.hit_word_fourth = 0;
    shot->flags |= 6;
    shot->enable |= 0x20;
    Homing_slot_free((s8)shot->xD);
    Weapon9_blade_pos_set(shot);
    *(Fix_800D8884 *)&shot->prev_x_fixed = *(Fix_800D8884 *)&shot->x_fixed;
    *(Pos_800D8884 *)&shot->prev_x = *(Pos_800D8884 *)&shot->x;
    shot->state.model_color = 0x2808080;
    Obj_model_set(shot, &shot->variant);
    Weapon9_blade_hit_add(shot);
    Sound_call2(0x12E, &shot->x);
    shot->life_timer = 0xD;
    shot->fade_timer = 0;
    shot->mode = 1;
}

#include "types.h"
typedef struct { s32 x, y, z, w; } Fixed4_800D896C;
typedef struct { s16 x, y, z, w; } Short4_800D896C;

/*
 * One frame of the blade (part 0): stays on the muzzle and hits, and ends after its count at 0xF.
 * With 9 frames left it sets off the sprite part and, when the weapon's distance level is above 0,
 * the flying piece. With 10 to 8 left it also hits a short way ahead of the player.
 */
void Weapon9_blade_step(WEAPON9_WORK *shot) {
    void Pl_shot_free();
    void Weapon9_wave_spawn();
    void Weapon9_blade_pos_set();
    void Weapon9_blade_hit_add();
    void Weapon9_near_hit_add();
    extern s8 Player_weapon9_dist_level;
    s8 left;

    left = --shot->life_timer;
    if (left == 0) {
        Pl_shot_free(shot);
        return;
    }
    if (left == 9) {
        if (Player_weapon9_dist_level != 0) {
            Weapon9_wave_spawn(shot);
        }
        Weapon9_sprite_spawn(shot);
    }
    *(Fixed4_800D896C *)&shot->prev_x_fixed = *(Fixed4_800D896C *)&shot->x_fixed;
    *(Short4_800D896C *)&shot->prev_x = *(Short4_800D896C *)&shot->x;
    Weapon9_blade_pos_set(shot);
    Weapon9_blade_hit_add(shot);
    if ((u32)((u8)shot->life_timer - 8) < 3) {
        Weapon9_near_hit_add(shot);
    }
}

/* Runs one frame of a weapon's player shot: calls the routine that the table
   holds for the shot's mode (byte 8). */
void Weapon9_wave_run(SHOT_WORK *shot) {
    extern void (*Weapon9_wave_mode_tbl[])();

    Weapon9_wave_mode_tbl[shot->mode](shot);
}

#include "stage_a3_vec.h"
extern u8 Player_work[];
extern A3SVec Player_muzzle_pos;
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
void Weapon9_wave_init(WEAPON9_WORK *shot)
{
    extern u8 Weapon9_shot_box[];
    A3SVec rotation;
    A3Vec scale;
    s32 range;

    shot->body_box = Weapon9_shot_box;
    shot->state.hit_word_third = 0;
    shot->state.hit_word_fourth = 0;
    shot->flags |= 6;
    shot->enable |= 0x20;
    rotation.x = shot->pitch = Camera_aim_pitch();
    rotation.y = shot->heading = (*(u16 *)&((PLAYER_WORK *)Player_work)->heading);
    rotation.z = shot->roll = 0x680;
    RotMatrixYXZ(&rotation, &shot->state.model_matrix[0]);
    scale.x = scale.y = scale.z = 0x200;
    ScaleMatrix(&shot->state.model_matrix[0], &scale);
    Weapon9_aim_velocity_set(&shot->speed_x, 0x32);
    *(A3SVec *)&shot->x = Player_muzzle_pos;
    *(A3SVec *)&shot->state.draw_x = *(A3SVec *)&shot->x;
    shot->x_fixed = shot->x << 16;
    shot->y_fixed = shot->y << 16;
    shot->z_fixed = shot->z << 16;
    *(A3Vec *)&shot->prev_x_fixed = *(A3Vec *)&shot->x_fixed;
    *(A3SVec *)&shot->prev_x = *(A3SVec *)&shot->x;
    shot->state.model_color = 0x2808080;
    Obj_model_set(shot, &shot->variant);
    Weapon9_wave_hit_add(shot);
    shot->fade_timer = 4;
    range = Weapon_range_get(Player_work, 9);
    shot->mode = 1;
    shot->life_timer = range / 50;
}

typedef struct { s32 x, y, z, w; } Fix_800D8C64;
typedef struct { s16 x, y, z, w; } Pos_800D8C64;

/* One frame of the flying piece: moves it by its velocity and hits. Goes to mode 2, where it fades,
   when its frames run out or it touches an object or the map. */
void Weapon9_wave_fly(WEAPON9_WORK *shot) {
    extern s32 Shot_hit_check();
    void Weapon9_wave_hit_add();

    if (--shot->life_timer == 0) {
        shot->mode = 2;
    } else if (Shot_hit_check(shot, 0) != 0) {
        shot->mode = 2;
    } else {
        *(Fix_800D8C64 *)&shot->prev_x_fixed = *(Fix_800D8C64 *)&shot->x_fixed;
        *(Pos_800D8C64 *)&shot->prev_x = *(Pos_800D8C64 *)&shot->x;
        shot->x_fixed += shot->speed_x << 8;
        shot->y_fixed += shot->speed_y << 8;
        shot->z_fixed += shot->speed_z << 8;
        shot->state.draw_x = shot->x = ((s16 *)&shot->x_fixed)[1];
        shot->state.draw_y = shot->y = ((s16 *)&shot->y_fixed)[1];
        shot->state.draw_z = shot->z = ((s16 *)&shot->z_fixed)[1];
        Weapon9_wave_hit_add(shot);
    }
}

typedef struct { s16 x, y, z, w; } Short4_800D8D68;
typedef struct { s32 x, y, z, w; } Vector_800D8D68;

/*
 * One frame of the flying piece fading out: it gets darker and shorter along its z axis by the count
 * at 0xE, and is freed when the count reaches 0.
 */
void Weapon9_wave_fade(WEAPON9_WORK *shot) {
    void Pl_shot_free();
    u8 *matrix = &shot->state.model_matrix[0];
    Short4_800D8D68 angle;
    Vector_800D8D68 scale;
    s32 step;
    s8 left;

    step = shot->fade_timer;
    shot->state.model_color = 0x2000000 | ((step << 5) << 16) | ((step << 5) << 8) | (step << 5);
    angle.x = (u16)shot->pitch;
    angle.y = (u16)shot->heading;
    angle.z = (u16)shot->roll;
    RotMatrixYXZ(&angle, matrix);
    scale.x = scale.y = 0x200;
    scale.z = (shot->fade_timer << 4) + 0x100;
    ScaleMatrix(matrix, &scale);
    left = --shot->fade_timer;
    if (left == 0) {
        Pl_shot_free(shot);
    }
}

/* Runs one frame of a weapon's player shot: calls the routine that the table
   holds for the shot's mode (byte 8). */
void Weapon9_sprite_run(SHOT_WORK *shot) {
    extern void (*Weapon9_sprite_mode_tbl[])();

    Weapon9_sprite_mode_tbl[shot->mode](shot);
}

/* First frame of the sprite (part 2): sets its draw words and size, and the first of its frame byte
   pairs. The meaning of the words at 0x88 to 0x9A is not fully known. */
void Weapon9_sprite_init(WEAPON9_SPRITE_WORK *shot)
{
    extern struct { u8 first; u8 second; } Weapon9_frame_uv_tbl[];

    shot->mode = 1;
    shot->frame_no = 0;
    shot->sprite_texture = 0x3D48002C;
    shot->state.sprite_color = 0x2E808080;
    shot->flags |= 0x22;
    shot->state.sprite_u = Weapon9_frame_uv_tbl[shot->frame_no].first;
    shot->state.sprite_v = Weapon9_frame_uv_tbl[shot->frame_no].second;
    shot->state.sprite_size = 0x60;
    M2C_FIELD(shot, s16 *, 0x9A) = 0xB;
}

typedef struct { u8 first, second; } Frame_800D8EDC;

/* One frame of the sprite: takes the next pair of frame bytes and frees the shot on the sixth. */
void Weapon9_sprite_step(WEAPON9_SPRITE_WORK *shot) {
    extern Frame_800D8EDC Weapon9_frame_uv_tbl[];
    extern void Pl_shot_free();

    shot->frame_no++;
    shot->state.sprite_u = Weapon9_frame_uv_tbl[shot->frame_no].first;
    shot->state.sprite_v = Weapon9_frame_uv_tbl[shot->frame_no].second;
    if (shot->frame_no >= 6) {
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
void Weapon9_blade_hit_add(WEAPON9_WORK *shot) {
    s32 Weapon_attack_get();
    void func_8007AC28();
    void ApplyMatrix();
    void Hit_capsule_add();
    extern u8 Player_work[];
    extern Matrix_800D8F50 Player_arm_matrix;
    extern s32 Weapon9_blade_length_tbl[];
    extern s32 Weapon9_blade_radius_tbl[];
    extern s32 Weapon9_blade_hit_y_tbl[][2];
    extern s32 Weapon9_blade_hit_xz_tbl[][2];
    s32 level;
    s32 attack;
    u8 *matrix;
    Matrix_800D8F50 arm_matrix;
    A3SVec tip;
    A3SVec muzzle;
    Vector_800D8F50 vec;

    level = (*(s8 *)&((PLAYER_WORK *)Player_work)->weapon9_attack_level);
    attack = Weapon_attack_get(Player_work, 9);
    arm_matrix = Player_arm_matrix;
    muzzle = Player_muzzle_pos;
    matrix = &shot->state.model_matrix[0];
    shot->state.model_matrix[0] = 0x1000;
    shot->state.model_matrix[1] = 0;
    shot->state.model_matrix[2] = 0x1000;
    shot->state.model_matrix[3] = 0;
    shot->state.model_matrix[4] = 0x1000;
    shot->state.model_matrix[5] = 0;
    shot->state.model_matrix[6] = 0;
    shot->state.model_matrix[7] = 0;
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
    vec.x = Weapon9_blade_hit_xz_tbl[level][0] + 0x1000;
    vec.z = Weapon9_blade_hit_xz_tbl[level][0] + 0x1000;
    vec.y = Weapon9_blade_hit_y_tbl[level][0] + 0x1000;
    ScaleMatrix(matrix, &vec);
    Hit_capsule_add(&tip, Weapon9_blade_radius_tbl[level], &shot->x, Weapon9_blade_radius_tbl[level], 0x200, 0x4000, shot->id,
                  &shot->state.hit_word, attack | 0x28000000, 0, 0x80);
    shot->state.hit_word = 0;
    shot->state.hit_word_second = 0;
}

extern s8 Player_weapon9_attack_level;
s32 Weapon_attack_get(void *, s32);
void Hit_capsule_add();

/* An extra hit capsule for one frame, from 60 to 120 units ahead of the player along the aim and 80
   units above the player's position. The weapon's attack level sets its width. It draws nothing. */
void Weapon9_near_hit_add(WEAPON9_WORK *shot)
{
    extern s32 Weapon9_near_radius_tbl[];
    A3SVec direction, end, start;
    A3Vec origin;
    s32 width;
    s32 attack;

    origin = (*(A3Vec *)&((PLAYER_WORK *)Player_work)->x_fixed);
    origin.y -= 0x500000;
    width = Weapon9_near_radius_tbl[Player_weapon9_attack_level];
    attack = Weapon_attack_get(Player_work, 9);
    Weapon9_aim_velocity_set(&direction, 0x3C);
    end.x = (origin.x + (direction.x << 9)) >> 16;
    end.y = (origin.y + (direction.y << 9)) >> 16;
    end.z = (origin.z + (direction.z << 9)) >> 16;
    start.x = (origin.x + (direction.x << 8)) >> 16;
    start.y = (origin.y + (direction.y << 8)) >> 16;
    start.z = (origin.z + (direction.z << 8)) >> 16;
    Hit_capsule_add(&end, width, &start, width, 0x200, 0x4000, shot->id, &shot->state.hit_word_third, attack | 0x28000000, 0, 0x80);
    shot->state.hit_word_third = 0;
    shot->state.hit_word_fourth = 0;
}

/* Adds the flying piece's hit capsule, narrow at the front (its position) and wide at last frame's
   position, with an attack picked by the weapon's attack level. It draws nothing. */
void Weapon9_wave_hit_add(WEAPON9_WORK *shot) {
    extern s32 Weapon9_wave_attack_tbl[];
    void Hit_capsule_add();
    s8 level = *(u8 *)&Player_weapon9_attack_level;

    Hit_capsule_add(&shot->x, 8, &shot->prev_x, 0x5C, 0x200, 0x4000, shot->id, &shot->state.hit_word_third,
                  Weapon9_wave_attack_tbl[level] | 0x08000000, 0, 0x80);
    shot->state.hit_word_third = 0;
    shot->state.hit_word_fourth = 0;
}

/* Takes a new player shot for the flying piece (part 1) of this weapon and notes this shot's id in
   its byte at 0xC. */
void Weapon9_wave_spawn(SHOT_WORK *shot) {
    u8 *Pl_shot_alloc();
    SHOT_WORK *piece = Pl_shot_alloc();

    if (piece != 0) {
        piece->flags = 1;
        piece->kind = shot->kind;
        piece->variant = 1;
        piece->xC = shot->id;
    }
}

extern A3SVec Player_body_pos;
u8 *Pl_shot_alloc();

/* Takes a new player shot for the sprite (part 2), placed 100 units along the aim from the first
   joint of the player. */
void Weapon9_sprite_spawn(WEAPON9_WORK *shot)
{
    A3SVec direction, base;
    A3Vec position;
    WEAPON9_SPRITE_WORK *sprite;

    base = Player_body_pos;
    Weapon9_aim_velocity_set(&direction, 0x64);
    position.x = (base.x << 16) + (direction.x << 8);
    position.y = (base.y << 16) + (direction.y << 8);
    position.z = (base.z << 16) + (direction.z << 8);
    sprite = Pl_shot_alloc();
    if (sprite != 0) {
        sprite->flags = 1;
        sprite->kind = shot->kind;
        sprite->variant = 2;
        sprite->owner_id = shot->id;
        sprite->state.sprite_x = position.x >> 16;
        sprite->state.sprite_y = position.y >> 16;
        sprite->state.sprite_z = position.z >> 16;
    }
}

typedef struct { s16 x, y, z, w; } Pos_800D9570;

/* Puts the shot on the muzzle of the weapon at Player_work 0x170: both forms of its position and the
   copy at 0xAC. */
void Weapon9_blade_pos_set(WEAPON9_WORK *shot) {
    Pos_800D9570 muzzle;

    muzzle = *(Pos_800D9570 *)&Player_muzzle_pos;
    shot->x_fixed = muzzle.x << 16;
    shot->y_fixed = muzzle.y << 16;
    shot->z_fixed = muzzle.z << 16;
    shot->state.draw_x = shot->x = muzzle.x;
    shot->state.draw_y = shot->y = muzzle.y;
    shot->state.draw_z = shot->z = muzzle.z;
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


#include "common.h"
#include "rock_neo/obj_work.h"
#include "auto_draft.h"

extern s16 Weapon5_level_tbl[][4];
extern s8 D_800B56CC;
void Hit_sphere_add();
void Shadow_queue_obj();
void Obj_mover_add();

/* Per-frame routine of a weapon 5 shot (the Grenade Arm): runs the routine for
   its mode (byte 8), then adds an attack sphere of radius 8 at the draw
   position (0x90) with the value for the weapon's attack level, queues a floor
   shadow and queues the shot to be tested against the solid objects of the
   frame. The hit mask is 0x6000 when the owner byte at 0xC is not 0 and 0x4000
   when it is. */
void Weapon5_shot_run(SHOT_WORK *shot)
{
    extern void (*Weapon5_shot_mode_tbl[])();
    u16 centre[4];

    Weapon5_shot_mode_tbl[shot->mode](shot);
    centre[0] = M2C_FIELD(shot, u16 *, 0x90);
    centre[1] = M2C_FIELD(shot, u16 *, 0x92);
    centre[2] = M2C_FIELD(shot, u16 *, 0x94);
    if ((s8)shot->xC != 0) {
        Hit_sphere_add(centre, 8, 0, 0x6000, shot->id, (u8 *)shot + 0xC4, Weapon5_level_tbl[D_800B56CC][0] | 0x8000000, 0, 0x80);
    } else {
        Hit_sphere_add(centre, 8, 0, 0x4000, shot->id, (u8 *)shot + 0xC4, Weapon5_level_tbl[D_800B56CC][0] | 0x8000000, 0, 0x80);
    }
    Shadow_queue_obj(shot, 0x18, 0x200, 0);
    Obj_mover_add(shot);
}

typedef struct { s16 vx, vy, vz, pad; } Sv_800D8928;
typedef struct { s32 vx, vy, vz, pad; } Vec_800D8928;
typedef struct { s16 m[3][3]; s32 t[3]; } Mat_800D8928;
typedef struct { s16 scale; s16 pad[3]; } Row_800D8928;
typedef struct { s32 first, second; } Frame_800D8928;

/* First frame of a weapon 5 shot: throws it along the aiming camera's pitch and
   the yaw at 0x64 at a speed set by the distance level, with gravity 0x200. It
   sets the old position four frames of travel behind along X and Z, the hit
   box, the sprite and sound 0x127, and runs the bounce test once; if the shot
   has already come to rest it goes straight to the fuse (mode 3). The homing
   slot given back is the one numbered by the byte at 0xC, which is the owner (0
   for the player); the other weapons use 0xD. It looks like a slip of the
   original: a grenade fired with a target keeps its slot until the next area,
   and slot 0 is freed whoever holds it. `shot[0] = shot[0]` is there for the
   match. */
void Weapon5_shot_init(SHOT_WORK *shot) {
    extern void Homing_slot_free();
    extern s16 Camera_aim_pitch();
    extern void RotMatrixYXZ();
    extern void ApplyMatrix();
    extern void Vec_fixed_to_short();
    extern void Weapon5_player_distance_store();
    extern s16 Weapon5_shot_bounce();
    extern void Sound_call2();
    extern s8 D_800B56CE[];
    extern Row_800D8928 D_80089C70[];
    extern u8 Weapon5_shot_box[];
    extern Frame_800D8928 Weapon5_frame_uv_tbl[];
    Sv_800D8928 dir;
    Sv_800D8928 angles;
    Vec_800D8928 aimed;
    Mat_800D8928 matrix;

    Homing_slot_free((s8)shot->xC);
    shot->act = 0;
    shot->xB = 0;
    shot->step = 0;
    shot->xE = 0;
    M2C_FIELD(shot, s32 *, 0xC4) = 0;
    M2C_FIELD(shot, s32 *, 0xC8) = 0;
    shot->flags = shot->flags;
    shot->enable |= 0x20;
    angles.vx = Camera_aim_pitch();
    angles.vy = M2C_FIELD(shot, u16 *, 0x64) & 0xFFF;
    angles.vz = 0;
    RotMatrixYXZ(&angles, &matrix);
    dir.vx = 0;
    dir.vy = 0;
    dir.vz = -0x1000;
    ApplyMatrix(&matrix, &dir, &aimed);
    dir.vx = aimed.vx;
    dir.vy = aimed.vy;
    dir.vz = aimed.vz;
    shot->speed_x = (dir.vx * D_80089C70[D_800B56CE[0]].scale) >> 4;
    shot->speed_y = (dir.vy * D_80089C70[D_800B56CE[0]].scale) >> 4;
    shot->speed_z = (dir.vz * D_80089C70[D_800B56CE[0]].scale) >> 4;
    shot->accel_x = 0;
    shot->accel_z = 0;
    M2C_FIELD(shot, s16 *, 0x7C) = 0;
    M2C_FIELD(shot, s32 *, 0x88) = 0x3D48000E;
    M2C_FIELD(shot, s32 *, 0x8C) = 0x2C808080;
    shot->accel_y = 0x200;
    Vec_fixed_to_short(&shot->x_fixed, &shot->x);
    shot->prev_x_fixed = shot->x_fixed - (shot->speed_x << 10);
    shot->prev_y_fixed = shot->y_fixed;
    shot->prev_z_fixed = shot->z_fixed - (shot->speed_z << 10);
    Vec_fixed_to_short(&shot->prev_x_fixed, &shot->prev_x);
    shot->body_box = Weapon5_shot_box;
    M2C_FIELD(shot, u8 *, 0x96) = Weapon5_frame_uv_tbl[0].first;
    M2C_FIELD(shot, u8 *, 0x97) = Weapon5_frame_uv_tbl[0].second;
    M2C_FIELD(shot, s16 *, 0x98) = 0x18;
    shot->flags |= 2;
    shot->airborne = 1;
    Weapon5_player_distance_store(shot);
    M2C_FIELD(shot, s16 *, 0x90) = shot->x;
    M2C_FIELD(shot, s16 *, 0x92) = (u16)shot->y - 8;
    M2C_FIELD(shot, s16 *, 0x94) = shot->z;
    shot->xE &= 0xFB;
    shot->mode++;
    Sound_call2(0x127, &shot->x);
    if (Weapon5_shot_bounce(shot)) {
        shot->mode = 3;
        shot->xD = 0;
    }
}

#include "types.h"
typedef struct { s32 x, y, z, w; } Fixed4_800D8B90;
typedef struct { s16 x, y, z, w; } Short4_800D8B90;

/* One frame of a thrown weapon 5 shot. A hit makes a blast and frees it. Else
   it moves and bounces; in stages 0x10 and 0x11 it is freed with no blast once
   its height is -1 or more (downwards is positive). After 150 frames, or when
   it comes to rest, it goes to the fuse (mode 3). It steps through six sprite
   frames. */
void Weapon5_shot_fly(SHOT_WORK *shot) {
    void Weapon5_player_distance_store();
    s32 Shot_hit_check();
    u8 *Effect_alloc();
    void Pl_shot_free();
    void Weapon5_blast_fill();
    void Obj_move_accel_limited();
    void Vec_fixed_to_short();
    s16 Weapon5_shot_bounce();
    extern u8 Game_stage_no;
    extern s32 Weapon5_frame_uv_tbl[][2];
    extern s32 W_800D95C0[][2];
    u8 *blast;
    u8 age;
    s32 unused[2];

    Weapon5_player_distance_store(shot);
    if (Shot_hit_check(shot, 0) || M2C_FIELD(shot, s16 *, 0x7C) != 0) {
        M2C_FIELD(shot, s32 *, 0x9C) = 0;
        blast = Effect_alloc();
        if (blast != 0) {
            Weapon5_blast_fill(shot, blast);
        }
        shot->flags = 0;
        Pl_shot_free(shot);
        return;
    }
    *(Fixed4_800D8B90 *)&shot->prev_x_fixed = *(Fixed4_800D8B90 *)&shot->x_fixed;
    *(Short4_800D8B90 *)&shot->prev_x = *(Short4_800D8B90 *)&shot->x;
    M2C_FIELD(shot, u32 *, 0x8C) = 0x2C808080;
    Obj_move_accel_limited(shot);
    Vec_fixed_to_short(&shot->prev_x_fixed, &shot->prev_x);
    Vec_fixed_to_short(&shot->x_fixed, &shot->x);
    if ((u32)(Game_stage_no - 0x10) < 2 && shot->y >= -1) {
        shot->flags = 0;
        Pl_shot_free(shot);
        return;
    }

    if (Weapon5_shot_bounce(shot) != 0) {
        shot->mode = 3;
        shot->xD = 0;
    }
    age = shot->step;
    if (age >= 0x96) {
        shot->mode = 3;
        shot->xD = 0;
    } else {
        shot->step = age + 1;
        if (++shot->act >= 6) {
            shot->act = 0;
        }
    }
    M2C_FIELD(shot, u16 *, 0x90) = (u16)shot->x;
    M2C_FIELD(shot, u16 *, 0x92) = (u16)shot->y - 8;
    M2C_FIELD(shot, u16 *, 0x94) = (u16)shot->z;
    M2C_FIELD(shot, u8 *, 0x96) = Weapon5_frame_uv_tbl[shot->act][0];
    M2C_FIELD(shot, u8 *, 0x97) = W_800D95C0[shot->act][0];
}

u8 *Effect_alloc();
void Pl_shot_free();
void Weapon5_blast_fill();

/* Mode 2, which blows the shot up at once: sets its sprite and draw position, makes
   the blast and frees the shot. Nothing in this program sets mode 2. */
void Weapon5_shot_blast(SHOT_WORK *shot)
{
    u8 *blast;

    M2C_FIELD(shot, s32 *, 0x88) = 0x3D48000E;
    M2C_FIELD(shot, s32 *, 0x8C) = 0x2C808080;
    M2C_FIELD(shot, u8 *, 0x96) = 0xD8;
    M2C_FIELD(shot, u8 *, 0x97) = 0xD8;
    M2C_FIELD(shot, s16 *, 0x98) = 0x20;
    M2C_FIELD(shot, u16 *, 0x90) = shot->x = M2C_FIELD(shot, u16 *, 0x1E);
    M2C_FIELD(shot, u16 *, 0x92) = shot->y = M2C_FIELD(shot, u16 *, 0x22);
    M2C_FIELD(shot, u16 *, 0x94) = shot->z = M2C_FIELD(shot, u16 *, 0x26);
    blast = Effect_alloc();
    if (blast != 0) {
        Weapon5_blast_fill(shot, blast);
    }
    shot->flags = 0;
    Pl_shot_free(shot);
}

typedef struct { s32 x, y, z, w; } Fix_800D8DF4;
typedef struct { s16 x, y, z, w; } Pos_800D8DF4;
typedef struct { s32 first, second; } Frame_800D8DF4;

/* Mode 3, the fuse of a weapon 5 shot: it goes on moving and bouncing for 30
   frames, blinking every other frame and then, in the second half, every frame.
   When the time is up, or on a hit, it makes the blast and is freed. In stages
   0x10 and 0x11 it is freed with no blast at height -1 or more. The sprite only
   changes while the shot still moves along X. */
void Weapon5_shot_fuse(SHOT_WORK *shot) {
    extern s32 Shot_hit_check();
    extern void Obj_move_accel_limited();
    extern void Vec_fixed_to_short();
    extern s16 Weapon5_shot_bounce();
    extern void Weapon5_player_distance_store();
    extern u8 *Effect_alloc();
    extern void Weapon5_blast_fill();
    extern void Pl_shot_free();
    extern u8 Game_stage_no;
    extern Frame_800D8DF4 Weapon5_frame_uv_tbl[];
    u8 *blast;
    s16 blink;

    if (Shot_hit_check(shot, 0) != 0 || M2C_FIELD(shot, s16 *, 0x7C) != 0) {
        M2C_FIELD(shot, s32 *, 0x9C) = 0;
    } else {
        *(Fix_800D8DF4 *)&shot->prev_x_fixed = *(Fix_800D8DF4 *)&shot->x_fixed;
        *(Pos_800D8DF4 *)&shot->prev_x = *(Pos_800D8DF4 *)&shot->x;
        Obj_move_accel_limited(shot);
        Vec_fixed_to_short(&shot->prev_x_fixed, &shot->prev_x);
        Vec_fixed_to_short(&shot->x_fixed, &shot->x);
        if ((Game_stage_no == 0x10 || Game_stage_no == 0x11) && shot->y >= -1) {
            goto remove;
        }
        Weapon5_shot_bounce(shot);
        M2C_FIELD(shot, s16 *, 0x90) = shot->x;
        M2C_FIELD(shot, s16 *, 0x92) = (u16)shot->y - 8;
        M2C_FIELD(shot, s16 *, 0x94) = shot->z;
        M2C_FIELD(shot, u8 *, 0x96) = Weapon5_frame_uv_tbl[shot->act].first;
        M2C_FIELD(shot, u8 *, 0x97) = Weapon5_frame_uv_tbl[shot->act].second;
        if (shot->speed_x != 0) {
            if (++shot->act >= 6) {
                shot->act = 0;
            }
        }
        Weapon5_player_distance_store(shot);
        if ((s8)shot->xD < 0x1E) {
            blink = -1;
            if ((s8)shot->xD < 0xF) {
                blink = 1;
            }
            if ((s8)shot->xD & blink) {
                if (M2C_FIELD(shot, u8 *, 0x8C) == 0xFF) {
                    M2C_FIELD(shot, s32 *, 0x8C) = 0x2C808080;
                } else {
                    M2C_FIELD(shot, s32 *, 0x8C) = 0x2CFFFFFF;
                }
            }
            shot->xD++;
            return;
        }
    }
    blast = Effect_alloc();
    if (blast != 0) {
        Weapon5_blast_fill(shot, blast);
    }
remove:
    shot->flags = 0;
    Pl_shot_free(shot);
}

#include "types.h"
typedef struct { s32 x, y, z, w; } Fixed4_800D8FEC;
typedef struct { s16 x, y, z, w; } Short4_800D8FEC;

/* Mode 4, which only sets the shot up to be drawn and tested: sprite, draw position
   16 above its position, old position, size 0x20. It does not move on by itself;
   what puts a shot in this mode is unknown. */
void Weapon5_shot_show(SHOT_WORK *shot) {
    void Vec_fixed_to_short();

    M2C_FIELD(shot, u32 *, 0x88) = 0x3D48000E;
    M2C_FIELD(shot, u32 *, 0x8C) = 0x2C808080;
    Vec_fixed_to_short(&shot->x_fixed, &shot->x);
    M2C_FIELD(shot, u16 *, 0x90) = (u16)shot->x;
    M2C_FIELD(shot, u16 *, 0x92) = (u16)shot->y - 0x10;
    M2C_FIELD(shot, u16 *, 0x94) = (u16)shot->z;
    *(Fixed4_800D8FEC *)&shot->prev_x_fixed = *(Fixed4_800D8FEC *)&shot->x_fixed;
    *(Short4_800D8FEC *)&shot->prev_x = *(Short4_800D8FEC *)&shot->x;
    M2C_FIELD(shot, u8 *, 0x96) = 0xD8;
    M2C_FIELD(shot, u8 *, 0x97) = 0xD8;
    M2C_FIELD(shot, u16 *, 0x98) = 0x20;
    shot->flags |= 2;
}

#ifndef STAGE_LANDING_EFFECT_H
#include "stage_landing_effect.h"
#endif
#ifndef STAGE_THROWN_OBJECT_H
#include "stage_thrown_object.h"
#endif
s32 Sound_call2(s32, void *);
void Vec_map_reflect(void *, s32);
s32 Obj_map_collide(void *);
void Weapon5_player_distance_store();
void Effect19_fill(EFFECT_WORK *, EFFECT_WORK *);
extern s8 Game_stage_no;

/* Calls Weapon5_player_distance_store and tests the thrown shot against the map. On a floor hit
   (flag 0x1000) a slow shot stops for good, and a fast one keeps 5/8 of its
   vertical speed and half of its other speeds. Every touch turns the velocity
   away from the surface, and makes a sound and a puff; at height -1 in stage
   0x0B the shot is instead freed with another sound and another effect (guess:
   a splash). There the effect is filled in even if no slot was free,
   that is at address 0: a slip of the original.
   Returns 1 once the shot has stopped. */
s32 Weapon5_shot_bounce(ThrownObject *shot) {
    s32 stopped = 0;
    s32 touched;
    LandingEffect *effect;

    shot->x74 = 1;
    Weapon5_player_distance_store();
    touched = Obj_map_collide(shot);
    if (touched != 0) {
        if (touched & 0x1000) {
            if (ABS_BY_SIGN(shot->speedY) <= 0x1000) {
                stopped = 1;
                shot->speedX = 0;
                shot->speedY = 0;
                shot->speedZ = 0;
                shot->accelX = 0;
                shot->accelY = 0;
                shot->accelZ = 0;
            } else {
                shot->speedY = ABS_BY_SIGN(shot->speedY * 0xA0) >> 8;
                shot->speedX >>= 1;
                shot->speedZ >>= 1;
            }
            if (Game_stage_no == 0xB && shot->pos.y == -1) {
                Pl_shot_free(shot);
                Sound_call2(0x102, &shot->pos);
                effect = (LandingEffect *)Effect_alloc();
                if (effect != 0) {
                    effect->sprite = *(SpriteWords *)&shot->texture;
                }
                Effect19_fill(shot, effect);
            } else {
                Sound_call2(0x129, &shot->pos);
                effect = (LandingEffect *)Effect_alloc();
                if (effect != 0) {
                    effect->active = 1;
                    effect->kind = 0x83;
                    effect->x3 = 0;
                    effect->sprite = *(SpriteWords *)&shot->texture;
                }
            }
        } else {
            if (Game_stage_no != 0xB || shot->pos.y != -1) {
                Sound_call2(0x129, &shot->pos);
            }
            effect = (LandingEffect *)Effect_alloc();
            if (effect != 0) {
                effect->active = 1;
                effect->kind = 0x83;
                effect->x3 = 0;
                effect->sprite = *(SpriteWords *)&shot->texture;
            }
        }
        Vec_map_reflect(&shot->speedX, touched);
    }
    return stopped;
}

#define W4A(n) (*(u16 *)((u8 *)object + (n)))
#undef W4S
#define W4S(n) (*(s16 *)((u8 *)object + (n)))
#define W4L(n) (*(s32 *)((u8 *)object + (n)))
/* Adds the acceleration (0x4C) to the velocity (0x44), limits each axis to
   0x6000 either way and moves the 16.16 position. The s16 position is not
   updated: the last three lines copy it onto itself, as the original does.
   Declared s32 but returns nothing. */
s32 Obj_move_accel_limited(ThrownObject *object) {
    W4A(0x44) += W4A(0x4C);
    W4A(0x46) += W4A(0x4E);
    W4A(0x48) += W4A(0x50);
    if (W4S(0x44) < -0x6000) {
        W4S(0x44) = -0x6000;
    } else if (W4S(0x44) > 0x6000) {
        W4S(0x44) = 0x6000;
    }
    if (W4S(0x46) < -0x6000) {
        W4S(0x46) = -0x6000;
    } else if (W4S(0x46) > 0x6000) {
        W4S(0x46) = 0x6000;
    }
    if (W4S(0x48) < -0x6000) {
        W4S(0x48) = -0x6000;
    } else if (W4S(0x48) > 0x6000) {
        W4S(0x48) = 0x6000;
    }
    W4L(0x1C) += W4S(0x44) << 8;
    W4L(0x20) += W4S(0x46) << 8;
    W4L(0x24) += W4S(0x48) << 8;
    W4A(0x14) = W4A(0x14);
    W4A(0x16) = W4A(0x16);
    W4A(0x18) = W4A(0x18);
}

#include "stage_a3_vec.h"
extern s8 D_800B56CC;

/* Fills an effect slot as weapon 5's blast (kind 0x80, variant 2, set to
   attack) at the shot's position; the byte at 0xD, the row of the blast's
   size and attack in the main program, is 1 at attack level 0 and 2 above it. */
void Weapon5_blast_fill(SHOT_WORK *shot, u8 *blast)
{
    blast[0] = 5;
    blast[2] = 0x80;
    blast[3] = 2;
    blast[0xE] = 1;
    if (D_800B56CC == 0) {
        blast[0xD] = 1;
    } else {
        blast[0xD] = 2;
    }
    *(A3SVec *)(blast + 0x38) = *(A3SVec *)&shot->x;
}

/* Stores in Weapon5_player_distance the distance from the player to the shot over 64, or
   0x80 when the distance is 0x1C00 or more. No reader of the value has been
   found. */
void Weapon5_player_distance_store(SHOT_WORK *shot) {
    extern u32 Vec_distance2();
    extern u8 Player_pos[];
    extern u32 Weapon5_player_distance;
    u32 distance = Vec_distance2(Player_pos, &shot->x);

    Weapon5_player_distance = (distance < 0x1C00) ? (distance >> 6) : 0x80;
}

s32 SquareRoot0(s32);

/* 3D distance between two s16 points. */
s32 Vec_distance2(void *a, void *b) {
    s16 *first = a;
    s16 *second = b;

    return SquareRoot0((first[0] - second[0]) * (first[0] - second[0]) + (first[1] - second[1]) * (first[1] - second[1]) + (first[2] - second[2]) * (first[2] - second[2]));
}

#include "stage_drop_pos.h"

/* Fills an effect slot as a stage effect of kind 0x19, variant 0, at the
   object's position. */
void Effect19_fill(EFFECT_WORK *object, EFFECT_WORK *effect) {
    EFFECT_WORK *slot = (u8 *)effect;

    slot->flags = 1;
    slot->kind = 0x19;
    slot->variant = 0;
    M2C_FIELD(slot, DropPos *, 0x38) = M2C_FIELD(object, DropPos *, 0x14);
}


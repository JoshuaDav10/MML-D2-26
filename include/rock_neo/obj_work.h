#ifndef ROCK_NEO_OBJ_WORK_H
#define ROCK_NEO_OBJ_WORK_H

#include "types.h"

/* The records of objects: the fields that mean the same for every kind.
 * Bytes named by offset (xC) mean something else for each kind, and so do
 * the bytes behind the last field.
 *
 * speed and accel: when Obj_move_by_heading moves the object, x is forward
 * and z is to the side. Negative y is up. */
#define OBJ_WORK_HEAD \
    u8 flags, id, kind, variant; \
    u8 x4, x5; \
    u8 enable;                       /* 0x06: bit 0 runs, bit 1 is drawn */ \
    u8 x7; \
    u8 mode, act, step, xB; \
    u8 xC, xD, xE, xF; \
    void *examine_box;               /* 0x10 */

#define OBJ_WORK_MOVE \
    s16 x, y, z, x1A;                /* 0x14 */ \
    s32 x_fixed, y_fixed, z_fixed;   /* 0x1C: 16.16 position */ \
    u8 x28[0x2C - 0x28]; \
    s16 prev_x, prev_y, prev_z, x32; /* 0x2C: position of the last frame */ \
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */ \
    u8 x40[0x44 - 0x40]; \
    s16 speed_x, speed_y, speed_z;       /* 0x44 */ \
    s16 frames_left;                 /* 0x4A: frames to the target, set by Obj_aim_velocity */ \
    s16 accel_x, accel_y, accel_z, x52;     /* 0x4C: accel_y is gravity */ \
    s16 pitch, heading, roll, x5A;          /* 0x54: rotation */ \
    s16 prev_pitch, prev_heading, prev_roll, x62; /* 0x5C */ \
    s16 turn_a, turn_b;              /* 0x64: turn rate or wanted heading, as each kind likes */ \
    u8 x68[0x6E - 0x68]; \
    s16 life;                        /* 0x6E */ \
    s32 unk_70;                      /* 0x70: many kinds set it to 0 at the start; nothing found that reads it */ \
    s8 airborne;                     /* 0x74 */ \
    u8 x75[0x78 - 0x75]; \
    void *body_box;                  /* 0x78 */ \
    u8 x7C[0x80 - 0x7C]; \
    u32 player_dist;                 /* 0x80: squared, on the ground */ \
    u32 x84;

#define OBJ_WORK_MODEL \
    void *model;                     /* 0x88: model data */ \
    u8 x8C[0x94 - 0x8C]; \
    u8 *anim_steps, *anim_step;      /* 0x94: steps of the animation, and the current one */ \
    u8 x9C[0xA4 - 0x9C]; \
    u8 anim_frame, anim_time, anim_marks; /* 0xA4: copied from the step: pose, frames left, marks */ \
    s8 anim_end;                     /* 0xA7: negative when the animation is over */ \
    u8 xA8[0xAC - 0xA8]; \
    u8 anim_no, prev_anim_no;        /* 0xAC: prev_anim_no is from the last frame */ \
    u8 xAE[0xB0 - 0xAE]; \
    s16 life_max, life_before;       /* 0xB0: life_before is from before the last hit */ \
    u8 xB4[0x158 - 0xB4]; \
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */

/* Actors and big actors. */
typedef struct OBJ_WORK {
    OBJ_WORK_HEAD
    OBJ_WORK_MOVE
    OBJ_WORK_MODEL
} OBJ_WORK;

/* Actors that run the townsperson routines (Npc_). */
typedef struct NPC_WORK {
    u8 flags, id, kind, variant;
    u8 x4, x5;
    u8 enable;                       /* 0x06: bit 0 runs, bit 1 is drawn */
    u8 x7;
    u8 mode, act, step, xB;
    u8 voice;                        /* 0x0C: given to Talk_start */
    u8 options;                      /* 0x0D: low 3 bits: act after a talk; 0x40: do not turn to the player; 0x80: skip the turn back */
    u8 param0, param1;               /* 0x0E: placement numbers that size the path or area; param1 is also the turn per frame on a bend */
    void *examine_box;               /* 0x10 */
    OBJ_WORK_MOVE
    OBJ_WORK_MODEL
    u8 x160[0x348 - 0x160];
    u16 talk_flags;                  /* 0x348: 2 can be examined, 4 is talking */
    u8 talk_saved_anim, talk_step;
    s16 talk_saved_heading, talk_turn_rate;
    s16 timer;                       /* 0x350 */
    s16 home_heading, home_x, home_y, home_z; /* 0x352: where it was placed */
    s16 x35A;
    union {                          /* 0x35C */
        struct {                     /* patrol and circuit */
            s16 back;                /* on the way back, or on the second side */
            s16 left;                /* frames of the line left */
            s16 side_left;           /* circuit: frames left on the side */
            s16 reversed;            /* circuit: going round the other way */
            s16 turn_target;
            s16 length;              /* frames of one side */
        } path;
        struct {                     /* wander */
            s16 reach_x, reach_z;    /* size of the area round the home point */
            s16 saved_step, saved_anim;
            s16 turn_target;
            s16 next_step;           /* step after a turn */
        } wander;
    } u;
    u16 active_range;                /* 0x368: runs with the player this near */
} NPC_WORK;

/* Event work, 0x24 bytes. */
typedef struct EVE_OBJ_WORK {
    OBJ_WORK_HEAD
    u8 x14[0x24 - 0x14];
} EVE_OBJ_WORK;

/* Shots, 0x10C bytes. The bytes from 0x88 are as named only for shots drawn as
 * one sprite; the others keep offsets there. */
typedef struct SHOT_WORK {
    OBJ_WORK_HEAD
    OBJ_WORK_MOVE
    s32 sprite_texture;              /* 0x88: palette and texture page */
    s32 sprite_color;                /* 0x8C: GPU code and colour */
    s16 sprite_x, sprite_y, sprite_z; /* 0x90 */
    u8 sprite_u, sprite_v;           /* 0x96: texture corner */
    s16 sprite_size;                 /* 0x98 */
    u8 x9A[0x10C - 0x9A];
} SHOT_WORK;

/* Effects, 0x48 bytes. The bytes from 0x14 are as named only for effects that
 * are one sprite; the others keep offsets there. */
typedef struct EFFECT_WORK {
    u8 flags, id, kind, variant;
    u8 x4, x5, enable, x7;
    u8 mode, act, step, xB;
    u8 xC, xD, xE, xF;
    u8 x10[0x14 - 0x10];
    s32 sprite_texture;              /* 0x14: palette and texture page */
    s32 sprite_color;                /* 0x18: GPU code and colour */
    s16 x, y, z;                     /* 0x1C */
    u8 sprite_u, sprite_v;           /* 0x22: texture corner */
    s16 sprite_size;                 /* 0x24 */
    u8 x26[0x48 - 0x26];
} EFFECT_WORK;

/* Small objects, 0x50 bytes. */
typedef struct SMALL_OBJ_WORK {
    OBJ_WORK_HEAD
    s32 x14;
    s32 rotation[5];                 /* 0x18: 3 by 3 matrix of s16 */
    s32 translation[3];              /* 0x2C: of the matrix */
    s16 x, y, z;                     /* 0x38 */
    s16 param;                       /* 0x3E: word of the placement list */
    s32 color;                       /* 0x40 */
    u8 x44[0x50 - 0x44];
} SMALL_OBJ_WORK;

#endif

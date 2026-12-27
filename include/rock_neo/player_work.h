#ifndef ROCK_NEO_PLAYER_WORK_H
#define ROCK_NEO_PLAYER_WORK_H

#include "types.h"

/* The player (Player_work) as the stage programs see it. PL_WORK of player.h is the main
 * program's own view of the same bytes. speed_x is forward and speed_z is to the side. */
typedef struct PLAYER_WORK {
    u8 flags, id, kind, variant;                 /* 0x0 */
    u8 x4, x5, enable, x7;                       /* 0x4 */
    u8 mode, act, step, side;                    /* 0x8 */
    u8 script_no, script_step, script_timer, xF; /* 0xC */
    void *examine_box;                           /* 0x10 */
    s16 x, y, z;                                 /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;               /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;                  /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;               /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;               /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;                    /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll;     /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                          /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                                    /* 0x6E */
    u8 x70[0x71 - 0x70];
    u8 hurt_side;                                /* 0x71 */
    u8 x72[0x73 - 0x72];
    s8 stagger, airborne, was_airborne, ridden;  /* 0x73 */
    s8 was_ridden;                               /* 0x77 */
    void *body_box;                              /* 0x78 */
    u16 contact;                                 /* 0x7C */
    u8 x7E[0x88 - 0x7E];
    void *model;                                 /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;                  /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_start, anim_time;                    /* 0xA4 */
    u8 xA6[0xA7 - 0xA6];
    s8 anim_end;                                 /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, anim_prev;                       /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max;                                /* 0xB0 */
    u8 xB2[0xB4 - 0xB2];
    s16 turn_speed;                              /* 0xB4 */
    u8 xB6[0xBD - 0xB6];
    u8 control;                                  /* 0xBD */
    u8 xBE[0xC0 - 0xBE];
    u8 *carrier;                                 /* 0xC0 */
    s16 aim_x, aim_y, aim_z;                     /* 0xC4 */
    u8 xCA[0xF8 - 0xCA];
    u8 *anim2_steps, *anim2_step;                /* 0xF8 */
    u8 anim2_start, anim2_time;                  /* 0x100 */
    u8 x102[0x103 - 0x102];
    s8 anim2_end;                                /* 0x103 */
    u8 anim2_no, anim2_prev;                     /* 0x104 */
    u16 anim2_parts;                             /* 0x106 */
    s16 aim_pitch;                               /* 0x108 */
    u16 wanted_heading;                          /* 0x10A */
    s16 pitch_speed, face_turn_rate;             /* 0x10C */
    s8 blink, blink_time, move_dir, prev_move_dir; /* 0x110 */
    u8 x114[0x116 - 0x114];
    u16 yaw_offset;                              /* 0x116 */
    u8 x118[0x11C - 0x118];
    u16 keys_held, keys_pressed, keys_released;  /* 0x11C */
    u8 x122[0x124 - 0x122];
    u16 key_forward, key_back, key_turn_left, key_turn_right; /* 0x124 */
    u16 key_run_left, key_run_right, key_step_left, key_step_right; /* 0x12C */
    u16 key_dash, key_examine, key_jump, key_weapon_left; /* 0x134 */
    u16 key_weapon_right, key_manual_aim, key_aim; /* 0x13C */
    u8 x142[0x164 - 0x142];
    u16 face_turn_key;                           /* 0x164 */
    u8 x166[0x168 - 0x166];
    s8 face_a, face_b, knockdown_resist;         /* 0x168 */
    u8 move_options;                             /* 0x16B */
    s8 armor;                                    /* 0x16C */
    u8 x16D[0x170 - 0x16D];
    s8 weapon_right_no, weapon_left_no;          /* 0x170 */
    u8 x172[0x174 - 0x172];
    u8 arm_flags, fire_enable, fire_queue, fire_pending; /* 0x174 */
    s8 arm_state;                                /* 0x178 */
    u8 x179[0x182 - 0x179];
    s16 examine_dist;                            /* 0x182 */
    u8 *examine_obj;                             /* 0x184 */
    s32 hit_word;                                /* 0x188 */
    u8 x18C[0x190 - 0x18C];
    s16 hit_from_x, hit_from_y, hit_from_z;      /* 0x190 */
    u8 x196[0x428 - 0x196];
    s32 saved_x_fixed, saved_y_fixed, saved_z_fixed; /* 0x428 */
    u8 x434[0x438 - 0x434];
    s16 saved_x, saved_y, saved_z;               /* 0x438 */
    u8 x43E[0x440 - 0x43E];
    s16 saved_pitch, saved_heading, saved_roll;  /* 0x440 */
    u8 x446[0x448 - 0x446];
    u8 script_anim;                              /* 0x448 */
    s8 invincible;                               /* 0x449 */
    u8 dash_hold;                                /* 0x44A */
    u8 x44B[0x44E - 0x44B];
    s8 weapon_mode, weapon_on;                   /* 0x44E */
    u8 x450[0x4FC - 0x450];
    s8 weapon1_attack_level;                     /* 0x4FC */
    u8 x4FD[0x4FE - 0x4FD];
    s8 weapon1_dist_level;                       /* 0x4FE */
    u8 x4FF[0x53C - 0x4FF];
    s8 weapon9_attack_level;                     /* 0x53C */
    u8 x53D[0x54C - 0x53D];
    s8 weapon11_attack_level;                    /* 0x54C */
} PLAYER_WORK;

#endif

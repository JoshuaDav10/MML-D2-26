#ifndef ROCK_NEO_ACTOR_KINDS_H
#define ROCK_NEO_ACTOR_KINDS_H

#include "types.h"

/* One record for each kind of actor, where its own bytes are known. The shared
 * fields are those of obj_work.h; numbered bytes are not understood, or mean
 * more than one thing. The same list is in names/fields/kinds.csv. */

typedef struct ACTOR00_STATE {
    u16 work_flags;                      /* 0x348: Bit 1 action done, 4 takes hits, 8 may react to a hit, 0x10 goes after the player */
    u16 random;                          /* 0x34A: Random number drawn each frame */
    s16 step_timer;                      /* 0x34C: Frames left in the current step */
    s16 blink_count;                     /* 0x34E: Cycles 0 to 3 to flicker the actor once life is gone */
    u16 attack_value;                    /* 0x350: Attack value of the body hit sphere */
    s16 damage_sum;                      /* 0x352: Hit damage added up toward a knock-away */
    u8 x354[0x35C - 0x354];
    u32 hit_word;                        /* 0x35C: Reply of the body hit sphere with damage in the low 24 bits */
    u8 x360[0x364 - 0x360];
    s16 hit_from[3];                     /* 0x364: Point or direction the hit came from */
    u16 hit_from_is_point;               /* 0x36A: Bit 0 set when hit_from is a position rather than a direction */
    u8 sight_probe;                      /* 0x36C: Start of the sight probe record */
    u8 x36D[0x380 - 0x36D];
    u8 *carried_shot;                    /* 0x380: The shot being carried */
} ACTOR00_STATE;

typedef struct ACTOR00_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 routine;                          /* 0x4: Routine number of the actor */
    u8 x5, enable, x7, mode;             /* 0x5 */
    u8 act, step, xB;                    /* 0x9 */
    s8 carrying;                         /* 0xC: Non-zero while a shot is carried */
    s8 repeat_count;                     /* 0xD: Times left to repeat the current idle action */
    s8 target_no;                        /* 0xE: Number of the object the lifted shot is thrown at */
    u8 xF;                               /* 0xF */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a;                          /* 0x64 */
    s16 turn_speed;                      /* 0x66: Turn per frame and curve rate while idle */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0xFB - 0xB4];
    s8 part0_hidden;                     /* 0xFB: Model part 0 hidden when -1 */
    u8 xFC[0x103 - 0xFC];
    s8 part2_hidden;                     /* 0x103: Model part 2 hidden when -1 */
    u8 x104[0x107 - 0x104];
    s8 part3_hidden;                     /* 0x107: Model part 3 hidden when -1 */
    u8 x108[0x10B - 0x108];
    s8 part4_hidden;                     /* 0x10B: Model part 4 hidden when -1 */
    u8 x10C[0x10F - 0x10C];
    s8 part5_hidden;                     /* 0x10F: Model part 5 hidden when -1 */
    u8 x110[0x158 - 0x110];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x348 - 0x160];
    ACTOR00_STATE state;                 /* 0x348 */
} ACTOR00_WORK;

typedef struct ACTOR00_R1_STATE {
    u16 work_flags;                      /* 0x348: Bit 1 action done, 2 hit sphere on, 4 takes hits, 8 may react to a hit, 0x10 sees the player */
    u16 random;                          /* 0x34A: Random number drawn each frame */
    s32 unk_34C;                         /* 0x34C: set to 0 at the start; not read by this routine */
    u16 unk_350;                         /* 0x350: set to 0 at the start; not read by this routine */
    s16 damage_sum;                      /* 0x352: Hit damage added up toward a knock-away */
    u8 x354[0x35C - 0x354];
    s32 hit_word;                        /* 0x35C: Reply of the body hit sphere with damage in the low 24 bits */
    u32 unk_360;                         /* 0x360: set to 0 at the start; nothing found that reads it */
    s16 hit_from_x;                      /* 0x364: First value of the place the hit came from */
    s16 hit_from_y;                      /* 0x366: Second value of the place the hit came from */
    u8 x368[0x36C - 0x368];
    u8 sight_probe;                      /* 0x36C: Start of the sight probe record */
    u8 x36D[0x37C - 0x36D];
    s16 wait_timer;                      /* 0x37C: Countdown run down by one each frame */
    s16 keep_timer;                      /* 0x37E: Frames before the actor may be freed for distance */
} ACTOR00_R1_STATE;

typedef struct ACTOR00_R1_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a;                          /* 0x64 */
    s16 walk_turn;                       /* 0x66: Turn rate while backing away */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x348 - 0x160];
    ACTOR00_R1_STATE state;              /* 0x348 */
} ACTOR00_R1_WORK;

typedef struct ACTOR00_R1_LEAVER_STATE {
    u16 work_flags;                      /* 0x348: Bit 1 action done, 2 hit sphere on, 4 takes hits, 8 may react to a hit, 0x10 sees the player */
    u16 random;                          /* 0x34A: Random number drawn each frame */
    u8 x34C[0x352 - 0x34C];
    s16 damage_sum;                      /* 0x352: Hit damage added up toward a knock-away */
    u8 x354[0x35C - 0x354];
    s32 hit_word;                        /* 0x35C: Reply of the body hit sphere with damage in the low 24 bits */
    u8 x360[0x364 - 0x360];
    s16 hit_from_x;                      /* 0x364: First value of the place the hit came from */
    s16 hit_from_y;                      /* 0x366: Second value of the place the hit came from */
    u16 state_flags;                     /* 0x368: Bit 1 frees the actor and bit 2 says message 0 was shown */
    s16 frame_random;                    /* 0x36A: Random number drawn each frame */
    u8 sight_probe;                      /* 0x36C: Start of the sight probe record */
    u8 x36D[0x374 - 0x36D];
    s16 target_x;                        /* 0x374: X of the place to walk to */
    s16 target_y;                        /* 0x376: Y of the place to walk to */
    s16 target_z;                        /* 0x378: Z of the place to walk to */
    u8 x37A[0x37C - 0x37A];
    s16 wait_timer;                      /* 0x37C: Countdown run down by one each frame */
    s16 keep_timer;                      /* 0x37E: Frames before the actor may be freed for distance */
} ACTOR00_R1_LEAVER_STATE;

typedef struct ACTOR00_R1_LEAVER_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC;                               /* 0xC */
    s8 talk_message;                     /* 0xD: Message number shown at the start */
    u8 xE, xF;                           /* 0xE */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a;                          /* 0x64 */
    s16 walk_turn;                       /* 0x66: Turn rate while backing away */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x348 - 0x160];
    ACTOR00_R1_LEAVER_STATE state;       /* 0x348 */
} ACTOR00_R1_LEAVER_WORK;

typedef struct ACTOR00_R2_STATE {
    u16 work_flags;                      /* 0x348: Behaviour flag bits; bit 0 reports the action done */
    s16 random;                          /* 0x34A: Random number drawn each frame */
    s16 step_timer;                      /* 0x34C: Frame count stored for the current step */
    u8 x34E[0x354 - 0x34E];
    s16 ahead_point[3];                  /* 0x354: Point kept 0x100 ahead of the actor at init */
} ACTOR00_R2_STATE;

typedef struct ACTOR00_R2_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_speed;                      /* 0x64: Turn per frame toward the player while examined */
    s16 turn_b;                          /* 0x66 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no;                          /* 0xAC */
    u8 prev_anim;                        /* 0xAD: Animation of the last frame */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x110 - 0xB4];
    u8 face_no;                          /* 0x110: Face picture number shown */
    u8 x111[0x158 - 0x111];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x348 - 0x160];
    ACTOR00_R2_STATE state;              /* 0x348 */
} ACTOR00_R2_WORK;

typedef struct ACTOR00_R22_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x100 - 0xB4];
    u8 part2_mesh;                       /* 0x100: Mesh number of model part 2 */
    u8 x101[0x110 - 0x101];
    u8 face_no;                          /* 0x110: Face picture number shown */
    u8 x111[0x158 - 0x111];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
} ACTOR00_R22_WORK;

typedef struct ACTOR00_R4_STATE {
    s32 message_no;                      /* 0x348: Message of the talk block */
    s32 done_story_flag;                 /* 0x34C: Story flag set by the talk */
    s32 test_story_flag;                 /* 0x350: Story flag tested by the talk */
    u8 x354[0x358 - 0x354];
    s32 talk_exit;                       /* 0x358: Exit of the talk block */
} ACTOR00_R4_STATE;

typedef struct ACTOR00_R4_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    s8 model_list;                       /* 0xC: Picks which model list is loaded */
    s8 talk_no;                          /* 0xD: Picks the message and story flags and exit */
    u8 xE, xF;                           /* 0xE */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x348 - 0x160];
    ACTOR00_R4_STATE state;              /* 0x348 */
} ACTOR00_R4_WORK;

typedef struct ACTOR00_R5_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_rate;                       /* 0x64: Most it turns in one frame while walking */
    s16 turn_b;                          /* 0x66 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time;            /* 0xA4 */
    s8 anim_mark;                        /* 0xA6: Cue of the current animation frame used for footstep sounds */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x110 - 0xB4];
    u8 face_no;                          /* 0x110: Face picture number shown */
    u8 x111[0x158 - 0x111];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x368 - 0x160];
    u16 state_flags;                     /* 0x368: Bit 1 returns it to action 0 */
    u16 random;                          /* 0x36A: New random number each frame */
    s16 blink_timer;                     /* 0x36C: Frames until the face changes */
    u8 x36E[0x374 - 0x36E];
    s16 target_x;                        /* 0x374: X of the point kept ahead of it at set up */
    s16 target_y;                        /* 0x376: Y of the point kept ahead of it at set up */
    s16 target_z;                        /* 0x378: Z of the point kept ahead of it at set up */
} ACTOR00_R5_WORK;

typedef struct ACTOR00_R6_STATE {
    u16 work_flags;                      /* 0x348: Work flags: 1 action done and 4 takes hits and 8 may react to a hit */
    u16 random;                          /* 0x34A: New random number each frame */
    s32 unk_34C;                         /* 0x34C: set to 0 at the start; not read by this routine */
    u16 unk_350;                         /* 0x350: set to 0 at the start; not read by this routine */
    s16 damage_sum;                      /* 0x352: Damage added up toward a knock-away */
    u8 x354[0x35C - 0x354];
    s32 hit_word;                        /* 0x35C: Hit reply with damage in the low 24 bits */
    u32 unk_360;                         /* 0x360: set to 0 at the start; nothing found that reads it */
    u8 *held_shot;                       /* 0x364: Shot the actor brings out */
    u8 *owner;                           /* 0x368: Object that made the actor use a shot and is told when it is done */
    u8 sight_probe;                      /* 0x36C: Start of the sight probe record */
    u8 x36D[0x37C - 0x36D];
    s16 wait_timer;                      /* 0x37C: Countdown of the current action */
} ACTOR00_R6_STATE;

typedef struct ACTOR00_R6_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_speed;                      /* 0x64: Turn per frame toward a target */
    s16 walk_turn;                       /* 0x66: Turn rate while backing away */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame;                       /* 0xA4: Frame of the running animation */
    u8 anim_time, anim_marks;            /* 0xA5 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x180 - 0x160];
    s16 joint0_x;                        /* 0x180: X of model joint 0 in the world */
    s16 joint0_y;                        /* 0x182: Y of model joint 0 in the world */
    s16 joint0_z;                        /* 0x184: Z of model joint 0 in the world */
    u8 x186[0x328 - 0x186];
    u16 carrier_flags;                   /* 0x328: Work flags of the shot-carrying variant: 1 action done and 4 takes hits and 0x20 holds a shot */
    u8 x32A[0x32C - 0x32A];
    s16 back_timer;                      /* 0x32C: Frames of the hurt reaction before the held shot is released */
    s16 retreat_timer;                   /* 0x32E: Frames left backing off before the held shot is freed */
    u8 x330[0x332 - 0x330];
    s16 damage_total;                    /* 0x332: Damage added up toward the hurt action in the shot-carrying variant */
    u8 x334[0x33C - 0x334];
    s32 carrier_hit_word;                /* 0x33C: Hit word of the shot-carrying variant with damage in the low 24 bits */
    u8 x340[0x348 - 0x340];
    ACTOR00_R6_STATE state;              /* 0x348 */
} ACTOR00_R6_WORK;

typedef struct ACTOR00_R6_CARRIER_STATE {
    u16 work_flags;                      /* 0x348: Work flags: 1 action done and 4 takes hits and 8 may react to a hit */
    u16 random;                          /* 0x34A: New random number each frame */
    u8 carrier_sight_probe;              /* 0x34C: Start of the sight probe record */
    u8 x34D[0x352 - 0x34D];
    s16 damage_sum;                      /* 0x352: Damage added up toward a knock-away */
    u8 x354[0x35C - 0x354];
    s16 home_point[3];                   /* 0x35C: Start position of the actor */
    u8 x362[0x364 - 0x362];
    u8 *held_shot;                       /* 0x364: Shot the actor brings out */
    u8 *owner;                           /* 0x368: Object that made the actor use a shot and is told when it is done */
    u8 sight_probe;                      /* 0x36C: Start of the sight probe record */
    u8 x36D[0x37C - 0x36D];
    s16 wait_timer;                      /* 0x37C: Countdown of the current action */
} ACTOR00_R6_CARRIER_STATE;

typedef struct ACTOR00_R6_CARRIER_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_speed;                      /* 0x64: Turn per frame toward a target */
    s16 walk_turn;                       /* 0x66: Turn rate while backing away */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame;                       /* 0xA4: Frame of the running animation */
    u8 anim_time, anim_marks;            /* 0xA5 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x180 - 0x160];
    s16 joint0_x;                        /* 0x180: X of model joint 0 in the world */
    s16 joint0_y;                        /* 0x182: Y of model joint 0 in the world */
    s16 joint0_z;                        /* 0x184: Z of model joint 0 in the world */
    u8 x186[0x328 - 0x186];
    u16 carrier_flags;                   /* 0x328: Work flags of the shot-carrying variant: 1 action done and 4 takes hits and 0x20 holds a shot */
    u8 x32A[0x32C - 0x32A];
    s16 back_timer;                      /* 0x32C: Frames of the hurt reaction before the held shot is released */
    s16 retreat_timer;                   /* 0x32E: Frames left backing off before the held shot is freed */
    u16 unk_330;                         /* 0x330: set to 0 at the start; nothing found that reads it */
    s16 damage_total;                    /* 0x332: Damage added up toward the hurt action in the shot-carrying variant */
    u8 x334[0x33C - 0x334];
    s32 carrier_hit_word;                /* 0x33C: Hit word of the shot-carrying variant with damage in the low 24 bits */
    u32 unk_340;                         /* 0x340: set to 0 at the start; nothing found that reads it */
    u8 x344[0x348 - 0x344];
    ACTOR00_R6_CARRIER_STATE state;      /* 0x348 */
} ACTOR00_R6_CARRIER_WORK;

typedef struct ACTOR00_R7_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_speed;                      /* 0x64: Turn per frame toward a target */
    s16 turn_b;                          /* 0x66 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no;                          /* 0xAC */
    u8 prev_anim;                        /* 0xAD: Animation of the last frame */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
} ACTOR00_R7_WORK;

typedef struct ACTOR00_TITLE_STATE {
    u16 work_flags;                      /* 0x348: Bit 1 action done, 4 takes hits, 8 may react to a hit, 0x10 goes after the player */
    u16 random;                          /* 0x34A: Random number drawn each frame */
    s16 step_timer;                      /* 0x34C: Frames left in the current step */
    s16 blink_count;                     /* 0x34E: Cycles 0 to 3 to flicker the actor once life is gone */
    u16 attack_value;                    /* 0x350: Attack value of the body hit sphere */
    s16 damage_sum;                      /* 0x352: Hit damage added up toward a knock-away */
    u8 x354[0x35C - 0x354];
    u32 hit_word;                        /* 0x35C: Reply of the body hit sphere with damage in the low 24 bits */
    u8 x360[0x364 - 0x360];
    s16 hit_from[3];                     /* 0x364: Point or direction the hit came from */
    u16 hit_from_is_point;               /* 0x36A: Bit 0 set when hit_from is a position rather than a direction */
    u8 sight_probe;                      /* 0x36C: Start of the sight probe record */
    u8 x36D[0x380 - 0x36D];
    u8 *carried_shot;                    /* 0x380: The shot being carried */
} ACTOR00_TITLE_STATE;

typedef struct ACTOR00_TITLE_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 routine;                          /* 0x4: Routine number of the actor */
    u8 x5, enable, x7, mode;             /* 0x5 */
    u8 act, step, xB;                    /* 0x9 */
    s8 script_set;                       /* 0xC: Set of motion scripts */
    s8 repeat_count;                     /* 0xD: Times left to repeat the current idle action */
    s8 target_no;                        /* 0xE: Number of the object the lifted shot is thrown at */
    u8 xF;                               /* 0xF */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a;                          /* 0x64 */
    s16 turn_speed;                      /* 0x66: Turn per frame and curve rate while idle */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0xFB - 0xB4];
    s8 part0_hidden;                     /* 0xFB: Model part 0 hidden when -1 */
    u8 xFC[0x103 - 0xFC];
    s8 part2_hidden;                     /* 0x103: Model part 2 hidden when -1 */
    u8 x104[0x107 - 0x104];
    s8 part3_hidden;                     /* 0x107: Model part 3 hidden when -1 */
    u8 x108[0x10B - 0x108];
    s8 part4_hidden;                     /* 0x10B: Model part 4 hidden when -1 */
    u8 x10C[0x10F - 0x10C];
    s8 part5_hidden;                     /* 0x10F: Model part 5 hidden when -1 */
    u8 x110[0x158 - 0x110];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x348 - 0x160];
    ACTOR00_TITLE_STATE state;           /* 0x348 */
} ACTOR00_TITLE_WORK;

typedef struct ACTOR02_STATE {
    u16 work_flags;                      /* 0x328: Behaviour flag bits for action done and damage and death */
    u16 random;                          /* 0x32A: Random number of this frame */
    s16 action_timer;                    /* 0x32C: Frames left in the current step */
    u8 x32E[0x330 - 0x32E];
    s16 contact_attack;                  /* 0x330: Attack carried on the body hit sphere with 0 for none */
    s16 damage_sum;                      /* 0x332: Recent damage added up toward a stagger */
    u8 x334[0x33C - 0x334];
    u32 hit_word;                        /* 0x33C: Hit reply with damage in the low 24 bits */
    u32 unk_340;                         /* 0x340: set to 0 at the start; nothing found that reads it */
    s16 hit_vector[3];                   /* 0x344: Contact point or direction of the hit */
    u16 hit_flags;                       /* 0x34A: Bit 0 says the hit vector is a contact point */
    u8 sight_probe;                      /* 0x34C: Start of the sight probe record */
    u8 x34D[0x35C - 0x34D];
    s16 unk_35C;                         /* 0x35C: set to 0 at the start; nothing found that reads it */
    s16 unk_35E;                         /* 0x35E: set to 0 at the start; nothing found that reads it */
    s16 death_fuse;                      /* 0x360: Frames from death to the explosion */
    u8 x362[0x364 - 0x362];
    s16 unk_364;                         /* 0x364: set to 0 at the start; nothing found that reads it */
    u8 x366[0x368 - 0x366];
    u8 *owner;                           /* 0x368: Object that owns this actor */
    u8 *part_first;                      /* 0x36C: First of the owner's two parts */
    u8 *part_second;                     /* 0x370: Second of the owner's two parts */
    s32 scratch_word;                    /* 0x374: Damage of this frame or row of the weighted pick */
    u8 x378[0x380 - 0x378];
    u8 *target;                          /* 0x380: Player object the actor runs and turns toward */
    s32 map_hit;                         /* 0x384: Result bits of the last map collision */
} ACTOR02_STATE;

typedef struct ACTOR02_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC;                               /* 0xC */
    s8 owner_id;                         /* 0xD: Object id of the owner looked up at init */
    u8 xE, xF;                           /* 0xE */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    u16 scratch_half;                    /* 0x64: Hit heading or running sum of pick weights */
    s16 turn_speed;                      /* 0x66: Turn per frame toward the player */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time;            /* 0xA4 */
    s8 anim_mark;                        /* 0xA6: Event mark of the animation frame */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x328 - 0x160];
    ACTOR02_STATE state;                 /* 0x328 */
} ACTOR02_WORK;

typedef struct ACTOR03_STATE {
    u16 work_flags;                      /* 0x328: Behaviour flag bits for action done and damage and sight */
    u16 random;                          /* 0x32A: Random number of this frame */
    s16 action_timer;                    /* 0x32C: Frames left in the current action */
    s16 param_row;                       /* 0x32E: Row of the actor parameter table */
    s16 contact_attack;                  /* 0x330: Attack carried on the body hit sphere with 0 for none */
    s16 damage_sum;                      /* 0x332: Recent damage added up toward a stagger */
    s16 hit_point[3];                    /* 0x334: Centre of the body hit sphere */
    u8 x33A[0x33C - 0x33A];
    u32 hit_word;                        /* 0x33C: Hit reply with damage in the low 24 bits */
    u32 unk_340;                         /* 0x340: set to 0 at the start; nothing found that reads it */
    u8 x344[0x34C - 0x344];
    u8 sight_probe;                      /* 0x34C: Start of the sight probe record */
    u8 x34D[0x35C - 0x34D];
    s16 shoot_rest;                      /* 0x35C: Frames before it may shoot again */
    s16 near_wait;                       /* 0x35E: Frames before the close attack may start again */
    s16 death_fuse;                      /* 0x360: Frames from death to the blast */
    u16 wake_flag;                       /* 0x362: Story flag that wakes a waiting actor */
    u8 x364[0x368 - 0x364];
    u32 unk_368;                         /* 0x368: set to 0 at the start; nothing found that reads it */
    s16 turn_step;                       /* 0x36C: Turn applied this frame */
    u8 x36E[0x370 - 0x36E];
    u32 unk_370;                         /* 0x370: set to 0 at the start; nothing found that reads it */
    u8 *spawned_shot;                    /* 0x374: Shot the actor last fired */
} ACTOR03_STATE;

typedef struct ACTOR03_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;                  /* 0x8 */
    u8 bounce_index;                     /* 0xB: Position in the knock back bounce table */
    u8 xC, xD;                           /* 0xC */
    u8 next_action;                      /* 0xE: Action to take after the turn action */
    u8 xF;                               /* 0xF */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u16 placed_wake_flag;                /* 0x1A: Story flag number given by the placement */
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a;                          /* 0x64 */
    s16 turn_speed;                      /* 0x66: Turn added to the heading each frame while walking */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time;            /* 0xA4 */
    s8 anim_mark;                        /* 0xA6: Event mark of the animation frame */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x180 - 0x160];
    s16 joint0_x;                        /* 0x180: X of model joint 0 */
    s16 joint0_y;                        /* 0x182: Y of model joint 0 */
    s16 joint0_z;                        /* 0x184: Z of model joint 0 */
    u8 x186[0x328 - 0x186];
    ACTOR03_STATE state;                 /* 0x328 */
} ACTOR03_WORK;

typedef struct ACTOR04_STATE {
    u16 work_flags;                      /* 0x348: Work flags: 1 action done and 2 takes hits and 4 hit sphere on */
    u16 random;                          /* 0x34A: New random number each frame */
    s16 timer;                           /* 0x34C: Frames left in the current action step */
    u8 x34E[0x350 - 0x34E];
    u16 attack;                          /* 0x350: Attack value put into the body hit sphere */
    s16 damage_sum;                      /* 0x352: Damage added up toward the heavy reaction */
    s16 hit_center[3];                   /* 0x354: Centre of the body hit sphere */
    u8 x35A[0x35C - 0x35A];
    s32 hit_word;                        /* 0x35C: Hit word with damage in the low 24 bits */
    u8 x360[0x364 - 0x360];
    s16 hit_source[3];                   /* 0x364: Point or movement the last hit came from */
    u16 hit_flags;                       /* 0x36A: Bit value 1 says the hit source is a contact point */
    u8 x36C[0x37C - 0x36C];
    s32 model_scale_x;                   /* 0x37C: Scale of the model along X */
    s32 model_scale_y;                   /* 0x380: Height scale of the model with 0x1000 as full */
    s32 model_scale_z;                   /* 0x384: Scale of the model along Z */
    u8 x388[0x38C - 0x388];
    s16 shadow_lift;                     /* 0x38C: Added to y only while the shadow is queued */
} ACTOR04_STATE;

typedef struct ACTOR04_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a;                          /* 0x64 */
    s16 turn_rate;                       /* 0x66: Added to the heading each frame of a walk */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time;            /* 0xA4 */
    s8 anim_mark;                        /* 0xA6: Event mark of the animation frame */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no;                          /* 0xAC */
    u8 prev_anim_no;                     /* 0xAD: Animation number before this frame's routine */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x108 - 0xB4];
    u8 part4_mesh;                       /* 0x108: Mesh number of model part 4 */
    u8 x109[0x158 - 0x109];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x180 - 0x160];
    s16 joint0_x;                        /* 0x180: X of model joint 0 in the world */
    s16 joint0_y;                        /* 0x182: Y of model joint 0 in the world */
    s16 joint0_z;                        /* 0x184: Z of model joint 0 in the world */
    u8 x186[0x348 - 0x186];
    ACTOR04_STATE state;                 /* 0x348 */
} ACTOR04_WORK;

typedef struct ACTOR05_R1_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC;                               /* 0xC */
    s8 anim_request;                     /* 0xD: Non-zero asks for a new animation */
    s8 requested_anim;                   /* 0xE: Animation to start when asked */
    u8 xF;                               /* 0xF */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
} ACTOR05_R1_WORK;

typedef struct ACTOR05_R3_STATE {
    u16 work_flags;                      /* 0x368: Bit 1 frees the actor */
    u16 random;                          /* 0x36A: Random number drawn each frame */
    s16 turn_timer;                      /* 0x36C: Frames left turning */
    u8 x36E[0x372 - 0x36E];
    s16 head_yaw;                        /* 0x372: Extra turn handed to the model build */
    s16 target_x;                        /* 0x374: X of a point set up at start */
    s16 target_y;                        /* 0x376: Y of a point set up at start */
    s16 target_z;                        /* 0x378: Z of a point set up at start */
} ACTOR05_R3_STATE;

typedef struct ACTOR05_R3_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_speed;                      /* 0x64: Turn per frame toward the player */
    s16 turn_b;                          /* 0x66 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no;                          /* 0xAC */
    u8 prev_anim;                        /* 0xAD: Animation of the last frame */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x368 - 0x160];
    ACTOR05_R3_STATE state;              /* 0x368 */
} ACTOR05_R3_WORK;

typedef struct ACTOR05_R5_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC;                               /* 0xC */
    s8 anim_request;                     /* 0xD: Non-zero asks for a new animation */
    s8 requested_anim;                   /* 0xE: Animation to start when asked */
    u8 xF;                               /* 0xF */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x180 - 0x160];
    s16 head_x;                          /* 0x180: X of the head joint */
    s16 head_y;                          /* 0x182: Y of the head joint */
    s16 head_z;                          /* 0x184: Z of the head joint */
} ACTOR05_R5_WORK;

typedef struct ACTOR07_R7_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x348 - 0x160];
    u16 speed_timer;                     /* 0x348: Frames counted between the changes of the vertical speed */
    u8 x34A[0x34C - 0x34A];
    s32 rise_speed;                      /* 0x34C: Vertical speed in 16.16 while coming down or rising */
    s16 joint_angle;                     /* 0x350: Angle handed to the model build to turn a part */
    u16 joint_speed;                     /* 0x352: Step by which the joint angle changes each frame */
    u16 joint_timer;                     /* 0x354: Frames counted so the joint speed grows every fourth one */
} ACTOR07_R7_WORK;

typedef struct ACTOR08_STATE {
    s16 aim_pitch;                       /* 0x348: Base pitch copied to the rotation */
    s16 aim_heading;                     /* 0x34A: Base heading copied to the rotation */
    s16 aim_roll;                        /* 0x34C: Base roll copied to the rotation */
    u8 x34E[0x350 - 0x34E];
    s32 hit_word;                        /* 0x350: Reply of the hit sphere */
} ACTOR08_STATE;

typedef struct ACTOR08_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    s32 unk_70;                          /* 0x70: set to 0 at the start; nothing found that reads it */
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x348 - 0x160];
    ACTOR08_STATE state;                 /* 0x348 */
} ACTOR08_WORK;

typedef struct ACTOR09_R4_STATE {
    u16 action_flags;                    /* 0x348: Bit 1 says the action is done and bit 2 that the actor may be examined */
    u16 random_value;                    /* 0x34A: Random bits that set the length of the next wait while talking */
    s16 anim_timer;                      /* 0x34C: Frames left before the next talking animation */
    u8 x34E[0x350 - 0x34E];
    u32 unk_350;                         /* 0x350: set to 0 at the start; nothing found that reads it */
    s16 face_point[3];                   /* 0x354: Point ahead of the start that the actor turns to face */
} ACTOR09_R4_STATE;

typedef struct ACTOR09_R4_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_rate;                       /* 0x64: Step given to the turn each frame */
    s16 turn_b;                          /* 0x66 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x348 - 0x160];
    ACTOR09_R4_STATE state;              /* 0x348 */
} ACTOR09_R4_WORK;

typedef struct ACTOR0A_R1_STATE {
    u8 x328[0x32C - 0x328];
    u16 state_flags;                     /* 0x32C: Bit 1 set while the boss can lose life */
} ACTOR0A_R1_STATE;

typedef struct ACTOR0A_R1_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x328 - 0x160];
    ACTOR0A_R1_STATE state;              /* 0x328 */
} ACTOR0A_R1_WORK;

typedef struct ACTOR0A_R4_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    s16 heading_spin;                    /* 0x4A: Whole part of the 16.16 value copied to heading */
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
} ACTOR0A_R4_WORK;

typedef struct ACTOR0A_R8_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 wave_count;                       /* 0xC: Count of the bobbing waves */
    u8 xD, xE, xF;                       /* 0xD */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no;                          /* 0xAC */
    u8 prev_anim;                        /* 0xAD: Animation of the last frame */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
} ACTOR0A_R8_WORK;

typedef struct ACTOR0B_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no;                          /* 0xAC */
    u8 prev_anim;                        /* 0xAD: Animation of the last frame */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
} ACTOR0B_WORK;

typedef struct ACTOR0C_R6_STATE {
    u16 work_flags;                      /* 0x348: Work flags set to 1 at the start */
    u8 x34A[0x34C - 0x34A];
    u16 frame_count;                     /* 0x34C: Frames since the behaviour was set up */
} ACTOR0C_R6_STATE;

typedef struct ACTOR0C_R6_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;                  /* 0x8 */
    u8 behaviour_ready;                  /* 0xB: Set once the picked behaviour is set up */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x110 - 0xB4];
    u8 face_no;                          /* 0x110: Face picture number shown */
    u8 x111[0x158 - 0x111];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x348 - 0x160];
    ACTOR0C_R6_STATE state;              /* 0x348 */
} ACTOR0C_R6_WORK;

typedef struct ACTOR0D_R2_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_speed;                      /* 0x64: Turn per frame toward a target */
    s16 turn_b;                          /* 0x66 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
} ACTOR0D_R2_WORK;

typedef struct ACTOR0E_STATE {
    u16 work_flags;                      /* 0x328: Behaviour flag bits for taking hits and solid test */
    u8 x32A[0x32C - 0x32A];
    s16 action_timer;                    /* 0x32C: Frames left in the current step */
    u8 x32E[0x330 - 0x32E];
    s16 contact_attack;                  /* 0x330: Attack carried on the body hit sphere with 0 for none */
    s16 countdown_timer;                 /* 0x332: Counted down each frame of play mode */
    u8 x334[0x33C - 0x334];
    u32 hit_word;                        /* 0x33C: Hit reply with damage in the low 24 bits */
    u32 unk_340;                         /* 0x340: set to 0 at the start; nothing found that reads it */
    u8 x344[0x350 - 0x344];
    u32 unk_350;                         /* 0x350: set to 0 at the start; nothing found that reads it */
    u8 x354[0x35C - 0x354];
    u32 unk_35C;                         /* 0x35C: set to 0 at the start; nothing found that reads it */
    u32 unk_360;                         /* 0x360: set to 0 at the start; nothing found that reads it */
    u32 unk_364;                         /* 0x364: set to 0 at the start; nothing found that reads it */
    u32 unk_368;                         /* 0x368: set to 0 at the start; nothing found that reads it */
    u16 unk_36C;                         /* 0x36C: set to 0 at the start; nothing found that reads it */
    u16 spin_angle;                      /* 0x36E: Angle added to the heading to aim effects and shots */
    u32 unk_370;                         /* 0x370: set to 0 at the start; nothing found that reads it */
    u8 *turret;                          /* 0x374: Second actor made at init */
    u8 *effect_first;                    /* 0x378: First effect of this actor */
    u8 *effect_second;                   /* 0x37C: Second effect of this actor */
    u8 *turret_effect_first;             /* 0x380: First effect of the turret */
    u8 *turret_effect_second;            /* 0x384: Second effect of the turret */
} ACTOR0E_STATE;

typedef struct ACTOR0E_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    s8 record_index;                     /* 0xC: Placement record used to make the turret */
    u8 turret_effect_first_id;           /* 0xD: Id of the first effect of the turret */
    u8 turret_effect_second_id;          /* 0xE: Id of the second effect of the turret */
    u8 part_flags;                       /* 0xF: Bits saying which parts and effects exist */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0xFB - 0xB4];
    s8 part0_hidden;                     /* 0xFB: Model part 0 hidden when -1 */
    u8 xFC[0x158 - 0xFC];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x180 - 0x160];
    s16 joint0_x;                        /* 0x180: X of model joint 0 */
    s16 joint0_y;                        /* 0x182: Y of model joint 0 */
    s16 joint0_z;                        /* 0x184: Z of model joint 0 */
    u8 x186[0x188 - 0x186];
    s16 joint1_x;                        /* 0x188: X of model joint 1 */
    s16 joint1_y;                        /* 0x18A: Y of model joint 1 */
    s16 joint1_z;                        /* 0x18C: Z of model joint 1 */
    u8 x18E[0x328 - 0x18E];
    ACTOR0E_STATE state;                 /* 0x328 */
} ACTOR0E_WORK;

typedef struct ACTOR0F_R2_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_speed;                      /* 0x64: Turn per frame toward a target */
    s16 turn_b;                          /* 0x66 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
} ACTOR0F_R2_WORK;

typedef struct ACTOR10_STATE {
    s32 unk_348;                         /* 0x348: set to 0 at the start; nothing found that reads it */
    s32 unk_34C;                         /* 0x34C: set to 0 at the start; nothing found that reads it */
    s32 unk_350;                         /* 0x350: set to 0 at the start; nothing found that reads it */
    s32 unk_354;                         /* 0x354: set to 0x80 at the start; nothing found that reads it */
    u8 x358[0x360 - 0x358];
    s16 spin_x;                          /* 0x360: Turn added to the rotation each frame (x) */
    s16 spin_y;                          /* 0x362: Turn added to the rotation each frame (y) */
    s16 spin_z;                          /* 0x364: Turn added to the rotation each frame (z) */
} ACTOR10_STATE;

typedef struct ACTOR10_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0xFF - 0xB4];
    s8 part1_hidden;                     /* 0xFF: Model part 1 shown byte: 0 shows it and -1 hides it */
    u8 x100[0x103 - 0x100];
    s8 part2_hidden;                     /* 0x103: Model part 2 shown byte: 0 shows it and -1 hides it */
    u8 x104[0x107 - 0x104];
    s8 part3_hidden;                     /* 0x107: Model part 3 shown byte: 0 shows it and -1 hides it */
    u8 x108[0x158 - 0x108];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x348 - 0x160];
    ACTOR10_STATE state;                 /* 0x348 */
} ACTOR10_WORK;

typedef struct ACTOR11_STATE {
    s16 anim_start_step;                 /* 0x348: Step an animation starts at */
    s16 talking;                         /* 0x34A: Non-zero while talking */
} ACTOR11_STATE;

typedef struct ACTOR11_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD;                           /* 0xC */
    u8 mesh_frame_count;                 /* 0xE: Frames counted for the mesh swap */
    u8 xF;                               /* 0xF */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no;                          /* 0xAC */
    u8 prev_anim;                        /* 0xAD: Animation of the last frame */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x114 - 0xB4];
    u8 part7_mesh;                       /* 0x114: Mesh number of model part 7 */
    u8 x115[0x158 - 0x115];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x348 - 0x160];
    ACTOR11_STATE state;                 /* 0x348 */
} ACTOR11_WORK;

typedef struct ACTOR12_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    s32 frame_count;                     /* 0xC: Frames the particle emitter has run */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
} ACTOR12_WORK;

typedef struct ACTOR12_EMITTER_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    s32 frame_count;                     /* 0xC: Frames the particle emitter has run */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    u8 move_style;                       /* 0x88: Index of the particle motion routine */
    u8 draw_mask;                        /* 0x89: One bit for each source that is drawn */
    u8 x8A[0x8B - 0x8A];
    u8 source_count;                     /* 0x8B: Number of particle sources */
    u8 x8C[0x93 - 0x8C];
    u8 draw_style;                       /* 0x93: Index of the particle drawing routine */
    u8 *anim_steps;                      /* 0x94 */
    s32 particle_color;                  /* 0x98: Colour word of the particles */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
} ACTOR12_EMITTER_WORK;

typedef struct ACTOR13_R1_STATE {
    u16 act_flags;                       /* 0x348: Bits for action done and hit sphere on and player in zone and zone empty */
    s16 random;                          /* 0x34A: New random number each frame */
    s16 wait_timer;                      /* 0x34C: Frames until the next message or effect */
    u8 x34E[0x350 - 0x34E];
    s32 unk_350;                         /* 0x350: set to 0 at the start; nothing found that reads it */
    u8 x354[0x35C - 0x354];
    s32 hit_word;                        /* 0x35C: Hits received by the hit sphere */
    s32 unk_360;                         /* 0x360: set to 0 at the start; nothing found that reads it */
    u8 x364[0x37C - 0x364];
    s16 walk_target_x;                   /* 0x37C: X of the point the leave action walks to */
    s16 walk_target_y;                   /* 0x37E: Y of the point the leave action walks to */
    s16 walk_target_z;                   /* 0x380: Z of the point the leave action walks to */
} ACTOR13_R1_STATE;

typedef struct ACTOR13_R1_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    s8 message_base;                     /* 0xC: Number of the first talk message of this actor */
    u8 xD, xE, xF;                       /* 0xD */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame;                       /* 0xA4: Pose frame of the running animation */
    u8 anim_time;                        /* 0xA5 */
    s8 anim_mark;                        /* 0xA6: Event mark of the running animation */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x348 - 0x160];
    ACTOR13_R1_STATE state;              /* 0x348 */
} ACTOR13_R1_WORK;

typedef struct ACTOR13_R2_STATE {
    u16 state_flags;                     /* 0x348: Action done and hit sphere and examine and side bits */
    u16 random;                          /* 0x34A: New random number each frame */
    s16 action_timer;                    /* 0x34C: Frames left in the current step */
    u8 x34E[0x350 - 0x34E];
    u16 attack;                          /* 0x350: Attack value put into the hit sphere */
    s16 countdown_timer;                 /* 0x352: Counted down each frame until zero */
    s16 sphere_x;                        /* 0x354: X of the hit sphere */
    s16 sphere_y;                        /* 0x356: Y of the hit sphere */
    s16 sphere_z;                        /* 0x358: Z of the hit sphere */
    u8 x35A[0x35C - 0x35A];
    s32 hit_word;                        /* 0x35C: Reply of the hit sphere with the damage in the low bits */
    u8 x360[0x37C - 0x360];
    s16 target_x;                        /* 0x37C: X of the point it walks or turns to */
    s16 target_y;                        /* 0x37E: Y of the point it walks or turns to */
    s16 target_z;                        /* 0x380: Z of the point it walks or turns to */
    u8 x382[0x384 - 0x382];
    u16 walk_area;                       /* 0x384: Current rectangle and row of the action weights */
    u16 extra_yaw;                       /* 0x386: Yaw added when the model is built */
} ACTOR13_R2_STATE;

typedef struct ACTOR13_R2_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC;                               /* 0xC */
    s8 talk_message;                     /* 0xD: Message number shown when it is talked to */
    u8 xE, xF;                           /* 0xE */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_rate;                       /* 0x64: Most it turns in one frame */
    s16 turn_b;                          /* 0x66 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no;                          /* 0xAC */
    u8 prev_anim_no;                     /* 0xAD: Animation of the last frame and 0xFF restarts it */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x180 - 0x160];
    s16 joint_x;                         /* 0x180: X of the first model joint */
    s16 joint_y;                         /* 0x182: Y of the first model joint */
    s16 joint_z;                         /* 0x184: Z of the first model joint */
    u8 x186[0x348 - 0x186];
    ACTOR13_R2_STATE state;              /* 0x348 */
} ACTOR13_R2_WORK;

typedef struct ACTOR13_R3_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_rate;                       /* 0x64: Most it turns in one frame */
    s16 turn_b;                          /* 0x66 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x348 - 0x160];
    u16 home_heading;                    /* 0x348: Starting heading to turn back to after a talk */
} ACTOR13_R3_WORK;

typedef struct ACTOR14_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_rate;                       /* 0x64: Most it turns in one frame */
    s16 turn_b;                          /* 0x66 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
} ACTOR14_WORK;

typedef struct ACTOR14_R1_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x180 - 0x160];
    s16 joint0_x;                        /* 0x180: X of the first model joint */
    s16 joint0_y;                        /* 0x182: Y of the first model joint */
    s16 joint0_z;                        /* 0x184: Z of the first model joint */
} ACTOR14_R1_WORK;

typedef struct ACTOR14_R11_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_rate;                       /* 0x64: Most it turns in one frame */
    s16 turn_b;                          /* 0x66 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
} ACTOR14_R11_WORK;

typedef struct ACTOR14_R2_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_rate;                       /* 0x64: Most it turns in one frame */
    s16 turn_b;                          /* 0x66 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x180 - 0x160];
    s16 joint0_x;                        /* 0x180: X of the first model joint */
    s16 joint0_y;                        /* 0x182: Y of the first model joint */
    s16 joint0_z;                        /* 0x184: Z of the first model joint */
} ACTOR14_R2_WORK;

typedef struct ACTOR16_R2_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_rate;                       /* 0x64: Most it turns in one frame */
    s16 turn_b;                          /* 0x66 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
} ACTOR16_R2_WORK;

typedef struct ACTOR19_STATE {
    u16 work_flags;                      /* 0x348: Bits for action done and takes hits and hit sphere and dying */
    u16 random;                          /* 0x34A: Random word drawn each frame */
    s16 action_timer;                    /* 0x34C: Frame countdown of the running action */
    s16 speed_timer;                     /* 0x34E: Frames until the walk or chase speed starts over */
    u16 attack_power;                    /* 0x350: Attack value carried by the hit sphere */
    s16 damage_pile;                     /* 0x352: Damage added up toward a stagger */
    s16 hit_sphere_x;                    /* 0x354: Centre of the hit sphere (x) */
    s16 hit_sphere_y;                    /* 0x356: Centre of the hit sphere (y) */
    s16 hit_sphere_z;                    /* 0x358: Centre of the hit sphere (z) */
    u8 x35A[0x35C - 0x35A];
    u32 hit_word;                        /* 0x35C: Hit flags and damage received by the hit sphere */
    u32 unk_360;                         /* 0x360: set to 0 at the start; nothing found that reads it */
    s16 hit_point[3];                    /* 0x364: Point or direction of the hit taken */
    u16 hit_point_is_pos;                /* 0x36A: Bit 0 set means the hit point is a position */
    u8 sight_probe[16];                  /* 0x36C: Work area of the sight probe */
    u16 story_flag;                      /* 0x37C: Story flag that reveals the hidden actor */
    s16 unk_37E;                         /* 0x37E: set to 4 at the start; nothing found that reads it */
} ACTOR19_STATE;

typedef struct ACTOR19_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u16 placed_story_flag;               /* 0x1A: Story flag number taken from the placement */
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a;                          /* 0x64 */
    s16 turn_rate;                       /* 0x66: Heading change each frame while walking */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time;            /* 0xA4 */
    u8 anim_event;                       /* 0xA6: Event byte of the animation frame used as the chase step distance */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no;                          /* 0xAC */
    u8 last_anim;                        /* 0xAD: Animation number copied back into the animation to run */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x180 - 0x160];
    s16 joint0_x;                        /* 0x180: X of the first model joint */
    s16 joint0_y;                        /* 0x182: Y of the first model joint */
    s16 joint0_z;                        /* 0x184: Z of the first model joint */
    u8 x186[0x348 - 0x186];
    ACTOR19_STATE state;                 /* 0x348 */
} ACTOR19_WORK;

typedef struct ACTOR1A_STATE {
    u16 act_flags;                       /* 0x328: Bits for action done and player seen and other work states */
    u8 x32A[0x32C - 0x32A];
    s16 attack_timer;                    /* 0x32C: Frame countdown of the current action */
    s16 rider_wait;                      /* 0x32E: Frames before the rider may be sent up to throw again */
    s16 anim_start;                      /* 0x330: Start step cleared when an action begins */
    s16 fire_delay;                      /* 0x332: Frames before it may fire again */
    u8 x334[0x33C - 0x334];
    s32 unk_33C;                         /* 0x33C: set to 0 at the start; nothing found that reads it */
    s32 unk_340;                         /* 0x340: set to 0 at the start; nothing found that reads it */
    u8 x344[0x35C - 0x344];
    u8 *base;                            /* 0x35C: Object this actor rides */
    s16 aim_timer;                       /* 0x360: Counts down from 7 once aiming starts */
    u8 x362[0x364 - 0x362];
    u8 *arm_pitches;                     /* 0x364: Points to the two arm pitch angles */
    s16 left_arm_pitch;                  /* 0x368: Pitch of the left arm */
    s16 right_arm_pitch;                 /* 0x36A: Pitch of the right arm */
    u8 *rider;                           /* 0x36C: Actor that rides inside */
    s32 unk_370;                         /* 0x370: set to 0 at the start; nothing found that reads it */
    u8 *blast;                           /* 0x374: Blast effect made when destroyed */
    s32 unk_378;                         /* 0x378: set to 0 at the start; nothing found that reads it */
    u8 *target;                          /* 0x37C: Object it aims at which is the player */
    s32 unk_380;                         /* 0x380: set to 0 at the start; nothing found that reads it */
    s32 unk_384;                         /* 0x384: set to 0 at the start; nothing found that reads it */
} ACTOR1A_STATE;

typedef struct ACTOR1A_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC;                               /* 0xC */
    s8 link_id;                          /* 0xD: Object id of the base it rides or the partner of a pass */
    u8 state_flags;                      /* 0xE: Bits for alerted and pass readiness and throwing state */
    u8 option_flags;                     /* 0xF: Bit 0x40 holds the passed object and bit 0x01 is alerted */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a;                          /* 0x64 */
    s16 heading_step;                    /* 0x66: Turn added to the heading each frame while waiting */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x180 - 0x160];
    s16 joint0_x;                        /* 0x180: X of the first model joint */
    s16 joint0_y;                        /* 0x182: Y of the first model joint */
    s16 joint0_z;                        /* 0x184: Z of the first model joint */
    u8 x186[0x188 - 0x186];
    s16 seat_joint[3];                   /* 0x188: Model joint the thrown rider starts from */
    u8 x18E[0x198 - 0x18E];
    s16 left_arm_joint[3];               /* 0x198: Model joint of the left arm */
    u8 x19E[0x1A8 - 0x19E];
    s16 right_arm_joint[3];              /* 0x1A8: Model joint of the right arm */
    u8 x1AE[0x328 - 0x1AE];
    ACTOR1A_STATE state;                 /* 0x328 */
} ACTOR1A_WORK;

typedef struct ACTOR1B_R1_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_rate;                       /* 0x64: Most it turns in one frame */
    s16 turn_b;                          /* 0x66 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
} ACTOR1B_R1_WORK;

typedef struct ACTOR1C_STATE {
    u16 ai_flags;                        /* 0x308: Bits for action done and damage and sight and backward motion */
    u16 frame_random;                    /* 0x30A: Random number drawn each frame */
    s16 wait_timer;                      /* 0x30C: Countdown of the current action */
    u8 x30E[0x310 - 0x30E];
    s16 anim_start;                      /* 0x310: Start step cleared when an action begins */
    s16 second_timer;                    /* 0x312: Counted down each frame until zero */
    u8 x314[0x31C - 0x314];
    u32 hit_word;                        /* 0x31C: Hit word of the hit sphere with damage in the low 24 bits */
    u8 x320[0x32C - 0x320];
    u8 sight_probe[16];                  /* 0x32C: Work area of the sight probe */
    u8 *partner;                         /* 0x33C: The actor of kind 0x1A made with this one */
    u8 *path_node;                       /* 0x340: Path node being headed for */
    u8 *prev_node;                       /* 0x344: Path node last reached */
    s16 target_x;                        /* 0x348: Point to turn toward on x */
    s16 target_y;                        /* 0x34A: Point to turn toward on y */
    s16 target_z;                        /* 0x34C: Point to turn toward on z */
    u8 x34E[0x351 - 0x34E];
    u8 node_id;                          /* 0x351: Id of the node last reached */
    s8 path_dir;                         /* 0x352: Way out taken from the last node */
    s8 prev_path_dir;                    /* 0x353: Way out taken before the present one */
    u8 x354[0x358 - 0x354];
    u16 blocked_sides;                   /* 0x358: One bit for each node side that may not be taken */
    s16 turn_back_cooldown;              /* 0x35A: Countdown before the path may be turned around again */
    s32 wait_life;                       /* 0x35C: Life used while in the waiting modes */
} ACTOR1C_STATE;

typedef struct ACTOR1C_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;                  /* 0x8 */
    u8 drive_step;                       /* 0xB: Step of the drive and back away routines */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a;                          /* 0x64 */
    s16 turn_rate;                       /* 0x66: Most the heading turns toward a target in one frame */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x180 - 0x160];
    s16 joint0_x;                        /* 0x180: X of the first model joint */
    s16 joint0_y;                        /* 0x182: Y of the first model joint */
    s16 joint0_z;                        /* 0x184: Z of the first model joint */
    u8 x186[0x308 - 0x186];
    ACTOR1C_STATE state;                 /* 0x308 */
} ACTOR1C_WORK;

typedef struct ACTOR1D_R2_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x1D8 - 0x160];
    u16 circle_turn;                     /* 0x1D8: Turn added to the heading each frame */
    u16 base_y;                          /* 0x1DA: Height it bobs about */
    u8 x1DC[0x1E0 - 0x1DC];
    s16 bob_phase;                       /* 0x1E0: Frame count within the bob period */
    s16 bob_period;                      /* 0x1E2: Frames in one bob */
    s16 bob_angle_step;                  /* 0x1E4: Sine angle per frame of the bob */
    s16 bob_height;                      /* 0x1E6: Size of the bob */
} ACTOR1D_R2_WORK;

typedef struct ACTOR1F_STATE {
    u16 own_flags;                       /* 0x348: Flags of this actor: action done and damage and hit sphere and sight */
    s16 random_value;                    /* 0x34A: New random number every frame */
    s16 action_timer;                    /* 0x34C: Frames left in the current action */
    u8 x34E[0x350 - 0x34E];
    u16 attack_power;                    /* 0x350: Attack value of the hit sphere */
    s16 second_timer;                    /* 0x352: Counted down each frame until zero */
    s16 hit_x;                           /* 0x354: Centre of the hit sphere (x) */
    s16 hit_y;                           /* 0x356: Centre of the hit sphere (y) */
    s16 hit_z;                           /* 0x358: Centre of the hit sphere (z) */
    u8 x35A[0x35C - 0x35A];
    s32 hit_word;                        /* 0x35C: Hit taken this frame with damage in the low 24 bits */
    s32 unk_360;                         /* 0x360: set to 0 at the start; nothing found that reads it */
    u8 x364[0x36C - 0x364];
    u8 sight_probe[16];                  /* 0x36C: Work area of the sight probe */
    s32 model_scale_x;                   /* 0x37C: Model scale factor (x) */
    s32 model_scale_y;                   /* 0x380: Model scale factor (y) */
    s32 model_scale_z;                   /* 0x384: Model scale factor (z) */
} ACTOR1F_STATE;

typedef struct ACTOR1F_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0xFF - 0xB4];
    s8 part1_hidden;                     /* 0xFF: Model part 1 shown byte: 0 shows it and -1 hides it */
    u8 x100[0x158 - 0x100];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x180 - 0x160];
    s16 joint0_x;                        /* 0x180: World position of joint 0 (x) */
    s16 joint0_y;                        /* 0x182: World position of joint 0 (y) */
    s16 joint0_z;                        /* 0x184: World position of joint 0 (z) */
    u8 x186[0x208 - 0x186];
    u8 scaled_matrix[32];                /* 0x208: Matrix scaled by the model scale */
    u8 x228[0x348 - 0x228];
    ACTOR1F_STATE state;                 /* 0x348 */
} ACTOR1F_WORK;

typedef struct ACTOR20_STATE {
    u8 *carrier;                         /* 0x328: Object whose position the carried actor copies */
    u16 work_flags;                      /* 0x32C: Bit 1 pick next action, 2 takes damage, 8 hit sphere, 0x10 posed by own code, 0x100 joints spin opposite */
    s16 random;                          /* 0x32E: Random number drawn each frame */
    s16 step_timer;                      /* 0x330: Countdown of the running action */
    u8 x332[0x334 - 0x332];
    u16 attack_value;                    /* 0x334: Attack value of the hit sphere */
    u8 x336[0x338 - 0x336];
    s16 hit_center[3];                   /* 0x338: Centre of the hit sphere */
    u8 x33E[0x340 - 0x33E];
    s32 hit_word;                        /* 0x340: Reply of the hit sphere with damage in the low 24 bits */
    u32 unk_344;                         /* 0x344: set to 0 at the start; nothing found that reads it */
    u8 x348[0x354 - 0x348];
    u32 unk_354;                         /* 0x354: set to 0 at the start; nothing found that reads it */
    u8 x358[0x360 - 0x358];
    u16 joint_yaw_a;                     /* 0x360: First spun joint angle */
    u16 joint_yaw_b;                     /* 0x362: Second spun joint angle */
    u8 x364[0x365 - 0x364];
    s8 turn_side;                        /* 0x365: Turn direction of -1 0 or 1 */
    s16 target_x;                        /* 0x366: X of the fixed point it turns to face */
    s16 target_y;                        /* 0x368: Y of the fixed point it turns to face */
    s16 target_z;                        /* 0x36A: Z of the fixed point it turns to face */
} ACTOR20_STATE;

typedef struct ACTOR20_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 script_bits;                      /* 0xC: Bit 2 starts carried, 0x10 starts the scene part, bit 0 set on death */
    u8 xD, xE, xF;                       /* 0xD */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame;                       /* 0xA4: Frame of the running animation */
    u8 anim_time, anim_marks;            /* 0xA5 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no;                          /* 0xAC */
    u8 prev_anim_no;                     /* 0xAD: Animation number before this frame's action */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x180 - 0x160];
    s16 joint0_x;                        /* 0x180: X of the first model joint */
    s16 joint0_y;                        /* 0x182: Y of the first model joint */
    s16 joint0_z;                        /* 0x184: Z of the first model joint */
    u8 x186[0x328 - 0x186];
    ACTOR20_STATE state;                 /* 0x328 */
} ACTOR20_WORK;

typedef struct ACTOR23_STATE {
    u8 *partner;                         /* 0x328: Actor it holds or 0 for none */
    u16 work_flags;                      /* 0x32C: Work flags: 1 pick action and 2 takes damage and 8 hit sphere */
    u16 random;                          /* 0x32E: New random number each frame */
    s16 timer;                           /* 0x330: Frames left in the current step */
    s16 scene_frame;                     /* 0x332: Frames counted during the scripted flight */
    u16 attack;                          /* 0x334: Attack value put into the hit sphere */
    u8 x336[0x338 - 0x336];
    s16 hit_center[3];                   /* 0x338: Centre of the body hit sphere */
    u8 x33E[0x340 - 0x33E];
    s32 hit_word;                        /* 0x340: Hits on its sphere with damage in the low 24 bits */
    u32 unk_344;                         /* 0x344: set to 0 at the start; nothing found that reads it */
    u8 x348[0x354 - 0x348];
    u32 unk_354;                         /* 0x354: set to 0 at the start; nothing found that reads it */
    u8 x358[0x360 - 0x358];
    s32 player_dist_root;                /* 0x360: Square root of the squared distance to the player */
    u8 *path;                            /* 0x364: Flight path with two ends and eight stops */
    u8 x368[0x36A - 0x368];
    u8 path_side;                        /* 0x36A: Which end of the path it flies from */
    u8 unk_36B;                          /* 0x36B: set to 0 at the start; nothing found that reads it */
    u8 unk_36C;                          /* 0x36C: set to 0 at the start; nothing found that reads it */
} ACTOR23_STATE;

typedef struct ACTOR23_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;                  /* 0x8 */
    u8 sub_step;                         /* 0xB: Step within the current action */
    u8 group_requests;                   /* 0xC: Requests to the owning group: 1 remove me and 2 new partner and 4 killed and 8 let partner go */
    u8 xD, xE, xF;                       /* 0xD */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame;                       /* 0xA4: Frame of the running animation */
    u8 anim_time, anim_marks;            /* 0xA5 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no;                          /* 0xAC */
    u8 prev_anim_no;                     /* 0xAD: Animation number before this frame's routine */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0xC4 - 0xB4];
    s16 aim_point_x;                     /* 0xC4: X of the point used for aiming and facing tests */
    s16 aim_point_y;                     /* 0xC6: Y of the point used for aiming and facing tests */
    s16 aim_point_z;                     /* 0xC8: Z of the point used for aiming and facing tests */
    u8 xCA[0x158 - 0xCA];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x180 - 0x160];
    s16 joint0_x;                        /* 0x180: X of model joint 0 in the world */
    s16 joint0_y;                        /* 0x182: Y of model joint 0 in the world */
    s16 joint0_z;                        /* 0x184: Z of model joint 0 in the world */
    u8 x186[0x328 - 0x186];
    ACTOR23_STATE state;                 /* 0x328 */
} ACTOR23_WORK;

typedef struct ACTOR24_R1_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    s8 target_id;                        /* 0xC: Object id of the object it walks to */
    u8 xD, xE, xF;                       /* 0xD */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_speed;                      /* 0x64: Largest turn per frame while walking */
    s16 turn_b;                          /* 0x66 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time;            /* 0xA4 */
    s8 anim_mark;                        /* 0xA6: Event mark of the running animation */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no;                          /* 0xAC */
    u8 prev_anim_no;                     /* 0xAD: Animation number before the action ran */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x348 - 0x160];
    u16 act_flags;                       /* 0x348: Bit 0 sends it back to action 0 */
    s16 random;                          /* 0x34A: New random number each frame */
    s32 unk_34C;                         /* 0x34C: set to 0 at the start; nothing found that reads it */
    u8 x350[0x354 - 0x350];
    s16 walk_target_x;                   /* 0x354: X of the point it walks to */
    s16 walk_target_y;                   /* 0x356: Y of the point it walks to */
    s16 walk_target_z;                   /* 0x358: Z of the point it walks to */
} ACTOR24_R1_WORK;

typedef struct ACTOR24_R2_STATE {
    u16 act_flags;                       /* 0x348: Bit 0 sends it back to action 0 */
    u16 random;                          /* 0x34A: New random number each frame */
    s32 unk_34C;                         /* 0x34C: set to 0 at the start; nothing found that reads it */
    u8 x350[0x352 - 0x350];
    u16 head_yaw;                        /* 0x352: Angle of the joint turned toward the player */
    s16 ahead_x;                         /* 0x354: X of the point kept ahead at set up */
    s16 ahead_y;                         /* 0x356: Y of the point kept ahead at set up */
    s16 ahead_z;                         /* 0x358: Z of the point kept ahead at set up */
} ACTOR24_R2_STATE;

typedef struct ACTOR24_R2_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_rate;                       /* 0x64: Most it turns in one frame */
    s16 turn_b;                          /* 0x66 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no;                          /* 0xAC */
    u8 prev_anim_no;                     /* 0xAD: Animation number before the action ran */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x348 - 0x160];
    ACTOR24_R2_STATE state;              /* 0x348 */
} ACTOR24_R2_WORK;

typedef struct ACTOR24_R3_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC;                               /* 0xC */
    s8 post_no;                          /* 0xD: Number of the post it walks to */
    u8 xE, xF;                           /* 0xE */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_rate;                       /* 0x64: Most it turns in one frame */
    s16 turn_b;                          /* 0x66 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time;            /* 0xA4 */
    s8 anim_mark;                        /* 0xA6: Event mark of the running animation */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no;                          /* 0xAC */
    u8 prev_anim_no;                     /* 0xAD: Animation number before the action ran */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x348 - 0x160];
    u16 act_flags;                       /* 0x348: Bit 0 restarts the action and bit 1 answers examine */
    u16 random;                          /* 0x34A: New random number each frame */
    s32 unk_34C;                         /* 0x34C: set to 0 at the start; nothing found that reads it */
    u8 x350[0x352 - 0x350];
    u16 head_yaw;                        /* 0x352: Extra angle given to the model build */
    s16 ahead_x;                         /* 0x354: X of the point kept ahead at set up */
    s16 ahead_y;                         /* 0x356: Y of the point kept ahead at set up */
    s16 ahead_z;                         /* 0x358: Z of the point kept ahead at set up */
} ACTOR24_R3_WORK;

typedef struct ACTOR24_R5_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame;                       /* 0xA4: Frame of the running animation */
    u8 anim_time, anim_marks;            /* 0xA5 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
} ACTOR24_R5_WORK;

typedef struct ACTOR25_R1_STATE {
    u16 state_flags;                     /* 0x348: Bit 0 restarts the step */
    s16 random;                          /* 0x34A: New random number each frame */
    s32 unk_34C;                         /* 0x34C: set to 0 at the start; nothing found that reads it */
    u8 x350[0x354 - 0x350];
    s16 target_x;                        /* 0x354: X of the point it walks or turns to */
    s16 target_y;                        /* 0x356: Y of the point it walks or turns to */
    s16 target_z;                        /* 0x358: Z of the point it walks or turns to */
} ACTOR25_R1_STATE;

typedef struct ACTOR25_R1_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    s8 target_id;                        /* 0xC: Id of the object it walks to or faces */
    u8 xD, xE, xF;                       /* 0xD */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_rate;                       /* 0x64: Most it turns in one frame */
    s16 turn_b;                          /* 0x66 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time;            /* 0xA4 */
    s8 anim_mark;                        /* 0xA6: Cue of the current animation frame used for step sounds */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x348 - 0x160];
    ACTOR25_R1_STATE state;              /* 0x348 */
} ACTOR25_R1_WORK;

typedef struct ACTOR25_R11_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_rate;                       /* 0x64: Most it turns in one frame */
    s16 turn_b;                          /* 0x66 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
} ACTOR25_R11_WORK;

typedef struct ACTOR25_R2_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_rate;                       /* 0x64: Most it turns in one frame */
    s16 turn_b;                          /* 0x66 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
} ACTOR25_R2_WORK;

typedef struct ACTOR25_R4_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC;                               /* 0xC */
    s8 anim_requested;                   /* 0xD: Non zero asks for a new animation */
    s8 requested_anim;                   /* 0xE: Animation to start when asked */
    u8 xF;                               /* 0xF */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x180 - 0x160];
    s16 joint0_x;                        /* 0x180: X of the first model joint */
    s16 joint0_y;                        /* 0x182: Y of the first model joint */
    s16 joint0_z;                        /* 0x184: Z of the first model joint */
} ACTOR25_R4_WORK;

typedef struct ACTOR25_R5_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_rate;                       /* 0x64: Turn per frame for the talk */
    s16 turn_b;                          /* 0x66 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x180 - 0x160];
    s16 joint0_x;                        /* 0x180: X of the first model joint */
    s16 joint0_y;                        /* 0x182: Y of the first model joint */
    s16 joint0_z;                        /* 0x184: Z of the first model joint */
} ACTOR25_R5_WORK;

typedef struct ACTOR26_R1_STATE {
    u16 work_flags;                      /* 0x348: Behaviour flag bits; bit 0 reports the action done */
    s16 random;                          /* 0x34A: Random number drawn each frame */
    s32 unk_34C;                         /* 0x34C: set to 0 at the start; nothing found that reads it */
    u8 x350[0x354 - 0x350];
    s16 target_x;                        /* 0x354: X of the point turned or walked to */
    s16 target_y;                        /* 0x356: Y of the point turned or walked to */
    s16 target_z;                        /* 0x358: Z of the point turned or walked to */
} ACTOR26_R1_STATE;

typedef struct ACTOR26_R1_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    s8 face_id;                          /* 0xC: Id of the object to turn toward */
    s8 walk_id;                          /* 0xD: Id of the object whose place is walked to */
    u8 xE, xF;                           /* 0xE */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_speed;                      /* 0x64: Largest turn per frame */
    s16 turn_b;                          /* 0x66 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time;            /* 0xA4 */
    s8 anim_mark;                        /* 0xA6: Event mark of the running animation */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no;                          /* 0xAC */
    u8 prev_anim;                        /* 0xAD: Animation before the action ran */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x348 - 0x160];
    ACTOR26_R1_STATE state;              /* 0x348 */
} ACTOR26_R1_WORK;

typedef struct ACTOR26_R2_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_rate;                       /* 0x64: Most it turns in one frame */
    s16 turn_b;                          /* 0x66 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
} ACTOR26_R2_WORK;

typedef struct ACTOR26_R3_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_rate;                       /* 0x64: Most it turns in one frame */
    s16 turn_b;                          /* 0x66 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
} ACTOR26_R3_WORK;

typedef struct ACTOR26_R4_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC;                               /* 0xC */
    s8 anim_requested;                   /* 0xD: Non zero asks for a new animation */
    s8 requested_anim;                   /* 0xE: Animation to start when asked */
    u8 xF;                               /* 0xF */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x180 - 0x160];
    s16 joint0_x;                        /* 0x180: X of the first model joint */
    s16 joint0_y;                        /* 0x182: Y of the first model joint */
    s16 joint0_z;                        /* 0x184: Z of the first model joint */
} ACTOR26_R4_WORK;

typedef struct ACTOR27_R2_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 anim_start;                       /* 0xC: Start frame passed when the animation changes */
    u8 xD, xE, xF;                       /* 0xD */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame;                       /* 0xA4: Frame of the running animation */
    u8 anim_time, anim_marks;            /* 0xA5 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no;                          /* 0xAC */
    u8 prev_anim_no;                     /* 0xAD: Animation number before this frame */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
} ACTOR27_R2_WORK;

typedef struct ACTOR28_R1_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_rate;                       /* 0x64: Most it turns in one frame */
    s16 turn_b;                          /* 0x66 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time;            /* 0xA4 */
    s8 anim_mark;                        /* 0xA6: Event mark of the running animation */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x368 - 0x160];
    u16 act_flags;                       /* 0x368: Bit 0 sends it back to action 0 */
    u16 random;                          /* 0x36A: New random number each frame */
    s16 wait_timer;                      /* 0x36C: Frames left in the current wait */
    u8 x36E[0x374 - 0x36E];
    s16 ahead_x;                         /* 0x374: X of the point kept ahead at set up */
    s16 ahead_y;                         /* 0x376: Y of the point kept ahead at set up */
    s16 ahead_z;                         /* 0x378: Z of the point kept ahead at set up */
} ACTOR28_R1_WORK;

typedef struct ACTOR28_R2_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_rate;                       /* 0x64: Most it turns in one frame */
    s16 turn_b;                          /* 0x66 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
} ACTOR28_R2_WORK;

typedef struct ACTOR2A_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;                  /* 0x8 */
    u8 start_step;                       /* 0xB: Counts the steps of taking control at the start of the scene */
    s8 jump_stage;                       /* 0xC: Stage of the jumping action */
    s8 anim_index;                       /* 0xD: Number of the idle or scene animation being played */
    u8 anim_count;                       /* 0xE: Frames counted in the current animation */
    u8 act_count;                        /* 0xF: guess: counter of the current action */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    s16 turn_rate;                       /* 0xB4: Amount added to the heading each frame while turning */
    u8 xB6[0x158 - 0xB6];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x180 - 0x160];
    s16 body_point_x;                    /* 0x180: X of the point on the actor that the camera looks at */
    s16 body_point_y;                    /* 0x182: Y of the point on the actor that the camera looks at */
    s16 body_point_z;                    /* 0x184: Z of the point on the actor that the camera looks at */
    u8 x186[0x348 - 0x186];
    s32 push_player;                     /* 0x348: Set when the player stands too close and must be slid away */
} ACTOR2A_WORK;

typedef struct ACTOR2A_R1_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_rate;                       /* 0x64: Most it turns in one frame */
    s16 turn_b;                          /* 0x66 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
} ACTOR2A_R1_WORK;

typedef struct ACTOR2C_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no;                          /* 0xAC */
    u8 prev_anim_no;                     /* 0xAD: Animation number at the start of the frame */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x107 - 0xB4];
    s8 part2_hidden;                     /* 0x107: Shown byte of model part 2 and -1 hides it */
    u8 x108[0x158 - 0x108];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x182 - 0x160];
    s16 joint0_y;                        /* 0x182: Y of the first model joint and 8 bytes apart for the following ones */
    u8 x184[0x186 - 0x184];
    s16 part_color;                      /* 0x186: Colour of the first model part and 8 bytes apart for the following ones */
    u8 x188[0x19E - 0x188];
    s16 last_part_color;                 /* 0x19E: Colour of the fourth model part which variant 1 clears */
    u8 x1A0[0x308 - 0x1A0];
    u8 *controller;                      /* 0x308: Event work that spawned the actor */
    u8 *splash_effect;                   /* 0x30C: Effect started when the actor begins to rise */
    u8 x310[0x31C - 0x310];
    u16 action_flags;                    /* 0x31C: Bits for done and active and attack and cooldown and drive and death */
    s16 random_value;                    /* 0x31E: Random number drawn each frame */
    u16 sight_timer;                     /* 0x320: Frames the player has been in sight and used to time attacks */
    s16 gun_heading;                     /* 0x322: Heading of the gun joint */
    u16 drive_distance;                  /* 0x324: Distance left to drive */
    u16 top_speed;                       /* 0x326: Top forward speed of the drive */
    u16 circle_kind;                     /* 0x328: 1 or 2 for how tightly the actor circles and 0 for no circling */
    u16 circle_timer;                    /* 0x32A: Frames of circling left */
    s16 cooldown_timer;                  /* 0x32C: Frames before the player is looked for again */
    u16 bob_phase;                       /* 0x32E: Counter that drives the bobbing */
    u16 placed_height;                   /* 0x330: Height byte of the placement times 20 */
    u8 x332[0x334 - 0x332];
    s16 hit_x;                           /* 0x334: X of the hit sphere ahead of the actor */
    s16 hit_y;                           /* 0x336: Y of the hit sphere ahead of the actor */
    s16 hit_z;                           /* 0x338: Z of the hit sphere ahead of the actor */
    u8 x33A[0x33C - 0x33A];
    s32 hit_word;                        /* 0x33C: Hit received this frame with the damage in the low 24 bits */
    u8 x340[0x344 - 0x340];
    u8 sight_probe[16];                  /* 0x344: Work area of the sight probe */
} ACTOR2C_WORK;

typedef struct ACTOR2D_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD;                           /* 0xC */
    s8 mesh_swap_on;                     /* 0xE: Non zero while the mesh swapping runs */
    u8 mesh_swap_tick;                   /* 0xF: Counts frames between mesh swaps */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame;                       /* 0xA4: Frame of the running animation */
    u8 anim_time, anim_marks;            /* 0xA5 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0xFC - 0xB4];
    u8 part1_mesh;                       /* 0xFC: Mesh number of model part 1 */
    u8 xFD[0x10C - 0xFD];
    u8 part5_mesh;                       /* 0x10C: Mesh number of another model part */
    u8 x10D[0x158 - 0x10D];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
} ACTOR2D_WORK;

typedef struct ACTOR2E_STATE {
    s16 start_x;                         /* 0x2C8: Where it shot from on x */
    s16 start_y;                         /* 0x2CA: Where it shot from on y */
    s16 start_z;                         /* 0x2CC: Where it shot from on z */
    u8 x2CE[0x2D0 - 0x2CE];
    s32 hit_word;                        /* 0x2D0: Hit word of the head sphere */
    s32 unk_2D4;                         /* 0x2D4: set to 0 at the start; nothing found that reads it */
    s32 segment_mask;                    /* 0x2D8: One bit for each live segment */
    s32 reach_steps;                     /* 0x2DC: Length reached in half steps */
} ACTOR2E_STATE;

typedef struct ACTOR2E_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;                  /* 0x8 */
    u8 extend_step;                      /* 0xB: Count of steps the head has reached out */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x2C8 - 0x160];
    ACTOR2E_STATE state;                 /* 0x2C8 */
} ACTOR2E_WORK;

typedef struct ACTOR2F_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE;                       /* 0xC */
    u8 shake_side;                       /* 0xF: Toggles each frame to shake side to side */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
} ACTOR2F_WORK;

typedef struct ACTOR30_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC;                               /* 0xC */
    s8 talk_pause;                       /* 0xD: Frames left before the mouth starts moving */
    s8 talk_timer;                       /* 0xE: Frames of mouth movement left */
    u8 talk_tick;                        /* 0xF: Counts frames to swap the mouth mesh every fourth one */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no;                          /* 0xAC */
    u8 prev_anim_no;                     /* 0xAD: Animation number before this frame's routine */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0xFC - 0xB4];
    u8 part1_mesh;                       /* 0xFC: Mesh number of model part 1 */
    u8 xFD[0x158 - 0xFD];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x348 - 0x160];
    s16 anim_start;                      /* 0x348: Start frame passed when the animation changes */
} ACTOR30_WORK;

typedef struct ACTOR31_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no;                          /* 0xAC */
    u8 prev_anim_no;                     /* 0xAD: Animation number of the last frame */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x348 - 0x160];
    u16 work_flags;                      /* 0x348: Bit 1 says the action is done */
    s16 random;                          /* 0x34A: New random number each frame */
    s32 unk_34C;                         /* 0x34C: set to 0 at the start; nothing found that reads it */
    u8 x350[0x354 - 0x350];
    s16 ahead_point[3];                  /* 0x354: Point kept 0x100 ahead of the actor */
} ACTOR31_WORK;

typedef struct ACTOR32_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    s8 place_no;                         /* 0xC: Which of the starting places in the table it uses */
    u8 xD, xE, xF;                       /* 0xD */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no;                          /* 0xAC */
    u8 prev_anim_no;                     /* 0xAD: Animation number that was set last */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x328 - 0x160];
    u16 work_flags;                      /* 0x328: Work flags: 1 action done and 2 takes hits and 4 hit this frame */
    u16 random;                          /* 0x32A: New random number each frame */
    s16 timer;                           /* 0x32C: Frame countdown of the action */
    s16 wait_timer;                      /* 0x32E: Countdown of work flag 0x10 */
    u8 x330[0x334 - 0x330];
    s16 rock_step;                       /* 0x334: Position in the roll rocking table or -1 */
    u8 x336[0x338 - 0x336];
    s16 attack;                          /* 0x338: Attack value from the parameter table */
    s16 rise_speed;                      /* 0x33A: Speed upward toward the target height */
    s16 sink_speed;                      /* 0x33C: Speed downward toward the target height */
    u8 x33E[0x348 - 0x33E];
    s32 hit_word;                        /* 0x348: Hit word of the hit sphere with damage in the low 24 bits */
    u8 x34C[0x350 - 0x34C];
    u8 sight_probe[16];                  /* 0x350: Work area of the sight probe */
} ACTOR32_WORK;

typedef struct ACTOR32_R2_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    s8 flight_kind;                      /* 0xC: Placement byte that picks how it turns while flying */
    s8 leg_length;                       /* 0xD: Placement length of a flight leg */
    s8 height_level;                     /* 0xE: Placement value that sets the cruise height */
    u8 xF;                               /* 0xF */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no;                          /* 0xAC */
    u8 prev_anim_no;                     /* 0xAD: Animation of the last frame and 0xFF restarts it */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x31C - 0x160];
    u16 state_flags;                     /* 0x31C: Done and active and hit and turn and attack and death bits */
    s16 random;                          /* 0x31E: New random number each frame */
    s16 action_timer;                    /* 0x320: Frames left in the current action */
    u8 x322[0x326 - 0x322];
    u16 attack;                          /* 0x326: Attack value put into the hit sphere */
    s16 rise_speed;                      /* 0x328: Speed upward toward the goal height */
    s16 sink_speed;                      /* 0x32A: Speed downward toward the goal height */
    u8 x32C[0x32E - 0x32C];
    s16 leg_left;                        /* 0x32E: Distance left before it turns back */
    s16 cruise_height;                   /* 0x330: Height it flies at inside the map box */
    s16 roll_step;                       /* 0x332: Step in the roll table or -1 */
    u8 x334[0x340 - 0x334];
    s32 hit_word;                        /* 0x340: Reply of the hit sphere with the damage in the low bits */
    u8 x344[0x348 - 0x344];
    u8 sight_probe[16];                  /* 0x348: Work area of the sight probe */
} ACTOR32_R2_WORK;

typedef struct ACTOR32_R3_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;                  /* 0x8 */
    u8 sub_step;                         /* 0xB: Sub step of the current flight step */
    s8 formation_place;                  /* 0xC: Place of this member in the formation */
    u8 xD, xE, xF;                       /* 0xD */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no;                          /* 0xAC */
    u8 prev_anim_no;                     /* 0xAD: Last animation number and 0xFF restarts it */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x180 - 0x160];
    s16 joint0_pos[3];                   /* 0x180: Model joint where the hit sphere is put */
    u8 x186[0x308 - 0x186];
    u8 *leader;                          /* 0x308: Leader of the formation */
    u16 act_flags;                       /* 0x30C: Bits for action done and hittable and hit and firing and dead */
    u16 random;                          /* 0x30E: New random number each frame */
    u16 attack_value;                    /* 0x310: Attack value put into the hit sphere */
    s16 fire_timer;                      /* 0x312: Counts frames while firing and a pair goes every fourth */
    s16 idle_step;                       /* 0x314: Step in the idle roll table or -1 */
    s16 step_timer;                      /* 0x316: Frame count of the current flight step */
    u8 x318[0x31A - 0x318];
    s16 sway_accel_x;                    /* 0x31A: X acceleration set by the flight script */
    s16 sway_accel_y;                    /* 0x31C: Y acceleration set by the flight script */
    s16 sway_accel_z;                    /* 0x31E: Z acceleration set by the flight script */
    u8 x320[0x322 - 0x320];
    s16 sway_script_no;                  /* 0x322: Which of the two sway scripts runs */
    u8 x324[0x328 - 0x324];
    s16 home_x;                          /* 0x328: X of the point it is put back at */
    s16 home_y;                          /* 0x32A: Y of the point it is put back at */
    s16 home_z;                          /* 0x32C: Z of the point it is put back at */
    u8 x32E[0x330 - 0x32E];
    s32 hit_word;                        /* 0x330: Hits received by the hit sphere */
    u8 x334[0x338 - 0x334];
    u8 sight_probe[16];                  /* 0x338: Work area of the sight probe */
} ACTOR32_R3_WORK;

typedef struct ACTOR32_R4_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;                  /* 0x8 */
    u8 bob_count;                        /* 0xB: Frame count that drives the bobbing */
    s8 script_no;                        /* 0xC: Which scene script it runs */
    s8 moving;                           /* 0xD: Non zero while it drifts */
    s8 drift_y;                          /* 0xE: Taken from y each moving frame */
    s8 drift_z;                          /* 0xF: Taken from z each moving frame */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
} ACTOR32_R4_WORK;

typedef struct ACTOR33_STATE {
    u8 x2E8[0x2F0 - 0x2E8];
    s32 hit_word;                        /* 0x2F0: Hit word of the hit sphere */
    s32 unk_2F4;                         /* 0x2F4: set to 0 at the start; nothing found that reads it */
    u8 x2F8[0x300 - 0x2F8];
    u8 sight_probe[16];                  /* 0x300: Work area of the sight probe */
    s16 view_shifts[3];                  /* 0x310: View cone settings for the bearing test */
    u8 x316[0x318 - 0x316];
    s32 aim_fixed[3];                    /* 0x318: Fixed point output of the bearing test and aim target */
    u8 x324[0x328 - 0x324];
    s16 damage_pile;                     /* 0x328: Damage added up toward the hurt action */
    s16 unk_32A;                         /* 0x32A: set to 0 at the start; nothing found that reads it */
    s16 turret_yaw;                      /* 0x32C: Turret heading relative to the body */
    s16 action_timer;                    /* 0x32E: Frames left for the running action */
    s8 tread_sound_wait;                 /* 0x330: Frames until the tread sound repeats */
    u8 unk_331;                          /* 0x331: set to 0 at the start; nothing found that reads it */
    u8 body_flags;                       /* 0x332: Bits for hurt and alive and player in sight */
    u8 slide_timer;                      /* 0x333: Frames left of the hurt slide */
    u8 saved_action;                     /* 0x334: Action to return to after the cannon */
    u8 saved_step;                       /* 0x335: Step to return to after the cannon */
    u8 gun_flags;                        /* 0x336: Bits for the queued and running gun burst */
    s8 gun_bursts;                       /* 0x337: Gun bursts left */
    s8 burst_delay;                      /* 0x338: Frames before the burst starts */
    s8 shot_delay;                       /* 0x339: Frames before the next pair of gun shots */
    s8 cannon_repeat;                    /* 0x33A: Cannon repeat count that must be 0 to fire again */
    u8 cannon_cooldown;                  /* 0x33B: Frames before the cannon may fire again */
    u8 player_near;                      /* 0x33C: Set when the player is near so the gun fires lower */
} ACTOR33_STATE;

typedef struct ACTOR33_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no;                          /* 0xAC */
    u8 last_anim;                        /* 0xAD: Animation whose pose has already been set */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0xC4 - 0xB4];
    s16 aim_origin_x;                    /* 0xC4: Point the aim tests start from (x) */
    s16 aim_origin_y;                    /* 0xC6: Point the aim tests start from (y) */
    s16 aim_origin_z;                    /* 0xC8: Point the aim tests start from (z) */
    u8 xCA[0x158 - 0xCA];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x180 - 0x160];
    s16 body_x;                          /* 0x180: Joint position at the body (x) */
    s16 body_y;                          /* 0x182: Joint position at the body (y) */
    s16 body_z;                          /* 0x184: Joint position at the body (z) */
    u8 x186[0x188 - 0x186];
    s16 muzzle_x;                        /* 0x188: Joint position of the gun muzzle (x) */
    s16 muzzle_y;                        /* 0x18A: Joint position of the gun muzzle (y) */
    s16 muzzle_z;                        /* 0x18C: Joint position of the gun muzzle (z) */
    u8 x18E[0x190 - 0x18E];
    s16 wreck_x;                         /* 0x190: Joint position where the wreck is placed (x) */
    s16 wreck_y;                         /* 0x192: Joint position where the wreck is placed (y) */
    s16 wreck_z;                         /* 0x194: Joint position where the wreck is placed (z) */
    u8 x196[0x2E8 - 0x196];
    ACTOR33_STATE state;                 /* 0x2E8 */
} ACTOR33_WORK;

typedef struct ACTOR35_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    s8 flag_no;                          /* 0xC: Story flag number added to 0x400 */
    s8 contents;                         /* 0xD: What it hands over */
    s8 amount;                           /* 0xE: Message or item number or low byte of the money */
    u8 xF;                               /* 0xF */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0xC4 - 0xB4];
    s16 aim_x;                           /* 0xC4: X of the point used for the view test */
    s16 aim_y;                           /* 0xC6: Y of the point used for the view test */
    s16 aim_z;                           /* 0xC8: Z of the point used for the view test */
    u8 xCA[0x158 - 0xCA];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x180 - 0x160];
    s16 joint_x;                         /* 0x180: X of the first model joint */
    s16 joint_y;                         /* 0x182: Y of the first model joint */
    s16 joint_z;                         /* 0x184: Z of the first model joint */
    u8 x186[0x308 - 0x186];
    u16 state_flags;                     /* 0x308: State bits of the object or the trap */
    s16 unk_30A;                         /* 0x30A: set to 0 at the start and to 10 by a damaging hit; nothing found that reads it */
    s32 attack;                          /* 0x30C: Attack word of the hit sphere */
    s16 sphere_x;                        /* 0x310: X of the hit sphere */
    s16 sphere_y;                        /* 0x312: Y of the hit sphere */
    s16 sphere_z;                        /* 0x314: Z of the hit sphere */
    u8 x316[0x318 - 0x316];
    s16 sphere_offset_x;                 /* 0x318: First offset of the sphere turned by the heading */
    s16 sphere_offset_y;                 /* 0x31A: Height offset of the sphere */
    s16 sphere_offset_z;                 /* 0x31C: Third offset of the sphere turned by the heading */
    s16 sphere_radius;                   /* 0x31E: Radius of the hit sphere */
    s32 hit_word;                        /* 0x320: Reply of the hit sphere with the damage in the low bits */
    u8 x324[0x328 - 0x324];
    u8 sight_probe[16];                  /* 0x328: Work area of the sight probe */
} ACTOR35_WORK;

typedef struct ACTOR37_STATE {
    s16 sphere_x;                        /* 0x348: X of the hit sphere being added */
    s16 sphere_y;                        /* 0x34A: Y of the hit sphere being added */
    s16 sphere_z;                        /* 0x34C: Z of the hit sphere being added */
    u8 x34E[0x350 - 0x34E];
    s32 hit_word;                        /* 0x350: Reply of the body hit sphere with the damage in the low bits */
    u8 x354[0x368 - 0x354];
    u8 sight_probe[16];                  /* 0x368: Work area of the sight probe */
    s16 turn_start_pos[3];               /* 0x378: Position stored when it stops to turn */
    u8 x37E[0x380 - 0x37E];
    s16 goal_heading;                    /* 0x380: Heading it turns to */
    s16 turn_rate;                       /* 0x382: Most it turns in one frame */
    u8 turn_count;                       /* 0x384: Count of walk timer ends before a quarter turn */
    s8 step_timer;                       /* 0x385: Frames left in the current step */
    u8 attack_cooldown;                  /* 0x386: Frames before it may attack again */
    s8 fade_delay;                       /* 0x387: Frames before the colour fades */
    u8 x388[0x395 - 0x388];
    u8 stand_attack_level;               /* 0x395: Raised then lowered during the standing attack */
} ACTOR37_STATE;

typedef struct ACTOR37_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD;                           /* 0xC */
    s8 turn_side;                        /* 0xE: Which side the quarter turn goes to */
    u8 xF;                               /* 0xF */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s8 tint_red;                         /* 0x64: Red level used to fade the colour */
    s8 tint_green;                       /* 0x65: Green level used to fade the colour */
    s8 tint_blue;                        /* 0x66: Blue level used to fade the colour */
    u8 unk_67;                           /* 0x67: set to 0 at the start; nothing found that reads it */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x73 - 0x70];
    u8 attack;                           /* 0x73: Attack value of the body hit sphere */
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time;            /* 0xA4 */
    s8 anim_mark;                        /* 0xA6: Cue of the current animation frame */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0xC4 - 0xB4];
    s32 map_contact;                     /* 0xC4: Result of the map collision test */
    s16 limb_attack;                     /* 0xC8: Attack value of the two moving hit spheres */
    u8 body_flags;                       /* 0xCA: Moving spheres and sight and knock back and floor bits */
    u8 follow_timer;                     /* 0xCB: Frames spent following the player */
    u8 xCC[0x158 - 0xCC];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x180 - 0x160];
    s16 joint_x;                         /* 0x180: X of the first model joint */
    s16 joint_y;                         /* 0x182: Y of the first model joint */
    s16 joint_z;                         /* 0x184: Z of the first model joint */
    u8 x186[0x1D8 - 0x186];
    s16 damage_recent;                   /* 0x1D8: Damage added per hit that falls by 1 a frame */
    u16 random;                          /* 0x1DA: Random number whose low bit picks a side */
    u8 light_hits;                       /* 0x1DC: Count of light hits during a chase */
    u8 hurt_cooldown;                    /* 0x1DD: Frames in which a further light hit is counted */
    u8 chase_timer;                      /* 0x1DE: Frames left to chase the player */
    u8 x1DF[0x348 - 0x1DF];
    ACTOR37_STATE state;                 /* 0x348 */
} ACTOR37_WORK;

typedef struct ACTOR39_R1_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_speed;                      /* 0x64: Turn speed set at setup */
    s16 turn_b;                          /* 0x66 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
} ACTOR39_R1_WORK;

typedef struct ACTOR3B_STATE {
    s16 sphere_pos[3];                   /* 0x308: Position given to the hit sphere */
    u8 x30E[0x310 - 0x30E];
    s32 unk_310;                         /* 0x310: set to 0 at the start; Actor3B_main copies bytes from 0x310 to the scratchpad before the model is built */
    s32 unk_314;                         /* 0x314: set to 0 at the start; Actor3B_main copies bytes from 0x310 to the scratchpad before the model is built */
    s32 unk_318;                         /* 0x318: set to 0 at the start; Actor3B_main copies bytes from 0x310 to the scratchpad before the model is built */
    s32 unk_31C;                         /* 0x31C: set to 0 at the start; Actor3B_main copies bytes from 0x310 to the scratchpad before the model is built */
    s16 turret_pitch;                    /* 0x320: First of the turret angles */
    s16 turret_yaw;                      /* 0x322: Turret heading relative to the body */
    s16 turret_roll;                     /* 0x324: Third of the turret angles */
    u8 x326[0x328 - 0x326];
    s16 gun_pitch;                       /* 0x328: Pitch of the gun */
    u8 x32A[0x32C - 0x32A];
    s32 unk_32C;                         /* 0x32C: set to 0 at the start; nothing found that reads it */
    s32 hit_word;                        /* 0x330: Hit received this frame with the damage in the low 24 bits */
    s32 unk_334;                         /* 0x334: set to 0 at the start; nothing found that reads it */
    u8 sight_probe[16];                  /* 0x338: Work area of the sight probe */
    s32 aim_distance;                    /* 0x348: Player distance when the gun pitch was last worked out */
    s16 view_shifts[3];                  /* 0x34C: View cone settings for the bearing test */
    u8 x352[0x354 - 0x352];
    s32 aim_fixed[3];                    /* 0x354: Fixed point output of the bearing test */
    u8 x360[0x364 - 0x360];
    u16 contact_attack;                  /* 0x364: Attack value from the parameter table given to the hit sphere */
    s16 shot_speed;                      /* 0x366: Speed of the lobbed shot */
    s16 gun_pitch_wanted;                /* 0x368: Pitch the gun is being turned to */
    u8 body_flags;                       /* 0x36A: Bits for hit and alive and player noticed */
    u8 notice_timer;                     /* 0x36B: Frames the player stays noticed after leaving sight */
    s8 cooldown_timer;                   /* 0x36C: Frames before the turret may shoot again */
    s8 shots_left;                       /* 0x36D: Shots left in the burst */
    u8 shot_wait_timer;                  /* 0x36E: Frames of pause left after a shot */
    u8 x36F[0x370 - 0x36F];
    s8 sound_timer;                      /* 0x370: Frames before the turning sound plays again */
} ACTOR3B_STATE;

typedef struct ACTOR3B_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0xC4 - 0xB4];
    s16 aim_from[3];                     /* 0xC4: Point the bearing test and aiming measure from */
    u8 xCA[0x158 - 0xCA];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x190 - 0x160];
    s16 body_point_x;                    /* 0x190: X of the body point used for the hit sphere and death blast */
    s16 body_point_y;                    /* 0x192: Y of the body point used for the hit sphere and death blast */
    s16 body_point_z;                    /* 0x194: Z of the body point used for the hit sphere and death blast */
    u8 x196[0x198 - 0x196];
    s16 muzzle_x;                        /* 0x198: X of the gun muzzle where shots start */
    s16 muzzle_y;                        /* 0x19A: Y of the gun muzzle where shots start */
    s16 muzzle_z;                        /* 0x19C: Z of the gun muzzle where shots start */
    u8 x19E[0x308 - 0x19E];
    ACTOR3B_STATE state;                 /* 0x308 */
} ACTOR3B_WORK;

typedef struct ACTOR3D_STATE {
    u8 x348[0x358 - 0x348];
    s32 sight_seen;                      /* 0x358: Result of the sight probe check this frame */
    s32 map_flags;                       /* 0x35C: Bits for wall and on ground and move undone at a change of floor height */
    s16 hit_x;                           /* 0x360: X of the hit sphere centre */
    s16 hit_y;                           /* 0x362: Y of the hit sphere centre */
    s16 hit_z;                           /* 0x364: Z of the hit sphere centre */
    u8 x366[0x368 - 0x366];
    s32 hit_word;                        /* 0x368: Hit received with the damage in the low 24 bits */
    u8 x36C[0x370 - 0x36C];
    s16 hit_source[3];                   /* 0x370: Place the hit came from used to set the throw heading */
    u8 x376[0x378 - 0x376];
    s32 attack_word;                     /* 0x378: Attack value carried by the hit sphere */
    u16 wait_timer;                      /* 0x37C: Frames of waiting left before walking */
    u16 walk_timer;                      /* 0x37E: Frames of walking left before waiting */
    u16 attack_timer;                    /* 0x380: Frames left of the current attack step */
    u16 back_timer;                      /* 0x382: Frames left of backing away */
    s16 target_heading;                  /* 0x384: Heading the actor turns to when it turns around */
    s16 thrown_damage;                   /* 0x386: Damage added up while thrown back that throws it again at the limit */
} ACTOR3D_STATE;

typedef struct ACTOR3D_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame;                       /* 0xA4: Animation frame tested for footfalls */
    u8 anim_time, anim_marks;            /* 0xA5 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x348 - 0x160];
    ACTOR3D_STATE state;                 /* 0x348 */
} ACTOR3D_WORK;

typedef struct ACTOR3E_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame;                       /* 0xA4: Present pose of the animation */
    u8 anim_time, anim_marks;            /* 0xA5 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x348 - 0x160];
    u8 sight_probe[16];                  /* 0x348: Work area of the sight probe */
    s32 player_seen;                     /* 0x358: Result of the last sight probe */
    s32 map_bits;                        /* 0x35C: Bit 1 is a wall and bit 2 is on the floor */
    s16 sphere_pos[4];                   /* 0x360: Centre of the hit sphere */
    s32 hit_word;                        /* 0x368: Hit word of its sphere */
    s32 unk_36C;                         /* 0x36C: set to 0 at the start; nothing found that reads it */
    s32 attack_word;                     /* 0x370: Attack of its sphere and 0 while not attacking */
    u16 fly_speed;                       /* 0x374: Speed picked from the table on the rise and used when it flies */
    u16 wait_timer;                      /* 0x376: Countdown of the waiting action */
    u16 fly_timer;                       /* 0x378: Countdown of the flying and chasing actions */
} ACTOR3E_WORK;

typedef struct ACTOR3F_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0xFC - 0xB4];
    u8 part1_mesh;                       /* 0xFC: Mesh number of model part 1 */
    u8 xFD[0x158 - 0xFD];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
} ACTOR3F_WORK;

typedef struct ACTOR40_STATE {
    u8 *gun_smoke[2];                    /* 0x2C8: Smoke emitter of each broken gun */
    u8 x2D0[0x300 - 0x2D0];
    u8 sight_probe[16];                  /* 0x300: Work area of the sight probe */
    u8 *held_shot;                       /* 0x310: Homing shot being held */
    s32 temp_fixed[3];                   /* 0x314: Fixed point position used while working out points */
    u8 x320[0x324 - 0x320];
    s16 temp_point[3];                   /* 0x324: Short position used while working out points */
    u8 x32A[0x32C - 0x32A];
    s16 gun_life[2];                     /* 0x32C: Life of the two guns */
    s16 gun_pitch[2];                    /* 0x330: Aim pitch of the two guns */
    s16 attack_timer;                    /* 0x334: Countdown before the next attack stage */
    s16 unk_336;                         /* 0x336: set to 0 at the start; nothing found that reads it */
    s16 unk_338;                         /* 0x338: set to 0 at the start; nothing found that reads it */
    s16 unk_33A;                         /* 0x33A: set to 0 at the start; nothing found that reads it */
    u8 x33C[0x344 - 0x33C];
    u16 gun_timer;                       /* 0x344: Frames until the next volley */
    s16 random;                          /* 0x346: Random number drawn each frame */
    u8 x348[0x349 - 0x348];
    u8 homing_step;                      /* 0x349: Entry of the homing attack table */
    u8 homing_phase;                     /* 0x34A: Progress within the homing attack step */
    u8 gun_step;                         /* 0x34B: Entry of the gun table */
    u8 unk_34C;                          /* 0x34C: set to 0 at the start; nothing found that reads it */
    u8 work_flags;                       /* 0x34D: Bits for held shot and gun started and action table skipped */
    u8 release_timer;                    /* 0x34E: Frames before a ready shot is released */
    u8 volley_count;                     /* 0x34F: Volleys fired so far */
} ACTOR40_STATE;

typedef struct ACTOR40_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;                  /* 0x8 */
    u8 shot_side;                        /* 0xB: Which side the homing attack is firing from */
    s8 owner_id;                         /* 0xC: Id of the actor it rides on */
    u8 turn_request;                     /* 0xD: Bit set by the owner to make it turn */
    s8 hit_flash;                        /* 0xE: Set by the owner on a body hit to flash the parts */
    u8 xF;                               /* 0xF */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x73 - 0x70];
    u8 contact_attack;                   /* 0x73: Contact attack taken from the parameter row */
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time;            /* 0xA4 */
    u8 anim_marks;                       /* 0xA6: Marks of the animation */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x180 - 0x160];
    s16 joint_pos[20];                   /* 0x180: Five joint records of x y z and colour */
    u8 x1A8[0x2C8 - 0x1A8];
    ACTOR40_STATE state;                 /* 0x2C8 */
} ACTOR40_WORK;

typedef struct ACTOR41_STATE {
    s32 unk_2E8;                         /* 0x2E8: set to 0 at the start; nothing found that reads it */
    s32 unk_2EC;                         /* 0x2EC: set to 0 at the start; nothing found that reads it */
    s32 unk_2F0;                         /* 0x2F0: set to 0 at the start; nothing found that reads it */
    s32 scratch_fixed[3];                /* 0x2F4: Fixed point scratch for aim tests and scale */
    u8 x300[0x30C - 0x300];
    s16 scratch_vector[3];               /* 0x30C: Scratch for route target and angles and offsets */
    u8 x312[0x314 - 0x312];
    s32 hit_word;                        /* 0x314: First of the four hit words */
    u8 x318[0x31C - 0x318];
    s32 hit_word_2;                      /* 0x31C: Second of the four hit words */
    u8 x320[0x324 - 0x320];
    s32 hit_word_3;                      /* 0x324: Third of the four hit words */
    u8 x328[0x32C - 0x328];
    s32 hit_word_4;                      /* 0x32C: Fourth of the four hit words */
    u8 x330[0x334 - 0x330];
    u8 sight_probe[16];                  /* 0x334: Work area of the sight probe */
    s32 point_dist;                      /* 0x344: Distance to the route point this frame */
    s32 prev_point_dist;                 /* 0x348: Distance to the route point the frame before */
    u8 x34C[0x350 - 0x34C];
    s16 left_gun_yaw;                    /* 0x350: Turn of the first gun from the heading */
    s16 right_gun_yaw;                   /* 0x352: Turn of the second gun from the heading */
    s16 unk_354;                         /* 0x354: set to 0 and then 0xF0 at the start; nothing found that reads it */
    s16 unk_356;                         /* 0x356: set to 0 and then 0x68 at the start; nothing found that reads it */
    s16 left_gun_life;                   /* 0x358: Life of the first gun */
    s16 right_gun_life;                  /* 0x35A: Life of the second gun */
    s16 shot_delay;                      /* 0x35C: Uses of action 7 left before it fires again */
    s16 blast_timer;                     /* 0x35E: Frames of dying blasts left */
    s16 frame_random;                    /* 0x360: Random number drawn each frame */
    u8 x362[0x363 - 0x362];
    u8 walk_flags;                       /* 0x363: Bits for foot down and may walk and fighting and new distance */
    s8 gun_delay;                        /* 0x364: Frames before the gun may fire */
    u8 gun_step;                         /* 0x365: Index into the gun routine table */
    s8 gun_no;                           /* 0x366: Which gun is next or -1 when both are broken */
    u8 route_point;                      /* 0x367: Index of the route point */
    u8 turn_speed;                       /* 0x368: Turn per frame toward the route point */
    u8 turn_fraction;                    /* 0x369: Tenths carried over when the turn speed is raised */
    u8 blast_sound_done;                 /* 0x36A: Set once the dying sound has played */
} ACTOR41_STATE;

typedef struct ACTOR41_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    s8 rider_id;                         /* 0xC: Object id of the actor 0x40 riding it */
    u8 xD, xE, xF;                       /* 0xD */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x73 - 0x70];
    u8 contact_attack;                   /* 0x73: Attack value of the body hit spheres */
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time;            /* 0xA4 */
    u8 anim_marks;                       /* 0xA6: Mark bits of the present animation frame */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no;                          /* 0xAC */
    u8 anim_prev;                        /* 0xAD: Animation number last asked for */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0xC4 - 0xB4];
    s16 aim_from[3];                     /* 0xC4: Point the bearing test starts from */
    u8 xCA[0x158 - 0xCA];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x180 - 0x160];
    s16 joint_pos[32];                   /* 0x180: Eight joint records of x y z and colour */
    u8 x1C0[0x2E8 - 0x1C0];
    ACTOR41_STATE state;                 /* 0x2E8 */
} ACTOR41_WORK;

typedef struct ACTOR42_R1_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC;                               /* 0xC */
    s8 anim_request;                     /* 0xD: set to start the next animation */
    s8 next_anim;                        /* 0xE: animation to start when asked */
    u8 xF;                               /* 0xF */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
} ACTOR42_R1_WORK;

typedef struct ACTOR43_STATE {
    u16 work_flags;                      /* 0x348: Bits for hit spheres on and knock down side and player in sight */
    u16 random;                          /* 0x34A: Random word drawn each frame */
    s16 action_timer;                    /* 0x34C: Frame counter of the running action */
    s16 rise_timer;                      /* 0x34E: Frame counter of the rise and fall when thrown */
    s16 shot_delay;                      /* 0x350: Frames before the next shot */
    u8 x352[0x354 - 0x352];
    s32 hit_heading;                     /* 0x354: Heading taken from the side the hit came from */
    u8 x358[0x35A - 0x358];
    u16 damage_sum;                      /* 0x35A: Body damage added up toward the limit */
    u8 x35C[0x35E - 0x35C];
    s16 guard_damage_sum;                /* 0x35E: Front sphere damage added up toward the guard limit */
    u8 x360[0x368 - 0x360];
    s32 hit_word;                        /* 0x368: Hit word of the body hit sphere */
    s32 unk_36C;                         /* 0x36C: set to 0 at the start; nothing found that reads it */
    s16 hit_from_x;                      /* 0x370: Source point of the body hit (x) */
    s16 hit_from_y;                      /* 0x372: Source point of the body hit (y) */
    s16 hit_from_z;                      /* 0x374: Source point of the body hit (z) */
    u8 x376[0x378 - 0x376];
    s32 front_hit_word;                  /* 0x378: Hit word of the front hit sphere */
    s32 unk_37C;                         /* 0x37C: set to 0 at the start; nothing found that reads it */
    s16 front_hit_from_x;                /* 0x380: Source point of the front hit (x) */
    s16 front_hit_from_y;                /* 0x382: Source point of the front hit (y) */
    s16 front_hit_from_z;                /* 0x384: Source point of the front hit (z) */
    u8 x386[0x398 - 0x386];
    s16 home_x;                          /* 0x398: Position at set up (x) */
    s16 home_y;                          /* 0x39A: Position at set up (y) */
    s16 home_z;                          /* 0x39C: Position at set up (z) */
} ACTOR43_STATE;

typedef struct ACTOR43_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 unk_75;                           /* 0x75: set to 0 at the start; nothing found that reads it */
    u8 x76[0x78 - 0x76];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame;                       /* 0xA4: frame of the running animation */
    u8 anim_time, anim_marks;            /* 0xA5 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x188 - 0x160];
    s16 muzzle_x;                        /* 0x188: Joint position shots start from (x) */
    s16 muzzle_y;                        /* 0x18A: Joint position shots start from (y) */
    s16 muzzle_z;                        /* 0x18C: Joint position shots start from (z) */
    u8 x18E[0x348 - 0x18E];
    ACTOR43_STATE state;                 /* 0x348 */
} ACTOR43_WORK;

typedef struct ACTOR48_STATE {
    u8 x308[0x320 - 0x308];
    s32 hit_word_first;                  /* 0x320: Reply of the first hit sphere cleared each frame */
    u8 x324[0x328 - 0x324];
    s32 hit_word_second;                 /* 0x328: Reply of the second hit sphere cleared each frame */
    u8 x32C[0x330 - 0x32C];
    s32 hit_word_third;                  /* 0x330: Reply of the third hit sphere cleared each frame */
    u8 x334[0x338 - 0x334];
    s32 hit_word_fourth;                 /* 0x338: Reply of the fourth hit sphere cleared each frame */
    u8 x33C[0x340 - 0x33C];
    s16 blast_offset[3];                 /* 0x340: Offset from the joint where a death blast appears */
    u8 x346[0x34E - 0x346];
    s16 random;                          /* 0x34E: Random number drawn each frame */
    s8 death_timer;                      /* 0x350: Frames left of the death blasts */
} ACTOR48_STATE;

typedef struct ACTOR48_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    s8 owner_id;                         /* 0xC: Id of the boss it belongs to */
    s8 carrier_id;                       /* 0xD: Id of the object it hangs from */
    u8 orders;                           /* 0xE: Order bits set by the boss */
    u8 xF;                               /* 0xF */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x73 - 0x70];
    u8 contact_attack;                   /* 0x73: Contact attack taken from the parameter row */
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time;            /* 0xA4 */
    u8 anim_mark;                        /* 0xA6: Event mark of the running animation */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no;                          /* 0xAC */
    u8 prev_anim;                        /* 0xAD: Animation of the last frame */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    s32 root_matrix_rot[4];              /* 0x160: first half of the matrix taken from the carrier */
    s32 root_matrix_pos[4];              /* 0x170: second half of the matrix taken from the carrier */
    u8 x180[0x308 - 0x180];
    ACTOR48_STATE state;                 /* 0x308 */
} ACTOR48_WORK;

typedef struct ACTOR4A_R1_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC;                               /* 0xC */
    s8 next_anim;                        /* 0xD: Animation asked for by the scene */
    s8 anim_request;                     /* 0xE: Set when the scene wants the new animation */
    u8 xF;                               /* 0xF */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    s32 unk_70;                          /* 0x70: set to 0 at the start; nothing found that reads it */
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x348 - 0x160];
    s32 unk_348;                         /* 0x348: set to 0 at the start; nothing found that reads it */
    u8 x34C[0x358 - 0x34C];
    u8 table_anim;                       /* 0x358: Animation of the current table entry */
    u8 anim_timer;                       /* 0x359: Frames left of the current table entry */
    u8 anim_index;                       /* 0x35A: Entry of the animation table */
} ACTOR4A_R1_WORK;

typedef struct ACTOR4A_R2_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    s8 talk_wait;                        /* 0xC: frames left before the next talk step */
    u8 xD, xE, xF;                       /* 0xD */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    s32 unk_70;                          /* 0x70: set to 0 at the start; nothing found that reads it */
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
} ACTOR4A_R2_WORK;

typedef struct ACTOR4B_STATE {
    u8 x328[0x32C - 0x328];
    u16 work_flags;                      /* 0x32C: Bits for next action and takes damage and hit sphere and player seen */
    u16 random;                          /* 0x32E: Random word drawn each frame */
    u16 action_timer;                    /* 0x330: Frame countdown of the running action */
    u8 x332[0x334 - 0x332];
    u16 attack_power;                    /* 0x334: Attack value of the hit sphere */
    s16 damage_pile;                     /* 0x336: Damage added up toward a stagger */
    s16 hit_sphere_x;                    /* 0x338: Centre of the hit sphere (x) */
    s16 hit_sphere_y;                    /* 0x33A: Centre of the hit sphere (y) */
    s16 hit_sphere_z;                    /* 0x33C: Centre of the hit sphere (z) */
    u8 x33E[0x340 - 0x33E];
    s32 hit_word;                        /* 0x340: Hit received by the hit sphere */
    u8 x344[0x350 - 0x344];
    u8 sight_probe;                      /* 0x350: state of the sight probe */
} ACTOR4B_STATE;

typedef struct ACTOR4B_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;
    u8 attack_stage;                     /* 0xB: Where the attack cycle is: 1 to 3 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame;                       /* 0xA4: frame of the running animation */
    u8 anim_time, anim_marks;            /* 0xA5 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no;                          /* 0xAC */
    u8 last_anim;                        /* 0xAD: Animation number at the start of the frame */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0xC4 - 0xB4];
    s16 aim_origin_x;                    /* 0xC4: Point the aim test starts from (x) */
    s16 aim_origin_y;                    /* 0xC6: Point the aim test starts from (y) */
    s16 aim_origin_z;                    /* 0xC8: Point the aim test starts from (z) */
    u8 xCA[0x158 - 0xCA];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x180 - 0x160];
    s16 body_x;                          /* 0x180: Joint position at the body (x) */
    s16 body_y;                          /* 0x182: Joint position at the body (y) */
    s16 body_z;                          /* 0x184: Joint position at the body (z) */
    u8 x186[0x188 - 0x186];
    s16 muzzle_x;                        /* 0x188: Joint position shots start from (x) */
    s16 muzzle_y;                        /* 0x18A: Joint position shots start from (y) */
    s16 muzzle_z;                        /* 0x18C: Joint position shots start from (z) */
    u8 x18E[0x1C0 - 0x18E];
    s16 attack_joint_x;                  /* 0x1C0: Joint position of the attack hit sphere (x) */
    s16 attack_joint_y;                  /* 0x1C2: Joint position of the attack hit sphere (y) */
    s16 attack_joint_z;                  /* 0x1C4: Joint position of the attack hit sphere (z) */
    u8 x1C6[0x328 - 0x1C6];
    ACTOR4B_STATE state;                 /* 0x328 */
} ACTOR4B_WORK;

typedef struct ACTOR4E_STATE {
    s16 home_x;                          /* 0x364: Start position (x) */
    s16 home_y;                          /* 0x366: Start position (y) */
    s16 home_z;                          /* 0x368: Start position (z) */
} ACTOR4E_STATE;

typedef struct ACTOR4E_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;                  /* 0x8 */
    u8 first_frame_done;                 /* 0xB: Set after the first frame so that animation starts on the second */
    u8 xC;                               /* 0xC */
    s8 roam_range;                       /* 0xD: Range from the start point in units of 128 with 0 for no limit */
    u8 xE, xF;                           /* 0xE */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_limit;                      /* 0x64: Largest turn per frame when heading home */
    s16 turn_rate;                       /* 0x66: Turn per frame while wandering */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x34C - 0x160];
    s16 action_timer;                    /* 0x34C: Frames left in the current action */
    u8 x34E[0x350 - 0x34E];
    u32 home_dist;                       /* 0x350: Distance to the start point shifted down by 7 */
    u8 x354[0x364 - 0x354];
    ACTOR4E_STATE state;                 /* 0x364 */
} ACTOR4E_WORK;

typedef struct ACTOR57_STATE {
    u8 x348[0x350 - 0x348];
    s32 hit_word;                        /* 0x350: Reply of the hit sphere with damage in the low 24 bits */
    s32 unk_354;                         /* 0x354: set to 0 at the start; nothing found that reads it */
    u8 x358[0x360 - 0x358];
    u8 sight_probe;                      /* 0x360: Start of the sight probe record */
    u8 x361[0x3A8 - 0x361];
    s32 map_hit;                         /* 0x3A8: Result of the map test with 0xF00 meaning a wall */
    s16 turn_back_heading;               /* 0x3AC: Heading to turn to after a wall */
    s16 damage_sum;                      /* 0x3AE: Damage built up toward a heavy hit */
    u8 x3B0[0x3B2 - 0x3B0];
    u16 random;                          /* 0x3B2: Random number drawn each frame */
    u8 state_flags;                      /* 0x3B4: Bit 4 heavy hit, 8 hit sphere and wall turn, 0x10 sees the player, 0x20 wanders */
} ACTOR57_STATE;

typedef struct ACTOR57_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;
    u8 attack_choice;                    /* 0xB: Attack picked: 1 to 3 and 0 when none is running */
    s8 turn_side;                        /* 0xC: Non-zero turns the other way when turning back */
    u8 xD, xE;                           /* 0xD */
    u8 model_variant;                    /* 0xF: Low bits of the variant used to load the model */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x73 - 0x70];
    u8 contact_attack;                   /* 0x73: Attack value on contact from the parameter row */
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no;                          /* 0xAC */
    u8 prev_anim_no;                     /* 0xAD: Animation number last set */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x180 - 0x160];
    u16 part0_x;                         /* 0x180: X of model part position 0 */
    u16 part0_y;                         /* 0x182: Y of model part position 0 */
    u16 part0_z;                         /* 0x184: Z of model part position 0 */
    u8 x186[0x188 - 0x186];
    u16 part1_x;                         /* 0x188: X of model part position 1 */
    u16 part1_y;                         /* 0x18A: Y of model part position 1 */
    u16 part1_z;                         /* 0x18C: Z of model part position 1 */
    u8 x18E[0x1D8 - 0x18E];
    s16 step_timer;                      /* 0x1D8: Countdown of the running action */
    u8 x1DA[0x1DC - 0x1DA];
    u8 unk_1DC;                          /* 0x1DC: set to 0 when an attack is picked; nothing found that reads it */
    u8 die_blast_count;                  /* 0x1DD: Number of death blasts set off so far */
    u8 lob_direction;                    /* 0x1DE: Index into the table of lob headings */
    u8 x1DF[0x348 - 0x1DF];
    ACTOR57_STATE state;                 /* 0x348 */
} ACTOR57_WORK;

typedef struct ACTOR58_STATE {
    s16 unk_348;                         /* 0x348: set to 0 at the start; nothing found that reads it */
    s16 anim_start;                      /* 0x34A: start value passed when an animation is set */
    u8 *face_a_script;                   /* 0x34C: frame list of the first face track */
    u8 *face_b_script;                   /* 0x350: frame list of the second face track */
    s8 face_a_entry;                     /* 0x354: entry of the first face track */
    s8 face_a_shown;                     /* 0x355: cell last shown by the first face track */
    s8 unk_356;                          /* 0x356: set to 0 when the first face track is set; nothing found that reads it */
    s8 face_b_entry;                     /* 0x357: entry of the second face track */
    s8 face_b_shown;                     /* 0x358: cell last shown by the second face track */
    s8 unk_359;                          /* 0x359: set to 0 when the second face track is set; nothing found that reads it */
    u8 shadow_on;                        /* 0x35A: nonzero queues the shadow */
} ACTOR58_STATE;

typedef struct ACTOR58_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x348 - 0x160];
    ACTOR58_STATE state;                 /* 0x348 */
} ACTOR58_WORK;

typedef struct ACTOR59_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x188 - 0x160];
    s16 joint1_pos[4];                   /* 0x188: position of model joint 1 */
    s16 joint2_pos[4];                   /* 0x190: position of model joint 2 */
} ACTOR59_WORK;

typedef struct ACTOR5D_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame;                       /* 0xA4: Present frame of the animation */
    u8 anim_time, anim_marks;            /* 0xA5 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no;                          /* 0xAC */
    u8 anim_prev;                        /* 0xAD: Previous animation and 0xFF restarts it to hold the pose */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x34A - 0x160];
    s16 anim_start;                      /* 0x34A: Start step given to the animation */
    s32 face_script;                     /* 0x34C: Address of the face script */
    u8 face_frame;                       /* 0x350: Present cell of the face script */
    s8 face_shown;                       /* 0x351: Cell last loaded and -1 forces a load */
    s8 face_index;                       /* 0x352: Entry in the face script */
    u8 shadow_kind;                      /* 0x353: Which shadow is drawn */
} ACTOR5D_WORK;

typedef struct ACTOR60_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD;                           /* 0xC */
    u16 turn_angle;                      /* 0xE: angle the model is turned by */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_a, turn_b;                  /* 0x64 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x19E - 0x160];
    u16 part3_color;                     /* 0x19E: colour of model part 3 */
} ACTOR60_WORK;

typedef struct ACTOR62_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;                  /* 0x8 */
    u8 anim_wait;                        /* 0xB: 0 on the frame an animation starts and a wait count while blocked */
    u8 xC, xD;                           /* 0xC */
    s8 scale_no;                         /* 0xE: Index into the scale table */
    u8 xF;                               /* 0xF */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_rate;                       /* 0x64: Turn per frame */
    s16 walk_turn;                       /* 0x66: Turn added to the heading each walking frame */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no;                          /* 0xAC */
    u8 anim_prev;                        /* 0xAD: Animation number of the frame before */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0xC4 - 0xB4];
    s16 aim_point[4];                    /* 0xC4: Head position copied for the bearing test */
    u8 xCC[0x158 - 0xCC];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x180 - 0x160];
    s16 head_x;                          /* 0x180: Head position on x */
    s16 head_y;                          /* 0x182: Head position on y */
    s16 head_z;                          /* 0x184: Head position on z */
    u8 x186[0x348 - 0x186];
    s16 unk_348;                         /* 0x348: set to 0 at the start; nothing found that reads it */
    s16 goal_heading;                    /* 0x34A: Heading to turn about to */
    u8 x34C[0x350 - 0x34C];
    u32 player_range;                    /* 0x350: Distance to the player */
    s32 hit_word;                        /* 0x354: Hit word cleared each frame */
    s32 unk_358;                         /* 0x358: set to 0 at the start; nothing found that reads it */
    s16 above_point[4];                  /* 0x35C: Point a little above the actor kept while in play */
    u8 x364[0x36C - 0x364];
    s16 home_pos[4];                     /* 0x36C: Start position */
} ACTOR62_WORK;

typedef struct ACTOR63_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s16 turn_rate;                       /* 0x64: Turn per frame toward the player */
    s16 turn_b;                          /* 0x66 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time, anim_marks; /* 0xA4 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x348 - 0x160];
    s16 home_x;                          /* 0x348: Position at init on x */
    s16 home_y;                          /* 0x34A: Position at init on y */
    s16 home_z;                          /* 0x34C: Position at init on z */
    u8 x34E[0x354 - 0x34E];
    u8 *script_set;                      /* 0x354: Four scripts picked at random by command 0x91 */
    u8 *script;                          /* 0x358: Next command byte */
    u8 script_flags;                     /* 0x35C: Bit 1 is player noticed and bit 2 is no solid test */
    u8 reactions_left;                   /* 0x35D: Jumps back it has left */
    u16 command_timer;                   /* 0x35E: Frame count of the present command */
    s32 map_hit;                         /* 0x360: Result of the map test */
    s16 command_arg0;                    /* 0x364: walk goal x or chase stop range */
    s16 command_arg1;                    /* 0x366: walk goal z or chase offset on x */
    s16 chase_offset_z;                  /* 0x368: Offset from the player on z that it chases */
    u8 x36A[0x388 - 0x36A];
    s32 hit_word;                        /* 0x388: Hit word of its sphere */
} ACTOR63_WORK;

typedef struct ACTOR67_STATE {
    u8 x348[0x350 - 0x348];
    s32 hit_word;                        /* 0x350: reply of the body hit sphere */
    u8 x354[0x368 - 0x354];
    u8 sight_probe;                      /* 0x368: state of the sight probe */
    u8 x369[0x378 - 0x369];
    s16 turn_start_pos[4];               /* 0x378: position where a wall pause turn started */
    s16 target_heading;                  /* 0x380: Heading a turn goes to or starts from */
    s16 turn_rate;                       /* 0x382: Heading change each frame toward the player */
    u8 pause_count;                      /* 0x384: Animation marks counted before a quarter turn */
    s8 action_timer;                     /* 0x385: Frame countdown of the running step */
    u8 attack_cooldown;                  /* 0x386: Frames before the next attack */
    s8 fade_delay;                       /* 0x387: Frames before the colour fade starts */
    u8 x388[0x395 - 0x388];
    u8 stand_attack_level;               /* 0x395: Raised and lowered by 8 a frame in the standing attack; the hit spheres go off at 0x20 */
} ACTOR67_STATE;

typedef struct ACTOR67_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u8 x1A[0x1C - 0x1A];
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    u8 x32[0x34 - 0x32];
    s32 prev_x_fixed, prev_y_fixed, prev_z_fixed; /* 0x34 */
    u8 x40[0x44 - 0x40];
    s16 speed_x, speed_y, speed_z;       /* 0x44 */
    u8 x4A[0x4C - 0x4A];
    s16 accel_x, accel_y, accel_z;       /* 0x4C */
    u8 x52[0x54 - 0x52];
    s16 pitch, heading, roll;            /* 0x54 */
    u8 x5A[0x5C - 0x5A];
    s16 prev_pitch, prev_heading, prev_roll; /* 0x5C */
    u8 x62[0x64 - 0x62];
    s8 fade_red;                         /* 0x64: Red level of the colour fade */
    s8 fade_green;                       /* 0x65: Green level of the colour fade */
    s8 fade_blue;                        /* 0x66: Blue level of the colour fade */
    u8 unk_67;                           /* 0x67: set to 0 at the start; nothing found that reads it */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x73 - 0x70];
    u8 body_attack;                      /* 0x73: Attack value of the body hit sphere */
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    void *model;                         /* 0x88 */
    u8 x8C[0x94 - 0x8C];
    u8 *anim_steps, *anim_step;          /* 0x94 */
    u8 x9C[0xA4 - 0x9C];
    u8 anim_frame, anim_time;            /* 0xA4 */
    s8 anim_event;                       /* 0xA6: Animation mark of the current frame */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0xC4 - 0xB4];
    s32 map_hit;                         /* 0xC4: Result bits of the map collision */
    u16 attack_power;                    /* 0xC8: Attack value of the current attack */
    u8 work_flags;                       /* 0xCA: Bits for attack spheres and knocked back and ignoring the floor */
    u8 follow_timer;                     /* 0xCB: frames spent following the player */
    u8 xCC[0x158 - 0xCC];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x180 - 0x160];
    s16 body_x;                          /* 0x180: Joint position at the body (x) */
    s16 body_y;                          /* 0x182: Joint position at the body (y) */
    s16 body_z;                          /* 0x184: Joint position at the body (z) */
    u8 x186[0x1D8 - 0x186];
    s16 damage_recent;                   /* 0x1D8: damage from recent hits */
    u16 random;                          /* 0x1DA: Random word whose bit 0 picks a turning side */
    u8 light_hits;                       /* 0x1DC: Count of light hits taken in a short time */
    u8 hurt_cooldown;                    /* 0x1DD: frames in which a further light hit counts */
    u8 chase_timer;                      /* 0x1DE: Frames left of the chase run */
    u8 x1DF[0x348 - 0x1DF];
    ACTOR67_STATE state;                 /* 0x348 */
} ACTOR67_WORK;

#endif

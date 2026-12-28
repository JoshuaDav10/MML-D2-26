#ifndef ROCK_NEO_BIG_ACTOR_KINDS_H
#define ROCK_NEO_BIG_ACTOR_KINDS_H

#include "types.h"

/* One record for each kind of big actor, where its own bytes are known. The shared
 * fields are those of obj_work.h; numbered bytes are not understood, or mean
 * more than one thing. The same list is in names/fields/kinds.csv. */

typedef struct BIG_ACTOR00_STATE {
    u16 work_flags;                      /* 0x440: Work flags: 1 action done and 2 takes hits and 4 damage may pile up */
    u16 random;                          /* 0x442: New random number each frame */
    s16 timer;                           /* 0x444: Frame count or countdown of the current action */
    u8 x446[0x448 - 0x446];
    s16 unk_448;                          /* 0x448: set to 0 at the start; nothing found that reads it */
    s16 damage_pile;                     /* 0x44A: Damage on the first limb that falls by 1 a frame */
    u8 x44C[0x4E0 - 0x44C];
    u8 sight_probe;                      /* 0x4E0: state of the sight probe */
    u8 x4E1[0x4F8 - 0x4E1];
    s16 jump_from_x;                     /* 0x4F8: X where a jump starts */
    s16 jump_from_y;                     /* 0x4FA: Y where a jump starts */
    s16 jump_from_z;                     /* 0x4FC: Z where a jump starts */
    s16 jump_from_angle;                 /* 0x4FE: Heading at the start of a jump */
    s16 jump_to_x;                       /* 0x500: X where a jump ends */
    s16 jump_to_y;                       /* 0x502: Y where a jump ends */
    s16 jump_to_z;                       /* 0x504: Z where a jump ends */
    s16 jump_to_angle;                   /* 0x506: Heading at the end of a jump */
    s16 view_width;                      /* 0x508: First value of the view window used to test where the player is */
    s16 view_height;                     /* 0x50A: Second value of the view window */
    s16 view_depth;                      /* 0x50C: Third value of the view window */
    u8 x50E[0x520 - 0x50E];
    s32 player_dist_root;                /* 0x520: Square root of the distance to the player */
    u8 x524[0x526 - 0x524];
    s16 lob_distance_cap;                /* 0x526: cap on the ground distance of a lob in units of 512 */
    u8 shot_mode;                        /* 0x528: Bit value 1 lobbed and bit value 2 faster with wider spread */
    u8 x529;                             /* 0x529 */
    u8 unk_52A;                          /* 0x52A: set to 0 at the start; nothing found that reads it */
    u8 unk_52B;                          /* 0x52B: set to 0 at the start; nothing found that reads it */
    u8 player_box;                       /* 0x52C: Box of the box table that the player is in */
    u8 spot_now;                         /* 0x52D: Which of the first four boxes the actor is in */
    u8 spot_next;                        /* 0x52E: Spot it goes to next */
} BIG_ACTOR00_STATE;

typedef struct BIG_ACTOR00_WORK {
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
    u8 anim_no;                          /* 0xAC */
    u8 prev_anim_no;                     /* 0xAD: Animation number that was set last */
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
    u8 x186[0x440 - 0x186];
    BIG_ACTOR00_STATE state;             /* 0x440 */
} BIG_ACTOR00_WORK;

typedef struct BIG_ACTOR01_R1_STATE {
    u16 work_flags;                      /* 0x440: Behaviour flag bits for actions and hit spheres */
    u16 random;                          /* 0x442: Random number drawn each frame */
    s16 action_timer;                    /* 0x444: Frames left in the current step */
    s16 ring_blast_count;                /* 0x446: blasts made in the current death ring */
    s32 unk_448;                          /* 0x448: set to 0 at the start; nothing found that reads it */
    u8 x44C[0x454 - 0x44C];
    s32 hit_word;                        /* 0x454: Hit reply with damage in the low 24 bits */
    s32 hit_state; /* 0x458: Second word of that hit reply: state bits of the sphere */
    u8 x45C[0x464 - 0x45C];
    u8 sight_probe[0x10];                /* 0x464: Work area of the sight probe */
    u8 *hatch_face;                      /* 0x474: Model face moved with the hatch */
    u8 *hatch_vertex_first;              /* 0x478: First model vertex moved with the hatch */
    u8 *hatch_vertex_second;             /* 0x47C: Second model vertex moved with the hatch */
    s16 attack_delay;                    /* 0x480: Frames before an attack may be picked */
    s16 model_turn;                      /* 0x482: Yaw of the model away from the heading */
    u16 face_heading;                    /* 0x484: Angle the model faces */
    s16 side_life;                       /* 0x486: life pool of the six side spheres */
    u8 x488[0x490 - 0x488];
    s32 hit_word_second;                 /* 0x490: Hit reply of another sphere cleared each frame */
    s32 hit_state_second; /* 0x494: Second word of that hit reply: state bits of the sphere */
    u8 x498[0x4A0 - 0x498];
    s32 hit_word_third;                  /* 0x4A0: Hit reply of another sphere cleared each frame */
    s32 hit_state_third; /* 0x4A4: Second word of that hit reply: state bits of the sphere */
    s16 temp_point[3];                   /* 0x4A8: Short position used while working out points */
    u8 x4AE[0x4B0 - 0x4AE];
    s32 temp_fixed[3];                   /* 0x4B0: Fixed point position used while working out points */
    u8 x4BC[0x4C0 - 0x4BC];
    u8 *held_shot_first;                 /* 0x4C0: Unfired shot held at joint 3 */
    u8 *held_shot_second;                /* 0x4C4: Unfired shot held at joint 8 */
    u8 x4C8[0x4D0 - 0x4C8];
    s32 side_hit_rows[22];               /* 0x4D0: Six side spheres of 4 words: hit word and state bits and 2 unused */
    u8 *side_effects[2];                 /* 0x528: Effects made when the side pool runs out */
    s16 sound_timer;                     /* 0x530: Frames counted for the driving sound */
    u16 notices;                         /* 0x532: Bits for driving sound and messages shown */
    s16 side_life_max;                   /* 0x534: Starting life of the side sphere pool */
    s16 flash_count;                     /* 0x536: Counter that makes the colour flash while dying */
    s16 life_shown;                      /* 0x538: Copy of the life used for the messages */
} BIG_ACTOR01_R1_STATE;

typedef struct BIG_ACTOR01_R1_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;                  /* 0x8 */
    u8 blast_ring;                       /* 0xB: Ring of death blasts being made */
    u8 xC;                               /* 0xC */
    u8 next_action;                      /* 0xD: Action picked to take next */
    u8 xE;                               /* 0xE */
    u8 signals;                          /* 0xF: Bits set by the actor sent out of the hatch */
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
    s16 circle_speed;                    /* 0x64: Speed of going round the circle; halved when the side pool runs out */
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
    s8 anim_event;                       /* 0xA6: cue of the current animation frame */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x180 - 0x160];
    s16 joint0_x;                        /* 0x180: x of model joint 0 */
    s16 joint0_y;                        /* 0x182: y of model joint 0 */
    s16 joint0_z;                        /* 0x184: z of model joint 0 */
    u8 x186[0x1D8 - 0x186];
    s16 joint11[4];                      /* 0x1D8: x y z and colour of model joint 11 */
    u8 x1E0[0x440 - 0x1E0];
    BIG_ACTOR01_R1_STATE state;          /* 0x440 */
} BIG_ACTOR01_R1_WORK;

typedef struct BIG_ACTOR02_STATE {
    u16 own_flags;                       /* 0x4E0: Flags of this actor: action done and takes damage and can stagger and more */
    s16 random_value;                    /* 0x4E2: New random number every frame */
    s16 action_timer;                    /* 0x4E4: Frames left in the current action */
    u16 run_time;                        /* 0x4E6: Frames given to the next run */
    s16 attack_power;                    /* 0x4E8: Attack value of the hit sphere */
    s16 damage_sum;                      /* 0x4EA: Damage added up toward a stagger */
    s16 hit_x;                           /* 0x4EC: Centre of the hit sphere (x) */
    s16 hit_y;                           /* 0x4EE: Centre of the hit sphere (y) */
    s16 hit_z;                           /* 0x4F0: Centre of the hit sphere (z) */
    u8 x4F2[0x4F4 - 0x4F2];
    s32 hit_word;                        /* 0x4F4: Hit taken this frame with damage in the low 24 bits */
    u8 x4F8[0x514 - 0x4F8];
    u8 *first_arm;                       /* 0x514: First attached arm shot */
    u8 *second_arm;                      /* 0x518: Second attached arm shot */
    s16 rest_timer;                      /* 0x51C: Rest time before action 12 may be chosen again */
    s16 route_leg;                       /* 0x51E: Leg of the route now being walked */
    u8 *route;                           /* 0x520: Pointer to the route legs */
} BIG_ACTOR02_STATE;

typedef struct BIG_ACTOR02_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC;                               /* 0xC */
    u8 next_act;                         /* 0xD: Action to take once the current one is done */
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
    s16 turn_rate;                       /* 0x66: Turn per frame toward the target */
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
    u8 anim_time;                        /* 0xA5 */
    s8 anim_event;                       /* 0xA6: Event code from the animation such as a footfall */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no;                          /* 0xAC */
    u8 playing_anim;                     /* 0xAD: Animation number now playing */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x107 - 0xB4];
    s8 part3_hidden;                     /* 0x107: Model part 3 shown byte: 0 shows it and -1 hides it */
    u8 x108[0x158 - 0x108];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x180 - 0x160];
    s16 joint0_x;                        /* 0x180: World position of joint 0 (x) */
    s16 joint0_y;                        /* 0x182: World position of joint 0 (y) */
    s16 joint0_z;                        /* 0x184: World position of joint 0 (z) */
    u8 x186[0x4E0 - 0x186];
    BIG_ACTOR02_STATE state;             /* 0x4E0 */
} BIG_ACTOR02_WORK;

typedef struct BIG_ACTOR03_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 stream_mask;                      /* 0xC: Bits that switch on thirds of the spark streams */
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
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
} BIG_ACTOR03_WORK;

typedef struct BIG_ACTOR04_STATE {
    u16 own_flags;                       /* 0x4E0: Flags of this actor: action done and takes hits and can stagger and more */
    u16 random_value;                    /* 0x4E2: New random number every frame */
    s16 action_timer;                    /* 0x4E4: Frames left in the current action */
    s16 burst_time;                      /* 0x4E6: Length of each turning burst while waiting */
    s16 attack_power;                    /* 0x4E8: Attack value of the hit sphere */
    u8 x4EA[0x4EC - 0x4EA];
    s16 hit_x;                           /* 0x4EC: Centre of the hit sphere (x) */
    s16 hit_y;                           /* 0x4EE: Centre of the hit sphere (y) */
    s16 hit_z;                           /* 0x4F0: Centre of the hit sphere (z) */
    u8 x4F2[0x4F4 - 0x4F2];
    s32 hit_word;                        /* 0x4F4: Hit taken this frame with damage in the low 24 bits */
    u8 x4F8[0x514 - 0x4F8];
    s16 shot_timer;                      /* 0x514: Frames until the next shot */
    s16 drop_timer;                      /* 0x516: Frames until the next drop attack */
    u16 spin_angle;                      /* 0x518: Angle handed to the model build */
    s16 spin_rate;                       /* 0x51A: Added to the spin angle while waiting */
    u16 story_flag;                      /* 0x51C: Story flag that enables the actor */
    s16 target_y;                        /* 0x51E: Floor or ceiling height where a jump or drop ends */
} BIG_ACTOR04_STATE;

typedef struct BIG_ACTOR04_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;                  /* 0x8 */
    u8 burst_count;                      /* 0xB: Shots or turns counted in the current burst */
    u8 xC;                               /* 0xC */
    s8 param_row;                        /* 0xD: Row of the parameter table for this actor */
    u8 xE, xF;                           /* 0xE */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u16 placed_story_flag;               /* 0x1A: Story flag number given by the placement */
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
    s16 turn_rate;                       /* 0x66: Turn per frame */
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
    s8 anim_event;                       /* 0xA6: Event code from the animation used for sounds */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no;                          /* 0xAC */
    u8 playing_anim;                     /* 0xAD: Animation number now playing */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x180 - 0x160];
    s16 joint0_x;                        /* 0x180: World position of joint 0 (x) */
    s16 joint0_y;                        /* 0x182: World position of joint 0 (y) */
    s16 joint0_z;                        /* 0x184: World position of joint 0 (z) */
    u8 x186[0x4E0 - 0x186];
    BIG_ACTOR04_STATE state;             /* 0x4E0 */
} BIG_ACTOR04_WORK;

typedef struct BIG_ACTOR05_R1_WORK {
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
    u8 xB4[0x108 - 0xB4];
    s8 part4_mesh;                       /* 0x108: mesh number of model part 4 */
    u8 x109[0x114 - 0x109];
    s8 part7_mesh;                       /* 0x114: mesh number of model part 7 */
    u8 x115[0x158 - 0x115];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
} BIG_ACTOR05_R1_WORK;

typedef struct BIG_ACTOR05_R5_WORK {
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
    u8 anim_no;                          /* 0xAC */
    u8 prev_anim_no;                     /* 0xAD: Animation number of the last frame */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
} BIG_ACTOR05_R5_WORK;

typedef struct BIG_ACTOR05_R6_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC;                               /* 0xC */
    s8 anim_hold;                        /* 0xD: Non-zero stops the animation step */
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
    u8 xB4[0x10B - 0xB4];
    s8 part4_hidden;                     /* 0x10B: Model part 4 shown byte: 0 shows and -1 hides */
    u8 x10C[0x117 - 0x10C];
    s8 part7_hidden;                     /* 0x117: Model part 7 shown byte: 0 shows and -1 hides */
    u8 x118[0x143 - 0x118];
    s8 part_pulse_18;                    /* 0x143: -1 stops the colour pulse of part 18 */
    u8 x144[0x147 - 0x144];
    s8 part_pulse_19;                    /* 0x147: -1 stops the colour pulse of part 19 */
    u8 x148[0x14B - 0x148];
    s8 part_pulse_20;                    /* 0x14B: -1 stops the colour pulse of part 20 */
    u8 x14C[0x14F - 0x14C];
    s8 part_pulse_21;                    /* 0x14F: -1 stops the colour pulse of part 21 */
    u8 x150[0x158 - 0x150];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x22E - 0x160];
    u16 part21_color;                    /* 0x22E: Colour word of model part 21 */
} BIG_ACTOR05_R6_WORK;

typedef struct BIG_ACTOR05_R7_WORK {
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
    u8 xB4[0x108 - 0xB4];
    u8 part4_mesh;                       /* 0x108: Mesh number of model part 4 */
    u8 x109[0x114 - 0x109];
    u8 part7_mesh;                       /* 0x114: Mesh number of model part 7 */
    u8 x115[0x158 - 0x115];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
} BIG_ACTOR05_R7_WORK;

typedef struct BIG_ACTOR06_WORK {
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
    u8 x160[0x216 - 0x160];
    s16 part18_color;                    /* 0x216: Colour word of model part 18 */
    u8 x218[0x21E - 0x218];
    s16 part19_color;                    /* 0x21E: Colour word of model part 19 */
} BIG_ACTOR06_WORK;

typedef struct BIG_ACTOR06_R1_WORK {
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
    u8 x160[0x4E0 - 0x160];
    u16 talk_flags;                      /* 0x4E0: Bit 2 may be examined and bit 4 talking */
    u8 return_anim_no;                   /* 0x4E2: Animation restored after the talk */
    u8 talk_step;                        /* 0x4E3: Step of the talk */
    s16 return_heading;                  /* 0x4E4: Heading turned back to after the talk */
    s16 turn_speed;                      /* 0x4E6: Largest turn each frame */
    s16 wait_timer;                      /* 0x4E8: Frames of the random wait */
    s16 start_heading;                   /* 0x4EA: Heading at set up */
} BIG_ACTOR06_R1_WORK;

typedef struct BIG_ACTOR06_R2_WORK {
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
} BIG_ACTOR06_R2_WORK;

typedef struct BIG_ACTOR06_R3_STATE {
    u8 x4E0[0x4E4 - 0x4E0];
    s8 face_a_index;                     /* 0x4E4: Place in the first face list */
    s8 face_a_wait;                      /* 0x4E5: Frames left on the first face picture */
    s8 face_b_index;                     /* 0x4E6: Place in the second face list */
    s8 face_b_wait;                      /* 0x4E7: Frames left on the second face picture */
    u8 *face_a_list;                     /* 0x4E8: Timed picture list of the first face track */
    u8 *face_b_list;                     /* 0x4EC: Timed picture list of the second face track */
} BIG_ACTOR06_R3_STATE;

typedef struct BIG_ACTOR06_R3_WORK {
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
    u8 x160[0x4E0 - 0x160];
    BIG_ACTOR06_R3_STATE state;          /* 0x4E0 */
} BIG_ACTOR06_R3_WORK;

typedef struct BIG_ACTOR06_R49_WORK {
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
} BIG_ACTOR06_R49_WORK;

typedef struct BIG_ACTOR06_R50_WORK {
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
} BIG_ACTOR06_R50_WORK;

typedef struct BIG_ACTOR06_R6_WORK {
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
    u8 anim_no;                          /* 0xAC */
    u8 prev_anim_no;                     /* 0xAD: Animation number of the last frame */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
} BIG_ACTOR06_R6_WORK;

typedef struct BIG_ACTOR09_R11_WORK {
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
} BIG_ACTOR09_R11_WORK;

typedef struct BIG_ACTOR09_R12_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC;                               /* 0xC */
    u8 pose_hold;                        /* 0xD: Nonzero holds the current pose instead of stepping the animation */
    u8 move_flag;                        /* 0xE: Nonzero moves the scene actor along -z */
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
    u8 xB4[0x108 - 0xB4];
    u8 part4_mesh;                       /* 0x108: Mesh number of model part 4 */
    u8 x109[0x114 - 0x109];
    u8 part7_mesh;                       /* 0x114: Mesh number of model part 7 */
    u8 x115[0x158 - 0x115];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
} BIG_ACTOR09_R12_WORK;

typedef struct BIG_ACTOR09_R3_WORK {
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
    u8 x160[0x4E4 - 0x160];
    s8 face_a_index;                     /* 0x4E4: Place in the first face list */
    s8 face_a_wait;                      /* 0x4E5: Frames left on the first face picture */
    s8 face_b_index;                     /* 0x4E6: Place in the second face list */
    s8 face_b_wait;                      /* 0x4E7: Frames left on the second face picture */
    u8 *face_a_list;                     /* 0x4E8: Timed picture list of the first face track */
    u8 *face_b_list;                     /* 0x4EC: Timed picture list of the second face track */
} BIG_ACTOR09_R3_WORK;

typedef struct BIG_ACTOR09_R5_WORK {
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
    s16 body_point_x;                    /* 0x180: X of the point the camera looks at */
    s16 body_point_y;                    /* 0x182: Y of the point the camera looks at */
    s16 body_point_z;                    /* 0x184: Z of the point the camera looks at */
    u8 x186[0x520 - 0x186];
    u8 *partner_actor;                   /* 0x520: Live actor of kind 0x2A */
    s32 shadow_wanted;                   /* 0x524: Non zero draws the shadow */
} BIG_ACTOR09_R5_WORK;

typedef struct BIG_ACTOR09_R6_WORK {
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
    u8 x160[0x500 - 0x160];
    u16 face_flags;                      /* 0x500: Bits for the face animation and talking */
    u16 face_flags_before;               /* 0x502: Face flags of the last frame */
    s32 face_timer_word;                 /* 0x504: Cleared at set up and holds the face timer */
    s32 talk_count_word;                 /* 0x508: Cleared at set up and holds the talk count */
    s32 part15_picture_pair;             /* 0x50C: Present and last picture of model part 15 */
    s32 part17_picture_pair;             /* 0x510: Present and last picture of model part 17 */
} BIG_ACTOR09_R6_WORK;

typedef struct BIG_ACTOR09_R7_STATE {
    u8 x4E0[0x4F4 - 0x4E0];
    u8 walk_loops;                       /* 0x4F4: Times the walk animation has ended */
    u8 hold_count;                       /* 0x4F5: Frames the animation frame has been held */
    u8 face_frame_count;                 /* 0x4F6: Frames counted for face switching */
} BIG_ACTOR09_R7_STATE;

typedef struct BIG_ACTOR09_R7_WORK {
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
    u8 anim_time;                        /* 0xA5 */
    s8 anim_marks;                       /* 0xA6: Marks of the present animation frame */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x4E0 - 0x160];
    BIG_ACTOR09_R7_STATE state;          /* 0x4E0 */
} BIG_ACTOR09_R7_WORK;

typedef struct BIG_ACTOR0B_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 walk_frames;                      /* 0xC: Frames walked */
    u8 anim_hold;                        /* 0xD: Animation is not stepped while not zero */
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
    u8 anim_frame;                       /* 0xA4: Frame of the running animation */
    u8 anim_time, anim_marks;            /* 0xA5 */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no;                          /* 0xAC */
    u8 prev_anim;                        /* 0xAD: Animation of the last frame */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x10C - 0xB4];
    u8 part5_mesh;                       /* 0x10C: Mesh number of model part 5 */
    u8 x10D[0x118 - 0x10D];
    u8 part8_mesh;                       /* 0x118: Mesh number of model part 8 */
    u8 x119[0x158 - 0x119];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
} BIG_ACTOR0B_WORK;

typedef struct BIG_ACTOR0B_R1_WORK {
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
} BIG_ACTOR0B_R1_WORK;

typedef struct BIG_ACTOR0B_R11_WORK {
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
} BIG_ACTOR0B_R11_WORK;

typedef struct BIG_ACTOR0B_R3_STATE {
    u8 x4E0[0x4E4 - 0x4E0];
    s8 face_a_index;                     /* 0x4E4: Place in the first face frame list */
    s8 face_a_wait;                      /* 0x4E5: Frames left on the first face picture */
    s8 face_b_index;                     /* 0x4E6: Place in the second face frame list */
    s8 face_b_wait;                      /* 0x4E7: Frames left on the second face picture */
    u8 *face_a_list;                     /* 0x4E8: First face list of picture and wait pairs */
    u8 *face_b_list;                     /* 0x4EC: Second face list of picture and wait pairs */
} BIG_ACTOR0B_R3_STATE;

typedef struct BIG_ACTOR0B_R3_WORK {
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
    u8 x160[0x4E0 - 0x160];
    BIG_ACTOR0B_R3_STATE state;          /* 0x4E0 */
} BIG_ACTOR0B_R3_WORK;

typedef struct BIG_ACTOR0C_STATE {
    u16 own_flags;                       /* 0x380: Flags of the fight: action done and zones and hits and attack modes */
    u16 random_value;                    /* 0x382: Random number used to pick the gun sweep */
    u8 x384[0x38C - 0x384];
    s16 volley_delay;                    /* 0x38C: Frames before the next volley */
    u8 gun_index;                        /* 0x38E: Which of the two guns is being run */
    u8 x38F[0x3C8 - 0x38F];
    s16 scratch_x;                       /* 0x3C8: Work vector for a point or a rotation (x) */
    s16 scratch_y;                       /* 0x3CA: Work vector for a point or a rotation (y) */
    s16 scratch_z;                       /* 0x3CC: Work vector for a point or a rotation (z) */
    u8 x3CE[0x3D0 - 0x3CE];
    s32 scratch_fixed[3];                /* 0x3D0: Work vector for a fixed point position or a scale */
    s32 scratch_fixed_w;                 /* 0x3DC: Fourth word of the scratch vector */
    u8 *charge_shot;                     /* 0x3E0: Homing shot held while it charges */
    u8 x3E4[0x424 - 0x3E4];
    u8 guns[16];                         /* 0x424: State records of the two guns at 8 bytes each */
    u8 volley_state;                     /* 0x434: State of the volley attack */
    u8 volley_step;                      /* 0x435: Step of the volley attack */
    u8 x436[0x437 - 0x436];
    u8 volley_shots;                     /* 0x437: Shots left in the volley */
    s16 volley_timer;                    /* 0x438: Frames until the next volley shot */
    s16 volley_interval;                 /* 0x43A: Frames between volley shots */
    u8 homing_state;                     /* 0x43C: State of the homing shot attack */
    u8 homing_step;                      /* 0x43D: Step of the homing shot attack */
    u8 unk_43E;                          /* 0x43E: set to 0 at the start; nothing found that reads it */
    u8 x43F;                             /* 0x43F */
    s16 unk_440;                          /* 0x440: set to 0 at the start; nothing found that reads it */
    s16 homing_timer;                    /* 0x442: Frames to wait after a homing shot */
    u8 x444[0x450 - 0x444];
    u8 *rear_part;                       /* 0x450: Object shown as the rear part */
    u8 x454[0x45A - 0x454];
    s16 bob_y;                           /* 0x45A: Height it bobs about; -1 where none is set */
    s16 trail_timer;                     /* 0x45C: Counts 0 to 15 and leaves a trail effect at 0 */
    s16 unk_45E;                          /* 0x45E: set to 0 at the start; nothing found that reads it */
    u8 *volley_row;                      /* 0x460: Table row with the volley shot count and interval */
} BIG_ACTOR0C_STATE;

typedef struct BIG_ACTOR0C_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC;                               /* 0xC */
    u8 broken_count;                     /* 0xD: Number of parts broken */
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
    u8 xB4[0x107 - 0xB4];
    s8 part3_hidden;                     /* 0x107: Model part 3 shown byte: 0 shows it and -1 hides it */
    u8 x108[0x10B - 0x108];
    s8 part4_hidden;                     /* 0x10B: Model part 4 shown byte: 0 shows it and -1 hides it */
    u8 x10C[0x10F - 0x10C];
    s8 part5_hidden;                     /* 0x10F: Model part 5 shown byte: 0 shows it and -1 hides it */
    u8 x110[0x113 - 0x110];
    s8 part6_hidden;                     /* 0x113: Model part 6 shown byte: 0 shows it and -1 hides it */
    u8 x114[0x117 - 0x114];
    s8 part7_hidden;                     /* 0x117: Model part 7 shown byte: 0 shows it and -1 hides it */
    u8 x118[0x11B - 0x118];
    s8 part8_hidden;                     /* 0x11B: Model part 8 shown byte: 0 shows it and -1 hides it */
    u8 x11C[0x158 - 0x11C];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x190 - 0x160];
    s16 joint2_x;                        /* 0x190: World position of joint 2 (x) */
    s16 joint2_y;                        /* 0x192: World position of joint 2 (y) */
    s16 joint2_z;                        /* 0x194: World position of joint 2 (z) */
    u8 x196[0x1A0 - 0x196];
    s16 joint4_x;                        /* 0x1A0: World position of joint 4 (x) */
    s16 joint4_y;                        /* 0x1A2: World position of joint 4 (y) */
    s16 joint4_z;                        /* 0x1A4: World position of joint 4 (z) */
    u8 x1A6[0x1B0 - 0x1A6];
    s16 joint6_x;                        /* 0x1B0: World position of joint 6 (x) */
    s16 joint6_y;                        /* 0x1B2: World position of joint 6 (y) */
    s16 joint6_z;                        /* 0x1B4: World position of joint 6 (z) */
    u8 x1B6[0x1B8 - 0x1B6];
    s16 joint7_x;                        /* 0x1B8: World position of joint 7 (x) */
    s16 joint7_y;                        /* 0x1BA: World position of joint 7 (y) */
    s16 joint7_z;                        /* 0x1BC: World position of joint 7 (z) */
    u8 x1BE[0x1C0 - 0x1BE];
    s16 joint8_x;                        /* 0x1C0: World position of joint 8 (x) */
    s16 joint8_y;                        /* 0x1C2: World position of joint 8 (y) */
    s16 joint8_z;                        /* 0x1C4: World position of joint 8 (z) */
    u8 x1C6[0x380 - 0x1C6];
    BIG_ACTOR0C_STATE state;             /* 0x380 */
} BIG_ACTOR0C_WORK;

typedef struct BIG_ACTOR0C_R1_STATE {
    u16 state_flags;                     /* 0x380: Bits for action done and standing zones and enabled attacks */
    u8 x382[0x38F - 0x382];
    u8 attack_side;                      /* 0x38F: Which side attacks next when both stand */
    u8 x390[0x398 - 0x390];
    s32 zone_hit_word_1;                 /* 0x398: Hit word of one hit zone */
    u8 x39C[0x3AC - 0x39C];
    s32 zone_hit_word_2;                 /* 0x3AC: Hit word of one hit zone */
    u8 x3B0[0x3E4 - 0x3B0];
    u32 frame_count;                     /* 0x3E4: Frames counted during the chase */
    u8 x3E8[0x3F0 - 0x3E8];
    s32 zone_hit_word_3;                 /* 0x3F0: Hit word of one hit zone */
    u8 x3F4[0x404 - 0x3F4];
    s32 zone_hit_word_4;                 /* 0x404: Hit word of one hit zone */
    u8 x408[0x418 - 0x408];
    s32 zone_hit_word_5;                 /* 0x418: Hit word of one hit zone */
    u8 x41C[0x464 - 0x41C];
    s32 attack_hit_word;                 /* 0x464: Hit word of the attack sphere */
} BIG_ACTOR0C_R1_STATE;

typedef struct BIG_ACTOR0C_R1_WORK {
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
    u8 anim_frame, anim_time;            /* 0xA4 */
    u8 anim_marks;                       /* 0xA6: Mark bits of the present animation frame */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x380 - 0x160];
    BIG_ACTOR0C_R1_STATE state;          /* 0x380 */
} BIG_ACTOR0C_R1_WORK;

typedef struct BIG_ACTOR0D_STATE {
    s16 step_frames;                     /* 0x440: Frames counted in the current step */
    s16 hover_y;                         /* 0x442: Height it hovers about */
} BIG_ACTOR0D_STATE;

typedef struct BIG_ACTOR0D_WORK {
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
    u8 x160[0x440 - 0x160];
    BIG_ACTOR0D_STATE state;             /* 0x440 */
} BIG_ACTOR0D_WORK;

typedef struct BIG_ACTOR0D_R1_STATE {
    u16 work_flags;                      /* 0x440: Bit 1 action done, 4 takes hits, 8 sums damage, 0x20 animation runs, 0x400 heads for the target point */
    u8 x442[0x444 - 0x442];
    s16 step_timer;                      /* 0x444: Countdown of the running action step */
    u8 x446[0x448 - 0x446];
    s16 unk_448;                          /* 0x448: set to 0 at the start; nothing found that reads it */
    s16 damage_sum;                      /* 0x44A: Summed damage toward a heavy hit */
    s16 attack_delay;                    /* 0x44C: Frames before the next attack pick */
    u16 target_timer;                    /* 0x44E: Frames left of heading to the target point */
    u8 x450[0x458 - 0x450];
    s32 hit_word;                        /* 0x458: Pending hit with damage in the low 24 bits */
    s32 hit_state; /* 0x45C: Second word of that hit reply: state bits of the sphere */
    u8 x460[0x468 - 0x460];
    u8 sight_probe;                      /* 0x468: Start of the sight probe record */
    u8 x469[0x478 - 0x469];
    s16 scratch_x;                       /* 0x478: Work vector for a point or a rotation (x) */
    s16 scratch_y;                       /* 0x47A: Work vector for a point or a rotation (y) */
    s16 scratch_z;                       /* 0x47C: Work vector for a point or a rotation (z) */
    u8 x47E[0x480 - 0x47E];
    s32 scratch_fixed[3];                /* 0x480: Work vector for a fixed position or a scale */
    s32 scratch_fixed_w;                 /* 0x48C: Fourth word of the scratch vector */
    u8 x490[0x4A0 - 0x490];
    s32 part_a_hit_word;                 /* 0x4A0: Reply of the first part hit sphere */
    s32 part_a_hit_state; /* 0x4A4: Second word of that hit reply: state bits of the sphere */
    u8 x4A8[0x4B0 - 0x4A8];
    s32 part_b_hit_word;                 /* 0x4B0: Reply of the second part hit sphere */
    s32 part_b_hit_state; /* 0x4B4: Second word of that hit reply: state bits of the sphere */
    s32 map_contact;                     /* 0x4B8: Result of the map collision each frame */
    s32 block_ahead;                     /* 0x4BC: Map hit code of the block ahead */
    s16 unk_4C0;                          /* 0x4C0: set to 0 at the start; nothing found that reads it */
    u16 block_check_timer;               /* 0x4C2: Frames before the block ahead is tested again */
    u8 *launched_actor;                  /* 0x4C4: Actor of kind 0x2E made by the launch action */
    s16 launch_count;                    /* 0x4C8: Launches since the last shooting */
    u8 x4CA[0x4CC - 0x4CA];
    s32 target_cell;                     /* 0x4CC: Map cell at the target point */
} BIG_ACTOR0D_R1_STATE;

typedef struct BIG_ACTOR0D_R1_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC;                               /* 0xC */
    u8 next_action;                      /* 0xD: Action taken when the current one reports done */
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
    u8 anim_frame, anim_time;            /* 0xA4 */
    s8 anim_marks;                       /* 0xA6: Marks of the present animation frame */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x188 - 0x160];
    s16 launch_pos[3];                   /* 0x188: Model part position where the launched actor appears */
    u8 x18E[0x1A8 - 0x18E];
    s16 part_a_pos[3];                   /* 0x1A8: Model part position for the first hit sphere and blast */
    u8 x1AE[0x1D0 - 0x1AE];
    s16 part_b_pos[3];                   /* 0x1D0: Model part position for the second hit sphere and blast */
    u8 x1D6[0x440 - 0x1D6];
    BIG_ACTOR0D_R1_STATE state;          /* 0x440 */
} BIG_ACTOR0D_R1_WORK;

typedef struct BIG_ACTOR0F_STATE {
    s16 circle_heading;                  /* 0x4E0: Angle on the circle round the origin */
    s16 action_timer;                    /* 0x4E2: Frames left in the step or before an attack may start */
    s16 shot_timer;                      /* 0x4E4: Frames before the next shot or blast */
    s16 shot_count;                      /* 0x4E6: Shots in the burst or the barrel number while spraying */
    s16 center_x;                        /* 0x4E8: Centre of the flight circle (x) */
    s16 center_y;                        /* 0x4EA: Centre of the flight circle (y) */
    s16 center_z;                        /* 0x4EC: Centre of the flight circle (z) */
    u8 x4EE[0x4F0 - 0x4EE];
    s16 return_x;                        /* 0x4F0: Place to come back to after an attack (x) */
    s16 return_y;                        /* 0x4F2: Place to come back to after an attack (y) */
    s16 return_z;                        /* 0x4F4: Place to come back to after an attack (z) */
    u8 x4F6[0x4F8 - 0x4F6];
    s16 return_heading;                  /* 0x4F8: Heading to restore after an attack */
    s16 turn_center_x;                   /* 0x4FA: Centre of the half turns in the pass (x) */
    s16 turn_center_y;                   /* 0x4FC: Centre of the half turns in the pass (y) */
    s16 turn_center_z;                   /* 0x4FE: Centre of the half turns in the pass (z) */
    u8 x500[0x502 - 0x500];
    s16 turn_angle;                      /* 0x502: Angle round the turn centre */
    s32 emitters[4];                     /* 0x504: Effect emitter handles used while dying */
} BIG_ACTOR0F_STATE;

typedef struct BIG_ACTOR0F_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    s8 death_done;                       /* 0xC: Set to 1 once the death is over */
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
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x1A8 - 0x160];
    s16 joint5_x;                        /* 0x1A8: World position of joint 5 (x) */
    s16 joint5_y;                        /* 0x1AA: World position of joint 5 (y) */
    s16 joint5_z;                        /* 0x1AC: World position of joint 5 (z) */
    u8 x1AE[0x1D0 - 0x1AE];
    s16 joint10_x;                       /* 0x1D0: World position of joint 10 (x) */
    s16 joint10_y;                       /* 0x1D2: World position of joint 10 (y) */
    s16 joint10_z;                       /* 0x1D4: World position of joint 10 (z) */
    u8 x1D6[0x4E0 - 0x1D6];
    BIG_ACTOR0F_STATE state;             /* 0x4E0 */
} BIG_ACTOR0F_WORK;

typedef struct BIG_ACTOR0F_R1_WORK {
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
} BIG_ACTOR0F_R1_WORK;

typedef struct BIG_ACTOR11_STATE {
    u8 x4E0[0x4F0 - 0x4E0];
    s32 player_seen;                     /* 0x4F0: Non-zero while the sight probe sees the player */
    s32 map_flags;                       /* 0x4F4: Result of the map test: 1 wall and 4 stepped back */
    s16 hit_center_x;                    /* 0x4F8: X of the centre of the body hit sphere */
    s16 hit_center_y;                    /* 0x4FA: Y of the centre of the body hit sphere */
    s16 hit_center_z;                    /* 0x4FC: Z of the centre of the body hit sphere */
    u8 x4FE[0x500 - 0x4FE];
    s32 hit_word;                        /* 0x500: Hit word of the hit sphere with damage in the low 24 bits */
    s32 hit_state; /* 0x504: Second word of that hit reply: state bits of the sphere */
    s16 hit_source[3];                   /* 0x508: Where the last hit came from */
    u8 x50E[0x510 - 0x50E];
    s32 attack;                          /* 0x510: Attack word of the charge put into the hit sphere */
    u16 walk_timer;                      /* 0x514: Frames before the player is checked again while chasing */
    u16 attack_wait;                     /* 0x516: Frames before the next attack */
    u16 seen_timer;                      /* 0x518: Frames it has been on screen up to 30 */
    s16 turn_rate;                       /* 0x51A: Added to the heading each frame of the turn after a charge */
} BIG_ACTOR11_STATE;

typedef struct BIG_ACTOR11_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    s8 needs_sight;                      /* 0xC: When 0 the player always counts as seen */
    s8 is_active;                        /* 0xD: While set it takes damage and has a hit sphere and can wake */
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
    u8 was_airborne;                     /* 0x75: Airborne byte of the last frame */
    u8 x76[0x78 - 0x76];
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
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x188 - 0x160];
    s16 joint1_pos[3];                   /* 0x188: Position of model joint 1 where its shot starts */
    u8 x18E[0x4E0 - 0x18E];
    BIG_ACTOR11_STATE state;             /* 0x4E0 */
} BIG_ACTOR11_WORK;

typedef struct BIG_ACTOR12_WORK {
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
    u8 x160[0x3CC - 0x160];
    u8 *spark_stream;                    /* 0x3CC: Big actor 3 object drawing spark streams */
    u8 *spark_emitter;                   /* 0x3D0: Actor 0x12 object drawing spark streams */
    u16 work_flags;                      /* 0x3D4: Flags of the fight */
    u16 random_value;                    /* 0x3D6: New random number each frame */
    s16 step_timer;                      /* 0x3D8: Frames counted in the action step */
    u8 x3DA[0x3DC - 0x3DA];
    s16 placed_y;                        /* 0x3DC: Height it is put at */
    u8 shot_attack;                      /* 0x3DE: Attack value copied to each shot */
    u8 x3DF[0x3E0 - 0x3DF];
    s16 spark_points[64];                /* 0x3E0: Sixteen points of the spark streams */
    u16 part_life[12];                   /* 0x460: Life of each part */
    u16 part_life_shown[12];             /* 0x478: Second life value of each part */
    u8 part_hit_records[96];             /* 0x490: Hit records of the parts */
    u8 part_colors[12];                  /* 0x4F0: One byte per part set to 0xFF */
    u8 act7_count;                       /* 0x4FC: Times action 7 has run */
    u8 act8_count;                       /* 0x4FD: Times action 8 has run */
    u8 act9_count;                       /* 0x4FE: Times action 9 has run */
    u8 x4FF[0x500 - 0x4FF];
    u8 message_wanted;                   /* 0x500: Bits of the message lines asked for */
    u8 x501[0x502 - 0x501];
    s16 frame_count;                     /* 0x502: Frames counted since the fight began */
    u8 x504[0x508 - 0x504];
    u8 sight_probe;                      /* 0x508: Start of the sight probe record */
} BIG_ACTOR12_WORK;

typedef struct BIG_ACTOR12_R3_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    s8 move_style;                       /* 0xC: Picks how action 1 moves */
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
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
} BIG_ACTOR12_R3_WORK;

typedef struct BIG_ACTOR13_WORK {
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
    s16 joint_pos[14][4];                /* 0x180: x y z and colour of each of its 14 model joints */
    u8 x1F0[0x4E0 - 0x1F0];
    u8 *face_script_a;                   /* 0x4E0: Script of the first face track */
    u8 *face_script_b;                   /* 0x4E4: Script of the second face track */
    s8 face_index_a;                     /* 0x4E8: Position in the first face script */
    s8 face_wait_a;                      /* 0x4E9: Frames left on the first face picture */
    s8 face_index_b;                     /* 0x4EA: Position in the second face script */
    s8 face_wait_b;                      /* 0x4EB: Frames left on the second face picture */
} BIG_ACTOR13_WORK;

typedef struct BIG_ACTOR13_R1_WORK {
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
} BIG_ACTOR13_R1_WORK;

typedef struct BIG_ACTOR13_R2_STATE {
    u16 action_flags;                    /* 0x440: Bits for action done and hit sphere and damage and beams and sounds played */
    u16 random_value;                    /* 0x442: Random number drawn this frame */
    s16 bob_timer;                       /* 0x444: Frame count of the bobbing and of timed moves */
    u8 x446[0x448 - 0x446];
    u16 attack_word;                     /* 0x448: Attack value of the hit sphere */
    u8 x44A[0x458 - 0x44A];
    s32 hit_word;                        /* 0x458: Hit received by the boss sphere this frame */
    u8 x45C[0x490 - 0x45C];
    s16 hover_height;                    /* 0x490: Height over the floor that the boss moves toward */
    u8 hit_kind;                         /* 0x492: Index of the attack flag word */
    u8 box_no;                           /* 0x493: Index of the body box table */
    u8 x494[0x498 - 0x494];
    u8 *piece_joint5;                    /* 0x498: Piece shot on joint 5 */
    u8 *piece_joint10;                   /* 0x49C: Piece shot on joint 10 */
    u8 *piece_joint6;                    /* 0x4A0: Piece shot on joint 6 */
    u8 *piece_joint11;                   /* 0x4A4: Piece shot on joint 11 */
    u8 *beam_first;                      /* 0x4A8: First beam shot */
    u8 *beam_second;                     /* 0x4AC: Second beam shot */
    s16 unk_4B0;                         /* 0x4B0: set to 1 when action 5 is picked; nothing found that reads it */
    u8 x4B2[0x4B8 - 0x4B2];
    s16 voice_timer;                     /* 0x4B8: Wait set when a sound line is asked for */
    s16 voice_line;                      /* 0x4BA: Which sound line was last asked for */
    u8 last_pick;                        /* 0x4BC: Action picked last */
    u8 repeat_count;                     /* 0x4BD: Times the last pick was repeated */
} BIG_ACTOR13_R2_STATE;

typedef struct BIG_ACTOR13_R2_WORK {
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
    u8 x160[0x1A8 - 0x160];
    s16 joint5_point[3];                 /* 0x1A8: Position of joint 5 that the boss turns from */
    u8 x1AE[0x1D0 - 0x1AE];
    s16 joint10_point[3];                /* 0x1D0: Position of joint 10 that the boss turns from */
    u8 x1D6[0x440 - 0x1D6];
    BIG_ACTOR13_R2_STATE state;          /* 0x440 */
} BIG_ACTOR13_R2_WORK;

typedef struct BIG_ACTOR14_STATE {
    u8 x3E0[0x3F8 - 0x3E0];
    s32 hit_word_body;                   /* 0x3F8: Hits on the sphere at joint 0 */
    u8 x3FC[0x400 - 0x3FC];
    s32 hit_word;                        /* 0x400: Hits on the middle sphere of joint 12 which take life */
    u8 x404[0x408 - 0x404];
    s32 hit_word_side_a;                 /* 0x408: Hits on the first side sphere of joint 12 */
    u8 x40C[0x410 - 0x40C];
    s32 hit_word_side_b;                 /* 0x410: Hits on the second side sphere of joint 12 */
    u8 x414[0x426 - 0x414];
    s16 curve_step;                      /* 0x426: Heading and orbit step per frame on a curve */
    s16 orbit_angle;                     /* 0x428: Angle about the centre of the curve */
    u8 x42A[0x42C - 0x42A];
    s16 death_timer;                     /* 0x42C: Frames left of the death blasts */
    s16 summon_count;                    /* 0x42E: Counts frames with few helpers and the summon runs at 0x3C */
    s16 wait_timer;                      /* 0x430: Frames waited in a summon or rush step */
    s16 random;                          /* 0x432: New random number each frame */
    u8 x434[0x438 - 0x434];
    u8 route_point;                      /* 0x438: Index into the route point table */
    u8 carrier_id;                       /* 0x439: Object id of the actor that carries the segments */
    u8 segment_id;                       /* 0x43A: Segment chosen to open or 0xFF for none */
    u8 routine;                          /* 0x43B: Normal or rush or death */
    u8 helper_limit;                     /* 0x43C: Summons while fewer helpers than this are live */
} BIG_ACTOR14_STATE;

typedef struct BIG_ACTOR14_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;                  /* 0x8 */
    u8 rush_step;                        /* 0xB: Step of the rush routine */
    u8 state_flags;                      /* 0xC: Bits for standing still and hits take no life and rushing */
    s8 front_segment_id;                 /* 0xD: Object id of the front rear segment or -1 */
    s8 last_segment_id;                  /* 0xE: Object id of the last rear segment or -1 */
    s8 flash_timer;                      /* 0xF: Frames left of the hit flash */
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
    u8 anim_frame, anim_time;            /* 0xA4 */
    u8 anim_mark;                        /* 0xA6: Event mark of the running animation */
    s8 anim_end;                         /* 0xA7 */
    u8 xA8[0xAC - 0xA8];
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x180 - 0x160];
    u16 joint0_x;                        /* 0x180: X of the first model joint */
    u16 joint0_y;                        /* 0x182: Y of the first model joint */
    u16 joint0_z;                        /* 0x184: Z of the first model joint */
    u8 x186[0x3E0 - 0x186];
    BIG_ACTOR14_STATE state;             /* 0x3E0 */
} BIG_ACTOR14_WORK;

typedef struct BIG_ACTOR15_WORK {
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
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
} BIG_ACTOR15_WORK;

typedef struct BIG_ACTOR16_STATE {
    s16 target_x;                        /* 0x440: Saved player position on x */
    s16 target_y;                        /* 0x442: Saved player position on y */
    s16 target_z;                        /* 0x444: Saved player position on z */
    u8 x446[0x4D8 - 0x446];
    s16 anim_pending;                    /* 0x4D8: Above 0 asks for a new animation and below 0 freezes it */
    s8 anim_next;                        /* 0x4DA: Animation number asked for */
    s8 anim_frame_next;                  /* 0x4DB: Start frame asked for */
    s16 attack_level;                    /* 0x4DC: Column of the hit sphere attack tables */
    s16 pattern_stage;                   /* 0x4DE: Picks the odds of the next attack */
    u8 x4E0[0x50E - 0x4E0];
    s16 blast_group;                     /* 0x50E: Which three parts get blasts next */
    u8 x510[0x51C - 0x510];
    s32 played_cries;                    /* 0x51C: One bit for each cry already played */
    s32 hard_mode;                       /* 0x520: 1 when the difficulty is 2 or more */
} BIG_ACTOR16_STATE;

typedef struct BIG_ACTOR16_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;                  /* 0x8 */
    u8 wait_timer;                       /* 0xB: Countdown of the start and death */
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
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x1D8 - 0x160];
    s16 part11_point[3];                 /* 0x1D8: Position of part 11 */
    u8 x1DE[0x1F8 - 0x1DE];
    s16 shot_origin[3];                  /* 0x1F8: Point of part 15 that its shot grows at */
    u8 x1FE[0x440 - 0x1FE];
    BIG_ACTOR16_STATE state;             /* 0x440 */
} BIG_ACTOR16_WORK;

typedef struct BIG_ACTOR17_STATE {
    s32 map_flags;                       /* 0x4E0: Bit 1 wall, bit 4 move taken back */
    s16 home_x;                          /* 0x4E4: X of the point it jumps back to */
    s16 home_y;                          /* 0x4E6: Y of the point it jumps back to */
    s16 home_z;                          /* 0x4E8: Z of the point it jumps back to */
    u8 x4EA[0x51C - 0x4EA];
    s32 sphere_hit_word;                 /* 0x51C: Reply of the first hit sphere with the others at 8 byte steps */
    u8 x520[0x54C - 0x520];
    s32 sphere_attack[6];                /* 0x54C: Attack word of each hit sphere */
    s32 home_distance;                   /* 0x564: Distance to home */
    u16 step_timer;                      /* 0x568: Walk timer and after a jump the gap to the next camera jolt */
    u16 attack_cooldown;                 /* 0x56A: Frames before the next attack */
    u16 distance_band;                   /* 0x56C: Band 0 to 6 by distance to the player which sets charge speed */
    s16 hurt_request;                    /* 0x56E: 1 asks for a flinch and -1 for death */
    s16 armoured;                        /* 0x570: Hits on sphere 0 do not count while set */
    s16 message_shown;                   /* 0x572: Set once the three quarter life message has shown */
    u8 *landing_effect;                  /* 0x574: Blast effect made on landing */
} BIG_ACTOR17_STATE;

typedef struct BIG_ACTOR17_WORK {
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
    u8 anim_no, prev_anim_no;            /* 0xAC */
    u8 xAE[0xB0 - 0xAE];
    s16 life_max, life_before;           /* 0xB0 */
    u8 xB4[0x158 - 0xB4];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
    u8 x160[0x4E0 - 0x160];
    BIG_ACTOR17_STATE state;             /* 0x4E0 */
} BIG_ACTOR17_WORK;

/* One row of the table of effects made when the side life of Big_actor01 runs out */
typedef struct BIG_ACTOR01_R1_SIDE_EFFECT {
    u8 type, variant;                    /* 0x0: Passed on to the emitter */
    s16 frames;                          /* 0x2 */
    s32 param;                           /* 0x4 */
} BIG_ACTOR01_R1_SIDE_EFFECT;

/* One step of a timed face picture script. A step of 0 frames or less jumps back that many steps. */
typedef struct FACE_PICTURE_STEP {
    u8 picture;                          /* 0x0: Picture cell */
    u8 x1;                               /* 0x1 */
    s16 frames;                          /* 0x2: Frames to wait */
} FACE_PICTURE_STEP;

/* The model parts of Big_actor06 variant 4 that are shown and hidden */
typedef struct BIG_ACTOR06_R4_PARTS {
    u8 x0[0x143];
    s8 part18_hidden;                    /* 0x143: Model part 18 shown byte: 0 shows it and -1 hides it */
    u8 x144[0x147 - 0x144];
    s8 part19_hidden;                    /* 0x147: Model part 19 shown byte */
} BIG_ACTOR06_R4_PARTS;

/* The model parts of Big_actor08 that are set up at the start */
typedef struct BIG_ACTOR08_PARTS {
    u8 x0[0x103];
    s8 part2_hidden;                     /* 0x103: Model part 2 shown byte: 0 shows it and -1 hides it */
    u8 x104[0x107 - 0x104];
    s8 part3_hidden;                     /* 0x107: Model part 3 shown byte */
    u8 x108[0x10B - 0x108];
    s8 part4_hidden;                     /* 0x10B: Model part 4 shown byte */
    u8 x10C[0x128 - 0x10C];
    u8 part12_mesh;                      /* 0x128: Mesh number of model part 12 */
} BIG_ACTOR08_PARTS;

#endif

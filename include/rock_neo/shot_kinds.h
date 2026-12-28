#ifndef ROCK_NEO_SHOT_KINDS_H
#define ROCK_NEO_SHOT_KINDS_H

#include "types.h"

/* One record for each kind of shot, where its own bytes are known. The shared
 * fields are those of obj_work.h; numbered bytes are not understood, or mean
 * more than one thing. The same list is in names/fields/kinds.csv. */

typedef struct SHOT00_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    s8 sound_delay;                      /* 0xC: Frames until the second sound */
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
    u8 x84[0x8C - 0x84];
    s32 matrix[8];                       /* 0x8C: matrix it is drawn with */
    u8 xAC[0xB8 - 0xAC];
    u8 *target_pos;                      /* 0xB8: point it aims at */
    u8 xBC[0xC4 - 0xBC];
    s32 hit_word;                        /* 0xC4: Hit reply cleared each frame */
    u8 xC8[0xD4 - 0xC8];
    s16 trail_positions[16];             /* 0xD4: Four remembered positions of 8 bytes each */
} SHOT00_WORK;

typedef struct SHOT01_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;                  /* 0x8 */
    u8 life_timer;                       /* 0xB: Frames left to live */
    u8 xC, xD;                           /* 0xC */
    s8 attack;                           /* 0xE: Attack value given to the hit sphere */
    u8 options;                          /* 0xF: Bits for animation and size and block damage and colour and life */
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
    s16 aim_heading;                     /* 0x64: Heading the shot is sent along */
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
    s32 sprite_texture, sprite_color;    /* 0x88 */
    s16 sprite_x, sprite_y, sprite_z;    /* 0x90 */
    u8 sprite_u, sprite_v;               /* 0x96 */
    s16 sprite_size;                     /* 0x98 */
    u16 spin;                            /* 0x9A: Turning angle of the plain picture */
    u8 x9C[0xBC - 0x9C];
    s32 hit_word;                        /* 0xBC: Reply of the hit sphere */
} SHOT01_WORK;

typedef struct SHOT02_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;                  /* 0x8 */
    u8 sparks_left;                      /* 0xB: Sparks still to finish in the charge or the burst */
    s8 charged;                          /* 0xC: Set when the charge is complete */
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
    s16 aim_heading;                     /* 0x64: Heading set when it is released */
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
    s32 sprite_texture, sprite_color;    /* 0x88 */
    s16 sprite_x, sprite_y, sprite_z;    /* 0x90 */
    u8 sprite_u, sprite_v;               /* 0x96 */
    s16 sprite_size;                     /* 0x98 */
    u8 x9A[0x9C - 0x9A];
    s32 hit_word;                        /* 0x9C: Reply of the hit sphere */
    u8 xA0[0xA4 - 0xA0];
    s16 aim_direction[3];                /* 0xA4: Direction toward the player taken when the charge completes */
    u8 xAA[0xCC - 0xAA];
    s32 frame_count;                     /* 0xCC: Frames since the charge or burst began */
} SHOT02_WORK;

typedef struct SHOT03_STATE {
    u8 *model;                           /* 0x88: Model drawn this frame */
    s32 matrix[8];                       /* 0x8C: Model matrix */
    s16 model_pos[3];                    /* 0xAC: Copy of the position kept for the model */
    u8 xB2[0xB4 - 0xB2];
    s32 model_color;                     /* 0xB4: Color the model is drawn with */
    u8 xB8[0xC4 - 0xB8];
    s32 hit_word;                        /* 0xC4: Reply of the hit sphere */
    s32 hit_state;                       /* 0xC8: Second hit word: state bits of the hit sphere */
    u8 *frame_models[4];                 /* 0xCC: Model for each animation frame */
} SHOT03_STATE;

typedef struct SHOT03_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;                  /* 0x8 */
    u8 mode_timer;                       /* 0xB: Frames left in the current mode */
    s8 near_range;                       /* 0xC: Quarter of the distance at which the chase ends */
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
    u16 contact;                         /* 0x7C: Set on a touch with a solid object */
    u8 x7E[0x80 - 0x7E];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    SHOT03_STATE state;                  /* 0x88 */
} SHOT03_WORK;

typedef struct SHOT04_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    s8 loop_no;                          /* 0xC: Which fixed loop of route nodes it drives */
    s8 start_node;                       /* 0xD: Route record it starts from */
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
    u8 x84[0x8C - 0x84];
    s32 matrix[8];                       /* 0x8C: Model matrix */
    s16 model_pos[3];                    /* 0xAC: Copy of the position kept for the model */
    u8 xB2[0xCC - 0xB2];
    u8 *route_nodes;                     /* 0xCC: Table of 8 byte route nodes */
    u8 *start_records;                   /* 0xD0: Table of route records used before the first turn */
    u8 *loop_nodes;                      /* 0xD4: Fixed list of nodes for a looping route */
    u8 turn_from_dir;                    /* 0xD8: Quarter heading at the start of the arc */
    u8 turn_to_dir;                      /* 0xD9: Quarter heading after the turn */
    u8 route_node;                       /* 0xDA: Route node being driven to */
    u8 route_flags;                      /* 0xDB: Bits for slowing and car ahead and stopping and waiting */
    s16 speed_limit;                     /* 0xDC: Speed the car may drive at */
    u16 arc_angle;                       /* 0xDE: Angle gone through the quarter turn */
    s16 node_gap;                        /* 0xE0: Distance to the node or a nearer car ahead */
    s16 arc_center_x;                    /* 0xE2: World X of the turn centre */
    s16 arc_center_z;                    /* 0xE4: World Z of the turn centre */
    s16 loop_index;                      /* 0xE6: Next entry of the fixed node list */
    s16 wait_timer;                      /* 0xE8: Frames a stopped car waits */
} SHOT04_WORK;

typedef struct SHOT05_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    s8 pieces_alive;                     /* 0xC: Pieces made that have not ended */
    u8 piece_index;                      /* 0xD: Number given to the next piece */
    u8 pieces_left;                      /* 0xE: Pieces still to make */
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
    u8 x84[0x90 - 0x84];
    s16 start_x;                         /* 0x90: Copy of the start position on x */
    s16 start_y;                         /* 0x92: Copy of the start position on y */
    s16 start_z;                         /* 0x94: Copy of the start position on z */
    u8 x96[0xCC - 0x96];
    s32 aim_heading;                     /* 0xCC: Heading toward the player at the start */
} SHOT05_WORK;

typedef struct SHOT06_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 flight_time;                      /* 0xC: Frames spent flying */
    s8 rest_time;                        /* 0xD: Frames spent lying before it bursts */
    u8 xE;                               /* 0xE */
    s8 picture_no;                       /* 0xF: Which of the six pictures is shown */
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
    s16 aim_heading;                     /* 0x64: heading the shot is sent along */
    s16 turn_b;                          /* 0x66 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75;                              /* 0x75 */
    s8 unk_76;                           /* 0x76: set to 0 at the start; nothing found that reads it */
    u8 x77;                              /* 0x77 */
    void *body_box;                      /* 0x78 */
    s16 solid_touch;                     /* 0x7C: Non zero when it has touched a solid object */
    u8 x7E[0x80 - 0x7E];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    s32 sprite_texture, sprite_color;    /* 0x88 */
    s16 sprite_x, sprite_y, sprite_z;    /* 0x90 */
    u8 sprite_u, sprite_v;               /* 0x96 */
    s16 sprite_size;                     /* 0x98 */
    u8 x9A[0x9C - 0x9A];
    s32 hit_word;                        /* 0x9C: Reply of the hit sphere and the launch speed before set up */
    s32 launch_lift;                     /* 0xA0: lift from the height difference */
} SHOT06_WORK;

typedef struct SHOT06_LAUNCH_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 flight_time;                      /* 0xC: Frames spent flying */
    s8 rest_time;                        /* 0xD: Frames spent lying before it bursts */
    u8 xE;                               /* 0xE */
    s8 picture_no;                       /* 0xF: Which of the six pictures is shown */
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
    u16 launch_heading;                  /* 0x64: Heading it is thrown along */
    s16 turn_b;                          /* 0x66 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    s16 solid_touch;                     /* 0x7C: Non zero when it has touched a solid object */
    u8 x7E[0x80 - 0x7E];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    s32 sprite_texture, sprite_color;    /* 0x88 */
    s16 sprite_x, sprite_y, sprite_z;    /* 0x90 */
    u8 sprite_u, sprite_v;               /* 0x96 */
    s16 sprite_size;                     /* 0x98 */
    u8 x9A[0x9C - 0x9A];
    s32 launch_speed;                    /* 0x9C: Forward speed before set up */
    s32 launch_lift;                     /* 0xA0: Upward speed before set up */
} SHOT06_LAUNCH_WORK;

typedef struct SHOT07_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    s8 shot_no;                          /* 0xC: Direction for variants 0 and 1 and burst number for variant 2 */
    s8 attack_bonus;                     /* 0xD: Added twice to the base attack */
    u8 xE;                               /* 0xE */
    s8 base_attack;                      /* 0xF: Base attack the shot carries */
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
    s32 sprite_texture, sprite_color;    /* 0x88 */
    s16 sprite_x, sprite_y, sprite_z;    /* 0x90 */
    u8 sprite_u, sprite_v;               /* 0x96 */
    s16 sprite_size;                     /* 0x98 */
    u8 x9A[0xBC - 0x9A];
    s32 hit_word;                        /* 0xBC: Reply of the hit sphere */
    s32 hit_word_second;                 /* 0xC0: Second hit word of the sphere */
    s32 hit_word_third;                  /* 0xC4: Third hit word of the sphere */
    s32 hit_word_fourth;                 /* 0xC8: Fourth hit word of the sphere */
    s32 *target;                         /* 0xCC: Point variant 2 homes on */
    u8 done_flags;                       /* 0xD0: Bit 0 ends the shot */
    u8 anim_frame;                       /* 0xD1: Frame count of the picture cycle */
    s16 random;                          /* 0xD2: Random number drawn each frame */
    s16 step_timer;                      /* 0xD4: Frame count of the current action */
    s16 unk_D6;                          /* 0xD6: set to 0 at the start; nothing found that reads it */
    s16 veer_x;                          /* 0xD8: X past which variant 1 starts to turn */
    s16 end_x;                           /* 0xDA: X at which variants 0 and 1 end */
    s16 attack_value;                    /* 0xDC: Attack value of the hit sphere */
    u8 slow_homing;                      /* 0xDE: Non zero makes variant 2 home more slowly */
} SHOT07_WORK;

typedef struct SHOT09_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;                  /* 0x8 */
    u8 life_timer;                       /* 0xB: Frames left before the shot is freed */
    s8 script_speed;                     /* 0xC: Placement byte that sets the speed of variant 2 */
    s8 attack_value;                     /* 0xD: Attack value of the hit sphere */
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
    s16 aim_heading;                     /* 0x64: Heading the shot is sent along */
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
    s32 sprite_texture, sprite_color;    /* 0x88 */
    s16 sprite_x, sprite_y, sprite_z;    /* 0x90 */
    u8 sprite_u, sprite_v;               /* 0x96 */
    s16 sprite_size;                     /* 0x98 */
    u16 spin;                            /* 0x9A: Turning angle of the picture */
    s32 hit_word;                        /* 0x9C: Hit word of the shot's own sphere */
} SHOT09_WORK;

typedef struct SHOT0A_STATE {
    u16 part_flags;                      /* 0xBC: Bit 1 back to idle, 2 check damage, 8 attack capsule, 0x10 attached, 0x40 floor shadow */
    u8 xBE[0xC0 - 0xBE];
    s16 step_timer;                      /* 0xC0: Frames left in the current step */
    u8 xC2[0xC4 - 0xC2];
    u8 attack_value;                     /* 0xC4: Attack value of the capsule */
    u8 xC5[0xD0 - 0xC5];
    s32 hit_word;                        /* 0xD0: Hit words with damage in the low 24 bits */
    u8 xD4[0xF0 - 0xD4];
    u8 *parent;                          /* 0xF0: The object it is a part of */
    s32 stretch_x;                       /* 0xF4: X scale used while stretching */
    s32 stretch_y;                       /* 0xF8: Y scale used while stretching */
    s32 stretch_z;                       /* 0xFC: Z scale used while stretching */
} SHOT0A_STATE;

typedef struct SHOT0A_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    s8 parent_id;                        /* 0xC: Id of the object the part rides on */
    s8 part_no;                          /* 0xD: Which part of the parent it sits on */
    u8 part_state;                       /* 0xE: Bit 0 gone, 0x20 flash, 0x40 side it is lobbed to */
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
    u8 *model;                           /* 0x88: Model copied from the parent */
    u8 x8C[0xB2 - 0x8C];
    s16 model_part;                      /* 0xB2: Part number copied from part_no */
    s32 model_color;                     /* 0xB4: Colour the model is drawn in */
    u8 xB8[0xBC - 0xB8];
    SHOT0A_STATE state;                  /* 0xBC */
} SHOT0A_WORK;

typedef struct SHOT0B_WORK {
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
    u8 x84[0x8C - 0x84];
    s32 draw_matrix[8];                  /* 0x8C: Matrix the model is drawn with */
    s16 draw_pos[3];                     /* 0xAC: Copy of the position used for drawing */
    u8 xB2[0xB4 - 0xB2];
    s32 model_color;                     /* 0xB4: Colour the model is drawn in */
    u8 xB8[0xBC - 0xB8];
    s32 hit_word;                        /* 0xBC: Hit word of its sphere */
    u8 xC0[0xCC - 0xC0];
    u16 spin_angle;                      /* 0xCC: Heading the model is spun to */
    s16 random;                          /* 0xCE: Random number drawn each frame */
    s16 start_delay;                     /* 0xD0: Frames before it starts to travel */
    s16 travel_timer;                    /* 0xD2: Frames of travel left */
    s16 rest_timer;                      /* 0xD4: Frames of rest left at an end */
    s16 travel_speed;                    /* 0xD6: Speed of travel and its sign */
    s16 unk_D8;                          /* 0xD8: set to 0 at the start; nothing found that reads it */
    u16 travel_heading;                  /* 0xDA: Heading it travels along */
} SHOT0B_WORK;

typedef struct SHOT0C_STATE {
    u16 work_flags;                      /* 0xBC: Word read for bit 2 which adds the hit sphere */
    s16 random;                          /* 0xBE: New random number each frame */
    s16 timer;                           /* 0xC0: Frame countdown of the action */
    s16 bob_step;                        /* 0xC2: Which of four bob accelerations is in use */
    u8 xC4[0xCA - 0xC4];
    s16 goal_x;                          /* 0xCA: X of the goal point */
    s16 goal_y;                          /* 0xCC: Y of the goal point */
    s16 goal_z;                          /* 0xCE: Z of the goal point */
} SHOT0C_STATE;

typedef struct SHOT0C_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    s8 goal_no;                          /* 0xC: Which goal point of the table it flies to */
    s8 speed_no;                         /* 0xD: Which table row gives its speed */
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
    u8 x84[0xAC - 0x84];
    s16 draw_x;                          /* 0xAC: X of the position the model or sprite is drawn at */
    s16 draw_y;                          /* 0xAE: Y of the position the model or sprite is drawn at */
    s16 draw_z;                          /* 0xB0: Z of the position the model or sprite is drawn at */
    u8 xB2[0xB4 - 0xB2];
    s32 model_color;                     /* 0xB4: Colour the model is drawn in */
    u8 xB8[0xBC - 0xB8];
    SHOT0C_STATE state;                  /* 0xBC */
} SHOT0C_WORK;

typedef struct SHOT0D_STATE {
    u16 work_flags;                      /* 0xBC: Bit 0 action done, bit 1 gives a hit sphere */
    s16 random;                          /* 0xBE: Random number drawn each frame */
    s16 step_timer;                      /* 0xC0: Frame count of the current action */
    u8 xC2[0xC4 - 0xC2];
    s32 hit_word;                        /* 0xC4: Reply of the hit sphere */
} SHOT0D_STATE;

typedef struct SHOT0D_WORK {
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
    u8 x84[0xAC - 0x84];
    s16 draw_pos[3];                     /* 0xAC: Copy of the position used for drawing */
    u8 xB2[0xB4 - 0xB2];
    s32 model_color;                     /* 0xB4: Colour the model is drawn in */
    u8 xB8[0xBC - 0xB8];
    SHOT0D_STATE state;                  /* 0xBC */
} SHOT0D_WORK;

typedef struct SHOT0E_WORK {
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
    u8 x84[0x8C - 0x84];
    s16 model_matrix[9];                 /* 0x8C: Rotation and scale matrix of the model */
    u8 x9E[0xAC - 0x9E];
    s16 last_pos[3];                     /* 0xAC: Position kept after the action each frame */
    u8 xB2[0xB4 - 0xB2];
    s32 model_color;                     /* 0xB4: Colour word of the model */
    u8 xB8[0xBC - 0xB8];
    u16 action_flags;                    /* 0xBC: Bit 1 says the action is done */
    s16 random_value;                    /* 0xBE: Random number drawn each frame */
    s16 wait_timer;                      /* 0xC0: Frames of waiting left */
} SHOT0E_WORK;

typedef struct SHOT0F_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    s8 blast_timer;                      /* 0xC: Frames counted through the death blasts */
    s8 roll_index;                       /* 0xD: Position in the roll table while dying */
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
    u8 x84[0x8C - 0x84];
    s32 draw_matrix[8];                  /* 0x8C: Matrix the model is drawn with */
    s16 draw_x;                          /* 0xAC: Position the model is drawn at (x) */
    s16 draw_y;                          /* 0xAE: Position the model is drawn at (y) */
    s16 draw_z;                          /* 0xB0: Position the model is drawn at (z) */
    u8 xB2[0xB4 - 0xB2];
    s32 draw_color;                      /* 0xB4: Colour word the model is drawn with */
    u8 xB8[0xCC - 0xB8];
    u16 work_flags;                      /* 0xCC: Bit 0 set while it can lose life */
    s16 circle_angle;                    /* 0xCE: Angle on the flight circle */
    s16 bob_phase;                       /* 0xD0: Index into the sine table for the bobbing */
    u8 xD2[0xD4 - 0xD2];
    s32 health;                          /* 0xD4: Life left of the flying object */
    s32 health_before;                   /* 0xD8: Life left before the last hit */
    s32 hit_word;                        /* 0xDC: Hit word of the hit sphere */
} SHOT0F_WORK;

typedef struct SHOT10_WORK {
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
    u8 x84[0x8C - 0x84];
    s32 draw_matrix[8];                  /* 0x8C: Matrix the model is drawn with */
    s16 draw_x;                          /* 0xAC: Position the model is drawn at (x) */
    s16 draw_y;                          /* 0xAE: Position the model is drawn at (y) */
    s16 draw_z;                          /* 0xB0: Position the model is drawn at (z) */
    u8 xB2[0xB4 - 0xB2];
    s32 draw_color;                      /* 0xB4: Colour word used for drawing */
} SHOT10_WORK;

typedef struct SHOT11_STATE {
    u8 *blocker_0;                       /* 0xCC: Object that blocks the first waiting place */
    u8 *blocker_1;                       /* 0xD0: Object that blocks the second waiting place */
    u8 *blocker_2;                       /* 0xD4: Object that blocks the third waiting place */
    u8 *blocker_3;                       /* 0xD8: Object that blocks the fourth waiting place */
    s32 point_distance;                  /* 0xDC: Distance to the path point */
    s32 prev_point_distance;             /* 0xE0: Distance to the path point a frame before */
    s16 goal_heading;                    /* 0xE4: Heading of the next stretch */
    s16 heading_gap;                     /* 0xE6: Size of the turn to the goal heading */
    s16 half_heading_gap;                /* 0xE8: Half of the turn to the goal heading */
    s16 speed_top;                       /* 0xEA: Top speed */
    u8 path_point;                       /* 0xEC: Path point it heads for */
    u8 wait_timer;                       /* 0xED: Frames left of the wait at a path point */
    u8 blocked_bits;                     /* 0xEE: One bit for each waiting place */
    u8 xEF[0xF0 - 0xEF];
    u8 low_life_warned;                  /* 0xF0: Set once the low life message has shown */
    u8 hint_shown;                       /* 0xF1: Set while the hint for this hurt has been shown */
    u8 hint_no;                          /* 0xF2: Which hint comes next */
} SHOT11_STATE;

typedef struct SHOT11_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC;                               /* 0xC */
    s8 examinable;                       /* 0xD: Set when the standing variant can be examined */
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
    s32 unk_70;                          /* 0x70: set to 0 at the start; nothing found that reads it */
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x8C - 0x84];
    s32 matrix[8];                       /* 0x8C: Model matrix */
    s16 model_pos[3];                    /* 0xAC: Copy of the position kept for the model */
    u8 xB2[0xB4 - 0xB2];
    s32 model_color;                     /* 0xB4: Color the model is drawn with */
    u8 xB8[0xCC - 0xB8];
    SHOT11_STATE state;                  /* 0xCC */
} SHOT11_WORK;

typedef struct SHOT12_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD;                           /* 0xC */
    s8 leave_now;                        /* 0xE: 1 takes the exit at the end of this visit */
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
    u8 x84[0xAC - 0x84];
    s16 draw_pos[3];                     /* 0xAC: Copy of the position used for drawing */
    u8 xB2[0xB4 - 0xB2];
    s32 model_color;                     /* 0xB4: Colour the model is drawn in */
    u8 xB8[0xBC - 0xB8];
    s32 big_sphere_hit_word;             /* 0xBC: Reply of the radius 0x100 hit sphere */
    s32 big_sphere_hit_state;            /* 0xC0: Second hit word of that sphere */
    s32 small_sphere_hit_word;           /* 0xC4: Reply of the radius 0x60 hit sphere */
    s32 small_sphere_hit_state;          /* 0xC8: Second hit word of that sphere */
    u16 bob_phase;                       /* 0xCC: Place on the sine wave of the bobbing */
    u16 base_y;                          /* 0xCE: Height the shot bobs around */
    s16 step_time;                       /* 0xD0: Frames of the current driving step */
    s16 goal_speed_x;                    /* 0xD2: X speed to reach by the end of the driving step */
    s16 goal_speed_z;                    /* 0xD4: Z speed to reach by the end of the driving step */
    s16 goal_heading;                    /* 0xD6: Heading to reach by the end of the driving step */
    s16 step_next;                       /* 0xD8: What follows the current driving step */
    u8 xDA[0xDC - 0xDA];
    s32 speed_x_fixed;                   /* 0xDC: X speed in 16.16 */
    s32 speed_z_fixed;                   /* 0xE0: Z speed in 16.16 */
    s32 speed_x_rate;                    /* 0xE4: Change of x speed per frame */
    s32 speed_z_rate;                    /* 0xE8: Change of z speed per frame */
    s32 heading_fixed;                   /* 0xEC: Heading in 16.16 */
    s32 heading_rate;                    /* 0xF0: Change of heading per frame */
    s32 trail;                           /* 0xF4: Value returned by the trail spawn */
    u8 *step_list;                       /* 0xF8: List of driving steps for the variant */
    s16 big_sphere_pos[3];               /* 0xFC: Centre of the radius 0x100 hit sphere */
    u8 x102[0x104 - 0x102];
    s16 small_sphere_pos[3];             /* 0x104: Centre of the radius 0x60 hit sphere */
} SHOT12_WORK;

typedef struct SHOT13_STATE {
    u8 bob_index;                        /* 0xCC: Index into the bob table */
    s8 turn_dir;                         /* 0xCD: Which way the walk turns */
    u16 walk_timer;                      /* 0xCE: Frames left of the walk */
    u16 wait_timer;                      /* 0xD0: Frames left of the wait */
    u16 chase_timer;                     /* 0xD2: Frames left of the chase */
    u16 die_timer;                       /* 0xD4: Frames left of the death */
    s16 target_heading;                  /* 0xD6: Heading the turn action goes to */
    u8 xD8[0xE8 - 0xD8];
    s32 sight_hit;                       /* 0xE8: Result of the sight probe */
    s32 map_flags;                       /* 0xEC: Bits for wall hit and floor height change */
    s16 hit_sphere_x;                    /* 0xF0: Centre of the hit sphere (x) */
    s16 hit_sphere_y;                    /* 0xF2: Centre of the hit sphere (y) */
    s16 hit_sphere_z;                    /* 0xF4: Centre of the hit sphere (z) */
    u8 xF6[0xF8 - 0xF6];
    s32 hit_word;                        /* 0xF8: Hits taken by the hit sphere */
    s32 hit_state;                       /* 0xFC: Second hit word: state bits of the hit sphere */
    u8 x100[0x108 - 0x100];
    u16 attack_power;                    /* 0x108: Attack value carried by the hit sphere */
    s16 pitch_step;                      /* 0x10A: Pitch change each frame in the chase */
} SHOT13_STATE;

typedef struct SHOT13_WORK {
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
    u8 was_airborne;                     /* 0x75: Airborne flag from the start of the frame */
    u8 x76[0x78 - 0x76];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x8C - 0x84];
    s32 draw_matrix[8];                  /* 0x8C: Matrix the model is drawn with */
    s16 draw_x;                          /* 0xAC: Position the model is drawn at (x) */
    s16 draw_y;                          /* 0xAE: Position the model is drawn at (y) */
    s16 draw_z;                          /* 0xB0: Position the model is drawn at (z) */
    u8 xB2[0xB4 - 0xB2];
    s32 draw_color;                      /* 0xB4: Colour word the model is drawn with */
    u8 xB8[0xCC - 0xB8];
    SHOT13_STATE state;                  /* 0xCC */
} SHOT13_WORK;

typedef struct SHOT14_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    s8 model_list;                       /* 0xC: Non-zero takes the model from the extra list */
    s8 radius_tens;                      /* 0xD: Circle radius in tens */
    s8 circle_speed;                     /* 0xE: Angle turned along the circle each frame */
    s8 direction;                        /* 0xF: Non-zero circles the other way */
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
    u8 x84[0xAC - 0x84];
    s16 draw_x;                          /* 0xAC: X of the position the model or sprite is drawn at */
    s16 draw_y;                          /* 0xAE: Y of the position the model or sprite is drawn at */
    s16 draw_z;                          /* 0xB0: Z of the position the model or sprite is drawn at */
    u8 xB2[0xB4 - 0xB2];
    s32 model_color;                     /* 0xB4: Colour the model is drawn in */
} SHOT14_WORK;

typedef struct SHOT15_WORK {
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
    u8 x84[0x8C - 0x84];
    s32 draw_matrix[8];                  /* 0x8C: Matrix the model is drawn with */
    s16 draw_x;                          /* 0xAC: Position the model is drawn at (x) */
    s16 draw_y;                          /* 0xAE: Position the model is drawn at (y) */
    s16 draw_z;                          /* 0xB0: Position the model is drawn at (z) */
    u8 xB2[0xB4 - 0xB2];
    s32 draw_color;                      /* 0xB4: Colour word used for drawing */
    u8 xB8[0xBC - 0xB8];
    u16 own_flags;                       /* 0xBC: Bit 0 is set when the action is done */
    s16 random_value;                    /* 0xBE: New random number every frame */
    s16 action_timer;                    /* 0xC0: Frames left in the current action */
} SHOT15_WORK;

typedef struct SHOT16_WORK {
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
    u8 x84[0x8C - 0x84];
    s32 draw_matrix[8];                  /* 0x8C: Matrix the model is drawn with */
    s16 draw_pos[3];                     /* 0xAC: where it is drawn */
    u8 xB2[0xB4 - 0xB2];
    s32 model_color;                     /* 0xB4: colour of the model */
    u8 *owner;                           /* 0xB8: object this is a piece of */
} SHOT16_WORK;

typedef struct SHOT1A_STATE {
    u8 sight_probe[16];                  /* 0xCC: Work area of the sight probe */
    s16 bob_phase;                       /* 0xDC: Sine phase of the bobbing */
    s16 floor_y;                         /* 0xDE: Floor height it follows */
    s16 floor_offset;                    /* 0xE0: Height above the floor where up is negative */
    s16 unk_E2;                          /* 0xE2: set to -0x82 at the start; nothing found that reads it */
    s32 size;                            /* 0xE4: Draw size in the high half */
    s32 hit_word;                        /* 0xE8: Hits received by the hit sphere */
    s32 hit_state;                       /* 0xEC: Second hit word: state bits of the hit sphere */
    s16 hit_from_x;                      /* 0xF0: X of the direction of the hit */
    u8 xF2[0xF4 - 0xF2];
    s16 hit_from_z;                      /* 0xF4: Z of the direction of the hit */
} SHOT1A_STATE;

typedef struct SHOT1A_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    s8 knocked_back;                     /* 0xC: Set by a knock back hit so it spins away while dying */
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
    s16 turn_a;                          /* 0x64 */
    s16 fly_heading;                     /* 0x66: Heading it drifts along */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0xB4 - 0x84];
    s32 model_color;                     /* 0xB4: Color the model is drawn with */
    u8 xB8[0xCC - 0xB8];
    SHOT1A_STATE state;                  /* 0xCC */
} SHOT1A_WORK;

typedef struct SHOT1B_WORK {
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
    u8 x70[0x73 - 0x70];
    s8 attack_value;                     /* 0x73: Attack value of the hit spheres */
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x8C - 0x84];
    s32 draw_matrix[8];                  /* 0x8C: Matrix the model is drawn with */
    s16 draw_pos[3];                     /* 0xAC: Copy of the position used for drawing */
    u8 xB2[0xB4 - 0xB2];
    s32 model_color;                     /* 0xB4: Colour the model is drawn in */
    u8 xB8[0xD4 - 0xB8];
    s32 hit_word;                        /* 0xD4: Hit word of the spheres */
} SHOT1B_WORK;

typedef struct SHOT1C_STATE {
    u8 xCC[0xD4 - 0xCC];
    s32 hit_word;                        /* 0xD4: Hit word of the spheres */
    u8 xD8[0xF4 - 0xD8];
    s16 last_swing_speed;                /* 0xF4: Swing speed at the previous turn */
    u8 xF6[0xFA - 0xF6];
    u8 swing_side;                       /* 0xFA: Toggles at each turn of the rocking */
    u8 hittable;                         /* 0xFB: Hit spheres are added while set */
} SHOT1C_STATE;

typedef struct SHOT1C_WORK {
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
    u8 x84[0x8C - 0x84];
    s32 draw_matrix[8];                  /* 0x8C: Matrix the model is drawn with */
    s16 draw_pos[3];                     /* 0xAC: Copy of the position used for drawing */
    u8 xB2[0xB4 - 0xB2];
    s32 model_color;                     /* 0xB4: Colour the model is drawn in */
    u8 xB8[0xCC - 0xB8];
    SHOT1C_STATE state;                  /* 0xCC */
} SHOT1C_WORK;

typedef struct SHOT1E_WORK {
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
    u8 x84[0x8C - 0x84];
    s32 draw_matrix[8];                  /* 0x8C: Matrix the model is drawn with */
    s16 draw_pos[3];                     /* 0xAC: Copy of the position used for drawing */
    u8 xB2[0xB4 - 0xB2];
    s32 model_color;                     /* 0xB4: Colour the model is drawn in */
    u8 xB8[0xE0 - 0xB8];
    s16 sphere_pos[3];                   /* 0xE0: Centre of the hit sphere */
    u8 xE6[0xE8 - 0xE6];
    s32 hit_word;                        /* 0xE8: Hit word of its sphere */
    s32 hit_state;                       /* 0xEC: Second hit word: state bits of the hit sphere */
    u16 release_timer;                   /* 0xF0: Frames before the next actor is released */
} SHOT1E_WORK;

typedef struct SHOT1F_WORK {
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
    u8 x84[0xAC - 0x84];
    s16 draw_pos[3];                     /* 0xAC: Copy of the position used for drawing */
    u8 xB2[0xB4 - 0xB2];
    u32 model_color;                     /* 0xB4: Colour the model is drawn in */
    u8 xB8[0xBC - 0xB8];
    u32 hit_word;                        /* 0xBC: Hit word of its sphere */
} SHOT1F_WORK;

typedef struct SHOT20_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;                  /* 0x8 */
    u8 life_timer;                       /* 0xB: Frames left to live */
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
    s16 solid_hit;                       /* 0x7C: Nonzero after touching a solid object */
    u8 x7E[0x80 - 0x7E];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    s32 sprite_texture, sprite_color;    /* 0x88 */
    s16 sprite_x, sprite_y, sprite_z;    /* 0x90 */
    u8 sprite_u, sprite_v;               /* 0x96 */
    s16 sprite_size;                     /* 0x98 */
    u8 x9A[0xC4 - 0x9A];
    s32 hit_word;                        /* 0xC4: Hit word of its sphere */
    s32 hit_state;                       /* 0xC8: Second hit word: state bits of the hit sphere */
    s16 trail_point_1[4];                /* 0xCC: Newest trail point */
    s16 trail_point_2[4];                /* 0xD4: Second trail point */
    s16 trail_point_3[4];                /* 0xDC: Third trail point */
    s16 trail_point_4[4];                /* 0xE4: Fourth trail point */
    s16 trail_point_5[4];                /* 0xEC: Oldest trail point */
} SHOT20_WORK;

typedef struct SHOT21_WORK {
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
    u8 x84[0xB4 - 0x84];
    s32 model_color;                     /* 0xB4: Colour the model is drawn in */
    u8 xB8[0xBC - 0xB8];
    s32 hit_word;                        /* 0xBC: Hit word of its sphere */
} SHOT21_WORK;

typedef struct SHOT22_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;                  /* 0x8 */
    u8 break_step;                       /* 0xB: Step of the break routine */
    s8 scene_step;                       /* 0xC: Step of the break scene */
    u8 effect_wait;                      /* 0xD: Frames before the next effect */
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
    s16 turn_rate;                       /* 0x64: Turn per frame toward the path point */
    s16 turn_b;                          /* 0x66 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0xAC - 0x84];
    s16 floor_pos[4];                    /* 0xAC: Position on the floor set at init */
    s32 draw_color;                      /* 0xB4: Colour word set at init */
    u8 *partner;                         /* 0xB8: The shot spawned with it and later the blast effect */
    s32 hit_word;                        /* 0xBC: Hit word of its sphere */
} SHOT22_WORK;

typedef struct SHOT23_STATE {
    s32 draw_matrix[8];                  /* 0x8C: Matrix the model is drawn with */
    s16 draw_pos[3];                     /* 0xAC: Copy of the position used for drawing */
    u8 xB2[0xB4 - 0xB2];
    s32 model_color;                     /* 0xB4: Colour the model is drawn in */
} SHOT23_STATE;

typedef struct SHOT23_WORK {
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
    u8 x84[0x8C - 0x84];
    SHOT23_STATE state;                  /* 0x8C */
} SHOT23_WORK;

typedef struct SHOT26_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    s8 colour;                           /* 0xC: Balloon colour: 0 costs time and any other is one to pop */
    s8 size;                             /* 0xD: Size 0 to 2 raised at each split */
    u8 wobbling;                         /* 0xE: Set on a hit or bounce to run the model frames once */
    u8 game_id;                          /* 0xF: Object id of the controlling game object */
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
    u8 x84[0x8C - 0x84];
    s32 draw_matrix[8];                  /* 0x8C: Matrix the model is drawn with */
    s16 draw_x;                          /* 0xAC: Position the model is drawn at (x) */
    s16 draw_y;                          /* 0xAE: Position the model is drawn at (y) */
    s16 draw_z;                          /* 0xB0: Position the model is drawn at (z) */
    u8 xB2[0xB4 - 0xB2];
    s32 draw_color;                      /* 0xB4: Colour word used for drawing */
    u8 xB8[0xBC - 0xB8];
    s32 hit_word;                        /* 0xBC: Hit bits taken this frame */
    u8 xC0[0xCC - 0xC0];
    s32 ground_speed;                    /* 0xCC: Ground speed used after a hit */
} SHOT26_WORK;

typedef struct SHOT28_STATE {
    s16 model_matrix[9];                 /* 0x8C: Rotation and scale matrix of the model */
    u8 x9E[0xAC - 0x9E];
    u16 draw_x;                          /* 0xAC: Copy of the X position kept beside the model */
    u16 draw_y;                          /* 0xAE: Copy of the Y position kept beside the model */
    u16 draw_z;                          /* 0xB0: Copy of the Z position kept beside the model */
    u8 xB2[0xB4 - 0xB2];
    s32 model_color;                     /* 0xB4: Colour word of the model */
    u8 xB8[0xBC - 0xB8];
    s32 hit_word;                        /* 0xBC: First of the four hit words of the sphere */
    s32 hit_word_second;                 /* 0xC0: Second of the four hit words */
    s32 hit_word_third;                  /* 0xC4: Third of the four hit words */
    s32 hit_word_fourth;                 /* 0xC8: Fourth of the four hit words */
} SHOT28_STATE;

typedef struct SHOT28_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE;                       /* 0xC */
    s8 frame_count;                      /* 0xF: Frames since the shot started */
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
    u16 aim_pitch;                       /* 0x64: Angle that tilts the model */
    s16 aim_heading;                     /* 0x66: Heading the shot is sent along */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x8C - 0x84];
    SHOT28_STATE state;                  /* 0x8C */
} SHOT28_WORK;

typedef struct SHOT29_WORK {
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
    u8 x84[0x8C - 0x84];
    s32 matrix[8];                       /* 0x8C: Model matrix */
    s16 model_pos[3];                    /* 0xAC: Copy of the position kept for the model */
    u8 xB2[0xB4 - 0xB2];
    s32 model_color;                     /* 0xB4: Colour the model is drawn in */
} SHOT29_WORK;

typedef struct SHOT2A_STATE {
    s16 sphere_pos[3];                   /* 0xCC: Centre of the hit sphere */
    u8 xD2[0xD4 - 0xD2];
    u32 hit_word;                        /* 0xD4: Hit word of its sphere */
    u8 xD8[0xDC - 0xD8];
    u8 message_no;                       /* 0xDC: Message shown after it is hit */
} SHOT2A_STATE;

typedef struct SHOT2A_WORK {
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
    s32 sprite_texture;                  /* 0x88: Palette and texture page */
    s32 sprite_color;                    /* 0x8C: GPU code and colour */
    s16 sprite_x;                        /* 0x90: Position the sprite is drawn at (x) */
    s16 sprite_y;                        /* 0x92: Position the sprite is drawn at (y) */
    s16 sprite_z;                        /* 0x94: Position the sprite is drawn at (z) */
    u8 sprite_u;                         /* 0x96: Texture corner u */
    u8 sprite_v;                         /* 0x97: Texture corner v */
    u16 sprite_size;                     /* 0x98: Size of the sprite */
    u8 x9A[0xCC - 0x9A];
    SHOT2A_STATE state;                  /* 0xCC */
} SHOT2A_WORK;

typedef struct SHOT2C_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE;                       /* 0xC */
    s8 placement_yaw;                    /* 0xF: Placement byte that sets the first heading */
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
    s16 spin_pitch;                      /* 0x64: Pitch added each frame while flying */
    s16 spin_heading;                    /* 0x66: Heading added each frame while flying */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    u8 x7C[0x80 - 0x7C];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x8C - 0x84];
    s32 matrix[8];                       /* 0x8C: Model matrix */
    s16 model_pos[3];                    /* 0xAC: Copy of the position kept for the model */
    u8 xB2[0xB4 - 0xB2];
    s32 model_color;                     /* 0xB4: Color the model is drawn with */
    u8 xB8[0xBC - 0xB8];
    s32 hit_word;                        /* 0xBC: Hits received by the hit sphere */
    s32 hit_word_second;                 /* 0xC0: Second hit word of the sphere */
    s32 hit_word_third;                  /* 0xC4: Third hit word of the sphere */
    s32 hit_word_fourth;                 /* 0xC8: Fourth hit word of the sphere */
} SHOT2C_WORK;

typedef struct SHOT2D_STATE {
    s32 draw_matrix[8];                  /* 0x8C: Matrix the model is drawn with */
    s16 draw_x;                          /* 0xAC: Position the model is drawn at (x) */
    s16 draw_y;                          /* 0xAE: Position the model is drawn at (y) */
    s16 draw_z;                          /* 0xB0: Position the model is drawn at (z) */
    u8 xB2[0xB4 - 0xB2];
    s32 draw_color;                      /* 0xB4: Colour word used for drawing */
    u8 xB8[0xBC - 0xB8];
    u16 action_flags;                    /* 0xBC: Bit 1 says the action is done */
    s16 random_value;                    /* 0xBE: New random number every frame */
    s16 action_timer;                    /* 0xC0: Frames left in the current action */
} SHOT2D_STATE;

typedef struct SHOT2D_WORK {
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
    u8 x84[0x8C - 0x84];
    SHOT2D_STATE state;                  /* 0x8C */
} SHOT2D_WORK;

typedef struct SHOT2D_EMITTER_STATE {
    s32 draw_matrix[8];                  /* 0x8C: Matrix the model is drawn with */
    s16 draw_x;                          /* 0xAC: Position the model is drawn at (x) */
    s16 draw_y;                          /* 0xAE: Position the model is drawn at (y) */
    s16 draw_z;                          /* 0xB0: Position the model is drawn at (z) */
    u8 xB2[0xB4 - 0xB2];
    s32 draw_color;                      /* 0xB4: Colour word used for drawing */
    u8 xB8[0xBC - 0xB8];
    s32 hit_word;                        /* 0xBC: Hit word of its sphere */
    s16 action_timer;                    /* 0xC0: Frames left in the current action */
} SHOT2D_EMITTER_STATE;

typedef struct SHOT2D_EMITTER_WORK {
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
    u8 x84[0x8C - 0x84];
    SHOT2D_EMITTER_STATE state;          /* 0x8C */
} SHOT2D_EMITTER_WORK;

typedef struct SHOT2E_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;                  /* 0x8 */
    u8 range_timer;                      /* 0xB: Frames of flight left */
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
    s16 aim_heading;                     /* 0x64: Heading the shot is fired along */
    s16 aim_pitch;                       /* 0x66: Pitch the shot is fired at */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    s16 solid_hit;                       /* 0x7C: Set when the shot touches a solid object */
    u8 x7E[0x80 - 0x7E];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0xAC - 0x84];
    s16 draw_x;                          /* 0xAC: X of the position the model or sprite is drawn at */
    s16 draw_y;                          /* 0xAE: Y of the position the model or sprite is drawn at */
    s16 draw_z;                          /* 0xB0: Z of the position the model or sprite is drawn at */
    u8 xB2[0xC4 - 0xB2];
    s32 hit_word;                        /* 0xC4: Word filled by the shot's attack capsule */
} SHOT2E_WORK;

typedef struct SHOT2F_WORK {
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
    u8 x84[0xAC - 0x84];
    s16 draw_pos[3];                     /* 0xAC: Copy of the position used for drawing */
    u8 xB2[0xB4 - 0xB2];
    u32 model_color;                     /* 0xB4: Colour the model is drawn in */
} SHOT2F_WORK;

typedef struct SHOT30_WORK {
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
    u8 x84[0x8C - 0x84];
    s32 draw_matrix[8];                  /* 0x8C: Matrix the beam is drawn with */
    s16 draw_x;                          /* 0xAC: Position the model is drawn at (x) */
    s16 draw_y;                          /* 0xAE: Position the model is drawn at (y) */
    s16 draw_z;                          /* 0xB0: Position the model is drawn at (z) */
    u8 xB2[0xB4 - 0xB2];
    s32 model_color;                     /* 0xB4: Colour the model is drawn in */
    u8 xB8[0xCC - 0xB8];
    s32 hit_records[16];                 /* 0xCC: Two words for each hit capsule */
} SHOT30_WORK;

typedef struct SHOT32_WORK {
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
    u8 x84[0x8C - 0x84];
    s32 draw_matrix[8];                  /* 0x8C: Matrix the model is drawn with */
    s16 draw_x;                          /* 0xAC: X position used for drawing */
    s16 draw_y;                          /* 0xAE: Y position used for drawing */
    s16 draw_z;                          /* 0xB0: Z position used for drawing */
    u8 xB2[0xB4 - 0xB2];
    s32 color_word;                      /* 0xB4: Colour and primitive code word */
    u8 xB8[0xBC - 0xB8];
    s32 unk_BC;                          /* 0xBC: set to 0 at the start; nothing found that reads it */
    s32 unk_C0;                          /* 0xC0: set to 0 at the start; nothing found that reads it */
    s32 hit_word;                        /* 0xC4: Reply of the hit sphere */
    s32 hit_state;                       /* 0xC8: Second hit word: state bits of the hit sphere */
} SHOT32_WORK;

typedef struct SHOT33_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    s8 fire_request;                     /* 0xC: Set by the owner to launch the shot */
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
    u8 x84[0x8C - 0x84];
    s32 draw_matrix[8];                  /* 0x8C: Matrix the model is drawn with */
    s16 draw_x;                          /* 0xAC: Position the model is drawn at (x) */
    s16 draw_y;                          /* 0xAE: Position the model is drawn at (y) */
    s16 draw_z;                          /* 0xB0: Position the model is drawn at (z) */
    s16 size;                            /* 0xB2: Drawing scale and twice the hit radius */
    s32 draw_color;                      /* 0xB4: Colour word used for drawing */
    u8 *target;                          /* 0xB8: Point the shot homes on */
    s32 unk_BC;                          /* 0xBC: set to 0 at the start; nothing found that reads it */
    s32 unk_C0;                          /* 0xC0: set to 0 at the start; nothing found that reads it */
    s32 hit_word;                        /* 0xC4: Hit result of the shot hit sphere */
    s32 hit_state;                       /* 0xC8: Second hit word: state bits of the hit sphere */
    s16 aim_x;                           /* 0xCC: Direction of flight (x) */
    s16 aim_y;                           /* 0xCE: Direction of flight (y) */
    s16 aim_z;                           /* 0xD0: Direction of flight (z) */
    u8 xD2[0xD4 - 0xD2];
    u8 *owner;                           /* 0xD4: Object the shot grows on */
} SHOT33_WORK;

typedef struct SHOT33_FOG_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    s8 fire_request;                     /* 0xC: Set by the owner to launch the shot */
    u8 xD, xE, xF;                       /* 0xD */
    void *examine_box;                   /* 0x10 */
    s16 to_red;                          /* 0x14: Far colour red at the end */
    s16 to_green;                        /* 0x16: Far colour green at the end */
    s16 to_blue;                         /* 0x18: Far colour blue at the end */
    s16 to_near;                         /* 0x1A: Fog start distance at the end */
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 from_red;                        /* 0x2C: Far colour red at the start */
    s16 from_green;                      /* 0x2E: Far colour green at the start */
    s16 from_blue;                       /* 0x30: Far colour blue at the start */
    s16 from_near;                       /* 0x32: Fog start distance at the start */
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
    u8 x84[0x8C - 0x84];
    s32 draw_matrix[8];                  /* 0x8C: Matrix the model is drawn with */
    s16 draw_x;                          /* 0xAC: Position the model is drawn at (x) */
    s16 draw_y;                          /* 0xAE: Position the model is drawn at (y) */
    s16 draw_z;                          /* 0xB0: Position the model is drawn at (z) */
    s16 size;                            /* 0xB2: Drawing scale and twice the hit radius */
    s32 draw_color;                      /* 0xB4: Colour word used for drawing */
    u8 *target;                          /* 0xB8: Point the shot homes on */
    u8 xBC[0xC4 - 0xBC];
    s32 hit_word;                        /* 0xC4: Hit result of the shot hit sphere */
    u8 xC8[0xCC - 0xC8];
    s16 aim_x;                           /* 0xCC: Direction of flight (x) */
    s16 aim_y;                           /* 0xCE: Direction of flight (y) */
    s16 aim_z;                           /* 0xD0: Direction of flight (z) */
    u8 xD2[0xD4 - 0xD2];
    u8 *owner;                           /* 0xD4: Object the shot grows on */
} SHOT33_FOG_WORK;

typedef struct SHOT34_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    s8 owner_id;                         /* 0xC: Id of the object that carries the piece */
    s8 part_no;                          /* 0xD: Part of the owner that carries the piece */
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
    u8 *model;                           /* 0x88: Model pointer taken from the carrier */
    s32 draw_matrix[8];                  /* 0x8C: Matrix the piece is drawn with */
    u8 xAC[0xB2 - 0xAC];
    s16 model_part;                      /* 0xB2: Part number copied from part_no */
    u32 draw_color;                      /* 0xB4: Colour word the piece is drawn with */
    u8 xB8[0xBC - 0xB8];
    s16 work_flags;                      /* 0xBC: Bits for following the owner part and returning to action 0 */
    u8 xBE[0xC0 - 0xBE];
    s16 action_timer;                    /* 0xC0: Frame countdown of the running action */
    u8 xC2[0xC4 - 0xC2];
    s32 unk_C4;                          /* 0xC4: set to 0 at the start; nothing found that reads it */
    u8 xC8[0xD0 - 0xC8];
    s32 hit_word;                        /* 0xD0: Hit received by the piece */
    u8 xD4[0xF0 - 0xD4];
    u8 *owner;                           /* 0xF0: Object that carries the piece */
    s32 draw_scale_x;                    /* 0xF4: Scale of the piece along x */
    s32 draw_scale_y;                    /* 0xF8: Scale of the piece along y */
    s32 draw_scale_z;                    /* 0xFC: Scale of the piece along z */
    u8 x100[0x104 - 0x100];
    s16 drop_height;                     /* 0x104: Height left to fall before the piece lands */
} SHOT34_WORK;

typedef struct SHOT35_WORK {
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
    u8 x84[0xAC - 0x84];
    s16 model_pos[3];                    /* 0xAC: Copy of the position kept for the model */
    u8 xB2[0xB4 - 0xB2];
    s32 model_color;                     /* 0xB4: Color the model is drawn with */
} SHOT35_WORK;

typedef struct SHOT38_WORK {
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
    u8 x84[0x8C - 0x84];
    s32 matrix[8];                       /* 0x8C: Model matrix */
    s16 model_pos[3];                    /* 0xAC: Copy of the position kept for the model */
    u8 xB2[0xB4 - 0xB2];
    s32 model_color;                     /* 0xB4: Color the model is drawn with */
    u8 xB8[0xCC - 0xB8];
    s32 origin_x;                        /* 0xCC: Start X */
    s32 origin_y;                        /* 0xD0: Start Y */
    s32 origin_z;                        /* 0xD4: Start Z */
    u8 xD8[0xDC - 0xD8];
    s16 radius;                          /* 0xDC: Distance from the start */
    s16 angle;                           /* 0xDE: Fixed direction it moves along */
    s16 radius_speed;                    /* 0xE0: Distance added each frame */
} SHOT38_WORK;

typedef struct WEAPON0_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;                  /* 0x8 */
    u8 life_timer;                       /* 0xB: Frames left to live */
    s8 owner_id;                         /* 0xC: Id of the object that fired */
    s8 homing_slot;                      /* 0xD: Homing slot given back on the first frame */
    s8 arm_side;                         /* 0xE: Which muzzle of the owner fired */
    u8 xF;                               /* 0xF */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    u16 spawn_arm_side;                  /* 0x1A: Arm side as read on the first frame */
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
    u8 x84[0xC4 - 0x84];
    s32 hit_word;                        /* 0xC4: Hit reply of the capsule */
    s32 hit_word_second;                 /* 0xC8: Second word of the hit reply */
} WEAPON0_WORK;

typedef struct WEAPON1_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;                  /* 0x8 */
    u8 age;                              /* 0xB: Frames flown */
    s8 owner;                            /* 0xC: 0 for the player's shot and it picks the hit mask */
    s8 homing_slot;                      /* 0xD: Homing slot the shot holds */
    u8 xE, xF;                           /* 0xE */
    void *examine_box;                   /* 0x10 */
    s16 x, y, z;                         /* 0x14 */
    s16 hit_list_word;                   /* 0x1A: guess: group and sweep and radius / 4 as Hit_sphere_add puts them after a position */
    s32 x_fixed, y_fixed, z_fixed;       /* 0x1C */
    u8 x28[0x2C - 0x28];
    s16 prev_x, prev_y, prev_z;          /* 0x2C */
    s16 prev_hit_list_word;              /* 0x32: guess: the same after the previous position */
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
    u16 aim_yaw;                         /* 0x64: Heading the shot is fired along */
    s16 turn_b;                          /* 0x66 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    s16 solid_hit;                       /* 0x7C: Set when the shot touches a solid object */
    u8 x7E[0x80 - 0x7E];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    s32 sprite_texture;                  /* 0x88: Texture word of the sprite */
    s32 sprite_color;                    /* 0x8C: Colour word of the sprite */
    s16 draw_x;                          /* 0x90: X of the position the sprite is drawn at */
    s16 draw_y;                          /* 0x92: Y of the position the sprite is drawn at */
    s16 draw_z;                          /* 0x94: Z of the position the sprite is drawn at */
    u8 sprite_u;                         /* 0x96: Texture column of the sprite */
    u8 sprite_v;                         /* 0x97: Texture row of the sprite */
    s16 sprite_size;                     /* 0x98: Size of the sprite */
    u16 sprite_angle;                    /* 0x9A: Raised by 5 each frame of flight */
    u8 x9C[0xA4 - 0x9C];
    s16 flight_dir[3];                   /* 0xA4: Direction of flight used when homing */
    u8 xAA[0xBC - 0xAA];
    s16 target_x;                        /* 0xBC: X of the homing aim point */
    s16 target_y;                        /* 0xBE: Y of the homing aim point */
    s16 target_z;                        /* 0xC0: Z of the homing aim point */
    u8 xC2[0xC4 - 0xC2];
    s32 hit_word;                        /* 0xC4: Word filled by the shot's attack */
    s32 hit_word_second;                 /* 0xC8: Second word of the hit reply */
} WEAPON1_WORK;

typedef struct WEAPON10_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    s8 alt_hit_group;                    /* 0xC: Non-zero uses hit group 0x6000 */
    s8 homing_slot;                      /* 0xD: Homing slot given back on the first frame */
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
    u16 aim_yaw;                         /* 0x64: Heading the bomb is thrown along */
    s16 turn_b;                          /* 0x66 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    s16 blow_request;                    /* 0x7C: Non-zero makes the bomb blow up */
    u8 x7E[0x80 - 0x7E];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    u32 sprite_word;                     /* 0x88: Sprite word picked by the attack level */
    u32 color_word;                      /* 0x8C: Colour and primitive code word */
    u16 draw_x;                          /* 0x90: X position used for drawing */
    u16 draw_y;                          /* 0x92: Y position used for drawing */
    u16 draw_z;                          /* 0x94: Z position used for drawing */
    u8 tex_u;                            /* 0x96: Texture u of the picture */
    u8 tex_v;                            /* 0x97: Texture v of the picture */
    u16 hit_radius;                      /* 0x98: Radius of the hit capsule */
    u8 x9A[0xA4 - 0x9A];
    s16 throw_dir[3];                    /* 0xA4: Direction the bomb was thrown in */
    u8 xAA[0xC4 - 0xAA];
    s32 hit_word;                        /* 0xC4: Reply of the hit capsule */
    s32 hit_word_second;                 /* 0xC8: Second word of the hit reply */
} WEAPON10_WORK;

typedef struct WEAPON11_STATE {
    s16 model_matrix[9];                 /* 0x8C: Rotation and scale matrix of the model */
    u8 x9E[0xAC - 0x9E];
    u16 draw_x;                          /* 0xAC: Copy of the X position kept beside the model */
    u16 draw_y;                          /* 0xAE: Copy of the Y position kept beside the model */
    u16 draw_z;                          /* 0xB0: Copy of the Z position kept beside the model */
    u8 xB2[0xB4 - 0xB2];
    u32 model_color;                     /* 0xB4: Colour word of the model */
    u8 xB8[0xBC - 0xB8];
    s32 hit_word;                        /* 0xBC: First of the four hit words */
    s32 hit_word_second;                 /* 0xC0: Second of the four hit words */
    s32 hit_word_third;                  /* 0xC4: Third of the four hit words */
    s32 hit_word_fourth;                 /* 0xC8: Fourth of the four hit words */
    s32 fuse_timer;                      /* 0xCC: Frames left before the mine blinks and then goes off */
    s32 attack_level;                    /* 0xD0: Weapon attack level kept at the throw */
    s32 attack_value;                    /* 0xD4: Weapon attack value kept at the throw */
} WEAPON11_STATE;

typedef struct WEAPON11_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC;                               /* 0xC */
    s8 homing_slot;                      /* 0xD: Homing slot freed on the first frame */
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
    u16 aim_heading;                     /* 0x64: Heading the mine is thrown along */
    s16 turn_b;                          /* 0x66 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    s16 solid_hit;                       /* 0x7C: Set when the mine touches a solid object */
    u8 x7E[0x80 - 0x7E];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x8C - 0x84];
    WEAPON11_STATE state;                /* 0x8C */
} WEAPON11_WORK;

typedef struct WEAPON12_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC;                               /* 0xC */
    s8 homing_slot;                      /* 0xD: Homing slot freed at set up */
    u8 xE;                               /* 0xE */
    s8 special_level;                    /* 0xF: Special level that sizes the shield */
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
    u8 x84[0x8C - 0x84];
    s32 draw_matrix[8];                  /* 0x8C: Matrix the shield is drawn with */
    s16 draw_x;                          /* 0xAC: Position the model is drawn at (x) */
    s16 draw_y;                          /* 0xAE: Position the model is drawn at (y) */
    s16 draw_z;                          /* 0xB0: Position the model is drawn at (z) */
    u8 xB2[0xB4 - 0xB2];
    u32 draw_color;                      /* 0xB4: Colour word the shield is drawn with */
    u8 xB8[0xBC - 0xB8];
    s32 guard_hit_word;                  /* 0xBC: Hit word of the sphere in group 0x4000 */
    s32 guard_hit_word_second;           /* 0xC0: Second word of the guard hit reply */
    s32 hit_word;                        /* 0xC4: Hit word of the sphere in group 0 */
    s32 hit_word_second;                 /* 0xC8: Second word of the hit reply */
} WEAPON12_WORK;

typedef struct WEAPON13_STATE {
    u8 xBC[0xBD - 0xBC];
    u8 beam_length;                      /* 0xBD: Beam length in units growing by 8 up to 64 */
    s8 length_scale;                     /* 0xBE: Model length scale for each unit of beam length */
    s8 unit_step;                        /* 0xBF: Distance covered by one unit of beam length */
    s32 beam_width;                      /* 0xC0: Radius of the hit capsules */
    s32 attack_power;                    /* 0xC4: Attack value of the beam */
    s32 beam_thickness;                  /* 0xC8: Cross section scale of the beam model */
    s32 hit_words[16];                   /* 0xCC: Eight pairs of hit words for the capsules */
} WEAPON13_STATE;

typedef struct WEAPON13_WORK {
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
    u8 x84[0x8C - 0x84];
    s32 draw_matrix[8];                  /* 0x8C: Matrix the model is drawn with */
    s16 draw_x;                          /* 0xAC: Position the model is drawn at (x) */
    s16 draw_y;                          /* 0xAE: Position the model is drawn at (y) */
    s16 draw_z;                          /* 0xB0: Position the model is drawn at (z) */
    u8 xB2[0xB4 - 0xB2];
    s32 draw_color;                      /* 0xB4: Colour word used for drawing */
    u8 xB8[0xBC - 0xB8];
    WEAPON13_STATE state;                /* 0xBC */
} WEAPON13_WORK;

typedef struct WEAPON2_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;                  /* 0x8 */
    u8 range_timer;                      /* 0xB: Frames of flight left */
    s8 owner;                            /* 0xC: 0 for the player's shot and it picks the hit mask */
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
    s16 aim_yaw;                         /* 0x64: Heading the shot is fired along */
    s16 turn_b;                          /* 0x66 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    s16 solid_hit;                       /* 0x7C: Set when the shot touches a solid object */
    u8 x7E[0x80 - 0x7E];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0xAC - 0x84];
    s16 draw_x;                          /* 0xAC: X of the position the model or sprite is drawn at */
    s16 draw_y;                          /* 0xAE: Y of the position the model or sprite is drawn at */
    s16 draw_z;                          /* 0xB0: Z of the position the model or sprite is drawn at */
    u8 xB2[0xC4 - 0xB2];
    s32 hit_word;                        /* 0xC4: Word filled by the shot's attack */
} WEAPON2_WORK;

typedef struct WEAPON3_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;                  /* 0x8 */
    u8 age;                              /* 0xB: Frames since the shot was fired */
    s8 owner;                            /* 0xC: Picks the hit mask */
    s8 homing_slot;                      /* 0xD: Homing slot given back at the start */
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
    u16 aim_yaw;                         /* 0x64: Yaw the shot is aimed along */
    s16 turn_b;                          /* 0x66 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    s16 impact_flag;                     /* 0x7C: When set the shot bursts */
    u8 x7E[0x80 - 0x7E];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    u32 sprite_word;                     /* 0x88: First sprite setting word */
    s32 sprite_color;                    /* 0x8C: Color word of the sprite */
    u16 sprite_x;                        /* 0x90: X of the sprite */
    u16 sprite_y;                        /* 0x92: Y of the sprite */
    u16 sprite_z;                        /* 0x94: Z of the sprite */
    u8 sprite_scale_x;                   /* 0x96: Horizontal size of the sprite */
    u8 sprite_scale_y;                   /* 0x97: Vertical size of the sprite */
    u16 hit_radius;                      /* 0x98: Radius of the attack capsule */
    u8 x9A[0xA4 - 0x9A];
    s16 aim_direction[3];                /* 0xA4: Unit direction of the aim */
    u8 xAA[0xC4 - 0xAA];
    s32 hit_word;                        /* 0xC4: Hit word of the attack capsule */
    s32 hit_word_second;                 /* 0xC8: Second word of the hit reply */
} WEAPON3_WORK;

typedef struct WEAPON4_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;                  /* 0x8 */
    s8 turn_count;                       /* 0xB: Counts down each frame to turn the arm part */
    s8 owner_id;                         /* 0xC: Id of the object the drill is fitted to */
    s8 homing_slot;                      /* 0xD: Homing slot given back on the first frame */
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
    u8 x84[0xC4 - 0x84];
    s32 hit_word;                        /* 0xC4: Reply of the hit capsule */
    s32 hit_word_second;                 /* 0xC8: Second word of the hit reply */
} WEAPON4_WORK;

typedef struct WEAPON5_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    s8 owner;                            /* 0xC: 0 for the player's shot and it picks the hit mask */
    s8 fuse_timer;                       /* 0xD: Frames counted by the fuse */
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
    u16 aim_yaw;                         /* 0x64: Heading the shot is thrown along */
    s16 turn_b;                          /* 0x66 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    s16 solid_hit;                       /* 0x7C: Set when the shot touches a solid object */
    u8 x7E[0x80 - 0x7E];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    s32 sprite_texture;                  /* 0x88: Texture word of the sprite */
    s32 sprite_color;                    /* 0x8C: Colour word of the sprite */
    s16 draw_x;                          /* 0x90: X of the position the sprite is drawn at */
    s16 draw_y;                          /* 0x92: Y of the position the sprite is drawn at */
    s16 draw_z;                          /* 0x94: Z of the position the sprite is drawn at */
    u8 sprite_u;                         /* 0x96: Texture column of the sprite */
    u8 sprite_v;                         /* 0x97: Texture row of the sprite */
    s16 sprite_size;                     /* 0x98: Size of the sprite */
    u8 x9A[0x9C - 0x9A];
    s32 unk_9C;                          /* 0x9C: set to 0 on a hit; nothing found that reads it */
    u8 xA0[0xC4 - 0xA0];
    s32 hit_word;                        /* 0xC4: Word filled by the shot's attack */
    s32 hit_word_second;                 /* 0xC8: Second word of the hit reply */
} WEAPON5_WORK;

typedef struct WEAPON6_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;                  /* 0x8 */
    u8 age;                              /* 0xB: Frames since the shot was set up */
    s8 owner_flag;                       /* 0xC: Owner byte that picks the hit mask */
    s8 homing_slot;                      /* 0xD: Homing slot given back on firing */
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
    s16 aim_yaw;                         /* 0x64: Yaw the shot is fired along */
    s16 turn_b;                          /* 0x66 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    s16 hit_flag;                        /* 0x7C: Not zero makes the shot burst */
    u8 x7E[0x80 - 0x7E];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0x88 - 0x84];
    s32 sprite_texture;                  /* 0x88: Texture word of the sprite */
    s32 sprite_color;                    /* 0x8C: Colour word of the sprite */
    s16 sprite_x;                        /* 0x90: X of the sprite */
    s16 sprite_y;                        /* 0x92: Y of the sprite */
    s16 sprite_z;                        /* 0x94: Z of the sprite */
    u8 sprite_u;                         /* 0x96: U of the sprite picture */
    u8 sprite_v;                         /* 0x97: V of the sprite picture */
    s16 sprite_size;                     /* 0x98: Size of the sprite */
    u8 x9A[0xA4 - 0x9A];
    s16 aim_direction[3];                /* 0xA4: Direction of flight set at init */
    u8 xAA[0xC4 - 0xAA];
    s32 hit_word;                        /* 0xC4: Hit reply cleared at init */
    s32 hit_word_second;                 /* 0xC8: Second word of the hit reply */
} WEAPON6_WORK;

typedef struct WEAPON7_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;                  /* 0x8 */
    u8 age;                              /* 0xB: Frames counted up each frame */
    s8 owner_id;                         /* 0xC: Id of the object the arm is fitted to */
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
} WEAPON7_WORK;

typedef struct WEAPON8_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;                  /* 0x8 */
    u8 life_timer;                       /* 0xB: Frames left to live */
    s8 alt_hit_group;                    /* 0xC: Non zero picks the other hit group */
    s8 homing_slot;                      /* 0xD: Homing slot held by the shot */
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
    u16 aim_yaw;                         /* 0x64: Yaw the shot is fired along */
    s16 turn_b;                          /* 0x66 */
    u8 x68[0x6E - 0x68];
    s16 life;                            /* 0x6E */
    u8 x70[0x74 - 0x70];
    s8 airborne;                         /* 0x74 */
    u8 x75[0x78 - 0x75];
    void *body_box;                      /* 0x78 */
    s16 solid_touch;                     /* 0x7C: Non zero makes the shot blow up */
    u8 x7E[0x80 - 0x7E];
    u32 player_dist;                     /* 0x80 */
    u8 x84[0xAC - 0x84];
    s16 draw_x;                          /* 0xAC: X position the model is drawn at */
    s16 draw_y;                          /* 0xAE: Y position the model is drawn at */
    s16 draw_z;                          /* 0xB0: Z position the model is drawn at */
    u8 xB2[0xB4 - 0xB2];
    s32 model_color;                     /* 0xB4: Colour word of the model */
    u8 xB8[0xBC - 0xB8];
    s16 target_x;                        /* 0xBC: X of the homing aim point */
    s16 target_y;                        /* 0xBE: Y of the homing aim point */
    s16 target_z;                        /* 0xC0: Z of the homing aim point */
    u8 xC2[0xC4 - 0xC2];
    s32 hit_word;                        /* 0xC4: Reply of the hit capsule */
    s32 hit_word_second;                 /* 0xC8: Second word of the hit reply */
    u8 xCC[0xD4 - 0xCC];
    s16 trail_1[4];                      /* 0xD4: Position one frame back */
    s16 trail_2[4];                      /* 0xDC: Position two frames back */
    s16 trail_3[4];                      /* 0xE4: Position three frames back */
    s16 trail_4[4];                      /* 0xEC: Position four frames back */
} WEAPON8_WORK;

typedef struct WEAPON9_STATE {
    s32 model_matrix[8];                 /* 0x8C: Matrix of the model */
    s16 draw_x;                          /* 0xAC: Copy of the X position kept beside the model */
    s16 draw_y;                          /* 0xAE: Copy of the Y position kept beside the model */
    s16 draw_z;                          /* 0xB0: Copy of the Z position kept beside the model */
    u8 xB2[0xB4 - 0xB2];
    s32 model_color;                     /* 0xB4: Colour word of the model */
    u8 xB8[0xBC - 0xB8];
    s32 hit_word;                        /* 0xBC: First of the four hit words */
    s32 hit_word_second;                 /* 0xC0: Second of the four hit words */
    s32 hit_word_third;                  /* 0xC4: Third of the four hit words */
    s32 hit_word_fourth;                 /* 0xC8: Fourth of the four hit words */
} WEAPON9_STATE;

typedef struct WEAPON9_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 owner_id;                         /* 0xC: Id of the shot that spawned this part */
    u8 xD;                               /* 0xD */
    s8 fade_timer;                       /* 0xE: Frames left of the fade of the flying piece */
    s8 life_timer;                       /* 0xF: Frames left before the part ends */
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
    u8 x84[0x8C - 0x84];
    WEAPON9_STATE state;                 /* 0x8C */
} WEAPON9_WORK;

typedef struct WEAPON9_SPRITE_STATE {
    s32 sprite_color;                    /* 0x8C: Colour word of the sprite */
    s16 sprite_x;                        /* 0x90: X of the sprite */
    s16 sprite_y;                        /* 0x92: Y of the sprite */
    s16 sprite_z;                        /* 0x94: Z of the sprite */
    u8 sprite_u;                         /* 0x96: Texture column of the sprite */
    u8 sprite_v;                         /* 0x97: Texture row of the sprite */
    s16 sprite_size;                     /* 0x98: Size of the sprite */
    s16 unk_9A;                          /* 0x9A: set to 0xB at the start; nothing found that reads it */
    u8 x9C[0xAC - 0x9C];
    s16 draw_x;                          /* 0xAC: Copy of the X position kept beside the model */
    s16 draw_y;                          /* 0xAE: Copy of the Y position kept beside the model */
    s16 draw_z;                          /* 0xB0: Copy of the Z position kept beside the model */
    u8 xB2[0xB4 - 0xB2];
    s32 model_color;                     /* 0xB4: Colour word of the model */
    u8 xB8[0xBC - 0xB8];
    s32 hit_word;                        /* 0xBC: First of the four hit words */
    s32 hit_word_second;                 /* 0xC0: Second of the four hit words */
    s32 hit_word_third;                  /* 0xC4: Third of the four hit words */
    s32 hit_word_fourth;                 /* 0xC8: Fourth of the four hit words */
} WEAPON9_SPRITE_STATE;

typedef struct WEAPON9_SPRITE_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 owner_id;                         /* 0xC: Id of the shot that spawned this part */
    s8 frame_no;                         /* 0xD: Number of the frame byte pair */
    s8 fade_timer;                       /* 0xE: Frames left of the fade of the flying piece */
    s8 life_timer;                       /* 0xF: Frames left before the part ends */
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
    s32 sprite_texture;                  /* 0x88: Texture word of the sprite */
    WEAPON9_SPRITE_STATE state;          /* 0x8C */
} WEAPON9_SPRITE_WORK;

#endif

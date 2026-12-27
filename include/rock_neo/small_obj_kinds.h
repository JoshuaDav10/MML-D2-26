#ifndef ROCK_NEO_SMALL_OBJ_KINDS_H
#define ROCK_NEO_SMALL_OBJ_KINDS_H

#include "types.h"

/* One record for each kind of small obj, where its own bytes are known. The shared
 * fields are those of obj_work.h; numbered bytes are not understood, or mean
 * more than one thing. The same list is in names/fields/kinds.csv. */

typedef struct SMALL_OBJ00_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    u8 *zone_list;                       /* 0x14: Zone list of this stage and area */
    s32 rotation[5];                     /* 0x18 */
    u8 x2C[0x38 - 0x2C];
    s16 x, y, z, param;                  /* 0x38 */
    s32 color;                           /* 0x40 */
} SMALL_OBJ00_WORK;

typedef struct SMALL_OBJ01_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;                  /* 0x8 */
    u8 door_timer;                       /* 0xB: Frames left of the door opening or closing */
    s8 quarter_turns;                    /* 0xC: Facing of the door in quarter turns */
    s8 door_no;                          /* 0xD: Number of the door used for its story flag */
    u8 xE, xF;                           /* 0xE */
    void *examine_box;                   /* 0x10 */
    u8 x14[0x18 - 0x14];
    s32 rotation[5];                     /* 0x18 */
    s32 shut_model;                      /* 0x2C: Map block model while the door is shut */
    s32 open_model;                      /* 0x30: Map block model while the door is open */
    u8 x34[0x38 - 0x34];
    s16 x, y, z, param;                  /* 0x38 */
    s32 color;                           /* 0x40 */
    s32 map_cell;                        /* 0x44: Map block the door stands on */
} SMALL_OBJ01_WORK;

typedef struct SMALL_OBJ03_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC;                               /* 0xC */
    u8 frame_count;                      /* 0xD: Frames counted by the face and push steps */
    u8 face_cell;                        /* 0xE: Present face texture cell */
    u8 xF;                               /* 0xF */
    void *examine_box;                   /* 0x10 */
    s32 model;                           /* 0x14: Model whose faces are retextured */
    s32 rotation[5];                     /* 0x18 */
    s32 matrix_x;                        /* 0x2C: Translation of the matrix on x */
    s32 matrix_y;                        /* 0x30: Translation of the matrix on y */
    s32 matrix_z;                        /* 0x34: Translation of the matrix on z */
    s16 x, y, z, param;                  /* 0x38 */
    s32 color;                           /* 0x40 */
} SMALL_OBJ03_WORK;

typedef struct SMALL_OBJ05_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    s8 swell_timer;                      /* 0xC: Frame count of the flash and swell while breaking */
    u8 xD, xE, xF;                       /* 0xD */
    void *examine_box;                   /* 0x10 */
    u8 x14[0x18 - 0x14];
    s32 rotation[5];                     /* 0x18 */
    u16 work_flags;                      /* 0x2C: Work flags of the container */
    u8 x2E[0x30 - 0x2E];
    s32 hit_word;                        /* 0x30: Hit word with damage in the low 24 bits */
    u8 x34[0x38 - 0x34];
    s16 x, y, z, param;                  /* 0x38 */
    s32 color;                           /* 0x40 */
    s16 box_life;                        /* 0x44: Life of the container */
    s16 story_flag;                      /* 0x46: Story flag set when the container breaks */
} SMALL_OBJ05_WORK;

typedef struct SMALL_OBJ08_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4;                               /* 0x4 */
    u8 signal_no;                        /* 0x5: Which signal it is and so its colour and story flag */
    u8 enable, x7, mode, act;            /* 0x6 */
    u8 step;                             /* 0xA */
    u8 timer;                            /* 0xB: Frame counter for fades and waits and sounds */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    u8 *model;                           /* 0x14: Model whose faces and points are changed */
    s32 rotation[5];                     /* 0x18 */
    u8 x2C[0x38 - 0x2C];
    s16 x, y, z, param;                  /* 0x38 */
    s32 color;                           /* 0x40 */
    s32 map_cell;                        /* 0x44: Map block that has its model swapped */
    s32 sound_timer;                     /* 0x48: Frames counted toward the next repeat of the sound */
} SMALL_OBJ08_WORK;

typedef struct SMALL_OBJ0B_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;                  /* 0x8 */
    u8 shrink_timer;                     /* 0xB: Frames left of the shrinking */
    s8 quarter_turns;                    /* 0xC: Number of quarter turns about Y */
    u8 xD, xE, xF;                       /* 0xD */
    void *examine_box;                   /* 0x10 */
    u8 *model_data;                      /* 0x14: Model whose faces are looked up */
    s32 rotation[5];                     /* 0x18 */
    u8 x2C[0x38 - 0x2C];
    s16 x, y, z, param;                  /* 0x38 */
    s32 color;                           /* 0x40 */
    u8 *first_face;                      /* 0x44: First quad of the model */
} SMALL_OBJ0B_WORK;

typedef struct SMALL_OBJ13_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE;                       /* 0xC */
    u8 patroller_bits;                   /* 0xF: Bit mask of the members picked to patrol */
    void *examine_box;                   /* 0x10 */
    u8 x14[0x18 - 0x14];
    s32 rotation[5];                     /* 0x18 */
    u8 x2C[0x38 - 0x2C];
    s16 x, y, z, param;                  /* 0x38 */
    s32 color;                           /* 0x40 */
} SMALL_OBJ13_WORK;

typedef struct SMALL_OBJ16_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC;                               /* 0xC */
    u8 has_second;                       /* 0xD: Set when a second object was made */
    u8 xE, xF;                           /* 0xE */
    void *examine_box;                   /* 0x10 */
    u8 x14[0x18 - 0x14];
    s32 rotation[5];                     /* 0x18 */
    s32 translate_x;                     /* 0x2C: X translation of the matrix */
    s32 translate_y;                     /* 0x30: Y translation of the matrix */
    s32 translate_z;                     /* 0x34: Z translation of the matrix */
    s16 x, y, z, param;                  /* 0x38 */
    s32 color;                           /* 0x40 */
    u8 x44[0x48 - 0x44];
    u8 *second;                          /* 0x48: Second object made at init */
    s32 spin_angle;                      /* 0x4C: Angle of the spin about the vertical */
} SMALL_OBJ16_WORK;

typedef struct SMALL_OBJ18_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;                  /* 0x8 */
    u8 message_no;                       /* 0xB: Message shown when the machine cannot be used */
    u8 state_bits;                       /* 0xC: Bits for sold out and broken and to be freed and struck with the sign bit */
    s8 machine_no;                       /* 0xD: Number of the machine used for its story flags */
    u8 xE, xF;                           /* 0xE */
    void *examine_box;                   /* 0x10 */
    u8 x14[0x18 - 0x14];
    s32 rotation[5];                     /* 0x18 */
    u8 x2C[0x38 - 0x2C];
    s16 x, y, z, param;                  /* 0x38 */
    s32 color;                           /* 0x40 */
    u8 x44[0x48 - 0x44];
    s32 hit_word;                        /* 0x48: Hit word of the hit sphere */
} SMALL_OBJ18_WORK;

typedef struct SMALL_OBJ19_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    s8 taken_flag_no;                    /* 0xC: Added to 0x400 to make the flag that marks the contents taken */
    s8 contents;                         /* 0xD: 0 message, 1 nothing, top bit zenny, else an item */
    s8 contents_no;                      /* 0xE: Message or item number of the contents */
    s8 yaw_steps;                        /* 0xF: Yaw in steps of 64 angle units that the container turns to */
    void *examine_box;                   /* 0x10 */
    u8 x14[0x18 - 0x14];
    s32 rotation[5];                     /* 0x18 */
    u8 x2C[0x38 - 0x2C];
    s16 x, y, z, param;                  /* 0x38 */
    s32 color;                           /* 0x40 */
    u8 x44[0x48 - 0x44];
    s32 hit_word;                        /* 0x48: Hit words of the container's hit sphere */
} SMALL_OBJ19_WORK;

typedef struct SMALL_OBJ1C_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    s8 flag_no;                          /* 0xC: Story flag number added to 0x400 */
    s8 contents;                         /* 0xD: What it gives */
    s8 amount;                           /* 0xE: Message or item number or low byte of the money */
    s8 quarter_turns;                    /* 0xF: Facing in quarter turns */
    void *examine_box;                   /* 0x10 */
    u8 x14[0x18 - 0x14];
    s32 rotation[5];                     /* 0x18 */
    u8 x2C[0x38 - 0x2C];
    s16 x, y, z, param;                  /* 0x38 */
    s32 color;                           /* 0x40 */
    s32 need_flag;                       /* 0x44: Story flag the contents need or 0 */
    s32 hit_word;                        /* 0x48: Reply of the hit sphere */
} SMALL_OBJ1C_WORK;

typedef struct SMALL_OBJ26_STATE {
    u8 x48[0x4A - 0x48];
    s16 height_scale;                    /* 0x4A: Height scale with 0x1000 as full */
    s16 turn_y;                          /* 0x4C: Angle about Y */
    s16 turn_z;                          /* 0x4E: Angle about Z */
} SMALL_OBJ26_STATE;

typedef struct SMALL_OBJ26_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    u8 x14[0x18 - 0x14];
    s32 rotation[5];                     /* 0x18 */
    u8 x2C[0x38 - 0x2C];
    s16 x, y, z, param;                  /* 0x38 */
    s32 color;                           /* 0x40 */
    u8 x44[0x48 - 0x44];
    SMALL_OBJ26_STATE state;             /* 0x48 */
} SMALL_OBJ26_WORK;

typedef struct SMALL_OBJ28_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    s32 sprite_texture;                  /* 0x14: Texture word of the sprite */
    s32 rotation[5];                     /* 0x18 */
    s32 matrix_x;                        /* 0x2C: Translation of the matrix on x */
    s32 matrix_y;                        /* 0x30: Translation of the matrix on y */
    s32 matrix_z;                        /* 0x34: Translation of the matrix on z */
    s16 x, y, z, param;                  /* 0x38 */
    s32 color;                           /* 0x40 */
    u8 x44[0x48 - 0x44];
    s32 hit_word;                        /* 0x48: Hit word of its sphere */
} SMALL_OBJ28_WORK;

typedef struct SMALL_OBJ2C_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    u8 x14[0x18 - 0x14];
    s32 rotation[5];                     /* 0x18 */
    s32 flag_numbers[3];                 /* 0x2C: Three story flag numbers */
    s16 x, y, z, param;                  /* 0x38 */
    s32 color;                           /* 0x40 */
} SMALL_OBJ2C_WORK;

typedef struct SMALL_OBJ2D_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4;                               /* 0x4 */
    u8 options;                          /* 0x5: Placement option byte read differently by each variant */
    u8 enable, x7, mode, act;            /* 0x6 */
    u8 step, xB, xC;                     /* 0xA */
    u8 timer;                            /* 0xD: Frames left of the wait or the lift rise */
    s8 lift_speed;                       /* 0xE: Height the lift moves each frame */
    u8 xF;                               /* 0xF */
    void *examine_box;                   /* 0x10 */
    u8 x14[0x18 - 0x14];
    s32 rotation[5];                     /* 0x18 */
    u8 x2C[0x32 - 0x2C];
    s16 angle_y;                         /* 0x32: Turn about the Y axis */
    u16 angle_z;                         /* 0x34: Turn about the Z axis */
    u8 x36[0x38 - 0x36];
    s16 x, y, z, param;                  /* 0x38 */
    s32 color;                           /* 0x40 */
} SMALL_OBJ2D_WORK;

typedef struct SMALL_OBJ2F_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;                  /* 0x8 */
    u8 door_count;                       /* 0xB: Frames left of opening or closing */
    s8 quarter_turns;                    /* 0xC: Turn of the door in quarter turns */
    u8 xD, xE, xF;                       /* 0xD */
    void *examine_box;                   /* 0x10 */
    u8 x14[0x18 - 0x14];
    s32 rotation[5];                     /* 0x18 */
    s32 shut_model;                      /* 0x2C: Map block model from before the door opened */
    s32 open_model;                      /* 0x30: Model the map block gets once the door is open */
    u8 x34[0x38 - 0x34];
    s16 x, y, z, param;                  /* 0x38 */
    s32 color;                           /* 0x40 */
    s32 map_block;                       /* 0x44: Map block number of the door */
} SMALL_OBJ2F_WORK;

typedef struct SMALL_OBJ32_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;                  /* 0x8 */
    u8 result_step;                      /* 0xB: Step of the result action */
    s8 gate_count;                       /* 0xC: Number of gates passed */
    s8 clock_stop;                       /* 0xD: Frames the race clock stays stopped */
    s8 menu_no;                          /* 0xE: Which course menu message is asked */
    s8 course;                           /* 0xF: Chosen course 0 to 2 */
    void *examine_box;                   /* 0x10 */
    s16 player_x;                        /* 0x14: X of the player this frame */
    s16 player_y;                        /* 0x16: Y of the player this frame */
    s32 rotation[5];                     /* 0x18 */
    u8 x2C[0x38 - 0x2C];
    s16 x, y, z, param;                  /* 0x38 */
    s32 color;                           /* 0x40 */
    u8 x44[0x48 - 0x44];
    s32 run_time;                        /* 0x48: Run time in frames */
} SMALL_OBJ32_WORK;

typedef struct SMALL_OBJ36_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC;                               /* 0xC */
    s8 turned;                           /* 0xD: Set when the door half is turned half round */
    s8 door_width;                       /* 0xE: Width of the door with 0x20 as full */
    s8 see_through_test;                 /* 0xF: Set to dim the door while the player is behind it */
    void *examine_box;                   /* 0x10 */
    u8 x14[0x18 - 0x14];
    s32 rotation[5];                     /* 0x18 */
    u8 x2C[0x38 - 0x2C];
    s16 x, y, z, param;                  /* 0x38 */
    s32 color;                           /* 0x40 */
    u8 *other_half;                      /* 0x44: The other half of the door */
} SMALL_OBJ36_WORK;

typedef struct SMALL_OBJ37_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    s8 door_role;                        /* 0xC: Event door or second half or still door */
    s8 half_turned;                      /* 0xD: Set when the door half is turned half round */
    u8 door_width;                       /* 0xE: Width of the door half and 0 hides the second half */
    u8 xF;                               /* 0xF */
    void *examine_box;                   /* 0x10 */
    u8 x14[0x18 - 0x14];
    s32 rotation[5];                     /* 0x18 */
    u8 x2C[0x38 - 0x2C];
    s16 x, y, z, param;                  /* 0x38 */
    s32 color;                           /* 0x40 */
    u8 *partner;                         /* 0x44: The other half or piece */
    s32 spin_angle;                      /* 0x48: Angle about Y of the spinning pieces */
} SMALL_OBJ37_WORK;

#endif

#ifndef ROCK_NEO_EVE_WORK_KINDS_H
#define ROCK_NEO_EVE_WORK_KINDS_H

#include "types.h"

/* One record for each kind of eve work, where its own bytes are known. The shared
 * fields are those of obj_work.h; numbered bytes are not understood, or mean
 * more than one thing. The same list is in names/fields/kinds.csv. */

typedef struct EVE_WORK01_OBJ_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;                  /* 0x8 */
    u8 cycle_frame;                      /* 0xB: Frame counter that wraps at 16 */
    s32 scroll;                          /* 0xC: Texture scroll with 12 fraction bits */
    void *examine_box;                   /* 0x10 */
    s32 unk_14;                            /* 0x14: set to 0 at the start; nothing found that reads it */
    s32 model_address[3];                /* 0x18: Addresses of the three models */
} EVE_WORK01_OBJ_WORK;

typedef struct EVE_WORK03_OBJ_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    s8 step_duration;                    /* 0xC: Length of the current palette step */
    s8 step_timer;                       /* 0xD: Frames on the current palette step */
    u8 xE, xF;                           /* 0xE */
    void *examine_box;                   /* 0x10 */
    u8 x14[0x1C - 0x14];
    u8 *first_step;                      /* 0x1C: Start of the palette step list */
    u8 *current_step;                    /* 0x20: Current palette step */
} EVE_WORK03_OBJ_WORK;

typedef struct EVE_WORK06_OBJ_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    s8 frame_count;                      /* 0xC: Frames on the present step */
    s8 strip_step;                       /* 0xD: Step of the texture strip */
    u8 xE;                               /* 0xE */
    s8 is_copy;                          /* 0xF: 0 for the spawner and 1 for an animating copy */
    void *examine_box;                   /* 0x10 */
    u8 x14[0x1C - 0x14];
    s32 model;                           /* 0x1C: Model whose quads are rewritten */
} EVE_WORK06_OBJ_WORK;

typedef struct EVE_WORK07_OBJ_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    u8 x14[0x1C - 0x14];
    u8 *model;                           /* 0x1C: Model whose texture scrolls */
} EVE_WORK07_OBJ_WORK;

typedef struct EVE_WORK08_OBJ_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    u8 x14[0x1C - 0x14];
    u8 *small_obj;                       /* 0x1C: Small object it spawned */
} EVE_WORK08_OBJ_WORK;

typedef struct EVE_WORK09_OBJ_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;                  /* 0x8 */
    u8 sound_step;                       /* 0xB: Step of the music change */
    u8 line_index;                       /* 0xC: Index of the next boundary line or wave */
    u8 xD, xE, xF;                       /* 0xD */
    void *examine_box;                   /* 0x10 */
    u8 x14[0x1C - 0x14];
    u32 timer;                           /* 0x1C: Frame count */
} EVE_WORK09_OBJ_WORK;

typedef struct EVE_WORK0A_OBJ_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step;                  /* 0x8 */
    u8 life_message_step;                /* 0xB: Which low life message comes next */
    u8 gone_mask;                        /* 0xC: One bit for each squad member that is gone */
    u8 xD, xE, xF;                       /* 0xD */
    void *examine_box;                   /* 0x10 */
    u8 x14[0x1C - 0x14];
    s32 wait_timer;                      /* 0x1C: Frame counter before the fight ends */
} EVE_WORK0A_OBJ_WORK;

typedef struct EVE_WORK0D_OBJ_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    u8 x14[0x1C - 0x14];
    u32 timer;                           /* 0x1C: Frames of the fade */
} EVE_WORK0D_OBJ_WORK;

typedef struct EVE_WORK0F_OBJ_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    u8 tex_step[5];                      /* 0x14: Current step of each texture animation */
    u8 tex_wait[5];                      /* 0x19: Frames left on each step */
    u8 x1E[0x20 - 0x1E];
    u8 *model;                           /* 0x20: Model whose texture animates */
} EVE_WORK0F_OBJ_WORK;

typedef struct EVE_WORK10_OBJ_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    s8 anim_script;                      /* 0xC: Number of the texture animation script */
    s8 anim_index;                       /* 0xD: Position in the texture animation script */
    s8 anim_timer;                       /* 0xE: Frames left of the current animation step */
    u8 xF;                               /* 0xF */
    void *examine_box;                   /* 0x10 */
    u8 x14[0x20 - 0x14];
    u8 *model;                           /* 0x20: Model whose quad is animated */
} EVE_WORK10_OBJ_WORK;

typedef struct EVE_WORK11_OBJ_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 tex_step_1;                       /* 0xC: Current step of the first texture animation */
    u8 tex_step_2;                       /* 0xD: Current step of the second texture animation */
    u8 tex_step_3;                       /* 0xE: Current step of the third texture animation */
    u8 tex_step_4;                       /* 0xF: Current step of the fourth texture animation */
    void *examine_box;                   /* 0x10 */
    u8 tex_wait_4;                       /* 0x14: Wait value of the fourth texture animation */
    u8 tex_wait_5;                       /* 0x15: Wait value of the fifth texture animation */
    u8 x16[0x1C - 0x16];
    u8 *model_1;                         /* 0x1C: First model found at set up */
    u8 *model_2;                         /* 0x20: Second model found at set up */
} EVE_WORK11_OBJ_WORK;

typedef struct EVE_WORK11_TEX_OBJ_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 tex_step_1;                       /* 0xC: Current step of the first texture animation */
    u8 tex_step_2;                       /* 0xD: Current step of the second texture animation */
    u8 tex_step_3;                       /* 0xE: Current step of the third texture animation */
    u8 tex_step_4;                       /* 0xF: Current step of the fourth texture animation */
    u8 tex_step_5;                       /* 0x10: Current step of the fifth texture animation */
    u8 tex_wait_1;                       /* 0x11: Wait value of the first texture animation */
    u8 tex_wait_2;                       /* 0x12: Wait value of the second texture animation */
    u8 tex_wait_3;                       /* 0x13: Wait value of the third texture animation */
    u8 tex_wait_4;                       /* 0x14: Wait value of the fourth texture animation */
    u8 tex_wait_5;                       /* 0x15: Wait value of the fifth texture animation */
    u8 x16[0x1C - 0x16];
    u8 *model_1;                         /* 0x1C: First model found at set up */
    u8 *model_2;                         /* 0x20: Second model found at set up */
} EVE_WORK11_TEX_OBJ_WORK;

typedef struct EVE_WORK12_OBJ_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    u8 tex_step[2];                      /* 0x14: Current step of each texture animation */
    u8 tex_wait[2];                      /* 0x16: Frames left on each step */
    u8 unk_18, unk_19, unk_1A;           /* 0x18: written at set up; only the set up reads them */
    u8 x1B[0x1C - 0x1B];
    u8 *model;                           /* 0x1C: Model whose texture animates */
} EVE_WORK12_OBJ_WORK;

typedef struct EVE_WORK13_OBJ_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    s8 box_no;                           /* 0xC: Box the player is in or -1 */
    u8 xD, xE, xF;                       /* 0xD */
    void *examine_box;                   /* 0x10 */
    s16 player_cell_x;                   /* 0x14: Map cell of the player on x */
    u8 x16[0x18 - 0x16];
    s16 player_cell_z;                   /* 0x18: Map cell of the player on z */
} EVE_WORK13_OBJ_WORK;

typedef struct EVE_WORK15_OBJ_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 clip_no;                          /* 0xC: Number of the XA clip to play */
    u8 xD, xE, xF;                       /* 0xD */
    void *examine_box;                   /* 0x10 */
} EVE_WORK15_OBJ_WORK;

typedef struct EVE_WORK16_OBJ_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    u8 xC, xD, xE, xF;                   /* 0xC */
    void *examine_box;                   /* 0x10 */
    u8 x14[0x1C - 0x14];
    u8 *scene_object;                    /* 0x1C: Object spawned from its list entry */
} EVE_WORK16_OBJ_WORK;

typedef struct EVE_WORK17_OBJ_WORK {
    u8 flags, id, kind, variant;         /* 0x0 */
    u8 x4, x5, enable, x7;               /* 0x4 */
    u8 mode, act, step, xB;              /* 0x8 */
    s8 zone_no;                          /* 0xC: Zone that passed its check or -1 */
    s8 skip_zone_check;                  /* 0xD: Skips looking again for the player in the zone when 1 */
    u8 xE, xF;                           /* 0xE */
    void *examine_box;                   /* 0x10 */
    s16 player_cell_x;                   /* 0x14: Map cell of the player on x */
    u8 x16[0x18 - 0x16];
    s16 player_cell_z;                   /* 0x18: Map cell of the player on z */
} EVE_WORK17_OBJ_WORK;

#endif

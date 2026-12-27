#ifndef ROCK_NEO_EVE_WORK_KINDS_H
#define ROCK_NEO_EVE_WORK_KINDS_H

#include "types.h"

/* One record for each kind of eve work, where its own bytes are known. The shared
 * fields are those of obj_work.h; numbered bytes are not understood, or mean
 * more than one thing. The same list is in names/fields/kinds.csv. */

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

#endif

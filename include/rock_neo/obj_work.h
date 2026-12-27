#ifndef ROCK_NEO_OBJ_WORK_H
#define ROCK_NEO_OBJ_WORK_H

#include "types.h"

/* Shared view of actor work. The full record size and the meanings of
 * the unlabelled bytes depend on the object kind. Model and animation fields
 * describe actors that use the ordinary model and animation system. */
typedef struct OBJ_WORK {
    u8 flags, id, kind, variant;
    u8 x4, x5, x6, x7;
    u8 mode, act, step, xB;
    u8 xC, xD, xE, xF;
    void *examine_box;               /* 0x10 */
    s16 x, y, z, x1A;                  /* 0x14 */
    s32 x_fixed, y_fixed, z_fixed;   /* 0x1C: 16.16 position */
    u8 x28[0x54 - 0x28];
    s16 pitch, heading, roll;       /* 0x54: rotation */
    u8 x5A[0x78 - 0x5A];
    void *body_box;                  /* 0x78 */
    u8 x7C[0x88 - 0x7C];
    void *model;                    /* 0x88: model data */
    u8 x8C[0x98 - 0x8C];
    u8 *anim_step;                  /* 0x98: current animation step */
    u8 x9C[0xAC - 0x9C];
    u8 anim_no;                     /* 0xAC */
    u8 xAD[0x158 - 0xAD];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
} OBJ_WORK;

#endif

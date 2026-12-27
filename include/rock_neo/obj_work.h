#ifndef ROCK_NEO_OBJ_WORK_H
#define ROCK_NEO_OBJ_WORK_H

#include "types.h"

/* Shared view of object work through the fields used by ST01. The full
 * record size and the meanings of the unlabelled bytes depend on the kind. */
typedef struct OBJ_WORK {
    u8 flags, id, kind, variant;
    u8 x4, x5, x6, x7;
    u8 mode, act, step, xB;
    u8 xC, xD, xE, xF;
    void *examine_box;               /* 0x10 */
    s16 x, y, z, x1A;                  /* 0x14 */
    u8 x1C[0x56 - 0x1C];
    s16 heading;                    /* 0x56 */
    u8 x58[0x78 - 0x58];
    void *body_box;                  /* 0x78 */
    u8 x7C[0x158 - 0x7C];
    s16 scale_x, scale_y, scale_z, color; /* 0x158 */
} OBJ_WORK;

#endif

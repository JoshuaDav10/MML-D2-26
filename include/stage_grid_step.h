#ifndef STAGE_GRID_STEP_H
#define STAGE_GRID_STEP_H

#include "types.h"
typedef struct {
    u8 *data;       /* 0x00 */
    u8 pad04[8];
    u8 heading;     /* 0x0C */
    u8 pad0D;
    u8 index;       /* 0x0E */
    u8 flags;       /* 0x0F */
    u8 pad10[2];
    u16 distance;   /* 0x12 */
    s16 limit;      /* 0x14 */
    u16 x;          /* 0x16 */
    u16 z;          /* 0x18 */
} GridStep;

#endif

#ifndef STAGE_HOP_DEBRIS_H
#define STAGE_HOP_DEBRIS_H

#include "types.h"
typedef struct {
    u16 flags;      /* 0x00 */
    u16 random;     /* 0x02 */
    u16 timer;      /* 0x04 */
    u16 bounces;    /* 0x06 */
    u16 unk08;      /* 0x08 */
} HopDebris;

#endif

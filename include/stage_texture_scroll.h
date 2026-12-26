#ifndef STAGE_TEXTURE_SCROLL_H
#define STAGE_TEXTURE_SCROLL_H

#include "types.h"
typedef struct {
    s16 bigX, bigY, smallX, smallY;
    u8 speed, pad9;
    u16 flag;
} ScrollEntry;
typedef struct {
    s16 x, y, w, h;
} ScrollRect;
typedef struct {
    u32 tag, code[5];
} ScrollMovePrim;
/* Link a primitive in at the head of a drawing list. */
#define SCROLL_ADD_PRIM(ot, p) \
    (((ScrollTag *)(p))->addr = ((ScrollTag *)(ot))->addr, \
     ((ScrollTag *)(ot))->addr = (u32)(p))
typedef struct {
    unsigned addr : 24;
    unsigned len : 8;
} ScrollTag;

#endif

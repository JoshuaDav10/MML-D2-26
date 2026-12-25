#ifndef STAGE_PALETTE_ANIM_H
#define STAGE_PALETTE_ANIM_H

#include "types.h"

/* One animation step. The palette index is stored low byte first. A negative
 * next value ends the animation (-1) or jumps to the step in its low bits. */
typedef struct {
    u8 paletteLow, paletteHigh;
    u8 duration;
    s8 next;
} PaletteStep;

typedef struct {
    u8 pad0[3];
    u8 kind;
    u8 pad4[0xC - 4];
    s8 duration, timer;
    u8 padE[0x14 - 0xE];
    u16 *from, *to;
    PaletteStep *steps, *step;
} PaletteAnim;

#endif

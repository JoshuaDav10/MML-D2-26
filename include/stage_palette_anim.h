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

/* Palette range an animation writes to, and whether it blends between steps. */
typedef struct {
    u16 first, count, blend;
} PaletteTarget;

extern u16 Palette_buf[];
void func_800176DC(void *, void *, u32);

/* Write the current colors of a palette animation, either blended between two
 * steps or copied when a step starts. */
static inline void writePalette(PaletteAnim *anim, s32 first, u16 blend, s32 count) {
    s32 i;
    s32 unused[4]; /* Never used, but the original stack frame has room for it. */

    if (blend) {
        for (i = 0; i < count; i++) {
            s32 from = anim->from[i];
            s32 to = anim->to[i];
            s32 red = from & 0x1F;
            s32 green = (from & 0x3E0) >> 5;
            s32 blue = (from & 0x7C00) >> 10;
            s32 redStep = ((to & 0x1F) - red) * anim->timer / anim->duration;
            s32 greenStep = (((to & 0x3E0) >> 5) - green) * anim->timer / anim->duration;
            s32 blueStep = (((to & 0x7C00) >> 10) - blue) * anim->timer / anim->duration;

            red += redStep;
            green += greenStep;
            blue += blueStep;
            Palette_buf[first + i] = red | (green << 5 | 0x8000) | (blue << 10);
        }
    } else if (anim->timer == 0) {
        func_800176DC(anim->from, &Palette_buf[first], count / 16);
    }
}

#endif

#ifndef STAGE_EFFECT_INIT_H
#define STAGE_EFFECT_INIT_H

/* Partial effect layout shared by the stage programs. The first case sets
 * only the high byte at 0x0B. The others clear both bytes at 0x0A. */
#include "types.h"

typedef struct {
    u8 flags, id, kind, variant;
    u8 pad4[4];
    u8 mode, act;
    union {
        u16 step_timer;
        struct { u8 step, life_timer; } bytes;
    } phase;                             /* 0xA */
    s8 xC;                               /* 0xC: colour of the rising form, growth of the fading one */
    u8 padD[0x14 - 0xD];
    u32 sprite_word, sprite_color;       /* 0x14 */
    u8 pad1C[0x22 - 0x1C];
    u8 tex_u, tex_v;                     /* 0x22 */
    u16 size;                            /* 0x24 */
    u16 color_step;                      /* 0x26: amount taken off the colour each frame */
} StageEffect;

/* Each stage stores the two variant arrays immediately before the
 * five-way jump table. Keep them local to case 3 for the original layout. */
static inline void initStageEffect(StageEffect *effect) {
    effect->flags |= 2;
    switch (effect->variant) {
    case 0:
        effect->sprite_word = 0x3D48000E;
        effect->tex_u = 0x40;
        effect->sprite_color = 0x2E808080;
        effect->tex_v = 0x20;
        effect->size = 0x30;
        effect->mode = 1;
        effect->phase.bytes.life_timer = 3;
        break;
    case 1:
        effect->size = 1;
        effect->sprite_word = 0x3D48000E;
        effect->mode = 2;
        effect->act = 1;
        effect->tex_u = 0x40;
        effect->tex_v = 0x20;
        effect->phase.step_timer = 0;
        switch (effect->xC) {
        case 0:
            effect->sprite_color = 0x2E000080;
            effect->color_step = 8;
            break;
        case 1:
            effect->sprite_color = 0x2E008000;
            effect->color_step = 0x800;
            break;
        case 2:
            effect->sprite_color = 0x2E008080;
            effect->color_step = 0x808;
            break;
        }
        break;
    case 2:
        effect->sprite_word = 0x3D48000E;
        effect->tex_u = 0x40;
        effect->sprite_color = 0x2E000080;
        effect->tex_v = 0x20;
        effect->mode = 3;
        effect->color_step = 0x10;
        effect->phase.step_timer = 0;
        effect->size = 0x28;
        effect->act = effect->variant;
        break;
    case 3:
        effect->sprite_word = 0x3D48002E;
        effect->tex_u = 0xE0;
        effect->tex_v = 0x60;
        effect->mode = 4;
        effect->act = 12;
        effect->phase.step_timer = 0;
        effect->sprite_color = 0x2E808080;
        effect->color_step = 0;
        {
            u8 sizes[] = {32, 32, 8};
            u8 variants[] = {8, 8, 2};
            effect->size = sizes[effect->xC];
            effect->xC = variants[effect->xC];
        }
        effect->flags |= 0x20;
        break;
    case 4:
        effect->sprite_word = 0x3D08000E;
        effect->tex_u = 0xE0;
        effect->sprite_color = 0x2E000080;
        effect->tex_v = 0x20;
        effect->mode = 3;
        effect->act = 0;
        effect->phase.step_timer = 0;
        effect->color_step = 0;
        effect->size = 0x28;
        effect->flags |= 0x20;
        break;
    }
}

#endif

#ifndef STAGE_EFFECT_INIT_H
#define STAGE_EFFECT_INIT_H

/* Partial effect layout shared by the stage programs. The first case sets
 * only the high byte at 0x0B. The others clear both bytes at 0x0A. */
#include "types.h"

typedef struct {
    u8 flags, x1, x2, kind;
    u8 pad4[4];
    u8 step, x9;
    union {
        u16 both;
        struct { u8 low, high; } bytes;
    } xA;
    s8 variant;
    u8 padD[0x14 - 0xD];
    u32 x14, color;
    u8 pad1C[0x22 - 0x1C];
    u8 u, v;
    u16 x24, x26;
} StageEffect;

/* Each stage stores the two variant arrays immediately before the
 * five-way jump table. Keep them local to case 3 for the original layout. */
static inline void initStageEffect(StageEffect *effect) {
    effect->flags |= 2;
    switch (effect->kind) {
    case 0:
        effect->x14 = 0x3D48000E;
        effect->u = 0x40;
        effect->color = 0x2E808080;
        effect->v = 0x20;
        effect->x24 = 0x30;
        effect->step = 1;
        effect->xA.bytes.high = 3;
        break;
    case 1:
        effect->x24 = 1;
        effect->x14 = 0x3D48000E;
        effect->step = 2;
        effect->x9 = 1;
        effect->u = 0x40;
        effect->v = 0x20;
        effect->xA.both = 0;
        switch (effect->variant) {
        case 0:
            effect->color = 0x2E000080;
            effect->x26 = 8;
            break;
        case 1:
            effect->color = 0x2E008000;
            effect->x26 = 0x800;
            break;
        case 2:
            effect->color = 0x2E008080;
            effect->x26 = 0x808;
            break;
        }
        break;
    case 2:
        effect->x14 = 0x3D48000E;
        effect->u = 0x40;
        effect->color = 0x2E000080;
        effect->v = 0x20;
        effect->step = 3;
        effect->x26 = 0x10;
        effect->xA.both = 0;
        effect->x24 = 0x28;
        effect->x9 = effect->kind;
        break;
    case 3:
        effect->x14 = 0x3D48002E;
        effect->u = 0xE0;
        effect->v = 0x60;
        effect->step = 4;
        effect->x9 = 12;
        effect->xA.both = 0;
        effect->color = 0x2E808080;
        effect->x26 = 0;
        {
            u8 sizes[] = {32, 32, 8};
            u8 variants[] = {8, 8, 2};
            effect->x24 = sizes[effect->variant];
            effect->variant = variants[effect->variant];
        }
        effect->flags |= 0x20;
        break;
    case 4:
        effect->x14 = 0x3D08000E;
        effect->u = 0xE0;
        effect->color = 0x2E000080;
        effect->v = 0x20;
        effect->step = 3;
        effect->x9 = 0;
        effect->xA.both = 0;
        effect->x26 = 0;
        effect->x24 = 0x28;
        effect->flags |= 0x20;
        break;
    }
}

#endif

#include "common.h"

/* Keep these routines in link order. */
/* Mode 0 of effect kind 0x81: makes it half transparent grey, takes a pointer out
   of its own model record into 0x44 and sets a life of 16 frames. */
void Effect81_init(u8 *effect) {
    void Obj_model_set();
    s32 mesh;

    effect[0] |= 2;
    Obj_model_set(effect, 0);
    *(s32 *)(effect + 0x40) = 0x2808080;
    mesh = *(s32 *)(*(u8 **)(*(u8 **)(effect + 0x14) + 0x70) + 0x10);
    effect[8]++;
    effect[0xB] = 0x10;
    *(s32 *)(effect + 0x44) = mesh;
}

/* Mode 1: grows the matrix by 0x1115/0x1000 and darkens the colour by 8 each
   frame; goes on to the next mode after the 16th. */
void Effect81_grow_fade(u8 *effect) {
    typedef struct { s32 vx, vy, vz, pad; } Vec_80044A00;
    void ScaleMatrix();
    Vec_80044A00 scale;

    if (--effect[0xB] == 0) {
        effect[8]++;
    }
    scale.vx = scale.vy = scale.vz = 0x1115;
    ScaleMatrix(effect + 0x18, &scale);
    *(s32 *)(effect + 0x40) += 0xFFF7F7F8;
}


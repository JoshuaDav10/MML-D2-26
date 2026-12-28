#include "common.h"
#include "rock_neo/part_kinds.h"
#include "rock_neo/effect_kinds.h"
#include "rock_neo/obj_work.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
/* Mode 0 of effect kind 0x81: makes it half transparent grey, takes a pointer out
   of its own model record into 0x44 and sets a life of 16 frames. */
void Effect81_init(EFFECT81_WORK *effect) {
    void Obj_model_set();
    s32 mesh;

    effect->flags |= 2;
    Obj_model_set(effect, 0);
    effect->color = 0x2808080;
    mesh = *(s32 *)(((MODEL_DATA *)effect->model)->parts + 0x10);
    effect->mode++;
    effect->frames_left = 0x10;
    effect->mesh = mesh;
}

/* Mode 1: grows the matrix by 0x1115/0x1000 and darkens the colour by 8 each
   frame; goes on to the next mode after the 16th. */
void Effect81_grow_fade(EFFECT81_WORK *effect) {
    typedef struct { s32 vx, vy, vz, pad; } Vec_80044A00;
    void ScaleMatrix();
    Vec_80044A00 scale;

    if (--effect->frames_left == 0) {
        effect->mode++;
    }
    scale.vx = scale.vy = scale.vz = 0x1115;
    ScaleMatrix(&effect->matrix[0], &scale);
    effect->color += 0xFFF7F7F8;
}


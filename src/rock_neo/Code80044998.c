#include "common.h"

/* Keep these routines in link order. */
/* Initialises the effect: sets its colour and takes its model from the owner. */
void func_80044998(u8 *actor) {
    void Obj_model_set();
    s32 model;

    actor[0] |= 2;
    Obj_model_set(actor, 0);
    *(s32 *)(actor + 0x40) = 0x2808080;
    model = *(s32 *)(*(u8 **)(*(u8 **)(actor + 0x14) + 0x70) + 0x10);
    actor[8]++;
    actor[0xB] = 0x10;
    *(s32 *)(actor + 0x44) = model;
}

/* Shrinks the effect's matrix and fades its colour until the timer runs out. */
void func_80044A00(u8 *actor) {
    typedef struct { s32 vx, vy, vz, pad; } Vec_80044A00;
    void ScaleMatrix();
    Vec_80044A00 scale;

    if (--actor[0xB] == 0) {
        actor[8]++;
    }
    scale.vx = scale.vy = scale.vz = 0x1115;
    ScaleMatrix(actor + 0x18, &scale);
    *(s32 *)(actor + 0x40) += 0xFFF7F7F8;
}


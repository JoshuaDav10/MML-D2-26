#include "common.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
M2C_UNK Sound_call2(M2C_UNK, void *);
M2C_UNK Obj_model_set(void *, void *);
M2C_UNK func_80045AB4(void *);
M2C_UNK func_80045BC8(void *);
s32 rand();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_800456D8(void *arg0) {
    if (rand() & 1) {
        M2C_FIELD(arg0, u8 *, 0) = (u8) (M2C_FIELD(arg0, u8 *, 0) | 2);
    }
    Obj_model_set(arg0, arg0 + 3);
    M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
    Sound_call2(0x9B, arg0 + 0x38);
    func_80045AB4(arg0);
    func_80045BC8(arg0);
}

/* Moves a thrown piece, bounces it off the ground and draws it. */
void func_80045750(u8 *arg) {
    typedef struct { s16 x, y, z, pad; } Vec_80045750;
    typedef struct {
        u8 pad0[0x2C]; s16 velX, velY, velZ; s16 accX, accY, accZ; s16 posX, posY, posZ; s16 spin;
    } Actor_80045750;
    typedef struct { u8 pad[12]; } Shape_80045750;
    extern Shape_80045750 D_8008A310[];
    void RotMatrixY();
    void func_8004AC8C();
    extern s32 func_8004B5CC();
    Actor_80045750 *actor = (Actor_80045750 *)arg;
    Vec_80045750 next;
    Vec_80045750 prev;
    s32 hit;

    prev = *(Vec_80045750 *)(arg + 0x38);
    actor->velX += actor->accX;
    actor->posX += actor->velX;
    actor->velY += actor->accY;
    actor->posY += actor->velY;
    actor->velZ += actor->accZ;
    actor->posZ += actor->velZ;
    next = *(Vec_80045750 *)(arg + 0x38);
    func_80045AB4(arg);
    hit = func_8004B5CC(&next, &prev, 1, &D_8008A310[arg[0xA]]);
    if (hit != 0) {
        actor->posX = next.x;
        actor->posY = next.y;
        actor->posZ = next.z;
        if (hit & 0x1000) {
            actor->spin >>= 1;
            if ((actor->velY >> 1) < 2) {
                arg[0xB] = 1;
                arg[8]++;
                actor->velY = 0;
                *(s16 *)(arg + 0x1A) = *(s16 *)(arg + 0x1C) = *(s16 *)(arg + 0x1E) = *(s16 *)(arg + 0x22) =
                    *(s16 *)(arg + 0x24) = *(s16 *)(arg + 0x26) = 0;
                *(s16 *)(arg + 0x18) = *(s16 *)(arg + 0x20) = *(s16 *)(arg + 0x28) = actor->spin;
                RotMatrixY(*(s16 *)(arg + 0xC), arg + 0x18);
            }
            actor->velY >>= 1;
        }
        func_8004AC8C(arg + 0x2C, hit);
    }
    func_80045BC8(arg);
}


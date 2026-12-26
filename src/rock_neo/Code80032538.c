#include "common.h"

/* Keep these routines in link order. */
#include "stage_anim_32538.h"

/* Advance the main animation track of an object by one tick. */
void func_80032538(u8 *actor, s16 arg1) {
    Frame_80032538 *frame = *(Frame_80032538 **)(actor + 0x98);
    s8 next;
    s32 count;
    void func_80033A28();

    count = actor[0xA5] - 1;
    actor[0xA5] = count;
    if ((count << 24) == 0) {
        next = frame->next;
        if (next < 0) {
            if (next == -1) {
                actor[0xA5] = frame->time;
            } else {
                frame = *(Frame_80032538 **)(actor + 0x94) + (next & 0x7F);
                *(Frame_80032538 **)(actor + 0x98) = frame;
                *(s32 *)(actor + 0xA4) = *(s32 *)frame;
            }
        } else {
            frame = (*(Frame_80032538 **)(actor + 0x98))++;
            *(s32 *)(actor + 0xA4) = *(s32 *)(frame + 1);
        }
    }
    func_80033A28(actor);
}

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80032538", func_800325D4);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80032538", func_800329D4);
/* Place one part's matrix from a parent matrix in the scratchpad, an offset and a rotation. */
void func_800331A0(u8 *obj, s32 index, void *rot, s16 *offset) {
    typedef struct { s32 vx, vy, vz, pad; } Vec_800331A0;
    typedef struct { s16 vx, vy, vz, pad; } SVec_800331A0;
    typedef struct { s16 m[3][3]; s32 t[3]; } Matrix_800331A0;
    typedef struct { u8 pad0[0x3A8]; SVec_800331A0 pos[1]; } Obj_800331A0;
    void ApplyMatrix();
    void RotMatrix();
    void MulMatrix();
    void ScaleMatrix();
    extern s32 D_80097CFC;
    Vec_800331A0 moved;
    Vec_800331A0 scale;
    SVec_800331A0 unused;
    SVec_800331A0 local;
    Matrix_800331A0 turn;

    local.vx = offset[0] << *(u8 *)0x1F800074;
    local.vy = offset[1] << *(u8 *)0x1F800074;
    local.vz = offset[2] << *(u8 *)0x1F800074;
    ApplyMatrix((Matrix_800331A0 *)0x1F8000C0, &local, &moved);
    RotMatrix(rot, &turn);
    MulMatrix((Matrix_800331A0 *)0x1F8000C0, &turn);
    ((Matrix_800331A0 *)0x1F8000C0)->t[0] += moved.vx;
    ((Matrix_800331A0 *)0x1F8000C0)->t[1] += moved.vy;
    ((Matrix_800331A0 *)0x1F8000C0)->t[2] += moved.vz;
    local.vx = *(s16 *)(obj + 0x14) << *(u8 *)0x1F800074;
    local.vy = *(s16 *)(obj + 0x16) << *(u8 *)0x1F800074;
    local.vz = *(s16 *)(obj + 0x18) << *(u8 *)0x1F800074;
    ((Obj_800331A0 *)obj)->pos[index].vx = (((Matrix_800331A0 *)0x1F8000C0)->t[0] + local.vx * 7 + 4) >> 3;
    ((Obj_800331A0 *)obj)->pos[index].vy = (((Matrix_800331A0 *)0x1F8000C0)->t[1] + local.vy * 7 + 4) >> 3;
    ((Obj_800331A0 *)obj)->pos[index].vz = (((Matrix_800331A0 *)0x1F8000C0)->t[2] + local.vz * 7 + 4) >> 3;
    ((Matrix_800331A0 *)(obj + 0x1C8))[index] = *(Matrix_800331A0 *)0x1F8000C0;
    scale.vx = D_80097CFC << *(u8 *)0x1F800074;
    scale.vy = D_80097CFC << *(u8 *)0x1F800074;
    scale.vz = D_80097CFC << *(u8 *)0x1F800074;
    ScaleMatrix(&((Matrix_800331A0 *)(obj + 0x1C8))[index], &scale);
}


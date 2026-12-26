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

/* Builds the matrices of all fifteen parts of an object from the unpacked pose in
   the scratchpad. A second pose can replace the first for the body and one or both
   groups of three parts. */
void func_800325D4(u8 *obj) {
    typedef struct { s16 vx, vy, vz, pad; } SVec_800325D4;
    typedef struct { s32 vx, vy, vz, pad; } Vec_800325D4;
    typedef struct { s16 m[3][3]; s32 t[3]; } Matrix_800325D4;
    void func_800333A0();
    void func_800333B4();
    void func_8003340C();
    void func_800331A0();
    void RotMatrix();
    void ApplyMatrix();
    extern SVec_800325D4 *D_800DD600;
    SVec_800325D4 *pose;
    SVec_800325D4 *offsets;
    SVec_800325D4 *body;
    SVec_800325D4 *left;
    SVec_800325D4 *right;
    SVec_800325D4 rot;
    Vec_800325D4 moved;

    func_800333A0();
    ((Matrix_800325D4 *)0x1F8000C0)->t[0] = *(s16 *)(obj + 0x14) << *(u8 *)0x1F800074;
    ((Matrix_800325D4 *)0x1F8000C0)->t[1] = *(s16 *)(obj + 0x16) << *(u8 *)0x1F800074;
    ((Matrix_800325D4 *)0x1F8000C0)->t[2] = *(s16 *)(obj + 0x18) << *(u8 *)0x1F800074;
    rot.vx = 0;
    rot.vy = *(u16 *)(obj + 0x56) - *(u16 *)(obj + 0x116);
    rot.vz = 0;
    RotMatrix(&rot, (Matrix_800325D4 *)0x1F8000C0);
    *(Matrix_800325D4 *)(obj + 0x1A8) = *(Matrix_800325D4 *)0x1F8000C0;
    pose = (SVec_800325D4 *)0x1F800120;
    offsets = D_800DD600;
    func_800333B4((Matrix_800325D4 *)0x1F8000C0);
    func_800331A0(obj, 0, &pose[1], &pose[0]);
    func_800331A0(obj, 8, &pose[9], &offsets[8]);
    func_800333B4((Matrix_800325D4 *)0x1F8000C0);
    func_800331A0(obj, 9, &pose[10], &offsets[9]);
    func_800331A0(obj, 10, &pose[11], &offsets[10]);
    func_800331A0(obj, 11, &pose[12], &offsets[11]);
    func_8003340C((Matrix_800325D4 *)0x1F8000C0);
    func_800331A0(obj, 12, &pose[13], &offsets[12]);
    func_800331A0(obj, 13, &pose[14], &offsets[13]);
    func_800331A0(obj, 14, &pose[15], &offsets[14]);
    func_8003340C((Matrix_800325D4 *)0x1F8000C0);

    switch (*(u16 *)(obj + 0x106)) {
    case 0:
    default:
        body = (SVec_800325D4 *)0x1F800120;
        left = (SVec_800325D4 *)0x1F800120;
        right = (SVec_800325D4 *)0x1F800120;
        break;
    case 1:
        body = (SVec_800325D4 *)0x1F8001A0;
        left = (SVec_800325D4 *)0x1F8001A0;
        right = (SVec_800325D4 *)0x1F800120;
        break;
    case 2:
        body = (SVec_800325D4 *)0x1F8001A0;
        left = (SVec_800325D4 *)0x1F800120;
        right = (SVec_800325D4 *)0x1F8001A0;
        break;
    case 3:
        body = (SVec_800325D4 *)0x1F8001A0;
        left = (SVec_800325D4 *)0x1F8001A0;
        right = (SVec_800325D4 *)0x1F8001A0;
        break;
    }
    func_800331A0(obj, 0, &body[1], &pose[0]);
    func_800333B4((Matrix_800325D4 *)0x1F8000C0);
    rot = body[2];
    rot.vy += *(s16 *)(obj + 0xB4) * 5;
    func_800331A0(obj, 1, &rot, &offsets[1]);
    rot.vx = 0;
    rot.vy = -0x96;
    rot.vz = 0;
    ApplyMatrix((Matrix_800325D4 *)0x1F8000C0, &rot, &moved);
    *(s16 *)(obj + 0x420) = ((Matrix_800325D4 *)0x1F8000C0)->t[0] + moved.vx;
    *(s16 *)(obj + 0x422) = ((Matrix_800325D4 *)0x1F8000C0)->t[1] + moved.vy;
    *(s16 *)(obj + 0x424) = ((Matrix_800325D4 *)0x1F8000C0)->t[2] + moved.vz;
    func_8003340C((Matrix_800325D4 *)0x1F8000C0);
    func_800333B4((Matrix_800325D4 *)0x1F8000C0);
    func_800331A0(obj, 2, &left[3], &offsets[2]);
    func_800331A0(obj, 3, &left[4], &offsets[3]);
    func_800331A0(obj, 4, &left[5], &offsets[4]);
    func_8003340C((Matrix_800325D4 *)0x1F8000C0);
    func_800333B4((Matrix_800325D4 *)0x1F8000C0);
    func_800331A0(obj, 5, &right[6], &offsets[5]);
    func_800331A0(obj, 6, &right[7], &offsets[6]);
    func_800331A0(obj, 7, &right[8], &offsets[7]);
    func_8003340C((Matrix_800325D4 *)0x1F8000C0);
}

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


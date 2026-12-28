#include "common.h"
#include "rock_neo/part_kinds.h"
#include "rock_neo/big_actor_kinds.h"
#include "rock_neo/obj_work.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
/* Push a matrix onto the matrix stack. */
void Mtx_stack_push(void *mtx) {
    typedef struct { s32 w[8]; } Matrix_800333B4;
    extern Matrix_800333B4 *Mtx_stack_ptr;

    Mtx_stack_ptr--;
    *Mtx_stack_ptr = *(Matrix_800333B4 *)mtx;
}

/* Pop the top of the matrix stack into a matrix. */
void Mtx_stack_pop(void *mtx) {
    typedef struct { s32 w[8]; } Matrix_8003340C;
    extern Matrix_8003340C *Mtx_stack_ptr;

    *(Matrix_8003340C *)mtx = *Mtx_stack_ptr;
    Mtx_stack_ptr++;
}

/* Builds an object's joint matrices and positions with a root turned only about the
 * vertical axis, by its heading (+0x56). */
void Obj_model_build_yaw(OBJ_WORK *obj) {
    typedef struct { s16 vx, vy, vz, pad; } Rot_8003346C;
    typedef struct { s32 w[8]; } Matrix_8003346C;
    void RotMatrix();
    void Obj_model_build();
    Rot_8003346C rot;
    Matrix_8003346C mtx;

    rot.vx = 0;
    rot.vy = (u16)obj->heading;
    rot.vz = 0;
    RotMatrix(&rot, &mtx);
    Obj_model_build(obj, &mtx);
}

/* The same as Obj_model_build_yaw, with the root turned by all three angles at +0x54 (Y, X, Z
 * order). */
void Obj_model_build_rot(u8 *obj) {
    typedef struct { s32 w[8]; } Matrix_800334C4;
    void RotMatrixYXZ();
    void Obj_model_build();
    Matrix_800334C4 mtx;

    RotMatrixYXZ(obj + 0x54, &mtx);
    Obj_model_build(obj, &mtx);
}

/* Switches per-part scaling on for a large (24-part) object: sets flag 0x40, which makes
 * Obj_model_build apply these scales, and sets the whole-object scale and each part's scale
 * to 1.0 (0x20). */
void Obj_part_scale_init_big(BIG_ACTOR16_WORK *obj) {
    s32 i;

    (((BIG_SCALE *)obj)->object_scale[0]) = (((BIG_SCALE *)obj)->object_scale[1]) = (((BIG_SCALE *)obj)->object_scale[2]) = 0x20;
    for (i = 0; i < 0x18; i++) {
        ((BIG_SCALE *)obj)->part_scales[i * 4 + 0] = ((BIG_SCALE *)obj)->part_scales[i * 4 + 1] = ((BIG_SCALE *)obj)->part_scales[i * 4 + 2] = 0x20;
    }
    obj->enable |= 0x40;
}

/* Obj_part_scale_init_big for a 13-part object: switches per-part scaling on (flag 0x40) and sets the
 * whole-object and per-part scales to 1.0 (0x20). */
void Obj_part_scale_init(OBJ_WORK *obj) {
    s32 i;

    (((MID_SCALE *)obj)->object_scale[0]) = (((MID_SCALE *)obj)->object_scale[1]) = (((MID_SCALE *)obj)->object_scale[2]) = 0x20;
    for (i = 0; i < 0xd; i++) {
        ((MID_SCALE *)obj)->part_scales[i * 4 + 0] = ((MID_SCALE *)obj)->part_scales[i * 4 + 1] = ((MID_SCALE *)obj)->part_scales[i * 4 + 2] = 0x20;
    }
    obj->enable |= 0x40;
}

/* Works out the matrix and position of every joint of an object from its rotation
   matrix, the unpacked pose in the scratchpad and the joint table, with the
   object's scale and, when flag 0x40 is set, a scale for each joint. */
void Obj_model_build(u8 *arg, void *base) {
    typedef struct { s16 vx, vy, vz, pad; } SVec_80033598;
    typedef struct { s32 vx, vy, vz, pad; } Vec_80033598;
    typedef struct { s32 w[5]; } Turn_80033598;
    typedef struct { Turn_80033598 m; s32 t[3]; } Matrix_80033598;
    typedef struct { u8 x, y, z, pad; } Scale_80033598;
    typedef struct { u8 pad00; s8 parent; u8 id; u8 pad03; } Joint_80033598;
    typedef struct {
        u8 state, kind;
        u8 pad02[4];
        u8 flags;
        u8 pad07[0xD];
        s16 x, y, z;
        u8 pad1A[0x82];
        SVec_80033598 *offsets;
        u8 padA0[0x58];
        Joint_80033598 joints[0x18];
        SVec_80033598 scale;
        Matrix_80033598 matrix;
        SVec_80033598 places[1];
    } Object_80033598;
#define obj ((Object_80033598 *)arg)
    s32 Obj_class_from_id();
    void RotMatrix();
    void MulMatrix0();
    void ScaleMatrix();
    void ApplyMatrix();
    Matrix_80033598 *matrices;
    SVec_80033598 *pose;
    SVec_80033598 *offsets;
    Scale_80033598 *scales;
    SVec_80033598 scale;
    Matrix_80033598 turn;
    Vec_80033598 vec;
    u32 count;
    u32 i;
    Joint_80033598 *joint;
    s32 parent;
    s32 id;

    if (Obj_class_from_id(obj->kind) == 0x40) {
        matrices = (Matrix_80033598 *)(arg + 0x240);
    } else {
        matrices = (Matrix_80033598 *)(arg + 0x1E8);
    }
    pose = (SVec_80033598 *)0x1F800120;
    offsets = obj->offsets;
    obj->matrix = *(Matrix_80033598 *)base;
    scale.vx = obj->scale.vx << *(u8 *)0x1F800074;
    scale.vy = obj->scale.vy << *(u8 *)0x1F800074;
    scale.vz = obj->scale.vz << *(u8 *)0x1F800074;
    RotMatrix(&pose[1], &turn);
    MulMatrix0(base, &turn, matrices);
    count = obj->joints[0].parent;
    for (i = 1; i < count; i++) {
        joint = (Joint_80033598 *)(arg + (i * 4 + 0xF8));
        parent = joint->parent;
        id = joint->id;
        if (parent >= 0) {
            if (id != 0) {
                RotMatrix(&pose[id + 1], &turn);
                MulMatrix0(&matrices[parent], &turn, &matrices[i]);
            } else {
                matrices[i].m = matrices[0].m;
            }
        }
    }
    if (obj->flags & 0x40) {
        if (Obj_class_from_id(obj->kind) == 0x40) {
            scales = (Scale_80033598 *)(arg + 0x540);
        } else {
            scales = (Scale_80033598 *)(arg + 0x388);
        }
        vec.vx = (obj->scale.vx * scales->x << *(u8 *)0x1F800074) >> 5;
        vec.vy = (obj->scale.vy * scales->y << *(u8 *)0x1F800074) >> 5;
        vec.vz = (obj->scale.vz * scales->z << *(u8 *)0x1F800074) >> 5;
        ScaleMatrix(&obj->matrix, &vec);
        for (i = 0; i < count; i++) {
            vec.vx = (obj->scale.vx * scales[i + 1].x << *(u8 *)0x1F800074) >> 5;
            vec.vy = (obj->scale.vy * scales[i + 1].y << *(u8 *)0x1F800074) >> 5;
            vec.vz = (obj->scale.vz * scales[i + 1].z << *(u8 *)0x1F800074) >> 5;
            ScaleMatrix(&matrices[i], &vec);
        }
    } else {
        vec.vx = scale.vx;
        vec.vy = scale.vy;
        vec.vz = scale.vz;
        ScaleMatrix(&obj->matrix, &vec);
        for (i = 0; i < count; i++) {
            ScaleMatrix(&matrices[i], &vec);
        }
    }
    pose[0].vx <<= 3;
    pose[0].vy <<= 3;
    pose[0].vz <<= 3;
    ApplyMatrix(&obj->matrix, pose, &vec);
    obj->places[0].vx = vec.vx + (obj->x << *(u8 *)0x1F800074);
    obj->places[0].vy = vec.vy + (obj->y << *(u8 *)0x1F800074);
    obj->places[0].vz = vec.vz + (obj->z << *(u8 *)0x1F800074);
    for (i = 1; i < count; i++) {
        joint = (Joint_80033598 *)(arg + (i * 4 + 0xF8));
        parent = joint->parent;
        id = joint->id;
        if (parent >= 0) {
            if (id != 0) {
                ApplyMatrix(&matrices[parent], &offsets[id], &vec);
                obj->places[i].vx = obj->places[parent].vx + vec.vx;
                obj->places[i].vy = obj->places[parent].vy + vec.vy;
                obj->places[i].vz = obj->places[parent].vz + vec.vz;
            } else {
                obj->places[i].vx = obj->places[0].vx;
                obj->places[i].vy = obj->places[0].vy;
                obj->places[i].vz = obj->places[0].vz;
            }
        }
    }
#undef obj
}

/* Unpacks the current frame of an object's animation from 12-bit packed triples into the
 * pose at 0x1F800120. The first triple is the root's offset and is sign-extended. */
void Obj_pose_unpack(MODEL_OBJ *obj) {
    typedef struct { u16 vx, vy, vz, pad; } SV_80033A28;
    void Mem_copy_words();
    s16 *out;
    u32 *in;
    s32 i;

    Mem_copy_words(((u32 **)obj->packed_poses)[obj->anim_no][*obj->anim_step], (u32 *)0x1F800180, 0x20);
    out = (s16 *)0x1F800120;
    in = (u32 *)0x1F800180;
    for (i = 3; i != 0; i--) {
        *out++ = *in & 0xFFF;
        *out++ = (*in & 0xFFF000) >> 12;
        *out = ((*in & 0xFF000000) >> 24) | ((in[1] & 0xF) << 8);
        in++;
        out += 2;
        *out++ = (*in & 0xFFF0) >> 4;
        *out++ = (*in & 0x0FFF0000) >> 16;
        *out = ((*in & 0xF0000000) >> 28) | ((in[1] & 0xFF) << 4);
        in++;
        out += 2;
        *out++ = (*in & 0xFFF00) >> 8;
        *out++ = (*in & 0xFFF00000) >> 20;
        in++;
        *out = *in & 0xFFF;
        out += 2;
        *out++ = (*in & 0xFFF000) >> 12;
        *out++ = ((*in & 0xFF000000) >> 24) | ((in[1] & 0xF) << 8);
        in++;
        *out = (*in & 0xFFF0) >> 4;
        out += 2;
        *out++ = (*in & 0x0FFF0000) >> 16;
        *out++ = ((*in & 0xF0000000) >> 28) | ((in[1] & 0xFF) << 4);
        in++;
        *out = (*in & 0xFFF00) >> 8;
        out += 2;
        *out++ = (*in & 0xFFF00000) >> 20;
        in++;
        *out++ = *in & 0xFFF;
        *out = (*in & 0xFFF000) >> 12;
        out += 2;
        *out++ = ((*in & 0xFF000000) >> 24) | ((in[1] & 0xF) << 8);
        in++;
        *out++ = (*in & 0xFFF0) >> 4;
        *out = (*in & 0x0FFF0000) >> 16;
        out += 2;
        *out++ = ((*in & 0xF0000000) >> 28) | ((in[1] & 0xFF) << 4);
        in++;
        *out++ = (*in & 0xFFF00) >> 8;
        *out = (*in & 0xFFF00000) >> 20;
        in++;
        out += 2;
    }
    *out++ = *in & 0xFFF;
    *out++ = (*in << 8) >> 20;
    *out = (*in >> 24) | ((in[1] & 0xF) << 8);
    ((SV_80033A28 *)0x1F800120)->vx = (s32)(((SV_80033A28 *)0x1F800120)->vx << 20) >> 20;
    ((SV_80033A28 *)0x1F800120)->vy = (s32)(((SV_80033A28 *)0x1F800120)->vy << 20) >> 20;
    ((SV_80033A28 *)0x1F800120)->vz = (s32)(((SV_80033A28 *)0x1F800120)->vz << 20) >> 20;
}

/* Writes to `out` the parent matrix moved by `offset` and then turned by `rot`.
 * No caller has been found in the C. */
void Mtx_child_build(void *parent, void *out, void *rot, void *offset) {
    typedef struct { s32 vx, vy, vz, pad; } Vec_80033D80;
    typedef struct { s16 m[3][3]; s32 t[3]; } Matrix_80033D80;
    void ApplyMatrix();
    void RotMatrix();
    void MulMatrix();
    Vec_80033D80 moved;
    Matrix_80033D80 turn;
    Matrix_80033D80 *scratch = (Matrix_80033D80 *)0x1F8000C0;

    *scratch = *(Matrix_80033D80 *)parent;
    ApplyMatrix((Matrix_80033D80 *)0x1F8000C0, offset, &moved);
    ((Matrix_80033D80 *)0x1F8000C0)->t[0] += moved.vx;
    ((Matrix_80033D80 *)0x1F8000C0)->t[1] += moved.vy;
    ((Matrix_80033D80 *)0x1F8000C0)->t[2] += moved.vz;
    RotMatrix(rot, &turn);
    MulMatrix((Matrix_80033D80 *)0x1F8000C0, &turn);
    *(Matrix_80033D80 *)out = *scratch;
}


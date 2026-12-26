#include "common.h"

/* Keep these routines in link order. */
/* Push a matrix onto the matrix stack. */
void func_800333B4(void *mtx) {
    typedef struct { s32 w[8]; } Matrix_800333B4;
    extern Matrix_800333B4 *D_80098A80;

    D_80098A80--;
    *D_80098A80 = *(Matrix_800333B4 *)mtx;
}

/* Pop the top of the matrix stack into a matrix. */
void func_8003340C(void *mtx) {
    typedef struct { s32 w[8]; } Matrix_8003340C;
    extern Matrix_8003340C *D_80098A80;

    *(Matrix_8003340C *)mtx = *D_80098A80;
    D_80098A80++;
}

/* Build a yaw rotation matrix from the object's heading and apply it. */
void func_8003346C(u8 *obj) {
    typedef struct { s16 vx, vy, vz, pad; } Rot_8003346C;
    typedef struct { s32 w[8]; } Matrix_8003346C;
    void RotMatrix();
    void func_80033598();
    Rot_8003346C rot;
    Matrix_8003346C mtx;

    rot.vx = 0;
    rot.vy = *(u16 *)(obj + 0x56);
    rot.vz = 0;
    RotMatrix(&rot, &mtx);
    func_80033598(obj, &mtx);
}

/* Build the object's rotation matrix in YXZ order and apply it. */
void func_800334C4(u8 *obj) {
    typedef struct { s32 w[8]; } Matrix_800334C4;
    void RotMatrixYXZ();
    void func_80033598();
    Matrix_800334C4 mtx;

    RotMatrixYXZ(obj + 0x54, &mtx);
    func_80033598(obj, &mtx);
}

/* Reset the object's tint colours to neutral grey and flag them for update. */
void func_80033500(u8 *obj) {
    s32 i;

    obj[0x540] = obj[0x541] = obj[0x542] = 0x20;
    for (i = 0; i < 0x18; i++) {
        obj[0x544 + i * 4] = obj[0x545 + i * 4] = obj[0x546 + i * 4] = 0x20;
    }
    obj[6] |= 0x40;
}

/* Reset the object's tint colours to neutral grey and flag them for update. */
void func_8003354C(u8 *obj) {
    s32 i;

    obj[0x388] = obj[0x389] = obj[0x38a] = 0x20;
    for (i = 0; i < 0xd; i++) {
        obj[0x38c + i * 4] = obj[0x38d + i * 4] = obj[0x38e + i * 4] = 0x20;
    }
    obj[6] |= 0x40;
}

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code800333B4", func_80033598);
/* Unpack one frame of 12-bit packed rotations into the scratchpad. */
void func_80033A28(u8 *obj) {
    typedef struct { u16 vx, vy, vz, pad; } SV_80033A28;
    void func_80017684();
    s16 *out;
    u32 *in;
    s32 i;

    func_80017684((*(u32 ***)(obj + 0xA0))[obj[0xAC]][**(u8 **)(obj + 0x98)], (u32 *)0x1F800180, 0x20);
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

/* Compose a child matrix from a parent matrix, an offset and a rotation. */
void func_80033D80(void *parent, void *out, void *rot, void *offset) {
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


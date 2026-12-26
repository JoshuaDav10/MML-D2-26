#include "common.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
/* Moves an actor by a heading-relative offset and then keeps it around its anchor. */
typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 pad;
} Offset_8002FEA4;

void func_8002FEA4(u8 *actor, s16 forward, s16 up, s16 side) {
    Offset_8002FEA4 func_80030058();
    void func_80030150();
    Offset_8002FEA4 offset;

    offset = func_80030058(*(s16 *)(actor + 0x56), forward, up, side);
    *(s32 *)(actor + 0x1C) += offset.x;
    *(s32 *)(actor + 0x20) += offset.y;
    *(s32 *)(actor + 0x24) += offset.z;
    func_80030150(actor + 0x1C, actor + 0x14);
}

/* Moves an actor by a heading-relative offset and then keeps it around its anchor. */

void func_8002FF34(u8 *actor, s16 forward, s16 up, s16 side) {
    Offset_8002FEA4 func_80030058();
    void func_80030150();
    Offset_8002FEA4 offset;

    offset = func_80030058(*(s16 *)(actor + 0x56), forward, up, side);
    *(s32 *)(actor + 0x428) += offset.x;
    *(s32 *)(actor + 0x42c) += offset.y;
    *(s32 *)(actor + 0x430) += offset.z;
    func_80030150(actor + 0x428, actor + 0x438);
}

/* Moves a position by a heading-relative offset and then keeps it around a centre. */
typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 pad;
} Offset_8002FFC4;

void func_8002FFC4(void *centre, Offset_8002FFC4 *position, s32 heading, s16 forward, s16 up, s16 side) {
    Offset_8002FFC4 func_80030058();
    void func_80030150();
    Offset_8002FFC4 offset;

    offset = func_80030058(heading, forward, up, side);
    position->x += offset.x;
    position->y += offset.y;
    position->z += offset.z;
    func_80030150(position, centre);
}

/* Returns the offset (forward, up, side) rotated to a heading, in 20.12 fixed point. */
typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 pad;
} Offset_80030058;

Offset_80030058 func_80030058(s32 heading, s16 forward, s16 up, s16 side) {
    typedef struct {
        s32 m[8];
    } Matrix_80030058;
    void RotMatrixY();
    void ApplyMatrixLV();
    Offset_80030058 local;
    Offset_80030058 result;
    Matrix_80030058 matrix;

    if (forward < 0) {
        forward = -forward;
        side = -side;
        heading += 0x800;
    }
    matrix.m[0] = 0x1000;
    matrix.m[1] = 0;
    matrix.m[2] = 0x1000;
    matrix.m[3] = 0;
    matrix.m[4] = 0x1000;
    matrix.m[5] = 0;
    matrix.m[6] = 0;
    matrix.m[7] = 0;
    RotMatrixY(heading, &matrix);
    local.x = side << 12;
    local.y = up << 12;
    local.z = -(forward << 12);
    ApplyMatrixLV(&matrix, &local, &result);
    return result;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80030150(void *arg0, void *arg1) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;

    temp_v0 = M2C_FIELD(arg0, s32 *, 0);
    M2C_FIELD(arg1, s16 *, 0) = (s16) ((temp_v0 >> 0x10) + ((temp_v0 >> 0xF) & 1));
    temp_v0_2 = M2C_FIELD(arg0, s32 *, 4);
    M2C_FIELD(arg1, s16 *, 2) = (s16) ((temp_v0_2 >> 0x10) + ((temp_v0_2 >> 0xF) & 1));
    temp_v0_3 = M2C_FIELD(arg0, s32 *, 8);
    M2C_FIELD(arg1, s16 *, 4) = (s16) ((temp_v0_3 >> 0x10) + ((temp_v0_3 >> 0xF) & 1));
}

/* Rotates a position about a centre with the given matrix. */
void func_800301A8(void *matrix, s32 *position, s32 *centre) {
    typedef struct {
        s32 x;
        s32 y;
        s32 z;
        s32 pad;
    } Vector_800301A8;
    void ApplyMatrixLV();
    Vector_800301A8 delta;
    Vector_800301A8 turned;

    delta.x = position[0] - centre[0];
    delta.y = position[1] - centre[1];
    delta.z = position[2] - centre[2];
    ApplyMatrixLV(matrix, &delta, &turned);
    position[0] = centre[0] + turned.x;
    position[1] = centre[1] + turned.y;
    position[2] = centre[2] + turned.z;
}

/* Returns the distance between the positions of two actors. */
s32 func_80030254(u8 *from, u8 *to) {
    typedef struct {
        s16 x;
        s16 y;
        s16 z;
        s16 pad;
    } Delta_80030254;
    s32 SquareRoot0();
    Delta_80030254 delta;

    delta.x = *(u16 *)(to + 0x14) - *(u16 *)(from + 0x14);
    delta.y = *(u16 *)(to + 0x16) - *(u16 *)(from + 0x16);
    delta.z = *(u16 *)(to + 0x18) - *(u16 *)(from + 0x18);
    return SquareRoot0(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
}

/* Returns the distance between the positions of two actors. */
s32 func_800302E4(u8 *from, u8 *to) {
    typedef struct {
        s16 x;
        s16 y;
        s16 z;
        s16 pad;
    } Delta_80030254;
    s32 SquareRoot0();
    Delta_80030254 delta;

    delta.x = *(u16 *)(to + 0x0) - *(u16 *)(from + 0x0);
    delta.y = *(u16 *)(to + 0x2) - *(u16 *)(from + 0x2);
    delta.z = *(u16 *)(to + 0x4) - *(u16 *)(from + 0x4);
    return SquareRoot0(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
}

/* Returns the distance between two points on the ground plane. */
s32 func_80030374(s16 *from, s16 *to) {
    typedef struct {
        s32 x;
        s32 y;
        s32 z;
        s32 pad;
    } Delta_80030374;
    s32 SquareRoot0();
    Delta_80030374 delta;

    delta.x = to[0] - from[0];
    delta.z = to[2] - from[2];
    return SquareRoot0(delta.x * delta.x + delta.z * delta.z);
}

/* Returns the squared distance between two points on the ground plane. */
s32 func_800303CC(s16 *from, s16 *to) {
    typedef struct {
        s32 x;
        s32 y;
        s32 z;
        s32 pad;
    } Delta_800303CC;
    Delta_800303CC delta;

    delta.x = to[0] - from[0];
    delta.z = to[2] - from[2];
    return delta.x * delta.x + delta.z * delta.z;
}

#define ABS_80030418(x) ((x) < 0 ? -(x) : (x))

/* Puts the target in the viewer's local space and returns which cone limits it is outside of. */
u32 func_80030418(u8 *viewer, u8 *target, s16 *shifts, s32 *local) {
    typedef struct {
        s32 m[8];
    } Matrix_80030418;
    typedef struct {
        s16 x;
        s16 y;
        s16 z;
        s16 pad;
    } Delta_80030418;
    void RotMatrixY();
    void SetRotMatrix();
    void SetTransMatrix();
    void RotTrans();
    Matrix_80030418 matrix;
    Delta_80030418 delta;
    s32 flag[2];
    u32 flags;
    s32 limit;

    matrix.m[1] = 0;
    matrix.m[2] = 0x1000;
    matrix.m[3] = 0;
    matrix.m[4] = 0x1000;
    matrix.m[5] = 0;
    matrix.m[6] = 0;
    matrix.m[7] = 0;
    delta.x = *(u16 *)(target + 0xC4) - *(u16 *)(viewer + 0xC4);
    delta.y = *(u16 *)(target + 0xC6) - *(u16 *)(viewer + 0xC6);
    delta.z = *(u16 *)(target + 0xC8) - *(u16 *)(viewer + 0xC8);
    matrix.m[0] = 0x1000;
    RotMatrixY(0x800 - *(s16 *)(viewer + 0x56), &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    RotTrans(&delta, local, flag);

    flags = (u32)local[0] >> 31;
    if (local[1] < 0) {
        flags |= 4;
    }
    if (local[2] < 0) {
        flags |= 0x10;
    } else if ((ABS_80030418(local[0]) << (9 - shifts[0])) < local[2]) {
        flags |= 2;
    }
    limit = ABS_80030418(local[1]) << (9 - shifts[1]);
    if (limit < ABS_80030418(local[2])) {
        flags |= 8;
    }
    limit = ABS_80030418(local[2]) << (9 - shifts[2]);
    if (limit < ABS_80030418(local[0])) {
        flags |= 0x20;
    }
    return flags;
}
#undef ABS_80030418


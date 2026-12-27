#include "common.h"
#include "rock_neo/player_work.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 pad;
} Offset_8002FEA4;

/* Moves an actor forward/up/sideways relative to its heading (0x56): adds the offset to
   the 16.16 position at 0x1C and refreshes the s16 position at 0x14. The three
   distances are in 1/16 of a position unit. */
void Obj_move_by_heading(u8 *actor, s16 forward, s16 up, s16 side) {
    Offset_8002FEA4 Vec_offset_by_heading();
    void Vec_fixed_to_short();
    Offset_8002FEA4 offset;

    offset = Vec_offset_by_heading(*(s16 *)(actor + 0x56), forward, up, side);
    *(s32 *)(actor + 0x1C) += offset.x;
    *(s32 *)(actor + 0x20) += offset.y;
    *(s32 *)(actor + 0x24) += offset.z;
    Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
}

/* The same move as Obj_move_by_heading applied to the player's saved position (0x428, rounded
   into 0x438), which the player code copies from and back to 0x1C and 0x14. */
void Pl_place_move_by_heading(u8 *actor, s16 forward, s16 up, s16 side) {
    Offset_8002FEA4 Vec_offset_by_heading();
    void Vec_fixed_to_short();
    Offset_8002FEA4 offset;

    offset = Vec_offset_by_heading(*(s16 *)(actor + 0x56), forward, up, side);
    *(s32 *)(actor + 0x428) += offset.x;
    *(s32 *)(actor + 0x42c) += offset.y;
    *(s32 *)(actor + 0x430) += offset.z;
    Vec_fixed_to_short(actor + 0x428, actor + 0x438);
}

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 pad;
} Offset_8002FFC4;

/* The same move for any 16.16 position and any heading: moves position, then writes it
   rounded to the three s16 at shortPos. */
void Vec_move_by_heading(void *shortPos, Offset_8002FFC4 *position, s32 heading, s16 forward, s16 up, s16 side) {
    Offset_8002FFC4 Vec_offset_by_heading();
    void Vec_fixed_to_short();
    Offset_8002FFC4 offset;

    offset = Vec_offset_by_heading(heading, forward, up, side);
    position->x += offset.x;
    position->y += offset.y;
    position->z += offset.z;
    Vec_fixed_to_short(position, shortPos);
}

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 pad;
} Offset_80030058;

/* Returns (forward, up, side) turned to a heading (0x1000 is a full turn; heading 0 faces
   -Z) as a 16.16 world offset. The inputs are in 1/16 of a world unit. */
Offset_80030058 Vec_offset_by_heading(s32 heading, s16 forward, s16 up, s16 side) {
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

/* Rounds a 16.16 fixed-point x, y, z to three s16, halves upward. Used all over to
   refresh an object's s16 position (0x14) from its fine one (0x1C). */
void Vec_fixed_to_short(void *fixed, void *out) {
    s32 x;
    s32 y;
    s32 z;

    x = M2C_FIELD(fixed, s32 *, 0);
    M2C_FIELD(out, s16 *, 0) = (s16) ((x >> 0x10) + ((x >> 0xF) & 1));
    y = M2C_FIELD(fixed, s32 *, 4);
    M2C_FIELD(out, s16 *, 2) = (s16) ((y >> 0x10) + ((y >> 0xF) & 1));
    z = M2C_FIELD(fixed, s32 *, 8);
    M2C_FIELD(out, s16 *, 4) = (s16) ((z >> 0x10) + ((z >> 0xF) & 1));
}

/* Turns a 32-bit position about a centre point by the given rotation matrix, in place. */
void Vec_rotate_about(void *matrix, s32 *position, s32 *centre) {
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

/* Returns the 3D distance between the s16 positions (0x14) of two objects. */
s32 Obj_distance(u8 *from, u8 *to) {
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

/* Returns the 3D distance between two s16 x, y, z points; stage code uses it to
   measure path segments. */
s32 Vec_distance(u8 *from, u8 *to) {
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

/* Returns the distance between two s16 points on the ground plane (y ignored). */
s32 Vec_distance_xz(s16 *from, s16 *to) {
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

/* Returns that ground-plane distance squared, for range tests without a square root. */
s32 Vec_distance_xz_sq(s16 *from, s16 *to) {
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

/* Where the target's 0xC4 point lies as seen from the viewer's, facing the viewer's heading
   (0x56). Angles only: nothing tests whether something blocks the view. Writes the
   target's position in the viewer's space to local and returns bits: 1 x negative, 4 y
   negative (higher), 0x10 behind; 2 ahead and within the sideways angle, 8 within the
   vertical angle of the forward axis, 0x20 within an angle of the side axis. Each angle
   has tangent 2^(shifts[i] - 9). */
u32 Obj_aim_bearing_flags(u8 *viewer, PLAYER_WORK *target, s16 *shifts, s32 *local) {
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
    delta.x = (u16)target->aim_x - *(u16 *)(viewer + 0xC4);
    delta.y = (u16)target->aim_y - *(u16 *)(viewer + 0xC6);
    delta.z = (u16)target->aim_z - *(u16 *)(viewer + 0xC8);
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


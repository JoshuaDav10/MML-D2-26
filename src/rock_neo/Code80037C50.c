#include "common.h"

/* Keep these routines in link order. */
/* Queue the grid cell of a breakable object for the collapse pass. */
void func_80037C50(u16 id) {
    typedef struct { s16 x, y, z, pad; s32 pad2; } Rec_80037C50;
    extern Rec_80037C50 STAGE_IDX_LOAD_ADDRESS[];
    extern u16 D_8009A378[];
    extern u16 D_80097D24;
    s32 n;
    s32 v;

    if (id < 0x800) {
        D_8009A378[D_80097D24] = (((STAGE_IDX_LOAD_ADDRESS[id].x + 0x8000) >> 9) - *(u8 *)0x1F800040) +
            ((((STAGE_IDX_LOAD_ADDRESS[id].z + 0x8000) >> 9) - *(u8 *)0x1F800041) << 8);
        D_80097D24++;
    }
}

/* Collapse one queued grid cell, spreading to neighbouring cells of the same object. */
void func_80037CD8(u16 cell) {
    typedef struct { u16 life; u16 pad[5]; } Life_80037CD8;
    typedef struct { u16 *info; s32 pad[2]; } Ref_80037CD8;
    extern Ref_80037CD8 D_8015C008[];
    extern s8 D_80089EEC[];
    extern s8 D_80089EF4[];
    extern s8 D_80089EFC[];
    extern s8 D_80089F00[];
    extern u16 D_8009A378[];
    extern u16 D_80097D24;
    extern Life_80037CD8 D_8015C006[];
    s32 n;
    void func_80037818();
    u32 cx;
    u32 cz;
    u32 x;
    u32 z;
    u32 i;
    s32 obj;
    u16 id;
    u8 unused[8];

    cz = cell >> 8;
    cx = cell & 0xFF;
    id = *(u16 *)(*(s16 **)0x1F800048 + cx + cz * *(u16 *)0x1F800044);
    i = 0;
    if (D_8015C006[id].life & 0xFFF) {
        for (; i < 8; i++) {
            x = cx + D_80089EEC[i];
            z = cz + D_80089EF4[i];
            if (x < *(u16 *)0x1F800044 && z < *(u16 *)0x1F800046) {
                obj = *(*(s16 **)0x1F800048 + x + z * *(u16 *)0x1F800044);
                if ((u32)(obj - 1) < 0x7FF && obj == id) {
                    D_8009A378[D_80097D24] = x + (z << 8);
                    D_80097D24++;
                }
            }
        }
        func_80037818(id);
    } else {
        D_80097D24--;
        for (; i < 4; i++) {
            x = cx + D_80089EFC[i];
            z = cz + D_80089F00[i];
            if (x < *(u16 *)0x1F800044 && z < *(u16 *)0x1F800046) {
                obj = *(*(s16 **)0x1F800048 + x + z * *(u16 *)0x1F800044);
                if ((u32)(obj - 1) < 0x7FF && obj != id &&
                    D_8015C008[obj].info[1] == D_8015C008[id].info[1] &&
                    (D_8015C006[obj].life & 0xFFF)) {
                    D_8009A378[D_80097D24] = x + (z << 8);
                    D_80097D24++;
                }
            }
        }
    }
}

/* Run the collapse pass until no queued grid cell is left. */
void func_80037F60(void) {
    extern u16 D_8009A376[];
    extern u16 D_80097D24;
    void func_80037CD8(u16);

    while (D_80097D24 != 0) {
        func_80037CD8(D_8009A376[D_80097D24]);
    }
}

/* Rebuild the camera matrix and position from a target, distance, pitch and yaw. */
void func_80037FB4(s32 *target, s32 dist, s32 pitch, s32 yaw) {
    typedef struct { s32 x, y, z, pad; } Vec_80037FB4;
    typedef struct { s32 m[8]; } Mat_80037FB4;
    typedef struct { s32 x, y, z; } Pos_80037FB4;
    extern Vec_80037FB4 D_80098678;
    extern s32 D_80098688;
    extern s32 D_8009868C;
    extern s32 D_80098690;
    extern s16 D_800A3A10[];
    extern s16 D_800A3A12;
    extern s16 D_800A3A14;
    extern s32 D_800A39F0;
    extern s32 D_800A39F4;
    extern s32 D_800A39F8;
    extern Vec_80037FB4 D_800A3A00;
    void RotMatrixYXZ();
    void TransposeMatrix();
    void ApplyMatrixLV();
    s32 rsin();
    s32 rcos();
    Vec_80037FB4 vec;
    s32 scaled;

    D_80098678 = *(Vec_80037FB4 *)target;
    D_800A3A10[0] = -yaw & 0xFFF;
    D_80098688 = dist;
    D_8009868C = pitch;
    D_80098690 = yaw;
    D_800A3A12 = pitch & 0xFFF;
    D_800A3A14 = 0;
    RotMatrixYXZ(D_800A3A10, 0x1F8000C0);
    TransposeMatrix(0x1F8000C0, 0x1F8000E0);
    scaled = dist << *(u8 *)0x1F800074;
    vec.x = (-target[0] << *(u8 *)0x1F800074) + ((((scaled * rsin(pitch)) >> 12) * rcos(yaw)) >> 12);
    vec.y = (-target[1] << *(u8 *)0x1F800074) + ((scaled * rsin(yaw)) >> 12);
    vec.z = (-target[2] << *(u8 *)0x1F800074) + ((((scaled * rcos(pitch)) >> 12) * rcos(yaw)) >> 12);
    ApplyMatrixLV(0x1F8000E0, &vec, 0x1F8000F4);
    *(Mat_80037FB4 *)0x1F800008 = *(Mat_80037FB4 *)0x1F8000E0;
    vec.x = ((((dist * rsin(pitch)) >> 12) * rcos(yaw)) >> 12) - target[0];
    vec.y = ((dist * rsin(yaw)) >> 12) - target[1];
    vec.z = ((((dist * rcos(pitch)) >> 12) * rcos(yaw)) >> 12) - target[2];
    D_800A3A00 = *(Vec_80037FB4 *)&D_800A39F0;
    D_800A39F0 = *(s16 *)0x1F800028 = -vec.x;
    D_800A39F4 = *(s16 *)0x1F80002A = -vec.y;
    D_800A39F8 = *(s16 *)0x1F80002C = -vec.z;
    ApplyMatrixLV(0x1F8000E0, &vec, &vec);
    *(s32 *)0x1F800030 = vec.x;
    *(s32 *)0x1F800034 = vec.y;
    *(s32 *)0x1F800038 = vec.z;
}

/* Set the camera target position and rebuild the camera from it. */
void func_80038324(s32 *target, s32 dist, s32 pitch, s32 yaw) {
    typedef struct { s32 x, y, z, pad; } Vec_80038324;
    extern Vec_80038324 D_800A39A0;
    void func_80037FB4();

    D_800A39A0 = *(Vec_80038324 *)target;
    func_80037FB4(target, dist, pitch, yaw);
}

/* Point the camera from an eye position at a target and rebuild it. */
void func_80038370(s32 *eye, s32 *target) {
    typedef struct { s32 x, y, z, pad; } Vec_80038370;
    extern Vec_80038370 D_800A39A0;
    s32 SquareRoot0();
    s32 ratan2();
    void func_80037FB4();
    u8 unused[0x60];
    s32 dx;
    s32 dz;
    s32 sq;
    s32 dist;
    s32 yaw;

    D_800A39A0 = *(Vec_80038370 *)eye;
    dx = eye[0] - target[0];
    dz = eye[2] - target[2];
    sq = dx * dx + dz * dz;
    dist = SquareRoot0(sq);
    if (dist != 0) {
        dist = (sq / dist + dist) >> 1;
    }
    yaw = ratan2(target[0] - eye[0], target[2] - eye[2]) + 0x800;
    func_80037FB4(eye, dist, yaw, -ratan2(target[1] - eye[1], dist));
}

/* Stores a new position in D_800A39A0 and refreshes the camera from it. */
void func_800384A4(void *position, void *target) {
    typedef struct { s32 x, y, z, pad; } Vector_800384A4;
    extern Vector_800384A4 D_800A39A0;
    void func_80038370();

    D_800A39A0 = *(Vector_800384A4 *)position;
    func_80038370(position, target);
}

/* Builds the view matrix in the scratchpad from the camera position and angles. */
void func_800384F0(void *position, s32 angleX, s32 angleY) {
    typedef struct { s32 x, y, z, pad; } Vec_800384F0;
    typedef struct { s16 m[3][3]; s32 t[3]; } Matrix_800384F0;
    extern s16 D_800A3A10[];
    extern s32 D_800A39F0;
    extern s32 D_800A39F4;
    extern s32 D_800A39F8;
    void RotMatrixYXZ();
    void TransposeMatrix();
    void ApplyMatrixLV();
    Vec_800384F0 offset;
    s32 x, y, z;

    D_800A3A10[0] = -angleY & 0xFFF;
    D_800A3A10[1] = angleX & 0xFFF;
    D_800A3A10[2] = 0;
    RotMatrixYXZ(D_800A3A10, (Matrix_800384F0 *)0x1F8000C0);
    TransposeMatrix((Matrix_800384F0 *)0x1F8000C0, (Matrix_800384F0 *)0x1F8000E0);
    offset.x = -((Vec_800384F0 *)position)->x;
    offset.y = -((Vec_800384F0 *)position)->y;
    offset.z = -((Vec_800384F0 *)position)->z;
    ApplyMatrixLV((Matrix_800384F0 *)0x1F8000E0, &offset, (s32 *)0x1F8000F4);
    x = -offset.x;
    y = -offset.y;
    z = -offset.z;
    *(s16 *)0x1F800028 = x;
    *(s16 *)0x1F80002A = y;
    *(s16 *)0x1F80002C = z;
    *(Matrix_800384F0 *)0x1F800008 = *(Matrix_800384F0 *)0x1F8000E0;
    D_800A39F0 = (s16)x;
    D_800A39F4 = (s16)y;
    D_800A39F8 = (s16)z;
}

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80037C50", func_80038648);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80037C50", func_80038894);
/* Moves the camera target to the player and runs the distance zoom. */
void func_800392CC(void) {
    typedef struct { u8 pad[0x14]; s16 x, y, z; u8 pad1A[0x3C]; s16 angle; } Player_800392CC;
    extern Player_800392CC Player_work;
    extern u8 D_800A3958[];
    extern s32 D_800A3964;
    extern s32 D_800A3968;
    extern s32 D_800A39A0;
    extern s32 D_800A39A4;
    extern s32 D_800A39A8;
    extern s8 D_800A3960;
    extern u8 D_800A395E;
    extern u16 D_800C0C2A;
    extern s32 D_80097D4C;
    extern s32 D_80097D50;
    extern s32 D_80097D54;
    void func_80037FB4();
    u8 *camera = D_800A3958;
    s32 count;

    D_800A39A0 = Player_work.x;
    D_800A39A4 = Player_work.y - 0xD2;
    D_800A39A8 = Player_work.z;
    D_800A3968 = Player_work.angle + 0x800;
    if (D_80097D4C != 0) {
        count = --D_80097D50;
        if (count == 0) {
            D_80097D4C = 0;
        }
        D_800A3964 = (D_800A3964 * count + D_80097D54 * (16 - count)) >> 4;
    } else if (D_800C0C2A & 1) {
        D_800A395E++;
        if (D_800A395E >= 3) {
            D_800A395E = 1;
        }
        switch (D_800A395E - 1) {
        case 0:
            D_80097D54 = 1200;
            D_80097D50 = 16;
            D_80097D4C = 1;
            break;
        case 1:
            D_80097D54 = 400;
            D_80097D50 = 16;
            D_80097D4C = 1;
            break;
        }
    }
    D_800A3960 = 1;
    *(s32 *)(camera + 0x4C) -= camera[7];
    func_80037FB4(camera + 0x48, *(s32 *)(camera + 0xC), *(s32 *)(camera + 0x10), *(s32 *)(camera + 0x14));
    if (camera[7] != 0) {
        if (camera[7] < 10) {
            camera[7] = 0;
        } else {
            camera[7] -= 10;
        }
    }
}

RODATA_WORDS(D_80010B4C, "0x00000000");

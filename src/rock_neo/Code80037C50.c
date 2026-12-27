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
    void Map_break_burst();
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
        Map_break_burst(id);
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

/* Resets the camera work area and its tuning values, centred on the player. */
void func_80038648(void) {
    typedef struct { s32 x, y, z, pad; } Vector_80038648;
    typedef struct {
        u8 active;          /* 00 */
        u8 lock;            /* 01 */
        u8 unk2;
        u8 unk3;
        u8 unk4;
        u8 unk5;
        u8 zoomStep;        /* 06 */
        u8 drop;            /* 07 */
        u8 mode;            /* 08 */
        s8 modeStep;        /* 09 */
        s8 blend;           /* 0A */
        u8 padB;
        s32 distance;       /* 0C */
        s32 angle;          /* 10 */
        s32 pitch;          /* 14 */
        s32 unk18, unk1C, unk20;
        s32 oldDistance;    /* 24 */
        s32 oldAngle;       /* 28 */
        s32 oldPitch;       /* 2C */
        s32 unk30, unk34, unk38;
        s32 newDistance;    /* 3C */
        s32 newAngle;       /* 40 */
        s32 newPitch;       /* 44 */
        Vector_80038648 target;  /* 48 */
        s32 unk58;
        s32 height;         /* 5C */
        s32 unk60, unk64;
        Vector_80038648 oldTarget; /* 68 */
        s32 unk78, unk7C, unk80, unk84;
        Vector_80038648 newTarget; /* 88 */
    } Camera_80038648;
    typedef struct { u8 pad[0x14]; s16 x, y, z; } Player_80038648;
    extern Player_80038648 Player_work;
    extern Camera_80038648 Camera_work;
    extern s32 D_8009A598[];
    extern u8 D_80097D58[];
    extern s32 D_800A39F0;
    extern s32 D_800A39F4;
    extern s32 D_800A39F8;
    extern s32 D_80097D28;
    extern s32 D_80097D2C;
    extern s32 D_80097D30;
    extern s32 D_80097D34;
    extern s32 D_80097D38;
    extern s32 D_80097D3C;
    extern s32 D_80097D40;
    extern s32 D_80097D44;
    extern s32 D_80097D48;
    extern s32 D_80097D4C;
    extern s32 D_80097D50;
    extern s32 D_80097D54;
    extern s32 D_80098668;
    extern s32 D_8009866C;
    extern s32 D_80098670;
    extern s32 D_80098674;
    extern s32 D_80098678;
    extern s32 D_8009867C;
    extern s32 D_80098680;
    extern s32 D_80098688;
    extern s32 D_8009868C;
    extern s32 D_80098690;
    extern s32 D_80098694;
    extern s32 D_80098698;

    void func_800177CC();
    void func_80037FB4();
    void func_80039A38();
    void func_800397E8();
    s32 *slot;
    s32 i;
    s32 x, y, z;
    Camera_80038648 *camera = &Camera_work;

    func_800177CC(camera, (u8 *)camera + 0xE0);
    camera->active = 1;
    x = Player_work.x;
    y = Player_work.y;
    z = Player_work.z;
    Camera_work.distance = Camera_work.oldDistance = Camera_work.newDistance = 0x200;
    Camera_work.pitch = Camera_work.oldPitch = Camera_work.newPitch = 0x30;
    Camera_work.height = 0x96;
    Camera_work.lock = 0;
    Camera_work.unk2 = 0;
    Camera_work.unk3 = 0;
    *(s32 *)&Camera_work.unk4 = 0;
    *(s32 *)&Camera_work.mode = 0;
    Camera_work.unk18 = 0;
    Camera_work.unk20 = 0;
    Camera_work.unk1C = 0;
    Camera_work.newAngle = 0;
    Camera_work.oldAngle = 0;
    Camera_work.angle = 0;
    *(s32 *)((u8 *)camera + 0xE0) = 0;
    D_800A39F0 = Camera_work.target.x = Camera_work.oldTarget.x = Camera_work.newTarget.x = x;
    D_800A39F4 = Camera_work.target.y = Camera_work.oldTarget.y = Camera_work.newTarget.y = y;
    D_800A39F8 = Camera_work.target.z = Camera_work.oldTarget.z = Camera_work.newTarget.z = z;
    Camera_work.unk5 = 0;
    Camera_work.zoomStep = 0;
    Camera_work.drop = 0;
    Camera_work.unk4 = 1;
    Camera_work.blend = -1;
    D_80098668 = 0;
    D_8009866C = 0;
    D_80098670 = 0;
    D_80098674 = 0;
    D_80098680 = 0;
    D_8009867C = 0;
    D_80098678 = 0;
    D_80098690 = 0;
    D_8009868C = 0;
    D_80098688 = 0;
    D_80098694 = 0;
    D_80097D28 = 0;
    i = 15;
    slot = D_8009A598;
    for (; i >= 0; i--) {
        *slot-- = 0;
    }
    D_80098698 = 0;
    D_80097D2C = 0x200;
    D_80097D30 = 0x30;
    D_80097D34 = 0x200;
    D_80097D38 = 0x300;
    D_80097D3C = 10;
    D_80097D40 = 20;
    D_80097D44 = 3;
    D_80097D48 = 60;
    D_80097D4C = 1;
    D_80097D50 = 1;
    D_80097D54 = 1200;
    func_80037FB4(&camera->target, camera->distance, camera->angle, camera->pitch);
    func_80039A38(D_80097D58);
    func_800397E8();
}

/* Runs the game camera for one frame: follows, blends or orbits by mode, then rebuilds the view. */
void func_80038894(void) {
    typedef struct { s32 x, y, z, pad; } Vec_80038894;
    typedef struct { s16 x, y, z, pad; } SVec_80038894;
    typedef struct {
        u8 pad0[0x14];
        s16 x, y, z, pad1A;
        u8 pad1C[0x10];
        s16 oldX, oldY, oldZ, pad32;
        u8 pad34[0x22];
        s16 angle;
        u8 pad58[0x5C];
        s16 turn;
        u8 padB6[0x397];
        s8 inside;
    } Player_80038894;
    typedef struct {
        u8 pad0;
        u8 lock, weight, bias, active, mode, zoom, shake, kind, step;
        s8 blend;
        u8 padB;
        s32 dist, pitch, yaw;
        s32 pad18, addPitch, addYaw;
        s32 fromDist, fromPitch, fromYaw;
        s32 baseDist, basePitch, baseYaw;
        s32 toDist, toPitch, toYaw;
        Vec_80038894 target;
        Vec_80038894 offset;
        Vec_80038894 from;
        Vec_80038894 base;
        Vec_80038894 to;
        Vec_80038894 eye;
        u8 padA8[0x38];
        Player_80038894 *actor;
    } Camera_80038894;
    typedef struct { u8 paused; u8 pad[0x1F]; } Scene_80038894;
    extern Camera_80038894 Camera_work;
    extern u8 D_800A395C;
    extern u8 D_800A395D;
    extern u8 D_800A395E;
    extern Player_80038894 Player_work;
    extern Scene_80038894 Scene_work;
    extern u16 D_800C0D92;
    extern s32 D_80098668;
    extern s32 D_8009866C;
    extern s32 D_80098694;
    extern s32 D_80097D28;
    extern s32 D_80097D2C;
    extern s32 D_80097D48;
    extern s32 D_80097D5C;
    extern s32 D_80097D60;
    extern SVec_80038894 D_80098660;
    void func_80039A60();
    void Sce_camera_apply();
    void func_800392CC();
    void func_80039A38();
    s32 Camera_angle_gap();
    s32 Camera_angle_follow();
    s32 func_80049C54();
    Camera_80038894 *camera = &Camera_work;
    Vec_80038894 point;
    Vec_80038894 unused; /* never used: only the stack frame shows it */
    s32 current;
    s32 goal;
    s32 step;
    s32 basePitch;
    s32 viewPitch;
    s32 total;
    s32 weight;
    s32 rest;
    s32 x, y;
    s32 dist, pitch, yaw;

    func_80039A60();
    if (D_800A395C != 1) {
        Sce_camera_apply();
        D_80098668 = 0;
        return;
    }
    D_80098668++;
    if (D_800A395E != 0) {
        func_800392CC();
        D_8009866C = D_800A395E;
        return;
    }
    switch (D_800A395D) {
    case 0:
        if (camera->blend >= 0) {
            if (Scene_work.paused == 0 &&
                (*(s32 *)&Player_work.x != *(s32 *)&Player_work.oldX || Player_work.z != Player_work.oldZ)) {
                camera->to.x = Player_work.x;
                camera->to.y = Player_work.y - camera->offset.y;
                camera->to.z = Player_work.z;
            }
            if (camera->blend != 0) {
                camera->blend += camera->step;
                if (camera->blend < 0) {
                    camera->blend = 0;
                }
                weight = camera->blend;
                camera->dist = (camera->fromDist * weight + camera->toDist * (0x40 - weight)) >> 6;
                camera->yaw = (camera->fromYaw * weight + camera->toYaw * (0x40 - weight)) >> 6;
                camera->target.y = (camera->from.y * weight + camera->to.y * (0x40 - weight)) >> 6;
                if (camera->kind == 3) {
                    camera->pitch = Player_work.angle + 0x800;
                } else {
                    camera->pitch = (camera->fromPitch * weight + camera->toPitch * (0x40 - weight)) >> 6;
                }
                camera->target.x = (camera->from.x * weight + camera->to.x * (0x40 - weight)) >> 6;
                camera->target.z = (camera->from.z * weight + camera->to.z * (0x40 - weight)) >> 6;
            } else {
                camera->blend = -1;
                camera->dist = camera->toDist;
                camera->yaw = camera->toYaw;
                camera->target.y = camera->to.y;
                if (camera->kind == 3) {
                    camera->pitch = Player_work.angle + 0x800;
                } else {
                    camera->pitch = camera->toPitch;
                }
                camera->target.x = camera->to.x;
                camera->target.z = camera->to.z;
                if (camera->lock == 2) {
                    camera->lock = 0;
                }
            }
        } else if (camera->lock == 0) {
            if (camera->kind == 3) {
                camera->pitch = Player_work.angle + 0x800;
            } else {
                camera->target.x = Player_work.x;
                camera->target.y = Player_work.y - camera->offset.y;
                camera->target.z = Player_work.z;
                if (D_80098668 == 1) {
                    camera->pitch = Player_work.angle + 0x800;
                } else {
                    D_80098694 = __builtin_abs(Player_work.turn);
                    if (D_80098694 != 0) {
                        if (D_80098694 >= 0x48) {
                            D_80097D28 += 6;
                            if (D_80097D28 >= 0x48) {
                                D_80097D28 = 0x48;
                            }
                        } else {
                            D_80097D28 = D_80098694 * 7 / 8;
                        }
                    } else {
                        s32 behind = Camera_angle_gap(Player_work.angle + 0x800, camera->pitch);

                        if (behind >= 0x200) {
                            D_80097D28 = 0x80;
                        } else {
                            D_80097D28 = behind / 4;
                            if (D_80097D28 < 0x18) {
                                D_80097D28 = 0x18;
                            }
                        }
                    }
                    camera->pitch = Camera_angle_follow(Player_work.angle + 0x800, D_80097D28, 0x200);
                }
                if (Player_work.inside == 1) {
                    D_80098660.x = camera->eye.x;
                    D_80098660.y = camera->eye.y;
                    D_80098660.z = camera->eye.z;
                    if (func_80049C54(&D_80098660, &D_80098660, &D_80097D60, 0xFFFF) == 0) {
                        D_80097D48 = 0x3C;
                        D_80097D2C += 0xA;
                    } else if (D_80097D48 == 0) {
                        D_80097D2C -= 0xA;
                    } else {
                        D_80097D48--;
                    }
                } else if (D_80097D48 == 0) {
                    D_80097D2C -= 0xA;
                } else {
                    D_80097D48--;
                }
                if (D_80097D2C > 0x300) {
                    D_80097D2C = 0x300;
                }
                if (D_80097D2C < 0x200) {
                    D_80097D2C = 0x200;
                }
                camera->dist = D_80097D2C;
            }
        }
        break;
    case 1:
        if (D_800C0D92 & 0x400) {
            camera->mode = 2;
        }
        break;
    case 2:
        if (D_800C0D92 & 0x400) {
            camera->mode = 3;
        }
        if (camera->actor != 0) {
            camera->target.x = camera->actor->x;
            camera->target.y = camera->actor->y - camera->offset.y;
            camera->target.z = camera->actor->z;
            camera->pitch = camera->actor->angle + 0x800;
        }
        break;
    case 3:
        if (D_800C0D92 & 0x400) {
            camera->mode = 5;
            goto behind;
        } else if (camera->actor != 0) {
            camera->target.x = camera->actor->x;
            camera->target.y = camera->actor->y - camera->offset.y;
            camera->target.z = camera->actor->z;
        }
        break;
    case 4:
        current = camera->pitch & 0xFFF;
        goal = (Player_work.angle + 0x800) & 0xFFF;
        if (current < goal) {
            s32 gap = goal - current;
            s32 wrapped;

            if (gap <= 0x60) {
                goto arrived;
            }
            wrapped = goal - 0x1000;
            if (gap < current - wrapped) {
                step = 0x60;
            } else {
                step = -0x60;
            }
        } else {
            s32 gap;
            s32 wrapped;

            if (current == goal) {
                goto arrived;
            }
            gap = current - goal;
            if (gap <= 0x60) {
                goto arrived;
            }
            wrapped = current - 0x1000;
            if (gap < goal - wrapped) {
                step = -0x60;
            } else {
                step = 0x60;
            }
        }
        goto turn;
    arrived:
        camera->pitch = goal;
        func_80039A38(&D_80097D5C);
        goto follow;
    turn:
        camera->pitch += step;
    follow:
        camera->target.x = Player_work.x;
        camera->target.y = Player_work.y - camera->offset.y;
        camera->target.z = Player_work.z;
        break;
    case 5:
    default:
        if (D_800C0D92 & 0x400) {
            camera->mode = 0;
        }
    behind:
        camera->target.x = Player_work.x;
        camera->target.y = Player_work.y - camera->offset.y;
        camera->target.z = Player_work.z;
        camera->pitch = Player_work.angle + 0x800;
        break;
    case 6:
        break;
    }
    total = 0x100 - camera->bias;
    weight = camera->weight;
    rest = total - weight;
    if (weight != 0) {
        pitch = camera->pitch;
        basePitch = camera->basePitch;
        if (pitch < basePitch) {
            s32 gap = basePitch - pitch;
            s32 wrapped;
            s32 other;

            wrapped = basePitch - 0x1000;
            other = pitch - wrapped;
            if (other < gap) {
                pitch += 0x1000;
            }
        } else {
            s32 gap = pitch - basePitch;
            s32 wrapped;
            s32 other;

            wrapped = pitch - 0x1000;
            other = basePitch - wrapped;
            if (other < gap) {
                pitch = wrapped;
            }
        }
        x = (camera->base.x * rest + camera->target.x * weight) / total;
        y = (camera->base.y * rest + camera->target.y * weight) / total;
        dist = (camera->baseDist * rest + camera->dist * weight) / total;
        viewPitch = (camera->basePitch * rest + pitch * weight) / total;
        yaw = (camera->baseYaw * rest + camera->yaw * weight) / total;
        point.x = x;
        point.y = y;
        point.z = (camera->base.z * rest + camera->target.z * weight) / total;
        func_80037FB4((s32 *)&point, dist, viewPitch, yaw);
    } else {
        camera->target.y -= camera->shake;
        func_80037FB4((s32 *)&camera->target, camera->dist, camera->pitch + camera->addPitch, camera->yaw + camera->addYaw);
        if (camera->shake != 0) {
            if (camera->shake < 10) {
                camera->shake = 0;
            } else {
                camera->shake -= 10;
            }
        }
    }
}

/* Moves the camera target to the player and runs the distance zoom. */
void func_800392CC(void) {
    typedef struct { u8 pad[0x14]; s16 x, y, z; u8 pad1A[0x3C]; s16 angle; } Player_800392CC;
    extern Player_800392CC Player_work;
    extern u8 Camera_work[];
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
    u8 *camera = Camera_work;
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

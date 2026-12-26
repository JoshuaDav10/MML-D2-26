#include "common.h"

/* Keep these routines in link order. */
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80052674", func_80052674);
/* Moves an actor carried by another object and applies the corrected position on each hit axis. */
s32 func_80052970(void *arg0, void *arg1, s32 index, s32 flags) {
    typedef struct {
        s32 x;
        s32 y;
        s32 z;
        s32 pad;
    } Vec_80052970;
    typedef struct {
        u8 pad0;
        u8 kind;
        u8 pad2[0x12];
        u8 pos[8];
        Vec_80052970 fine;
        u8 pad2C[8];
        Vec_80052970 prevFine;
        u8 pad44[0x34];
        s32 offset;
    } Actor_80052970;
    void func_800536B0();
    void func_8004B3C0();
    s32 func_8002FE74();
    s32 func_80052674();
    void func_800534E0();
    s32 func_80052B04();
    void func_80030150();
    Actor_80052970 *actor = arg1;
    s32 unused[8];
    Vec_80052970 now;
    Vec_80052970 before;
    Vec_80052970 from;
    Vec_80052970 to;
    s32 unused2[4];
    s32 flat;
    s32 hit;

    func_800536B0(arg0, &from, &to, index);
    func_8004B3C0(actor->offset);
    hit = 0;
    flat = (func_8002FE74(actor->kind) == 0) << 15;
    if (func_80052674(actor, arg0, &from, flags, flat) != 0) {
        now = actor->fine;
        before = actor->prevFine;
        func_800534E0(arg0, actor, &from, &to, &now, &before);
        hit = func_80052B04(arg0, &from, &now, &before, flags, flat);
        if (hit != 0) {
            if (hit & 0x300) {
                actor->fine.x = now.x;
            }
            if (hit & 0xC00) {
                actor->fine.z = now.z;
            }
            if (hit & 0x3000) {
                actor->fine.y = now.y;
            }
            func_80030150(&actor->fine, actor->pos);
        }
    }
    return hit;
}

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80052674", func_80052B04);
/* Carries an actor along with the object it stands on, including the object's rotation. */
void func_80053158(void *arg0, void *arg1) {
    typedef struct {
        s32 x;
        s32 y;
        s32 z;
        s32 pad;
    } Vec_80053158;
    typedef struct {
        s16 x;
        s16 y;
        s16 z;
        s16 pad;
    } Angle_80053158;
    typedef struct {
        u8 pad0;
        u8 kind;
        u8 pad2[0x12];
        u8 pos[8];
        Vec_80053158 fine;
        u8 pad2C[8];
        Vec_80053158 prevFine;
        u8 pad44[0x10];
        Angle_80053158 angle;
        Angle_80053158 prevAngle;
    } Actor_80053158;
    void RotMatrix();
    void RotMatrixYXZ();
    void func_800301A8();
    void func_80030150();
    Actor_80053158 *rider = arg0;
    Actor_80053158 *base = arg1;
    s32 matrix[8];
    Vec_80053158 spot;
    Vec_80053158 now;
    Vec_80053158 before;
    Angle_80053158 rot;
    Angle_80053158 inverse;

    if (base->kind < 0x80) {
        spot = rider->fine;
        now = base->fine;
        before = base->prevFine;
        if (*(s32 *)&base->angle & 0x0FFF0FFF) {
            inverse.x = -base->prevAngle.x;
            inverse.y = -base->prevAngle.y;
            inverse.z = -base->prevAngle.z;
            RotMatrix(&inverse, matrix);
            func_800301A8(matrix, &spot, &before);
            rot.x = base->angle.x;
            rot.y = base->angle.y;
            rot.z = base->angle.z;
            RotMatrixYXZ(&rot, matrix);
            func_800301A8(matrix, &spot, &before);
        }
        rider->fine.x = spot.x + now.x - before.x;
        rider->fine.y = spot.y + now.y - before.y;
        rider->fine.z = spot.z + now.z - before.z;
        func_80030150(&rider->fine, rider->pos);
        *(u16 *)((u8 *)rider + 0x56) += *(u16 *)&base->angle.y - *(u16 *)&base->prevAngle.y;
    }
}

/* Carries the player's second position along with the object it stands on, including the object's rotation. */
void func_8005331C(void *arg0, void *arg1) {
    typedef struct {
        s32 x;
        s32 y;
        s32 z;
        s32 pad;
    } Vec_8005331C;
    typedef struct {
        s16 x;
        s16 y;
        s16 z;
        s16 pad;
    } Angle_8005331C;
    typedef struct {
        u8 pad0;
        u8 kind;
        u8 pad2[0x12];
        u8 pos[8];
        Vec_8005331C fine;
        u8 pad2C[8];
        Vec_8005331C prevFine;
        u8 pad44[0x10];
        Angle_8005331C angle;
        Angle_8005331C prevAngle;
    } Actor_8005331C;
    typedef struct {
        u8 pad0[0x428];
        Vec_8005331C fine;
        u8 pos[8];
        u8 pad440[2];
        u16 heading;
    } Rider_8005331C;
    void RotMatrix();
    void RotMatrixYXZ();
    void func_800301A8();
    void func_80030150();
    Rider_8005331C *rider = arg0;
    Actor_8005331C *base = arg1;
    s32 matrix[8];
    Vec_8005331C spot;
    Vec_8005331C now;
    Vec_8005331C before;
    Angle_8005331C rot;
    Angle_8005331C inverse;

    if (base->kind < 0x80) {
        spot = rider->fine;
        now = base->fine;
        before = base->prevFine;
        if (*(s32 *)&base->angle & 0x0FFF0FFF) {
            inverse.x = -base->prevAngle.x;
            inverse.y = -base->prevAngle.y;
            inverse.z = -base->prevAngle.z;
            RotMatrix(&inverse, matrix);
            func_800301A8(matrix, &spot, &before);
            rot.x = base->angle.x;
            rot.y = base->angle.y;
            rot.z = base->angle.z;
            RotMatrixYXZ(&rot, matrix);
            func_800301A8(matrix, &spot, &before);
        }
        rider->fine.x = spot.x + now.x - before.x;
        rider->fine.y = spot.y + now.y - before.y;
        rider->fine.z = spot.z + now.z - before.z;
        func_80030150(&rider->fine, rider->pos);
        rider->heading += *(u16 *)&base->angle.y - *(u16 *)&base->prevAngle.y;
    }
}

/* Adds a carrying object's translation and rotation to a pending position. */
void func_800534E0(void *arg0, void *unused, void *now, void *before, void *start, void *result) {
#define p ((Vec_800534E0 *)now)
#define s ((Vec_800534E0 *)result)
    typedef struct {
        s32 x;
        s32 y;
        s32 z;
        s32 pad;
    } Vec_800534E0;
    typedef struct {
        s16 x;
        s16 y;
        s16 z;
        s16 pad;
    } Angle_800534E0;
    typedef struct {
        u8 pad0[0x54];
        Angle_800534E0 angle;
        Angle_800534E0 prevAngle;
    } Actor_800534E0;
    void RotMatrix();
    void RotMatrixYXZ();
    void func_800301A8();
    Actor_800534E0 *base = arg0;
    Vec_800534E0 *q = before;
    Vec_800534E0 *r = start;
    s32 matrix[8];
    Vec_800534E0 spot;
    Angle_800534E0 rot;
    Angle_800534E0 inverse;

    s->x += p->x - q->x;
    s->y += p->y - q->y;
    s->z += p->z - q->z;
    if (*(s32 *)&base->angle & 0x0FFF0FFF) {
        inverse.x = -base->prevAngle.x & 0xFFF;
        inverse.y = -base->prevAngle.y & 0xFFF;
        inverse.z = -base->prevAngle.z & 0xFFF;
        rot.x = base->angle.x & 0xFFF;
        rot.y = base->angle.y & 0xFFF;
        rot.z = base->angle.z & 0xFFF;
        if (inverse.x != -rot.x || inverse.y != -rot.y || inverse.z != -rot.z) {
            spot = *r;
            RotMatrix(&inverse, matrix);
            func_800301A8(matrix, &spot, p);
            RotMatrixYXZ(&rot, matrix);
            func_800301A8(matrix, &spot, p);
            s->x += spot.x - r->x;
            s->y += spot.y - r->y;
            s->z += spot.z - r->z;
        }
    }
#undef p
#undef s
}

/* Fetches the current and previous positions of an actor or of one of its sub-points. */
void func_800536B0(void *arg, void *now, void *before, s32 index) {
    typedef struct {
        s32 x;
        s32 y;
        s32 z;
        s32 pad;
    } Vec_800536B0;
    typedef struct {
        s16 x;
        s16 y;
        s16 z;
        s16 pad;
    } Point_800536B0;
    typedef struct {
        u8 pad0[0x1C];
        Vec_800536B0 fine;
        u8 pad2C[8];
        Vec_800536B0 prevFine;
        u8 pad44[0x13C];
        Point_800536B0 points[1];
    } Actor_800536B0;
    Actor_800536B0 *actor = arg;
    Vec_800536B0 *out = now;
    Vec_800536B0 *old = before;

    if (index < 0) {
        *out = actor->fine;
        *old = actor->prevFine;
    } else {
        out->x = actor->points[index].x << 16;
        out->y = actor->points[index].y << 16;
        out->z = actor->points[index].z << 16;
        old->x = actor->prevFine.x + (out->x - actor->fine.x);
        old->y = actor->prevFine.y + (out->y - actor->fine.y);
        old->z = actor->prevFine.z + (out->z - actor->fine.z);
    }
}


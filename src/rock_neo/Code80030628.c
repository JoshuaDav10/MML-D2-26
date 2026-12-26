#include "common.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
#define ABS_80030628(x) ((x) < 0 ? -(x) : (x))

/* Puts the target in the space of a given heading from the viewer and returns which cone limits it is outside of. */
u32 func_80030628(u8 *viewer, u8 *target, s16 *shifts, s32 *local, s16 heading) {
    typedef struct {
        s32 m[8];
    } Matrix_80030628;
    typedef struct {
        s16 x;
        s16 y;
        s16 z;
        s16 pad;
    } Delta_80030628;
    void RotMatrixY();
    void SetRotMatrix();
    void SetTransMatrix();
    void RotTrans();
    Matrix_80030628 matrix;
    Delta_80030628 delta;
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
    delta.x = *(u16 *)(target + 0x14) - *(u16 *)(viewer + 0x14);
    delta.y = *(u16 *)(target + 0x16) - *(u16 *)(viewer + 0x16);
    matrix.m[0] = 0x1000;
    delta.z = *(u16 *)(target + 0x18) - *(u16 *)(viewer + 0x18);
    RotMatrixY(0x800 - heading, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    RotTrans(&delta, local, flag);

    flags = (u32)local[0] >> 31;
    if (local[1] < 0) {
        flags |= 4;
    }
    if (local[2] < 0) {
        flags |= 0x10;
    } else if ((ABS_80030628(local[0]) << (9 - shifts[0])) < local[2]) {
        flags |= 2;
    }
    limit = ABS_80030628(local[1]) << (9 - shifts[1]);
    if (limit < ABS_80030628(local[2])) {
        flags |= 8;
    }
    limit = ABS_80030628(local[2]) << (9 - shifts[2]);
    if (limit < ABS_80030628(local[0])) {
        flags |= 0x20;
    }
    return flags;
}
#undef ABS_80030628

/* Tells whether a point is behind (0x10) or above the view cone (2) of a heading. */
#define ABS_8003081C(x) ((x) < 0 ? -(x) : (x))

u32 func_8003081C(u16 *from, u16 *to, s16 *shifts, s16 heading) {
    typedef struct {
        s32 m[8];
    } Matrix_8003081C;
    typedef struct {
        s16 x;
        s16 y;
        s16 z;
        s16 pad;
    } Delta_8003081C;
    typedef struct {
        s32 x;
        s32 y;
        s32 z;
        s32 pad;
    } Local_8003081C;
    void RotMatrixY();
    void SetRotMatrix();
    void SetTransMatrix();
    void RotTrans();
    Matrix_8003081C matrix;
    Delta_8003081C delta;
    Local_8003081C local;
    s32 flag[2];
    u32 flags;

    matrix.m[1] = 0;
    matrix.m[2] = 0x1000;
    matrix.m[3] = 0;
    matrix.m[4] = 0x1000;
    matrix.m[5] = 0;
    matrix.m[6] = 0;
    matrix.m[7] = 0;
    delta.x = to[0] - from[0];
    delta.y = to[1] - from[1];
    delta.z = to[2] - from[2];
    matrix.m[0] = 0x1000;
    RotMatrixY(0x800 - heading, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    RotTrans(&delta, &local, flag);

    flags = 0;
    if (local.z < 0) {
        flags = 0x10;
    } else if ((ABS_8003081C(local.x) << (9 - shifts[0])) < local.z) {
        flags |= 2;
    }
    return flags;
}
#undef ABS_8003081C

/* Aims from one actor to another with the default gravity. */
void func_80030934(s32 from, s32 to, s16 speed, s16 limit) {
    void func_80030968();

    func_80030968(from, to, speed, limit, 0x100);
}

/* Aims an actor's head from its position at a target and resets its turn state. */
void func_80030968(u8 *actor, u8 *target, s16 speed, s16 limit, s16 gravity) {
    void func_800309E0();

    func_800309E0(actor + 0x14, target + 0xC4, actor + 0x44, target + 0xCA, speed, limit, gravity);
    *(s16 *)(actor + 0x50) = 0;
    *(s16 *)(actor + 0x4C) = 0;
    *(s16 *)(actor + 0x4E) = gravity;
}

/* Works out the velocity that throws an object from one point to another at the
   given speed under gravity, and the number of frames the flight takes. */
void func_800309E0(s16 *from, s16 *to, s16 *velocity, s16 *time, s16 speed, s32 limit, s16 gravity) {
    typedef struct {
        s32 x;
        s32 y;
        s32 z;
        s32 pad;
    } Vec_800309E0;
    s32 SquareRoot0();
    Vec_800309E0 delta;
    Vec_800309E0 step;
    s32 distance;
    s32 flat;

    delta.x = to[0] - from[0];
    delta.y = to[1] - from[1];
    delta.z = to[2] - from[2];
    distance = SquareRoot0(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
    flat = SquareRoot0(delta.x * delta.x + delta.z * delta.z);
    if ((s16)limit != 0 && flat >= (s16)limit) {
        flat = (s16)limit;
    }
    if (distance != 0 && speed != 0) {
        step.x = (speed * delta.x << 8) / distance;
        if (flat != 0) {
            step.y = speed * (delta.y << 8) / flat - gravity * (flat >> 1) / speed;
        } else {
            step.y = speed * (delta.y << 8);
        }
        step.z = (speed * delta.z << 8) / distance;
        velocity[0] = step.x;
        velocity[1] = step.y;
        velocity[2] = step.z;
        *time = distance / speed;
    } else {
        velocity[0] = 0;
        velocity[1] = 0;
        velocity[2] = 0;
        *time = 0;
    }
}

/* Returns the aiming angle from one actor to another with the default gravity. */
s16 func_80030CB8(s32 from, s32 to, s16 speed, s16 limit) {
    s16 func_80030CF0();

    return ((s16 (*)())func_80030CF0)(from, to, speed, limit, 0x100);
}

s16 func_80030D30(s32, s32, s16, s16, s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
s16 func_80030CF0(s32 arg0, s32 arg1, s16 arg2, s16 arg3, s16 arg4) {
    return func_80030D30(arg0 + 0x14, arg1 + 0xC4, arg2, arg3, (s32) arg4);
}

/* Returns the pitch needed to reach a target with a projectile of the given speed and gravity. */
s16 func_80030D30(s32 source, s32 target, s16 speed, s16 limit, s32 gravity) {
    typedef struct {
        s32 x;
        s32 y;
        s32 z;
        s32 pad;
    } Delta_80030D30;
    s32 SquareRoot0();
    s16 weight = gravity;
    Delta_80030D30 delta;
    s32 distance;
    s16 angle;
    s32 unused[2];

    delta.x = ((s16 *)target)[0] - ((s16 *)source)[0];
    delta.y = ((s16 *)target)[1] - ((s16 *)source)[1];
    delta.z = ((s16 *)target)[2] - ((s16 *)source)[2];
    distance = SquareRoot0(delta.x * delta.x + delta.z * delta.z);
    if (limit != 0 && distance >= limit) {
        distance = limit;
    }
    if (speed != 0) {
        if (distance != 0) {
            delta.y = speed * (delta.y << 8) / distance - weight * (distance >> 1) / speed;
            angle = 0x400 - ratan2(speed << 8, delta.y);
        } else if (((s16 *)target)[1] > ((s16 *)source)[1]) {
            angle = 0x400;
        } else {
            angle = -0x400;
        }
    } else {
        angle = 0;
    }
    return angle;
}

/* Sets an object's velocity toward a target point at the given speed and records the flight time. */
void func_80030EE8(u8 *object, s16 *target, s16 speed) {
    typedef struct {
        s32 x;
        s32 y;
        s32 z;
        s32 pad;
    } Vector_80030EE8;
    s32 SquareRoot0();
    Vector_80030EE8 delta;
    Vector_80030EE8 velocity;
    s32 distance;
    s32 time;

    delta.x = target[0] - *(s16 *)(object + 0x14);
    delta.y = target[1] - *(s16 *)(object + 0x16);
    delta.z = target[2] - *(s16 *)(object + 0x18);
    distance = SquareRoot0(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
    if (distance != 0) {
        velocity.x = (speed * delta.x << 8) / distance;
        velocity.y = (speed * delta.y << 8) / distance;
        velocity.z = (speed * delta.z << 8) / distance;
        time = distance / speed;
        *(s16 *)(object + 0x44) = velocity.x;
        *(s16 *)(object + 0x46) = velocity.y;
        *(s16 *)(object + 0x48) = velocity.z;
        *(s16 *)(object + 0x4A) = time;
    } else {
        *(s16 *)(object + 0x44) = 0;
        *(s16 *)(object + 0x46) = 0;
        *(s16 *)(object + 0x48) = 0;
        *(s16 *)(object + 0x4A) = 0;
    }
    *(s16 *)(object + 0x4C) = 0;
    *(s16 *)(object + 0x4E) = 0;
    *(s16 *)(object + 0x50) = 0;
}

s32 catan(s32, s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_800310CC(void *arg0, void *arg1) {
    s32 temp_a1;
    s32 temp_v0;
    s32 temp_v1;
    s32 var_v1;

    temp_a1 = M2C_FIELD(arg1, s32 *, 0);
    temp_v1 = (s32) (M2C_FIELD(arg1, s32 *, 8) - M2C_FIELD(arg0, s32 *, 8)) >> 0xC;
    temp_v0 = temp_a1 - M2C_FIELD(arg0, s32 *, 0);
    if (temp_v1 > 0) {
        var_v1 = catan(temp_v0 / temp_v1, temp_a1) + 0x800;
    } else if (temp_v1 < 0) {
        var_v1 = (0x1000 - catan((s32) -temp_v0 / temp_v1, temp_a1)) & 0xFFF;
    } else {
        var_v1 = 0x400;
        if (temp_v0 >= 0) {
            var_v1 = 0xC00;
        }
    }
    return var_v1;
}

/* Returns the heading (0 to 0xFFF) from one point toward another on the ground plane. */
s32 func_80031198(s16 *from, s16 *to) {
    s32 dz = (to[2] - from[2]) << 4;
    s32 dx = (to[0] - from[0]) << 16;
    s32 heading;

    if (dz > 0) {
        heading = ((s32 (*)(s32))catan)(dx / dz) + 0x800;
    } else if (dz < 0) {
        heading = (0x1000 - ((s32 (*)(s32))catan)(-dx / dz)) & 0xFFF;
    } else {
        heading = 0x400;
        if (dx >= 0) {
            heading = 0xC00;
        }
    }
    return heading;
}

s32 ratan2(s32, s32, s16);

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_80031268(void *arg0, void *arg1) {
    s16 temp_a2;

    temp_a2 = M2C_FIELD(arg1, s16 *, 0);
    return ratan2(temp_a2 - M2C_FIELD(arg0, s16 *, 0), M2C_FIELD(arg1, s16 *, 4) - M2C_FIELD(arg0, s16 *, 4), temp_a2) + 0x800;
}

/* Returns the pitch angle from one point toward another. */
s32 func_8003129C(s16 *from, s16 *to) {
    s32 SquareRoot0();
    s32 dx = to[0] - from[0];
    s32 dz = to[2] - from[2];
    s32 distance = SquareRoot0(dx * dx + dz * dz);

    return (0x1000 - ((s32 (*)())ratan2)(distance, to[1] - from[1])) & 0xFFF;
}

/* Sets up a detached part object from one part of its parent actor. */
void func_80031324(u8 *actor, u8 *piece, s16 index) {
    typedef struct {
        s32 w[4];
    } Block_80031324;
    typedef struct { u8 pad0[0x180]; struct { u16 x; u16 y; u16 z; u16 w; } home[1]; } Actor_80031324;
    s32 part;

    *(Block_80031324 *)(piece + 0x8C) = *(Block_80031324 *)(actor + index * 32 + 0x240);
    *(Block_80031324 *)(piece + 0x9C) = *(Block_80031324 *)(actor + index * 32 + 0x250);
    part = *(s32 *)(*(u8 **)(actor + 0x88) + 0x70) + (index + 1) * 0x14;
    *(s32 *)(piece + 0xB4) = 0x808080;
    *(u8 **)(piece + 0xB8) = actor;
    *(s32 *)(piece + 0x88) = part;
    *(s16 *)(piece + 0xAC) = *(s16 *)(piece + 0x14) = (((Actor_80031324 *)actor)->home[index].x);
    *(s16 *)(piece + 0xAE) = *(s16 *)(piece + 0x16) = ((Actor_80031324 *)actor)->home[index].y;
    *(s16 *)(piece + 0xB0) = *(s16 *)(piece + 0x18) = ((Actor_80031324 *)actor)->home[index].z;
    *(s32 *)(piece + 0x1C) = *(s16 *)(piece + 0x14) << 16;
    *(s32 *)(piece + 0x20) = *(s16 *)(piece + 0x16) << 16;
    *(s32 *)(piece + 0x24) = *(s16 *)(piece + 0x18) << 16;
    actor += index * 4;
    piece[0xB] = actor[0xF9];
    *(s8 *)(actor + 0xF9) = -1;
}

/* Claims the first free slot of the 16-entry object pool. */
void *func_80031418(void) {
    typedef struct {
        u8 pad0[2];
        s16 step;
        s32 timer;
        s32 word8;
        s32 wordC;
        s32 word10;
        u8 pad14[0x60];
        s32 word74;
        s32 word78;
        u8 pad7C[0x344];
    } Object_80031418;
    extern s32 D_800987E8;
    extern u8 D_8009F108[];
    Object_80031418 *object;
    typedef struct { s32 bits; } T1418;
    s32 i;
    s32 used = D_800987E8;

    for (i = 0; i < 0x10; i++) {
        object = (Object_80031418 *)D_8009F108 + i;
        if ((used << i) >= 0) {
            object->word10 = 0;
            object->word78 = 0;
            ((T1418 *)&D_800987E8)->bits = D_800987E8 | 0x80000000U >> i;
            object->step = 0;
            object->timer = 0;
            object->wordC = 0;
            object->word8 = 0;
            ((u8 *)object)[6] = 3;
            object->word74 = 0;
            return object;
        }
    }
    return 0;
}

/* Claims the first free slot of the object pool. */
void *func_80031498(void) {
    typedef struct {
        u8 pad0[2];
        s16 step;
        s32 timer;
        s32 word8;
        s32 wordC;
        s32 word10;
        u8 pad14[0x60];
        s32 word74;
        s32 word78;
        u8 pad7C[0x528];
    } Object_80031498;
    extern s32 D_80098B20;
    extern u8 D_800C3580[];
    Object_80031498 *object;
    typedef struct { s32 bits; } T80031498;
    s32 i;
    s32 used = D_80098B20;

    for (i = 0; i < 4; i++) {
        object = (Object_80031498 *)D_800C3580 + i;
        if ((used << i) >= 0) {
            object->word10 = 0;
            object->word78 = 0;
            ((T80031498 *)&D_80098B20)->bits = D_80098B20 | 0x80000000U >> i;
            object->step = 0;
            object->timer = 0;
            object->wordC = 0;
            object->word8 = 0;
            ((u8 *)object)[6] = 3;
            object->word74 = 0;
            return object;
        }
    }
    return 0;
}

/* Claims the first free slot of the object pool. */
void *func_80031518(void) {
    typedef struct {
        u8 pad0[2];
        s16 step;
        s32 timer;
        s32 word8;
        s32 wordC;
        s32 word10;
        u8 pad14[0x60];
        s32 word74;
        s32 word78;
        u8 pad7C[0x90];
    } Object_80031518;
    extern s32 D_800987CC;
    extern u8 D_8009CF88[];
    Object_80031518 *object;
    typedef struct { s32 bits; } T80031518;
    s32 i;
    s32 used = D_800987CC;

    for (i = 0; i < 0x20; i++) {
        object = (Object_80031518 *)D_8009CF88 + i;
        if ((used << i) >= 0) {
            object->word10 = 0;
            object->word78 = 0;
            ((T80031518 *)&D_800987CC)->bits = D_800987CC | 0x80000000U >> i;
            object->step = 0;
            object->timer = 0;
            object->wordC = 0;
            object->word8 = 0;
            ((u8 *)object)[6] = 3;
            object->word74 = 0;
            return object;
        }
    }
    return 0;
}

/* Claims the first free slot of the object pool. */
void *func_80031598(void) {
    typedef struct {
        u8 pad0[2];
        s16 step;
        s32 timer;
        s32 word8;
        s32 wordC;
        s32 word10;
        u8 pad14[0x60];
        s32 word74;
        s32 word78;
        u8 pad7C[0x90];
    } Object_80031518;
    extern s32 D_800989F0;
    extern u8 D_800BFB20[];
    Object_80031518 *object;
    typedef struct { s32 bits; } T80031518;
    s32 i;
    s32 used = D_800989F0;

    for (i = 0; i < 0x10; i++) {
        object = (Object_80031518 *)D_800BFB20 + i;
        if ((used << i) >= 0) {
            object->word10 = 0;
            object->word78 = 0;
            ((T80031518 *)&D_800989F0)->bits = D_800989F0 | 0x80000000U >> i;
            object->step = 0;
            object->timer = 0;
            object->wordC = 0;
            object->word8 = 0;
            ((u8 *)object)[6] = 3;
            object->word74 = 0;
            return object;
        }
    }
    return 0;
}

/* Claims the first free slot of the 64-entry pool tracked by two bit words. */
void *func_80031618(void) {
    typedef struct {
        u8 pad0[2];
        s16 step;
        s32 timer;
        s32 word8;
        s32 wordC;
        s32 word10;
        u8 pad14[0x34];
    } Slot_80031618;
    extern s32 D_80098838[];
    extern u8 D_800A3B40[];
    Slot_80031618 *entry;
    typedef struct { s32 bits; } T1618;
    s32 word;
    s32 i;
    s32 j;

    for (j = 0; j < 2; j++) {
        word = D_80098838[j];
        for (i = 0; i < 0x20; i++) {
            if ((word << i) >= 0) {
                ((T1618 *)&D_80098838[j])->bits = D_80098838[j] | 0x80000000U >> i;
                entry = (Slot_80031618 *)D_800A3B40 + (i + (j << 5));
                entry->step = 0;
                entry->timer = 0;
                entry->wordC = 0;
                entry->word8 = 0;
                ((u8 *)entry)[6] = 3;
                entry->word10 = 0;
                return entry;
            }
        }
    }
    return 0;
}

/* Claims the first free slot of the 16-entry particle pool. */
void *func_800316BC(void) {
    typedef struct {
        u8 pad0[2];
        s16 step;
        s32 timer;
        s32 word8;
        s32 wordC;
        s32 word10;
        u8 pad14[0x10];
    } Slot_800316BC;
    extern s32 D_800987EC;
    extern u8 D_800A2D08[];
    Slot_800316BC *entry;
    typedef struct { s32 bits; } T16BC;
    s32 i;
    s32 used = D_800987EC;

    for (i = 0; i < 0x10; i++) {
        entry = (Slot_800316BC *)D_800A2D08 + i;
        if ((used << i) >= 0) {
            entry->word10 = 0;
            ((T16BC *)&D_800987EC)->bits = D_800987EC | 0x80000000U >> i;
            entry->step = 0;
            entry->timer = 0;
            entry->wordC = 0;
            entry->word8 = 0;
            ((u8 *)entry)[6] = 3;
            return entry;
        }
    }
    return 0;
}

/* Claims the first free slot of the 32-entry effect pool. */
void *func_80031734(void) {
    typedef struct {
        u8 pad0[2];
        s16 step;
        s32 timer;
        s32 word8;
        s32 wordC;
        s32 word10;
        u8 pad14[0x3C];
    } Slot_80031734;
    extern s32 D_800989CC;
    extern u8 D_800BF118[];
    Slot_80031734 *entry;
    typedef struct { s32 bits; } T80031734;
    s32 i;
    s32 used = D_800989CC;

    for (i = 0; i < 0x20; i++) {
        entry = (Slot_80031734 *)D_800BF118 + i;
        if ((used << i) >= 0) {
            entry->word10 = 0;
            ((T80031734 *)&D_800989CC)->bits = D_800989CC | 0x80000000U >> i;
            entry->step = 0;
            entry->timer = 0;
            entry->wordC = 0;
            entry->word8 = 0;
            ((u8 *)entry)[6] = 3;
            return entry;
        }
    }
    return 0;
}

/* Claims a particular slot of the 32-entry effect pool, or returns NULL if it is taken. */
void *func_800317AC(s32 slot) {
    typedef struct {
        u8 pad0[2];
        s16 step;
        union { s32 whole; struct { u8 b0; u8 b1; u8 mode; u8 b3; } byte; } word4;
        s32 word8;
        s32 wordC;
        s32 word10;
        u8 pad14[0x3C];
    } Slot_800317AC;
    extern s32 D_800989CC;
    extern u8 D_800BF118[];
    Slot_800317AC *entry;

    if (slot < 0x20) {
        if ((D_800989CC << slot) >= 0) {
            entry = (Slot_800317AC *)D_800BF118 + slot;
            D_800989CC |= 0x80000000U >> slot;
            entry->step = 0;
            entry->word4.whole = 0;
            entry->wordC = 0;
            entry->word8 = 0;
            entry->word4.byte.mode = 3;
            entry->word10 = 0;
            return entry;
        }
    }
    return 0;
}


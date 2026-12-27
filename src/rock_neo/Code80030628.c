#include "common.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
#define ABS_80030628(x) ((x) < 0 ? -(x) : (x))

/* The angle test of Obj_aim_bearing_flags, but between the object positions at 0x14 and facing a
   heading the caller passes (often the actor's 0x56 plus a head turn). Same result bits:
   2 means the target is ahead, inside the sideways angle. Angles only: nothing tests
   whether something blocks the view. */
u32 Obj_bearing_flags_heading(u8 *viewer, u8 *target, s16 *shifts, s32 *local, s16 heading) {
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

#define ABS_8003081C(x) ((x) < 0 ? -(x) : (x))

/* The same angle test between two s16 points, behind and sideways only: returns 0x10 when
   the point is behind the heading, 2 when it is ahead with tangent below
   2^(shifts[0] - 9), else 0. It does not test whether something blocks the view. */
u32 Vec_bearing_flags(u16 *from, u16 *to, s16 *shifts, s16 heading) {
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

/* Obj_throw_at_gravity with the default gravity, 0x100. It too aims at the point at target + 0xC4,
   which the caller fills first. */
void Obj_throw_at(s32 from, s32 to, s16 speed, s16 limit) {
    void Obj_throw_at_gravity();

    Obj_throw_at_gravity(from, to, speed, limit, 0x100);
}

/* Throws actor at the point at target + 0xC4, which callers fill first; the target's own
   position (0x14) is not read. Velocity goes into 0x44, acceleration (0x4C) is cleared but
   for gravity in y (0x4E). The flight time goes to target + 0xCA, not the thrower's 0x4A;
   that is what the game does, the reason is unknown. */
void Obj_throw_at_gravity(u8 *actor, u8 *target, s16 speed, s16 limit, s16 gravity) {
    void Vec_throw_velocity();

    Vec_throw_velocity(actor + 0x14, target + 0xC4, actor + 0x44, target + 0xCA, speed, limit, gravity);
    *(s16 *)(actor + 0x50) = 0;
    *(s16 *)(actor + 0x4C) = 0;
    *(s16 *)(actor + 0x4E) = gravity;
}

/* Velocity (8.8 per frame) that carries an object from one point to another at the given
   speed while gravity is added to y each frame, and the flight time in frames. A non-zero
   limit caps the ground distance used for the arc. */
void Vec_throw_velocity(s16 *from, s16 *to, s16 *velocity, s16 *time, s16 speed, s32 limit, s16 gravity) {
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

/* Obj_throw_pitch_gravity with the default gravity, 0x100. */
s16 Obj_throw_pitch(s32 from, s32 to, s16 speed, s16 limit) {
    s16 Obj_throw_pitch_gravity();

    return ((s16 (*)())Obj_throw_pitch_gravity)(from, to, speed, limit, 0x100);
}

s16 Vec_throw_pitch(s32, s32, s16, s16, s32);

/* Launch pitch for a throw from one object's position (0x14) to another's 0xC4 point. */
s16 Obj_throw_pitch_gravity(s32 from, s32 to, s16 speed, s16 limit, s16 gravity) {
    return Vec_throw_pitch(from + 0x14, to + 0xC4, speed, limit, (s32) gravity);
}

/* Launch pitch to hit target from source, two s16 points, at the given speed under
   gravity. Here 0 is level, positive is downward and 0x400 straight down, unlike
   Vec_pitch, where 0xC00 is level. Returns 0 when speed is 0. */
s16 Vec_throw_pitch(s32 source, s32 target, s16 speed, s16 limit, s32 gravity) {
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

/* Aims an object straight at an s16 point: velocity (0x44, 8.8 per frame) at the given
   speed, frames to get there in 0x4A, acceleration (0x4C to 0x50) cleared. */
void Obj_aim_velocity(u8 *object, s16 *target, s16 speed) {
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

/* Heading (0x1000 a full turn, 0 faces -Z) from one 16.16 position toward another on the
   ground plane. */
s32 Vec_heading_fixed(void *from, void *to) {
    s32 to_x;
    s32 dx;
    s32 dz;
    s32 heading;

    to_x = M2C_FIELD(to, s32 *, 0);
    dz = (s32) (M2C_FIELD(to, s32 *, 8) - M2C_FIELD(from, s32 *, 8)) >> 0xC;
    dx = to_x - M2C_FIELD(from, s32 *, 0);
    if (dz > 0) {
        heading = catan(dx / dz, to_x) + 0x800;
    } else if (dz < 0) {
        heading = (0x1000 - catan((s32) -dx / dz, to_x)) & 0xFFF;
    } else {
        heading = 0x400;
        if (dx >= 0) {
            heading = 0xC00;
        }
    }
    return heading;
}

/* The same heading as Vec_heading_fixed, from one s16 point to another. */
s32 Vec_heading(s16 *from, s16 *to) {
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

/* The same heading again for s16 points, by ratan2. The result is not masked and can be
   0x1000; callers mask it. catan/ratan2's extra arguments are leftovers. */
s32 Vec_heading_ratan(void *from, void *to) {
    s16 to_x;

    to_x = M2C_FIELD(to, s16 *, 0);
    return ratan2(to_x - M2C_FIELD(from, s16 *, 0), M2C_FIELD(to, s16 *, 4) - M2C_FIELD(from, s16 *, 4), to_x) + 0x800;
}

/* Pitch from one s16 point toward another. Here 0xC00 is level, less is upward (y points
   down) and more is downward, unlike Vec_throw_pitch, where 0 is level. */
s32 Vec_pitch(s16 *from, s16 *to) {
    s32 SquareRoot0();
    s32 dx = to[0] - from[0];
    s32 dz = to[2] - from[2];
    s32 distance = SquareRoot0(dx * dx + dz * dz);

    return (0x1000 - ((s32 (*)())ratan2)(distance, to[1] - from[1])) & 0xFFF;
}

/* Breaks part number index off a large actor (class 0x40) into the object piece: copies
   the part's matrix, position and model, records the actor as parent, and hides the part
   on the actor (0xF9 + index * 4 becomes -1). Only large actors keep their part matrices
   at 0x240, where this reads them. No caller found in the C. */
void Obj_part_break_off(u8 *actor, u8 *piece, s16 index) {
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

/* Takes a free actor slot (16 of 0x3C0 bytes, class 0x20) and clears its state, or returns
   0. The caller then sets byte 0 (in use) and byte 2 (which handler runs it). */
void *Actor_alloc(void) {
    typedef struct {
        u8 pad0[2];
        s16 kind;
        s32 step;
        s32 word8;
        s32 wordC;
        s32 word10;
        u8 pad14[0x60];
        s32 word74;
        s32 word78;
        u8 pad7C[0x344];
    } Object_80031418;
    extern s32 Actor_live_bits;
    extern u8 Actor_pool[];
    Object_80031418 *object;
    typedef struct { s32 bits; } T1418;
    s32 i;
    s32 used = Actor_live_bits;

    for (i = 0; i < 0x10; i++) {
        object = (Object_80031418 *)Actor_pool + i;
        if ((used << i) >= 0) {
            object->word10 = 0;
            object->word78 = 0;
            ((T1418 *)&Actor_live_bits)->bits = Actor_live_bits | 0x80000000U >> i;
            object->kind = 0;
            object->step = 0;
            object->wordC = 0;
            object->word8 = 0;
            ((u8 *)object)[6] = 3;
            object->word74 = 0;
            return object;
        }
    }
    return 0;
}

/* Takes a free large-actor slot (4 of 0x5A4 bytes, class 0x40), cleared like
   Actor_alloc, or returns 0. */
void *Big_actor_alloc(void) {
    typedef struct {
        u8 pad0[2];
        s16 kind;
        s32 step;
        s32 word8;
        s32 wordC;
        s32 word10;
        u8 pad14[0x60];
        s32 word74;
        s32 word78;
        u8 pad7C[0x528];
    } Object_80031498;
    extern s32 Big_actor_live_bits;
    extern u8 Big_actor_pool[];
    Object_80031498 *object;
    typedef struct { s32 bits; } T80031498;
    s32 i;
    s32 used = Big_actor_live_bits;

    for (i = 0; i < 4; i++) {
        object = (Object_80031498 *)Big_actor_pool + i;
        if ((used << i) >= 0) {
            object->word10 = 0;
            object->word78 = 0;
            ((T80031498 *)&Big_actor_live_bits)->bits = Big_actor_live_bits | 0x80000000U >> i;
            object->kind = 0;
            object->step = 0;
            object->wordC = 0;
            object->word8 = 0;
            ((u8 *)object)[6] = 3;
            object->word74 = 0;
            return object;
        }
    }
    return 0;
}

/* Takes a free slot of the shot pool (32 of 0x10C bytes, class 0x60), or returns 0. Stage
   code builds enemy shots in these, and also flashes, shadows and thrown objects. */
void *Shot_alloc(void) {
    typedef struct {
        u8 pad0[2];
        s16 kind;
        s32 step;
        s32 word8;
        s32 wordC;
        s32 word10;
        u8 pad14[0x60];
        s32 word74;
        s32 word78;
        u8 pad7C[0x90];
    } Object_80031518;
    extern s32 Shot_live_bits;
    extern u8 Shot_pool[];
    Object_80031518 *object;
    typedef struct { s32 bits; } T80031518;
    s32 i;
    s32 used = Shot_live_bits;

    for (i = 0; i < 0x20; i++) {
        object = (Object_80031518 *)Shot_pool + i;
        if ((used << i) >= 0) {
            object->word10 = 0;
            object->word78 = 0;
            ((T80031518 *)&Shot_live_bits)->bits = Shot_live_bits | 0x80000000U >> i;
            object->kind = 0;
            object->step = 0;
            object->wordC = 0;
            object->word8 = 0;
            ((u8 *)object)[6] = 3;
            object->word74 = 0;
            return object;
        }
    }
    return 0;
}

/* Takes a free slot of the 16-entry 0x10C-byte pool used for the player's shots (class
   0x10), or returns 0. */
void *Pl_shot_alloc(void) {
    typedef struct {
        u8 pad0[2];
        s16 kind;
        s32 step;
        s32 word8;
        s32 wordC;
        s32 word10;
        u8 pad14[0x60];
        s32 word74;
        s32 word78;
        u8 pad7C[0x90];
    } Object_80031518;
    extern s32 Pl_shot_live_bits;
    extern u8 Pl_shot_pool[];
    Object_80031518 *object;
    typedef struct { s32 bits; } T80031518;
    s32 i;
    s32 used = Pl_shot_live_bits;

    for (i = 0; i < 0x10; i++) {
        object = (Object_80031518 *)Pl_shot_pool + i;
        if ((used << i) >= 0) {
            object->word10 = 0;
            object->word78 = 0;
            ((T80031518 *)&Pl_shot_live_bits)->bits = Pl_shot_live_bits | 0x80000000U >> i;
            object->kind = 0;
            object->step = 0;
            object->wordC = 0;
            object->word8 = 0;
            ((u8 *)object)[6] = 3;
            object->word74 = 0;
            return object;
        }
    }
    return 0;
}

/* Takes a free slot of the effect pool (64 of 0x48 bytes, class 0x80; two bit words record
   which are taken), or returns 0. Used for particles, small effects and some shots. */
void *Effect_alloc(void) {
    typedef struct {
        u8 pad0[2];
        s16 kind;
        s32 step;
        s32 word8;
        s32 wordC;
        s32 word10;
        u8 pad14[0x34];
    } Slot_80031618;
    extern s32 Effect_live_bits[];
    extern u8 Effect_pool[];
    Slot_80031618 *entry;
    typedef struct { s32 bits; } T1618;
    s32 word;
    s32 i;
    s32 j;

    for (j = 0; j < 2; j++) {
        word = Effect_live_bits[j];
        for (i = 0; i < 0x20; i++) {
            if ((word << i) >= 0) {
                ((T1618 *)&Effect_live_bits[j])->bits = Effect_live_bits[j] | 0x80000000U >> i;
                entry = (Slot_80031618 *)Effect_pool + (i + (j << 5));
                entry->kind = 0;
                entry->step = 0;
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

/* Takes a free event-work slot (16 of 0x24 bytes, class 0xC0), or returns 0. Stage code
   uses them for script controllers and spawners; Close_EVE_WORK frees one. */
void *Eve_work_alloc(void) {
    typedef struct {
        u8 pad0[2];
        s16 kind;
        s32 step;
        s32 word8;
        s32 wordC;
        s32 word10;
        u8 pad14[0x10];
    } Slot_800316BC;
    extern s32 Eve_work_live_bits;
    extern u8 Eve_work_pool[];
    Slot_800316BC *entry;
    typedef struct { s32 bits; } T16BC;
    s32 i;
    s32 used = Eve_work_live_bits;

    for (i = 0; i < 0x10; i++) {
        entry = (Slot_800316BC *)Eve_work_pool + i;
        if ((used << i) >= 0) {
            entry->word10 = 0;
            ((T16BC *)&Eve_work_live_bits)->bits = Eve_work_live_bits | 0x80000000U >> i;
            entry->kind = 0;
            entry->step = 0;
            entry->wordC = 0;
            entry->word8 = 0;
            ((u8 *)entry)[6] = 3;
            return entry;
        }
    }
    return 0;
}

/* Takes a free slot of the small object pool (32 of 0x50 bytes, class 0xE0), or returns 0.
   Stage code puts effects, props and child parts in these; the game's name for them is
   unknown. */
void *Small_obj_alloc(void) {
    typedef struct {
        u8 pad0[2];
        s16 kind;
        s32 step;
        s32 word8;
        s32 wordC;
        s32 word10;
        u8 pad14[0x3C];
    } Slot_80031734;
    extern s32 Small_obj_live_bits;
    extern u8 Small_obj_pool[];
    Slot_80031734 *entry;
    typedef struct { s32 bits; } T80031734;
    s32 i;
    s32 used = Small_obj_live_bits;

    for (i = 0; i < 0x20; i++) {
        entry = (Slot_80031734 *)Small_obj_pool + i;
        if ((used << i) >= 0) {
            entry->word10 = 0;
            ((T80031734 *)&Small_obj_live_bits)->bits = Small_obj_live_bits | 0x80000000U >> i;
            entry->kind = 0;
            entry->step = 0;
            entry->wordC = 0;
            entry->word8 = 0;
            ((u8 *)entry)[6] = 3;
            return entry;
        }
    }
    return 0;
}

/* Takes slot number slot of the small object pool (see Small_obj_alloc), or returns 0 if it
   is taken or out of range. */
void *Small_obj_alloc_at(s32 slot) {
    typedef struct {
        u8 pad0[2];
        s16 kind;
        union { s32 whole; struct { u8 b0; u8 b1; u8 mode; u8 b3; } byte; } step;
        s32 word8;
        s32 wordC;
        s32 word10;
        u8 pad14[0x3C];
    } Slot_800317AC;
    extern s32 Small_obj_live_bits;
    extern u8 Small_obj_pool[];
    Slot_800317AC *entry;

    if (slot < 0x20) {
        if ((Small_obj_live_bits << slot) >= 0) {
            entry = (Slot_800317AC *)Small_obj_pool + slot;
            Small_obj_live_bits |= 0x80000000U >> slot;
            entry->kind = 0;
            entry->step.whole = 0;
            entry->wordC = 0;
            entry->word8 = 0;
            entry->step.byte.mode = 3;
            entry->word10 = 0;
            return entry;
        }
    }
    return 0;
}


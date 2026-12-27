#include "common.h"

/* Keep these routines in link order. */
#define actor ((Actor_80052674 *)arg0)
#define base ((Actor_80052674 *)arg1)
/* Finds the highest box top of another object (base) that the actor is over and not below.
   point is the place on base that its boxes are measured from. With flags 0 the test is done
   in base's turned frame. Returns 0 when there is none or the actor is more than 32 units
   above it; otherwise the height is left in Obj_floor_point_y (16.16). y grows downwards. flat is
   not used. */
s32 Obj_boxes_floor_find(void *arg0, void *arg1, void *arg2, s32 flags, s32 flat) {
    typedef struct {
        s32 x;
        s32 y;
        s32 z;
        s32 pad;
    } Vec_80052674;
    typedef struct {
        s16 x;
        s16 y;
        s16 z;
        s16 pad;
    } Pos_80052674;
    typedef struct {
        s16 low;
        s16 high;
        u16 attr;
        u16 pad6;
    } Slab_80052674;
    typedef struct {
        s16 left;
        s16 right;
        s16 front;
        s16 back;
        Slab_80052674 *slabs;
        s32 count;
    } Cell_80052674;
    typedef struct {
        s16 left;
        s16 right;
        s16 front;
        s16 back;
        s16 low;
        s16 high;
    } Box_80052674;
    typedef struct {
        u8 pad0[0x14];
        struct { s16 v[4]; } pos;
        Vec_80052674 fine;
        u8 pad2C[0x28];
        Pos_80052674 angle;
        u8 pad5C[0x2C];
        Cell_80052674 **shape;
    } Actor_80052674;
    typedef struct { s32 v; } Word_80052674;
    typedef struct { s32 x; s32 y; } Pair_80052674;
    typedef struct { u8 b[8]; } Copy_80052674;
    extern s32 (*Map_shape_check_tbl[])();
    extern Pair_80052674 Obj_floor_point_x;
    extern Word_80052674 Obj_floor_point_y;
    extern Word_80052674 Obj_floor_point_z;
    void RotMatrix();
    void RotMatrixYXZ();
    void Vec_rotate_about();
    void Vec_fixed_to_short();
    void Map_slab_shape_apply();
    Box_80052674 box;
    s32 matrix[8];
    Pos_80052674 turn;
    Cell_80052674 *cell;
    Slab_80052674 *slab;
    s32 count;
    s32 floor;
    s32 *height;

    floor = 0x7FFF;
    if (flags == 0) {
        Obj_floor_point_x.x = actor->fine.x;
        Obj_floor_point_y.v = actor->fine.y;
        Obj_floor_point_z.v = actor->fine.z;
        turn.x = -base->angle.x;
        turn.y = -base->angle.y;
        turn.z = -base->angle.z;
        RotMatrix(&turn, matrix);
        Vec_rotate_about(matrix, &Obj_floor_point_x, arg2);
        Vec_fixed_to_short(&Obj_floor_point_x, 0x1F8000C0);
    } else {
        *(Copy_80052674 *)0x1F8000C0 = *(Copy_80052674 *)&actor->pos;
    }
    Vec_fixed_to_short(arg2, 0x1F8000E0);
    for (cell = *base->shape; cell->slabs != 0; cell++) {
        /* The one-pass loop does nothing at run time; it only sets the register order. */
        do {
            box.left = *(u16 *)0x1F8000E0 + cell->left;
            box.right = *(u16 *)0x1F8000E0 + cell->right;
            box.front = *(u16 *)0x1F8000E4 + cell->front;
            box.back = *(u16 *)0x1F8000E4 + cell->back;
        } while (0);
        slab = cell->slabs;
        if (Map_shape_check_tbl[(slab->attr & 0xF0) >> 4](&box, slab->attr) != 0) {
            count = cell->count;
            do {
                box.low = *(u16 *)0x1F8000E2 + slab->low;
                box.high = *(u16 *)0x1F8000E2 + slab->high;
                Map_slab_shape_apply(&box, slab->attr);
                if (box.low < floor && *(s16 *)0x1F8000C2 <= box.high) {
                    floor = box.low;
                }
                slab++;
                count--;
            } while (count != 0);
        }
    }
    if (floor == 0x7FFF || *(s16 *)0x1F8000C2 < floor - 0x20) {
        return 0;
    }
    Obj_floor_point_y.v = floor << 16;
    height = &Obj_floor_point_x.y;
    if (flags == 0) {
        turn.x = -turn.x;
        turn.y = -turn.y;
        turn.z = -turn.z;
        RotMatrixYXZ(&turn, matrix);
        Vec_rotate_about(matrix, height - 1, arg2);
    }
    return 1;
}
#undef actor
#undef base

/* Tests an actor against the collision boxes of another object and pushes it out. index picks
   a point of that object (-1: the object itself). Writes the corrected axes of the actor's
   position and returns the bits of Obj_boxes_point_push, or 0 when the actor is not over the
   boxes. */
s32 Obj_boxes_push(void *arg0, void *arg1, s32 index, s32 flags) {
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
    void Obj_point_get_fixed();
    void Map_body_box_set();
    s32 Obj_class_from_id();
    s32 Obj_boxes_floor_find();
    void Obj_prev_pos_carry();
    s32 Obj_boxes_point_push();
    void Vec_fixed_to_short();
    Actor_80052970 *actor = arg1;
    s32 unused[8];
    Vec_80052970 now;
    Vec_80052970 before;
    Vec_80052970 from;
    Vec_80052970 to;
    s32 stack_gap[4];
    s32 flat;
    s32 hit;

    Obj_point_get_fixed(arg0, &from, &to, index);
    Map_body_box_set(actor->offset);
    hit = 0;
    flat = (Obj_class_from_id(actor->kind) == 0) << 15;
    if (Obj_boxes_floor_find(actor, arg0, &from, flags, flat) != 0) {
        now = actor->fine;
        before = actor->prevFine;
        Obj_prev_pos_carry(arg0, actor, &from, &to, &now, &before);
        hit = Obj_boxes_point_push(arg0, &from, &now, &before, flags, flat);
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
            Vec_fixed_to_short(&actor->fine, actor->pos);
        }
    }
    return hit;
}

#define base ((Actor_80052B04 *)arg0)
#define fine ((Vec_80052B04 *)arg2)
#define PAD_80052B04(address) (*(u16 *)(address))
#define PADS_80052B04(address) (*(s16 *)(address))
#define ABS_80052B04(value) ((value) < 0 ? -(value) : (value))
/* Pushes a moving point out of another object's collision boxes, in at most nine passes.
   Returns 0 for no contact, 0x80000000 when it cannot be resolved, else the main direction
   (1 to 6) in the low byte and bits 0x100 to 0x2000 for the axes corrected. With flags 0 it
   works in the object's turned frame. Slabs with flag bit 0x8000 are skipped unless flat is
   0x8000, which callers set for the player only. */
s32 Obj_boxes_point_push(void *arg0, void *arg1, void *arg2, void *arg3, s32 flags, s32 flat) {
    typedef struct {
        s32 x;
        s32 y;
        s32 z;
        s32 pad;
    } Vec_80052B04;
    typedef struct {
        s16 x;
        s16 y;
        s16 z;
        s16 pad;
    } Pos_80052B04;
    typedef struct {
        s16 low;
        s16 high;
        u16 attr;
        u16 flags;
    } Slab_80052B04;
    typedef struct {
        s16 left;
        s16 right;
        s16 front;
        s16 back;
        Slab_80052B04 *slabs;
        s32 count;
    } Cell_80052B04;
    typedef struct {
        s16 left;
        s16 right;
        s16 front;
        s16 back;
        s16 low;
        s16 high;
    } Box_80052B04;
    typedef struct {
        u8 pad0[0x54];
        Pos_80052B04 angle;
        u8 pad5C[0x2C];
        Cell_80052B04 **shape;
    } Actor_80052B04;
    extern s32 (*Map_shape_check_tbl[])();
    void RotMatrix();
    void RotMatrixYXZ();
    void Vec_rotate_about();
    void Vec_fixed_to_short();
    s32 Map_slab_push_out();
    s32 matrix[8];
    Pos_80052B04 turn;
    Pos_80052B04 start;
    Box_80052B04 box;
    Cell_80052B04 *cell;
    Slab_80052B04 *slab;
    s32 count;
    s32 kind;
    s32 tries;
    s32 hit;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 edge;
    s32 result;

    tries = 0;
    *(u8 *)0x1F8000FF = 0;
    hit = 0;
    if (flags == 0) {
        turn.x = -base->angle.x;
        turn.y = -base->angle.y;
        turn.z = -base->angle.z;
        RotMatrix(&turn, matrix);
        Vec_rotate_about(matrix, arg3, arg1);
        Vec_rotate_about(matrix, arg2, arg1);
    }
    Vec_fixed_to_short(arg1, 0x1F8000E0);
    Vec_fixed_to_short(arg3, 0x1F8000C8);
    Vec_fixed_to_short(arg2, 0x1F8000C0);
    start = *(Pos_80052B04 *)0x1F8000C0;
    PAD_80052B04(0x1F800100) = 0;
    PAD_80052B04(0x1F800102) = 0;
    PAD_80052B04(0x1F800104) = 0;
    PAD_80052B04(0x1F800106) = 0;
    PAD_80052B04(0x1F800108) = 0;
    PAD_80052B04(0x1F80010A) = 0;
    PAD_80052B04(0x1F80010C) = 0;
    PAD_80052B04(0x1F80010E) = 0;
    PAD_80052B04(0x1F800110) = 0;
    PAD_80052B04(0x1F800112) = 0;
    PAD_80052B04(0x1F800114) = 0;
    PAD_80052B04(0x1F800116) = 0;
again:
    cell = *base->shape;
    ((Pos_80052B04 *)0x1F8000D0)->x = ((Pos_80052B04 *)0x1F8000C0)->x - ((Pos_80052B04 *)0x1F8000C8)->x;
    ((Pos_80052B04 *)0x1F8000D0)->y = ((Pos_80052B04 *)0x1F8000C0)->y - ((Pos_80052B04 *)0x1F8000C8)->y;
    ((Pos_80052B04 *)0x1F8000D0)->z = ((Pos_80052B04 *)0x1F8000C0)->z - ((Pos_80052B04 *)0x1F8000C8)->z;
    for (; cell->slabs != 0; cell++) {
        /* The one-pass loop does nothing at run time; it only sets the register order. */
        do {
            box.left = PAD_80052B04(0x1F8000E0) + cell->left;
            box.right = PAD_80052B04(0x1F8000E0) + cell->right;
            box.front = PAD_80052B04(0x1F8000E4) + cell->front;
            box.back = PAD_80052B04(0x1F8000E4) + cell->back;
        } while (0);
        slab = cell->slabs;
        kind = Map_shape_check_tbl[(slab->attr & 0xF0) >> 4](&box, slab->attr);
        if (kind == 0) {
            hit = 0;
        } else {
            count = cell->count;
            do {
                if (!(slab->flags & (flat ^ 0x8000) & 0x8000)) {
                    box.low = PAD_80052B04(0x1F8000E2) + slab->low;
                    box.high = PAD_80052B04(0x1F8000E2) + slab->high;
                    hit = Map_slab_push_out(&box, slab->attr, kind);
                    if (hit != 0) {
                        goto found;
                    }
                }
                slab++;
                count--;
            } while (count != 0);
        }
    }
    if (hit == 0) {
        goto clear;
    }
found:
    ((Pos_80052B04 *)0x1F8000C0)->x += PAD_80052B04(0x1F800106);
    ((Pos_80052B04 *)0x1F8000C0)->z += PAD_80052B04(0x1F80010A);
    ((Pos_80052B04 *)0x1F8000C0)->y += PAD_80052B04(0x1F800108);
    PAD_80052B04(0x1F800106) = PAD_80052B04(0x1F800100);
    PAD_80052B04(0x1F800108) = PAD_80052B04(0x1F800102);
    PAD_80052B04(0x1F80010A) = PAD_80052B04(0x1F800104);
    PAD_80052B04(0x1F800112) = PAD_80052B04(0x1F80010C);
    PAD_80052B04(0x1F800114) = PAD_80052B04(0x1F80010E);
    PAD_80052B04(0x1F800116) = PAD_80052B04(0x1F800110);
    PAD_80052B04(0x1F800100) = 0;
    PAD_80052B04(0x1F800102) = 0;
    PAD_80052B04(0x1F800104) = 0;
    PAD_80052B04(0x1F80010C) = 0;
    PAD_80052B04(0x1F80010E) = 0;
    PAD_80052B04(0x1F800110) = 0;
    if (tries++ < 8) {
        goto again;
    }
    return 0x80000000;

clear:
    dx = start.x - PADS_80052B04(0x1F8000C0);
    dz = start.z - PADS_80052B04(0x1F8000C4);
    dy = start.y - PADS_80052B04(0x1F8000C2);
    if (dx != 0 || dz != 0 || dy != 0) {
        if (ABS_80052B04(dx) > ABS_80052B04(dz)) {
            if (ABS_80052B04(dx) > ABS_80052B04(dy)) {
                if (dx > 0) {
                    result = 1;
                } else {
                    result = 2;
                }
            } else {
                if (dy > 0) {
                    result = 5;
                } else {
                    result = 6;
                }
            }
        } else {
            if (ABS_80052B04(dz) > ABS_80052B04(dy)) {
                if (dz > 0) {
                    result = 3;
                } else {
                    result = 4;
                }
            } else {
                if (dy > 0) {
                    result = 5;
                } else {
                    result = 6;
                }
            }
        }
        if (dx != 0) {
            edge = PADS_80052B04(0x1F8000C0);
            if (dx > 0) {
                fine->x = (edge - 2) << 16;
            } else {
                fine->x = (edge + 2) << 16;
            }
            if (dx > 0) {
                result |= 0x100;
            } else {
                result |= 0x200;
            }
        }
        if (dz != 0) {
            edge = PADS_80052B04(0x1F8000C4);
            if (dz > 0) {
                fine->z = (edge - 2) << 16;
            } else {
                fine->z = (edge + 2) << 16;
            }
            if (dz > 0) {
                result |= 0x400;
            } else {
                result |= 0x800;
            }
        }
        if (dy != 0) {
            edge = PADS_80052B04(0x1F8000C2);
            if (dy > 0) {
                fine->y = (edge - 2) << 16;
            } else {
                fine->y = (edge + 2) << 16;
            }
            if (dy > 0) {
                result |= 0x1000;
            } else {
                result |= 0x2000;
            }
        }
    } else {
        result = 0;
    }
    if (flags == 0) {
        turn.x = -turn.x;
        turn.y = -turn.y;
        turn.z = -turn.z;
        RotMatrixYXZ(&turn, matrix);
        Vec_rotate_about(matrix, arg2, arg1);
    }
    return result;
}
#undef base
#undef fine
#undef PAD_80052B04
#undef PADS_80052B04
#undef ABS_80052B04

/* Carries an actor along with the object it stands on: adds the object's movement since the
   last frame, turns the actor's position about it by the change of its angles (skipped while its
   x and y angles are both 0), and adds the change of heading. Nothing is done for an object
   with id 0x80 or more. */
void Obj_carry(void *arg0, void *arg1) {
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
    void Vec_rotate_about();
    void Vec_fixed_to_short();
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
            Vec_rotate_about(matrix, &spot, &before);
            rot.x = base->angle.x;
            rot.y = base->angle.y;
            rot.z = base->angle.z;
            RotMatrixYXZ(&rot, matrix);
            Vec_rotate_about(matrix, &spot, &before);
        }
        rider->fine.x = spot.x + now.x - before.x;
        rider->fine.y = spot.y + now.y - before.y;
        rider->fine.z = spot.z + now.z - before.z;
        Vec_fixed_to_short(&rider->fine, rider->pos);
        *(u16 *)((u8 *)rider + 0x56) += *(u16 *)&base->angle.y - *(u16 *)&base->prevAngle.y;
    }
}

/* The same as Obj_carry for the player's place (0x428), the position a scene holds the
   player at, and its heading at 0x442. */
void Pl_place_carry(void *arg0, void *arg1) {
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
    void Vec_rotate_about();
    void Vec_fixed_to_short();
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
            Vec_rotate_about(matrix, &spot, &before);
            rot.x = base->angle.x;
            rot.y = base->angle.y;
            rot.z = base->angle.z;
            RotMatrixYXZ(&rot, matrix);
            Vec_rotate_about(matrix, &spot, &before);
        }
        rider->fine.x = spot.x + now.x - before.x;
        rider->fine.y = spot.y + now.y - before.y;
        rider->fine.z = spot.z + now.z - before.z;
        Vec_fixed_to_short(&rider->fine, rider->pos);
        rider->heading += *(u16 *)&base->angle.y - *(u16 *)&base->prevAngle.y;
    }
}

/* Moves the actor's previous position (result) by the movement and turn of the object that
   carries it, so that the box test sees only the actor's own movement. now and before are a
   point of that object, start the actor's position now. */
void Obj_prev_pos_carry(void *arg0, void *unused, void *now, void *before, void *start, void *result) {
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
    void Vec_rotate_about();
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
            Vec_rotate_about(matrix, &spot, p);
            RotMatrixYXZ(&rot, matrix);
            Vec_rotate_about(matrix, &spot, p);
            s->x += spot.x - r->x;
            s->y += spot.y - r->y;
            s->z += spot.z - r->z;
        }
    }
#undef p
#undef s
}

/* Fetches an object's position and previous position as 16.16. With an index of 0 or more it
   uses that point of the list at 0x180 instead, moved back by as much as the object moved. */
void Obj_point_get_fixed(void *arg, void *now, void *before, s32 index) {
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


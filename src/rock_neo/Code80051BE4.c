#include "common.h"

/* Keep these routines in link order. */
/* Once a frame: tests every object queued as a mover against every object queued as solid, and stores the
   hit bits at 0x7C of the mover. After a hit the same mover is tested again, up to 9 hits in all.
   List kinds: 0 and 2 only push the mover out; 1 and 3 also let it stand and ride and hurt a squeezed player.
   4 and 6 are kind 2, 5 and 7 are kind 3, for a stand-in body built from a small record. Kinds 0 and 1 use the
   solid's angles. The fourth word of an entry is the damage of a squeeze.
   Both lists are emptied at the end. */
void Obj_solid_run(void) {
    typedef struct {
        s16 x, y, z, w;
    } Vec_80051BE4;
    typedef struct {
        s32 x, y, z, w;
    } Fixed_80051BE4;
    typedef struct {
        Vec_80051BE4 pos;
        Fixed_80051BE4 fixed;
        Vec_80051BE4 lastPos;
        Fixed_80051BE4 lastFixed;
        Vec_80051BE4 speed;
        u8 pad4C[0x8];
        Vec_80051BE4 turn;
        u8 pad5C[0x78 - 0x5C];
        s32 model;
        s16 hit;
        u8 pad7E[0x88 - 0x7E];
        s32 shape;
    } Body_80051BE4;
    typedef struct {
        u8 pad0[0x14];
        Body_80051BE4 body;
    } Object_80051BE4;
    typedef struct {
        u8 pad0[0x14];
        s32 shape;
        u8 pad18[0x38 - 0x18];
        Vec_80051BE4 from;
        u8 pad40[0x4];
        s32 model;
    } Shot_80051BE4;
    typedef struct {
        Shot_80051BE4 *object;
        s16 kind;
        s16 part;
        s32 size;
    } Attack_80051BE4;
    extern Attack_80051BE4 *Obj_solid_list_end;
    extern Object_80051BE4 **Obj_mover_list_end;
    /* The body of a stand-in object. The object starts 0x14 bytes below, at an address without a link name. */
    extern Body_80051BE4 Hit_stand_in_body;
    extern Attack_80051BE4 Obj_solid_list[];
    extern Object_80051BE4 *Obj_mover_list[];
    s32 Obj_solid_collide();
    s32 Obj_boxes_push();
    Object_80051BE4 **target;
    Attack_80051BE4 *entry;
    s32 hit;
    s32 count;
    s32 kind;
    s32 part;
    s32 size;

    count = 0;
    target = Obj_mover_list;
    while (target != Obj_mover_list_end) {
        hit = 0;
        entry = Obj_solid_list;
        while (entry != Obj_solid_list_end) {
            hit = 0;
            if ((void *)entry->object == (void *)*target) {
                entry++;
                continue;
            }
            kind = entry->kind;
            part = entry->part;
            size = entry->size;
            switch (kind) {
            case 0:
                hit = Obj_boxes_push(entry->object, *target, part, 0);
                break;
            case 1:
                hit = Obj_solid_collide(entry->object, *target, entry->object, part, size, 0);
                break;
            case 2:
                hit = Obj_boxes_push(entry->object, *target, part, 1);
                break;
            case 3:
                hit = Obj_solid_collide(entry->object, *target, entry->object, part, size, 1);
                break;
            case 4:
            case 6:
                Hit_stand_in_body.pos.x = Hit_stand_in_body.lastPos.x = entry->object->from.x;
                Hit_stand_in_body.pos.y = Hit_stand_in_body.lastPos.y = entry->object->from.y;
                Hit_stand_in_body.pos.z = Hit_stand_in_body.lastPos.z = entry->object->from.z;
                Hit_stand_in_body.fixed.x = Hit_stand_in_body.lastFixed.x = Hit_stand_in_body.pos.x << 16;
                Hit_stand_in_body.fixed.y = Hit_stand_in_body.lastFixed.y = Hit_stand_in_body.pos.y << 16;
                Hit_stand_in_body.fixed.z = Hit_stand_in_body.lastFixed.z = Hit_stand_in_body.pos.z << 16;
                Hit_stand_in_body.turn.x = 0;
                Hit_stand_in_body.turn.y = 0;
                Hit_stand_in_body.turn.z = 0;
                Hit_stand_in_body.speed.x = 0;
                Hit_stand_in_body.speed.y = 0;
                Hit_stand_in_body.speed.z = 0;
                Hit_stand_in_body.shape = entry->object->shape;
                Hit_stand_in_body.model = entry->object->model;
                hit = Obj_boxes_push((u8 *)&Hit_stand_in_body - 0x14, *target, -1, 1);
                break;
            case 5:
            case 7:
                Hit_stand_in_body.pos.x = Hit_stand_in_body.lastPos.x = entry->object->from.x;
                Hit_stand_in_body.pos.y = Hit_stand_in_body.lastPos.y = entry->object->from.y;
                Hit_stand_in_body.pos.z = Hit_stand_in_body.lastPos.z = entry->object->from.z;
                Hit_stand_in_body.fixed.x = Hit_stand_in_body.lastFixed.x = Hit_stand_in_body.pos.x << 16;
                Hit_stand_in_body.fixed.y = Hit_stand_in_body.lastFixed.y = Hit_stand_in_body.pos.y << 16;
                Hit_stand_in_body.fixed.z = Hit_stand_in_body.lastFixed.z = Hit_stand_in_body.pos.z << 16;
                Hit_stand_in_body.turn.x = 0;
                Hit_stand_in_body.turn.y = 0;
                Hit_stand_in_body.turn.z = 0;
                Hit_stand_in_body.speed.x = 0;
                Hit_stand_in_body.speed.y = 0;
                Hit_stand_in_body.speed.z = 0;
                Hit_stand_in_body.shape = entry->object->shape;
                Hit_stand_in_body.model = entry->object->model;
                hit = Obj_solid_collide((u8 *)&Hit_stand_in_body - 0x14, *target, entry->object, -1, size, 1);
                break;
            }
            if (hit != 0) {
                break;
            }
            entry++;
        }
        if (hit != 0) {
            (*target)->body.hit = hit;
            count++;
            if (count < 9) {
                continue;
            }
        }
        count = 0;
        target++;
    }
    Obj_solid_list_end = Obj_solid_list;
    Obj_mover_list_end = Obj_mover_list;
}

#define actor ((Actor_80051F08 *)arg1)
#define carrier ((Actor_80051F08 *)arg0)
#define ABS_80051F08(value) ((value) < 0 ? -(value) : (value))
/* True when the actor moved against the carrier's step, or not at all, and the gap between the two is over 8 units
   wider than the actor's own movement. */
#define SQUEEZED_80051F08(step, moved) \
    (((moved) == 0 || ((step) ^ (moved)) < 0) && ABS_80051F08((step) - (moved)) - 0x80000 > ABS_80051F08(moved))
/* Tests an object against a solid object: pushes it out, lets it stand and ride on top, and hurts the
   player when squeezed (damage is added to the hit word). flags 0 means the solid's angles are applied.
   Returns the hit bits of Obj_boxes_point_push, 0x4000 when the object has just left what it rode on (it keeps that
   thing's speed), or 0 when there is no contact or it cannot be resolved. */
s32 Obj_solid_collide(void *arg0, void *arg1, void *owner, s32 index, s32 damage, s32 flags) {
    typedef struct {
        s32 x;
        s32 y;
        s32 z;
        s32 pad;
    } Vec_80051F08;
    typedef struct {
        s16 x;
        s16 y;
        s16 z;
        s16 pad;
    } Pos_80051F08;
    typedef struct {
        u8 pad0;
        u8 kind;
        u8 pad2[0x12];
        u8 pos[8];
        Vec_80051F08 fine;
        u8 pad2C[8];
        Vec_80051F08 prevFine;
        Pos_80051F08 speed;
        u8 pad4C[8];
        Pos_80051F08 angle;
        u8 pad5C[0x71 - 0x5C];
        u8 hurtSide;
        u8 pad72[2];
        s8 airborne;
        u8 pad75;
        s8 riding;
        u8 pad77;
        s32 offset;
        u8 pad7C[0xC0 - 0x7C];
        void *carriedBy;
        u8 padC4[0x114 - 0xC4];
        Pos_80051F08 lean;
        u8 pad11C[0x188 - 0x11C];
        s32 damage;
    } Actor_80051F08;
    extern s32 Obj_floor_point_y[];
    void Obj_point_get_fixed();
    void Map_body_box_set();
    s32 Obj_class_from_id();
    s32 Obj_boxes_floor_find();
    void RotMatrixYXZ();
    void Vec_rotate_about();
    void Obj_prev_pos_carry();
    s32 Obj_boxes_point_push();
    void Vec_fixed_to_short();
    s32 matrix[8];
    Vec_80051F08 now;
    Vec_80051F08 before;
    Vec_80051F08 moved;
    Vec_80051F08 from;
    Vec_80051F08 to;
    Vec_80051F08 step;
    Vec_80051F08 throw;
    Vec_80051F08 centre;
    Pos_80051F08 turn;
    /* Never used. It only gives the stack frame its size; the neighbours keep a second angle, inverse, here. */
    Pos_80051F08 unused;
    s32 flat;
    s32 hit;
    s32 wasAirborne;

    wasAirborne = actor->airborne;
    Obj_point_get_fixed(arg0, &from, &to, index);
    Map_body_box_set(actor->offset);
    flat = (Obj_class_from_id(actor->kind) == 0) << 15;
    if (Obj_boxes_floor_find(actor, arg0, &from, flags, flat) == 0) {
        if (actor->riding != 0 && owner == actor->carriedBy) {
            throw.x = carrier->speed.x;
            throw.y = carrier->speed.y;
            throw.z = carrier->speed.z;
            if (flags == 0) {
                turn.x = carrier->angle.x - actor->angle.x;
                turn.y = carrier->angle.y - actor->angle.y;
                turn.z = carrier->angle.z - actor->angle.z;
                if (actor->kind == 0) {
                    turn.x += actor->lean.x;
                    turn.y += actor->lean.y;
                    turn.z += actor->lean.z;
                }
                RotMatrixYXZ(&turn, matrix);
                centre.x = 0;
                centre.y = 0;
                centre.z = 0;
                Vec_rotate_about(matrix, &throw, &centre);
            } else if (actor->kind == 0) {
                turn.x = actor->lean.x;
                turn.y = actor->lean.y;
                turn.z = actor->lean.z;
                RotMatrixYXZ(&turn, matrix);
                centre.x = 0;
                centre.y = 0;
                centre.z = 0;
                Vec_rotate_about(matrix, &throw, &centre);
            }
            actor->speed.x += throw.x;
            actor->speed.z += throw.z;
            if (actor->airborne != 0) {
                actor->speed.y += throw.y;
            } else {
                actor->speed.y += throw.y - 0x200;
            }
            actor->riding = 0;
            actor->carriedBy = 0;
            return 0x4000;
        }
        return 0;
    }
    now = actor->fine;
    before = actor->prevFine;
    moved.x = now.x - before.x;
    moved.y = now.y - before.y;
    moved.z = now.z - before.z;
    step.x = from.x - to.x;
    step.y = from.y - to.y;
    step.z = from.z - to.z;
    *(s8 *)0x1F8000F6 = actor->airborne;
    *(s8 *)0x1F8000F7 = actor->riding;
    Obj_prev_pos_carry(arg0, actor, &from, &to, &now, &before);
    hit = Obj_boxes_point_push(arg0, &from, &now, &before, flags, flat);
    if (hit > 0) {
        if (SQUEEZED_80051F08(step.x, moved.x) || SQUEEZED_80051F08(step.y, moved.y)
            || SQUEEZED_80051F08(step.z, moved.z)) {
            if (actor->kind == 0 && *(s8 *)0x1F8000F7 == 0) {
                actor->damage = (actor->damage + (damage & 0xFF)) | (damage & ~0xFF);
                actor->hurtSide =
                    (((((carrier->angle.y - actor->angle.y + actor->lean.y) & 0xFFF) + 0x200) >> 10 & 3) + 1) | 0x80;
            }
        }
        if (*(s8 *)0x1F8000F6 == 0 && *(s8 *)0x1F8000F7 != 0) {
            actor->airborne = *(s8 *)0x1F8000F6;
            actor->riding = *(s8 *)0x1F8000F7;
            actor->carriedBy = owner;
        }
    } else if (hit < 0) {
        return 0;
    }
    actor->fine.x = now.x;
    actor->fine.z = now.z;
    if (Obj_boxes_floor_find(actor, arg0, &from, flags, flat) != 0) {
        if (Obj_floor_point_y[0] - 0x40000 < actor->fine.y && actor->fine.y < Obj_floor_point_y[0] + 0x200000
            && actor->airborne == 0) {
            actor->fine.y = Obj_floor_point_y[0];
            actor->riding = 1;
            actor->carriedBy = owner;
        } else {
            actor->fine.y = now.y;
        }
    } else {
        actor->fine.y = now.y;
        if (actor->riding != 0) {
            actor->airborne = wasAirborne;
            actor->riding = 0;
            actor->carriedBy = 0;
        }
    }
    Vec_fixed_to_short(&actor->fine, actor->pos);
    return hit;
}
#undef carrier
#undef ABS_80051F08
#undef SQUEEZED_80051F08
#undef actor

/* Called with a solid object that is going away: runs Obj_rider_release on every live player, actor, big actor
   and shot, which stops the ones riding on it from riding. */
void Obj_riders_release(void *carrier) {
    extern s32 Player_live_bits;
    extern s32 Actor_live_bits;
    extern s32 Big_actor_live_bits;
    extern s32 Shot_live_bits;
    extern u8 Player_work[];
    extern u8 Actor_pool[];
    extern u8 Big_actor_pool[];
    extern u8 Shot_pool[];
    void Obj_rider_release();
    u8 *actor;
    s32 used;
    s32 i;

    used = Player_live_bits;
    actor = Player_work;
    for (i = 0; i < 2; i++, actor += 0x5F4) {
        if ((used << i) < 0) {
            Obj_rider_release(carrier, actor);
        }
    }
    actor = Actor_pool;
    used = Actor_live_bits;
    for (i = 0; i < 0x10; i++, actor += 0x3C0) {
        if ((used << i) < 0) {
            Obj_rider_release(carrier, actor);
        }
    }
    actor = Big_actor_pool;
    used = Big_actor_live_bits;
    for (i = 0; i < 4; i++, actor += 0x5A4) {
        if ((used << i) < 0) {
            Obj_rider_release(carrier, actor);
        }
    }
    actor = Shot_pool;
    used = Shot_live_bits;
    for (i = 0; i < 0x20; i++, actor += 0x10C) {
        if ((used << i) < 0) {
            Obj_rider_release(carrier, actor);
        }
    }
}


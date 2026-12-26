#include "common.h"

/* Keep these routines in link order. */
/* Tests every queued attack against every queued target and stores the hit on the target. */
void func_80051BE4(void) {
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
    extern Attack_80051BE4 *D_80098894;
    extern Object_80051BE4 **D_80098898;
    /* The body of a stand-in object. The object starts 0x14 bytes below, at an address without a link name. */
    extern Body_80051BE4 D_8009A784;
    extern Attack_80051BE4 D_800BC058[];
    extern Object_80051BE4 *D_800BC360[];
    s32 func_80051F08();
    s32 func_80052970();
    Object_80051BE4 **target;
    Attack_80051BE4 *entry;
    s32 hit;
    s32 count;
    s32 kind;
    s32 part;
    s32 size;

    count = 0;
    target = D_800BC360;
    while (target != D_80098898) {
        hit = 0;
        entry = D_800BC058;
        while (entry != D_80098894) {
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
                hit = func_80052970(entry->object, *target, part, 0);
                break;
            case 1:
                hit = func_80051F08(entry->object, *target, entry->object, part, size, 0);
                break;
            case 2:
                hit = func_80052970(entry->object, *target, part, 1);
                break;
            case 3:
                hit = func_80051F08(entry->object, *target, entry->object, part, size, 1);
                break;
            case 4:
            case 6:
                D_8009A784.pos.x = D_8009A784.lastPos.x = entry->object->from.x;
                D_8009A784.pos.y = D_8009A784.lastPos.y = entry->object->from.y;
                D_8009A784.pos.z = D_8009A784.lastPos.z = entry->object->from.z;
                D_8009A784.fixed.x = D_8009A784.lastFixed.x = D_8009A784.pos.x << 16;
                D_8009A784.fixed.y = D_8009A784.lastFixed.y = D_8009A784.pos.y << 16;
                D_8009A784.fixed.z = D_8009A784.lastFixed.z = D_8009A784.pos.z << 16;
                D_8009A784.turn.x = 0;
                D_8009A784.turn.y = 0;
                D_8009A784.turn.z = 0;
                D_8009A784.speed.x = 0;
                D_8009A784.speed.y = 0;
                D_8009A784.speed.z = 0;
                D_8009A784.shape = entry->object->shape;
                D_8009A784.model = entry->object->model;
                hit = func_80052970((u8 *)&D_8009A784 - 0x14, *target, -1, 1);
                break;
            case 5:
            case 7:
                D_8009A784.pos.x = D_8009A784.lastPos.x = entry->object->from.x;
                D_8009A784.pos.y = D_8009A784.lastPos.y = entry->object->from.y;
                D_8009A784.pos.z = D_8009A784.lastPos.z = entry->object->from.z;
                D_8009A784.fixed.x = D_8009A784.lastFixed.x = D_8009A784.pos.x << 16;
                D_8009A784.fixed.y = D_8009A784.lastFixed.y = D_8009A784.pos.y << 16;
                D_8009A784.fixed.z = D_8009A784.lastFixed.z = D_8009A784.pos.z << 16;
                D_8009A784.turn.x = 0;
                D_8009A784.turn.y = 0;
                D_8009A784.turn.z = 0;
                D_8009A784.speed.x = 0;
                D_8009A784.speed.y = 0;
                D_8009A784.speed.z = 0;
                D_8009A784.shape = entry->object->shape;
                D_8009A784.model = entry->object->model;
                hit = func_80051F08((u8 *)&D_8009A784 - 0x14, *target, entry->object, -1, size, 1);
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
    D_80098894 = D_800BC058;
    D_80098898 = D_800BC360;
}

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80051BE4", func_80051F08);
/* Runs func_80052644 on every player, large actor, vehicle and small actor whose in-use bit is set. */
void func_80052528(void *arg) {
    extern s32 D_8009888C;
    extern s32 D_800987E8;
    extern s32 D_80098B20;
    extern s32 D_800987CC;
    extern u8 Player_work[];
    extern u8 D_8009F108[];
    extern u8 D_800C3580[];
    extern u8 D_8009CF88[];
    void func_80052644();
    u8 *actor;
    s32 used;
    s32 i;

    used = D_8009888C;
    actor = Player_work;
    for (i = 0; i < 2; i++, actor += 0x5F4) {
        if ((used << i) < 0) {
            func_80052644(arg, actor);
        }
    }
    actor = D_8009F108;
    used = D_800987E8;
    for (i = 0; i < 0x10; i++, actor += 0x3C0) {
        if ((used << i) < 0) {
            func_80052644(arg, actor);
        }
    }
    actor = D_800C3580;
    used = D_80098B20;
    for (i = 0; i < 4; i++, actor += 0x5A4) {
        if ((used << i) < 0) {
            func_80052644(arg, actor);
        }
    }
    actor = D_8009CF88;
    used = D_800987CC;
    for (i = 0; i < 0x20; i++, actor += 0x10C) {
        if ((used << i) < 0) {
            func_80052644(arg, actor);
        }
    }
}


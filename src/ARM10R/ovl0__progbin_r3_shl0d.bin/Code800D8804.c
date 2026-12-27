#include "common.h"

/* Run the state handler picked by the byte at 8 of the work area. */
void func_800D8804(u8 *work) {
    extern void (*W_800D92B4[])();

    W_800D92B4[work[8]](work);
}

extern u8 Player_work[];
void Homing_slot_free();
s32 Weapon_attack_get(void *, s32);
void func_800D8AB8();
void Obj_model_set();
void func_800D8D08();
void Sound_call2();

/* Sets up the beam from the weapon's level: its sizes, speed and damage values, an empty trail of 16 entries, and the firing sound. */
void func_800D8840(u8 *shot)
{
    extern u8 W_800D9260[];
    extern u8 W_800D9258[];
    extern s32 W_800D9268[];
    extern s32 W_800D9288[];
    extern u8 W_800D92A8[];
    u8 level;
    u8 i;

    Homing_slot_free(*(s8 *)(shot + 0xD));
    shot[8] = 1;
    shot[9] = 0;
    shot[0xA] = 0;
    shot[0xB] = 0;
    shot[0xC] = 0;
    shot[0xD] = 0;
    shot[0xE] = 0;
    shot[0xF] = 0;
    shot[0] |= 6;
    shot[6] |= 0x20;
    level = Player_work[0x55E];
    shot[0xBD] = 8;
    shot[0xBE] = W_800D9260[level];
    shot[0xBF] = W_800D9258[level];
    *(s32 *)(shot + 0xC0) = W_800D9268[level];
    *(s32 *)(shot + 0xC4) = Weapon_attack_get(Player_work, 0xD);
    *(s32 *)(shot + 0xC8) = W_800D9288[level];
    func_800D8AB8(shot);
    *(s32 *)(shot + 0xB4) = 0x2808080;
    Obj_model_set(shot, 0);
    for (i = 0; i < 16; i++) {
        *(s32 *)(shot + i * 4 + 0xCC) = 0;
    }
    *(u8 **)(shot + 0x78) = W_800D92A8;
    func_800D8D08(shot);
    Sound_call2(0x136, shot + 0x14);
}

/* One frame of a shot with a trail: lengthen the trail, hit-test, count down the
   timer at D_800B5712 and draw; remove the shot when it hits or the timer is out. */
void func_800D8988(u8 *shot) {
    extern u8 func_800D8A6C();
    extern s32 func_800D9010();
    void func_800D8D08();
    extern void Sound_call2();
    extern void Pl_shot_free();
    extern s16 D_800B5712[];
    u8 *trail;

    trail = shot + 0xBC;
    shot[0xBD] = (shot[0xBD] < 0x40) ? shot[0xBD] + 8 : 0x40;
    if (func_800D8A6C(shot) != 0) {
        goto remove;
    } else {
        s32 found = func_800D9010(shot);

        if (found != 0) {
            trail[1] = found;
        }
        if (func_800D91FC(shot) != 0) {
            *(s32 *)(shot + 0xB4) = 0x2808080;
        }
        if (D_800B5712[0] == 0) {
        remove:
            Sound_call2(0x137, shot + 0x14);
            Pl_shot_free(shot);
            return;
        }
        if (D_800B5712[0] != 0x7FFF) {
            D_800B5712[0]--;
        }
        func_800D8AB8(shot);
        func_800D8D08(shot);
    }
}

/*
 * Returns 0 when a bit of D_800B52CC and D_800B52EC is shared and
 * func_8004324C accepts the player, else 1.
 */
s32 func_800D8A6C(void) {
    s32 func_8004324C();
    extern u8 Player_work[];
    extern u16 D_800B52CC;
    extern u16 D_800B52EC;

    if ((D_800B52CC & D_800B52EC) && func_8004324C(Player_work) != 0) {
        return 0;
    }
    return 1;
}

#include "stage_a3_vec.h"
extern u16 Player_heading;
extern A3SVec D_800B5578;
s32 Camera_aim_pitch();
void RotMatrixYXZ();
void ScaleMatrix();
void ApplyMatrix();

/* Aims the beam: builds its matrix from the player's heading with a varying roll, sets its velocity and start point, then scales the matrix to the beam's size. */
void func_800D8AB8(u8 *shot)
{
    A3Vec scale;
    A3SVec rotation, base;

    rotation.x = Camera_aim_pitch();
    rotation.y = Player_heading & 0xFFF;
    rotation.z = (*(u16 *)0x1F800002 & 0xF) << 8;
    RotMatrixYXZ(&rotation, shot + 0x8C);
    scale.x = scale.y = scale.z = 0x1000;
    ScaleMatrix(shot + 0x8C, &scale);
    rotation.x = 0;
    rotation.y = 0;
    rotation.z = -0x1000;
    ApplyMatrix(shot + 0x8C, &rotation, &scale);
    *(s16 *)(shot + 0x44) = (u32)(scale.x * 15) >> 3;
    *(s16 *)(shot + 0x46) = (u32)(scale.y * 15) >> 3;
    *(s16 *)(shot + 0x48) = (u32)(scale.z * 15) >> 3;
    base = D_800B5578;
    *(s32 *)(shot + 0x1C) = (base.x << 16) + (*(s16 *)(shot + 0x44) << 8);
    *(s32 *)(shot + 0x20) = (base.y << 16) + (*(s16 *)(shot + 0x46) << 8);
    *(s32 *)(shot + 0x24) = (base.z << 16) + (*(s16 *)(shot + 0x48) << 8);
    *(u16 *)(shot + 0xAC) = *(u16 *)(shot + 0x14) = *(u16 *)(shot + 0x1E);
    *(u16 *)(shot + 0xAE) = *(u16 *)(shot + 0x16) = *(u16 *)(shot + 0x22);
    *(u16 *)(shot + 0xB0) = *(u16 *)(shot + 0x18) = *(u16 *)(shot + 0x26);
    *(A3Vec *)(shot + 0x34) = *(A3Vec *)(shot + 0x1C);
    *(A3SVec *)(shot + 0x2C) = *(A3SVec *)(shot + 0x14);
    *(s16 *)(shot + 0x44) = (scale.x * *(s8 *)(shot + 0xBF)) >> 4;
    *(s16 *)(shot + 0x46) = (scale.y * *(s8 *)(shot + 0xBF)) >> 4;
    *(s16 *)(shot + 0x48) = (scale.z * *(s8 *)(shot + 0xBF)) >> 4;
    scale.x = scale.y = *(s32 *)(shot + 0xC8);
    scale.z = *(s8 *)(shot + 0xBE) * shot[0xBD];
    ScaleMatrix(shot + 0x8C, &scale);
}

typedef struct { s16 x, y, z, pad; } Sv_800D8D08;
typedef struct { s32 x, y, z, pad; } Vec_800D8D08;
typedef struct { u8 pad0; u8 length; u8 pad2[2]; s32 width; s32 color; } Trail_800D8D08;

/* Draw the shot's trail as segments ahead of its position, one per 8 units of the
   length at 0xBD and a shorter one for the rest, then clear each segment's words. */
void func_800D8D08(u8 *shot) {
    void Hit_capsule_add();
    Vec_800D8D08 step;
    Sv_800D8D08 a;
    Sv_800D8D08 b;
    Trail_800D8D08 *trail = (Trail_800D8D08 *)(shot + 0xBC);
    u8 i;
    s32 rest;
    s32 end;

    step.x = *(s16 *)(shot + 0x44) << 8;
    step.y = *(s16 *)(shot + 0x46) << 8;
    step.z = *(s16 *)(shot + 0x48) << 8;
    for (i = 0; i < (trail->length >> 3); i++) {
        end = i * 8 | 6;
        a.x = (*(s32 *)(shot + 0x1C) + step.x * (u8)end) >> 16;
        a.y = (*(s32 *)(shot + 0x20) + step.y * (u8)end) >> 16;
        a.z = (*(s32 *)(shot + 0x24) + step.z * (u8)end) >> 16;
        end = i * 8 | 1;
        b.x = (*(s32 *)(shot + 0x1C) + step.x * (u8)end) >> 16;
        b.y = (*(s32 *)(shot + 0x20) + step.y * (u8)end) >> 16;
        b.z = (*(s32 *)(shot + 0x24) + step.z * (u8)end) >> 16;
        Hit_capsule_add(&a, trail->width, &b, trail->width, 0x200, 0x4000, shot[1],
                      shot + 0xCC + i * 4, trail->color | 0x08000000, 0, 0x80);
        *(s32 *)(shot + i * 8 + 0xCC) = 0;
        *(s32 *)(shot + i * 8 + 0xD0) = 0;
    }
    rest = trail->length & 7;
    if (rest != 0 && i < 8) {
        a.x = (*(s32 *)(shot + 0x1C) + step.x * (u8)(i * 8 | rest)) >> 16;
        a.y = (*(s32 *)(shot + 0x20) + step.y * (u8)(i * 8 | rest)) >> 16;
        a.z = (*(s32 *)(shot + 0x24) + step.z * (u8)(i * 8 | rest)) >> 16;
        b.x = (*(s32 *)(shot + 0x1C) + step.x * ((i * 8) & 0xF8)) >> 16;
        b.y = (*(s32 *)(shot + 0x20) + step.y * ((i * 8) & 0xF8)) >> 16;
        b.z = (*(s32 *)(shot + 0x24) + step.z * ((i * 8) & 0xF8)) >> 16;
        Hit_capsule_add(&a, trail->width, &b, trail->width, 0x200, 0x4000, shot[1],
                      shot + 0xCC + i * 4, trail->color | 0x08000000, 0, 0x80);
        *(s32 *)(shot + i * 8 + 0xCC) = 0;
        *(s32 *)(shot + i * 8 + 0xD0) = 0;
    }
}


#include "types.h"
typedef struct { s32 x, y, z, w; } Vector_800D9010;
typedef struct { s16 x, y, z, w; } Short4_800D9010;

/*
 * Tests the shot's next steps one by one (the byte at 0xBD gives how many) with
 * func_80049C54; on a hit it sometimes leaves a 0x8A effect and returns the
 * step number, else 0.
 */
s32 func_800D9010(u8 *shot) {
    s32 func_80049C54();
    u8 *Effect_alloc();
    extern u8 W_800D92A8[];
    Vector_800D9010 velocity;
    Short4_800D9010 next;
    Short4_800D9010 point;
    u8 *trail = shot + 0xBC;
    u8 *child;
    u8 i;

    velocity.x = *(s16 *)(shot + 0x44) << 8;
    velocity.y = *(s16 *)(shot + 0x46) << 8;
    velocity.z = *(s16 *)(shot + 0x48) << 8;
    for (i = 0; i < trail[1]; i++) {
        next.x = (*(s32 *)(shot + 0x1C) + velocity.x * (u8)(i + 1)) >> 16;
        next.y = (*(s32 *)(shot + 0x20) + velocity.y * (u8)(i + 1)) >> 16;
        next.z = (*(s32 *)(shot + 0x24) + velocity.z * (u8)(i + 1)) >> 16;
        point.x = (*(s32 *)(shot + 0x1C) + velocity.x * i) >> 16;
        point.y = (*(s32 *)(shot + 0x20) + velocity.y * i) >> 16;
        point.z = (*(s32 *)(shot + 0x24) + velocity.z * i) >> 16;
        if (func_80049C54(&next, &point, W_800D92A8, 0xFFFF) != 0) {
            if ((*(u16 *)0x1F800002 & 3) == 0) {
                child = Effect_alloc();
                if (child != 0) {
                    child[0] = 1;
                    child[2] = 0x8A;
                    child[3] = 1;
                    *(u16 *)(child + 0x1C) = point.x;
                    *(u16 *)(child + 0x1E) = point.y;
                    *(u16 *)(child + 0x20) = point.z;
                }
            }
            return i + 1;
        }
    }
    return 0;
}

/* Returns 1 if any of the trail's eighth-step entries at 0xCC still has a non-zero top byte. */
s32 func_800D91FC(u8 *shot)
{
    u8 i;

    for (i = 0; i < shot[0xBD] / 8; i++) {
        if (*(s32 *)(shot + i * 8 + 0xCC) & 0xFF000000) {
            return 1;
        }
    }
    return 0;
}


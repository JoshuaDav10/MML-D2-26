#include "common.h"

/* Run the state handler picked by the byte at 8 of the work area. */
void func_800D8804(u8 *work) {
    extern void (*W_800D8C28[])();

    W_800D8C28[work[8]](work);
}

#include "types.h"
/* Moves to the next step of the routine at 0x8 and sounds 0x12B. */
void func_800D8840(u8 *shot) {
    void Homing_slot_free();
    void Sound_call2();
    u8 unused[24];

    Homing_slot_free(*(s8 *)(shot + 0xD));
    shot[0xB] = 0;
    shot[8]++;
    Sound_call2(0x12B, shot + 0x14);
}

#include "stage_a3_vec.h"
extern u8 Player_work[];
extern s8 D_800B56E0;
extern u8 D_80089ADA;
u8 *Obj_work_get(s32);
s32 Weapon_range_get(void *, s32);
void VectorNormalS();
void func_8004B5CC();
void Pl_shot_free();
void Sound_call();
s32 rand();

/* One frame of the vacuum: pushes (or, at strength 0 or less, takes in) nearby pickups around the owner, then counts down the energy and removes the shot when it is used up. */
void func_800D888C(u8 *shot)
{
    extern s16 W_800D8C30[];
    extern struct { u8 bytes[0x48]; } D_800A3B40[];
    extern struct { u8 bytes[0xC]; } D_8008A310[];
    A3SVec center, pos, old, moved;
    A3Vec diff;
    u8 *owner;
    s32 reach;
    s16 strength;
    u32 i;
    s16 left;

    shot[0xB]++;
    owner = Obj_work_get(*(s8 *)(shot + 0xC));
    center = *(A3SVec *)(owner + 0x14);
    reach = Weapon_range_get(Player_work, 7);
    strength = W_800D8C30[D_800B56E0];
    for (i = 0; i < 0x40; i++) {
        u8 *item = D_800A3B40[i].bytes;

        if (*(s8 *)item != 0 && item[2] == 0x87 && item[8] < 5) {
            pos = *(A3SVec *)(item + 0x38);
            diff.x = center.x - pos.x;
            if ((u32)(diff.x + reach) > reach * 2) {
                continue;
            }
            diff.y = center.y - pos.y;
            if ((u32)(diff.y + reach) > reach * 2) {
                continue;
            }
            diff.z = center.z - pos.z;
            if ((u32)(diff.z + reach) > reach * 2) {
                continue;
            }
            if ((u32)(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z) < reach * reach) {
                VectorNormalS(&diff, &pos);
                old = *(A3SVec *)(item + 0x38);
                if (strength > 0) {
                    *(u16 *)(item + 0x38) += (pos.x * strength) >> 12;
                    *(u16 *)(item + 0x3C) += (pos.z * strength) >> 12;
                    moved = *(A3SVec *)(item + 0x38);
                    func_8004B5CC(&moved, &old, 1, &D_8008A310[item[0xA]]);
                    *(u16 *)(item + 0x38) = moved.x;
                    *(u16 *)(item + 0x3A) = moved.y;
                    *(u16 *)(item + 0x3C) = moved.z;
                } else {
                    *(u16 *)(item + 0x38) = center.x - ((pos.x * ((rand() & 0x1F) - 0x10)) >> 12);
                    *(u16 *)(item + 0x3A) = center.y - 0x8C;
                    *(u16 *)(item + 0x3C) = center.z - ((pos.z * ((rand() & 0x1F) - 0x10)) >> 12);
                    break;
                }
            }
        }
    }
    if (*(s8 *)(owner + 0x170) == 7) {
        left = *(s16 *)(owner + 0x532);
        if (left == 0) {
            Sound_call(0x12C, 0, 0);
        } else {
            if (left != 0x7FFF) {
                *(s16 *)(owner + 0x532) = left - 1;
            }
            if (!(owner[0x100] > D_80089ADA)) {
                return;
            }
            Sound_call(0x12C, 0, 0);
        }
    }
    Pl_shot_free(shot);
}

/* Empty. This 2-instruction body is the single most duplicated function in
 * the game: 342 instances across the level files. */
void func_800D8C20(void) {
}


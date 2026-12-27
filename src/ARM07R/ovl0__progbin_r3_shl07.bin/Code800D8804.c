#include "common.h"

/* Runs one frame of a weapon's player shot: calls the routine that the table
   holds for the shot's mode (byte 8). */
void Weapon_shot_run(u8 *shot) {
    extern void (*Weapon7_shot_mode_tbl[])();

    Weapon7_shot_mode_tbl[shot[8]](shot);
}

#include "types.h"
/* First frame of the Vacuum Arm's shot (weapon 7): gives back the homing slot,
   goes to mode 1 and starts sound 0x12B. */
void Weapon7_shot_init(u8 *shot) {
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

/* One frame of the Vacuum Arm (weapon 7). Every live pickup (effect kind 0x87, mode
   below 5) within the distance level's reach of the player is drawn in: along X
   and Z by the pull of the special level (D_800B56E0), stopped by the map; where
   the table gives 0 or less the pickup is put beside the player at once, and no
   further pickup is looked at that frame. The vacuum runs on while the weapon
   stays fitted, has ammo (one unit a frame) and the arm's frame has not passed
   the cool-down frame; else the shot is freed, with sound 0x12C unless the
   weapon was changed. */
void Weapon7_pickups_pull(u8 *shot)
{
    extern s16 Weapon7_pull_tbl[];
    extern struct { u8 bytes[0x48]; } D_800A3B40[];
    extern struct { u8 bytes[0xC]; } D_8008A310[];
    A3SVec mouth, at, before, moved;
    A3Vec gap;
    u8 *owner;
    s32 reach;
    s16 pull;
    u32 i;
    s16 ammo;

    shot[0xB]++;
    owner = Obj_work_get(*(s8 *)(shot + 0xC));
    mouth = *(A3SVec *)(owner + 0x14);
    reach = Weapon_range_get(Player_work, 7);
    pull = Weapon7_pull_tbl[D_800B56E0];
    for (i = 0; i < 0x40; i++) {
        u8 *pickup = D_800A3B40[i].bytes;

        if (*(s8 *)pickup != 0 && pickup[2] == 0x87 && pickup[8] < 5) {
            at = *(A3SVec *)(pickup + 0x38);
            gap.x = mouth.x - at.x;
            if ((u32)(gap.x + reach) > reach * 2) {
                continue;
            }
            gap.y = mouth.y - at.y;
            if ((u32)(gap.y + reach) > reach * 2) {
                continue;
            }
            gap.z = mouth.z - at.z;
            if ((u32)(gap.z + reach) > reach * 2) {
                continue;
            }
            if ((u32)(gap.x * gap.x + gap.y * gap.y + gap.z * gap.z) < reach * reach) {
                VectorNormalS(&gap, &at);
                before = *(A3SVec *)(pickup + 0x38);
                if (pull > 0) {
                    *(u16 *)(pickup + 0x38) += (at.x * pull) >> 12;
                    *(u16 *)(pickup + 0x3C) += (at.z * pull) >> 12;
                    moved = *(A3SVec *)(pickup + 0x38);
                    func_8004B5CC(&moved, &before, 1, &D_8008A310[pickup[0xA]]);
                    *(u16 *)(pickup + 0x38) = moved.x;
                    *(u16 *)(pickup + 0x3A) = moved.y;
                    *(u16 *)(pickup + 0x3C) = moved.z;
                } else {
                    *(u16 *)(pickup + 0x38) = mouth.x - ((at.x * ((rand() & 0x1F) - 0x10)) >> 12);
                    *(u16 *)(pickup + 0x3A) = mouth.y - 0x8C;
                    *(u16 *)(pickup + 0x3C) = mouth.z - ((at.z * ((rand() & 0x1F) - 0x10)) >> 12);
                    break;
                }
            }
        }
    }
    if (*(s8 *)(owner + 0x170) == 7) {
        ammo = *(s16 *)(owner + 0x532);
        if (ammo == 0) {
            Sound_call(0x12C, 0, 0);
        } else {
            if (ammo != 0x7FFF) {
                *(s16 *)(owner + 0x532) = ammo - 1;
            }
            if (!(owner[0x100] > D_80089ADA)) {
                return;
            }
            Sound_call(0x12C, 0, 0);
        }
    }
    Pl_shot_free(shot);
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_800D8C20(void) {
}


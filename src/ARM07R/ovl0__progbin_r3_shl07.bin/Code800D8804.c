#include "common.h"
#include "rock_neo/effect_kinds.h"
#include "rock_neo/player_work.h"
#include "rock_neo/shot_kinds.h"
#include "auto_draft.h"
#include "rock_neo/obj_work.h"

/* Runs one frame of a weapon's player shot: calls the routine that the table
   holds for the shot's mode (byte 8). */
void Weapon_shot_run(u8 *shot) {
    extern void (*Weapon7_shot_mode_tbl[])();

    Weapon7_shot_mode_tbl[shot[8]](shot);
}

#include "types.h"
/* First frame of the Vacuum Arm's shot (weapon 7): gives back the homing slot,
   goes to mode 1 and starts sound 0x12B. */
void Weapon7_shot_init(WEAPON7_WORK *shot) {
    void Homing_slot_free();
    void Sound_call2();
    u8 unused[24];

    Homing_slot_free((s8)shot->xD);
    shot->age = 0;
    shot->mode++;
    Sound_call2(0x12B, &shot->x);
}

#include "stage_a3_vec.h"
extern u8 Player_work[];
extern s8 Player_weapon7_special_level;
extern u8 Weapon7_arm_end_frame;
u8 *Obj_work_get(s32);
s32 Weapon_range_get(void *, s32);
void VectorNormalS();
void Vec_map_collide();
void Pl_shot_free();
void Sound_call();
s32 rand();

/* One frame of the Vacuum Arm (weapon 7). Every live pickup (effect kind 0x87, mode
   below 5) within the distance level's reach of the player is drawn in: along X
   and Z by the pull of the special level (Player_weapon7_special_level), stopped by the map; where
   the table gives 0 or less the pickup is put beside the player at once, and no
   further pickup is looked at that frame. The vacuum runs on while the weapon
   stays fitted, has ammo (one unit a frame) and the arm's frame has not passed
   the cool-down frame; else the shot is freed, with sound 0x12C unless the
   weapon was changed. */
void Weapon7_pickups_pull(WEAPON7_WORK *shot)
{
    extern s16 Weapon7_pull_tbl[];
    extern struct { u8 bytes[0x48]; } Effect_pool[];
    extern struct { u8 bytes[0xC]; } Debris_body_box_tbl[];
    A3SVec mouth, at, before, moved;
    A3Vec gap;
    PLAYER_WORK *owner;
    s32 reach;
    s16 pull;
    u32 i;
    s16 ammo;

    shot->age++;
    owner = Obj_work_get(shot->owner_id);
    mouth = *(A3SVec *)&owner->x;
    reach = Weapon_range_get(Player_work, 7);
    pull = Weapon7_pull_tbl[Player_weapon7_special_level];
    for (i = 0; i < 0x40; i++) {
        EFFECT87_WORK *pickup = Effect_pool[i].bytes;

        if ((s8)pickup->flags != 0 && pickup->kind == 0x87 && pickup->mode < 5) {
            at = *(A3SVec *)&pickup->pos_x;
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
                before = *(A3SVec *)&pickup->pos_x;
                if (pull > 0) {
                    pickup->pos_x += (at.x * pull) >> 12;
                    pickup->pos_z += (at.z * pull) >> 12;
                    moved = *(A3SVec *)&pickup->pos_x;
                    Vec_map_collide(&moved, &before, 1, &Debris_body_box_tbl[pickup->step]);
                    pickup->pos_x = moved.x;
                    pickup->pos_y = moved.y;
                    pickup->pos_z = moved.z;
                } else {
                    pickup->pos_x = mouth.x - ((at.x * ((rand() & 0x1F) - 0x10)) >> 12);
                    pickup->pos_y = mouth.y - 0x8C;
                    pickup->pos_z = mouth.z - ((at.z * ((rand() & 0x1F) - 0x10)) >> 12);
                    break;
                }
            }
        }
    }
    if (owner->weapon_right_no == 7) {
        /* player + 0x532: energy left in weapon 7 */
        ammo = owner->weapon_data[7].ammo;
        if (ammo == 0) {
            Sound_call(0x12C, 0, 0);
        } else {
            if (ammo != 0x7FFF) {
                owner->weapon_data[7].ammo = ammo - 1;
            }
            if (!(owner->anim2_start > Weapon7_arm_end_frame)) {
                return;
            }
            Sound_call(0x12C, 0, 0);
        }
    }
    Pl_shot_free(shot);
}

/* Does nothing. */
void Weapon7_unused_empty(void) {
}


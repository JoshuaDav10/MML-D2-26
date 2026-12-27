#include "common.h"
#include "rock_neo/effect_kinds.h"
#include "rock_neo/obj_work.h"
#include "rock_neo/player_work.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
/* Takes control from the player for a scene: stops input and returns 1 once the
   player is standing (or aiming with Game_work+0x83 set) with no shot in progress,
   is already scripted, or is not live. From a ledge hang it asks to let go and
   returns 0. On success two SPU voices are stopped. */
s32 Pl_control_take_try(PLAYER_WORK *player) {
    typedef struct { u8 pad[0x83]; u8 flag; } Game_80042238;
    extern Game_80042238 Game_work;
    s32 Pl_arm_busy_check();
    void Sound_voice_off();

    player->invincible = -1;
    player->control |= 0x40;
    if (player->flags & 1) {
        if (player->mode == 1) {
            if (player->act == 0 || (player->act == 14 && Game_work.flag != 0)) {
                if (Pl_arm_busy_check(player) == 0) {
                    goto reset;
                }
            }
            if ((*(u32 *)&player->mode & 0xFFFF00) == 0x20D00) {
                player->step = 6;
            }
        }
        if (player->mode != 3) {
            return 0;
        }
    }
reset:
    player->turn_speed = 0;
    Sound_voice_off(0x16);
    Sound_voice_off(0x17);
    return 1;
}

/* Gives control back to the player after a scene: clears the face, blink, hit and
   push values. A scripted player is sent to step 3, which returns to play. */
void Pl_control_return(PLAYER_WORK *player) {
    void Pl_face_set();

    Pl_face_set(player, 0, 0);
    player->invincible = 0;
    player->blink_time = 0;
    player->hurt_side = 0;
    player->stagger = 0;
    player->hit_word = 0;
    M2C_FIELD(player, s32 *, 0x18C) = 0;
    *(s32 *)&player->hit_from_x = 0;
    *(s32 *)&player->hit_from_z = 0;
    player->face_a = 0;
    player->face_b = 0;
    if (player->flags & 1) {
        player->flags = 3;
        player->enable = 3;
        if (player->mode == 3) {
            player->act = 3;
            return;
        }
    }
    player->control = 8;
}

/* Stops the player's firing: clears the fire requests and bit 0 of 0x175, and
   puts the second animation track back on the main animation. */
void Pl00_shot_enable_off(PLAYER_WORK *player) {
    player->arm_flags = 0;
    player->fire_pending = 0;
    player->fire_enable = (u8) (player->fire_enable & 0xFE);
    player->anim2_no = (u8) player->anim_no;
    player->anim2_start = (u8) player->anim_start;
}

/* Allows the player to fire again: sets bit 0 of 0x175. */
void Pl00_shot_enable_on(PLAYER_WORK *player) {
    player->fire_enable = (u8) (player->fire_enable | 1);
}

/* Returns the arm animation (0x60 to 0x63) for firing the weapon at 0x171; while
   running or run-jumping it depends on the direction moved. */
s32 Pl_arm_left_anim_get(PLAYER_WORK *player) {
    switch (player->act) {
    case 2:
    case 8:
        switch (*(s8 *)&player->move_dir) {
        case 0:
            return 0x61;
        case 1:
            return 0x63;
        case 3:
            return 0x62;
        default:
            return 0x60;
        }
    case 0:
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 9:
    case 10:
    default:
        return 0x60;
    }
}

/* Returns the arm animation (0x40 to 0x43) for firing the weapon at 0x170; while
   running or run-jumping it depends on the direction moved. */
s32 Pl_arm_right_anim_get(PLAYER_WORK *player) {
    switch (player->act) {
    case 2:
    case 8:
        switch (*(s8 *)&player->move_dir) {
        case 0:
            return 0x41;
        case 1:
            return 0x43;
        case 3:
            return 0x42;
        default:
            return 0x40;
        }
    case 0:
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 9:
    case 10:
    default:
        return 0x40;
    }
}

/* Sets a given effect to a blast (kind 0x80, variant 2) at one of the player's
   parts, chosen by half the step byte. No caller was found. */
void Pl_part_blast_set(PLAYER_WORK *player, EFFECT80_WORK *effect) {
    typedef struct { s16 x, y, z, pad; } SVector_800424D4;

    effect->flags = 7;
    effect->kind = 0x80;
    effect->variant = 2;
    *(SVector_800424D4 *)&effect->pos_x = *(SVector_800424D4 *)((u8 *)player + (player->step >> 1) * 8 + 0x3A8);
}

/* Sets a given effect to a puff 0x10 below the player (point 0) or below the part
   at 0x418 (point 1) or 0x400 (point 2). Used by the dash. */
void Pl_puff_set(PLAYER_WORK *player, EFFECT_WORK *effect, s16 point) {
    effect->flags = 3;
    effect->kind = 0x83;
    effect->variant = 0;
    switch (point) {
    case 0:
        M2C_FIELD(effect, u16 *, 0x1C) = (u16)player->x;
        M2C_FIELD(effect, u16 *, 0x1E) = (u16)player->y + 0x10;
        M2C_FIELD(effect, u16 *, 0x20) = (u16)player->z;
        break;
    case 1:
        M2C_FIELD(effect, u16 *, 0x1C) = M2C_FIELD(player, u16 *, 0x418);
        M2C_FIELD(effect, u16 *, 0x1E) = M2C_FIELD(player, u16 *, 0x41A) + 0x10;
        M2C_FIELD(effect, u16 *, 0x20) = M2C_FIELD(player, u16 *, 0x41C);
        break;
    case 2:
        M2C_FIELD(effect, u16 *, 0x1C) = M2C_FIELD(player, u16 *, 0x400);
        M2C_FIELD(effect, u16 *, 0x1E) = M2C_FIELD(player, u16 *, 0x402) + 0x10;
        M2C_FIELD(effect, u16 *, 0x20) = M2C_FIELD(player, u16 *, 0x404);
        break;
    }
}

/* Sets the player's 16 button masks from one row of the layout table and builds
   the masks that join two of them. */
void Pl_pad_layout_set(PLAYER_WORK *player, s32 layout) {
    extern u16 Pl_pad_layout_tbl[][16];
    u32 i;

    for (i = 0; i < 16; i++) {
        *(u16 *)((u8 *)player + 0x124 + i * 2) = Pl_pad_layout_tbl[layout][i];
    }
    M2C_FIELD(player, u16 *, 0x144) = player->key_forward | player->key_back;
    M2C_FIELD(player, u16 *, 0x146) = player->key_forward;
    M2C_FIELD(player, u16 *, 0x148) = player->key_run_left | player->key_run_right;
    M2C_FIELD(player, u16 *, 0x14A) = player->key_run_right;
    M2C_FIELD(player, u16 *, 0x14C) = player->key_run_left | player->key_run_right;
    M2C_FIELD(player, u16 *, 0x14E) = player->key_run_left;
    M2C_FIELD(player, u16 *, 0x150) = player->key_forward | player->key_back;
    M2C_FIELD(player, u16 *, 0x152) = player->key_forward;
    M2C_FIELD(player, u16 *, 0x154) = player->key_forward | player->key_back;
    M2C_FIELD(player, u16 *, 0x156) = player->key_back;
    M2C_FIELD(player, u16 *, 0x158) = player->key_run_left | player->key_run_right;
    M2C_FIELD(player, u16 *, 0x15A) = player->key_run_left;
    M2C_FIELD(player, u16 *, 0x15C) = player->key_run_left | player->key_run_right;
    M2C_FIELD(player, u16 *, 0x15E) = player->key_run_right;
    M2C_FIELD(player, u16 *, 0x160) = player->key_forward | player->key_back;
    M2C_FIELD(player, u16 *, 0x162) = player->key_back;
}


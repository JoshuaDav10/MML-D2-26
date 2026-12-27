#include "common.h"
#include "rock_neo/obj_work.h"
#include "rock_neo/player_work.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
/* Takes control from the player for a scene: stops input and returns 1 once the
   player is standing (or aiming with Game_work+0x83 set) with no shot in progress,
   is already scripted, or is not live. From a ledge hang it asks to let go and
   returns 0. On success two SPU voices are stopped. */
s32 Pl_control_take_try(u8 *player) {
    typedef struct { u8 pad[0x83]; u8 flag; } Game_80042238;
    extern Game_80042238 Game_work;
    s32 Pl_arm_busy_check();
    void Sound_voice_off();

    *(s8 *)(player + 0x449) = -1;
    player[0xBD] |= 0x40;
    if (player[0] & 1) {
        if (player[8] == 1) {
            if (player[9] == 0 || (player[9] == 14 && Game_work.flag != 0)) {
                if (Pl_arm_busy_check(player) == 0) {
                    goto reset;
                }
            }
            if ((*(u32 *)(player + 8) & 0xFFFF00) == 0x20D00) {
                player[0xA] = 6;
            }
        }
        if (player[8] != 3) {
            return 0;
        }
    }
reset:
    *(s16 *)(player + 0xB4) = 0;
    Sound_voice_off(0x16);
    Sound_voice_off(0x17);
    return 1;
}

/* Gives control back to the player after a scene: clears the face, blink, hit and
   push values. A scripted player is sent to step 3, which returns to play. */
void Pl_control_return(u8 *player) {
    void Pl_face_set();

    Pl_face_set(player, 0, 0);
    player[0x449] = 0;
    player[0x111] = 0;
    player[0x71] = 0;
    player[0x73] = 0;
    *(s32 *)(player + 0x188) = 0;
    *(s32 *)(player + 0x18C) = 0;
    *(s32 *)(player + 0x190) = 0;
    *(s32 *)(player + 0x194) = 0;
    player[0x168] = 0;
    player[0x169] = 0;
    if (player[0] & 1) {
        player[0] = 3;
        player[6] = 3;
        if (player[8] == 3) {
            player[9] = 3;
            return;
        }
    }
    player[0xBD] = 8;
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
s32 Pl_arm_left_anim_get(u8 *player) {
    switch (player[9]) {
    case 2:
    case 8:
        switch (*(s8 *)&player[0x112]) {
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
s32 Pl_arm_right_anim_get(u8 *player) {
    switch (player[9]) {
    case 2:
    case 8:
        switch (*(s8 *)&player[0x112]) {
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
void Pl_part_blast_set(u8 *player, u8 *effect) {
    typedef struct { s16 x, y, z, pad; } SVector_800424D4;

    effect[0] = 7;
    effect[2] = 0x80;
    effect[3] = 2;
    *(SVector_800424D4 *)(effect + 0x38) = *(SVector_800424D4 *)(player + (player[0xA] >> 1) * 8 + 0x3A8);
}

/* Sets a given effect to a puff 0x10 below the player (point 0) or below the part
   at 0x418 (point 1) or 0x400 (point 2). Used by the dash. */
void Pl_puff_set(u8 *player, EFFECT_WORK *effect, s16 point) {
    effect->flags = 3;
    effect->kind = 0x83;
    effect->variant = 0;
    switch (point) {
    case 0:
        M2C_FIELD(effect, u16 *, 0x1C) = *(u16 *)(player + 0x14);
        M2C_FIELD(effect, u16 *, 0x1E) = *(u16 *)(player + 0x16) + 0x10;
        M2C_FIELD(effect, u16 *, 0x20) = *(u16 *)(player + 0x18);
        break;
    case 1:
        M2C_FIELD(effect, u16 *, 0x1C) = *(u16 *)(player + 0x418);
        M2C_FIELD(effect, u16 *, 0x1E) = *(u16 *)(player + 0x41A) + 0x10;
        M2C_FIELD(effect, u16 *, 0x20) = *(u16 *)(player + 0x41C);
        break;
    case 2:
        M2C_FIELD(effect, u16 *, 0x1C) = *(u16 *)(player + 0x400);
        M2C_FIELD(effect, u16 *, 0x1E) = *(u16 *)(player + 0x402) + 0x10;
        M2C_FIELD(effect, u16 *, 0x20) = *(u16 *)(player + 0x404);
        break;
    }
}

/* Sets the player's 16 button masks from one row of the layout table and builds
   the masks that join two of them. */
void Pl_pad_layout_set(u8 *player, s32 layout) {
    extern u16 Pl_pad_layout_tbl[][16];
    u32 i;

    for (i = 0; i < 16; i++) {
        *(u16 *)(player + 0x124 + i * 2) = Pl_pad_layout_tbl[layout][i];
    }
    *(u16 *)(player + 0x144) = *(u16 *)(player + 0x124) | *(u16 *)(player + 0x126);
    *(u16 *)(player + 0x146) = *(u16 *)(player + 0x124);
    *(u16 *)(player + 0x148) = *(u16 *)(player + 0x12C) | *(u16 *)(player + 0x12E);
    *(u16 *)(player + 0x14A) = *(u16 *)(player + 0x12E);
    *(u16 *)(player + 0x14C) = *(u16 *)(player + 0x12C) | *(u16 *)(player + 0x12E);
    *(u16 *)(player + 0x14E) = *(u16 *)(player + 0x12C);
    *(u16 *)(player + 0x150) = *(u16 *)(player + 0x124) | *(u16 *)(player + 0x126);
    *(u16 *)(player + 0x152) = *(u16 *)(player + 0x124);
    *(u16 *)(player + 0x154) = *(u16 *)(player + 0x124) | *(u16 *)(player + 0x126);
    *(u16 *)(player + 0x156) = *(u16 *)(player + 0x126);
    *(u16 *)(player + 0x158) = *(u16 *)(player + 0x12C) | *(u16 *)(player + 0x12E);
    *(u16 *)(player + 0x15A) = *(u16 *)(player + 0x12C);
    *(u16 *)(player + 0x15C) = *(u16 *)(player + 0x12C) | *(u16 *)(player + 0x12E);
    *(u16 *)(player + 0x15E) = *(u16 *)(player + 0x12E);
    *(u16 *)(player + 0x160) = *(u16 *)(player + 0x124) | *(u16 *)(player + 0x126);
    *(u16 *)(player + 0x162) = *(u16 *)(player + 0x126);
}


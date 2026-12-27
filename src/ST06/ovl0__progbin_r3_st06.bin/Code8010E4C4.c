#include "common.h"
#include "stage_talk_update.h"
#include "stage_npc_actor.h"
#include "stage_actor_update.h"
#include "stage_anim_actor.h"
#include "stage_spinning_actor.h"
#include "stage_channel_pair.h"
#include "stage_wide_face_anim.h"
#include "stage_thrown_object.h"
#include "stage_path_actor.h"
#include "auto_draft.h"

/* Split from Code801004B4.c. Jump tables are aligned to 8 bytes from the
 * start of each original source file, and the tables on either side of
 * this point are aligned differently. The original boundary lies after
 * Actor14_talk_run and no later than Actor14_r2_talk. */

extern void (*Actor24_r3_mode_tbl[])(u8 *);
extern void (*Actor25_r4_v0_mode_tbl[])(u8 *);
extern void (*Actor25_r4_v1_mode_tbl[])(u8 *);
extern void (*Actor26_r4_v0_mode_tbl[])(u8 *);
extern void (*Actor26_r4_v1_mode_tbl[])(u8 *);
extern void (*D_8012547C[])(u8 *);
extern void (*Actor2E_mode_tbl[])(u8 *);
extern void (*D_80125568[])(u8 *);
extern void (*Small_obj0A_mode_tbl[])(u8 *);
extern void (*Small_obj0B_mode_tbl[])(u8 *);
extern void (*Small_obj13_mode_tbl[])(u8 *);
extern void (*Small_obj1D_mode_tbl[])(u8 *);
extern void (*Eve_work07_mode_tbl[])(u8 *);
extern void (*Eve_work08_mode_tbl[])(u8 *);
extern void (*Shot00_mode_tbl[])(u8 *);
extern void (*Shot04_mode_tbl[])(u8 *);
extern void (*Shot10_mode_tbl[])(u8 *);
extern void (*D_8012B848[])(u8 *);
extern void (*Shot16_mode_tbl[])(u8 *);

typedef struct {
    u8 pad0[8];
    u8 routine, step;
    u8 padA[3];
    s8 newPose;
    s8 pose;
} Actor_8010E4C4;

typedef struct {
    s32 zenny;
} Fund_8010E4C4;

/* The engine's message state, reached from the symbol below Moji_flag. */
typedef struct {
    u8 pad0[0x5C];
    u32 moji;
} Talk_8010E4C4;

#define MOJI (*(u32 *)&Moji_flag)

/* Mode 3, the talk about donations for rebuilding the town, by step (byte 9). The answer to a menu
   leads to one of six funds (step 1), which tells how much is still missing; steps 2 to 7 add the
   chosen amount to that fund and take it from the player's money. Steps 8 to 10 handle the other
   menus, with one purchase for 1500 zenny (story flag 0x233). Step 0xFF ends the camera shot and
   goes to mode 4. */
void Actor14_r2_talk(void *param) {
    extern Talk_8010E4C4 Sce_area_step;
    extern s32 Text_amount_entered;
    extern s32 D_800C1B38;
    extern s32 D_800C1B3C;
    extern s32 D_800C1B40;
    extern s32 D_800C1B44;
    extern s32 D_800C1B48;
    extern s32 D_800C1B4C;
    extern u8 D_800C1B76;
    extern u8 D_800C1B77;
    s32 Game_money_short_check();
    s32 Game_money_add();
    void Text_arg_money_set();
    M2C_UNK Sce_flag_on(M2C_UNK);
    Actor_8010E4C4 *actor = param;
    s32 answer;
    s32 paid;
    s32 total;

    switch (actor->step) {
    case 0:
        if (!(MOJI & 0x80000000)) {
            answer = MOJI & 0xFF;
            if (answer == 1) {
                MojiTaskExec2(0, 0x63);
                actor->pose = 8;
                actor->newPose = 1;
                actor->step = 0xFF;
            } else if (answer == 0) {
                if (Game_money_short_check(-1) == -1) {
                    MojiTaskExec2(0, 0x68);
                    actor->pose = 8;
                    actor->newPose = 1;
                    actor->step = 0xFF;
                } else {
                    MojiTaskExec2(0, 0x58);
                    actor->pose = 8;
                    actor->newPose = 1;
                    actor->step = 1;
                }
            } else if (answer == 2) {
                Text_arg_money_set(0x5DC);
                MojiTaskExec2(0, 0x67);
                actor->pose = 8;
                actor->newPose = 1;
                actor->step = 9;
            }
        }
        break;
    case 1:
        if (!(MOJI & 0x80000000)) {
            switch (MOJI & 0xFF) {
            case 0:
                Text_arg_money_set(0x1F4 - D_800C1B38);
                break;
            case 1:
                Text_arg_money_set(0xC8 - D_800C1B3C);
                break;
            case 2:
                Text_arg_money_set(0xFA - D_800C1B40);
                break;
            case 3:
                Text_arg_money_set(0xC8 - D_800C1B44);
                break;
            case 4:
                Text_arg_money_set(D_800C1B77 * 180 - D_800C1B4C);
                break;
            case 5:
                Text_arg_money_set(D_800C1B76 * 150 - D_800C1B48);
                break;
            case 6:
                actor->step = 0xFF;
                return;
            }
            MojiTaskExec2(0, (MOJI & 0xFF) + 0x6C);
            actor->pose = 8;
            actor->newPose = 1;
            /* Sce_area_step.moji is Moji_flag, the answer again. Written as MOJI it
               would keep the address in a register across the call, because the
               header declares Moji_flag as an array of bytes and not a word. */
            actor->step += Sce_area_step.moji + 1;
        }
        break;
    case 2:
        if (!(MOJI & 0x80000000)) {
            paid = Text_amount_entered;
            if (paid != 0) {
                total = ((Fund_8010E4C4 *)&D_800C1B38)->zenny;
                total += paid;
                ((Fund_8010E4C4 *)&D_800C1B38)->zenny = total;
                Game_money_add(-paid, 0, 1);
                MojiTaskExec2(0, 0x73);
            }
            actor->step = 0xFF;
            actor->pose = 8;
            actor->newPose = 1;
        }
        break;
    case 3:
        if (!(MOJI & 0x80000000)) {
            paid = Text_amount_entered;
            if (paid != 0) {
                total = ((Fund_8010E4C4 *)&D_800C1B3C)->zenny;
                total += paid;
                ((Fund_8010E4C4 *)&D_800C1B3C)->zenny = total;
                Game_money_add(-paid, 0, 1);
                MojiTaskExec2(0, 0x73);
            }
            actor->step = 0xFF;
            actor->pose = 8;
            actor->newPose = 1;
        }
        break;
    case 4:
        if (!(MOJI & 0x80000000)) {
            paid = Text_amount_entered;
            if (paid != 0) {
                total = ((Fund_8010E4C4 *)&D_800C1B40)->zenny;
                total += paid;
                ((Fund_8010E4C4 *)&D_800C1B40)->zenny = total;
                Game_money_add(-paid, 0, 1);
                MojiTaskExec2(0, 0x73);
            }
            actor->step = 0xFF;
            actor->pose = 8;
            actor->newPose = 1;
        }
        break;
    case 5:
        if (!(MOJI & 0x80000000)) {
            paid = Text_amount_entered;
            if (paid != 0) {
                total = ((Fund_8010E4C4 *)&D_800C1B44)->zenny;
                total += paid;
                ((Fund_8010E4C4 *)&D_800C1B44)->zenny = total;
                Game_money_add(-paid, 0, 1);
                MojiTaskExec2(0, 0x73);
            }
            actor->step = 0xFF;
            actor->pose = 8;
            actor->newPose = 1;
        }
        break;
    case 6:
        if (!(MOJI & 0x80000000)) {
            paid = Text_amount_entered;
            if (paid != 0) {
                total = ((Fund_8010E4C4 *)&D_800C1B4C)->zenny;
                total += paid;
                ((Fund_8010E4C4 *)&D_800C1B4C)->zenny = total;
                Game_money_add(-paid, 0, 1);
                MojiTaskExec2(0, 0x73);
            }
            actor->step = 0xFF;
            actor->pose = 8;
            actor->newPose = 1;
        }
        break;
    case 7:
        if (!(MOJI & 0x80000000)) {
            paid = Text_amount_entered;
            if (paid != 0) {
                total = ((Fund_8010E4C4 *)&D_800C1B48)->zenny;
                total += paid;
                ((Fund_8010E4C4 *)&D_800C1B48)->zenny = total;
                Game_money_add(-paid, 0, 1);
                MojiTaskExec2(0, 0x73);
            }
            actor->step = 0xFF;
            actor->pose = 8;
            actor->newPose = 1;
        }
        break;
    case 8:
        if (!(MOJI & 0x80000000)) {
            switch (MOJI & 0xFF) {
            case 0:
                MojiTaskExec2(0, 0x62);
                actor->pose = 8;
                actor->newPose = 1;
                actor->step = 0xFF;
                break;
            case 1:
                MojiTaskExec2(0, 0x63);
                actor->pose = 8;
                actor->newPose = 1;
                actor->step = 0xFF;
                break;
            case 2:
                Text_arg_money_set(0x5DC);
                MojiTaskExec2(0, 0x67);
                actor->pose = 8;
                actor->newPose = 1;
                actor->step = 9;
                break;
            }
        }
        break;
    case 9:
        if (!(MOJI & 0x80000000)) {
            if ((MOJI & 0xFF) != 0) {
                MojiTaskExec2(0, 0x6A);
                actor->pose = 8;
                actor->newPose = 1;
                actor->step = 0xFF;
            } else {
                if (Game_money_short_check(-0x5DC) == -1) {
                    MojiTaskExec2(0, 0x68);
                    actor->pose = 8;
                    actor->newPose = 1;
                    actor->step = 0xFF;
                } else {
                    MojiTaskExec2(0, 0x69);
                    actor->pose = 8;
                    actor->newPose = 1;
                    Game_money_add(-0x5DC, 0, 1);
                    Sce_flag_on(0x233);
                    actor->step = 0xFF;
                }
            }
        }
        break;
    case 10:
        if (!(MOJI & 0x80000000)) {
            switch (MOJI & 0xFF) {
            case 0:
                if (Game_money_short_check(-1) == -1) {
                    MojiTaskExec2(0, 0x68);
                    actor->pose = 8;
                    actor->newPose = 1;
                    actor->step = 0xFF;
                } else {
                    MojiTaskExec2(0, 0x58);
                    actor->pose = 8;
                    actor->newPose = 1;
                    actor->step = 1;
                }
                break;
            case 1:
                MojiTaskExec2(0, 0x57);
                actor->pose = 8;
                actor->newPose = 1;
                actor->step = 0xFF;
                break;
            }
        }
        break;
    case 0xFF:
        if (!(MOJI & 0x80000000)) {
            Camera_shot_end();
            actor->pose = 1;
            actor->newPose = 1;
            actor->routine++;
        }
        break;
    }
    if (actor->newPose == 0) {
        Obj_anim_step((UpdateActor *)actor);
    } else {
        Obj_anim_set(actor, actor->pose, 0);
        actor->newPose = 0;
    }
}
#undef MOJI

extern u8 Player_status_flag;
void Obj_anim_set();
void Sce_flag_off(s32);
s32 Angle_turn_step(s16, s16, s16);

/* Mode 4: turns back to the home angle, lets the player move and be drawn again, clears story flags
 * 0x23D to 0x242 (the list of what needs repair) and goes back to mode 1. */
void Actor14_r2_talk_turn_back(u8 *actor) {
    s32 turn = Angle_turn_step(*(s16 *)(actor + 0x5E), *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x64));
    u8 *player = (u8 *)&Player_work;

    *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + turn) & 0xFFF;
    if (!(s16)turn && !Camera_in_move()) {
        Obj_anim_set(actor, 0, 0);
        actor[0xB] = 0;
        Player_status_flag &= 0x7F;
        player[0] |= 2;
        Sce_flag_off(0x23D);
        Sce_flag_off(0x23E);
        Sce_flag_off(0x23F);
        Sce_flag_off(0x240);
        Sce_flag_off(0x241);
        Sce_flag_off(0x242);
        actor[8] = 1;
    } else {
        Obj_anim_step((UpdateActor *)actor);
    }
}

s32 Map_state_get(s32, s32);
extern s32 D_800C1B38;
extern s32 D_800C1B3C;
extern s32 D_800C1B40;
extern s32 D_800C1B44;
extern s32 D_800C1B48;
extern s32 D_800C1B4C;
extern u8 D_800C1B76;
extern u8 D_800C1B77;
M2C_UNK Sce_flag_on(M2C_UNK);

/* Sets story flag 0x23D to 0x242 for each of the six donation funds that still needs money and
 * returns 1 if any does. The first four funds have a fixed sum and are skipped when their map block
 * is whole; the last two need 180 and 150 zenny for each block counted in the game work. */
s32 Actor14_r2_repair_flags_set(void) {
    s32 needed = 0;

    if (Map_state_get(6, 0x205) != 3 && D_800C1B38 != 0x1F4) {
        needed = 1;
        Sce_flag_on((M2C_UNK)0x23D);
    }
    if (Map_state_get(6, 0xFC) != 3 && D_800C1B3C != 0xC8) {
        needed = 1;
        Sce_flag_on((M2C_UNK)0x23E);
    }
    if (Map_state_get(6, 0x120) != 3 && D_800C1B40 != 0xFA) {
        needed = 1;
        Sce_flag_on((M2C_UNK)0x23F);
    }
    if (Map_state_get(5, 0x26) != 3 && D_800C1B44 != 0xC8) {
        needed = 1;
        Sce_flag_on((M2C_UNK)0x240);
    }
    if (D_800C1B4C != D_800C1B77 * 0xB4) {
        needed = 1;
        Sce_flag_on((M2C_UNK)0x241);
    }
    if (D_800C1B48 != D_800C1B76 * 0x96) {
        needed = 1;
        Sce_flag_on((M2C_UNK)0x242);
    }
    return needed;
}

extern void (*D_801251F0[])(UpdateActor *);
void Obj_anim_set();
void Obj_anim_step(UpdateActor *);
void Shadow_queue_obj(UpdateActor *, s32, s32, s32);

/* Entry of routine 11: keeps the last position and angles, runs the variant (byte 3), starts the
 * animation when it changed or steps it, and draws the shadow if flag 2 is set. */
void Actor14_r11_main(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_801251F0[((u8 *)actor)[3]](actor);
    if (actor->prevAction != actor->action) {
        Obj_anim_set(actor, actor->action, 0);
    } else {
        Obj_anim_step(actor);
    }
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x30, 0x200, 0);
    }
    actor->prevAction = actor->action;
}

M2C_UNK Actor14_r11_setup();

/* A variant that does nothing after its set-up: byte 8 only records that the set-up ran. */
void Actor14_r11_v0_run(void *actor) {
    if (M2C_FIELD(actor, u8 *, 8) == 0) {
        Actor14_r11_setup();
        M2C_FIELD(actor, u8 *, 8) = (u8) (M2C_FIELD(actor, u8 *, 8) + 1);
    }
}

RODATA_FILE(01);
s32 Actor14_r11_talk_try();

/* A talk when examined, with message 0x14: set-up, wait, turn to the player, wait for the message
 * to end, then wait for the camera and give the player control back. */
void Actor14_r11_talk_run(void *param) {
    u8 *actor = param;
    u8 *player = (u8 *)&Player_work;

    switch (actor[8]) {
    case 0:
        ((void (*)(void *))Actor14_r11_setup)(actor);
        actor[8]++;
        break;
    case 1:
        if (((s32 (*)(void *))Actor14_r11_talk_try)(actor) != 0) {
            actor[8]++;
        }
        break;
    case 2: {
        s16 turn = ((s32 (*)(void *, void *, s16, s16))Vec_turn_step)(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x64));

        *(s16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + turn) & 0xFFF;
        if (turn == 0 && ((s32 (*)(void))Camera_in_move)() == 0) {
            ((void (*)(s32, s32))MojiTaskExec2)(0, 0x14);
            actor[0xAC] = 8;
            actor[8]++;
        }
        break;
    }
    case 3:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            ((void (*)(void))Camera_shot_end)();
            actor[8]++;
        }
        break;
    case 4:
        if (((s32 (*)(void))Camera_in_move)() == 0) {
            player[0xBD] &= 0x7F;
            player[0] |= 2;
            actor[8] = 1;
        }
        break;
    }
    ((void (*)(void *, s32, s32, s32))Obj_solid_add)(actor, 1, -1, 0);
}

extern u8 D_801251F8[];
/* Set-up: model, colour and scale; puts the actor on the floor, gives it its pointer at 0x10 and
 * asks for animation 0. */
M2C_UNK Actor14_r11_setup(actor)
    u8 *actor;
{
    s32 floor_y;

    actor[0] |= 2;
    Obj_model_set((s32)actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s32 *)(actor + 0x78) = 0;
    floor_y = Obj_ground_height_get(actor);
    *(s16 *)(actor + 0x16) = floor_y;
    *(s32 *)(actor + 0x20) = floor_y << 16;
    *(u8 **)(actor + 0x10) = D_801251F8;
    *(s16 *)(actor + 0x6E) = 0;
    *(s16 *)(actor + 0xB0) = 0;
    *(s16 *)(actor + 0xB2) = 0;
    actor[0xAC] = 0;
    actor[0xAD] = 0xFF;
}

extern NpcActor *Player_examine_obj;
extern s32 Camera_pitch;
extern ActorFixed D_8012BA40;
s32 Vec_heading(void *, void *);
void Camera_shot_start(ActorFixed *, s32, s32, s32);

/* If the player examined this actor: hides the player, suspends the player's routine, points the
 * camera at the actor's head and returns 1. The angle to the player is kept, shifted right 3, as
 * targetAngle. */
s32 Actor14_r11_talk_try(UpdateActor *update) {
    NpcActor *actor = (NpcActor *)update;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    if (Player_examine_obj == actor) {
        actor->targetAngle = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        player->flags &= ~2;
        player->xBD |= 0x80;
        player->x184 = 0;
        D_8012BA40.x = actor->head.x;
        D_8012BA40.y = actor->head.y - 0x20;
        D_8012BA40.z = actor->head.z;
        Camera_shot_start(&D_8012BA40, 0x100, Vec_heading(&player->pos, &actor->pos) + 0x800, Camera_pitch);
        return 1;
    }
    return 0;
}

#include "stage_w6_move.h"
extern void (*Actor20_mode_tbl[])(u8 *);
void Shadow_queue_pos(u8 *, s32, s32, s32);

/* Keeps the last position and angles, draws a random number at 0x32E and runs the mode. With flag
 * 0x10 at 0x32C it poses the model itself and, outside mode 4, spins two joint angles: opposite ways
 * with flag 0x100, else by half the speed. With flag 8 it adds its hit sphere. Draws the shadow. */
void Actor20_main(u8 *actor) {
    u8 *work;

    actor[0xAD] = actor[0xAC];
    *(W6SVec *)(actor + 0x2C) = *(W6SVec *)(actor + 0x14);
    *(W6LVec *)(actor + 0x34) = *(W6LVec *)(actor + 0x1C);
    *(W6SVec *)(actor + 0x5C) = *(W6SVec *)(actor + 0x54);
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s16 *)(actor + 0x32E) = rand();
    Actor20_mode_tbl[actor[8]](actor);
    work = actor + 0x328;
    if (*(u16 *)(actor + 0x32C) & 0x10) {
        if (actor[0xAD] != actor[0xAC]) {
            Obj_anim_set_pose(actor, actor[0xAC], 0);
        } else {
            Obj_anim_step_pose(actor);
        }
        if (actor[8] != 4) {
            if (*(u16 *)(work + 4) & 0x100) {
                *(u16 *)(work + 0x38) = (*(u16 *)(work + 0x38) + *(s8 *)(work + 0x3D) * 40) & 0xFFF;
                *(u16 *)(work + 0x3A) = (*(u16 *)(work + 0x3A) - *(s8 *)(work + 0x3D) * 40) & 0xFFF;
            } else {
                *(u16 *)(work + 0x38) = (*(u16 *)(work + 0x38) + (*(s16 *)(actor + 0x44) >> 1)) & 0xFFF;
                *(u16 *)(work + 0x3A) = (*(u16 *)(work + 0x3A) + (*(s16 *)(actor + 0x44) >> 1)) & 0xFFF;
            }
            *(u16 *)0x1F800150 = *(u16 *)(work + 0x38);
            *(u16 *)0x1F800158 = *(u16 *)(work + 0x3A);
        }
        Obj_model_build_yaw(actor);
    } else {
        Obj_anim_set(actor, actor[0xAC], actor[0xA4]);
    }
    if (*(u16 *)(work + 4) & 8) {
        Actor20_hit_add(actor);
    }
    Shadow_queue_pos(actor + 0x180, 0xC0, 0x200, 0);
}

extern u8 **Actor_param_tbl;
extern u8 Actor20_body_box[];

/* Mode 0: model, colour, scale and life (from the parameter table; half as much when the variant is
 * not 0), body box and flags. Script bit 2 starts it in mode 4, else bit 0x10 in mode 3, else
 * mode 1. */
void Actor20_init(u8 *actor)
{
    u16 life;

    *(u16 *)(actor + 0x54) = 0;
    *(u16 *)(actor + 0x58) = 0;
    *(u32 *)(actor + 0x64) = 0;
    actor[0] |= 2;
    Obj_model_set((s32)actor, (s32)(actor + 3));
    *(u32 *)(actor + 0x158) = 0x02000200;
    *(u32 *)(actor + 0x15C) = 0x200;
    *(u16 *)(actor + 0x32C) = 0x5E;
    *(u32 *)(actor + 0x330) = 0;
    *(u32 *)(actor + 0x334) = 0;
    *(u32 *)(actor + 0x340) = 0;
    *(u32 *)(actor + 0x344) = 0;
    *(u32 *)(actor + 0x354) = 0;
    *(u16 *)(actor + 0x362) = 0;
    *(u16 *)(actor + 0x360) = 0;
    if (actor[3] == 0) {
        *(u16 *)(actor + 0x6E) = Actor_param_tbl[actor[2]][8] << 4;
    } else {
        *(u16 *)(actor + 0x6E) = Actor_param_tbl[actor[2]][8] << 3;
    }
    life = *(u16 *)(actor + 0x6E);
    *(u8 **)(actor + 0x78) = Actor20_body_box;
    *(u16 *)(actor + 0xB0) = life;
    *(u16 *)(actor + 0xB2) = life;
    if (actor[0xC] & 2) {
        actor[8] = 4;
        actor[9] = 0;
    } else if (actor[0xC] & 0x10) {
        actor[8] = 3;
        actor[9] = 0;
    } else {
        actor[8] = 1;
        actor[9] = 0;
    }
    *(u16 *)(actor + 0xA) = 0;
    Obj_anim_set(actor, 0, 0);
    *(u16 *)(actor + 0x15E) = 0x4210;
}

void Actor20_act_pick(UpdateActor *arg0);
M2C_UNK Actor20_damage_take();
extern s32 (*Actor20_act_tbl[])();

/* Mode 1: takes damage while flag 2 is set, runs the action, picks the next one when the action has
 * set flag 1, queues the actor as solid and clears the hit word. */
void Actor20_play(UpdateActor *actor) {
    if (M2C_FIELD(actor, u16 *, 0x32C) & 2) {
        Actor20_damage_take();
    }
    Actor20_act_tbl[actor->step](actor);
    if (M2C_FIELD(actor, u16 *, 0x32C) & 1) {
        Actor20_act_pick(actor);
        M2C_FIELD(actor, s16 *, 0xA) = 0;
        M2C_FIELD(actor, u16 *, 0x32C) = (u16) (M2C_FIELD(actor, u16 *, 0x32C) & 0xFFFE);
    }
    Obj_solid_add(actor, 1, 0, 0x01000008);
    M2C_FIELD(actor, s32 *, 0x340) = 0;
}

M2C_UNK Obj_riders_release();
void Obj_drops_spawn(u8 *actor, s16 *pos);
void Actor20_blast_spawn(u16 *pos);

/* Mode 2, death: for 15 frames sets off a blast at joints 3 to 0 in turn (every fourth frame), then
 * releases whatever rides on the actor, spawns its drops and sets bit 0 of byte 0xC. */
void Actor20_die(u8 *actor) {
    s32 count;

    switch (actor[0xA]) {
    case 0:
        *(s16 *)(actor + 0x330) = 0xF;
        if (actor[9] != 0) {
            actor[0xAC] = 0xB;
        }
        actor[0xA]++;
        break;
    case 1:
        count = *(u16 *)(actor + 0x330) - 1;
        *(s16 *)(actor + 0x330) = count;
        if (!(count & 3)) {
            Actor20_blast_spawn((u16 *)(actor + ((((s16)count >> 2) << 3) + 0x180)));
        }
        if (*(s16 *)(actor + 0x330) == 0) {
            Obj_riders_release(actor);
            Obj_drops_spawn(actor, (s16 *)(actor + 0x180));
            actor[0xC] |= 1;
            actor[0xA]++;
        }
        break;
    case 2:
        break;
    }
}

#include "stage_spinner_8010f618.h"
M2C_UNK Obj_move_by_heading(UpdateActor *, M2C_UNK, M2C_UNK, M2C_UNK);
void Actor20_carrier_follow(u8 *work);

/* Mode 3, the actor's part in a scene, entered when bit 0x10 of byte 0xC is set at init and steered by
   byte 0xD: 0 only holds animation 1; 1 moves until x is below 0, turns on the spot for 0x80 frames and
   moves on; 2 copies the object whose address is at 0x328, hidden or shown at set times; 3 stays hidden. */
void Actor20_scripted(Actor_8010F618 *actor) {
    Spin_8010F618 *body = &actor->body;

    switch (actor->state) {
    case 0:
        actor->action = 1;
        break;
    case 1:
        actor->action = 1;
        switch (actor->step) {
        case 0:
            actor->speed = 0x80;
            Obj_move_by_heading((UpdateActor *)actor, 0x80, 0, 0);
            if (actor->height < 0) {
                actor->body.spin = 0x80;
                actor->step++;
            }
            break;
        case 1:
            actor->turning = 1;
            actor->angle = (actor->angle + 0x10) & 0xFFF;
            if (--actor->body.spin == 0) {
                actor->step++;
            }
            break;
        case 2:
            actor->speed = 0x80;
            Obj_move_by_heading((UpdateActor *)actor, 0x80, 0, 0);
            break;
        }
        if (body->timer == 1000) {
            actor->flags &= 0xFD;
        }
        break;
    case 2:
        Actor20_carrier_follow((u8 *)actor);
        if (actor->body.timer == 0 || actor->body.timer == 0x578) {
            actor->flags &= 0xFD;
        }
        if (body->timer == 1000) {
            actor->flags |= 2;
        }
        break;
    case 3:
        actor->flags &= 0xFD;
        break;
    }
    body->timer++;
}

M2C_UNK Actor20_damage_take();
extern s32 (*Actor20_carried_act_tbl[])();

/* Mode 4, for an actor that starts out carried by another: takes damage while flag 2 is set, runs
 * its own action table (follow the carrier, drop off, fall and die) and clears the hit word. */
void Actor20_carried(void *actor) {
    if (M2C_FIELD(actor, u16 *, 0x32C) & 2) {
        Actor20_damage_take();
    }
    Actor20_carried_act_tbl[M2C_FIELD(actor, u8 *, 9)](actor);
    M2C_FIELD(actor, s32 *, 0x340) = 0;
}

/* Holds animation 0 for the delay at 0x330, then puts the actor on the floor and sets flags 0x81
 * (action done). */
void Actor20_act_wait(u8 *actor) {
    s16 floor_y;

    actor[0xAC] = 0;
    if (*(s16 *)(actor + 0x330) != 0) {
        *(s16 *)(actor + 0x330) -= 1;
    } else {
        floor_y = Obj_ground_height_get(actor);
        *(s16 *)(actor + 0x16) = floor_y;
        *(s32 *)(actor + 0x20) = floor_y << 16;
        *(u16 *)(actor + 0x32C) |= 0x81;
    }
}

typedef struct { s16 x, y, z, pad; } Pos_8010F8B0;
typedef struct { s32 x, y, z, pad; } Fixed_8010F8B0;

typedef struct {
    u8 pad00[4];
    u16 flags;
    u8 pad06[2];
    s16 time;
    s16 soundTimer;
    u8 pad0C[0x3D - 0xC];
    s8 turn;
} Work_8010F8B0;

typedef struct {
    u8 pad00;
    u8 area;
    u8 pad02;
    u8 kind;
    u8 pad04[0x14 - 4];
    Pos_8010F8B0 pos;
    Fixed_8010F8B0 fixed;
    Pos_8010F8B0 lastPos;
    Fixed_8010F8B0 lastFixed;
    s16 speedX, speedY, speedZ;
    u8 pad4A[0x56 - 0x4A];
    u16 angle;
    u8 pad58[0xAC - 0x58];
    u8 anim;
    u8 padAD[0x328 - 0xAD];
    Work_8010F8B0 work;
} Actor_8010F8B0;

/* Walks for the time set, turning by the turn side each frame. A map hit, the limits of the area or
 * (with flag 0x80) a change of floor height puts it back where it was and ends the walk; the flag
 * set tells which: 0x200 a block with life left, 0x1000 the others. */
void Actor20_act_walk(void *param) {
    s32 Sound_call2();
    s32 Obj_map_hit_check();
    s32 Map_hit_life_get();
    extern s32 Map_ground_height_box_get();
    Actor_8010F8B0 *actor = param;
    Work_8010F8B0 *work = &actor->work;
    Pos_8010F8B0 probe;
    u8 stopped = 0;
    s32 hit;
    s32 reply;
    s16 heightZ;
    s16 heightX;
    s16 height;

    actor->anim = 1;
    if (work->soundTimer == 0) {
        ((s32 (*)(s32, void *))Sound_call2)(0xEA, &actor->pos);
        work->soundTimer = 9;
    } else {
        work->soundTimer--;
    }
    if (work->time != 0) {
        work->time--;
        actor->angle = (actor->angle + work->turn * 4) & 0xFFF;
        if (actor->kind == 0) {
            actor->speedX = 0x100;
        } else {
            actor->speedX = 0x200;
        }
        Obj_move_by_heading((void *)actor, actor->speedX, 0, 0);
        hit = Obj_map_hit_check(actor);
        if (hit != 0) {
            reply = Map_hit_life_get(hit);
            if (reply > 0) {
                work->flags |= 0x200;
                stopped = 1;
                goto done;
            }
            if (reply == -1) {
                work->flags |= 0x1000;
                stopped = 1;
                goto done;
            }
        }
        if (actor->pos.x < -0x275F || actor->pos.x > 0x2B60) {
            work->flags |= 0x1000;
            stopped = 1;
            goto done;
        }
        if (actor->pos.x >= -0x1BFF && actor->pos.x < -0xBFF && actor->pos.z > 0xF60) {
            work->flags |= 0x1000;
            stopped = 1;
            goto done;
        }
        if (actor->pos.x >= -0x275F && actor->pos.x < -0x1BFF && actor->pos.z > 0x400 && actor->pos.z - actor->pos.x > 0x2B60) {
            work->flags |= 0x1000;
            stopped = 1;
            goto done;
        }
        if (work->flags & 0x80) {
            probe = actor->pos;
            if (actor->angle < 0x400 || actor->angle >= 0xC00) {
                probe.z -= 0x6C;
            } else {
                probe.z += 0x6C;
            }
            heightZ = Map_ground_height_box_get(&probe, 0, actor->speedY, actor->area);
            if ((heightZ - actor->lastPos.y < 0 ? actor->lastPos.y - heightZ : heightZ - actor->lastPos.y) > 0) {
                work->flags |= 0x1000;
                stopped = 1;
                goto done;
            }
            probe = actor->pos;
            if (actor->angle < 0x800) {
                probe.x -= 0x6C;
            } else {
                probe.x += 0x6C;
            }
            heightX = Map_ground_height_box_get(&probe, 0, actor->speedY, actor->area);
            if ((heightX - actor->lastPos.y < 0 ? actor->lastPos.y - heightX : heightX - actor->lastPos.y) > 0) {
                work->flags |= 0x1000;
                stopped = 1;
                goto done;
            }
            if (!stopped) {
                height = heightZ;
                if (height > heightX) {
                    height = heightX;
                }
                actor->pos.y = height;
                actor->fixed.y = height << 16;
            }
        }
    } else {
        actor->speedX = 0;
        work->flags |= 1;
    }
done:
    if (stopped) {
        work->soundTimer = 0;
        actor->pos = actor->lastPos;
        actor->fixed = actor->lastFixed;
        actor->speedX = 0;
        actor->anim = 0;
        work->flags = (work->flags & ~0x40) | 1;
    }
}

/* Turns by the turn side (16 a frame) with speed 0 for the time set, then sets flags 0x41. */
void Actor20_act_turn(u8 *actor) {
    s16 timer;
    s32 turn;

    actor[0xAC] = 0;
    timer = *(s16 *)(actor + 0x330);
    if (timer != 0) {
        turn = *(s8 *)(actor + 0x365);
        *(s16 *)(actor + 0x330) = timer - 1;
        *(s16 *)(actor + 0x44) = 0;
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + turn * 16) & 0xFFF;
    } else {
        *(u16 *)(actor + 0x32C) |= 0x41;
    }
}

extern u8 Scene_work[];
M2C_UNK Sound_call2(M2C_UNK, void *);
s32 Map_hit_life_get(s32);
s32 Obj_map_hit_check();
void Map_break_hit(s32, s32);

typedef struct {
    u8 pad0[4];
    u16 flags;
    u8 pad6[2];
    s16 timer, shots;
} RushWork_8010FD0C;

/* Repeated blows: on each strike frame it steps forward, damages the map block it meets, and steps
 * back. It stops after 0x8D frames or when there is no block left worth hitting; nine blows on a
 * block with much life set flag 0x400. Then a closing animation plays and flags 0x801 end it. */
void Actor20_act_attack(UpdateActor *actor) {
    RushWork_8010FD0C *work = (RushWork_8010FD0C *)((u8 *)actor + 0x328);
    u8 done = 0;
    s32 target;
    s32 life;

    if (((u8 *)actor)[0xB] == 0) {
        ((u8 *)actor)[0xB] = 1;
        switch (((u8 *)actor)[0xA]) {
        case 0:
            actor->action = 4;
            work->timer = 0x8D;
            work->shots = 0;
            break;
        case 1:
            if (work->shots & 1) {
                actor->action = 5;
            } else {
                actor->action = 6;
            }
            break;
        }
    } else {
        switch (((u8 *)actor)[0xA]) {
        case 0:
            if (--work->timer != 0) {
                if (*(s8 *)&actor->seq2 == 1) {
                    work->shots++;
                    if (((u8 *)actor)[3] == 0) {
                        actor->forward = 0x100;
                    } else {
                        actor->forward = 0x200;
                    }
                    Obj_move_by_heading(actor, actor->forward, 0, 0);
                    target = Obj_map_hit_check(actor);
                    if (target != 0) {
                        life = Map_hit_life_get(target);
                        if (Scene_work[0] == 0) {
                            Map_break_hit(target, 5);
                            if (life != 0) {
                                Actor20_blast_spawn((u16 *)((work->shots & 1) ? (u8 *)actor + 0x190 : (u8 *)actor + 0x1A0));
                                if (life >= 6) {
                                    if (work->shots == 9) {
                                        work->flags |= 0x400;
                                    }
                                } else {
                                    done = 1;
                                }
                                Sound_call2(0xEC, &actor->pos);
                            } else {
                                done = 1;
                            }
                        }
                    } else {
                        done = 1;
                    }
                    actor->pos = actor->prevPos;
                    actor->fixed = actor->prevFixed;
                    actor->forward = 0;
                }
            } else {
                done = 1;
            }
            if (done) {
                ((u8 *)actor)[0xA]++;
                ((u8 *)actor)[0xB] = 0;
            }
            break;
        case 1:
            if (actor->seqCode == -1) {
                *(s16 *)((u8 *)actor + 0xA) = 0;
                work->shots = 0;
                work->timer = 0;
                work->flags |= 0x801;
            }
            break;
        }
    }
}

RODATA_FILE(02);
typedef struct {
    s16 x, y, z, pad;
} Vec_8010FF90;

typedef struct {
    s32 x, y, z, pad;
} LongVec_8010FF90;

typedef struct {
    u8 pad0[4];
    u16 flags;
    u8 pad6[2];
    s16 timer;
} Work_8010FF90;

typedef struct {
    u8 pad0[0xA];
    u8 stage, step;
    u8 padC[8];
    Vec_8010FF90 pos;
    LongVec_8010FF90 fixed;
    Vec_8010FF90 oldPos;
    LongVec_8010FF90 oldFixed;
    s16 speed;
    u8 pad46[0x56 - 0x46];
    s16 angle;
    u8 pad58[0xAC - 0x58];
    u8 action;
    u8 padAD[0x180 - 0xAD];
    Vec_8010FF90 head;
    u8 pad188[0x328 - 0x188];
    Work_8010FF90 work;
} Actor_8010FF90;

/* Charge: backs away (stage 0, byte 0xA), waits (1), runs forward (2) and, on a map hit, damages the
 * block, shakes the camera and slides back (3), then rests (4) and sets flags 0x801. A run that hits
 * nothing goes straight to the rest. The first frame of a stage sets its animation and time. */
void Actor20_act_charge(void *param) {
    Actor_8010FF90 *actor = param;
    Work_8010FF90 *work = &actor->work;
    s32 target;
    s32 life;
    Vec_8010FF90 spot;

    if (actor->step == 0) {
        actor->step = 1;
        switch (actor->stage) {
        case 0:
            actor->action = 7;
            work->timer = 0x44;
            break;
        case 1:
            actor->action = 8;
            work->timer = 0xE;
            Sound_call2(0xED, &actor->pos);
            break;
        case 3:
            actor->action = 9;
            work->timer = 0x1E;
            break;
        case 4:
            actor->action = 0xA;
            work->timer = 0x14;
            break;
        }
    } else {
        work->timer--;
        switch (actor->stage) {
        case 0:
            if (work->timer == 0) {
                actor->speed = 0;
                actor->step = 0;
                actor->stage++;
            } else {
                actor->speed = -0x90;
                Obj_move_by_heading((UpdateActor *)actor, actor->speed, 0, 0);
                if (Obj_map_hit_check(actor) != 0) {
                    actor->pos = actor->oldPos;
                    actor->fixed = actor->oldFixed;
                }
            }
            break;
        case 1:
            if (work->timer == 0) {
                actor->stage++;
                work->timer = 0xF;
            }
            break;
        case 2:
            if (work->timer == 0) {
                actor->step = 0;
                actor->speed = 0;
                actor->stage += 2;
            } else {
                actor->speed = 0x400;
                Obj_move_by_heading((UpdateActor *)actor, actor->speed, 0, 0);
                target = Obj_map_hit_check(actor);
                if (target != 0) {
                    life = Map_hit_life_get(target);
                    if (Scene_work[0] == 0) {
                        Map_break_hit(target, 0xF);
                        if (life != 0) {
                            spot = actor->head;
                            spot.x -= rsin(actor->angle) >> 5;
                            spot.z -= rcos(actor->angle) >> 5;
                            Actor20_blast_spawn((u16 *)&spot);
                        }
                    }
                    actor->pos = actor->oldPos;
                    actor->fixed = actor->oldFixed;
                    actor->speed = -0x80;
                    actor->step = 0;
                    actor->stage++;
                    Swing_Camera2(0x10, 0x400, 0x2000, &actor->pos);
                    Sound_call2(0xEE, &actor->pos);
                }
            }
            break;
        case 3:
            if (work->timer == 0) {
                actor->step = 0;
                actor->stage++;
            }
            if (actor->speed < 0) {
                actor->speed += 0x10;
            } else {
                actor->pos = actor->oldPos;
                actor->fixed = actor->oldFixed;
                actor->speed = 0;
            }
            Obj_move_by_heading((UpdateActor *)actor, actor->speed, 0, 0);
            break;
        case 4:
            if (work->timer == 0) {
                *(s16 *)&actor->stage = 0;
                work->flags |= 0x801;
            }
            break;
        }
    }
}

/* Turns by the turn side (16 a frame) for the time set, then sets flags 0x801. Picked after a walk
 * ran into a wall or a height change. */
void Actor20_act_turn_away(u8 *actor) {
    u8 *work = actor + 0x328;
    s16 timer;
    u8 done = 0;

    actor[0xAC] = 0;
    timer = *(s16 *)(actor + 0x330);
    if (timer != 0) {
        *(s16 *)(actor + 0x330) = timer - 1;
        *(u16 *)(actor + 0x56) += *(s8 *)(actor + 0x365) * 16;
    } else {
        done = 1;
    }
    if (done) {
        *(u16 *)(work + 4) |= 0x801;
    }
}

/* Turns toward a fixed point (0x200, -0x301, 0x1400) by 0x10 a frame and sets flag 1 once it faces
 * it. */
void Actor20_act_face_point(void *actor) {
    s16 turn;

    if (M2C_FIELD(actor, u8 *, 0xA) == 0) {
        M2C_FIELD(actor, u8 *, 0xA) = 1U;
        M2C_FIELD(actor, s8 *, 0xAC) = 1;
        M2C_FIELD(actor, s16 *, 0x366) = 0x200;
        M2C_FIELD(actor, s16 *, 0x368) = -0x301;
        M2C_FIELD(actor, s16 *, 0x36A) = 0x1400;
        return;
    }
    turn = Vec_turn_step(actor + 0x14, actor + 0x366, M2C_FIELD(actor, s16 *, 0x56), 0x10);
    M2C_FIELD(actor, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(actor, s16 *, 0x56) + turn) & 0xFFF);
    if ((turn << 0x10) == 0) {
        M2C_FIELD(actor, u16 *, 0x32C) = (u16) (M2C_FIELD(actor, u16 *, 0x32C) | 1);
    }
}

/* Copies the position, heading and speed of the object whose address is at 0x328, holds animation 0
 * and turns the hit sphere off. */
void Actor20_carrier_follow(u8 *work) {
    u8 *carrier = *(u8 **)(work + 0x328);

    *(u16 *)(work + 0x14) = *(u16 *)(carrier + 0x14);
    *(u16 *)(work + 0x16) = *(u16 *)(carrier + 0x16);
    *(u16 *)(work + 0x18) = *(u16 *)(carrier + 0x18);
    *(s32 *)(work + 0x1C) = *(s32 *)(carrier + 0x1C);
    *(s32 *)(work + 0x20) = *(s32 *)(carrier + 0x20);
    *(s32 *)(work + 0x24) = *(s32 *)(carrier + 0x24);
    *(u16 *)(work + 0x56) = *(u16 *)(carrier + 0x56);
    *(u16 *)(work + 0x44) = *(u16 *)(carrier + 0x44);
    *(u16 *)(work + 0x46) = 0;
    work[0xAC] = 0;
    *(u16 *)(work + 0x32C) &= 0xFFF7;
}

M2C_UNK Sound_call2(M2C_UNK, void *);
void Swing_Camera2(s32, s32, s32, void *);

/* Drops off: after 5 frames it falls while moving forward; on reaching the floor it shakes the
 * camera, plays animation 3 and, when that ends, goes to mode 3 (script bit 0x10) or mode 1. */
void Actor20_carried_drop(u8 *actor) {
    switch (actor[0xB]) {
    case 0:
        actor[0xAC] = 2;
        *(s16 *)(actor + 0x330) = 5;
        *(s16 *)(actor + 0x46) = 0;
        *(u16 *)(actor + 0x32C) |= 8;
        actor[0xB]++;
        break;
    case 1:
        actor[0xAC] = 2;
        if (*(s16 *)(actor + 0x330) != 0) {
            *(s16 *)(actor + 0x330) -= 1;
        } else {
            *(u16 *)(actor + 0x46) += 0x30;
        }
        Obj_move_by_heading((UpdateActor *)actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), 0);
        {
            s16 ground = Obj_ground_height_get(actor);

            if (ground < *(s16 *)(actor + 0x16)) {
                *(s32 *)(actor + 0x20) = ground << 16;
                *(s16 *)(actor + 0x16) = ground;
                actor[0xAC] = 3;
                *(s16 *)(actor + 0x46) = 0;
                *(s16 *)(actor + 0x44) = 0;
                actor[0xB]++;
                Swing_Camera2(0x10, 0x400, 0x2000, actor + 0x14);
                Sound_call2(0xEF, actor + 0x14);
            }
        }
        break;
    case 2:
        actor[0xAC] = 3;
        if (*(s8 *)(actor + 0xA7) == -1) {
            if (actor[0xC] & 0x10) {
                actor[8] = 3;
                actor[9] = 0;
            } else {
                actor[8] = 1;
                actor[9] = 0;
                *(s16 *)(actor + 0x330) = 0xF;
            }
            *(u16 *)(actor + 0xA) = 0;
        }
        break;
    }
}

/* Falls with animation 0xC; on reaching the floor it stops, shakes the camera and goes to mode 2,
 * the death. */
void Actor20_carried_fall(UpdateActor *actor) {
    ((u8 *)actor)[0xAC] = 0xC;
    actor->rise += 0x30;
    Obj_move_by_heading(actor, actor->forward, actor->rise, 0);
    if (Obj_ground_height_get((u8 *)actor) < actor->pos.y) {
        actor->rise = 0;
        actor->forward = 0;
        actor->routine = 2;
        actor->step = 0;
        *(s16 *)((u8 *)actor + 0xA) = 0;
        Swing_Camera2(0x10, 0x400, 0x2000, &actor->pos);
    }
}

u8 *Effect_alloc();

/* Spawns a blast (effect 0x80, variant 0x42) at the given position. */
void Actor20_blast_spawn(u16 *pos) {
    u8 *effect = Effect_alloc();

    if (effect != 0) {
        effect[0] = 5;
        effect[2] = 0x80;
        effect[3] = 0x42;
        *(u16 *)(effect + 0x38) = pos[0];
        *(u16 *)(effect + 0x3A) = pos[1];
        *(u16 *)(effect + 0x3C) = pos[2];
    }
}

/* Picks the next action from the flags at 0x32C and the random number: attack after a walk hit a
 * block, charge after enough blows, turn away after a wall, else walk or turn with a random time and
 * turn side. A variant that is not 0 instead faces a fixed point and then walks straight. */
void Actor20_act_pick(UpdateActor *update) {
    u8 *actor = (u8 *)update;
    u8 *work = actor + 0x328;

    *(s16 *)(work + 8) = 0;
    switch (actor[9]) {
    case 3:
        if (*(u16 *)(work + 4) & 0x400) {
            *(u16 *)(work + 4) &= 0xFBFF;
            actor[9] = 4;
            *(s16 *)(actor + 0xA) = 0;
            break;
        }
    case 0:
    case 1:
    case 4:
    case 5:
    case 6:
        if (*(u16 *)(work + 4) & 0x200) {
            *(u16 *)(work + 4) &= 0xFDFF;
            actor[9] = 3;
            *(s16 *)(actor + 0xA) = 0;
        } else if (*(u16 *)(work + 4) & 0x1000) {
            *(u16 *)(work + 4) &= 0xEFFF;
            *(u16 *)(work + 4) |= 0x100;
            *(s8 *)(work + 0x3D) = -1;
            actor[9] = 5;
            actor[3] = 0;
            *(s16 *)(work + 8) = *(u16 *)(work + 6) % 112 + 0x10;
        } else if (actor[3] == 0) {
            if (*(u16 *)(work + 4) & 0x800) {
                *(u16 *)(work + 4) &= 0xF6FF;
                actor[9] = 1;
                *(s16 *)(work + 8) = 0x78;
                work[0x3D] = 0;
            } else {
                actor[0xA] = work[6] & 7;
                if (actor[0xA] < 6 && (*(u16 *)(work + 4) & 0x40)) {
                    *(u16 *)(work + 4) &= 0xFEFF;
                    actor[9] = 1;
                    *(s16 *)(work + 8) = 0x78;
                    if (actor[0xA] & 2) {
                        work[0x3D] = 1;
                    } else if (actor[0xA] & 4) {
                        *(s8 *)(work + 0x3D) = -1;
                    } else {
                        work[0x3D] = 0;
                    }
                } else {
                    *(u16 *)(work + 4) |= 0x100;
                    actor[9] = 2;
                    *(s16 *)(work + 8) = *(u16 *)(work + 6) % 63 + 0x10;
                    if (actor[0xA] & 1) {
                        work[0x3D] = 1;
                    } else {
                        *(s8 *)(work + 0x3D) = -1;
                    }
                }
            }
        } else if (actor[9] == 0) {
            actor[9] = 6;
            *(s16 *)(actor + 0xA) = 0;
            work[0x3D] = 1;
            *(u16 *)(work + 4) |= 0x100;
        } else {
            actor[9] = 1;
            *(s16 *)(actor + 0xA) = 0;
            *(s16 *)(work + 8) = 0x4000;
            work[0x3D] = 0;
            *(u16 *)(work + 4) &= 0xFEFF;
        }
        break;
    case 2:
        actor[0xA] = work[6] % 6;
        *(u16 *)(work + 4) &= 0xFEFF;
        actor[9] = 1;
        *(s16 *)(work + 8) = 0x78;
        if (actor[0xA] & 2) {
            work[0x3D] = 1;
        } else if (actor[0xA] & 4) {
            *(s8 *)(work + 0x3D) = -1;
        } else {
            work[0x3D] = 0;
        }
        break;
    }
}

#include "stage_vec_110a54.h"
M2C_UNK Hit_sphere_add(void *, M2C_UNK, M2C_UNK, M2C_UNK, s32, s32, s32, s32, s32);

/* Adds a hit sphere of radius 0x80 at joint 0 with the attack from byte 0xA of the parameter row. */
s32 Actor20_hit_add(u8 *actor) {
    *(u16 *)(actor + 0x334) = Actor_param_tbl[actor[2]][0xA];
    *(Vec110A54 *)(actor + 0x338) = *(Vec110A54 *)(actor + 0x180);
    Hit_sphere_add(actor + 0x338, 0x80, 0, 0x8000, actor[1], (s32)(actor + 0x340),
                  *(u16 *)(actor + 0x334) | 0x4880000, 0x800000, 0);
    return 1;
}

M2C_UNK Sound_call2(M2C_UNK, void *);

/* Takes the damage in the hit word from life when a bit of 0x18000000 is set, with a colour flash
 * and a sound. With no life left it goes to mode 2 with byte 9 at 1. Always returns 1. */
s32 Actor20_damage_take(void *actor) {
    s32 hit;
    s32 damage;
    void *work;

    work = actor + 0x328;
    hit = M2C_FIELD(actor, s32 *, 0x340);
    damage = hit & 0xFFFFFF;
    M2C_FIELD(actor, u16 *, 0xB2) = (u16) M2C_FIELD(actor, u16 *, 0x6E);
    if ((damage != 0) && (hit & 0x18000000)) {
        M2C_FIELD(actor, s16 *, 0x15E) = 0x7FFF;
        M2C_FIELD(actor, u16 *, 0x6E) = (u16) (M2C_FIELD(actor, u16 *, 0x6E) - damage);
        Sound_call2(0xA0, actor + 0x14);
    }
    if ((s16) M2C_FIELD(actor, u16 *, 0x6E) <= 0) {
        M2C_FIELD(work, u16 *, 4) = (u16) ((M2C_FIELD(work, u16 *, 4) & 0xFFFD) | 4);
        M2C_FIELD(actor, s8 *, 8) = 2;
        M2C_FIELD(actor, s8 *, 9) = 1;
        M2C_FIELD(actor, s16 *, 0xA) = 0;
    }
    return 1;
}

#include "stage_w5_copy_80110ba4.h"
extern void (*Actor23_mode_tbl[])(u8 *);
s32 SquareRoot0(s32);
s32 Actor23_hit_add(u8 *actor);

/* Entry, once a frame: keeps the last position and angles, draws a new random number, takes the
   square root of the squared distance to the player, runs the mode (byte 8), sets or steps the
   animation, adds the body's hit sphere while work flag 8 is set, and queues the shadow. */
void Actor23_main(u8 *actor) {
    u8 *work;

    actor[0xAD] = actor[0xAC];
    *(Pair_80110BA4 *)(actor + 0x2C) = *(Pair_80110BA4 *)(actor + 0x14);
    *(Rect_80110BA4 *)(actor + 0x34) = *(Rect_80110BA4 *)(actor + 0x1C);
    *(Pair_80110BA4 *)(actor + 0x5C) = *(Pair_80110BA4 *)(actor + 0x54);
    *(u16 *)(actor + 0x15E) = 0x4210;
    *(u16 *)(actor + 0x32E) = rand();
    *(s32 *)(actor + 0x360) = SquareRoot0(*(s32 *)(actor + 0x80));
    Actor23_mode_tbl[actor[8]](actor);
    work = actor + 0x328;
    if (actor[0xAD] != actor[0xAC]) {
        Obj_anim_set(actor, actor[0xAC], 0);
    } else if (*(u16 *)(actor + 0x32C) & 0x10) {
        Obj_anim_step((UpdateActor *)actor);
    } else {
        Obj_anim_set(actor, actor[0xAD], actor[0xA4]);
    }
    if (*(u16 *)(work + 4) & 8) {
        Actor23_hit_add(actor);
    }
    Shadow_queue_pos(actor + 0x14, 0x100, 0x200, 0);
}

#include "stage_w6_model.h"
extern u8 D_8012526C[];
extern W6Path110CFC Actor23_path_tbl[];
void Obj_model_set(s32, s32);

/* Mode 0: life comes from Actor_param_tbl, the flight path from the variant; which end
   of the path it starts from is random. Goes to mode 1, or to mode 3 if bit 0x10 of byte 0xC is set. */
void Actor23_init(u8 *actor) {
    s32 health;

    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x64) = 0;
    actor[0] |= 2;
    Obj_model_set((s32)actor, (s32)(actor + 3));
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x32C) = 0x5E;
    *(s32 *)(actor + 0x330) = 0;
    *(s32 *)(actor + 0x334) = 0;
    *(s32 *)(actor + 0x340) = 0;
    *(s32 *)(actor + 0x344) = 0;
    *(s32 *)(actor + 0x354) = 0;
    actor[0x36C] = 0;
    actor[0x36B] = 0;
    *(W6Path110CFC **)(actor + 0x364) = &Actor23_path_tbl[actor[3]];
    actor[0x36A] = actor[0x32E] & 1;
    health = Actor_param_tbl[actor[2]][8] << 4;
    *(u8 **)(actor + 0x78) = D_8012526C;
    *(s16 *)(actor + 0x6E) = health;
    *(s16 *)(actor + 0xB0) = health;
    *(s16 *)(actor + 0xB2) = health;
    if (actor[0xC] & 0x10) {
        actor[8] = 3;
    } else {
        actor[8] = 1;
    }
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
    Obj_anim_set(actor, 4, 0);
    *(s16 *)(actor + 0x15E) = 0x4210;
}

M2C_UNK Actor23_descend_move(void *);
M2C_UNK Actor23_height_move(void *);
void Actor23_act_pick(u8 *actor);
M2C_UNK Actor23_damage_take();
extern s32 (*Actor23_act_tbl[])();

/* Mode 1: takes damage (work flag 2), runs the action, then corrects the height (work flag 0x200
   turns this off; not in action 3): down along the floor when told to attack and near the player,
   else back into the flying band. Work flag 1 makes it pick a new action. Clears the hit word. */
void Actor23_play(void *actor) {
    u16 flags;
    void *work;

    work = actor + 0x328;
    if (M2C_FIELD(actor, u16 *, 0x32C) & 2) {
        Actor23_damage_take();
    }
    Actor23_act_tbl[M2C_FIELD(actor, u8 *, 9)](actor);
    flags = M2C_FIELD(actor, u16 *, 0x32C);
    if (!(flags & 0x200) && (M2C_FIELD(actor, u8 *, 9) != 3)) {
        if ((flags & 0x80) && ((u32) M2C_FIELD(actor, u32 *, 0x360) < 0x800U)) {
            Actor23_descend_move(actor);
        } else {
            Actor23_height_move(actor);
        }
    }
    if (M2C_FIELD(work, u16 *, 4) & 1) {
        Actor23_act_pick(actor);
        M2C_FIELD(actor, s8 *, 0xB) = 0;
        M2C_FIELD(work, u16 *, 4) = (u16) (M2C_FIELD(work, u16 *, 4) & 0xFFFE);
    }
    M2C_FIELD(work, s32 *, 0x18) = 0;
}

void Actor23_blast_spawn(u16 *pos);
UpdateActor *Actor_alloc();

/* Mode 2, death: blasts at joint 0 and then at joints 1 to 6 in pairs; then an actor of kind 0
   (routine 1, variant 1) is made at joint 0, the pickups are thrown out and 1 (remove me) is set in
   byte 0xC. Step 2 does not move on: the group that owns this actor takes it out before it runs again. */
void Actor23_die(u8 *actor)
{
    UpdateActor *left;
    s16 drop_at[4];

    switch (actor[9]) {
    case 0:
        *(s16 *)(actor + 0x330) = 3;
        Actor23_blast_spawn((u16 *)(actor + 0x180));
        actor[9]++;
        break;
    case 1:
        *(s16 *)(actor + 0x330) -= 1;
        Actor23_blast_spawn((u16 *)(actor + 0x180 + (3 - *(s16 *)(actor + 0x330)) * 8));
        Actor23_blast_spawn((u16 *)(actor + 0x180 + (6 - *(s16 *)(actor + 0x330)) * 8));
        if (*(s16 *)(actor + 0x330) == 0) {
            actor[9]++;
        }
        break;
    case 2:
        left = Actor_alloc();
        if (left != 0) {
            left->flags = 1;
            left->kind = 0;
            left->pad3[0] = 1;
            left->pad3[1] = 1;
            *(s32 *)((u8 *)left + 8) = 0;
            *(s32 *)((u8 *)left + 0xC) = 0;
            left->pos.x = *(u16 *)(actor + 0x180);
            left->pos.y = *(u16 *)(actor + 0x182) - 0xC0;
            left->pos.z = *(u16 *)(actor + 0x184);
            left->fixed.x = *(s16 *)(actor + 0x180) << 16;
            left->fixed.y = *(s16 *)(actor + 0x182) << 16;
            left->fixed.z = *(s16 *)(actor + 0x184) << 16;
            left->rot = ((UpdateActor *)actor)->rot;
        }
        drop_at[0] = *(u16 *)(actor + 0x180);
        drop_at[1] = *(u16 *)(actor + 0x182) - 0x80;
        drop_at[2] = *(u16 *)(actor + 0x184);
        Obj_drops_spawn(actor, drop_at);
        actor[0xC] |= 1;
        break;
    }
}

/* Mode 3, the actor's part in a scene, entered when bit 0x10 of byte 0xC is set at init: one of three
   flights picked by the signed byte at 0xD, forward at a fixed speed (the first one turns a little every
   frame), hidden or shown at fixed frame counts by bit 2 of byte 0. Nothing here ends the mode. */
void Actor23_scripted(u8 *actor) {
    u8 *work = actor + 0x328;

    switch (*(s8 *)(actor + 0xD)) {
    case 0:
        if (actor[0xA] == 0) {
            actor[0xA]++;
            actor[0xAC] = 0xA;
        } else {
            *(s16 *)(actor + 0x44) = 0x100;
            Obj_move_by_heading((UpdateActor *)actor, 0x100, 0, 0);
            *(s16 *)(actor + 0x56) += 1;
        }
        if (*(s16 *)(work + 0xA) == 0x258) {
            actor[0] &= 0xFD;
        }
        break;
    case 1:
        actor[0xAC] = 0;
        *(s16 *)(actor + 0x44) = 0xC0;
        Obj_move_by_heading((UpdateActor *)actor, 0xC0, 0, 0);
        if (*(s16 *)(actor + 0x332) == 0 || *(s16 *)(actor + 0x332) == 0x578) {
            actor[0] &= 0xFD;
        }
        if (*(s16 *)(work + 0xA) == 0x3E8) {
            actor[0] |= 2;
        }
        break;
    case 2:
        actor[0xAC] = 0xA;
        *(s16 *)(actor + 0x44) = 0xC0;
        Obj_move_by_heading((UpdateActor *)actor, 0xC0, 0, 0);
        if (*(s16 *)(actor + 0x332) == 0x44C) {
            actor[0] &= 0xFD;
        }
        break;
    }
    *(s16 *)(work + 0xA) += 1;
}

/* Action 0: waits; raises work flag 1 every frame so that the next action is picked as soon as
   one has been ordered. */
void Actor23_act_wait(void *actor) {
    M2C_FIELD(actor, u16 *, 0x32C) = (u16) (M2C_FIELD(actor, u16 *, 0x32C) | 1);
}

#include "stage_chaser_80111264.h"
s32 Obj_aim_bearing_flags();
extern M2C_UNK Player_aim_point;
extern M2C_UNK Player_pos;
extern u8 Scene_work[];

/* Action 1, attack run: after a start-up animation it flies forward and keeps turning toward the player,
   and every 0x18 to 0x27 frames fires a shot if the player is near and no scene runs.
   Work flag 0x100 (ordered to patrol) ends the action. */
void Actor23_act_chase(u8 *actor) {
    Body_80111264 *work = (Body_80111264 *)(actor + 0x328);
    s16 aim[8];
    Vec_80111264 view;
    s32 view_flags;

    switch (actor[0xB]) {
    case 0:
        if (actor[0xAC] != 5) {
            actor[0xAC] = 5;
            Sound_call2(0xE9, actor + 0x14);
        } else if (*(s8 *)(actor + 0xA7) == -1) {
            actor[0xAC] = 0xA;
            actor[0xB] = 1;
        }
        break;
    case 1:
        *(Vec_80111264 *)(actor + 0xC4) = *(Vec_80111264 *)(actor + 0x180);
        *(Vec_80111264 *)&Player_aim_point = *(Vec_80111264 *)&Player_pos;
        view.x = 2;
        view.y = 9;
        view.z = 4;
        view_flags = Obj_aim_bearing_flags(actor, &Player_work, &view, aim);
        if (view_flags & 1) {
            *(u16 *)(actor + 0x56) = (u16)(*(u16 *)(actor + 0x56) - 0x10) - ((s8)actor[0xD] << 2);
        } else if (!(view_flags & 2)) {
            *(u16 *)(actor + 0x56) = (u16)(*(u16 *)(actor + 0x56) + 0x10) + ((s8)actor[0xD] << 2);
        }
        *(s16 *)(actor + 0x44) = 0x200;
        *(u16 *)(actor + 0x56) &= 0xFFF;
        Obj_move_by_heading((UpdateActor *)actor, 0x200, 0, 0);
        if (work->count != 0) {
            work->count--;
        } else {
            work->count = (work->random & 0xF) + 0x18;
            if (work->distance < 0x400 && actor[0xA] == 0 && Scene_work[0] == 0) {
                Actor23_shot_spawn(actor);
            }
        }
        if (work->flags & 0x100) {
            work->flags |= 1;
        }
        break;
    }
}

RODATA_FILE(03);
typedef struct {
    s16 x, y, z, pad;
} Vec_8011146C;

typedef struct {
    Vec_8011146C ends[2];
    Vec_8011146C stops[8];
} Path_8011146C;

typedef struct {
    s32 alarm;
    u16 flags;
    u16 random;
    u8 pad8[0x3C - 8];
    Path_8011146C *path;
    u8 pad40[2];
    u8 side, stop, lastStop;
} Work_8011146C;

typedef struct {
    u8 pad0[0xB];
    u8 step, xC;
    u8 padD[7];
    Vec_8011146C pos;
    u8 pad1C[0x44 - 0x1C];
    s16 speed, rise;
    u8 pad48[0x56 - 0x48];
    s16 angle;
    u8 pad58[0xA7 - 0x58];
    s8 poseEnd;
    u8 padA8[4];
    u8 action;
    u8 padAD[0x328 - 0xAD];
    Work_8011146C work;
} Actor_8011146C;

/* Action 2: flies from one end of its path to the other. While it holds a partner actor it stops at
   one of eight points and, between animations, puts the request 8 in byte 0xC (let the partner go).
   At the far end it comes down; with no partner it sets request 2 (ask for a new one). It
   then turns, climbs and starts the way back. The field named alarm is the partner pointer. */
void Actor23_act_patrol(void *arg) {
    Actor_8011146C *actor = arg;
    Work_8011146C *work = &actor->work;
    Vec_8011146C from;
    Vec_8011146C to;
    Vec_8011146C stop;

    actor->speed = 0;
    actor->rise = 0;
    if (work->side == 0) {
        from = work->path->ends[0];
        to = work->path->ends[1];
    } else {
        from = work->path->ends[1];
        to = work->path->ends[0];
    }
    switch (actor->step) {
    case 0:
        actor->angle = Vec_heading(&actor->pos, &to);
        actor->speed = 0x180;
        if (work->alarm == 0) {
            if (actor->action != 3 && actor->action != 4) {
                actor->action = 0xC;
            }
            actor->step = 6;
            work->stop = work->random & 7;
        } else {
            actor->action = 0;
            actor->step = 1;
            work->stop = work->side == 0 ? 7 : 0;
            work->flags |= 0x200;
        }
        work->flags |= 0x400;
        Sound_call2(0xE6, &actor->pos);
        break;
    case 1:
        actor->speed = 0x180;
        if (work->alarm == 0) {
            actor->action = 1;
            actor->step = 5;
        } else {
            stop = work->path->stops[work->stop];
            if (work->side == 0) {
                if (actor->pos.x >= stop.x) {
                    actor->pos.x = to.x;
                    actor->speed = 0;
                    actor->action = 1;
                    actor->step++;
                }
            } else {
                if (actor->pos.x <= stop.x) {
                    actor->pos.x = to.x;
                    actor->speed = 0;
                    actor->action = 1;
                    actor->step++;
                }
            }
        }
        break;
    case 2:
        actor->action = 1;
        if (actor->poseEnd == -1) {
            actor->xC = 8;
            actor->action = 2;
            actor->step++;
            Sound_call2(0xE5, &actor->pos);
        }
        break;
    case 3:
        work->flags &= 0xFBFF;
        actor->action = 2;
        if (actor->poseEnd == -1) {
            work->stop = work->random & 7;
            if (work->stop == work->lastStop) {
                work->stop = 7 - work->stop;
            }
            work->lastStop = work->stop;
            actor->action = 3;
            actor->step++;
        }
        break;
    case 4:
        actor->action = 3;
        if (actor->poseEnd == -1) {
            work->flags = (work->flags & 0xFDFF) | 1;
            actor->step += 2;
        }
        break;
    case 5:
        actor->action = 1;
        if (actor->poseEnd == -1) {
            actor->action = 2;
            actor->step = 3;
            Sound_call2(0xE5, &actor->pos);
        }
        break;
    case 6:
        work->flags |= 0x400;
        actor->speed = 0x300;
        if (work->side == 0) {
            if (actor->pos.x >= to.x) {
                actor->pos.x = to.x;
                actor->speed = 0;
                actor->step++;
            }
        } else {
            if (actor->pos.x <= to.x) {
                actor->pos.x = to.x;
                actor->speed = 0;
                actor->step++;
            }
        }
        break;
    case 7:
        work->flags |= 0x200;
        actor->rise = 0x100;
        if (actor->pos.y >= to.y) {
            actor->pos.y = to.y;
            work->side ^= 1;
            if (work->alarm == 0) {
                actor->action = 0;
                actor->xC |= 2;
                Sound_call2(0xE7, &actor->pos);
            }
            actor->step++;
        }
        break;
    case 8:
        actor->angle = Vec_heading(&actor->pos, &to);
        actor->step++;
        break;
    case 9:
        actor->rise = -0x100;
        if (actor->pos.y <= -0x640) {
            actor->pos.y = -0x640;
            actor->step = 1;
        }
        break;
    }
    Obj_move_by_heading((UpdateActor *)actor, actor->speed, actor->rise, 0);
}

/* Action 3, shot down: a blast, then it falls; once it is 0x140 below the floor height it goes to
   mode 2 and the camera swings. */
void Actor23_act_fall(u8 *actor) {
    u8 *blast;

    if (actor[0xB] == 0) {
        actor[0xB] = 1;
        actor[0xAC] = 9;
        blast = Effect_alloc();
        if (blast != 0) {
            blast[0] = 5;
            blast[2] = 0x80;
            blast[3] = 0x42;
            *(u16 *)(blast + 0x38) = *(u16 *)(actor + 0x180);
            *(u16 *)(blast + 0x3A) = *(u16 *)(actor + 0x182);
            *(u16 *)(blast + 0x3C) = *(u16 *)(actor + 0x184);
        }
    } else {
        *(s16 *)(actor + 0x46) += 0x18;
        Obj_move_by_heading((UpdateActor *)actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), 0);
        if (Obj_ground_height_get(actor) < *(s16 *)(actor + 0x16) - 0x140) {
            *(s16 *)(actor + 0x46) = 0;
            *(s16 *)(actor + 0x44) = 0;
            actor[8] = 2;
            actor[9] = 0;
            *(s16 *)(actor + 0xA) = 0;
            Swing_Camera2(0x10, 0x400, 0x2000, actor + 0x14);
        }
    }
}

#include "stage_w11_vec111.h"
extern s16 Player_pos_y;

/* Height while attacking close to the player: pushed back up if it is more than 0x10 under the
   floor, else lowered 0x10 a frame while the floor is further down and it is above the player. */
M2C_UNK Actor23_descend_move(void *arg) {
    u8 *actor = arg;
    s32 floor;
    s16 y;

    floor = (s16)Obj_ground_height_get(actor);
    y = *(s16 *)(actor + 0x16);
    if (floor - y < -0x10) {
        *(Vec16_80111A30 *)(actor + 0x14) = *(Vec16_80111A30 *)(actor + 0x2C);
        *(Vec32_80111A30 *)(actor + 0x1C) = *(Vec32_80111A30 *)(actor + 0x34);
        *(s16 *)(actor + 0x44) = 0;
        *(s16 *)(actor + 0x16) = *(u16 *)(actor + 0x16) - 0x10;
    } else if (floor - y > 0x10 && y < Player_pos_y) {
        *(s16 *)(actor + 0x16) = y + 0x10;
    }
    *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
}

#include "stage_pose_111afc.h"

/* Height otherwise: eases back into the band -0x650 to -0x630 by 0x10 a frame; if it is below the
   floor height it goes back to last frame's position and moves up. */
M2C_UNK Actor23_height_move(void *arg) {
    u8 *actor = arg;
    s16 floor;
    s16 y;
    s32 climb;

    floor = Obj_ground_height_get(actor);
    climb = 0;
    y = *(s16 *)(actor + 0x16);
    if (y >= -0x62F) {
        climb = -0x10;
    } else if (y < -0x650) {
        climb = 0x10;
    }
    if (floor < y) {
        *(ShortPos111AFC *)(actor + 0x14) = *(ShortPos111AFC *)(actor + 0x2C);
        *(LongPos111AFC *)(actor + 0x1C) = *(LongPos111AFC *)(actor + 0x34);
        *(s16 *)(actor + 0x44) = 0;
        *(s16 *)(actor + 0x16) -= 0x10;
    } else {
        *(s16 *)(actor + 0x16) += climb;
    }
    *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
}

/* Spawns a blast (effect 0x80, variant 0x42) at the given position. */
void Actor23_blast_spawn(u16 *pos) {
    u8 *child = Effect_alloc();

    if (child != 0) {
        child[0] = 5;
        child[2] = 0x80;
        child[3] = 0x42;
        *(u16 *)(child + 0x38) = pos[0];
        *(u16 *)(child + 0x3A) = pos[1];
        *(u16 *)(child + 0x3C) = pos[2];
    }
}

/* Fires a shot (kind 6, variant 0x80) from joint 0, with its sound. */
void Actor23_shot_spawn(u8 *work) {
    typedef struct { s16 x, y, z, pad; } SVec80111C4C;
    u8 *shot = Shot_alloc();

    if (shot != NULL) {
        shot[0] = 1;
        shot[2] = 6;
        shot[3] = 0x80;
        *(s32 *)(shot + 8) = 0;
        *(s32 *)(shot + 0xC) = 0;
        *(SVec80111C4C *)(shot + 0x14) = *(SVec80111C4C *)(work + 0x180);
        *(s16 *)(shot + 0x64) = 0;
        *(s32 *)(shot + 0x9C) = 0;
        *(s32 *)(shot + 0xA0) = 0;
        *(s32 *)(shot + 0x1C) = *(s16 *)(shot + 0x14) << 16;
        *(s32 *)(shot + 0x20) = *(s16 *)(shot + 0x16) << 16;
        *(s32 *)(shot + 0x24) = *(s16 *)(shot + 0x18) << 16;
        Sound_call2(0xE8, work + 0x14);
    }
}

/* Picks the next action from the order given in the work flags: 0x80 starts the attack (action 1),
   0x100 the patrol (action 2). Only from actions 0 to 2. */
void Actor23_act_pick(u8 *actor) {
    switch (actor[9]) {
    case 0:
    case 1:
    case 2:
        if (*(u16 *)(actor + 0x32C) & 0x80) {
            *(u16 *)(actor + 0x32C) &= 0xFDFF;
            *(u16 *)(actor + 0x330) = 0;
            actor[9] = 1;
            *(u16 *)(actor + 0xA) = 0;
        } else if (*(u16 *)(actor + 0x32C) & 0x100) {
            *(u16 *)(actor + 0x330) = 0;
            actor[9] = 2;
            *(u16 *)(actor + 0xA) = 0;
        }
        break;
    }
}

/* Adds a hit sphere of radius 0x80 at joint 0 with the attack from byte 0xA of the parameter row. */
s32 Actor23_hit_add(u8 *actor) {
    *(u16 *)(actor + 0x334) = Actor_param_tbl[actor[2]][0xA];
    *(Vec110A54 *)(actor + 0x338) = *(Vec110A54 *)(actor + 0x180);
    Hit_sphere_add(actor + 0x338, 0x80, 0, 0x8000, actor[1], (s32)(actor + 0x340),
                  *(u16 *)(actor + 0x334) | 0x4880000, 0x800000, 0);
    return 1;
}

M2C_UNK Sound_call2(M2C_UNK, void *);

/* Takes damage: a hit with bits 0x18000000 lowers the life and flashes. At 0 life it stops taking
   hits, goes to action 3 and sets 4 (killed) in byte 0xC. Always returns 1. */
s32 Actor23_damage_take(void *actor) {
    s32 hit;
    s32 damage;
    void *work;

    work = actor + 0x328;
    hit = M2C_FIELD(actor, s32 *, 0x340);
    damage = hit & 0xFFFFFF;
    M2C_FIELD(actor, u16 *, 0xB2) = (u16) M2C_FIELD(actor, u16 *, 0x6E);
    if ((damage != 0) && (hit & 0x18000000)) {
        M2C_FIELD(actor, s16 *, 0x15E) = 0x7FFF;
        M2C_FIELD(actor, u16 *, 0x6E) = (u16) (M2C_FIELD(actor, u16 *, 0x6E) - damage);
        Sound_call2(0xA0, actor + 0x14);
    }
    if ((s16) M2C_FIELD(actor, u16 *, 0x6E) <= 0) {
        M2C_FIELD(work, u16 *, 4) = (u16) ((M2C_FIELD(work, u16 *, 4) & 0xFFFD) | 4);
        M2C_FIELD(actor, s8 *, 9) = 3;
        M2C_FIELD(actor, s16 *, 0xA) = 0;
        M2C_FIELD(actor, u8 *, 0xC) = (u8) (M2C_FIELD(actor, u8 *, 0xC) | 4);
    }
    return 1;
}

/* Entry: runs the mode routine. */
void Actor24_r3_main(u8 *obj) {
    Actor24_r3_mode_tbl[obj[0x8]](obj);
}

extern u8 D_80125384[];
extern u8 D_80125390[];
extern ActorFixed D_8012BA50;
/* Mode 0: works out the point 0x100 ahead of where it stands and keeps it at 0x354, starts in action 1
   if the variant is not 0, else action 0, goes to mode 1 and runs it once. */
void Actor24_r3_init(u8 *actor) {
    actor[0] |= 2;
    Obj_model_set((s32)actor, 0);
    *(s32 *)(actor + 0x158) = 0x021A021A;
    *(s32 *)(actor + 0x15C) = 0x21A;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s16 *)(actor + 0x348) = 2;
    *(s32 *)(actor + 0x34C) = 0;
    D_8012BA50 = *(ActorFixed *)(actor + 0x1C);
    *(ActorVector *)(actor + 0x354) = *(ActorVector *)(actor + 0x14);
    Vec_move_by_heading(actor + 0x354, &D_8012BA50, *(s16 *)(actor + 0x56), 0x100, 0, 0);
    *(s16 *)(actor + 0x6E) = 0x80;
    *(s16 *)(actor + 0xB0) = 0x80;
    *(s16 *)(actor + 0xB2) = 0x80;
    *(u8 **)(actor + 0x78) = D_80125384;
    *(s16 *)(actor + 0x352) = 0;
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x44) = 0;
    *(s32 *)(actor + 0x48) = 0;
    *(u8 **)(actor + 0x10) = D_80125390;
    if (actor[3] != 0) {
        actor[9] = 1;
    } else {
        actor[9] = 0;
    }
    actor[8] = 1;
    *(s16 *)(actor + 0xA) = 0;
    Obj_anim_set(actor, 0, 0);
    Actor24_r3_play(actor);
}

#include "stage_vec_11201c.h"
extern void (*Actor24_r3_act_tbl[])(u8 *);
void Obj_anim_set_pose(void *, s32, s32);
void Obj_anim_step_pose(void *);
void Obj_model_build_yaw(void *);
s32 Actor24_r3_examine_try();

/* Mode 1: keeps the last pose, answers an examine (work flag 2), runs the action, returns to
   action 0 on work flag 1, animates with an extra turn from 0x352 given to the model build, and
   queues it for the solid-object test and the shadow. */
void Actor24_r3_play(u8 *actor) {
    actor[0xAD] = actor[0xAC];
    *(SVec11201C *)(actor + 0x2C) = *(SVec11201C *)(actor + 0x14);
    *(Vec11201C *)(actor + 0x34) = *(Vec11201C *)(actor + 0x1C);
    *(SVec11201C *)(actor + 0x5C) = *(SVec11201C *)(actor + 0x54);
    *(u16 *)(actor + 0x15E) = 0x4210;
    *(u16 *)(actor + 0x34A) = rand();
    if (*(u16 *)(actor + 0x348) & 2) {
        Actor24_r3_examine_try(actor);
    }
    Actor24_r3_act_tbl[actor[9]](actor);
    if (*(u16 *)(actor + 0x348) & 1) {
        actor[9] = 0;
        *(u16 *)(actor + 0xA) = 0;
        *(u16 *)(actor + 0x348) &= ~1;
    }
    if (actor[0xAD] != actor[0xAC]) {
        Obj_anim_set_pose(actor, actor[0xAC], 0);
    } else {
        Obj_anim_step_pose(actor);
    }
    *(u16 *)0x1F800132 = *(u16 *)(actor + 0x352);
    Obj_model_build_yaw(actor);
    if (actor[0] & 1) {
        Obj_solid_add((UpdateActor *)actor, 3, -1, 0);
    }
    if (actor[0] & 2) {
        Shadow_queue_obj((UpdateActor *)actor, 0x30, 0x200, 0);
    }
}

extern void (*D_80116F44[])(void);
extern void (*D_80117054[])(void);
extern void (*D_80116EA8[])(void);
extern void (*D_8011700C[])(void);
extern void (*D_80116E58[])(void);
extern void (*D_80117028[])(void);
extern void (*D_80116FA0[])(void);
extern void (*D_80117040[])(void);
extern void (*D_8011701C[])(void);

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor24_r3_free alone has 144
 * copies in 33 level files -- so the C here is written to be copy-pasted.
 *
 * Notes that cost iterations, keep them:
 *  - PosXYZ being 2-aligned is load-bearing: it is what makes `w->pos =
 *    w->homePos` compile to the lwl/lwr + swl/swr pair instead of lw/sw.
 *  - lh vs lhu here is NOT a signedness signal on the field. Every 16-bit field
 *    below is s16; cc1-27 emits lhu when the value is only consumed by
 *    truncating arithmetic and lh when the full value matters. `angle` appears
 *    as both.
 *  - A 16-bit field tested after arithmetic emits `sll 16` when s16 and
 *    `andi 0xffff` when u16 (func_801083DC).
 *
 * Mirror of this file lives at src/ST03B/... (identical code chunk). Keep in sync.
 */
typedef struct PosXYZ {
    s16 x;
    s16 y;
    s16 z;
    s16 unk6;
} PosXYZ;

typedef struct WORK {
    u8      pad0[0xA];
    u8      xA;                  /* 0x00A routine/step byte */
    u8      padB[0xE - 0xB];
    u8      xE;                  /* 0x00E swing amplitude (units of 8) */
    u8      padF[0x14 - 0xF];
    PosXYZ  pos;                 /* 0x014 */
    s32     posFxX;              /* 0x01C 16.16 fixed-point position */
    s32     posFxY;              /* 0x020 */
    s32     posFxZ;              /* 0x024 */
    u8      pad28[0x46 - 0x28];
    s16     x46;                 /* 0x046 */
    s16     x48;                 /* 0x048 */
    u8      pad4A[0x56 - 0x4A];
    s16     angle;               /* 0x056 */
    u8      pad58[0x64 - 0x58];
    s16     targetAngle;         /* 0x064 */
    u8      pad66[0xA7 - 0x66];
    s8      xA7;                 /* 0x0A7 signed state flag */
    u8      padA8[0x350 - 0xA8];
    s16     x350;                /* 0x350 countdown timer / turn rate */
    s16     homeAngle;           /* 0x352 */
    PosXYZ  homePos;             /* 0x354 */
    s16     x35C;                /* 0x35C direction flag */
    s16     x35E;                /* 0x35E swing counter */
    s16     x360;                /* 0x360 */
    s16     x362;                /* 0x362 second direction flag */
    s16     x364;                /* 0x364 */
    s16     x366;                /* 0x366 swing limit / target step */
} WORK;

/* A second object genus in this cluster: actor/NPC handlers that talk to the
 * player. Kept as its own typedef because its 0x14 block is three u16 world
 * coords (not WORK's PosXYZ) and its 0x56 angle is u16 (not s16) -- and
 * signedness here is load-bearing, so merging the two would break both. */
typedef struct ACTOR_WORK {
    u8      pad0[0x9];
    u8      x9;                  /* 0x009 routine */
    u8      padA[0xC - 0xA];
    u8      xC;                  /* 0x00C */
    u8      xD;                  /* 0x00D next-routine; bit 7 = force */
    u8      padE[0x14 - 0xE];
    u16     x14;                 /* 0x014 world X */
    u16     x16;                 /* 0x016 */
    u16     x18;                 /* 0x018 world Z */
    u8      pad1A[0x56 - 0x1A];
    u16     x56;                 /* 0x056 facing angle (12-bit) */
    u8      pad58[0xAC - 0x58];
    u8      xAC;                 /* 0x0AC requested action id */
    u8      padAD[0x348 - 0xAD];
    u16     x348;                /* 0x348 flag bits */
    u8      x34A;                /* 0x34A action id to run on arrival */
    u8      x34B;                /* 0x34B subtask refcount */
    s16     x34C;                /* 0x34C target angle */
    s16     x34E;                /* 0x34E turn rate */
} ACTOR_WORK;

typedef struct PL_WORK2 {
    u8      x0;                  /* 0x000 status flag bits */
    u8      pad1[0x9 - 0x1];
    u8      x9;                  /* 0x009 routine */
    u8      xA;                  /* 0x00A sub-routine */
    u8      padB[0x14 - 0xB];
    u16     x14;                 /* 0x014 world X */
    u16     x16;
    u16     x18;                 /* 0x018 world Z */
} PL_WORK2;
extern PL_WORK2 Player_work;

typedef struct GAME_WORK2 {
    s8      routine_0;
} GAME_WORK2;

typedef struct OFS {
    s16 x0;
    s16 x2;                      /* X offset */
    s16 x4;
    s16 x6;
    s16 x8;
    s16 xA;                      /* Z offset */
    s16 xC;
    s16 xE;
} OFS;

/* Aggregate spelling is load-bearing: as a scalar, GCC 2.7 proves it cannot
 * alias a struct store and hoists the load above it. See LESSONS. */

s32  Camera_in_move(void);
s16  Vec_turn_step(void *, void *, s16, s16);
s32  MojiTaskKill();
s32  MojiTaskExec2(s32, s32);

/* Mode 2: gives the actor's slot back. */
void Actor24_r3_free(void) {
    Actor_free();
}

typedef struct BOSS_WORK {
    u8      pad0[0x8];
    u8      routine;             /* 0x008 top-level state */
    u8      step;                /* 0x009 sub-state */
    u8      phase;               /* 0x00A intro/spawn phase counter */
    u8      padB[0x14 - 0xB];
    s16     pos[4];              /* 0x014 position (passed by address) */
    u8      pad1C[0x46 - 0x1C];
    s16     pitch;               /* 0x046 */
    u8      pad48[0x56 - 0x48];
    s16     angle;               /* 0x056 facing (12-bit) */
    u8      pad58[0x66 - 0x58];
    s16     targetPitch;         /* 0x066 */
    u8      pad68[0xAC - 0x68];
    u8      flags;               /* 0x0AC */
    u8      padAD[0x348 - 0xAD];
    u16     timer;               /* 0x348 frame counter (u16: andi+sltiu) */
    s16     targetAngle;         /* 0x34A */
    s16     wobble;              /* 0x34C odd 1..0x7F */
} BOSS_WORK;
/* Action that only sets animation 0, once. */
void Actor24_r3_act0(BOSS_WORK *actor) {
    if (actor->phase == 0) {
        actor->phase++;
        actor->flags = 0;
    }
}

#define actor_8010A914 ((u8 *)arg)
/* Talking animation: starts animation 0; plays animation 8 when the text system raises flag 0x200000 of
 * Moji_flag, and returns to animation 0 when that one ends. */
void Actor24_r3_act1(void *arg) {
    u8 step = actor_8010A914[0xA];

    switch (step) {
    case 0:
        actor_8010A914[0xA] = step + 1;
        actor_8010A914[0xAC] = 0;
    case 1:
        if (*(s32 *)&Moji_flag & 0x200000) {
            actor_8010A914[0xAC] = 8;
            actor_8010A914[0xA]++;
        }
        break;
    case 2:
        if (*(s8 *)(actor_8010A914 + 0xA7) < 0) {
            actor_8010A914[0xA] = step - 1;
            actor_8010A914[0xAC] = 0;
        }
        break;
    }
}
#undef actor_8010A914

extern M2C_UNK Actor24_r3_look_target;

/* Action 2: turns the extra angle at 0x352 toward a fixed point, leaving the body as it is; when
   it faces the point, sets story flag 0x609. */
void Actor24_r3_act_look(u8 *actor) {
    u8 step = actor[0xA];
    s16 turn;

    switch (step) {
    case 0:
        actor[0xA] = step + 1;
        actor[0xAC] = 0;
        *(s16 *)(actor + 0x64) = 0x20;
    case 1:
        turn = ((s16 (*)(void *, void *, s32, s32))Vec_turn_step)(actor + 0x14, &Actor24_r3_look_target,
                             (*(s16 *)(actor + 0x56) + *(s16 *)(actor + 0x352)) & 0xFFF,
                             *(s16 *)(actor + 0x64));
        *(u16 *)(actor + 0x352) = (*(u16 *)(actor + 0x352) + turn) & 0xFFF;
        if (turn == 0) {
            actor[0xAC] = 0;
            actor[0xA]++;
            Sce_flag_on((M2C_UNK)0x609);
        }
        break;
    case 2:
        break;
    }
}

#include "stage_w6_post.h"
extern W6Post11232C Actor24_r3_walk_target_tbl[];
extern u32 Actor24_r3_walk_range_tbl[];
void Sound_call(s32, s32, s32);

/* Action 3: walks to the post chosen by the signed byte at 0xD, with a sound on marked animation
   frames; inside that post's range it stops and sets story flag 0x608. */
void Actor24_r3_act_walk(u8 *actor) {
    s32 dx;
    s32 dz;

    switch (actor[0xA]) {
    case 0:
        actor[0xA]++;
        actor[0xAC] = 1;
        *(s16 *)(actor + 0x44) = 0x2C;
        *(u16 *)(actor + 0x64) = Actor24_r3_walk_target_tbl[*(s8 *)(actor + 0xD)].speed;
        break;
    case 1:
        if (*(s8 *)(actor + 0xA6) != 0) {
            Sound_call(0xD7, 0, 0);
        }
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, &Actor24_r3_walk_target_tbl[*(s8 *)(actor + 0xD)], *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x64))) & 0xFFF;
        Obj_move_by_heading((UpdateActor *)actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46), *(s16 *)(actor + 0x48));
        dx = *(s16 *)(actor + 0x14) - Actor24_r3_walk_target_tbl[*(s8 *)(actor + 0xD)].x;
        dz = *(s16 *)(actor + 0x18) - Actor24_r3_walk_target_tbl[*(s8 *)(actor + 0xD)].z;
        if ((u32)(dx * dx + dz * dz) < Actor24_r3_walk_range_tbl[*(s8 *)(actor + 0xD)]) {
            actor[0xAC] = 0;
            *(s16 *)(actor + 0x44) = 0;
            actor[0xA]++;
            Sce_flag_on(0x608);
        }
        break;
    case 2:
        break;
    }
}

M2C_UNK Sce_flag_on(M2C_UNK);

/* If the player is examining this actor, sets story flag 0x605 and clears the examine target.
   Always returns 1. */
s32 Actor24_r3_examine_try(s32 actor) {
    if (Player_examine_obj == actor) {
        Sce_flag_on(0x605);
        Player_examine_obj = NULL;
    }
    return 1;
}

extern void (*D_801253BC[])(AnimActor *);

/* Saves last frame's placement, runs the routine picked by the variant (byte 3), then
 * queues the shadow and steps the animation. The first call only sets byte 9. */
void Actor25_r2_main(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_801253BC[actor->type](actor);
    if (actor->flags & 2) {
        Shadow_queue_obj((UpdateActor *)actor, 0x30, 0x200, 0);
    }
    if (actor->step != 0) {
        Obj_anim_step((UpdateActor *)actor);
    } else {
        actor->step++;
    }
}

/* Variant 0 of the routine, its part in a scene (byte 8 is the step here): shows message 0x29, follows
   the scene's cues, turns to the player and asks message 0x30. The first answer moves the scene on; any
   other gives message 0x31 and the question again. With no scene running it becomes variant 1, the one
   that can be talked to. */
void Actor25_r2_scene_run(u8 *actor) {
    extern s8 D_800C1B11;
    void Sce_cue_next();
    void Actor25_r2_setup();
    u8 *scene = Scene_work;
    u8 *player = (u8 *)&Player_work;
    s16 turn;
    s32 text_flag;

    if (scene[0] == 0) {
        actor[8] = 0xA;
    }
    switch (actor[8]) {
    case 0:
        Actor25_r2_setup(actor);
        actor[8]++;
        break;
    case 1:
        if (D_800C1B11 == 2) {
            MojiTaskExec2(0, 0x29);
            Obj_anim_set(actor, 8, 0);
            actor[8]++;
        }
        break;
    case 2:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            Sce_cue_next();
            actor[8]++;
        }
        break;
    case 3:
        if (scene[9] == 1) {
            *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x64))) & 0xFFF;
        } else {
            actor[8]++;
        }
        break;
    case 4:
        if (scene[9] == 3) {
            *(s16 *)(actor + 0x14) = 0xA0;
            *(s16 *)(actor + 0x18) = -0x12C;
            *(s16 *)(actor + 0x56) = 0x700;
            actor[8]++;
        }
        break;
    case 5:
        if (scene[9] == 5) {
            actor[8]++;
        }
        break;
    case 6:
        turn = Vec_turn_step(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x64));
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + turn) & 0xFFF;
        if (turn == 0 && Camera_in_move() == 0) {
            MojiTaskExec2(0, 0x30);
            actor[9] = 0;
            actor[8]++;
        }
        break;
    case 7:
        text_flag = *(s32 *)Moji_flag;
        if (!(text_flag & 0x8000000)) {
            if (!(text_flag & 0xFF)) {
                Sce_cue_next();
                actor[8] = 0xA;
            } else {
                turn = Vec_turn_step(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x64));
                *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + turn) & 0xFFF;
                if (turn == 0 && Camera_in_move() == 0) {
                    MojiTaskExec2(0, 0x31);
                    Obj_anim_set(actor, 8, 0);
                    actor[9] = 0;
                    actor[8]++;
                }
            }
        }
        break;
    case 8:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            actor[8] = 6;
        }
        break;
    case 9:
        break;
    case 10:
        actor[3] = 1;
        actor[8] = 1;
        actor[9] = 0;
        break;
    }
}

void Actor25_r2_setup(UpdateActor *);
s32 Actor25_r2_talk_try(UpdateActor *);

/* Variant 1: the shared talk loop (set up, wait to be examined, turn to the player, show message
   0x49). */
void Actor25_r2_talk_run(UpdateActor *actor) {
    updateTalkingActor(actor, Actor25_r2_setup, Actor25_r2_talk_try, 0x49);
}

extern u8 D_801253C4[];

/* Sets up the standing actor for both variants: facing 0x12C, on the floor, animation 0. */
void Actor25_r2_setup(UpdateActor *arg0) {
    u8 *obj = (u8 *)arg0;
    s16 height;

    *(s16 *)(obj + 0x56) = 0x12C;
    *(s16 *)(obj + 0x54) = 0;
    *(s16 *)(obj + 0x58) = 0;
    *(s16 *)(obj + 0x64) = 0x80;
    *(s16 *)(obj + 0x48) = 0;
    *(s16 *)(obj + 0x46) = 0;
    *(s16 *)(obj + 0x44) = 0;
    obj[0] |= 2;
    Obj_model_set((s32)obj, 0);
    *(s32 *)(obj + 0x158) = 0x02000200;
    *(s32 *)(obj + 0x15C) = 0x200;
    *(s16 *)(obj + 0x15E) = 0x4210;
    *(s32 *)(obj + 0x78) = 0;
    height = Obj_ground_height_get(obj);
    *(s16 *)(obj + 0x16) = height;
    *(s32 *)(obj + 0x20) = height << 16;
    *(s16 *)(obj + 0x6E) = 0;
    *(s16 *)(obj + 0xB0) = 0;
    *(s16 *)(obj + 0xB2) = 0;
    *(u8 **)(obj + 0x10) = D_801253C4;
    Obj_anim_set(obj, 0, 0);
    obj[9] = 0;
}

extern NpcActor *Player_examine_obj;
extern s32 Camera_pitch;
extern ActorFixed D_8012BA60;

/* If the player has examined this actor: sets its turn rate to 1/8 of the gap to the player, holds the
 * player (clears flag 2, sets bit 0x40 of 0xBD), starts a camera shot of the head and returns 1. */
s32 Actor25_r2_talk_try(UpdateActor *base) {
    NpcActor *actor = (NpcActor *)base;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    if (Player_examine_obj == actor) {
        actor->targetAngle = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        player->flags &= ~2;
        player->xBD |= 0x40;
        player->x184 = 0;
        D_8012BA60.x = actor->head.x;
        D_8012BA60.y = actor->head.y - 0x20;
        D_8012BA60.z = actor->head.z;
        Camera_shot_start(&D_8012BA60, 0x100, Vec_heading(&player->pos, &actor->pos) + 0x800, Camera_pitch);
        return 1;
    }
    return 0;
}

extern void (*Actor25_r4_variant_tbl[])(UpdateActor *);
/* Entry of an actor routine: sets the colour, draws the shadow if flag 2 is set, runs the variant
 * (byte 3) and queues the actor as solid, with shape kind 3 while byte 9 is set and 1 otherwise. */
void Actor25_r4_main(UpdateActor *actor) {
    actor->x15E = 0x4210;
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x30, 0x200, 0);
    }
    Actor25_r4_variant_tbl[actor->pad3[0]](actor);
    if (actor->step != 0) {
        Obj_solid_add(actor, 3, -1, 0);
    } else {
        Obj_solid_add(actor, 1, -1, 0);
    }
}

/* Entry: runs the mode routine. */
void Actor25_r4_v0_run(u8 *obj) {
    Actor25_r4_v0_mode_tbl[obj[0x8]](obj);
}

/* Entry: runs the mode routine. */
void Actor25_r4_v1_run(u8 *obj) {
    Actor25_r4_v1_mode_tbl[obj[0x8]](obj);
}

#include "stage_spawn_112c9c.h"
extern u8 D_801253F8[];

/* Variant 0, mode 0: sets the model and scale, stands where placed, saves position and angles as
   the home pose, starts the animation given by byte 0xE and goes on to mode 1. */
void Actor25_r4_v0_init(u8 *arg) {
    Spawned112C9C *obj = (Spawned112C9C *)arg;

    obj->flags |= 2;
    Obj_model_set((s32)obj, 0);
    obj->table = D_801253F8;
    *(s32 *)(arg + 0x158) = 0x02000200;
    *(s32 *)(arg + 0x15C) = 0x200;
    obj->rx = 0;
    obj->rz = 0;
    obj->x78 = 0;
    obj->speed = 0;
    obj->sink = 0;
    obj->fx = obj->x << 16;
    obj->fy = obj->y << 16;
    obj->fz = obj->z << 16;
    *(s16 *)(arg + 0x15E) = 0x4210;
    obj->homeFz = obj->fz;
    obj->homeX = obj->x;
    obj->homeY = obj->y;
    obj->homeZ = obj->z;
    obj->homeRx = obj->rx;
    obj->homeRy = obj->ry;
    obj->homeRz = obj->rz;
    obj->homeFx = obj->fx;
    obj->homeFy = obj->fy;
    obj->x48 = 0;
    obj->x4C = 0;
    obj->x4E = 0;
    obj->x50 = 0;
    obj->pad9[0] = 0;
    obj->radius = 0x80;
    Obj_anim_set(obj, obj->kind, 0);
    obj->done = 0;
    obj->routine++;
}

extern u8 Player_status_flag;
extern s16 D_8012BA70;

/* Mode 1: waits to be examined. Then hides the player, suspends the player's routine, points the
 * camera at this actor's head, keeps the heading to the player and goes to mode 2. Until then it
 * animates, or starts the animation in byte 0xE when byte 0xD asks for it. */
void Actor25_r4_play(UpdateActor *actor) {
    u8 *player = (u8 *)&Player_work;
    ActorFixed target;

    if ((u8 *)Player_examine_obj == (u8 *)actor) {
        Player_examine_obj = 0;
        player[0] &= 0xFD;
        Player_status_flag |= 0x80;
        target.x = M2C_FIELD(actor, s16 *, 0x180);
        target.y = M2C_FIELD(actor, s16 *, 0x182) - 0x20;
        target.z = M2C_FIELD(actor, s16 *, 0x184);
        Camera_shot_start(&target, 0x100, Vec_heading((ActorVector *)(player + 0x14), &actor->pos) + 0x800, Camera_pitch);
        Obj_anim_set(actor, 1, 0);
        D_8012BA70 = Vec_heading(&actor->pos, (ActorVector *)(player + 0x14));
        actor->routine = 2;
    } else if ((s8)actor->options == 0) {
        Obj_anim_step(actor);
    } else {
        Obj_anim_set(actor, (s8)actor->padE[0], 0);
        actor->options = 0;
    }
}

/* Mode 2: moves forward at the actor's speed and animates, or starts the animation in byte 0xE when
   byte 0xD asks for it. */
void Actor25_r4_v0_move(UpdateActor *actor) {
    Obj_move_by_heading(actor, actor->forward, 0, 0);
    if (M2C_FIELD(actor, s8 *, 0xD) == 0) {
        Obj_anim_step(actor);
        return;
    }
    Obj_anim_set(actor, M2C_FIELD(actor, s8 *, 0xE), 0);
    M2C_FIELD(actor, s8 *, 0xD) = 0;
}

extern u8 D_801253F8[];
typedef struct {
    u8 flags;
    u8 pad1[7];
    u8 routine;
    u8 pad9[4];
    s8 done, kind;
    u8 padF;
    void *table;
    s16 x, y, z, pad1A;
    s32 fx, fy, fz, pad28;
    s16 homeX, homeY, homeZ, pad32;
    s32 homeFx, homeFy, homeFz, pad40;
    s16 speed, sink, x48, pad4A;
    s16 x4C, x4E, x50, pad52;
    u16 rx, ry, rz, pad5A;
    u16 homeRx, homeRy, homeRz, pad62;
    s16 radius;
    u8 pad66[0x78 - 0x66];
    s32 x78;
    u8 pad7C[0x158 - 0x7C];
    s32 scaleXY, scaleZ_pad;
} Spawned_8010C0F4;

/* Mode 0: as the plain set-up (model, colour, scale, home position and angles, animation from
 * byte 0xE), and also gives the actor its pointer at 0x10. Goes to mode 1. */
void Actor25_r4_v1_init(u8 *work) {
    Spawned_8010C0F4 *actor = (Spawned_8010C0F4 *)work;

    actor->flags |= 2;
    Obj_model_set((s32)actor, 0);
    actor->table = D_801253F8;
    *(s32 *)(work + 0x158) = 0x02000200;
    *(s32 *)(work + 0x15C) = 0x200;
    actor->rx = 0;
    actor->rz = 0;
    actor->x78 = 0;
    actor->speed = 0;
    actor->sink = 0;
    actor->fx = actor->x << 16;
    actor->fy = actor->y << 16;
    actor->fz = actor->z << 16;
    *(s16 *)(work + 0x15E) = 0x4210;
    actor->homeFz = actor->fz;
    actor->homeX = actor->x;
    actor->homeY = actor->y;
    actor->homeZ = actor->z;
    actor->homeRx = actor->rx;
    actor->homeRy = actor->ry;
    actor->homeRz = actor->rz;
    actor->homeFx = actor->fx;
    actor->homeFy = actor->fy;
    actor->x48 = 0;
    actor->x4C = 0;
    actor->x4E = 0;
    actor->x50 = 0;
    actor->radius = 0x80;
    Obj_anim_set(actor, actor->kind, 0);
    actor->done = 0;
    actor->routine++;
}

/* Turns to the heading kept when the actor was examined. Once there and the camera has arrived,
 * starts the message numbered by byte 0xC, plays animation 8 and goes to the next mode. */
void Actor25_r4_v1_talk_turn(UpdateActor *actor) {
    s16 turn = Angle_turn_step(D_8012BA70, actor->rot.y, actor->turnRate);

    actor->rot.y = ((u16)actor->rot.y + turn) & 0xFFF;
    if (turn == 0 && Camera_in_move() == 0) {
        Talk_start(&actor->pos, 3, 0, (s8)actor->padA[2]);
        Obj_anim_set(actor, 8, 0);
        actor->step = 1;
        actor->routine++;
    } else {
        Obj_anim_step(actor);
    }
}

extern s8 Talk_work;

/* Waits for the message to end, then ends the camera shot, returns to animation 1 and goes to the
 * next mode. */
void Actor25_r4_v1_talk_wait(UpdateActor *actor) {
    if (Talk_work == 0) {
        Camera_shot_end();
        Obj_anim_set(actor, 1, 0);
        actor->routine += 1;
        return;
    }
    Obj_anim_step(actor);
}

/* Turns back to the home angle. Once there and the camera has arrived, returns to animation 0,
 * lets the player move and be drawn again and goes back to mode 1. */
void Actor25_r4_v1_talk_turn_back(UpdateActor *actor) {
    u8 *player = (u8 *)&Player_work;
    s16 turn = Angle_turn_step(actor->prevRot.y, actor->rot.y, actor->turnRate);

    actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    if (turn == 0 && Camera_in_move() == 0) {
        Obj_anim_set(actor, 0, 0);
        actor->step = 0;
        Player_status_flag &= 0x7F;
        player[0] |= 2;
        actor->routine = 1;
    } else {
        Obj_anim_step(actor);
    }
}

extern void (*D_80125404[])(UpdateActor *);

/* Entry, once a frame: keeps the last position and angles, runs the routine for the variant
   (byte 3), sets or steps the animation and queues the shadow. */
void Actor25_r11_main(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_80125404[((u8 *)actor)[3]](actor);
    if (actor->prevAction != actor->action) {
        Obj_anim_set(actor, actor->action, 0);
    } else {
        Obj_anim_step(actor);
    }
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x50, 0x200, 0);
    }
    actor->prevAction = actor->action;
}

M2C_UNK Actor25_r11_setup();

/* A variant that does nothing after its set-up: byte 8 only records that the set-up ran. */
void Actor25_r11_v0_run(void *actor) {
    if (M2C_FIELD(actor, u8 *, 8) == 0) {
        Actor25_r11_setup();
        M2C_FIELD(actor, u8 *, 8) = (u8) (M2C_FIELD(actor, u8 *, 8) + 1);
    }
}

RODATA_FILE(04);
s32 Actor25_r11_talk_try();

/* Variant 1 of the routine, a person who can be talked to (byte 8 is the step): when examined it
   turns to the player, shows message 0x13 with animation 8, then gives the camera and the player
   back. */
void Actor25_r11_talk_run(void *arg) {
    u8 *actor = arg;
    u8 *player = (u8 *)&Player_work;

    switch (actor[8]) {
    case 0:
        ((void (*)(void *))Actor25_r11_setup)(actor);
        actor[8]++;
        break;
    case 1:
        if (((s32 (*)(void *))Actor25_r11_talk_try)(actor) != 0) {
            actor[8]++;
        }
        break;
    case 2: {
        s16 turn = ((s32 (*)(void *, void *, s16, s16))Vec_turn_step)(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x64));

        *(s16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + turn) & 0xFFF;
        if (turn == 0 && ((s32 (*)(void))Camera_in_move)() == 0) {
            ((void (*)(s32, s32))MojiTaskExec2)(0, 0x13);
            actor[0xAC] = 8;
            actor[8]++;
        }
        break;
    }
    case 3:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            ((void (*)(void))Camera_shot_end)();
            actor[8]++;
        }
        break;
    case 4:
        if (((s32 (*)(void))Camera_in_move)() == 0) {
            player[0xBD] &= 0x7F;
            player[0] |= 2;
            actor[8] = 1;
        }
        break;
    }
    ((void (*)(void *, s32, s32, s32))Obj_solid_add)(actor, 1, -1, 0);
}

extern u8 D_8012540C[];
/* Set-up: model, colour and scale; puts the actor on the floor, gives it its pointer at 0x10 and
 * asks for animation 0. */
M2C_UNK Actor25_r11_setup(actor)
    u8 *actor;
{
    s32 floor_y;

    actor[0] |= 2;
    Obj_model_set((s32)actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s32 *)(actor + 0x78) = 0;
    floor_y = Obj_ground_height_get(actor);
    *(s16 *)(actor + 0x16) = floor_y;
    *(s32 *)(actor + 0x20) = floor_y << 16;
    *(u8 **)(actor + 0x10) = D_8012540C;
    *(s16 *)(actor + 0x6E) = 0;
    *(s16 *)(actor + 0xB0) = 0;
    *(s16 *)(actor + 0xB2) = 0;
    actor[0xAC] = 0;
    actor[0xAD] = 0xFF;
}

extern NpcActor *Player_examine_obj;
extern s32 Camera_pitch;
extern ActorFixed D_8012BA78;

/* If the player examined this actor: hides the player, suspends the player's routine, points the
 * camera at the actor's head and returns 1. The angle to the player is kept, shifted right 3, as
 * targetAngle. */
s32 Actor25_r11_talk_try(UpdateActor *update) {
    NpcActor *actor = (NpcActor *)update;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    if (Player_examine_obj == actor) {
        actor->targetAngle = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        player->flags &= ~2;
        player->xBD |= 0x80;
        player->x184 = 0;
        D_8012BA78.x = actor->head.x;
        D_8012BA78.y = actor->head.y - 0x20;
        D_8012BA78.z = actor->head.z;
        Camera_shot_start(&D_8012BA78, 0x100, Vec_heading(&player->pos, &actor->pos) + 0x800, Camera_pitch);
        return 1;
    }
    return 0;
}

extern void (*Actor26_r4_variant_tbl[])(UpdateActor *);
/* Entry of an actor routine: sets the colour, draws the shadow if flag 2 is set, runs the variant
 * (byte 3) and queues the actor as solid, with shape kind 3 while byte 9 is set and 1 otherwise. */
void Actor26_r4_main(UpdateActor *actor) {
    actor->x15E = 0x4210;
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x30, 0x200, 0);
    }
    Actor26_r4_variant_tbl[actor->pad3[0]](actor);
    if (actor->step != 0) {
        Obj_solid_add(actor, 3, -1, 0);
    } else {
        Obj_solid_add(actor, 1, -1, 0);
    }
}

/* Entry: runs the mode routine. */
void Actor26_r4_v0_run(u8 *obj) {
    Actor26_r4_v0_mode_tbl[obj[0x8]](obj);
}

/* Entry: runs the mode routine. */
void Actor26_r4_v1_run(u8 *obj) {
    Actor26_r4_v1_mode_tbl[obj[0x8]](obj);
}

extern u8 D_80125440[];

/* Variant 0, mode 0: sets the model and scale, stands where placed, saves position and angles as
   the home pose, starts the animation given by byte 0xE and goes on to mode 1. */
void Actor26_r4_v0_init(u8 *arg) {
    Spawned112C9C *obj = (Spawned112C9C *)arg;

    obj->flags |= 2;
    Obj_model_set((s32)obj, 0);
    obj->table = D_80125440;
    *(s32 *)(arg + 0x158) = 0x1d701d7;
    *(s32 *)(arg + 0x15C) = 0x1d7;
    obj->rx = 0;
    obj->rz = 0;
    obj->x78 = 0;
    obj->speed = 0;
    obj->sink = 0;
    obj->fx = obj->x << 16;
    obj->fy = obj->y << 16;
    obj->fz = obj->z << 16;
    *(s16 *)(arg + 0x15E) = 0x4210;
    obj->homeFz = obj->fz;
    obj->homeX = obj->x;
    obj->homeY = obj->y;
    obj->homeZ = obj->z;
    obj->homeRx = obj->rx;
    obj->homeRy = obj->ry;
    obj->homeRz = obj->rz;
    obj->homeFx = obj->fx;
    obj->homeFy = obj->fy;
    obj->x48 = 0;
    obj->x4C = 0;
    obj->x4E = 0;
    obj->x50 = 0;
    obj->pad9[0] = 0;
    obj->radius = 0x80;
    Obj_anim_set(obj, obj->kind, 0);
    obj->done = 0;
    obj->routine++;
}

extern s16 D_8012BA88;

/* Mode 1: waits to be examined. Then hides the player, suspends the player's routine, points the
 * camera at this actor's head, keeps the heading to the player and goes to mode 2. Until then it
 * animates, or starts the animation in byte 0xE when byte 0xD asks for it. */
void Actor26_r4_play(UpdateActor *actor) {
    u8 *player = (u8 *)&Player_work;
    ActorFixed target;

    if ((u8 *)Player_examine_obj == (u8 *)actor) {
        Player_examine_obj = 0;
        player[0] &= 0xFD;
        Player_status_flag |= 0x80;
        target.x = M2C_FIELD(actor, s16 *, 0x180);
        target.y = M2C_FIELD(actor, s16 *, 0x182) - 0x20;
        target.z = M2C_FIELD(actor, s16 *, 0x184);
        Camera_shot_start(&target, 0x100, Vec_heading((ActorVector *)(player + 0x14), &actor->pos) + 0x800, Camera_pitch);
        Obj_anim_set(actor, 1, 0);
        D_8012BA88 = Vec_heading(&actor->pos, (ActorVector *)(player + 0x14));
        actor->routine = 2;
    } else if ((s8)actor->options == 0) {
        Obj_anim_step(actor);
    } else {
        Obj_anim_set(actor, (s8)actor->padE[0], 0);
        actor->options = 0;
    }
}

/* Mode 2: moves forward at the actor's speed and animates, or starts the animation in byte 0xE when
   byte 0xD asks for it. */
void Actor26_r4_v0_move(UpdateActor *actor) {
    Obj_move_by_heading(actor, actor->forward, 0, 0);
    if (M2C_FIELD(actor, s8 *, 0xD) == 0) {
        Obj_anim_step(actor);
        return;
    }
    Obj_anim_set(actor, M2C_FIELD(actor, s8 *, 0xE), 0);
    M2C_FIELD(actor, s8 *, 0xD) = 0;
}

void Obj_model_set(s32, s32);
extern u8 D_80125440[];
typedef struct {
    u8 flags;
    u8 pad1[7];
    u8 routine;
    u8 pad9[4];
    s8 done, kind;
    u8 padF;
    void *table;
    s16 x, y, z, pad1A;
    s32 fx, fy, fz, pad28;
    s16 homeX, homeY, homeZ, pad32;
    s32 homeFx, homeFy, homeFz, pad40;
    s16 speed, sink, x48, pad4A;
    s16 x4C, x4E, x50, pad52;
    u16 rx, ry, rz, pad5A;
    u16 homeRx, homeRy, homeRz, pad62;
    s16 radius;
    u8 pad66[0x78 - 0x66];
    s32 x78;
    u8 pad7C[0x158 - 0x7C];
    s32 scaleXY, scaleZ_pad;
} Spawned_8010E234;

/* Variant 1, mode 0: the same set-up as variant 0 (model, scale, home pose, first animation), then
   mode 1. */
void Actor26_r4_v1_init(u8 *arg) {
    Spawned_8010E234 *obj = (Spawned_8010E234 *)arg;

    obj->flags |= 2;
    Obj_model_set((s32)obj, 0);
    obj->table = D_80125440;
    *(s32 *)(arg + 0x158) = 0x1d701d7;
    *(s32 *)(arg + 0x15C) = 0x1d7;
    obj->rx = 0;
    obj->rz = 0;
    obj->x78 = 0;
    obj->speed = 0;
    obj->sink = 0;
    obj->fx = obj->x << 16;
    obj->fy = obj->y << 16;
    obj->fz = obj->z << 16;
    *(s16 *)(arg + 0x15E) = 0x4210;
    obj->homeFz = obj->fz;
    obj->homeX = obj->x;
    obj->homeY = obj->y;
    obj->homeZ = obj->z;
    obj->homeRx = obj->rx;
    obj->homeRy = obj->ry;
    obj->homeRz = obj->rz;
    obj->homeFx = obj->fx;
    obj->homeFy = obj->fy;
    obj->x48 = 0;
    obj->x4C = 0;
    obj->x4E = 0;
    obj->x50 = 0;
    obj->radius = 0x80;
    Obj_anim_set(obj, obj->kind, 0);
    obj->done = 0;
    obj->routine++;
}

/* Variant 1, mode 2: turns to the heading toward the player saved when it was examined; once there
   and the camera is still, asks for the message numbered by byte 0xC and goes on. */
void Actor26_r4_v1_talk_turn(UpdateActor *actor) {
    s16 turn = Angle_turn_step(D_8012BA88, actor->rot.y, actor->turnRate);

    actor->rot.y = ((u16)actor->rot.y + turn) & 0xFFF;
    if (turn == 0 && Camera_in_move() == 0) {
        Talk_start(&actor->pos, 1, 0, (s8)actor->padA[2]);
        Obj_anim_set(actor, 8, 0);
        actor->step = 1;
        actor->routine++;
    } else {
        Obj_anim_step(actor);
    }
}

/* Waits for the message to end, then ends the camera shot, returns to animation 1 and goes to the
 * next mode. */
void Actor26_r4_v1_talk_wait(UpdateActor *actor) {
    if (Talk_work == 0) {
        Camera_shot_end();
        Obj_anim_set(actor, 1, 0);
        actor->routine += 1;
        return;
    }
    Obj_anim_step(actor);
}

/* Turns back to the home angle. Once there and the camera has arrived, returns to animation 0,
 * lets the player move and be drawn again and goes back to mode 1. */
void Actor26_r4_v1_talk_turn_back(UpdateActor *actor) {
    u8 *player = (u8 *)&Player_work;
    s16 turn = Angle_turn_step(actor->prevRot.y, actor->rot.y, actor->turnRate);

    actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    if (turn == 0 && Camera_in_move() == 0) {
        Obj_anim_set(actor, 0, 0);
        actor->step = 0;
        Player_status_flag &= 0x7F;
        player[0] |= 2;
        actor->routine = 1;
    } else {
        Obj_anim_step(actor);
    }
}

extern void (*Actor28_r2_mode_tbl[])(AnimActor *);

/* Entry, once a frame: keeps the last position and angles, runs the mode (byte 8), queues the
   shadow and steps the animation (not on the first frame). */
void Actor28_r2_main(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    Actor28_r2_mode_tbl[actor->routine](actor);
    if (actor->flags & 2) {
        Shadow_queue_obj((UpdateActor *)actor, 0x30, 0x200, 0);
    }
    if (actor->phase != 0) {
        Obj_anim_step((UpdateActor *)actor);
    } else {
        actor->phase++;
    }
}

extern u8 D_80125458[];

/* Mode 0: sets the model and scale, puts the actor on the floor, starts animation 2 and goes to
   mode 1. */
void Actor28_r2_init(u8 *actor) {
    s16 height;
    s32 unused[4];

    *(s16 *)(actor + 0x64) = 0x80;
    actor[0] |= 2;
    Obj_model_set((s32)actor, 0);
    *(s32 *)(actor + 0x158) = 0x2000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0x4210;
    height = Obj_ground_height_get(actor);
    *(s16 *)(actor + 0x16) = height;
    *(s32 *)(actor + 0x20) = height << 16;
    *(u8 **)(actor + 0x78) = D_80125458;
    *(s16 *)(actor + 0x6E) = 0;
    *(s16 *)(actor + 0xB0) = 0;
    *(s16 *)(actor + 0xB2) = 0;
    *(s32 *)(actor + 0x10) = 0;
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x44) = 0;
    *(s32 *)(actor + 0x48) = 0;
    actor[8] = 1;
    actor[9] = 0;
    *(u16 *)(actor + 0xA) = 0;
    Obj_anim_set(actor, 2, 0);
}

RODATA_FILE(05);
/* Mode 1, its part in a scene: after the fade and message 0x12 it runs off with footsteps; when the
   scene reaches part 2 it is put at a new place, shows message 0x14, runs again and goes to mode 2. */
void Actor28_r2_play(void *arg) {
#define actor ((UpdateActor *)arg)
#define TIMER (*(s8 *)&actor->padA[2])
    extern s16 Screen_fade_state;
    extern u8 Scene_part;
    void Sce_cue_next();

    switch (actor->step) {
    case 0:
        if (Screen_fade_state == 0) {
            MojiTaskExec2(0, 0x12);
            actor->step++;
            Sound_call(0x16F, 0, 0);
        }
        break;
    case 1:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            actor->forward = 0x200;
            TIMER = -0x60;
            actor->step++;
        }
        break;
    case 2:
        if (--TIMER == 0) {
            Sce_cue_next();
            TIMER = 3;
            actor->forward = 0;
            actor->step++;
        }
        if (*(s8 *)&actor->seq2) {
            Sound_call2(0x112, &actor->pos);
            if (!(rand() & 3)) {
                Sound_call2(0x171, &actor->pos);
            }
        }
    case 3:
        if (Scene_part == 2) {
            MojiTaskExec2(0, 0x14);
            actor->pos.x = 0x1EA;
            actor->pos.y = -1;
            actor->pos.z = -0x1371;
            actor->forward = 0x140;
            TIMER = -0x22;
            actor->rot.y = 0;
            actor->fixed.x = actor->pos.x << 16;
            actor->fixed.y = actor->pos.y << 16;
            actor->fixed.z = actor->pos.z << 16;
            actor->step++;
        }
        break;
    case 4:
        if (--TIMER == 0) {
            actor->routine = 2;
            actor->step = 0;
        }
        if (*(s8 *)&actor->seq2) {
            Sound_call(0x112, 0, 0);
            if (!(rand() & 3)) {
                Sound_call(0x171, 0, 0);
            }
        }
        break;
    }
    Obj_move_by_heading(actor, actor->forward, 0, 0);
#undef actor
#undef TIMER
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor28_r2_free alone has 144
 * copies in 33 level files -- so the C here is written to be copy-pasted.
 *
 * Notes that cost iterations, keep them:
 *  - PosXYZ being 2-aligned is load-bearing: it is what makes `w->pos =
 *    w->homePos` compile to the lwl/lwr + swl/swr pair instead of lw/sw.
 *  - lh vs lhu here is NOT a signedness signal on the field. Every 16-bit field
 *    below is s16; cc1-27 emits lhu when the value is only consumed by
 *    truncating arithmetic and lh when the full value matters. `angle` appears
 *    as both.
 *  - A 16-bit field tested after arithmetic emits `sll 16` when s16 and
 *    `andi 0xffff` when u16 (func_801083DC).
 *
 * Mirror of this file lives at src/ST03B/... (identical code chunk). Keep in sync.
 */

/* A second object genus in this cluster: actor/NPC handlers that talk to the
 * player. Kept as its own typedef because its 0x14 block is three u16 world
 * coords (not WORK's PosXYZ) and its 0x56 angle is u16 (not s16) -- and
 * signedness here is load-bearing, so merging the two would break both. */

/* Aggregate spelling is load-bearing: as a scalar, GCC 2.7 proves it cannot
 * alias a struct store and hoists the load above it. See LESSONS. */

/* Mode 2: gives the actor's slot back. */
void Actor28_r2_free(void) {
    Actor_free();
}

extern void (*Actor2A_r1_mode_tbl[])(AnimActor *);

/* Entry, once a frame: keeps the last position and angles, runs the mode (byte 8), queues the
   shadow and steps the animation (not on the first frame). */
void Actor2A_r1_main(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    Actor2A_r1_mode_tbl[actor->routine](actor);
    if (actor->flags & 2) {
        Shadow_queue_obj((UpdateActor *)actor, 0x30, 0x200, 0);
    }
    if (actor->phase != 0) {
        Obj_anim_step((UpdateActor *)actor);
    } else {
        actor->phase++;
    }
}

extern u8 D_80125470[];

/* Mode 0: sets the model and scale, puts the actor on the floor, starts animation 2 and goes to
   mode 1. */
void Actor2A_r1_init(u8 *actor) {
    s16 height;
    s32 unused[4];

    *(s16 *)(actor + 0x64) = 0x80;
    actor[0] |= 2;
    Obj_model_set((s32)actor, 0);
    *(s32 *)(actor + 0x158) = 0x2000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0x4210;
    height = Obj_ground_height_get(actor);
    *(s16 *)(actor + 0x16) = height;
    *(s32 *)(actor + 0x20) = height << 16;
    *(u8 **)(actor + 0x78) = D_80125470;
    *(s16 *)(actor + 0x6E) = 0;
    *(s16 *)(actor + 0xB0) = 0;
    *(s16 *)(actor + 0xB2) = 0;
    *(s32 *)(actor + 0x10) = 0;
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x44) = 0;
    *(s32 *)(actor + 0x48) = 0;
    actor[8] = 1;
    actor[9] = 0;
    *(u16 *)(actor + 0xA) = 0;
    Obj_anim_set(actor, 2, 0);
}

RODATA_FILE(06);
extern s16 Screen_fade_state;
extern u8 Scene_part;

/* Mode 1, its part in a scene: after the fade and the message it moves off; when the scene reaches
   part 2 it is put at a new place, moves again and goes to mode 2. */
void Actor2A_r1_play(u8 *actor) {
    switch (actor[9]) {
    case 0:
        if (Screen_fade_state == 0) {
            actor[9]++;
        }
        break;
    case 1:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            *(s16 *)(actor + 0x44) = 0x200;
            *(s8 *)(actor + 0xC) = -0x60;
            actor[9]++;
        }
        break;
    case 2:
        if (--*(s8 *)(actor + 0xC) == 0) {
            actor[0xC] = 3;
            *(s16 *)(actor + 0x44) = 0;
            actor[9]++;
        }
        break;
    case 3:
        if (Scene_part == 2) {
            *(s16 *)(actor + 0x14) = 0x1EA;
            *(s16 *)(actor + 0x16) = -1;
            *(s16 *)(actor + 0x18) = -0x130D;
            *(s16 *)(actor + 0x44) = 0x140;
            *(s8 *)(actor + 0xC) = -0x22;
            *(s16 *)(actor + 0x56) = 0;
            *(s32 *)(actor + 0x1C) = *(s16 *)(actor + 0x14) << 16;
            *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
            *(s32 *)(actor + 0x24) = *(s16 *)(actor + 0x18) << 16;
            actor[9]++;
        }
        break;
    case 4:
        if (--*(s8 *)(actor + 0xC) == 0) {
            actor[8] = 2;
            actor[9] = 0;
        }
        break;
    }
    Obj_move_by_heading((UpdateActor *)actor, *(s16 *)(actor + 0x44), 0, 0);
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor2A_r1_free alone has 144
 * copies in 33 level files -- so the C here is written to be copy-pasted.
 *
 * Notes that cost iterations, keep them:
 *  - PosXYZ being 2-aligned is load-bearing: it is what makes `w->pos =
 *    w->homePos` compile to the lwl/lwr + swl/swr pair instead of lw/sw.
 *  - lh vs lhu here is NOT a signedness signal on the field. Every 16-bit field
 *    below is s16; cc1-27 emits lhu when the value is only consumed by
 *    truncating arithmetic and lh when the full value matters. `angle` appears
 *    as both.
 *  - A 16-bit field tested after arithmetic emits `sll 16` when s16 and
 *    `andi 0xffff` when u16 (func_801083DC).
 *
 * Mirror of this file lives at src/ST03B/... (identical code chunk). Keep in sync.
 */

/* A second object genus in this cluster: actor/NPC handlers that talk to the
 * player. Kept as its own typedef because its 0x14 block is three u16 world
 * coords (not WORK's PosXYZ) and its 0x56 angle is u16 (not s16) -- and
 * signedness here is load-bearing, so merging the two would break both. */

/* Aggregate spelling is load-bearing: as a scalar, GCC 2.7 proves it cannot
 * alias a struct store and hoists the load above it. See LESSONS. */

/* Mode 2: gives the actor's slot back. */
void Actor2A_r1_free(void) {
    Actor_free();
}

/* Runs the routine for the variant byte. */
void Actor2D_main(u8 *obj) {
    D_8012547C[obj[0x3]](obj);
}

M2C_UNK Actor2D_v0_mesh_swap(void *);
extern s32 (*D_80125480[])();

/* Runs the routine for byte 8, then a second routine of the same object. */
void func_8011448C(void *actor) {
    D_80125480[M2C_FIELD(actor, u8 *, 8)]();
    Actor2D_v0_mesh_swap(actor);
}

extern u8 Scene_part;
extern u8 Actor2D_v0_anim_tbl[][4];

/* Mode 0: sets the model, adds the floor height to the given height, starts the animation listed for
   this mode and loops it until the scene reaches part 1; then the next mode. */
void Actor2D_v0_init(u8 *actor)
{
    u8 *entry;

    if (actor[9] == 0) {
        actor[0] |= 2;
        Obj_model_set((s32)actor, 0);
        *(s32 *)(actor + 0x158) = 0x02000200;
        *(s32 *)(actor + 0x15C) = 0x200;
        *(s16 *)(actor + 0x15E) = 0x4210;
        *(s32 *)(actor + 0x78) = 0;
        *(s32 *)(actor + 0x20) = (*(s16 *)(actor + 0x16) += Obj_ground_height_get(actor)) << 16;
        entry = Actor2D_v0_anim_tbl[actor[8]];
        Obj_anim_set(actor, entry[0], entry[1]);
        actor[0xD] = 0;
        actor[0xE] = 1;
        actor[0xF] = 0;
        actor[9]++;
    } else {
        ((UpdateActor *)actor)->prevPos = ((UpdateActor *)actor)->pos;
        ((UpdateActor *)actor)->prevFixed = ((UpdateActor *)actor)->fixed;
        ((UpdateActor *)actor)->prevRot = ((UpdateActor *)actor)->rot;
        Obj_anim_step((UpdateActor *)actor);
        if (Scene_part == 1) {
            actor[9] = 0;
            actor[8]++;
        }
    }
    Shadow_queue_obj((UpdateActor *)actor, 0x30, 0x200, 0);
}

#include "stage_vec_80114648.h"

/* Modes from 1 on: starts the animation listed for this mode, waits for it to end and then the listed
   number of frames more, and goes to the next mode. In mode 2, while byte 0xA4 is 0x17, the mesh number
   of part 5 (byte 0x10C) is set to 0xC. */
void Actor2D_v0_anim_play(u8 *actor) {
    u8 *pose;

    if (actor[9] == 0) {
        pose = Actor2D_v0_anim_tbl[actor[8]];
        Obj_anim_set(actor, pose[0], pose[1]);
        actor[0xC] = pose[2];
        actor[9]++;
    } else {
        *(Short80114648 *)(actor + 0x2C) = *(Short80114648 *)(actor + 0x14);
        *(Long80114648 *)(actor + 0x34) = *(Long80114648 *)(actor + 0x1C);
        *(Short80114648 *)(actor + 0x5C) = *(Short80114648 *)(actor + 0x54);
        if (actor[8] == 2 && actor[0xA4] == 0x17) {
            actor[0x10C] = 0xC;
        }
        if (*(s8 *)(actor + 0xA7) == -1) {
            if (actor[0xC] == 0) {
                actor[9] = 0;
                actor[8]++;
            } else {
                actor[0xC]--;
            }
        }
        Obj_anim_step((UpdateActor *)actor);
    }
    Shadow_queue_obj((UpdateActor *)actor, 0x30, 0x200, 0);
}

/* Mode 8: starts the animation listed for this mode and loops it. */
void Actor2D_v0_anim_loop(UpdateActor *actor) {
    if (actor->step == 0) {
        u8 *entry = Actor2D_v0_anim_tbl[actor->routine];

        Obj_anim_set(actor, entry[0], entry[1]);
        actor->step++;
    } else {
        actor->prevPos = actor->pos;
        actor->prevFixed = actor->fixed;
        actor->prevRot = actor->rot;
        Obj_anim_step(actor);
    }
    Shadow_queue_obj(actor, 0x30, 0x200, 0);
}

typedef struct { u8 key, pad; s16 value; } Cue_80114880;
extern Cue_80114880 Actor2D_v0_mesh_cue_tbl[];
extern s32 Scene_cue_time;

/* Switches the mesh of part 1 (byte 0xFC) between 0xB and 1 every 4 frames, during the spans that a
   list of scene times turns on and off; outside them it stays 0xB. */
M2C_UNK Actor2D_v0_mesh_swap(void *arg) {
    u8 *actor = arg;

    s8 index = actor[0xD];
    Cue_80114880 *cue = &Actor2D_v0_mesh_cue_tbl[index];

    if (cue->key != 0xFF && Scene_part == cue->key && Scene_cue_time == cue->value) {
        actor[0xD] = index + 1;
        actor[0xF] = 0;
        actor[0xE] = *(s8 *)(actor + 0xE) == 0;
    }
    if (*(s8 *)(actor + 0xE) != 0) {
        if (*(s8 *)(actor + 0xF) == 0) {
            actor[0xFC] = actor[0xFC] == 0xB ? 1 : 0xB;
        }
        actor[0xF] = (actor[0xF] + 1) & 3;
    } else {
        actor[0xFC] = 0xB;
        actor[0xF] = 0;
    }
}

/* Entry: runs the mode routine. */
void Actor2E_main(u8 *obj) {
    Actor2E_mode_tbl[obj[0x8]](obj);
}

#include "stage_w11_vec114.h"
extern u8 D_800B5558[];
s16 Vec_pitch_step(void *, void *, s32, s32);
void Obj_model_build_rot(u8 *);
void ApplyMatrix(void *, void *, void *);

/* Mode 0: turns toward a point of the player's first part, saves where it starts, and takes the
   direction of travel from its matrix; this is the head of something that shoots out in a line. */
void Actor2E_init(u8 *actor) {
    SVec_80114988 axis;
    LVec_80114988 unused;
    LVec_80114988 out;

    actor[0] |= 6;
    Obj_model_set((s32)actor, 0);
    *(s32 *)(actor + 0x78) = 0;
    *(s32 *)(actor + 0x10) = 0;
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x42100200;
    *(s32 *)(actor + 0x78) = 0;
    *(s32 *)(actor + 0x10) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(u16 *)(actor + 0x56) &= 0xFFF;
    *(u16 *)(actor + 0x54) &= 0xFFF;
    *(u16 *)(actor + 0x56) += Vec_turn_step(actor + 0x14, D_800B5558, *(s16 *)(actor + 0x56), 0x200);
    *(u16 *)(actor + 0x54) += Vec_pitch_step(actor + 0x14, D_800B5558, 0xC00, 0x400);
    *(SVec_80114988 *)(actor + 0x2C8) = *(SVec_80114988 *)(actor + 0x14);
    *(s32 *)(actor + 0x2D8) = 0;
    *(s32 *)(actor + 0x2DC) = 0;
    *(s32 *)(actor + 0x2D0) = 0;
    *(s32 *)(actor + 0x2D4) = 0;
    actor[0xB] = 0;
    actor[8]++;
    Obj_anim_set_pose(actor, 0, 0);
    Obj_model_build_rot(actor);
    axis.x = 0;
    axis.y = 0;
    axis.z = -0x1000;
    ApplyMatrix(actor + 0x160, &axis, &out);
    VectorNormalS(&out, actor + 0x44);
}

/* Moves the object on to the next mode. */
void Actor2E_play(void *obj) {
    M2C_FIELD(obj, u8 *, 8) = (u8) (M2C_FIELD(obj, u8 *, 8) + 1);
}

M2C_UNK Sound_call2(M2C_UNK, void *);

/* Mode 2: launch sound, on to mode 3. */
void Actor2E_launch(void *actor) {
    M2C_FIELD(actor, u8 *, 8) = (u8) (M2C_FIELD(actor, u8 *, 8) + 1);
    Sound_call2(0xFF, actor + 0x14);
}

#include "stage_pose_114b30.h"
s32 Actor2E_hit_check(u8 *actor);
M2C_UNK Sound_voice_off(M2C_UNK);
void Actor2E_hit_add(void *arg0);
void Actor2E_segment_spawn(u8 *actor, s32 kind);

/* Mode 3, extends: one more step of 100 a frame from the start, leaving a segment behind each time.
   A hit or the map stops it (mode 5); after 20 steps it goes to mode 4 and waits 15 frames. */
void Actor2E_extend(u8 *actor) {
    s16 *pos;
    s32 reach;

    *(ShortPos114B30 *)(actor + 0x2C) = *(ShortPos114B30 *)(actor + 0x14);
    Actor2E_segment_spawn(actor, actor[0xB]);
    actor[0xB]++;
    reach = actor[0xB] * 100;
    *(s16 *)(actor + 0x14) = *(u16 *)(actor + 0x2C8) + ((*(s16 *)(actor + 0x44) * reach) >> 12);
    *(s16 *)(actor + 0x16) = *(u16 *)(actor + 0x2CA) + ((*(s16 *)(actor + 0x46) * reach) >> 12);
    *(s16 *)(actor + 0x18) = *(u16 *)(actor + 0x2CC) + ((*(s16 *)(actor + 0x48) * reach) >> 12);
    Obj_anim_step_pose(actor);
    Obj_model_build_rot(actor);
    pos = (s16 *)(actor + 0x14);
    if (Actor2E_hit_check(actor)) {
        Sound_voice_off(0x12);
        Sound_call2(0x140, pos);
        *(ShortPos114B30 *)(actor + 0x2C) = *(ShortPos114B30 *)(actor + 0x14);
        actor[8] += 2;
        Obj_anim_set_pose(actor, 2, 0);
        Obj_model_build_rot(actor);
        actor[0xB] *= 2;
    } else {
        if (actor[0xB] >= 0x14) {
            Sound_voice_off(0x12);
            actor[8]++;
            Obj_anim_set_pose(actor, 1, 0);
            Obj_model_build_rot(actor);
            actor[0xA] = 0xF;
        }
        Actor2E_hit_add(actor);
        *(s32 *)(actor + 0x2DC) = actor[0xB] * 2;
    }
}

/* Mode 4: at full length, waits for the animation to end and 15 frames more, then goes to mode 5. */
void Actor2E_hold(u8 *actor) {
    typedef struct { s16 x, y, z, pad; } SVec80114CFC;
    void Actor2E_hit_add(void *arg0);

    if (*(s8 *)(actor + 0xA7) < 0 && --actor[0xA] == 0) {
        Sound_call2(0x140, actor + 0x14);
        *(SVec80114CFC *)(actor + 0x2C) = *(SVec80114CFC *)(actor + 0x14);
        actor[8]++;
        Obj_anim_set_pose(actor, 2, 0);
        Obj_model_build_rot(actor);
        actor[0xB] <<= 1;
    } else {
        Obj_anim_step_pose(actor);
        Obj_model_build_rot(actor);
        Actor2E_hit_add(actor);
    }
}

#include "stage_vec_80114dc4.h"

/* Mode 5, pulls back: once the animation has ended, moves 50 back toward the start each frame and
   drops a segment every other frame; then mode 6. */
void Actor2E_retract(u8 *actor) {
    u8 *work = actor + 0x2C8;

    if (*(s8 *)(actor + 0xA7) < 0) {
        s32 reach;

        *(Vec80114DC4 *)(actor + 0x2C) = *(Vec80114DC4 *)(actor + 0x14);
        Actor2E_segment_release(actor, actor[0xB] >> 1);
        actor[0xB]--;
        reach = actor[0xB] * 50;
        *(s16 *)(actor + 0x14) = *(u16 *)(actor + 0x2C8) + ((*(s16 *)(actor + 0x44) * reach) >> 12);
        *(s16 *)(actor + 0x16) = *(u16 *)(actor + 0x2CA) + ((*(s16 *)(actor + 0x46) * reach) >> 12);
        *(s16 *)(actor + 0x18) = *(u16 *)(actor + 0x2CC) + ((*(s16 *)(actor + 0x48) * reach) >> 12);
        if (actor[0xB] == 0) {
            actor[8]++;
        }
    }
    *(s32 *)(work + 0x14) = actor[0xB];
    Obj_anim_step_pose(actor);
    Obj_model_build_rot(actor);
}

M2C_UNK Sound_voice_off(M2C_UNK);
M2C_UNK Actor_free();

/* Mode 6: sets byte 0xC, frees the actor and stops sound voice 0x12. */
void Actor2E_free(void *actor) {
    M2C_FIELD(actor, s8 *, 0xC) = 1;
    Actor_free();
    Sound_voice_off(0x12);
}

s32 Obj_map_hit_check();
/* True if the head hit something: the top byte of its hit words is set, or the map test finds a hit. */
s32 Actor2E_hit_check(u8 *actor) {
    if (!(*(s32 *)(actor + 0x2D0) & 0xFF000000)) { return Obj_map_hit_check(actor) != 0; } return 1;
}

M2C_UNK Hit_sphere_add(void *, M2C_UNK, M2C_UNK, M2C_UNK, s32, s32, s32, s32, s32);

/* Adds the head's hit sphere (radius 0x20, at joint 4) and clears the hit words. */
void Actor2E_hit_add(void *actor) {
    Hit_sphere_add(actor + 0x1A0, 0x20, 0, 0xA000, (s32) M2C_FIELD(actor, u8 *, 1), actor + 0x2D0, 0x64000010, 0, 0);
    M2C_FIELD(actor, s32 *, 0x2D0) = 0;
}

#include "stage_vec_114fa8.h"
u8 *Shot_alloc();

/* Spawns segment number `index` (shot kind 0x16) where the head is now and marks it in the mask of
   live segments. */
void Actor2E_segment_spawn(u8 *actor, s32 index) {
    u8 *segment = Shot_alloc();

    if (segment != 0) {
        segment[0] = 1;
        segment[2] = 0x16;
        segment[3] = index;
        *(u8 **)(segment + 0xB8) = actor;
        *(SVec114FA8 *)(segment + 0xAC) = *(SVec114FA8 *)(actor + 0x14);
        *(SVec114FA8 *)(segment + 0x54) = *(SVec114FA8 *)(actor + 0x54);
        *(u32 *)(segment + 0xB4) = 0x808080;
        *(u32 *)(actor + 0x2D8) |= 1 << index;
    }
}

/* Takes segment number `index` out of the mask; the segment frees itself when its bit is gone. */
void Actor2E_segment_release(void *actor, s32 index) {
    M2C_FIELD(actor, s32 *, 0x2D8) = (s32) (M2C_FIELD(actor, s32 *, 0x2D8) & ~(1 << index));
}

extern s32 (*Actor2F_mode_tbl[])();

/* Entry: queues the shadow, runs the mode (byte 8), and every third frame moves the mesh number of
   part 1 (byte 0xFC) on through 1 to 4. */
void Actor2F_main(UpdateActor *actor) {
    u8 tick;
    u8 frame;

    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x30, 0x100, 0);
    }
    Actor2F_mode_tbl[actor->routine](actor);
    tick = actor->padE[0] + 1;
    actor->padE[0] = tick;
    if ((s8) tick >= 3) {
        actor->padE[0] = 0;
        frame = actor->padAE[0x4E] + 1;
        actor->padAE[0x4E] = frame;
        if ((u32) (frame & 0xFF) >= 5U) {
            actor->padAE[0x4E] = 1;
        }
    }
}

/* Mode 0: model and scale, no speeds, animation 0x10; on to mode 1, or straight to mode 6 if byte
   0xC is 0xFF. */
void Actor2F_init(u8 *actor) {
    actor[0] |= 6;
    Obj_model_set((s32)actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(u16 *)(actor + 0x15E) = 0x4210;
    *(s32 *)(actor + 0x78) = 0;
    *(s32 *)(actor + 0x10) = 0;
    *(s16 *)(actor + 0x44) = 0;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x48) = 0;
    *(s16 *)(actor + 0x4C) = 0;
    *(s16 *)(actor + 0x4E) = 0;
    *(s16 *)(actor + 0x50) = 0;
    Obj_anim_set(actor, 0x10, 0);
    if (actor[0xC] != 0xFF) {
        actor[8]++;
    } else {
        *(s32 *)(actor + 8) = 0;
        actor[8] = 6;
    }
    *(s32 *)(actor + 0xC) = 0;
}

M2C_UNK Obj_move_by_heading(UpdateActor *, M2C_UNK, M2C_UNK, M2C_UNK);

/* Mode 1: flies forward at 0x61 for 46 frames, then goes to mode 2. */
void Actor2F_play(UpdateActor *actor) {
    u8 frames;

    Obj_anim_step(actor);
    Obj_move_by_heading(actor, 0x61, 0, 0);
    frames = actor->padE[1];
    actor->padE[1] = frames + 1;
    if ((s8) frames == 0x2D) {
        actor->routine += 1;
    }
}

/* Only advances the animation. */
void Actor2F_mode2(UpdateActor *actor) {
    Obj_anim_step(actor);
}

/* Mode 3: rises 0x40 a frame. */
void Actor2F_rise(u8 *actor) {
    *(s32 *)(actor + 0x20) += 0xFFC00000;
    Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
    Obj_anim_step((UpdateActor *)actor);
}

extern u8 *Scene_actors;
void Vec_fixed_to_short(void *, void *);

/* Mode 4: stays 0x260 under the actor in scene slot 0. */
void Actor2F_hang(UpdateActor *actor)
{
    UpdateActor *target = (UpdateActor *)Scene_actors;

    actor->pos = target->pos;
    actor->fixed.x = target->fixed.x;
    actor->fixed.y = target->fixed.y + 0x2600000;
    actor->fixed.z = target->fixed.z;
    Vec_fixed_to_short(&actor->fixed, &actor->pos);
    Obj_anim_step(actor);
}

/* Mode 5: keeps the X and Z of the actor in scene slot 0, shaking 8 to either side in X; its own
   height stays. */
void Actor2F_follow_shake(u8 *actor) {
    u8 *leader = Scene_actors;

    *(s32 *)(actor + 0x1C) = *(s32 *)(leader + 0x1C);
    *(s32 *)(actor + 0x24) = *(s32 *)(leader + 0x24);
    actor[0xF] ^= 1;
    if (actor[0xF] & 1) {
        *(s32 *)(actor + 0x1C) += -0x80000;
    } else {
        *(s32 *)(actor + 0x1C) += 0x80000;
    }
    Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
    Obj_anim_step((UpdateActor *)actor);
}

s32 Obj_map_collide();

/* Mode 6: hops up and lands three times with a sound, each time pulled down twice as hard, and stops at
   the third landing; after 30 frames it sets story flags 0x640 and 0x51. */
void Actor2F_bounce(u8 *actor) {
    u8 step = actor[9];

    switch (step) {
    case 0:
        actor[9] = step + 1;
        actor[0xA] = 0x1E;
        actor[0xB] = 3;
        *(s16 *)(actor + 0x46) = -0x40;
        *(s16 *)(actor + 0x44) = 0;
        *(s16 *)(actor + 0x4E) = 2;
    case 1:
        Obj_move_by_heading((UpdateActor *)actor, (s16)(*(u16 *)(actor + 0x44) << 4),
                      (s16)(*(u16 *)(actor + 0x46) << 4), 0);
        *(u16 *)(actor + 0x46) += *(u16 *)(actor + 0x4E);
        if (Obj_map_collide(actor) & 0x1000) {
            Sound_call2(0x155, actor + 0x14);
            *(s16 *)(actor + 0x46) = -0x40;
            *(u16 *)(actor + 0x4E) <<= 1;
            actor[0xB]--;
            if (actor[0xB] == 0) {
                actor[9]++;
            }
        }
        if (actor[0xA] == 0) {
            Sce_flag_on(0x640);
            Sce_flag_on(0x51);
            actor[0xA]++;
        } else {
            actor[0xA]--;
        }
        break;
    case 2:
        break;
    }
    Obj_anim_step((UpdateActor *)actor);
}

extern s32 (*Actor32_r1_mode_tbl[])();

/* Entry: sets the colour and runs the mode (byte 8). */
void Actor32_r1_main(void *actor) {
    M2C_FIELD(actor, s16 *, 0x15E) = 0x4210;
    Actor32_r1_mode_tbl[M2C_FIELD(actor, u8 *, 8)]();
}

/* Mode 0: model and scale, facing 0xC00, the starting speeds and their changes; on to mode 1. */
void Actor32_r1_init(u8 *actor) {
    actor[0] |= 2;
    Obj_model_set((s32)actor, 0);
    *(s16 *)(actor + 0x56) = 0xC00;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x44) = 0x1640;
    *(s16 *)(actor + 0x46) = -0x10B0;
    *(s16 *)(actor + 0x4C) = -0x40;
    *(s32 *)(actor + 0x78) = 0;
    *(s32 *)(actor + 0x10) = 0;
    *(s32 *)(actor + 0x158) = 0x2000200;
    *(s16 *)(actor + 0x48) = 0;
    *(s16 *)(actor + 0x4E) = 0x30;
    *(s16 *)(actor + 0x50) = 0;
    Obj_anim_set(actor, 0, 0);
    actor[8]++;
}

/* Only advances the animation. */
void Actor32_r1_play(void *actor) {
    Obj_anim_step(actor);
}

/* Mode 2, arrives: flies forward and down, slowing. The speeds and changes set in mode 0 bring both the
   forward speed and the speed at 0x46 (up when positive) to 0 after 89 frames. */
void Actor32_r1_arrive(u8 *actor) {
    Obj_move_by_heading((UpdateActor *)actor, *(s16 *)(actor + 0x44), 0, 0);
    *(s32 *)(actor + 0x20) -= *(s16 *)(actor + 0x46) << 12;
    *(s16 *)(actor + 0x16) = *(s32 *)(actor + 0x20) >> 16;
    *(u16 *)(actor + 0x44) += *(u16 *)(actor + 0x4C);
    *(u16 *)(actor + 0x46) += *(u16 *)(actor + 0x4E);
    *(u16 *)(actor + 0x48) += *(u16 *)(actor + 0x50);
    Obj_anim_step((UpdateActor *)actor);
}

/* Mode 3: sets the change of the speed at 0x44 to -0x40 and goes to mode 4. */
void Actor32_r1_leave_start(UpdateActor *actor) {
    M2C_FIELD(actor, s16 *, 0x4C) = -0x40;
    actor->routine = 4;
    Obj_anim_step(actor);
}

extern u8 *D_800C4C70;

/* Mode 4, leaves: the speed at 0x44 runs below 0 and is used negated, so the actor flies forward faster
   and faster, and up by the speed at 0x46. Carries the actor in scene slot 1 0x260 below itself. */
void Actor32_r1_leave(u8 *actor) {
    u8 *load;

    *(s16 *)(actor + 0x44) += *(u16 *)(actor + 0x4C);
    *(s16 *)(actor + 0x46) += *(u16 *)(actor + 0x4E);
    *(s16 *)(actor + 0x48) += *(u16 *)(actor + 0x50);
    Obj_move_by_heading((UpdateActor *)actor, (s16)-*(u16 *)(actor + 0x44), 0, 0);
    *(s32 *)(actor + 0x20) -= *(s16 *)(actor + 0x46) << 12;
    *(s16 *)(actor + 0x16) = *(s32 *)(actor + 0x20) >> 16;
    Obj_anim_step((UpdateActor *)actor);
    load = D_800C4C70;
    *(s32 *)(load + 0x1C) = *(s32 *)(actor + 0x1C);
    *(s32 *)(load + 0x20) = *(s32 *)(actor + 0x20) + 0x02600000;
    *(s32 *)(load + 0x24) = *(s32 *)(actor + 0x24);
    Vec_fixed_to_short(load + 0x1C, load + 0x14);
}

/* Runs the routine for the variant byte. */
void Actor3F_main(u8 *obj) {
    D_80125568[obj[0x3]](obj);
}

/* Variant 0: sets up on the first frame (facing 0x8C0, animation 3), then animates while the mesh
   number of part 1 (byte 0xFC) switches between 1 and 0xB every 4 frames of the scene cue. */
void Actor3F_v0_run(u8 *actor) {
    typedef struct { s16 x, y, z, pad; } SVec801157A0;
    typedef struct { s32 x, y, z, pad; } Vec801157A0;

    if (actor[8] == 0) {
        actor[0] |= 2;
        Obj_model_set((s32)actor, 0);
        *(s32 *)(actor + 0x158) = 0x4000400;
        *(s32 *)(actor + 0x15C) = 0x400;
        *(s16 *)(actor + 0x15E) = 0x4210;
        *(s16 *)(actor + 0x56) = 0x8C0;
        Obj_anim_set(actor, 3, 0);
        actor[8]++;
    }
    if ((Scene_cue_time & 7) < 4) {
        actor[0xFC] = 1;
    } else {
        actor[0xFC] = 0xB;
    }
    *(SVec801157A0 *)(actor + 0x2C) = *(SVec801157A0 *)(actor + 0x14);
    *(Vec801157A0 *)(actor + 0x34) = *(Vec801157A0 *)(actor + 0x1C);
    *(SVec801157A0 *)(actor + 0x5C) = *(SVec801157A0 *)(actor + 0x54);
    Obj_anim_step((UpdateActor *)actor);
}

/* Actor update: applies the sprite flag, runs the state routine, then sets the move mode from step. */
extern s32 (*Actor42_r1_mode_tbl[])();

/* Entry: draws the shadow, runs the mode routine and queues the actor for the test against solid objects (entry
   kind 3 when byte 9 is not 0, else 1). */
void Actor42_r1_main(UpdateActor *actor) {
    actor->x15E = 0x4210;
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 0x30, 0x200, 0);
    }
    Actor42_r1_mode_tbl[actor->routine](actor);
    if (actor->step != 0) {
        Obj_solid_add(actor, 3, -1, 0);
    } else {
        Obj_solid_add(actor, 1, -1, 0);
    }
}

/* Mode 0: loads the model, clears the speeds, copies the present pose to the last pose, starts the
   animation numbered at byte 0xE and goes to mode 1. */
void Actor42_r1_init(UpdateActor *actor) {
    actor->flags |= 2;
    Obj_model_set((s32)actor, 0);
    *(s32 *)((u8 *)actor + 0x158) = 0x02000200;
    *(s32 *)((u8 *)actor + 0x15C) = 0x200;
    actor->rot.x = 0;
    actor->rot.z = 0;
    *(s32 *)((u8 *)actor + 0x78) = 0;
    *(s32 *)((u8 *)actor + 0x10) = 0;
    actor->forward = 0;
    actor->rise = 0;
    actor->fixed.x = actor->pos.x << 16;
    actor->fixed.y = actor->pos.y << 16;
    actor->fixed.z = actor->pos.z << 16;
    actor->prevPos.y = actor->pos.y;
    actor->prevPos.z = actor->pos.z;
    actor->prevRot.x = actor->rot.x;
    actor->prevRot.y = actor->rot.y;
    actor->prevRot.z = actor->rot.z;
    actor->prevFixed.x = actor->fixed.x;
    actor->prevFixed.y = actor->fixed.y;
    actor->prevFixed.z = actor->fixed.z;
    actor->prevPos.x = actor->pos.x;
    actor->x15E = 0x4210;
    *(s16 *)((u8 *)actor + 0x48) = 0;
    *(s16 *)((u8 *)actor + 0x4C) = 0;
    *(s16 *)((u8 *)actor + 0x4E) = 0;
    *(s16 *)((u8 *)actor + 0x50) = 0;
    actor->step = 0;
    Obj_anim_set(actor, *(s8 *)((u8 *)actor + 0xE), 0);
    actor->options = 0;
    actor->routine++;
}

/* Mode 2: moves forward at the actor's speed and animates, or starts the animation in byte 0xE when
   byte 0xD asks for it. */
void Actor42_r1_play(UpdateActor *actor) {
    Obj_move_by_heading(actor, actor->forward, 0, 0);
    if (M2C_FIELD(actor, s8 *, 0xD) == 0) {
        Obj_anim_step(actor);
        return;
    }
    Obj_anim_set(actor, M2C_FIELD(actor, s8 *, 0xE), 0);
    M2C_FIELD(actor, s8 *, 0xD) = 0;
}

extern void (*Actor4E_mode_tbl[])(AnimActor *);

/* Frame routine of actor kind 0x4E: keeps last frame's positions and angles, runs the
 * routine of its mode, draws the shadow and steps the animation. The first frame only
 * counts itself and does not animate. */
void Actor4E_main(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    Actor4E_mode_tbl[actor->routine](actor);
    if (actor->flags & 2) {
        Shadow_queue_obj((UpdateActor *)actor, 0xC, 0x200, 0);
    }
    if (actor->xB != 0) {
        Obj_anim_step((UpdateActor *)actor);
    } else {
        actor->xB++;
    }
}

#include "stage_st03_vec.h"

void Obj_anim_set();

/* Init: 100 above the floor, keeps that start point at 0x364, forward speed 0x10, random turn rate
 * (-8 to 7) and a random time (1 to 127 frames) to wander. */
void Actor4E_init(u8 *actor) {
    s32 startY;

    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x56) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s16 *)(actor + 0x64) = 0x80;
    actor[0] |= 2;
    *(s16 *)(actor + 0x66) = (rand() & 0xF) - 8;
    Obj_model_set((s32)actor, 0);
    *(s32 *)(actor + 0x158) = 0x01800180;
    *(s32 *)(actor + 0x15C) = 0x180;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s32 *)(actor + 0x78) = 0;
    startY = Obj_ground_height_get(actor) - 0x64;
    *(s16 *)(actor + 0x16) = startY;
    *(s32 *)(actor + 0x20) = startY << 16;
    *(VecSt03 *)(actor + 0x364) = *(VecSt03 *)(actor + 0x14);
    *(s16 *)(actor + 0x6E) = 0;
    *(s16 *)(actor + 0xB0) = 0;
    *(s16 *)(actor + 0xB2) = 0;
    *(s16 *)(actor + 0x44) = 0x10;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x48) = 0;
    *(s16 *)(actor + 0x34C) = (rand() & 0x7F) | 1;
    Obj_anim_set(actor, 0, 0);
    actor[8] = 1;
    actor[0xB] = 0;
}

void Actor4E_hover_move(SpinningActor *actor);

/* Wander: turns by the turn rate and moves; when the time runs out it goes to mode 3. */
void Actor4E_play(SpinningActor *actor) {
    actor->angle = (actor->angle + actor->turnRate) & 0xFFF;
    if (--actor->timer == 0) {
        actor->routine = 3;
        actor->step = 0;
    }
    Actor4E_hover_move(actor);
}

/* Return toward the start position (0x364). Goes back to play at once if the actor is
 * closer to it than byte 0xD allows (in units of 0x80) or that byte is 0; else turns
 * toward it until within 0x100. It flies on all the while. */
void Actor4E_return(u8 *work) {
    u8 *pos = work + 0x14;
    u8 *home = work + 0x364;

    M2C_FIELD(work, u32 *, 0x350) = Vec_distance((void *)pos, (void *)home) >> 7;
    switch (work[9]) {
    case 0:
        if (M2C_FIELD(work, u32 *, 0x350) < M2C_FIELD(work, s8 *, 0xD) || M2C_FIELD(work, s8 *, 0xD) == 0) {
            goto arrive;
        }
        work[9]++;
        break;
    case 1:
        M2C_FIELD(work, s16 *, 0x56) = (M2C_FIELD(work, u16 *, 0x56) + Vec_turn_step(pos, home, M2C_FIELD(work, s16 *, 0x56), M2C_FIELD(work, s16 *, 0x64))) & 0xFFF;
        if (M2C_FIELD(work, u32 *, 0x350) < 2) {
arrive:
            Actor4E_wander_set((void *)work);
            work[8] = 1;
            work[9] = 0;
        }
        break;
    }
    Actor4E_hover_move((void *)work);
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor4E_free alone has 144
 * copies in 33 level files -- so the C here is written to be copy-pasted.
 *
 * Notes that cost iterations, keep them:
 *  - PosXYZ being 2-aligned is load-bearing: it is what makes `w->pos =
 *    w->homePos` compile to the lwl/lwr + swl/swr pair instead of lw/sw.
 *  - lh vs lhu here is NOT a signedness signal on the field. Every 16-bit field
 *    below is s16; cc1-27 emits lhu when the value is only consumed by
 *    truncating arithmetic and lh when the full value matters. `angle` appears
 *    as both.
 *  - A 16-bit field tested after arithmetic emits `sll 16` when s16 and
 *    `andi 0xffff` when u16 (func_801083DC).
 *
 * Mirror of this file lives at src/ST03B/... (identical code chunk). Keep in sync.
 */

/* A second object genus in this cluster: actor/NPC handlers that talk to the
 * player. Kept as its own typedef because its 0x14 block is three u16 world
 * coords (not WORK's PosXYZ) and its 0x56 angle is u16 (not s16) -- and
 * signedness here is load-bearing, so merging the two would break both. */

/* Aggregate spelling is load-bearing: as a scalar, GCC 2.7 proves it cannot
 * alias a struct store and hoists the load above it. See LESSONS. */

/* Mode 2: gives the actor's slot back. */
void Actor4E_free(void) {
    Actor_free();
}

s32 Map_outside_check();

typedef struct {
    u8 pad0[0x14];
    s16 x, y, z, pad1A;
    u8 pad1C[0x28];
    s16 speed, rise;
} Actor_80115E04;

/* One frame of flight: moves, frees the actor outside the map, adds a bob from an 8-step table to the
 * height, and turns it back up or down at 0x64 and 0x190 above the floor. */
void Actor4E_hover_move(SpinningActor *obj) {
    extern u16 Actor4E_bob_tbl[];
#define actor ((Actor_80115E04 *)obj)
    s16 ground;
    u16 bob;

    ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed, actor->rise, 0);
    if (((s32 (*)(void *))Map_outside_check)(&actor->x) != 0) {
        ((void (*)(void *))Actor_free)(actor);
        return;
    }
    ground = ((s32 (*)(void *))Obj_ground_height_get)(actor);
    bob = Actor4E_bob_tbl[*(u16 *)0x1F800002 & 7];
    if (ground - 0x64 < actor->y) {
        actor->y = ground - 0x64 + bob;
        actor->rise = -0x10;
    } else {
        s32 ceiling;

        do {
            ceiling = ground - 0x190;
        } while (0);
        if (actor->y < ceiling) {
            actor->y = ground - 0x190 + bob;
            actor->rise = 0x10;
        } else {
            actor->y += bob;
        }
    }
}
#undef actor

#undef actor

/* Picks the next wander: 1 to 127 frames (0x34C), vertical speed 8 to 23 (0x46, down) and turn rate
 * -8 to 7 (0x66). */
void Actor4E_wander_set(BOSS_WORK *actor) {
    actor->wobble = (rand() & 0x7F) | 1;
    actor->pitch = (rand() & 0xF) + 8;
    actor->targetPitch = (rand() & 0xF) - 8;
}

extern void (*Big_actor0B_act_tbl[])(u8 *);

/* Runs the action (byte 9), steps the animation unless byte 0xD is set, then steps the two face
 * tracks kept at 0x4E0. */
void Big_actor0B_main(u8 *actor) {
    WideFaceAnim *face = (WideFaceAnim *)(actor + 0x4E0);

    Big_actor0B_act_tbl[actor[9]](actor);
    if (*(s8 *)(actor + 0xD) == 0) {
        Obj_anim_step((UpdateActor *)actor);
    }
    Big_actor0B_face_step(actor, face);
}

void Big_actor0B_face_set(s32 unused, ChannelPair *channels, s32 index);

/* Action 0: sets up the model, animation 1 and face script 0, scales the model, holds the animation
 * (byte 0xD) and goes to action 1. */
void Big_actor0B_act_init(u8 *actor) {
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s16 *)(actor + 0x18) = -0x32;
    actor[0] |= 2;
    Obj_model_set((s32)actor, 0);
    Obj_anim_set(actor, 1, 0);
    Big_actor0B_face_set((s32)actor, (ChannelPair *)(actor + 0x4E0), 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x42100200;
    actor[9] = 1;
    actor[0xD]++;
    actor[0xA]++;
}

/* Action 1: once, animation 1 with face script 0 and 0x14 in byte 0x10C. */
void Big_actor0B_act1(u8 *actor) {
    ChannelPair *face = (ChannelPair *)(actor + 0x4E0);

    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 1, 0);
        Big_actor0B_face_set((s32)actor, face, 0);
        actor[0x10C] = 0x14;
        actor[0xA]++;
    }
}

/* Action 2: once, animation 1 with face script 1. */
void Big_actor0B_act2(void *actor) {
    u8 *face;

    face = (u8 *)actor + 0x4E0;
    if (*((u8 *)actor + 0xA) == 0) {
        Obj_anim_set(actor, 1, 0);
        Big_actor0B_face_set((s32)actor, (void *)face, 1);
        *((u8 *)actor + 0xA) = *((u8 *)actor + 0xA) + 1;
    }
}

void Big_actor0B_face_set();

/* Action 3: animation 2 with face script 2; then changes the face script at set frames of the scene
 * cue (3, 4 and 5). */
void Big_actor0B_act3(u8 *actor) {
    u8 *face = actor + 0x4E0;

    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 2, 0);
        actor[0x10C] = 5;
        Big_actor0B_face_set(actor, face, 2);
        actor[0xA]++;
    }
    switch (Scene_cue_time) {
    case 0x78:
        Big_actor0B_face_set(actor, face, 4);
        break;
    case 0xF0:
        Big_actor0B_face_set(actor, face, 5);
        break;
    case 0x73:
    case 0x91:
    case 0x172:
        Big_actor0B_face_set(actor, face, 3);
        break;
    }
}

extern s32 Scene_cue_time;

/* Action 4: animation 3 with face script 6; script 7 at cue frame 0x23A. */
void Big_actor0B_act4(void *actor) {
    ChannelPair *face;

    face = actor + 0x4E0;
    if (M2C_FIELD(actor, u8 *, 0xA) == 0) {
        Obj_anim_set(actor, 3, 0);
        Big_actor0B_face_set((s32) actor, face, 6);
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
    if (Scene_cue_time == 0x23A) {
        Big_actor0B_face_set((s32) actor, face, 7);
    }
}

/* Action 5: once, animation 4 with face script 8, and adds 1 to byte 0xD (the animation hold). */
void Big_actor0B_act5(u8 *actor) {
    u8 *face = actor + 0x4E0;

    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 4, 0);
        ((void (*)(u8 *, u8 *, s32))Big_actor0B_face_set)(actor, face, 8);
        actor[0xD]++;
        actor[0xA]++;
    }
}

/* Action 6: animation 5 with face script 9; script 0xA at cue frame 0x1E. */
void Big_actor0B_act6(void *actor) {
    ChannelPair *face;

    face = actor + 0x4E0;
    if (M2C_FIELD(actor, u8 *, 0xA) == 0) {
        Obj_anim_set(actor, 5, 0);
        M2C_FIELD(actor, s8 *, 0x118) = 0x16;
        Big_actor0B_face_set((s32) actor, face, 9);
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
    if (Scene_cue_time == 0x1E) {
        Big_actor0B_face_set((s32) actor, face, 0xA);
    }
}

/* Action 7: animation 6 with face script 0xB; script 0 at cue frame 0xF2. */
void Big_actor0B_act7(void *actor) {
    ChannelPair *face;

    face = actor + 0x4E0;
    if (M2C_FIELD(actor, u8 *, 0xA) == 0) {
        Obj_anim_set(actor, 6, 0);
        M2C_FIELD(actor, s8 *, 0x118) = 0x15;
        Big_actor0B_face_set((s32) actor, face, 0xB);
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
    if (Scene_cue_time == 0xF2) {
        Big_actor0B_face_set((s32) actor, face, 0);
    }
}

/* Action 8: once, puts the actor at a fixed point and starts face script 0xC. */
void Big_actor0B_act8(u8 *actor) {
    u8 *face = actor + 0x4E0;

    if (actor[0xA] == 0) {
        *(s16 *)(actor + 0x14) = -0x39;
        *(s16 *)(actor + 0x16) = 0x1D;
        *(s16 *)(actor + 0x18) = -0x352;
        Big_actor0B_face_set(actor, face, 0xC);
        actor[0xA]++;
    }
}

/* Action 9: puts the actor at a fixed point, animation 7 with face script 0xD; script 0xE at cue frame 0x78. */
void Big_actor0B_act9(void *actor) {
    ChannelPair *face;

    face = actor + 0x4E0;
    if (M2C_FIELD(actor, u8 *, 0xA) == 0) {
        M2C_FIELD(actor, s16 *, 0x14) = 0;
        M2C_FIELD(actor, s16 *, 0x16) = 0;
        M2C_FIELD(actor, s16 *, 0x18) = -0x32;
        Obj_anim_set(actor, 7, 0);
        Big_actor0B_face_set((s32) actor, face, 0xD);
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
    if (Scene_cue_time == 0x78) {
        Big_actor0B_face_set((s32) actor, face, 0xE);
    }
}

/* Action 10: once, animation 8 and 8 in byte 0x118. */
void Big_actor0B_act10(void *actor) {
    if (M2C_FIELD(actor, u8 *, 0xA) == 0) {
        Obj_anim_set(actor, 8, 0);
        M2C_FIELD(actor, s8 *, 0x118) = 8;
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
}

/* Action 11: animation 9 with face script 0xF; adds 1 to byte 0xD at cue frame 0x4B; script 0x11 at 0x5C. */
void Big_actor0B_act11(void *actor) {
    ChannelPair *face;

    face = actor + 0x4E0;
    if (M2C_FIELD(actor, u8 *, 0xA) == 0) {
        Obj_anim_set(actor, 9, 0);
        Big_actor0B_face_set((s32) actor, face, 0xF);
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
    if (Scene_cue_time == 0x4B) {
        M2C_FIELD(actor, u8 *, 0xD) = (u8) (M2C_FIELD(actor, u8 *, 0xD) + 1);
    }
    if (Scene_cue_time == 0x5C) {
        Big_actor0B_face_set((s32) actor, face, 0x11);
    }
}

extern s16 Big_actor0B_circle_angle;
s32 rcos(s32);
s32 rsin(s32);

/* Action 12: circles (radius 0x80) a fixed point, the heading turning 0x10 the other way each frame;
 * face scripts 6, then 0x13 and 7 at set cue frames. */
void Big_actor0B_act_circle(u8 *actor)
{
    u8 *face = actor + 0x4E0;

    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 0xA, 0);
        Big_actor0B_face_set(actor, face, 6);
        Big_actor0B_circle_angle = 0x400;
        *(s16 *)(actor + 0x56) = 0x400;
        actor[0xA]++;
    }
    switch (Scene_cue_time) {
    case 0x10E:
        Big_actor0B_face_set(actor, face, 0x13);
        break;
    case 0x15E:
        Big_actor0B_face_set(actor, face, 7);
        break;
    }
    if (*(s16 *)(actor + 0x56) == 0) {
        *(s16 *)(actor + 0x56) = 0xFF0;
    } else {
        *(s16 *)(actor + 0x56) -= 0x10;
    }
    if (Big_actor0B_circle_angle == 0x1000) {
        Big_actor0B_circle_angle = 0;
    } else {
        Big_actor0B_circle_angle += 0x10;
    }
    ((UpdateActor *)actor)->pos.x = ((rcos(Big_actor0B_circle_angle) << 7) >> 12) + 0x32;
    ((UpdateActor *)actor)->pos.z = ((rsin(Big_actor0B_circle_angle) << 7) >> 12) - 0xFA;
}

/* Action 13: puts the actor at a fixed point with animation 0xB and face script 0x15, and moves X
 * down by 4 each frame while the cue is under 0xA frames old. */
void Big_actor0B_act13(u8 *actor) {
    u8 *face = actor + 0x4E0;

    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 0xB, 0);
        *(s16 *)(actor + 0x14) = 0x28;
        *(s16 *)(actor + 0x18) = -0x78;
        *(s16 *)(actor + 0x16) = 0;
        *(s16 *)(actor + 0x56) = 0x400;
        Big_actor0B_face_set(actor, face, 0x15);
        actor[0xA]++;
    }
    if (Scene_cue_time < 0xA) {
        *(s16 *)(actor + 0x14) -= 4;
    }
}

/* Action 14: puts the actor at a fixed point with animation 0xC and face script 0x17; script 0x1A at
 * cue frame 0x8E and 0x17 again at 0xA5. */
void Big_actor0B_act14(u8 *actor) {
    ChannelPair *face = (ChannelPair *)(actor + 0x4E0);

    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 0xC, 0);
        *(s16 *)(actor + 0x14) = 0x14;
        *(s16 *)(actor + 0x54) = 0;
        *(s16 *)(actor + 0x56) = 0;
        *(s16 *)(actor + 0x58) = 0;
        *(s16 *)(actor + 0x16) = 0;
        *(s16 *)(actor + 0x18) = -0x46;
        Big_actor0B_face_set((s32)actor, face, 0x17);
        Obj_anim_step((UpdateActor *)actor);
        actor[0xA]++;
    }
    if (Scene_cue_time == 0x8E) {
        Big_actor0B_face_set((s32)actor, face, 0x1A);
    }
    if (Scene_cue_time == 0xA5) {
        Big_actor0B_face_set((s32)actor, face, 0x17);
    }
}

/* Action 15: once, animation 13. */
void Big_actor0B_act15(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 13, 0);
        actor[0xA]++;
    }
}

/* Action 16: once, animation 0x10 with face script 0. */
void Big_actor0B_act16(u8 *actor) {
    u8 *face = actor + 0x4E0;

    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 0x10, 0);
        Big_actor0B_face_set((s32)actor, (void *)face, 0);
        actor[0xA]++;
    }
}

/* Action 17: animation 17 with face script 0x18; adds 1 to byte 0xD at cue frame 0x23A; script 0x19 at 0x258. */
void Big_actor0B_act17(void *actor) {
    ChannelPair *face;

    face = actor + 0x4E0;
    if (M2C_FIELD(actor, u8 *, 0xA) == 0) {
        Obj_anim_set(actor, 17, 0);
        Big_actor0B_face_set((s32) actor, face, 0x18);
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
    }
    if (Scene_cue_time == 0x23a) {
        M2C_FIELD(actor, u8 *, 0xD) = (u8) (M2C_FIELD(actor, u8 *, 0xD) + 1);
    }
    if (Scene_cue_time == 0x258) {
        Big_actor0B_face_set((s32) actor, face, 0x19);
    }
}

/* Action 18: once, animation 15. */
void Big_actor0B_act18(u8 *actor) {
    if (actor[0xA] == 0) {
        Obj_anim_set(actor, 15, 0);
        actor[0xA]++;
    }
}

extern s32 Big_actor0B_face_a_tbl[];
extern s32 Big_actor0B_face_b_tbl[];

/* Starts face script pair N: rewinds both tracks and points them at entry N of the two script
 * tables. The first argument is not used. */
void Big_actor0B_face_set(s32 unused, ChannelPair *face, s32 script_no) {
    face->first.timer = 0;
    face->first.step = 0;
    face->second.timer = 0;
    face->second.step = 0;
    face->second.current = -1;
    face->first.current = -1;
    face->firstScript = Big_actor0B_face_a_tbl[script_no];
    face->secondScript = Big_actor0B_face_b_tbl[script_no];
}

s32 Uv_cell_offset(s32, s32, s32, s32);
void Model_part_uv_copy(void *, s32, s32);

/* Steps both face tracks one entry a call (0x3FFF holds; 0x7FFF goes back to the start) and, when a
 * track's picture changes, copies that cell (42 x 64; 6 a row) onto its model part. */
void Big_actor0B_face_step(u8 *actor, WideFaceAnim *face) {
    s16 next;

    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x3FFF) {
        if (next == 0x7FFF) {
            face->track[0].index = 0;
        } else {
            face->track[0].index++;
        }
    }
    face->track[0].frame = face->frames[0][face->track[0].index];
    if (face->track[0].frame != face->track[0].prevFrame) {
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x110010,
                      Uv_cell_offset(face->track[0].frame, 0x2A, 0x40, 6));
    }
    face->track[0].prevFrame = face->track[0].frame;

    next = face->frames[1][face->track[1].index + 1];
    if (next != 0x3FFF) {
        if (next == 0x7FFF) {
            face->track[1].index = 0;
        } else {
            face->track[1].index++;
        }
    }
    face->track[1].frame = face->frames[1][face->track[1].index];
    if (face->track[1].frame != face->track[1].prevFrame) {
        Model_part_uv_copy(*(void **)(actor + 0x88), 0x130012,
                      Uv_cell_offset(face->track[1].frame, 0x2A, 0x40, 6));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

#include "stage_w11_vec116.h"
extern void (*Big_actor0D_mode_tbl[])(u8 *, u8 *, u8 *);

/* Keeps the last position and angles, runs the mode, restarts the animation when byte 0xAC changed
 * and else steps it; draws a shadow while the Y coordinate is -0x7FF or more. */
void Big_actor0D_main(u8 *actor) {
    *(Vec16_80116C20 *)(actor + 0x2C) = *(Vec16_80116C20 *)(actor + 0x14);
    *(Vec32_80116C20 *)(actor + 0x34) = *(Vec32_80116C20 *)(actor + 0x1C);
    *(Vec16_80116C20 *)(actor + 0x5C) = *(Vec16_80116C20 *)(actor + 0x54);
    actor[0xAD] = actor[0xAC];
    Big_actor0D_mode_tbl[actor[8]](actor, Scene_work, actor + 0x440);
    if (actor[0xAC] != actor[0xAD]) {
        Obj_anim_set(actor, actor[0xAC], 0);
    } else {
        Obj_anim_step((UpdateActor *)actor);
    }
    if (*(s16 *)(actor + 0x16) >= -0x7FF) {
        Shadow_queue_obj((UpdateActor *)actor, 0x100, 0x200, 0);
    }
}

void Obj_model_set_extra(u8 *actor, s32 arg);

/* Sets up the model from the second model list, adds the floor height to the start height and keeps
 * the result as the hover height. */
void Big_actor0D_init(u8 *actor, s32 unused, s16 *work) {
    s32 y;

    actor[0] |= 2;
    Obj_model_set_extra(actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s32 *)(actor + 0x78) = 0;
    actor[0xAC] = 0;
    actor[0xAD] = 0xFF;
    work[0] = 0;
    y = *(u16 *)(actor + 0x16) + Obj_ground_height_get(actor);
    *(s16 *)(actor + 0x16) = y;
    work[1] = y;
    actor[9] = 0;
    *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
    actor[8]++;
}

RODATA_FILE(07);
/* Flies the actor by the scene's part and cue time: bobs, climbs, flies ahead, then flies on high at
 * a fixed height and at last comes down to Y -0x4B0. */
void Big_actor0D_play(UpdateActor *actor, u8 *scene, s16 *work) {
    extern s16 Sin64_tbl[];

    switch (actor->step) {
    case 0:
        actor->prevAction = 0xFF;
        if (scene[9] == 0 && *(s32 *)&scene[0x10] == 0x5B) {
            actor->step++;
        }
        break;
    case 1:
        actor->pos.y = work[1] + ((Sin64_tbl[work[0] & 0x3F] * 0x10) >> 12);
        actor->fixed.y = actor->pos.y << 16;
        work[0]++;
        if (scene[9] == 1 && *(s32 *)&scene[0x10] == 0x3C) {
            actor->rise = 4;
            work[0] = 0;
            actor->step++;
        }
        break;
    case 2:
        actor->pos.y -= actor->rise;
        actor->fixed.y = actor->pos.y << 16;
        if (work[0] < 6) {
            actor->rise += 2;
        } else if (work[0] >= 0x55) {
            actor->rise -= 2;
        }
        work[0]++;
        if (*(s32 *)&scene[0x10] == 0x78) {
            work[0] = 0;
            actor->step++;
        }
        break;
    case 3:
        if (*(s32 *)&scene[0x10] == 0x96) {
            work[0] = 0;
            actor->forward = 8;
            actor->step++;
        }
        break;
    case 4:
        if (scene[9] == 1 && *(s32 *)&scene[0x10] > 0) {
            Obj_move_by_heading(actor, (s16)(actor->forward << 4), 0, 0);
            if (work[0] < 10) {
                actor->forward += 2;
            }
            work[0]++;
        } else if (scene[9] == 2 && *(s32 *)&scene[0x10] == 1) {
            work[0] = 0;
            actor->step++;
        }
        break;
    case 5:
        if (scene[9] == 2) {
            if (*(s32 *)&scene[0x10] > 0 && *(s32 *)&scene[0x10] <= 20) {
                Obj_move_by_heading(actor, 0x280, 0, 0);
                actor->pos.y -= 0x20;
            } else {
                Obj_move_by_heading(actor, 0x380, 0, 0);
                actor->pos.y = -0x8C0;
            }
            actor->fixed.y = actor->pos.y << 16;
        } else if (scene[9] == 3 && *(s32 *)&scene[0x10] == 1) {
            actor->rise = 0x10;
            actor->step++;
        }
        break;
    case 6:
        actor->pos.y += actor->rise;
        actor->fixed.y = actor->pos.y << 16;
        if (actor->rise > 8) {
            actor->rise -= 4;
        }
        if (actor->pos.y >= -0x4B0) {
            actor->pos.y = -0x4B0;
            actor->step++;
        }
        break;
    }
}

extern s32 (*Big_actor0D_r1_mode_tbl[])();

/* Runs the mode, then clears three words of its own record (the pending hit at 0x458 among them). */
void Big_actor0D_r1_main(void *actor) {
    Big_actor0D_r1_mode_tbl[M2C_FIELD(actor, u8 *, 8)]();
    M2C_FIELD(actor, s32 *, 0x458) = 0;
    M2C_FIELD(actor, s32 *, 0x4A0) = 0;
    M2C_FIELD(actor, s32 *, 0x4B0) = 0;
}

extern u8 **Big_actor_param_tbl;
extern u8 Big_actor0D_r1_body_box[];
extern M2C_UNK Big_actor0D_r1_target_pos;
s32 Map_cell_get(M2C_UNK *);
void Sight_probe_init(void *, s32, s32);
void Big_actor0D_r1_play(u8 *);

/* Sets up model, sight probe, body box and life (byte 8 of the kind's parameter row, times 32), looks up
 * the map cell at the target point, then starts action 6 and runs one frame of play. */
void Big_actor0D_r1_init(u8 *work) {
    s32 reach;

    work[0] |= 2;
    Obj_model_set((s32)work, 0);
    *(s32 *)(work + 0x158) = 0x2000200;
    *(s32 *)(work + 0x15C) = 0x200;
    *(s16 *)(work + 0x15E) = 0x4210;
    *(s16 *)(work + 0x54) = 0;
    *(s16 *)(work + 0x58) = 0;
    *(s32 *)(work + 0x64) = 0;
    *(s32 *)(work + 0x44) = 0;
    *(s32 *)(work + 0x48) = 0;
    *(s16 *)(work + 0x440) = 0x26;
    *(s32 *)(work + 0x444) = 0;
    *(s32 *)(work + 0x448) = 0;
    *(s32 *)(work + 0x458) = 0;
    *(s32 *)(work + 0x45C) = 0;
    Sight_probe_init(work + 0x468, 0, -0x60);
    *(s32 *)(work + 0x4A0) = 0;
    *(s32 *)(work + 0x4A4) = 0;
    *(s32 *)(work + 0x4B0) = 0;
    *(s32 *)(work + 0x4B4) = 0;
    *(s32 *)(work + 0x4B8) = 0;
    *(s16 *)(work + 0x44C) = 0;
    *(s16 *)(work + 0x44E) = 0;
    *(s16 *)(work + 0x4C0) = 0;
    *(s16 *)(work + 0x4C2) = 0;
    *(s16 *)(work + 0x4C8) = 0;
    *(s32 *)(work + 0x4CC) = Map_cell_get(&Big_actor0D_r1_target_pos);
    reach = Big_actor_param_tbl[work[2]][8];
    *(u8 **)(work + 0x78) = Big_actor0D_r1_body_box;
    work[8] = 1;
    *(s32 *)(work + 0x10) = 0;
    work[9] = 6;
    *(s16 *)(work + 0xA) = 0;
    reach <<= 5;
    *(s16 *)(work + 0x6E) = reach;
    *(s16 *)(work + 0xB0) = reach;
    *(s16 *)(work + 0xB2) = reach;
    Obj_anim_set(work, 0, *(s8 *)(work + 0xC));
    Big_actor0D_r1_play(work);
}

RODATA_FILE(08);
#include "stage_diver_main_80117290.h"

/* One frame: takes hits; heads for the target point when out of its box and the block there stands;
 * runs the action (byte 9) and picks the next one when flag bit 1 is set; counts the timers down,
 * animates and adds hit spheres. Done with action 4, it frees itself and spawns an actor of kind
 * 0x2F in its place. */
void Big_actor0D_r1_play(u8 *arg) {
#define actor ((UpdateActor *)arg)
    extern void (*Big_actor0D_r1_act_tbl[])();
    void Obj_pose_unpack();
    s32 Map_state_now();
    void Hud_alert_mark_once(void);
    void Hud_bar_free();
    M2C_UNK Big_actor_free();
    s32 Big_actor0D_r1_outside_check(u8 *);
    s32 Big_actor0D_r1_damage_take(u8 *);
    s32 rand(void);
    DiverWork_80117290 *work = (DiverWork_80117290 *)(arg + 0x440);
    UpdateActor *shot;

    saveActorPose(actor);
    work->seed = rand();
    Hud_alert_mark_once();
    if (work->flags & 4) {
        Big_actor0D_r1_damage_take(arg);
    }
    if (!(work->flags & 0x400) && Big_actor0D_r1_outside_check(arg) && Map_state_now(*(void **)(arg + 0x4CC)) > 0) {
        work->xE = 0xB4;
        work->flags |= 0x400;
    }
    Big_actor0D_r1_act_tbl[actor->step](arg);
    if (work->flags & 1) {
        switch (actor->step) {
        case 4:
            Big_actor_free(arg);
            Hud_bar_free(arg);
            shot = Actor_alloc();
            if (shot != NULL) {
                shot->flags = 1;
                shot->kind = 0x2F;
                ((u8 *)shot)[3] = 0;
                ((s8 *)shot)[0xC] = -1;
                shot->fixed.x = actor->fixed.x;
                shot->fixed.y = actor->fixed.y + 0xFF800000;
                shot->fixed.z = actor->fixed.z;
                Vec_fixed_to_short(&shot->fixed, &actor->pos);
                work->homeX = -0xB39;
                work->homeY = -1;
                work->homeZ = -0x198A;
                shot->rot.y = Vec_heading(&actor->pos, &work->homeX);
            }
            break;
        case 6:
            actor->step = actor->options;
            break;
        case 0:
            actor->step = 0;
            break;
        case 1:
            actor->step = actor->options;
            break;
        default:
        case 2:
        case 3:
        case 5:
            actor->step = 6;
            break;
        }
        *(s16 *)(arg + 0xA) = 0;
        work->flags &= 0xFFFE;
    }
    if (work->xC != 0) {
        work->xC--;
    }
    if (work->xA != 0) {
        work->xA--;
    }
    if (work->xE != 0) {
        work->xE--;
    }
    if (work->x82 != 0) {
        work->x82--;
    }
    if (work->flags & 0x20) {
        if (actor->prevAction != actor->action) {
            Obj_anim_set(actor, actor->action, 0);
        } else {
            Obj_anim_step(actor);
        }
    } else {
        Obj_pose_unpack(arg);
        Obj_model_build_yaw(arg);
    }
    actor->forward = (actor->pos.x - actor->prevPos.x) << 4;
    actor->rise = (actor->pos.y - actor->prevPos.y) << 4;
    *(s16 *)(arg + 0x48) = (actor->pos.z - actor->prevPos.z) << 4;
    if (actor->flags & 2) {
        Shadow_queue_pos((u8 *)&actor->pos, 0x80, 0x200, actor->rot.y);
    }
    if (actor->flags & 1) {
        if (work->flags & 2) {
            work->body = actor->pos;
            Hit_sphere_add(&work->body, 0xA0, 0, 0x8000, actor->x1, (s32)work->x18, 0x4080000, 0, 0);
        }
        if (work->flags & 0x40) {
            work->right = *(ActorVector *)(arg + 0x1D0);
            Hit_sphere_add(&work->right, 0x60, 0, 0x8000, actor->x1, (s32)work->x70, Big_actor_param_tbl[actor->kind][0xA] | 0x5000000, 0, 0x80);
        }
        if (work->flags & 0x80) {
            work->left = *(ActorVector *)(arg + 0x1A8);
            Hit_sphere_add(&work->left, 0x60, 0, 0x8000, actor->x1, (s32)work->x60, Big_actor_param_tbl[actor->kind][0xA] | 0x5000000, 0, 0x80);
        }
    }
    work->hits = Obj_map_collide(arg);
#undef actor
}

M2C_UNK Big_actor_free();

/* Mode 2: gives the slot back with Big_actor_free. That is right for a big actor only: for a record of the
   smaller actor pool it clears the in-use byte but marks no slot, so the slot stays taken until the whole pool
   is freed or cleared. */
void Big_actor0D_r1_free(void) {
    Big_actor_free();
}

/* Action 0, wait: starts animation 0 and does nothing more. */
void Big_actor0D_r1_act_wait(void *actor) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(actor, u8 *, 0xA);
    if (temp_v0 == 0) {
        M2C_FIELD(actor, u8 *, 0xA) = (u8) (temp_v0 + 1);
        M2C_FIELD(actor, s8 *, 0xAC) = 0;
        M2C_FIELD(actor, u16 *, 0x440) = (u16) (M2C_FIELD(actor, u16 *, 0x440) | 0x20);
    }
}

#include "stage_diver_801177d0.h"

/* Action 1: waits, turns and swoops at a point by the player, turns two hit spheres on, then eases
 * back to 0x400 over the floor. Ends early if a map block is in the way. */
void Big_actor0D_r1_act_swoop(void *arg) {
#define actor ((DiverActor_801177D0 *)arg)
    extern s16 Sin64_tbl[];
    extern s16 D_800BBD38[];
    s32 Vec_distance_xz();
    s32 Vec_heading();
    s32 Vec_move_by_heading(void *, void *, s32, s16, s32, s32);
    s32 Big_actor0D_r1_block_ahead_check(u8 *);
    DiverWork_801177D0 *work = (DiverWork_801177D0 *)((u8 *)arg + 0x440);
    UpdateActor *player = (UpdateActor *)&Player_work;
    u16 height;
    s32 ground;

    switch (actor->phase) {
    case 0:
        actor->action = 7;
        actor->phase++;
        work->timer = 0x1E;
        work->flags |= 0x20;
        Sound_call2(0xFD, &actor->pos);
        work->x88 = 0;
    case 1:
        if (--work->timer < 0) {
            actor->phase++;
            work->timer = 0x10;
            work->flags &= 0xFFDF;
        }
        break;
    case 2:
        actor->angle = (actor->angle + Vec_turn_step(&actor->pos, &player->pos, actor->angle, 0x40)) & 0xFFF;
        work->target = player->pos;
        work->targetFixed = player->fixed;
        Vec_move_by_heading(&work->target, &work->targetFixed, Vec_heading(&player->pos, &actor->pos) & 0xFFF, 0x1100, 0, 0);
        actor->speed = Vec_distance_xz(&actor->pos, &work->target) / (work->timer + 1);
        actor->speed = actor->speed > 0x40 ? 0x40 : actor->speed;
        height = actor->pos.y + 0x40;
        actor->rise = player->pos.y - height;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speed << 4, (Sin64_tbl[work->timer] * actor->rise) >> 12, 0);
        if (Big_actor0D_r1_block_ahead_check((u8 *)actor)) {
            actor->phase = 5;
            work->flags |= 0x20;
        } else if (--work->timer < 0) {
            actor->phase++;
            work->flags |= 0x20;
            work->timer = 0x10;
            work->flags |= 0xC0;
        }
        break;
    case 3:
        if (actor->cue != 0) {
            Sound_call2(0xFE, &actor->pos);
        }
        if (actor->animState < 0) {
            actor->action = 0;
            actor->phase++;
            work->timer = 0x10;
            work->flags &= 0xFF3F;
        }
        break;
    case 4:
        if (work->flags & 0x400) {
            work->goal = *(ActorVector *)&Big_actor0D_r1_target_pos;
        } else {
            work->goal = player->pos;
        }
        actor->angle = (actor->angle + Vec_turn_step(&actor->pos, &work->goal, actor->angle, 0x20)) & 0xFFF;
        ground = Obj_ground_height_get((u8 *)actor);
        height = actor->pos.y + 0x400;
        actor->rise = height - ground;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, 0, (D_800BBD38[work->timer] * actor->rise) >> 12, 0);
        if (--work->timer < 0) {
            actor->nextRoutine = 6;
            work->wait = 0x1E;
            work->flags |= 1;
        }
        break;
    case 5:
        if (actor->animState < 0) {
            actor->nextRoutine = 5;
            work->wait = 0x1E;
            work->flags |= 1;
        }
        break;
    }
#undef actor
}

#include "stage_spawn_80117bf0.h"

/* Action 2: turns to the player, makes an actor of kind 0x2E at one of its parts, waits for that
 * actor to set its byte 0xC, then sets the attack delay to 0x3C frames. */
void Big_actor0D_r1_act_launch(u8 *actor) {
    Extra80117BF0 *extra = (Extra80117BF0 *)(actor + 0x440);
    u8 *player = (u8 *)&Player_work;

    switch (actor[0xA]) {
    case 0:
        actor[0xA]++;
        actor[0xAC] = 4;
        extra->flags |= 0x20;
        extra->count++;
        Sound_call2(0x141, actor + 0x14);
        break;
    case 1: {
        s16 turn;

        if (*(s8 *)(actor + 0xA6) != 0) {
            Sound_call2(0x154, actor + 0x14);
        }
        turn = Vec_turn_step(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), 0x40);
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + turn) & 0xFFF;
        if ((turn >= 0 ? turn < 0x40 : -turn < 0x40) && *(s8 *)(actor + 0xA7) < 0) {
            u8 *obj = (u8 *)Actor_alloc();

            if (obj != 0) {
                extra->child = obj;
                obj[0] = 1;
                obj[2] = 0x2E;
                obj[4] = 0;
                *(Vec80117BF0 *)(obj + 0x14) = *(Vec80117BF0 *)(actor + 0x188);
                *(Vec80117BF0 *)(obj + 0x54) = *(Vec80117BF0 *)(actor + 0x54);
                obj[0xC] = 0;
            }
            actor[0xAC] = 5;
            actor[0xA]++;
        }
        break;
    }
    case 2:
        if (*(s8 *)(*(u8 **)(actor + 0x4C4) + 0xC) != 0) {
            actor[0xAC] = 6;
            actor[0xA]++;
        }
        break;
    case 3:
        if (*(s8 *)(actor + 0xA7) < 0) {
            *(u16 *)(actor + 0x44C) = 0x3C;
            *(u16 *)(actor + 0x440) |= 1;
        }
        break;
    }
}

s32 Big_actor0D_r1_shot_spawn(u8 *);
/* Action 3: turns to the player and fires six shots; 0x5A frames of delay follow. */
void Big_actor0D_r1_act_shoot(u8 *actor) {
    u8 *player = (u8 *)&Player_work;
    u8 state = actor[0xA];

    switch (state) {
    case 0:
        actor[0xA] = state + 1;
        actor[0xAC] = 1;
        *(s16 *)(actor + 0x4C8) = 0;
        *(u16 *)(actor + 0x440) |= 0x20;
        break;
    case 1: {
        s16 turn = Vec_turn_step(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), 0x40);

        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + turn) & 0xFFF;
        if ((turn < 0 ? -turn : turn) < 0x40) {
            if (*(s8 *)(actor + 0xA7) < 0) {
                actor[0xAC] = 2;
                actor[0xA]++;
            }
        }
        break;
    }
    case 2:
        if (*(s8 *)(actor + 0xA7) < 0) {
            Big_actor0D_r1_shot_spawn(actor);
            actor[0xAC] = 3;
            actor[0xA]++;
        }
        break;
    case 3:
        if (*(s8 *)(actor + 0xA7) < 0) {
            *(u16 *)(actor + 0x44C) = 0x5A;
            *(u16 *)(actor + 0x440) |= 1;
        }
        break;
    }
}

#include "stage_vec_117f4c.h"
/* Action 4, die: for 16 frames slows its drift and falls faster each frame, then falls on at that speed.
 * When it touches down (bit 0x1000 of the contact word) it makes a blast and reports the action done. */
void Big_actor0D_r1_act_die(u8 *actor) {
    u8 *work = actor + 0x440;
    u8 *effect;

    switch (actor[0xA]) {
    case 0:
        actor[0xA]++;
        actor[0xAC] = 0xB;
        *(u16 *)(actor + 0x4E) = 0x10;
        *(u16 *)(actor + 0x444) = 0x10;
        *(s32 *)(actor + 0x78) = 0;
        *(u16 *)(actor + 0x440) |= 0x20;
        break;
    case 1:
        *(s16 *)(actor + 0x44) >>= 1;
        *(u16 *)(actor + 0x46) += *(u16 *)(actor + 0x4E);
        *(s16 *)(actor + 0x48) >>= 1;
        *(u16 *)(actor + 0x4E) += 0x10;
        if (--*(s16 *)(actor + 0x444) < 0) {
            actor[0xA]++;
        }
    case 2:
        if (actor[0xAC] != 0xC && *(s8 *)(actor + 0xA7) < 0) {
            actor[0xAC] = 0xC;
        }
        if (*(s32 *)(work + 0x78) & 0x1000) {
            *(u16 *)work |= 1;
            effect = Effect_alloc();
            if (effect != 0) {
                effect[0] = 5;
                effect[2] = 0x80;
                effect[3] = 0x42;
                effect[0xC] = 1;
                effect[0xD] = 2;
                *(SVec117F4C *)(effect + 0x38) = *(SVec117F4C *)(actor + 0x14);
            }
        } else {
            Obj_move_by_heading((UpdateActor *)actor, *(s16 *)(actor + 0x44), *(s16 *)(actor + 0x46),
                          *(s16 *)(actor + 0x48));
        }
        break;
    }
}

/* Action 5: strikes the map block ahead on each animation cue (camera shake, block damage, blast)
 * while one is there and it is not hurt; then climbs back and turns to the player. The way out of
 * step 1 skips the set-up of the climb timer that the way out of step 2 does. */
void Big_actor0D_r1_act_break(u8 *actor) {
    extern s16 D_800BBD38[];
    s32 Big_actor0D_r1_block_ahead_check();
    s32 Big_actor0D_r1_blast_spawn();
    u8 *work = actor + 0x440;
    u8 *player = (u8 *)&Player_work;

    switch (actor[0xA]) {
    case 0:
        actor[0xAC] = 8;
        actor[0xA]++;
        *(u16 *)work |= 0x20;
        break;
    case 1:
        if (*(s8 *)(actor + 0xA7) < 0) {
            actor[0xAC] = 9;
            actor[0xA]++;
        } else if (*(s8 *)(actor + 0xA6) != 0) {
            if ((*(u16 *)work & 0x800) || Big_actor0D_r1_block_ahead_check(actor) == 0) {
                actor[0xAC] = 0xA;
                actor[0xA] += 2;
            } else {
                Swing_Camera2(0x10, 0x400, 0x2000, actor + 0x14);
                Map_break_hit(*(s32 *)(work + 0x7C), Big_actor_param_tbl[actor[2]][0xB]);
                Big_actor0D_r1_blast_spawn(actor);
            }
        }
        break;
    case 2:
        if (*(s8 *)(actor + 0xA6) != 0) {
            if ((*(u16 *)work & 0x800) || Big_actor0D_r1_block_ahead_check(actor) == 0) {
                actor[0xAC] = 0xA;
                actor[0xA]++;
                *(s16 *)(work + 4) = 0x10;
                *(u16 *)work |= 0xC0;
            } else {
                Swing_Camera2(0x10, 0x400, 0x2000, actor + 0x14);
                Map_break_hit(*(s32 *)(work + 0x7C), Big_actor_param_tbl[actor[2]][0xB]);
                Big_actor0D_r1_blast_spawn(actor);
            }
        }
        break;
    case 3:
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), 0x20)) & 0xFFF;
        *(s16 *)(actor + 0x4E) = *(s16 *)(actor + 0x16) - (Obj_ground_height_get(actor) - 0x400);
        Obj_move_by_heading((void *)actor, 0, (D_800BBD38[*(s16 *)(work + 4)] * *(s16 *)(actor + 0x4E)) >> 12, 0);
        if (--*(s16 *)(work + 4) < 0) {
            actor[0xA]++;
        }
        break;
    case 4:
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), 0x20)) & 0xFFF;
        if (*(s8 *)(actor + 0xA7) < 0) {
            *(u16 *)work |= 1;
            *(u16 *)work &= 0xF73F;
            if (*(u16 *)(work + 0xE) == 0) {
                *(u16 *)work &= 0xFBFF;
            }
        }
        break;
    }
}

#include "stage_hover_chase_8011837c.h"

/* Action 6, chase: turns to the player (or the target point) and flies there, bobbing above the
 * floor. Picks action 1, 2, 3 or 5 by distance, a block ahead and chance. */
void Big_actor0D_r1_act_chase(void *arg) {
    extern s16 Sin64_tbl[];
    extern s32 Big_actor0D_r1_block_ahead_check(u8 *actor);
    ChaseActor_8011837C *actor = arg;
    ChaseWork_8011837C *work = &actor->work;
    s16 turn;
    u8 step;
    s32 height;

    if (work->flags & 0x400) {
        work->target = *(ChasePos_8011837C *)&Big_actor0D_r1_target_pos;
    } else {
        work->target = *(ChasePos_8011837C *)&Player_pos;
    }
    step = actor->step;
    switch (step) {
    case 0:
        actor->step = step + 1;
        actor->anim = 0;
        actor->speed = 0;
        work->flags |= 0x20;
    case 1:
        turn = Vec_turn_step(&actor->pos, &work->target, actor->yaw, 0x60);
        actor->yaw = (actor->yaw + turn) & 0xFFF;
        if (turn < 0x60) {
            if (!(work->status & 1) || work->delay != 0) {
                actor->step++;
                work->phase = 0;
            } else {
                actor->action = 3;
                work->flags |= 1;
            }
        }
        break;
    case 2:
        turn = Vec_turn_step(&actor->pos, &work->target, actor->yaw, 0x20);
        actor->yaw = (actor->yaw + turn) & 0xFFF;
        if (work->delay == 0 && !(work->flags & 0x400) && actor->distance <= 0x7FFFF) {
            actor->action = 1;
            work->flags |= 1;
        } else if (work->delay == 0 && !(work->flags & 0x400) && (work->flags & 0x100)) {
            if (actor->distance <= 0x7FFFF) {
                actor->action = 1;
            } else if (work->level != 2) {
                if (actor->distance <= 0x1FFFFF) {
                    actor->action = 2;
                } else {
                    actor->action = 3;
                }
            } else {
                actor->action = 3;
            }
            work->flags |= 1;
        } else if (Big_actor0D_r1_block_ahead_check((u8 *)actor)) {
            actor->action = 5;
            work->flags |= 1;
        } else {
            if (work->contact & 0xF00) {
                work->flags &= 0xFBFF;
                work->lift++;
            } else {
                work->lift = 0;
            }
            height = Obj_ground_height_get((u8 *)actor) - 0x200;
            actor->rise = height - work->lift * 8 - actor->pos.y;
            if (actor->rise >= 0 ? actor->rise > 0x40 : -actor->rise > 0x40) {
                if (actor->rise < 0) {
                    actor->rise = actor->rise < -8 ? -0x80 : actor->rise << 4;
                } else {
                    actor->rise = actor->rise > 8 ? 0x80 : actor->rise << 4;
                }
            }
            Obj_move_by_heading((UpdateActor *)actor, actor->speed + 0x100, (Sin64_tbl[work->phase] * 5 >> 7) + actor->rise, 0);
            work->phase = (work->phase + 1) & 0x3F;
            if (actor->speed < 0x80) {
                actor->speed += 0x10;
            }
        }
        break;
    }
}

#include "stage_w5_copy_80118708.h"
s32 Map_hit_life_get(s32);
s32 Map_move_check(u8 *, u8 *, s32, s32);

/* Unless its timer at 0x4C2 runs: tests the body box at a point 0x80 units ahead (0x800 in sixteenths)
 * against the map, keeps the hit code at 0x4BC and returns 1 if it names a block with life left. */
s32 Big_actor0D_r1_block_ahead_check(u8 *actor) {
    u8 *pos;

    if (*(u16 *)(actor + 0x4C2) == 0) {
        *(Pair_80118708 *)(actor + 0x478) = *(Pair_80118708 *)(actor + 0x14);
        *(Rect_80118708 *)(actor + 0x480) = *(Rect_80118708 *)(actor + 0x1C);
        pos = actor + 0x478;
        Vec_move_by_heading(pos, actor + 0x480, *(s16 *)(actor + 0x56), 0x800, 0, 0);
        *(s32 *)(actor + 0x4BC) = Map_move_check(pos, actor + 0x14, *(s32 *)(actor + 0x78), actor[1]);
        if (*(s32 *)(actor + 0x4BC) != 0 && Map_hit_life_get(*(s32 *)(actor + 0x4BC)) > 0) {
            return 1;
        }
    }
    return 0;
}

#include "stage_w6_pos.h"

/* Makes a blast at one of two part positions, picked by the animation cue (byte 0xA6). Returns 0. */
s32 Big_actor0D_r1_blast_spawn(u8 *actor) {
    u8 *effect = Effect_alloc();

    if (effect != NULL) {
        effect[0] = 5;
        effect[2] = 0x80;
        effect[3] = 0x42;
        effect[0xC] = 1;
        effect[0xD] = 1;
        if (*(s8 *)(actor + 0xA6) == 1) {
            *(W6Pos1187D4 *)(effect + 0x38) = *(W6Pos1187D4 *)(actor + 0x1A8);
        } else {
            *(W6Pos1187D4 *)(effect + 0x38) = *(W6Pos1187D4 *)(actor + 0x1D0);
        }
    }
    return 0;
}

extern s16 Big_actor0D_r1_box_x;
extern s16 Big_actor0D_r1_box_z;
extern s16 Big_actor0D_r1_box_w;
extern s16 Big_actor0D_r1_box_d;

/* Returns 1 when the actor is outside its box, measured in cells of 0x200. */
s32 Big_actor0D_r1_outside_check(u8 *actor)
{
    s32 x = (*(s16 *)(actor + 0x14) >> 9) - Big_actor0D_r1_box_x;
    s32 z = (*(s16 *)(actor + 0x18) >> 9) - Big_actor0D_r1_box_z;

    if ((u32)x < Big_actor0D_r1_box_w && (u32)z < Big_actor0D_r1_box_d) {
        return 0;
    }
    return 1;
}

u8 *Big_actor_alloc();
M2C_UNK Hud_bar_color_alloc();

/* Spawns big actor kind 0x0D (routine 1) at the position and heading of `source` and gives it a panel of
   the status display (Hud_bar_color_alloc). Returns 1 when no big actor slot is free. */
s32 Big_actor0D_r1_spawn(u8 *source) {
    u8 *big = Big_actor_alloc();

    if (big != NULL) {
        big[0] = 1;
        big[2] = 0xD;
        big[4] = 1;
        big[3] = 0;
        big[0xC] = source[0xA4];
        big[0xF] = 1;
        *(s32 *)(big + 0x1C) = *(s16 *)(source + 0x14) << 16;
        *(s32 *)(big + 0x20) = *(s16 *)(source + 0x16) << 16;
        *(s32 *)(big + 0x24) = *(s16 *)(source + 0x18) << 16;
        *(s16 *)(big + 0x56) = *(u16 *)(source + 0x56);
        Vec_fixed_to_short(big + 0x1C, big + 0x14);
        *(s16 *)(big + 0xB0) = 0;
        *(s16 *)(big + 0x6E) = 0;
        Hud_bar_color_alloc(big, 0, 0, 0x50, 0x305880);
        return 0;
    }
    return 1;
}

typedef struct {
    u8 pad000[0x180];
    struct { u16 x, y, z, pad; } joints[1];
} Joints_801189B4;
extern u16 Big_actor0D_r1_shot_pitch_tbl[];
extern u8 Big_actor0D_r1_shot_joint_tbl[];
extern u8 D_800B5558[];

/* Takes six shots of kind 0, variant 3: three at each of two joints (5 and 0xA), one group aimed to each
 * side with three pitches. Returns 0. */
s32 Big_actor0D_r1_shot_spawn(u8 *actor) {
    u8 *body = actor + 0x440;
    u8 *piece;
    s32 i;

    for (i = 0; i < 6; i++) {
        piece = Shot_alloc();
        if (piece != NULL) {
            piece[0] = 1;
            piece[3] = 3;
            piece[2] = 0;
            *(u8 **)(piece + 0xB8) = D_800B5558;
            *(u16 *)(piece + 0x14) = ((Joints_801189B4 *)actor)->joints[Big_actor0D_r1_shot_joint_tbl[i]].x;
            *(u16 *)(piece + 0x16) = ((Joints_801189B4 *)actor)->joints[Big_actor0D_r1_shot_joint_tbl[i]].y;
            *(u16 *)(piece + 0x18) = ((Joints_801189B4 *)actor)->joints[Big_actor0D_r1_shot_joint_tbl[i]].z;
            *(s32 *)(body + 0x38) = 0;
            *(s32 *)(body + 0x3C) = 0;
            *(u16 *)(body + 0x38) = (*(u16 *)(actor + 0x54) + Big_actor0D_r1_shot_pitch_tbl[i]) & 0xFFF;
            if (i < 3) {
                *(u16 *)(body + 0x3A) = (*(u16 *)(actor + 0x56) + 0x400) & 0xFFF;
            } else {
                *(u16 *)(body + 0x3A) = (*(u16 *)(actor + 0x56) - 0x400) & 0xFFF;
            }
            RotMatrixYXZ(body + 0x38, piece + 0x8C);
            *(s32 *)(body + 0x40) = 0x200;
            *(s32 *)(body + 0x44) = 0x200;
            *(s32 *)(body + 0x48) = 0x200;
            *(s32 *)(body + 0x4C) = 0;
            ScaleMatrix(piece + 0x8C, (s32 *)(body + 0x40));
        }
    }
    return 0;
}
s32 Pl_invincible_on();
typedef struct { u16 flags; } Hit_80118B2C;
typedef struct { u8 pad0[2]; u8 kind; u8 pad3[0x6B]; s16 hp; u8 pad70[0x42]; s16 old; } Body_80118B2C;

/* Takes the pending hit at 0x458. With bits 0x38000000 it subtracts life with a flash and a sound; else
 * only a sound. At 0 life it goes to action 4, but keeps 1 life in action 2 or if the player is dead. */
s32 Big_actor0D_r1_damage_take(u8 *work) {
    u8 *state = work + 0x440;
    s32 hit_word = *(s32 *)(work + 0x458);
    s32 damage = hit_word & 0xFFFFFF;

    ((Hit_80118B2C *)(work + 0x440))->flags &= 0xF6FF;
    if (damage != 0) {
        if (hit_word & 0x38000000) {
            *(s16 *)(work + 0x44C) = 0;
            if (*(u16 *)(work + 0x44E) == 0) {
                ((Hit_80118B2C *)(work + 0x440))->flags &= 0xFBFF;
            }
            ((Hit_80118B2C *)(work + 0x440))->flags |= 0x900;
            *(s16 *)(work + 0xB2) = *(u16 *)(work + 0x6E);
            *(s16 *)(work + 0x6E) -= damage;
            if (*(s16 *)(work + 0x6E) <= 0) {
                if (work[9] != 2 && Pl_invincible_on()) {
                    ((Hit_80118B2C *)(work + 0x440))->flags &= 0xFFF3;
                    ((Body_80118B2C *)work)->old = 0;
                    ((Body_80118B2C *)work)->hp = 0;
                    damage = Big_actor_param_tbl[work[2]][9];
                    work[9] = 4;
                    *(s16 *)(work + 0xA) = 0;
                } else {
                    *(s16 *)(work + 0x6E) = 1;
                }
            }
            if (*(u16 *)state & 8) {
                *(s16 *)(state + 0xA) += damage;
                if ((*(s32 *)(state + 0x18) & 0x20000000) || *(s16 *)(state + 0xA) >= Big_actor_param_tbl[work[2]][9]) {
                    Sound_call2(0xA2, work + 0x14);
                    *(s16 *)(state + 0xA) = 0;
                }
            } else {
                Sound_call2(0xA0, work + 0x14);
            }
            *(s16 *)(work + 0x15E) = 0x7FFF;
        } else {
            Sound_call2(0xA3, work + 0x14);
        }
    }
    return 1;
}

/* Entry: runs the mode routine. */
void Small_obj0A_main(u8 *obj) {
    Small_obj0A_mode_tbl[obj[0x8]](obj);
}

/* Mode 0: sets the small object's matrix to identity, loads the model, clears the
   two counters and goes to mode 1. */
void Small_obj0A_init(u8 *actor) {
    *(s32 *)(actor + 0x18) = 0x1000;
    *(s32 *)(actor + 0x1C) = 0;
    *(s32 *)(actor + 0x20) = 0x1000;
    *(s32 *)(actor + 0x24) = 0;
    *(s32 *)(actor + 0x28) = 0x1000;
    *(s32 *)(actor + 0x2C) = 0;
    *(s32 *)(actor + 0x30) = 0;
    *(s32 *)(actor + 0x34) = 0;
    actor[0] |= 2;
    Obj_model_set((s32)actor, 0);
    *(s32 *)(actor + 0x40) = 0x02808080;
    actor[0xC] = 0;
    actor[0xD] = 0;
    actor[8]++;
}

s32 *Model_face_get(s32, s32);

/* Mode 1: scrolls the texture of the model's first 0x20 faces by moving the u of
   all four corners on by 4 a frame; when face 0 has reached u 0xA0 they all go
   back by 0x1C. */
void Small_obj0A_play(u8 *actor) {
    s32 wrap = 0;
    s32 i;
    u8 *uv;

    actor[0xC]++;
    actor[0xD] += 4;
    for (i = 0; i < 0x20; i++) {
        uv = (u8 *)Model_face_get(*(s32 *)(actor + 0x14), i + 0x10000);
        if (wrap || (i == 0 && uv[0] >= 0xA0)) {
            wrap = 1;
            uv[0] -= 0x1C;
            uv[2] -= 0x1C;
            uv[4] -= 0x1C;
            uv[6] -= 0x1C;
        } else {
            uv[0] += 4;
            uv[2] += 4;
            uv[4] += 4;
            uv[6] += 4;
        }
    }
}

M2C_UNK Small_obj_free();

/* Mode 9: gives the small object slot back. */
void Small_obj0A_free(void) {
    Small_obj_free();
}

/* Entry: runs the mode routine. */
void Small_obj0B_main(u8 *obj) {
    Small_obj0B_mode_tbl[obj[0x8]](obj);
}

void RotMatrixY(s32, void *);
s32 *Model_face_get(s32, s32);
#define PRIM M2C_FIELD(actor, s32 **, 0x44)
/* Takes the model of this variant, turns it by byte 0xC quarter turns and, for variants 0 to 3,
   writes the texture coordinates of the model's first four quads. Then mode 1. */
void Small_obj0B_init(u8 *actor) {
    s32 *face;

    M2C_FIELD(actor, u8 *, 0) |= 6;
    Obj_model_set((s32) actor, (s32) (actor + 3));
    M2C_FIELD(actor, s32 *, 0x18) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x1C) = 0;
    M2C_FIELD(actor, s32 *, 0x20) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x24) = 0;
    M2C_FIELD(actor, s32 *, 0x28) = 0x1000;
    RotMatrixY(M2C_FIELD(actor, s8 *, 0xC) << 0xA, actor + 0x18);
    M2C_FIELD(actor, s32 *, 0x40) = 0x808080;
    M2C_FIELD(actor, u8 *, 8)++;
    face = Model_face_get(M2C_FIELD(actor, s32 *, 0x14), 0x10000);
    PRIM = face;
    switch (M2C_FIELD(actor, u8 *, 3)) {
    case 0:
        *face = 0xB7D0B7E7;
        PRIM[1] = 0xA0D0A0E7;
        PRIM[3] = 0xA0FFA0E8;
        PRIM[4] = 0xB7FFB7E8;
        PRIM[6] = 0xCFD0CFE7;
        PRIM[7] = 0xB8D0B8E7;
        PRIM[9] = 0xB8FFB8E8;
        PRIM[10] = 0xCFFFCFE8;
        break;
    case 1:
        *face = 0xE7D0E7E7;
        PRIM[1] = 0xD0D0D0E7;
        PRIM[3] = 0xD0FFD0E8;
        PRIM[4] = 0xE7FFE7E8;
        PRIM[6] = 0xFFD0FFE7;
        PRIM[7] = 0xE8D0E8E7;
        PRIM[9] = 0xE8FFE8E8;
        PRIM[10] = 0xFFFFFFE8;
        break;
    case 2:
        *face = 0xA7A0A7B7;
        PRIM[1] = 0x90A090B7;
        PRIM[3] = 0x90CF90B8;
        PRIM[4] = 0xA7CFA7B8;
        PRIM[6] = 0xBFA0BFB7;
        PRIM[7] = 0xA8A0A8B7;
        PRIM[9] = 0xA8CFA8B8;
        PRIM[10] = 0xBFCFBFB8;
        break;
    case 3:
        *face = 0x87D087E7;
        PRIM[1] = 0x70D070E7;
        PRIM[3] = 0x70FF70E8;
        PRIM[4] = 0x87FF87E8;
        PRIM[6] = 0x9FD09FE7;
        PRIM[7] = 0x88D088E7;
        PRIM[9] = 0x88FF88E8;
        PRIM[10] = 0x9FFF9FE8;
        break;
    }
}

s32 Sce_flag_test(M2C_UNK);
s32 Map_cell_get(M2C_UNK *);
extern M2C_UNK Player_pos;

/* Waits until the map grid holds the same number under the player as under
   this object while story flag 0x7B1 is set, then starts a 24-frame countdown
   in byte 0xB and moves to mode 2, which shrinks it. */
void Small_obj0B_play(void *obj) {
    s32 own_cell;

    own_cell = Map_cell_get(obj + 0x38);
    if ((own_cell == Map_cell_get(&Player_pos)) && (Sce_flag_test(0x7B1) != 0)) {
        M2C_FIELD(obj, s8 *, 0xB) = 0x18;
        M2C_FIELD(obj, u8 *, 8) = (u8) (M2C_FIELD(obj, u8 *, 8) + 1);
    }
}

extern u8 D_80125904[4][4];

/* Shrinking: takes the Y scale from 1 down to 0 over 24 frames while moving the V texture
   coordinates of the first four quads, then goes to mode 3. */
void Small_obj0B_shrink(u8 *obj) {
    s32 unused[4];
    s32 i;
    u8 *face;

    if (obj[0xB] != 0) {
        obj[0xB]--;
        M2C_FIELD(obj, s32 *, 0x18) = 0x1000;
        M2C_FIELD(obj, s32 *, 0x1C) = 0;
        M2C_FIELD(obj, s32 *, 0x20) = 0x1000;
        M2C_FIELD(obj, s32 *, 0x24) = 0;
        M2C_FIELD(obj, s32 *, 0x28) = 0x1000;
        M2C_FIELD(obj, s16 *, 0x20) = (obj[0xB] << 0xC) / 24;
        RotMatrixY(M2C_FIELD(obj, s8 *, 0xC) << 0xA, obj + 0x18);
        for (i = 0; i < 4; i++) {
            face = M2C_FIELD(obj, u8 **, 0x44) + i * 0xC;
            face[1] += D_80125904[i][0];
            face[3] += D_80125904[i][1];
            face[5] += D_80125904[i][2];
            face[7] += D_80125904[i][3];
        }
    } else {
        obj[8]++;
    }
}

/* Shrunk, waiting: when the map grid holds the same number under the player as
   under this object and story flag 0x7B1 is clear, moves to mode 4, which
   grows it back. */
void Small_obj0B_hidden(void *obj) {
    u8 *bytes = obj;
    if (Map_cell_get((void *)(bytes + 0x38)) == Map_cell_get((void *)&Player_pos)) {
        if (!Sce_flag_test(0x7B1)) {
            bytes[8]++;
            bytes[0xB] = 0;
        }
    }
}

#include "stage_sink_effect.h"

extern u8 D_80125904[][4];

/* Growing back: takes the Y scale from 0 up to 1 over 24 frames, moving the V texture coordinates
   back, then returns to mode 1. */
void Small_obj0B_grow(SinkEffect *obj) {
    s32 pad[4];
    s32 i;

    if (obj->count < 0x18) {
        obj->count++;
        obj->matrix[0] = 0x1000;
        obj->matrix[1] = 0;
        obj->matrix[2] = 0x1000;
        obj->matrix[3] = 0;
        obj->matrix[4] = 0x1000;
        *(s16 *)&obj->matrix[2] = (obj->count << 12) / 24;
        RotMatrixY(obj->dir << 10, obj->matrix);
        for (i = 0; i < 4; i++) {
            SinkPrim *face = &obj->prims[i];

            face->u0 -= D_80125904[i][0];
            face->v0 -= D_80125904[i][1];
            face->u1 -= D_80125904[i][2];
            face->v1 -= D_80125904[i][3];
        }
    } else {
        obj->mode = 1;
    }
}

/* Does nothing. */
void Small_obj0B_mode5(void) {
}

/* Does nothing. */
void Small_obj0B_mode6(void) {
}

/* Entry: runs the mode routine. */
void Small_obj13_main(u8 *obj) {
    Small_obj13_mode_tbl[obj[0x8]](obj);
}

#include "stage_spawn_entry_80119514.h"
extern SpawnEntry80119514 Small_obj13_actor_tbl[];
extern u8 *Small_obj13_member_list[];

/* Mode 0 of the controller of a group of seven actors (three of kind 0x23 and four
   of kind 0x20). Spawns them from a table, ties the sixth to the
   second, then waits for a scene to start and
   to end and goes to mode 1. */
void Small_obj13_init(u8 *work) {
    s32 i;
    u8 *part;

    switch (work[9]) {
    case 0:
        work[9]++;
        for (i = 0; i < 7; i++) {
            part = (u8 *)Actor_alloc();
            if (part != NULL) {
                SpawnEntry80119514 *entry = &Small_obj13_actor_tbl[i];

                Small_obj13_member_list[i] = part;
                part[0] = entry->type;
                part[2] = entry->kind;
                part[4] = entry->sub;
                part[3] = entry->param;
                *(s32 *)(part + 8) = 0;
                *(s32 *)(part + 0xC) = entry->flags;
                part[0xC] |= 0x10;
                *(u16 *)(part + 0x14) = entry->x;
                *(u16 *)(part + 0x16) = entry->y;
                *(u16 *)(part + 0x18) = entry->z;
                *(s32 *)(part + 0x1C) = entry->x << 16;
                *(s32 *)(part + 0x20) = entry->y << 16;
                *(s32 *)(part + 0x24) = entry->z << 16;
                *(s16 *)(part + 0x54) = 0;
                *(u16 *)(part + 0x56) = entry->angle;
                *(s16 *)(part + 0x58) = 0;
                if (i != 5) {
                    *(u8 **)(part + 0x328) = 0;
                } else {
                    *(u8 **)(part + 0x328) = Small_obj13_member_list[1];
                }
            }
        }
        break;
    case 1:
        if (Scene_work[0] != 0) {
            work[9]++;
            *(s16 *)(work + 0xA) = 0;
        }
        break;
    case 2:
        if (Scene_work[0] == 0) {
            work[9] = 0;
            *(s16 *)(work + 0xA) = 0;
            work[8]++;
        }
        break;
    }
}

extern u16 Small_obj13_member_bits;
extern u8 D_8012BAA4;
extern u8 D_8012BAA8;
#include "stage_place_801196e8.h"
extern Place801196E8 Small_obj13_place_tbl[];

/* Mode 1, one frame: puts the seven actors at their places from a second table,
   unties them, marks all seven as present, clears the two counts and goes to
   mode 2. */
void Small_obj13_place(u8 *actor) {
    s32 i;

    D_8012BAA8 = 0;
    D_8012BAA4 = 0;
    Small_obj13_member_bits = 0;
    for (i = 0; i < 7; i++) {
        u8 *obj;
        Place801196E8 *place;

        Small_obj13_member_bits |= 1 << i;
        obj = Small_obj13_member_list[i];
        place = &Small_obj13_place_tbl[i];
        *(s32 *)(obj + 8) = 0;
        *(s32 *)(obj + 0xC) = place->data;
        *(s16 *)(obj + 0x14) = place->x;
        *(s16 *)(obj + 0x16) = place->y;
        *(s16 *)(obj + 0x18) = place->z;
        *(s32 *)(obj + 0x1C) = place->x << 16;
        *(s32 *)(obj + 0x20) = place->y << 16;
        *(s32 *)(obj + 0x24) = place->z << 16;
        *(s16 *)(obj + 0x54) = 0;
        *(s16 *)(obj + 0x56) = place->angle;
        *(s16 *)(obj + 0x58) = 0;
        *(s32 *)(obj + 0x328) = 0;
    }
    actor[8]++;
}

typedef struct Member_801197D0 Member_801197D0;

typedef struct {
    Member_801197D0 *other; /* 0x00, the member this one is tied to */
    u16 flags;              /* 0x04 */
    u16 frames;             /* 0x06 */
    u8 pad08[0x3B];
    u8 mode;                /* 0x43 */
} Link_801197D0;

struct Member_801197D0 {
    s8 active;      /* 0x00 */
    u8 pad01;
    u8 type;        /* 0x02 */
    u8 pad03[6];
    u8 step;        /* 0x09 */
    u8 pad0A[2];
    u8 requests;    /* 0x0C */
    u8 pad0D[0x31B];
    Link_801197D0 link; /* 0x328 */
};

/* Mode 2, the group's frame. For the three kind 0x23 members it sets link flag
   0x100 (patrol, their action 2) on those picked this frame and 0x80 (turn to the
   player and fire, their action 1) on the rest, and serves what they ask for in
   byte 0xC: a kind 0x20 partner, setting the partner's action, removal. Goes to
   mode 3 when no member is left. Sets story flag 0x627 when exactly three kind
   0x20 members are gone and fewer than three request 4s were served. */
void Small_obj13_group_run(u8 *actor) {
    extern u16 Small_obj13_member_bits;
    s32 Small_obj13_patrollers_pick();
    void Small_obj13_partner_spawn(u8 *, s16, u8);
    Member_801197D0 *member;
    Link_801197D0 *link;
    Link_801197D0 *self;
    Member_801197D0 *other;
    s16 turn;
    s16 i;
    s16 slot;
    u8 kind;

    turn = Small_obj13_patrollers_pick(actor);
    for (i = 0; i < 7; i++) {
        if ((Small_obj13_member_bits >> i) & 1) {
            member = (Member_801197D0 *)Small_obj13_member_list[i];
            link = &member->link;
            if (member->type == 0x23) {
                self = link;
                if (((*(s8 *)&actor[0xF] >> i) & 1) && turn == 0) {
                    self->flags = (self->flags & 0xFF7F) | 0x100;
                } else {
                    link->flags = (link->flags | 0x80) & 0xFEFF;
                }
                if (member->requests & 2) {
                    member->requests &= 0xFD;
                    kind = 0;
                    if (self->mode >= 2 && self->mode < 6 && (self->frames & 3)) {
                        kind = !Sce_flag_test(0x625);
                    }
                    for (slot = 3; slot < 7; slot++) {
                        if (!((Small_obj13_member_bits >> slot) & 1)) {
                            Small_obj13_partner_spawn((u8 *)member, slot, kind);
                            break;
                        }
                    }
                }
                if (member->requests & 8) {
                    member->requests &= 0xF7;
                    if (link->other != NULL) {
                        link->other->step = 1;
                        link = &member->link.other->link;
                        member->link.other = NULL;
                        link->other = NULL;
                    }
                }
                if (member->requests & 4) {
                    member->requests &= 0xFB;
                    if (link->other != NULL) {
                        link->other->step = 2;
                    }
                    D_8012BAA8++;
                }
            }
            if ((member->requests & 1) && member->active != 0) {
                member->active = 0;
                other = link->other;
                link->other = NULL;
                other->link.other = NULL;
                if (member->type == 0x20) {
                    D_8012BAA4++;
                }
                if (i >= 3) {
                    Actor_free(Small_obj13_member_list[i]);
                }
                Small_obj13_member_bits &= ~(1 << i);
            }
        }
    }
    if (D_8012BAA4 == 3 && D_8012BAA8 < 3) {
        Sce_flag_on(0x627);
    }
    if (Small_obj13_member_bits == 0) {
        actor[9] = 0;
        actor[8]++;
    }
}

M2C_UNK Sce_flag_on(M2C_UNK);
M2C_UNK Sound_fade_request(M2C_UNK);
M2C_UNK Small_obj_free(void *);
extern s16 D_800AD146;

/* Mode 3: asks for a sound fade, waits 300 frames, sets story flag 0x628 and frees
   the controller. */
void Small_obj13_finish(void *ctrl) {
    s32 frames;

    if (M2C_FIELD(ctrl, u8 *, 9) == 0) {
        D_800AD146 = 0x7F;
        Sound_fade_request(0x10);
        M2C_FIELD(ctrl, s32 *, 0x14) = 0x12C;
        M2C_FIELD(ctrl, u8 *, 9) = (u8) (M2C_FIELD(ctrl, u8 *, 9) + 1);
        return;
    }
    frames = M2C_FIELD(ctrl, s32 *, 0x14) - 1;
    M2C_FIELD(ctrl, s32 *, 0x14) = frames;
    if (frames == 0) {
        Sce_flag_on(0x628);
        Small_obj_free(ctrl);
    }
}

#include "stage_child_80119b78.h"
/* Spawns an actor of kind 0x20 as partner of `actor` at its place and heading,
   enters it in the group's slot `index` and ties the two to each other. `kind`
   becomes the new actor's variant. */
void Small_obj13_partner_spawn(u8 *actor, s16 index, u8 kind) {
    Obj_80119B78 *child = (Obj_80119B78 *)Actor_alloc();

    if (child != NULL) {
        Small_obj13_member_list[index] = (u8 *)child;
        child->owner = actor;
        Small_obj13_member_bits |= 1 << index;
        child->active = 1;
        child->type = 0x20;
        child->xC = 2;
        child->x4 = 0;
        child->kind = kind;
        child->slot = index - 3;
        child->xE = 0;
        child->xF = 1;
        ((Obj_80119B78 *)actor)->owner = (u8 *)child;
        *(u16 *)((u8 *)child + 0x14) = *(u16 *)(actor + 0x14);
        *(u16 *)((u8 *)child + 0x16) = *(u16 *)(actor + 0x16);
        *(u16 *)((u8 *)child + 0x18) = *(u16 *)(actor + 0x18);
        *(s32 *)((u8 *)child + 0x1C) = *(s32 *)(actor + 0x1C);
        *(s32 *)((u8 *)child + 0x20) = *(s32 *)(actor + 0x20);
        *(s32 *)((u8 *)child + 0x24) = *(s32 *)(actor + 0x24);
        *(u16 *)((u8 *)child + 0x56) = *(u16 *)(actor + 0x56);
        *(s16 *)((u8 *)child + 0x58) = 0;
        *(s16 *)((u8 *)child + 0x54) = 0;
    }
}

void Hud_alert_mark_hold();
void Hud_alert_mark_off();

/* Picks which of the three kind 0x23 members patrol, as a bit mask in byte 0xF;
   the others attack. Those with link flag 0x400 count as already patrolling and
   get their bit. With fewer than two of those and fewer than four counted (they
   plus live kind 0x20 members): at three, the one with the largest value at 0x80
   is added; below three, the mask becomes all but the one with the smallest. An
   already patrolling or missing member counts as 0 there, so when there is one it is left out.
   Also sets a main program byte by whether any is without flag 0x400. Returns 1
   once 18 or more kind 0x20 members have gone, and then all three attack. */
s32 Small_obj13_patrollers_pick(u8 *actor) {
    u32 distance[3];
    s16 waiting = 0;
    s16 busy = 0;
    s16 active = 0;
    s16 i;
    s16 pick;
    u8 *member;

    actor[0xF] = 0;
    for (i = 0; i < 3; i++) {
        if ((Small_obj13_member_bits >> i) & 1) {
            member = Small_obj13_member_list[i];
            if (*(u16 *)(member + 0x32C) & 0x400) {
                active++;
                busy++;
                actor[0xF] |= 1 << i;
                distance[i] = 0;
            } else {
                waiting = 1;
                distance[i] = *(u32 *)(member + 0x80);
            }
        } else {
            distance[i] = 0;
        }
    }
    if (busy < 2) {
        for (i = 3; i < 7; i++) {
            if ((Small_obj13_member_bits >> i) & 1) {
                member = Small_obj13_member_list[i];
                if (*(u16 *)(member + 8) != 4) {
                    active++;
                }
            }
        }
        if (active < 4) {
            if (active == 3) {
                pick = distance[0] <= distance[1];
                if (distance[pick] < distance[2]) {
                    pick = 2;
                }
                actor[0xF] |= 1 << pick;
            } else {
                pick = distance[0] >= distance[1];
                if (distance[pick] > distance[2]) {
                    pick = 2;
                }
                actor[0xF] = (1 << pick) ^ 7;
            }
        }
    }
    if (waiting) {
        Hud_alert_mark_hold();
    } else {
        Hud_alert_mark_off();
    }
    return D_8012BAA4 >= 0x12;
}

/* Entry: runs the mode routine. */
void Small_obj1D_main(u8 *obj) {
    Small_obj1D_mode_tbl[obj[0x8]](obj);
}

extern s8 Game_story_phase;
extern s8 Game_work;

/* Mode 0 of the car controller: picks the set of cars by stage and story phase,
   spawns each car from the shot pool as shot kind 0x04 and keeps their pointers
   and slot numbers. Removes itself when there is no set, or when byte 0x51 of
   the game work is set. */
void Small_obj1D_init(void *arg) {
    extern s8 Game_stage_no;
    typedef struct { u8 pad0[0x51]; s8 noGroup; } Game_80119EFC;
    typedef struct { s16 count; u8 pad2[6]; } Group_80119EFC;
    typedef struct {
        u8 flags;
        u8 pad1;
        u8 type;
        u8 kind;
        u8 pad4[4];
        u8 routine;
        u8 pad9[3];
        u8 group;
        u8 member;
        u8 padE[6];
        u8 slots[0xF8];
    } Actor_80119EFC;
    extern Group_80119EFC Small_obj1D_set_tbl[];
    extern u8 Shot_pool[];
    extern void *D_8012BAC8[];
    Actor_80119EFC *actor = arg;
    Game_80119EFC *game = (Game_80119EFC *)&Game_work;
    Actor_80119EFC *part;
    s16 i;

    switch (*(s8 *)&Game_stage_no) {
    case 5:
        if (*(s8 *)&Game_story_phase == 0) {
            actor->kind = 0;
        } else if (*(s8 *)&Game_story_phase == 1) {
            actor->kind = 1;
        } else if (*(s8 *)&Game_story_phase < 8) {
            actor->kind = 2;
        } else {
            actor->kind = 3;
        }
        break;
    case 6:
        if (*(s8 *)&Game_story_phase == 0) {
            actor->kind = 4;
        } else if (*(s8 *)&Game_story_phase < 6) {
            actor->kind = 5;
        } else if (*(s8 *)&Game_story_phase < 8) {
            actor->kind = 6;
        } else {
            actor->kind = 7;
        }
        break;
    case 8:
        if (*(s8 *)&Game_story_phase < 8) {
            actor->kind = 8;
        } else {
            actor->kind = 9;
        }
        break;
    case 0x19:
        actor->kind = 0xA;
        break;
    default:
        actor->kind = 0xFF;
        break;
    }
    if (game->noGroup) {
        actor->kind = 0xFF;
    }
    if (actor->kind == 0xFF) {
        ((void (*)(void *))Small_obj_free)(actor);
    } else {
        for (i = 0; i < Small_obj1D_set_tbl[actor->kind].count; i++) {
            part = ((Actor_80119EFC *(*)(void))Shot_alloc)();
            if (part != 0) {
                part->flags = 5;
                part->type = 4;
                part->group = actor->kind;
                part->member = i;
                ((u8 *)(i + (s32)actor))[0x14] = (u32)((u8 *)part - (u8 *)Shot_pool) / 0x10C;
                D_8012BAC8[i] = part;
            }
        }
        actor->routine++;
    }
}

void Small_obj1D_slots_unpack();
void Small_obj1D_cars_wait_update(s32 arg0);
void Small_obj1D_cars_speed_limit_set(s32 arg0);

/* One frame for the set of cars: unpack the slot numbers, run the distance and right-of-way checks, then set each
   car's speed. */
void Small_obj1D_play(s32 controller) {
    Small_obj1D_slots_unpack();
    Small_obj1D_cars_wait_update(controller);
    Small_obj1D_cars_speed_limit_set(controller);
}

typedef struct { s16 count; s16 pad2[3]; } Group80129D1C;
extern Group80129D1C groups80129D1C[] asm("Small_obj1D_set_tbl");
extern void *D_8012BAC8[];

/* Gives back every car of the set, then the controller. */
void Small_obj1D_free(u8 *controller) {
    s16 i;

    for (i = 0; i < groups80129D1C[controller[3]].count; i++) {
        Shot_free(D_8012BAC8[i]);
    }
    Small_obj_free(controller);
}

/* Does nothing. */
void Small_obj1D_mode3(void) {
}

extern u8 Small_obj1D_slot_list[];
typedef struct { s16 count; s16 pad[3]; } Count80129DD4;
extern Count80129DD4 counts80129DD4[] asm("Small_obj1D_set_tbl");

/* Copies the set's slot numbers, packed four to a word from 0x14 of the controller, into the byte list Small_obj1D_slot_list. */
void Small_obj1D_slots_unpack(u8 *controller)
{
    s16 i;
    u32 word = 0;

    for (i = 0; i < counts80129DD4[controller[3]].count; i++) {
        if (!(i & 3)) {
            word = *(u32 *)(controller + 0x14 + (i >> 2) * 4);
            Small_obj1D_slot_list[i] = word;
        } else {
            Small_obj1D_slot_list[i] = word >> ((i & 3) << 3);
        }
    }
}

#include "stage_group_body_80129e84.h"
#include "stage_w3_group.h"
extern GroupMember Shot_pool[];
void Small_obj1D_car_gap_set(void *arg, void *arg2);
s16 Small_obj1D_way_clear_check();

/* For each car of the set: compares it with every other one for the distance ahead (which sets 0x2 and 0x4
 * of its flags). A waiting car (bit 0x20) goes on once the way has tested clear for 16 frames; with bit 0x40
 * it first runs down its wait timer and then needs only one clear frame. */
void Small_obj1D_cars_wait_update(s32 controllerArg) {
    u8 *controller = (u8 *)controllerArg;
    GroupView80129E84 *member;
    GroupBody80129E84 *body;
    s16 i;
    s16 j;
    s16 clear = 0;

    for (i = 0; i < counts80129DD4[controller[3]].count; i++) {
        member = (GroupView80129E84 *)&Shot_pool[Small_obj1D_slot_list[i]];
        member->body.flags &= 0xF9;
        body = &member->body;
        for (j = 0; j < counts80129DD4[controller[3]].count; j++) {
            if (i != j) {
                Small_obj1D_car_gap_set(member, &Shot_pool[Small_obj1D_slot_list[j]]);
            }
        }
        if (body->flags & 0x20) {
            if ((body->flags & 0x50) == 0x50) {
                if (body->timer > 0) {
                    body->timer--;
                    continue;
                }
                body->flags &= 0xEF;
                body->timer = 0xF;
            }
            for (j = 0; j < counts80129DD4[controller[3]].count; j++) {
                if (i != j) {
                    clear = Small_obj1D_way_clear_check(member, &Shot_pool[Small_obj1D_slot_list[j]]);
                    if (!clear) {
                        break;
                    }
                }
            }
            if (clear) {
                if (++body->timer >= 0x10) {
                    body->timer = 0;
                    if (!(body->flags & 0x40)) {
                        body->flags |= 1;
                    }
                    body->flags &= 0xCF;
                }
            } else {
                body->timer = 0;
            }
        }
    }
}

typedef struct {
    u8 pad0[0xC];
    u8 side;
    u8 facing;
    u8 padE;
    u8 flags;
    s16 height;
    u8 pad12[2];
    s16 gap;
} Contact_8012A16C;

typedef struct {
    u8 pad0[9];
    u8 kind;
    u8 padA[0xA];
    s16 x, y, z;
    u8 pad1A[0x2A];
    s16 speed;
    u8 pad46[0xCC - 0x46];
    Contact_8012A16C contact;
} Actor_8012A16C;

/* When the other car is in the same lane of the 0x200 grid and ahead within the braking distance: keeps the
   distance, takes the other's speed limit if this car is faster and sets bit 2. Closer than 0x3C0 it sets bit 4
   and the limit 0. */
void Small_obj1D_car_gap_set(void *carArg, void *otherArg) {
    Actor_8012A16C *car = carArg;
    Actor_8012A16C *other = otherArg;
    Contact_8012A16C *mine = &car->contact;
    Contact_8012A16C *theirs = &other->contact;
    s16 n;
    s16 lane;
    s16 otherLane;
    s16 height;
    s32 diff;
    s32 limit;

    n = car->contact.facing | (car->contact.side << 2) | (other->contact.facing << 4) | (other->contact.side << 6);
    if (n & 1) {
        lane = (car->z >> 9) + 0x40;
        otherLane = (other->z >> 9) + 0x40;
        if (car->kind == 2 && (n & 0xC) == 8) {
            lane++;
        }
        if (other->kind == 2 && ((n & 0x30) == 0 || (n & 0xF3) == 0xB3 || (n & 0xF3) == 0x91)) {
            otherLane++;
        }
    } else {
        lane = (car->x >> 9) + 0x40;
        otherLane = (other->x >> 9) + 0x40;
        if (car->kind == 2 && (n & 0xC) == 0xC) {
            lane++;
        }
        if (other->kind == 2 && ((n & 0x30) == 0x10 || (n & 0xF3) == 0xE2 || (n & 0xF3) == 0xC0)) {
            otherLane++;
        }
    }
    if (lane == otherLane) {
        diff = car->speed - other->speed;
        limit = (diff * ((diff >> 4) + 6)) >> 4;
        if (car->speed > 0x100 || car->speed == 0) {
            limit += 0x600;
        } else {
            limit += 0x400;
        }
        if (n & 1) {
            n = ((n & 3) - 2) * (other->x - car->x);
        } else {
            n = ((n & 3) - 1) * (other->z - car->z);
        }
        if (n >= 0 && n < limit && n < mine->gap) {
            do { height = theirs->height; } while (0);
            if (car->speed > height) {
                mine->height = height;
            }
            mine->flags |= 2;
            if (n < 0x3C0) {
                mine->flags |= 4;
                mine->height = 0;
            }
            do { mine->gap = n; } while (0);
        }
    }
}

s32 Small_obj1D_strip_miss_check(s16 *box, s16 side, s16 gap, s16 slack);

typedef struct {
    u8 pad0[3];
    u8 ways;
    u8 pad4[4];
} Step_8012A3A8;

typedef struct {
    Step_8012A3A8 *steps;
    u8 pad4[9];
    u8 side;
    u8 step;
} Work_8012A3A8;

typedef struct {
    u8 pad0[0x14];
    u16 x, y, z;
    u8 pad1A[0xCC - 0x1A];
    Work_8012A3A8 work;
} Actor_8012A3A8;

#define CLEAR_8012A3A8(side, gap, slack) \
    ((s16 (*)(s16 *, s32, s32, s32))Small_obj1D_strip_miss_check)(box, side, gap, slack)

/* Returns 1 when the way is clear: none of the squares named by the bits of the current route step holds the other
   car. The squares are placed from this car's square, one on when it heads in direction 3 or 2. */
s16 Small_obj1D_way_clear_check(u8 *carArg, u8 *otherArg) {
    s16 box[4];
    Actor_8012A3A8 *car = (Actor_8012A3A8 *)carArg;
    Actor_8012A3A8 *other = (Actor_8012A3A8 *)otherArg;
    Work_8012A3A8 *work = &car->work;
    s16 side = work->side;
    u8 ways;
    s16 clear;
    s16 squareX, squareZ;

    squareX = ((s16)car->x >> 9) + 0x40;
    if (side == 3) {
        box[0] = squareX + 1;
    } else {
        box[0] = squareX;
    }
    squareZ = ((s16)car->z >> 9) + 0x40;
    if (side == 2) {
        box[1] = squareZ + 1;
    } else {
        box[1] = squareZ;
    }
    box[2] = ((s16)other->x >> 9) + 0x40;
    box[3] = ((s16)other->z >> 9) + 0x40;
    ways = work->steps[work->step].ways;
    clear = 1;
    if (ways & 1) {
        if (CLEAR_8012A3A8(side, 1, 0x10) == 0) goto blocked;
    }
    if (ways & 0x10) {
        if (CLEAR_8012A3A8((side + 2) & 3, -1, 0x10) == 0) goto blocked;
    }
    if (ways & 2) {
        if (CLEAR_8012A3A8(side, 2, 0x10) == 0) goto blocked;
    }
    if (ways & 0x20) {
        if (CLEAR_8012A3A8((side + 2) & 3, -2, 0x10) == 0) goto blocked;
    }
    if (ways & 4) {
        if (CLEAR_8012A3A8(side, 3, 0x10) == 0) goto blocked;
    }
    if (ways & 0x40) {
        if (CLEAR_8012A3A8((side + 2) & 3, -3, 0x10) == 0) goto blocked;
    }
    if (ways & 8) {
        if (CLEAR_8012A3A8((side + 3) & 3, -1, 0x10) == 0) goto blocked;
    }
    if (ways & 0x80) {
        if (CLEAR_8012A3A8((side + 3) & 3, 0, 6) == 0) {
        blocked:
            clear = 0;
        }
    }
    return clear;
}
#undef CLEAR_8012A3A8

/* box is one square and then another, as x and z. Returns 0 when the second lies in the strip `gap` squares from the
   first on the given side (0 -z, 1 -x, 2 +z, 3 +x), reaching `slack` squares to one end and 1 to the other. */
s32 Small_obj1D_strip_miss_check(s16 *box, s16 side, s16 gap, s16 slack) {
    s16 x = box[0];
    s16 y = box[1];
    s16 px = box[2];
    s16 py = box[3];
    s8 miss = 1;

    switch (side) {
    case 0:
        if (py == y - gap && px >= x - slack && px <= x + 1) {
            miss = 0;
        }
        break;
    case 1:
        if (px == x - gap && py >= y - 1 && py <= y + slack) {
            miss = 0;
        }
        break;
    case 2:
        if (py == y + gap && px >= x - 1 && px <= x + slack) {
            miss = 0;
        }
        break;
    case 3:
        if (px == x + gap && py >= y - slack && py <= y + 1) {
            miss = 0;
        }
        break;
    }
    return miss;
}

#include "stage_w3_group.h"
extern GroupInfo Small_obj1D_set_tbl[];
extern GroupMember Shot_pool[];
void Small_obj1D_car_speed_limit_set(GroupMember *member);

/* Sets the speed limit of every car of the set. */
void Small_obj1D_cars_speed_limit_set(s32 controller) {
    s16 i;

    for (i = 0; i < Small_obj1D_set_tbl[((u8 *)controller)[3]].count; i++) {
        Small_obj1D_car_speed_limit_set(&Shot_pool[Small_obj1D_slot_list[i]]);
    }
}

#define W4BASE ((u8 *)member)
/* Sets a car's speed limit (0xDC). Told to stop (bit 0x10) the limit is 0, and once the car stands it becomes a
   waiting car; the top three bits of the route step give a wait of 15, 30 or 240 frames. With no car ahead it takes
   0x140 (bit 1) or the cruise speed of its row. */
void Small_obj1D_car_speed_limit_set(GroupMember *member) {
    u8 attr = (*(u8 **)(W4BASE + 0xCC))[W4BASE[0xDA] * 8 + 2];
    u8 flags = W4BASE[0xDB];
    u8 group = attr & 0xE0;

    if (!(flags & 0x20)) {
        if (flags & 0x10) {
            *(s16 *)(W4BASE + 0xDC) = 0;
            if (*(s16 *)(W4BASE + 0x44) == 0) {
                if (attr & 0x80) {
                    W4BASE[0xDB] |= 0x60;
                    if (group == 0x80) {
                        *(s16 *)(W4BASE + 0xE8) = 0xF;
                    } else if (group == 0xA0) {
                        *(s16 *)(W4BASE + 0xE8) = 0x1E;
                    } else {
                        *(s16 *)(W4BASE + 0xE8) = 0xF0;
                    }
                } else {
                    W4BASE[0xDB] |= 0x20;
                }
                *(s16 *)(W4BASE + 0x4C) = 0;
            }
        } else if (!(flags & 2)) {
            if (flags & 1) {
                *(s16 *)(W4BASE + 0xDC) = 0x140;
            } else {
                *(s16 *)(W4BASE + 0xDC) = (*(u8 **)(W4BASE + 0xD0))[*(s8 *)(W4BASE + 0xD) * 8 + 2] << 4;
            }
        }
    }
}

/* Entry: runs the mode routine. */
void Eve_work07_main(u8 *obj) {
    Eve_work07_mode_tbl[obj[0x8]](obj);
}

s32 Model_find(M2C_UNK);
extern s32 Eve_work07_frame_count;

/* Finds model 0x200000 and clears a frame counter. */
void Eve_work07_init(void *actor) {
    s32 temp_v0;

    temp_v0 = Model_find(0x200000);
    Eve_work07_frame_count = 0;
    M2C_FIELD(actor, s32 *, 0x1C) = temp_v0;
    M2C_FIELD(actor, u8 *, 8) = (u8) (M2C_FIELD(actor, u8 *, 8) + 1);
}

#include "stage_w5_model_8011add0.h"
void Model_quads_get(s32 *, s32, s32, s32);
void Quad_uv_get(u8 *, s32, s32);
void Quad_uv_set(s32, s32, u8 *);

/* Scrolls the texture of two quad groups of the model: the first coordinate of each of four corners
 * grows by 1 a frame and drops 0x1F once the first quad's reaches 0xA0. */
void Eve_work07_play(u8 *actor) {
    u8 uv[8];
    s32 info[4];
    s16 i;
    s8 flag = 0;
    s8 down;

    Eve_work07_frame_count++;
    Model_quads_get(info, ((Model_8011ADD0 *)actor)->model, 0, 2);
    for (i = 0; i < 8; i++) {
        Quad_uv_get(uv, info[2], i);
        if (flag || (i == 0 && uv[0] >= 0xA0)) {
            flag = 1;
            uv[0] -= 0x1F;
            uv[2] -= 0x1F;
            uv[4] -= 0x1F;
            uv[6] -= 0x1F;
        } else {
            uv[0]++;
            uv[2]++;
            uv[4]++;
            uv[6]++;
        }
        Quad_uv_set(info[2], i, uv);
    }
    Model_quads_get(info, ((Model_8011ADD0 *)actor)->model, 1, 2);
    down = flag;
    for (i = 0; i < 4; i++) {
        Quad_uv_get(uv, info[2], i);
        if (down) {
            uv[0] -= 0x1F;
            uv[2] -= 0x1F;
            uv[4] -= 0x1F;
            uv[6] -= 0x1F;
        } else {
            uv[0]++;
            uv[2]++;
            uv[4]++;
            uv[6]++;
        }
        Quad_uv_set(info[2], i, uv);
    }
}

/* Entry: runs the mode routine. */
void Eve_work08_main(u8 *obj) {
    Eve_work08_mode_tbl[obj[0x8]](obj);
}

extern u8 Eve_work08_block_pos_tbl[][8];
extern void *Eve_work08_effect_tbl[];
extern s32 Eve_work08_block_life[];
u8 *Small_obj_alloc(void);
s32 Map_block_life_get(s32);

/* Goes straight to remove if flag 0x640 is set. Else takes a small object (kind 0x13), a shot (kind
 * 0xF) and six effects of kind 0xC, and notes the life of seven map blocks. */
void Eve_work08_init(u8 *actor) {
    u8 *effect;
    u8 *single;
    s32 i;

    if (Sce_flag_test(0x640) != 0) {
        actor[8] = 2;
    } else {
        single = Small_obj_alloc();
        if (single != NULL) {
            single[0] = 1;
            single[2] = 0x13;
            single[4] = 0;
            single[3] = 0;
            *(s32 *)(single + 0xC) = 0;
            *(u8 **)(actor + 0x1C) = single;
        }
        single = Shot_alloc();
        if (single != NULL) {
            single[0] = 1;
            single[2] = 0xF;
            single[3] = 0;
            *(s32 *)(single + 0xC) = 0;
        }
        for (i = 0; i < 6; i++) {
            effect = Effect_alloc();
            if (effect != NULL) {
                Eve_work08_effect_tbl[i] = effect;
                effect[0] = 1;
                effect[2] = 0xC;
                effect[3] = 0;
                effect[0xC] = 0;
                effect[0xD] = 0;
                effect[0xE] = i;
                effect[0xF] = 0;
                effect[9] = 6 - i * 2;
                effect[0xA] = 0;
            }
        }
        for (i = 0; i < 7; i++) {
            Eve_work08_block_life[i] = Map_block_life_get(Map_cell_get((M2C_UNK *)Eve_work08_block_pos_tbl[i]));
        }
        actor[9] = 0;
        actor[8]++;
    }
}

s32 Eve_work08_block_life_update(void);
void Eve_work08_effects_on(s32 time);

/* Turns on effects as the seven blocks lose life and sets story flags (0x621 with 0x622 to 0x626)
 * that call for a scene; ends with a sound fade once flag 0x640 is set. */
void Eve_work08_play(u8 *work) {
    s32 time;

    time = Eve_work08_block_life_update();
    Eve_work08_effects_on(time);
    if (work[9] == 0) {
        if (Scene_work[0] == 0) {
            if (Sce_flag_test(0x627) && !Sce_flag_test(0x622) && Pl_invincible_on()) {
                Sce_flag_on(0x621);
                Sce_flag_on(0x622);
            } else if (time < 0x7E && !Sce_flag_test(0x623) && !Sce_flag_test(0x624) && !Sce_flag_test(0x625) &&
                       Pl_invincible_on()) {
                Sce_flag_on(0x621);
                Sce_flag_on(0x623);
            } else if (time < 0x3F && Sce_flag_test(0x623) && !Sce_flag_test(0x624) && !Sce_flag_test(0x625) &&
                       Pl_invincible_on()) {
                Sce_flag_on(0x621);
                Sce_flag_on(0x624);
            } else if (time == 0 && Sce_flag_test(0x623) && Sce_flag_test(0x624) && !Sce_flag_test(0x625) &&
                       Pl_invincible_on()) {
                Sce_flag_on(0x621);
                Sce_flag_on(0x625);
                if (!Sce_flag_test(0x629)) {
                    Sce_flag_on(0x629);
                }
            } else if (Sce_flag_test(0x628) && !Sce_flag_test(0x626) && Pl_invincible_on()) {
                Sce_flag_on(0x621);
                Sce_flag_on(0x626);
                work[9]++;
            }
        }
    } else {
        if (!Sce_flag_test(0x629) && time == 0) {
            Sce_flag_on(0x629);
        }
        if (Sce_flag_test(0x640)) {
            Sound_fade_request(0x10);
            work[8]++;
            work[9] = 0;
        }
    }
}

void Close_EVE_WORK(void *);

/* Frees the six effects and the event work. */
void Eve_work08_free(void *work)
{
    s32 i;

    for (i = 0; i < 6; i++) {
        Effect_free(Eve_work08_effect_tbl[i]);
    }
    Close_EVE_WORK(work);
}

/* Re-reads the life of the seven map blocks and returns the lowest among those that lost life since the
 * last call, or 0xBB when none did. */
s32 Eve_work08_block_life_update(void) {
    s32 lowest;
    s32 life;
    s32 i;

    for (i = 0, lowest = 0xBB; i < 7; i++) {
        life = Map_block_life_get(Map_cell_get((M2C_UNK *)Eve_work08_block_pos_tbl[i]));
        if (life < Eve_work08_block_life[i] && life < lowest) {
            lowest = life;
        }
        Eve_work08_block_life[i] = life;
    }
    return lowest;
}

extern u8 *D_8012BB24;
extern u8 *D_8012BB28;
extern u8 *D_8012BB2C;
extern u8 *D_8012BB30;
extern u8 *D_8012BB34;

/* Sets byte 0xF of the six effects one by one as the given block life falls below 0x9C, 0x7D, 0x5E,
 * 0x3E, 0x1F and reaches 0; at 0 also writes 1 to their halfword at 0x26. */
void Eve_work08_effects_on(s32 life) {
    s32 i;

    if (life < 0x9C) {
        ((u8 *)Eve_work08_effect_tbl[0])[0xF] = 1;
    }
    if (life < 0x7D) {
        D_8012BB24[0xF] = 1;
    }
    if (life < 0x5E) {
        D_8012BB28[0xF] = 1;
    }
    if (life < 0x3E) {
        D_8012BB2C[0xF] = 1;
    }
    if (life < 0x1F) {
        D_8012BB30[0xF] = 1;
    }
    if (life == 0) {
        D_8012BB34[0xF] = 1;
        for (i = 0; i < 6; i++) {
            *(s16 *)((u8 *)Eve_work08_effect_tbl[i] + 0x26) = 1;
        }
    }
}

/* Entry: runs the mode routine. */
void Shot00_main(u8 *obj) {
    Shot00_mode_tbl[obj[0x8]](obj);
}

extern u8 Shot00_start_tbl[];
s32 VectorNormal();
void Shot00_hit_add();

typedef struct { s16 x, y, z; } Point_8011B5F0;
typedef struct { s16 vx, vy, vz, pad; } SVec_8011B5F0;
typedef struct { s32 vx, vy, vz, pad; } LVec_8011B5F0;

/* One record per kind of shot, 44 bytes. */
typedef struct {
    u8 sound, soundData;
    s16 speed;
    s16 push;
    u8 pad6[0xA];
    u8 hitBox[0xC];
    u8 routine;
    u8 pad1D[3];
    u8 life;
    u8 pad21[0xB];
} Kind_8011B5F0;

typedef struct {
    u8 flags, x1, sound, kind;
    u8 pad4[4];
    u8 state;
    u8 pad9[2];
    u8 life;
    u8 padC[8];
    SVec_8011B5F0 pos;
    LVec_8011B5F0 fixed;
    SVec_8011B5F0 prevPos;
    LVec_8011B5F0 prevFixed;
    s16 speedX, speedY, speedZ;
    u8 pad4A[2];
    s16 pushX, pushY, pushZ;
    u8 pad52[0x6E - 0x52];
    s16 speed;
    u8 pad70[8];
    u8 *hitBox;
    u8 pad7C[0x10];
    u8 matrix[0x20];
    Point_8011B5F0 last;
    u8 padB2[2];
    s32 colour;
    u8 padB8[4];
    s32 hit[4];
    SVec_8011B5F0 heading;
    SVec_8011B5F0 trail[4];
} Shot_8011B5F0;

extern Kind_8011B5F0 Shot00_variant_tbl[];
#define KINDS_8011B5F0 Shot00_variant_tbl

/* Sets a homing shot up when it is fired. Its heading is the forward axis of its
   own matrix, made unit length. The record for its variant gives the speed, the
   acceleration along the heading, the model it borrows, the body box, the life and
   the number that picks its start, per-frame and hit routines. Every remembered
   position starts where it is.
   One variable holds first the speed and then the acceleration: the original keeps
   both in the same register, and two variables get two other registers. */
void Shot00_init(Shot_8011B5F0 *shot) {
    SVec_8011B5F0 v;
    LVec_8011B5F0 unit;
    LVec_8011B5F0 dir;
    s32 unused[8];
    s32 scale;

    shot->flags |= 6;
    shot->hit[0] = 0;
    shot->hit[1] = 0;
    shot->hit[2] = 0;
    shot->hit[3] = 0;
    shot->hitBox = KINDS_8011B5F0[shot->kind].hitBox;
    v.vx = 0;
    v.vy = 0;
    v.vz = -0x1000;
    ((void (*)(void *, void *, void *))ApplyMatrix)(shot->matrix, &v, &dir);
    ((void (*)(void *, void *))VectorNormal)(&dir, &unit);
    v.vx = unit.vx;
    v.vy = unit.vy;
    v.vz = unit.vz;
    shot->heading = v;
    shot->speed = KINDS_8011B5F0[shot->kind].speed;
    scale = shot->speed;
    shot->speedX = (v.vx * scale) >> 4;
    shot->speedY = (v.vy * scale) >> 4;
    shot->speedZ = (v.vz * scale) >> 4;
    scale = KINDS_8011B5F0[shot->kind].push;
    shot->pushX = (v.vx * scale) >> 4;
    shot->pushY = (v.vy * scale) >> 4;
    shot->pushZ = (v.vz * scale) >> 4;
    shot->sound = KINDS_8011B5F0[shot->kind].sound;
    ((void (*)(void *, void *))Obj_model_set)(shot, &KINDS_8011B5F0[shot->kind].soundData);
    shot->sound = 0;
    shot->last.x = shot->pos.vx;
    shot->last.y = shot->pos.vy;
    shot->last.z = shot->pos.vz;
    shot->fixed.vx = shot->pos.vx << 16;
    shot->fixed.vy = shot->pos.vy << 16;
    shot->fixed.vz = shot->pos.vz << 16;
    shot->prevFixed = shot->fixed;
    shot->prevPos = shot->pos;
    shot->trail[0] = shot->pos;
    shot->trail[1] = shot->trail[0];
    shot->trail[2] = shot->trail[1];
    shot->trail[3] = shot->trail[2];
    shot->colour = 0x808080;
    shot->state++;
    shot->life = KINDS_8011B5F0[shot->kind].life;
    ((void (*)(void *))Shot00_hit_add)(shot);
    ((void (**)(void *))&Shot00_start_tbl)[KINDS_8011B5F0[shot->kind].routine](shot);
}
#undef KINDS_8011B5F0

void Shot00_hit_add(u8 *actor);
void Shot00_trail_queue(u8 *work);
void VectorNormalS(void *, void *);
void Vec_turn_toward(void *, void *, void *, s32, s32);
s32 Shot_hit_check(void *, s32);
void Shot00_matrix_set(void *);

typedef struct { s16 x, y, z, pad; } Vec16_8011B998;
typedef struct { s32 x, y, z, pad; } Vec32_8011B998;
typedef struct { u16 lo; s16 hi; } Halves_8011B998;

/* What each kind of homing shot is like. One record per kind, 44 bytes. */
typedef struct {
    s16 accel;
    u16 topSpeed;
    s32 turn, turnStep;
    u8 padC[0x18 - 0xC];
    u8 handler;
    u8 pad19[0x1E - 0x19];
    u8 hitKind;
    u8 pad1F;
    s32 hitMask;
    u8 pad24[0x2C - 0x24];
} ShotKind_8011B998;

extern ShotKind_8011B998 D_8012B0DC[];
extern void (*Shot00_frame_tbl[])(void *);
extern void (*Shot00_hit_tbl[])(void *);

typedef struct {
    u8 flags, x1, kind, opts;
    u8 pad4[7];
    u8 life;
    u8 padC[8];
    Vec16_8011B998 pos;
    Vec32_8011B998 fixed;
    Vec16_8011B998 prevPos;
    Vec32_8011B998 prevFixed;
    s16 speedX, speedY, speedZ;
    u8 pad4A[0x6E - 0x4A];
    s16 speed;
    u8 pad70[0xAC - 0x70];
    s16 drawX, drawY, drawZ;
    u8 padB2[0xB8 - 0xB2];
    Vec16_8011B998 *target;
    u8 padBC[0xC4 - 0xBC];
    s32 hitBits;
    u8 padC8[4];
    Vec16_8011B998 aim;
    Vec16_8011B998 trail[4];
} Shot_8011B998;

#define KIND_8011B998 D_8012B0DC[shot->opts]
#define TOO_FAR_8011B998(d) ((d) < -0x687E || (d) > 0x687E)

/* One frame of a homing shot.
   If an object was touched it runs its hit routine and is freed only when one of
   the variant's bits is set in the hit word; that path has no return in the
   original, so a freed shot goes on through the frame. A map hit runs the routine
   and frees the shot. Otherwise, until its life runs out, it turns its aim a step
   towards the target, takes its velocity along the aim, speeds up to the variant's
   top speed and moves; its last four positions are kept for the trail. Then it
   adds its hit sphere, queues the trail and runs its per-frame routine.
   The speed is read into a local once for the three products: the compiler
   forgets what it loaded through a pointer at every store through a pointer,
   so reading the field in each product gives three loads where the original
   has one. For the same reason the field is read again for the sum.
   The hit routine and free are written out at each of their three places, as the
   original has it; the compiler folds the two that end in return into one. */
void Shot00_play(Shot_8011B998 *shot) {
    Vec16_8011B998 dir;
    Vec16_8011B998 unit;
    Vec32_8011B998 diff;
    s32 hit;
    s32 speed;

    hit = Shot_hit_check(shot, KIND_8011B998.hitKind);
    if (hit != 0) {
        if (hit == 0x7FFF) {
            if (shot->hitBits & KIND_8011B998.hitMask) {
                Shot00_hit_tbl[KIND_8011B998.handler](shot);
                Shot_free((s32)shot);
            }
        } else {
            Shot00_hit_tbl[KIND_8011B998.handler](shot);
            Shot_free((s32)shot);
            return;
        }
    }
    shot->prevFixed = shot->fixed;
    shot->prevPos = shot->pos;
    shot->trail[3] = shot->trail[2];
    shot->trail[2] = shot->trail[1];
    shot->trail[1] = shot->trail[0];
    shot->trail[0] = shot->pos;
    if (shot->life-- != 0) {
        diff.x = shot->target->x - shot->pos.x;
        diff.y = shot->target->y - shot->pos.y;
        diff.z = shot->target->z - shot->pos.z;
        if (TOO_FAR_8011B998(diff.x) || TOO_FAR_8011B998(diff.y) || TOO_FAR_8011B998(diff.z)) {
            diff.x >>= 2;
            diff.y >>= 2;
            diff.z >>= 2;
        }
        VectorNormalS(&diff, &unit);
        Vec_turn_toward(&dir, &unit, &shot->aim, KIND_8011B998.turn, KIND_8011B998.turnStep);
        shot->aim = dir;
        speed = shot->speed;
        shot->speedX = (dir.x * speed) >> 4;
        shot->speedY = (dir.y * speed) >> 4;
        shot->speedZ = (dir.z * speed) >> 4;
        speed = shot->speed + KIND_8011B998.accel;
        if (speed >= KIND_8011B998.topSpeed) {
            shot->speed = KIND_8011B998.topSpeed;
        } else {
            shot->speed = speed;
        }
        Shot00_matrix_set(shot);
        shot->fixed.x += shot->speedX << 8;
        shot->fixed.y += shot->speedY << 8;
        shot->fixed.z += shot->speedZ << 8;
        shot->drawX = shot->pos.x = ((Halves_8011B998 *)&shot->fixed.x)->hi;
        shot->drawY = shot->pos.y = ((Halves_8011B998 *)&shot->fixed.y)->hi;
        shot->drawZ = shot->pos.z = ((Halves_8011B998 *)&shot->fixed.z)->hi;
    } else {
        Shot00_hit_tbl[KIND_8011B998.handler](shot);
        Shot_free((s32)shot);
        return;
    }
    Shot00_hit_add((u8 *)shot);
    Shot00_trail_queue((u8 *)shot);
    Shot00_frame_tbl[KIND_8011B998.handler](shot);
}
#undef KIND_8011B998
#undef TOO_FAR_8011B998

/* Does nothing. */
void Shot00_mode2(void) {
}

/* Start routine 0 of a homing shot: plays sound 0x144 at the shot. */
void Shot00_start0(s32 shot) {
    Sound_call2(0x144, shot + 0x14);
}

M2C_UNK Sound_call2(M2C_UNK, void *);

/* Start routine 1 of a homing shot: sets the count at byte 0xC to 10 for the
   per-frame routine and plays sound 0x141 at the shot. */
void Shot00_start1(void *shot) {
    M2C_FIELD(shot, s8 *, 0xC) = 0xA;
    Sound_call2(0x141, shot + 0x14);
}

/* Does nothing. */
void func_8011BE6C(void) {
}

M2C_UNK Sound_call2(M2C_UNK, void *);

/* Per-frame routine 1 of a homing shot: counts byte 0xC down to 0 and plays sound
   0x142 on the frame it goes from 1 to 0. */
void Shot00_frame1(void *shot) {
    s8 count;

    count = M2C_FIELD(shot, s8 *, 0xC);
    if (count != 0) {
        if (count == 1) {
            Sound_call2(0x142, shot + 0x14);
        }
        M2C_FIELD(shot, s8 *, 0xC) = (s8) ((u8) M2C_FIELD(shot, s8 *, 0xC) - 1);
    }
}

void Shot00_blast_spawn();

/* Has no code of its own: only calls Shot00_blast_spawn. */
void func_8011BEC8(void) {
    Shot00_blast_spawn();
}

void Shot00_blast_spawn();

/* Has no code of its own: only calls Shot00_blast_spawn. */
void func_8011BEE8(void) {
    Shot00_blast_spawn();
}

extern u8 D_8012B0F7[];
extern u8 D_8012B0F9[];
/* Adds the shot's hit sphere for this frame, with the radius and attack of its
   variant's record, then clears the shot's hit word. */
void Shot00_hit_add(u8 *shot) {
    ((void (*)(void *, s32, s32, s32, s32, void *, s32, s32, s32)) Hit_sphere_add)(
        shot + 0x14, D_8012B0F7[shot[3] * 0x2C], 0, 0x8000, shot[1], shot + 0xC4,
        D_8012B0F9[shot[3] * 0x2C] | 0x040A0000, 0, 0x80);
    *(s32 *) (shot + 0xC4) = 0;
}

s32 ratan2(s32, s32);
/* Points the shot's matrix along its velocity (pitch and heading) at scale 0x200. */
void Shot00_matrix_set(void *arg) {
    u8 *shot = arg;
    s16 rot[4];
    s32 scale[4];
    s32 dx;
    s32 dz;

    dx = *(s16 *)(shot + 0x44);
    dz = *(s16 *)(shot + 0x48);
    rot[0] = ratan2(*(s16 *)(shot + 0x46), SquareRoot0(dx * dx + dz * dz));
    rot[1] = ratan2(dx, dz) + 0x800;
    rot[2] = 0;
    scale[0] = scale[1] = scale[2] = 0x200;
    RotMatrixYXZ(rot, shot + 0x8C);
    ScaleMatrix(shot + 0x8C, scale);
}

/* Spawns a blast (effect 0x80, variant 0x42) where the shot is. */
void Shot00_blast_spawn(shot)
    u8 *shot;
{
    u8 *blast = Effect_alloc();

    if (blast != 0) {
        blast[0] = 5;
        blast[2] = 0x80;
        blast[3] = 0x42;
        *(u16 *)(blast + 0x38) = *(u16 *)(shot + 0x14);
        *(u16 *)(blast + 0x3A) = *(u16 *)(shot + 0x16);
        *(u16 *)(blast + 0x3C) = *(u16 *)(shot + 0x18);
    }
}

extern u8 Shot00_trail_uv_tbl[][2];
s32 *Sprite_queue_alloc();

/* Queues the shot's trail: a camera-facing semi-transparent sprite of size 0x14 at
   each of its four remembered positions, each with its own 32-pixel tile. */
void Shot00_trail_queue(u8 *shot) {
    s32 i;
    s32 u, v, row, uv0, uv1;
    s32 *prim;

    for (i = 0; i < 4; i++) {
        u = Shot00_trail_uv_tbl[i][0];
        v = Shot00_trail_uv_tbl[i][1];
        prim = Sprite_queue_alloc();
        prim[1] = 0x2E808080;
        prim[2] = M2C_FIELD(shot + i * 8, s32 *, 0xD4);
        prim[4] = M2C_FIELD(shot + i * 8, s32 *, 0xD8);
        row = v << 8;
        uv0 = u | 0x3D480000;
        prim[3] = row | uv0;
        uv1 = (u + 0x1F) | 0x2E0000;
        prim[5] = row | uv1;
        prim[7] = ((v + 0x1F) << 8) | u;
        prim[9] = ((v + 0x1F) << 8) | (u + 0x1F);
        prim[6] = 0x14;
    }
}

/* Entry: runs the mode routine. */
void Shot04_main(u8 *obj) {
    Shot04_mode_tbl[obj[0x8]](obj);
}

#include "stage_w4_hover_actor.h"
M2C_UNK RotMatrix(void *, void *);
M2C_UNK Shot04_pitch_set(void *, s32);
extern s32 Shot04_node_tbl[];
extern HoverSpawn *Shot04_start_tbl[];
extern s32 Shot04_loop_tbl[];

/* Mode 0 of shot kind 0x04. Picks its route tables by byte 0xC, stands at the grid cell and quarter-
 * turn heading of its record (byte 0xD; a cell is 0x200) with the record's top speed, snaps to the
 * floor and pitches to the slope, scales its matrix to 1/8 and sets the model. */
void Shot04_init(HoverActor *shot) {
    s32 scale[4];

    shot->unkCC = Shot04_node_tbl[shot->type];
    shot->spawns = Shot04_start_tbl[shot->type];
    shot->unkD4 = Shot04_loop_tbl[shot->type];
    shot->flags |= 2;
    shot->pos.x = (shot->spawns[shot->index].x - 0x40) << 9;
    shot->pos.y = 0;
    shot->pos.z = (shot->spawns[shot->index].z - 0x40) << 9;
    shot->fpos.x = shot->pos.x << 16;
    shot->fpos.y = shot->pos.y << 16;
    shot->fpos.z = shot->pos.z << 16;
    shot->rot.x = 0;
    shot->rot.y = (shot->spawns[shot->index].flags & 0x30) << 6;
    shot->rot.z = 0;
    shot->unkD8 = shot->unkD9 = (shot->spawns[shot->index].flags & 0x30) >> 4;
    shot->prevFpos = shot->fpos;
    shot->prevPos = shot->pos;
    shot->prevRot = shot->rot;
    shot->vel.x = 0;
    shot->vel.y = 0;
    shot->vel.z = 0;
    shot->vel.pad = 0;
    shot->range = shot->spawns[shot->index].range << 4;
    shot->unkDB = 0;
    shot->unk78 = 0;
    shot->pos.y = Map_ground_height_get(&shot->pos);
    Shot04_pitch_set(shot, 0x100);
    shot->fpos.y = shot->pos.y << 16;
    shot->home = shot->pos;
    RotMatrix(&shot->rot, shot->matrix);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(shot->matrix, scale);
    shot->kind = shot->spawns[shot->index].kind;
    shot->colour = 0x808080;
    Obj_model_set((s32)shot, (s32)shot + 3);
    shot->unkE8 = 0;
    shot->unkE6 = 0;
    shot->sub = 0;
    shot->state++;
}

#include "stage_w5_vec.h"

extern void (*Shot04_act_tbl[])(u8 *);
s32 Map_ground_height_get();
M2C_UNK Shot04_pitch_set();

/* One frame of shot kind 0x04 (cars): keeps the last position and angles, clears
   pitch and roll, runs the action, puts the car on the floor, tilts it by the
   slope, builds its matrix and queues it for the test against solid objects. */
void Shot04_play(u8 *actor) {
    s32 scale[3];

    *(W5Vec16 *)(actor + 0x2C) = *(W5Vec16 *)(actor + 0x14);
    *(W5Vec32 *)(actor + 0x34) = *(W5Vec32 *)(actor + 0x1C);
    *(W5Vec16 *)(actor + 0x5C) = *(W5Vec16 *)(actor + 0x54);
    *(s16 *)(actor + 0x58) = 0;
    *(s16 *)(actor + 0x54) = 0;
    Shot04_act_tbl[actor[9]](actor);
    *(s16 *)(actor + 0x16) = Map_ground_height_get(actor + 0x14);
    Shot04_pitch_set(actor, 0x100);
    *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
    *(W5Vec16 *)(actor + 0xAC) = *(W5Vec16 *)(actor + 0x14);
    RotMatrixYXZ(actor + 0x54, actor + 0x8C);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(actor + 0x8C, scale);
    Obj_solid_add((UpdateActor *)actor, 1, -1, 0x01000008);
}

/* Mode 2: gives the shot's slot back. */
void Shot04_free(void) {
    Shot_free();
}

/* Does nothing. */
void Shot04_mode3(void) {
}

M2C_UNK Shot04_node_pick();

/* Action 0: picks the first node of the route and goes to action 1. The picker is called with no
 * argument: the shot is still in the register. */
void Shot04_act_start(void *shot) {
    Shot04_node_pick();
    M2C_FIELD(shot, u8 *, 9) = (u8) (M2C_FIELD(shot, u8 *, 9) + 1);
}

s32 Shot04_turn_try(void *);
M2C_UNK Shot04_turn_move(void *);
M2C_UNK Shot04_speed_set();

/* Action 1, driving: sets the speed for the node ahead and moves along the heading. Where a turn
 * starts it goes to action 2 and makes the first piece of the arc (speed * 3 / 32 added to the arc
 * angle). */
void Shot04_act_drive(void *shot) {
    Shot04_speed_set();
    if ((Shot04_turn_try(shot) << 0x10) == 0) {
        Obj_move_by_heading(shot, (s32) M2C_FIELD(shot, s16 *, 0x44), 0, 0);
        return;
    }
    M2C_FIELD(shot, s8 *, 9) = 2;
    M2C_FIELD(shot, u16 *, 0xDE) = (u16) (M2C_FIELD(shot, u16 *, 0xDE) + ((s32) (M2C_FIELD(shot, s16 *, 0x44) * 3) >> 5));
    Shot04_turn_move(shot);
}

#include "stage_grid_step.h"

/* Action 2, turning: runs round a quarter circle. When the arc angle passes 0x400 it takes the new
 * quarter heading, stands at the arc's end, picks the next node and returns to action 1. The distance
 * to the node is held at 0x7FFF meanwhile. */
void Shot04_act_turn(u8 *shot) {
    GridStep *step = (GridStep *)(shot + 0xCC);
    s32 angle;
    s8 dir;

    Shot04_speed_set(shot);
    step->limit = 0x7FFF;
    step->distance += (*(s16 *)(shot + 0x44) * 3) >> 5;
    if ((s16)step->distance > 0x400) {
        step->distance -= 0x400;
        if (step->data[step->index * 8 + 2] & 0x10) {
            dir = -1;
            angle = (step->heading << 10) + 0xC00;
        } else {
            dir = 1;
            angle = (step->heading << 10) + 0x400;
        }
        *(s16 *)(shot + 0x56) = angle & 0xFFF;
        *(s16 *)(shot + 0x14) = step->x;
        *(s16 *)(shot + 0x18) = step->z;
        if (step->heading == 0) {
            *(s16 *)(shot + 0x14) -= dir * step->distance;
            *(s16 *)(shot + 0x18) -= 0x200;
        } else if (step->heading == 1) {
            *(s16 *)(shot + 0x14) -= 0x200;
            *(s16 *)(shot + 0x18) += dir * step->distance;
        } else if (step->heading == 2) {
            *(s16 *)(shot + 0x14) += dir * step->distance;
            *(s16 *)(shot + 0x18) += 0x200;
        } else {
            *(s16 *)(shot + 0x14) += 0x200;
            *(s16 *)(shot + 0x18) -= dir * step->distance;
        }
        *(s32 *)(shot + 0x1C) = *(s16 *)(shot + 0x14) << 16;
        *(s32 *)(shot + 0x24) = *(s16 *)(shot + 0x18) << 16;
        Shot04_node_pick(shot);
        step->distance = 0;
        step->flags &= 0xFE;
        shot[9] = 1;
    } else {
        Shot04_turn_move(shot);
    }
}

#include "stage_tile_step.h"

/* Returns 1 and sets up the arc (centre, start angle, new heading) when the shot has just passed the node it
 * is driving to. Bit 0x10 of the node's flags gives the turn side; the start angle is the distance it is past
 * the node. After a timed wait at a node (bit 0x40 of the route flags left on) it first picks the next node
 * and returns 0. */
s32 Shot04_turn_try(void *shot) {
    u8 *work = shot;
    TileStepPart *part = (TileStepPart *)(work + 0xCC);
    u8 dir;
    u8 flip;
    s16 z;
    s16 x;
    s32 tileX;
    u16 base;
    s32 add;
    s32 result;

    if ((work[0xDB] & 0xE0) == 0x40) {
        Shot04_node_pick(work);
        work[0xDB] &= 0xBF;
        return 0;
    }
    result = 0;
    dir = *(s16 *)(work + 0x56) >> 10;
    tileX = *(s16 *)(work + 0x14) >> 9;
    x = tileX + 0x40;
    part->dir = dir;
    z = (*(s16 *)(work + 0x18) >> 9) + 0x40;
    if (dir == 0) {
        z++;
    } else if (dir == 1) {
        x++;
    }
    if (x == part->table[part->step].x && z == part->table[part->step].z) {
        flip = (part->table[part->step].flags & 0x10) >> 4;
        part->offset = (*(u16 *)(work + 0x14) & 0x1FF) + (*(u16 *)(work + 0x18) & 0x1FF);
        if (part->dir < 2) {
            part->offset = 0x200 - part->offset;
        }
        part->x = x - 0x40;
        part->z = z - 0x40;
        if (part->dir & 1) {
            base = z - 0x41;
            part->z = base + (((((part->dir >> 1) & 1) + flip + 1) & 1) << 1);
        } else {
            add = ((((part->dir >> 1) & 1) + flip) & 1);
            base = part->x - 1;
            part->x = base + add * 2;
        }
        part->x <<= 9;
        part->z <<= 9;
        if (flip) {
            part->nextDir = (part->dir + 3) & 3;
        } else {
            part->nextDir = (part->dir + 1) & 3;
        }
        result = 1;
    }
    return result;
}

/* Places the shot on its quarter circle of radius 0x200: centre plus sine and cosine of the arc angle,
 * turned by the quarter heading the arc began with and mirrored for a node with flag 0x10. Sets the
 * facing to match. */
M2C_UNK Shot04_turn_move(void *arg)
{
#define actor ((u8 *)arg)
    s8 dir;
    s32 side;
    s32 forward;
    s32 sine;
    u8 *part;

    dir = 1;
    part = actor + 0xCC;
    if ((*(u8 **)(actor + 0xCC))[actor[0xDA] * 8 + 2] & 0x10) {
        dir = -1;
    }
    side = rcos(*(s16 *)(actor + 0xDE)) << 13;
    sine = rsin(*(s16 *)(actor + 0xDE));
    *(s32 *)(actor + 0x1C) = *(s16 *)(actor + 0xE2) << 16;
    *(volatile s32 *)(actor + 0x24) = *(s16 *)(actor + 0xE4) << 16;
    forward = sine << 13;
    if (actor[0xD8] == 0) {
        *(s32 *)(actor + 0x24) -= forward;
        *(s32 *)(actor + 0x1C) += dir * side;
    } else if (actor[0xD8] == 1) {
        *(s32 *)(actor + 0x1C) -= forward;
        *(s32 *)(actor + 0x24) -= dir * side;
    } else if (actor[0xD8] == 2) {
        *(s32 *)(actor + 0x24) += forward;
        *(s32 *)(actor + 0x1C) -= dir * side;
    } else {
        *(s32 *)(actor + 0x1C) += forward;
        *(s32 *)(actor + 0x24) += dir * side;
    }
    Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
    *(s16 *)(actor + 0x56) = (part[0xC] << 10) + dir * *(u16 *)(part + 0x12);
#undef actor
}

typedef struct {
    u8 x, z, kind, pad3[5];
} Node_801214A0;
typedef struct {
    Node_801214A0 *path;
    u8 pad4[0xA];
    u8 index;
    u8 flags;
    s16 topSpeed;
    u8 pad12[2];
    s16 distance;
} Route_801214A0;
typedef struct {
    u8 pad0[0x14];
    s16 x, y, z;
    u8 pad1A[0x2A];
    s16 speed;
    u8 pad46[6];
    s16 accel;
    u8 pad4E[0xCC - 0x4E];
    Route_801214A0 route;
} Actor_801214A0;
/* Speed control toward the next node: stores the grid distance to it, marks the route for stopping or
 * slowing once within braking distance, then eases the speed toward the route's allowed speed with an
 * acceleration that changes by steps. */
M2C_UNK Shot04_speed_set(void *arg) {
    Actor_801214A0 *actor = arg;
    s32 limit = 8;
    Route_801214A0 *route = &actor->route;
    Node_801214A0 *node;
    u8 flags;
    u8 kind;
    s16 topSpeed;
    s16 distance;
    s32 brake;
    s32 turn;
    node = (Node_801214A0 *)(route->index * sizeof(Node_801214A0) + (s32)route->path);
    flags = route->flags;
    topSpeed = route->topSpeed;
    distance = __builtin_abs((node->x - 0x40) * 0x200 - actor->x) + __builtin_abs((node->z - 0x40) * 0x200 - actor->z);
    kind = node->kind;
    route->distance = distance + 0x1FF;
    if (flags & 4) {
        limit = 0x20;
    }
    if (!(flags & 0x11)) {
        turn = kind & 0xE0;
        if (turn != 0) {
            brake = actor->speed;
            brake = ((brake * ((brake >> 4) + 6)) >> 4) + 0x180;
            if (turn == 0x40) {
                brake += 0x200;
            } else if (turn == 0x60) {
                brake += 0x400;
            }
            if (distance <= brake) {
                route->flags |= 0x10;
                actor->accel = 0;
            }
        } else {
            brake = actor->speed - 0x140;
            brake = ((brake * brake) >> 7) - brake + 0x400;
            if (distance <= brake) {
                route->flags = flags | 1;
                if (actor->accel > 0) {
                    actor->accel = 0;
                }
            }
        }
    }
    if (actor->speed < topSpeed) {
        if (actor->accel < 0) {
            actor->accel = 0;
        }
        if (actor->speed < topSpeed - 0xD) {
            if (actor->accel < limit) {
                actor->accel++;
            }
        } else if (actor->accel >= 3) {
            actor->accel -= 2;
        } else {
            actor->speed = topSpeed;
            actor->accel = 0;
        }
        actor->speed += actor->accel;
        if (actor->speed > topSpeed) {
            actor->speed = topSpeed;
            actor->accel = 0;
        }
    } else if (actor->speed > topSpeed) {
        if (actor->accel > 0) {
            actor->accel = 0;
        }
        if (actor->speed > topSpeed + 0xD) {
            if (actor->accel > -limit) {
                actor->accel--;
            }
        } else if (actor->accel < -2) {
            actor->accel += 2;
        } else {
            actor->speed = topSpeed;
            actor->accel = 0;
        }
        actor->speed += actor->accel;
        if (actor->speed < topSpeed) {
            actor->speed = topSpeed;
            actor->accel = 0;
        }
    }
}

/* Pitches the shot to the ground: adds 3 times the floor height difference between two points `reach`
 * apart along its quarter heading, and takes off a share of the acceleration (half when speeding up,
 * double when braking). */
M2C_UNK Shot04_pitch_set(void *arg0, s32 reach) {
#define actor ((u8 *)arg0)
    s16 pos[3];
    s16 flags;
    s16 front;
    s16 back;
    s32 speed;

    if ((s16)reach != 0) {
        flags = *(s16 *)(actor + 0x56) >> 10;
        pos[0] = *(u16 *)(actor + 0x14);
        pos[1] = *(u16 *)(actor + 0x16) - 0x80;
        pos[2] = *(u16 *)(actor + 0x18);
        if (flags & 1) {
            pos[0] -= (s16)reach >> 1;
            front = Map_ground_height_get(pos);
            pos[0] += reach;
            back = Map_ground_height_get(pos);
        } else {
            pos[2] -= (s16)reach >> 1;
            front = Map_ground_height_get(pos);
            pos[2] += reach;
            back = Map_ground_height_get(pos);
        }
        *(u16 *)(actor + 0x54) += ((flags & 2) - 1) * (back - front) * 3;
        speed = *(s16 *)(actor + 0x4C);
        if (speed > 0) {
            *(u16 *)(actor + 0x54) -= speed >> 1;
        } else {
            *(u16 *)(actor + 0x54) -= speed << 1;
        }
    }
#undef actor
}

#include "stage_pick_1218a4.h"
extern Len1218A4 Shot04_loop_len_tbl[];

/* Picks the route node to drive to next (byte 0xDA). A record of kind 6 walks a fixed list in a loop.
 * Else up to three or four neighbours are tried, each taken by the chance (in
 * sixteenths) in its low four flag bits, and always if that is 0 or it is the last one;
 * the neighbours come from the record while in action 0 and from the current node after. */
M2C_UNK Shot04_node_pick(u8 *actor) {
    Set1218A4 *set = (Set1218A4 *)(actor + 0xCC);
    Step1218A4 *step = (Step1218A4 *)(*(s8 *)(actor + 0xD) * 8 + *(s32 *)(actor + 0xD0));
    u8 move;
    s16 i;
    s32 chance;
    s32 roll;

    if (step->b4 == 6) {
        if (actor[9] == 0) {
            *(s16 *)(actor + 0xE6) = step->b5;
        }
        actor[0xDA] = (*(u8 **)(actor + 0xD4))[*(s16 *)(actor + 0xE6)];
        *(s16 *)(actor + 0xE6) = (*(s16 *)(actor + 0xE6) + 1) % Shot04_loop_len_tbl[*(s8 *)(actor + 0xC)].count;
    } else {
        for (i = 0; i < 4; i++) {
            if (actor[9] == 0) {
                move = ((Seq1218A4 *)set->steps)[*(s8 *)(actor + 0xD)].next[i];
                if (i == 2) {
                    break;
                }
            } else {
                move = ((Move1218A4 *)set->moves)[set->move].next[i];
                if (i == 3) {
                    break;
                }
            }
            roll = rand() >> (i * 4);
            chance = set->moves[move].b2 & 0xF;
            if ((roll & 0xF) < chance) {
                break;
            }
            if (chance == 0) {
                break;
            }
        }
        set->move = move;
    }
}

extern void (*Shot06_mode_tbl[])(UpdateActor *);
/* Entry of shot kind 0x06: runs the mode (byte 8). With bit 0 of the variant clear it also steps a
 * six-frame count, adds a hit sphere (another target mask once byte 0xA is set) and queues the test
 * against solid objects. Always queues a shadow. */
void Shot06_main(UpdateActor *shot) {
    u16 spherePos[4];

    Shot06_mode_tbl[shot->routine](shot);
    if (!(shot->pad3[0] & 1)) {
        shot->padE[1]++;
    }
    if ((s8) shot->padE[1] == 6) {
        shot->padE[1] = 0;
    }
    spherePos[0] = M2C_FIELD(shot, u16 *, 0x90);
    spherePos[1] = M2C_FIELD(shot, u16 *, 0x92);
    spherePos[2] = M2C_FIELD(shot, u16 *, 0x94);
    if (!(shot->pad3[0] & 1)) {
        if (shot->padA[0] != 0) {
            Hit_sphere_add(spherePos, 0x20, 0, 0x4000, shot->x1, (s32 *) ((u8 *) shot + 0x9C), 0x08000000, 0, 0x80);
        } else {
            Hit_sphere_add(spherePos, 0x20, 0, 0x8000, shot->x1, (s32 *) ((u8 *) shot + 0x9C), 0x08000000, 0, 0x80);
        }
        Obj_mover_add(shot);
    }
    Shadow_queue_obj(shot, 0x3C, 0x200, 0);
}

extern TextureOffset Shot06_uv_tbl[], Shot06_alt_uv_tbl[];
s32 rsin(s32);
s32 rcos(s32);
void Vec_fixed_to_short(void *, void *);
s16 Shot06_map_step(ThrownObject *);

/* Mode 0: turns the launch speed (0x9C) along the heading at 0x64, and the lift (0xA0), into
   a velocity with gravity 0x200, sets up the picture and tests the map once. The two words are
   reused afterwards (0x9C takes the hit result). If it is already at rest it writes mode 3,
   which the increment at the end turns into 4. */
void Shot06_init(ThrownObject *object) {
    s32 unused[4]; /* Never used, but the original stack frame has room for it. */

    object->xB = 0;
    object->xA = 0;
    object->xC = 0;
    object->xE = 0;
    object->frame = 0;
    object->x7C = 0;
    object->speedX = (u32)(-rsin(object->angle) * object->launchSpeed) >> 4;
    object->speedY = -object->launchLift << 8;
    object->speedZ = (u32)(-rcos(object->angle) * object->launchSpeed) >> 4;
    object->accelX = 0;
    object->accelY = 0x200;
    object->accelZ = 0;
    object->launchSpeed = 0;
    object->texture = 0x3D48000E;
    object->color = 0x2C808080;
    Vec_fixed_to_short(&object->fixed, &object->pos);
    object->prevFixed.x = object->fixed.x - (object->speedX << 10);
    object->prevFixed.y = object->fixed.y;
    object->prevFixed.z = object->fixed.z - (object->speedZ << 10);
    Vec_fixed_to_short(&object->prevFixed, &object->prevPos);
    object->x78 = 0;
    if (object->kind & 0x80) {
        object->u = Shot06_alt_uv_tbl[object->frame].u;
        object->v = Shot06_alt_uv_tbl[object->frame].v;
    } else {
        object->u = Shot06_uv_tbl[object->frame].u;
        object->v = Shot06_uv_tbl[object->frame].v;
    }
    object->radius = 0x20;
    object->x74 = 1;
    object->flags |= 2;
    if (Shot06_map_step(object)) {
        object->routine = 3;
        object->xD = 0;
    }
    object->drawX = object->pos.x;
    object->drawY = object->pos.y - 0x10;
    object->drawZ = object->pos.z;
    object->xE &= ~4;
    object->routine++;
}

extern s16 Player_heading;
s32 Obj_move_accel_limited(ThrownObject *);
void Effect_blast_fill(ThrownObject *object, void *request);

/* Mode 1, flying. Hit bit 0x20000000 sends it off along the player's heading (guess: a
   kick). Certain other hit bits, or (byte 3 even) touching a solid object, burst it: a blast
   and the slot is freed. Otherwise it moves and bounces; once at rest, or after 0x96 frames,
   it goes to mode 3. */
void Shot06_play(ThrownObject *obj) {
    s32 unused[6];
    s16 *facing;
    void *effect;

    if (obj->launchSpeed & 0x20000000) {
        facing = &Player_heading;
        obj->speedX = (-rsin(*facing) * 32) >> 4;
        obj->speedY = -0x1000;
        obj->speedZ = (-rcos(*facing) * 32) >> 4;
        obj->xA = 1;
        obj->launchSpeed = 0;
    } else if (obj->xA != 0) {
        if (!(obj->launchSpeed & 0x1C000000)) {
            goto alive;
        }
        goto burst;
    } else if (obj->launchSpeed & 0x1A000000) {
        goto burst;
    }
alive:
    obj->launchSpeed = 0;
    if (!(obj->kind & 1)) {
        if (obj->x7C == 0) {
            goto move;
        }
burst:
        obj->launchSpeed = 0;
        effect = Effect_alloc();
        if (effect != NULL) {
            Effect_blast_fill(obj, effect);
        }
        obj->flags = 0;
        Shot_free((s32)obj);
        return;
    }
    obj->x7C = 0;
move:
    obj->prevFixed = obj->fixed;
    obj->prevPos = obj->pos;
    obj->color = 0x2C808080;
    if (obj->kind & 0x80) {
        obj->u = Shot06_alt_uv_tbl[obj->frame].u;
        obj->v = Shot06_alt_uv_tbl[obj->frame].v;
    } else {
        obj->u = Shot06_uv_tbl[obj->frame].u;
        obj->v = Shot06_uv_tbl[obj->frame].v;
    }
    Obj_move_accel_limited(obj);
    Vec_fixed_to_short(&obj->prevFixed, &obj->prevPos);
    Vec_fixed_to_short(&obj->fixed, &obj->pos);
    if (Shot06_map_step(obj)) {
        obj->routine = 3;
        obj->xD = 0;
    }
    if (obj->xC >= 0x96) {
        obj->routine = 3;
        obj->xD = 0;
    } else {
        obj->xC++;
    }
    obj->drawX = obj->pos.x;
    obj->drawY = obj->pos.y - 0x10;
    obj->drawZ = obj->pos.z;
    obj->pad75[1] = 0;
}

/* Mode 2: places the sprite where the object is, spawns its blast and frees the shot. */
void Shot06_free(ThrownObject *obj) {
    s32 pad[4];
    void *work;

    obj->texture = 0x3D48000E;
    obj->color = 0x2C808080;
    obj->drawX = obj->pos.x = obj->fixed.x >> 16;
    obj->drawY = obj->pos.y = obj->fixed.y >> 16;
    obj->drawZ = obj->pos.z = obj->fixed.z >> 16;
    if (obj->kind & 0x80) {
        obj->u = Shot06_alt_uv_tbl[obj->frame].u;
        obj->v = Shot06_alt_uv_tbl[obj->frame].v;
    } else {
        obj->u = Shot06_uv_tbl[obj->frame].u;
        obj->v = Shot06_uv_tbl[obj->frame].v;
    }
    obj->radius = 0x20;
    work = Effect_alloc();
    if (work != NULL) {
        Effect_blast_fill(obj, work);
    }
    obj->flags = 0;
    Shot_free((s32)obj);
}

/* Bursts a thrown object: hands its sprite to a free effect and removes it.
   Written out at each place it happens, as the original was: the compiler
   merges the copies, and the way it merges them is what gives the original
   layout. One shared `goto` target merges the other way round and does not match. */
#define BURST_THROWN_OBJECT(obj, effect) \
    effect = Effect_alloc(); \
    if (effect != NULL) { \
        Effect_blast_fill(obj, effect); \
    } \
    obj->flags = 0; \
    Shot_free((s32)obj)

/* Mode 3, lying after the flight. A hit with bit 0x20000000 sends it flying again along the
   player's heading (mode 1); certain other hit bits burst it. It flashes for 30 frames (every
   other frame for the first 15, then every frame) and then bursts. */
void Shot06_lie(ThrownObject *obj) {
    s32 unused[4]; /* Never used, but the original stack frame has room for it. */
    s16 *facing;
    void *effect;
    s8 timer;
    s16 every;

    if (obj->launchSpeed & 0x20000000) {
        facing = &Player_heading;
        obj->speedX = (-rsin(*facing) * 32) >> 4;
        obj->speedY = -0x1000;
        obj->speedZ = (-rcos(*facing) * 32) >> 4;
        obj->xA = 1;
        obj->routine = 1;
        obj->accelX = 0;
        obj->accelY = 0x200;
        obj->accelZ = 0;
        obj->launchSpeed = 0;
    } else if (obj->xA != 0) {
        if (obj->launchSpeed & 0x1C000000) {
            obj->launchSpeed = 0;
            BURST_THROWN_OBJECT(obj, effect);
            return;
        }
    } else if (obj->launchSpeed & 0x1A000000) {
        obj->launchSpeed = 0;
        BURST_THROWN_OBJECT(obj, effect);
        return;
    }
    obj->launchSpeed = 0;
    if (*(s32 *)&obj->speedX != 0 || obj->speedZ != 0) {
        if (obj->kind & 0x80) {
            obj->u = Shot06_alt_uv_tbl[obj->frame].u;
            obj->v = Shot06_alt_uv_tbl[obj->frame].v;
        } else {
            obj->u = Shot06_uv_tbl[obj->frame].u;
            obj->v = Shot06_uv_tbl[obj->frame].v;
        }
    }
    obj->prevFixed = obj->fixed;
    obj->prevPos = obj->pos;
    Obj_move_accel_limited(obj);
    Vec_fixed_to_short(&obj->prevFixed, &obj->prevPos);
    Vec_fixed_to_short(&obj->fixed, &obj->pos);
    Shot06_map_step(obj);
    obj->drawX = obj->pos.x;
    obj->drawY = obj->pos.y - 0x10;
    obj->drawZ = obj->pos.z;
    timer = obj->xD;
    if (timer < 0x1E) {
        every = timer < 0xF ? 1 : -1;
        if (timer & every) {
            if (*(u8 *)&obj->color == 0xFF) {
                obj->color = 0x2C808080;
            } else {
                obj->color = 0x2CFFFFFF;
            }
        }
        obj->xD++;
        return;
    }
    BURST_THROWN_OBJECT(obj, effect);
}
#undef BURST_THROWN_OBJECT

#include "stage_effect_vec.h"
/* Mode 4: copies the current position over the previous ones and rebuilds the picture, and
   marks it visible. It does not move or change mode here. Shot06_init ends in this mode when
   the object is at rest at once; whether anything else sets it is unknown. */
void Shot06_mode4(u8 *actor) {
    EffectVecL unused;
    EffectVecS *pos;
    EffectVecS *old;

    M2C_FIELD(actor, s32 *, 0x88) = 0x3D48000E;
    M2C_FIELD(actor, s32 *, 0x8C) = 0x2C808080;
    M2C_FIELD(actor, s16 *, 0x7C) = 0;
    M2C_FIELD(actor, s8 *, 0x76) = 0;
    Vec_fixed_to_short(actor + 0x1C, actor + 0x14);
    pos = (EffectVecS *) (actor + 0x14);
    old = (EffectVecS *) (actor + 0x90);
    old->x = pos->x;
    old->y = pos->y - 0x10;
    old->z = pos->z;
    *(EffectVecL *) (actor + 0x34) = *(EffectVecL *) (actor + 0x1C);
    *(EffectVecS *) (actor + 0x2C) = *(EffectVecS *) (actor + 0x14);
    if (M2C_FIELD(actor, u8 *, 3) & 0x80) {
        M2C_FIELD(actor, u8 *, 0x96) = Shot06_alt_uv_tbl[M2C_FIELD(actor, s8 *, 0xF)].u;
        M2C_FIELD(actor, u8 *, 0x97) = Shot06_alt_uv_tbl[M2C_FIELD(actor, s8 *, 0xF)].v;
    } else {
        M2C_FIELD(actor, u8 *, 0x96) = Shot06_uv_tbl[M2C_FIELD(actor, s8 *, 0xF)].u;
        M2C_FIELD(actor, u8 *, 0x97) = Shot06_uv_tbl[M2C_FIELD(actor, s8 *, 0xF)].v;
    }
    M2C_FIELD(actor, s16 *, 0x98) = 0x20;
    M2C_FIELD(actor, u8 *, 0) |= 2;
}

#include "stage_landing_effect.h"

void Pl_shot_free(void *);
void Vec_map_reflect(void *, s32);
void Effect19_fill(ThrownObject *, void *);

/* Moves a thrown object against the map and handles what it touched. On the floor it stops
   if its vertical speed is 0xA00 or less, else bounces at five eighths of it with half the
   sideways speed. A touch makes sound 0xB3 and a puff (effect 0x83) with the object's picture.
   In stage 0x0B, on the floor at height -1, it instead frees the object with Pl_shot_free,
   plays sound 0x102 and spawns effect 0x19. Returns 1 once it has stopped. */
s16 Shot06_map_step(ThrownObject *object) {
    extern s8 Game_stage_no;
    s16 landed = 0;
    s32 touched = Obj_map_collide(object);
    LandingEffect *effect;

    if (touched != 0) {
        if (touched & 0x1000) {
            if (ABS_BY_SIGN(object->speedY) <= 0xA00) {
                landed = 1;
                object->speedX = 0;
                object->speedY = 0;
                object->speedZ = 0;
                object->accelX = 0;
                object->accelY = 0;
                object->accelZ = 0;
            } else {
                object->speedY = ABS_BY_SIGN(object->speedY * 0xA0) >> 8;
                object->speedX >>= 1;
                object->speedZ >>= 1;
            }
            if (Game_stage_no == 0xB && object->pos.y == -1) {
                Pl_shot_free(object);
                Sound_call2(0x102, &object->pos);
                effect = Effect_alloc();
                if (effect != 0) {
                    effect->sprite = *(SpriteWords *)&object->texture;
                }
                Effect19_fill(object, effect);
            } else {
                Sound_call2(0xB3, &object->pos);
                effect = Effect_alloc();
                if (effect != 0) {
                    effect->active = 1;
                    effect->kind = 0x83;
                    effect->x3 = 0;
                    effect->sprite = *(SpriteWords *)&object->texture;
                }
            }
        } else {
            if (Game_stage_no != 0xB || object->pos.y != -1) {
                Sound_call2(0xB3, &object->pos);
            }
            effect = Effect_alloc();
            if (effect != 0) {
                effect->active = 1;
                effect->kind = 0x83;
                effect->x3 = 0;
                effect->sprite = *(SpriteWords *)&object->texture;
            }
        }
        Vec_map_reflect(&object->speedX, touched);
    }
    return landed;
}

#define W4A(n) (*(u16 *)((u8 *)object + (n)))
#define W4S(n) (*(s16 *)((u8 *)object + (n)))
#define W4L(n) (*(s32 *)((u8 *)object + (n)))
/* Adds the acceleration (0x4C) to the velocity (0x44), limits each axis to
   0x6000 either way and moves the 16.16 position. The s16 position is not
   updated: the last three lines copy it onto itself, as the original does.
   Declared s32 but returns nothing. */
s32 Obj_move_accel_limited(ThrownObject *object) {
    W4A(0x44) += W4A(0x4C);
    W4A(0x46) += W4A(0x4E);
    W4A(0x48) += W4A(0x50);
    if (W4S(0x44) < -0x6000) {
        W4S(0x44) = -0x6000;
    } else if (W4S(0x44) > 0x6000) {
        W4S(0x44) = 0x6000;
    }
    if (W4S(0x46) < -0x6000) {
        W4S(0x46) = -0x6000;
    } else if (W4S(0x46) > 0x6000) {
        W4S(0x46) = 0x6000;
    }
    if (W4S(0x48) < -0x6000) {
        W4S(0x48) = -0x6000;
    } else if (W4S(0x48) > 0x6000) {
        W4S(0x48) = 0x6000;
    }
    W4L(0x1C) += W4S(0x44) << 8;
    W4L(0x20) += W4S(0x46) << 8;
    W4L(0x24) += W4S(0x48) << 8;
    W4A(0x14) = W4A(0x14);
    W4A(0x16) = W4A(0x16);
    W4A(0x18) = W4A(0x18);
}

#include "stage_w5_request.h"

/* Fills a new effect slot as a blast (effect kind 0x80) at the object's position: variant
   0x42 while the object's byte 0xA is 0, else 2. */
void Effect_blast_fill(ThrownObject *object, void *request) {
#define work ((W5Source *)object)
#define req ((W5Request *)request)
    req->kind = 5;
    req->size = 0x80;
    if (work->state == 0) {
        req->type = 0x42;
    } else {
        req->type = 2;
    }
    req->pos = work->pos;
#undef work
#undef req
}

#include "stage_drop_pos.h"

/* Fills a new effect slot as effect kind 0x19, variant 0, at the object's position. */
void Effect19_fill(ThrownObject *object, void *request) {
    u8 *req = (u8 *)request;

    req[0] = 1;
    req[2] = 0x19;
    req[3] = 0;
    *(DropPos *)(req + 0x38) = *(DropPos *)((u8 *)object + 0x14);
}

#include "stage_st03_pose.h"
extern void (*Shot2D_mode_tbl[])(u8 *);
void RotMatrixYXZ(void *, void *);
void ScaleMatrix(void *, s32 *);

/* Entry of the shot: keeps last frame's pose, runs the mode routine, rebuilds the model matrix
 * at scale 0x200 and queues the test against solid objects. */
void Shot2D_main(u8 *actor) {
    s32 scale[4];

    *(St03Vec *)(actor + 0x2C) = *(St03Vec *)(actor + 0x14);
    *(St03Fix *)(actor + 0x34) = *(St03Fix *)(actor + 0x1C);
    *(St03Vec *)(actor + 0x5C) = *(St03Vec *)(actor + 0x54);
    *(s16 *)(actor + 0xBE) = rand();
    Shot2D_mode_tbl[actor[8]](actor);
    RotMatrixYXZ(actor + 0x54, actor + 0x8C);
    scale[2] = scale[1] = scale[0] = 0x200;
    ScaleMatrix(actor + 0x8C, scale);
    Obj_solid_add(actor, 1, -1, 0x1000008);
}

extern u8 D_8012B6E8[];

/* Mode 0: faces the eighth turn given by byte 0xC, loads the model, sets its body box and starts
 * action 0 of play. */
void Shot2D_init(u8 *actor) {
    s32 scale[4];

    *(St03Vec *)(actor + 0xAC) = *(St03Vec *)(actor + 0x14);
    *(s32 *)(actor + 0x54) = 0;
    *(s32 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x44) = 0;
    *(s32 *)(actor + 0x48) = 0;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x70) = 0;
    *(s32 *)(actor + 0x74) = 0;
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    actor[0] |= 4;
    *(s16 *)(actor + 0x56) = (actor[0xC] << 9) & 0xE00;
    Obj_model_set((s32)actor, 0);
    *(s16 *)(actor + 0xBC) = 0;
    *(s32 *)(actor + 0xC0) = 0;
    RotMatrixYXZ(actor + 0x54, actor + 0x8C);
    scale[2] = scale[1] = scale[0] = 0x200;
    ScaleMatrix(actor + 0x8C, scale);
    *(s16 *)(actor + 0x6E) = 0x400;
    *(u8 **)(actor + 0x78) = D_8012B6E8;
    *(s32 *)(actor + 0x10) = 0;
    actor[8] = 1;
    actor[9] = 0;
    *(u16 *)(actor + 0xA) = 0;
    *(s32 *)(actor + 0xB4) = 0x808080;
}

extern s32 Sce_flag_test(s32);
extern void (*Shot2D_act_tbl[])(u8 *);

/* Mode 1: shows the object once flag 4 (Sce_flag_test) is set, runs the action (byte 9) and goes
 * back to action 0 when the action raises bit 1 of the word at 0xBC. */
void Shot2D_play(u8 *actor) {
    if (Sce_flag_test(4)) {
        actor[0] |= 2;
    }
    Shot2D_act_tbl[actor[9]](actor);
    *(St03Vec *)(actor + 0xAC) = *(St03Vec *)(actor + 0x14);
    if (*(u16 *)(actor + 0xBC) & 1) {
        actor[9] = 0;
        *(u16 *)(actor + 0xA) = 0;
        *(u16 *)(actor + 0xBC) &= 0xFFFE;
    }
}

/* Mode 2: gives the shot's slot back. */
void Shot2D_free(void) {
    Shot_free();
}

/* Action: stays still for 30 frames, then raises the done bit, so it starts over until something
 * else changes the action. */
void Shot2D_act0(u8 *actor) {
    u16 *flags = (u16 *)(actor + 0xBC);

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        *(s16 *)(actor + 0xC0) = 0x1E;
        *(s16 *)(actor + 0x44) = 0;
        *(s16 *)(actor + 0x46) = 0;
        *(s16 *)(actor + 0x48) = 0;
    case 1:
        if (--*(s16 *)&flags[2] < 0) {
            flags[0] |= 1;
        }
        break;
    }
}

s32 Vec_move_by_heading(void *, void *, s32, s16, s32, s32);

typedef struct { s16 x, y, z, pad; } Vec16_8011E36C;
typedef struct { s32 x, y, z, pad; } Vec32_8011E36C;
typedef struct { s16 x, z, width, depth; } Area_8011E36C;

typedef struct {
    u16 flags;
    u16 kind;
    s16 timer;
    u8 pad6[2];
    s16 index;
} Work_8011E36C;

typedef struct {
    u8 flags;
    u8 pad1[9];
    u8 stage;
    u8 padB[4];
    u8 options;
    u8 pad10[4];
    Vec16_8011E36C pos;
    Vec32_8011E36C fixed;
    u8 pad2C[0x44 - 0x2C];
    s16 speedX, speedY, speedZ;
    u8 pad4A[2];
    s16 step;
    u8 pad4E[6];
    s16 tilt;
    s16 angle;
    s16 bank;
    u8 pad5A[0xBC - 0x5A];
    Work_8011E36C work;
} Actor_8011E36C;

typedef struct {
    u8 active;
    u8 pad1;
    u8 kind;
    u8 mode;
    u8 pad4[0x18];
    s16 x, y, z;
} Puff_8011E36C;

/* Action: drives along a list of rectangles (one of two lists, by bit 0x40 of byte 0xF), steering to
 * each in turn, faster when far and slower when near, and ends at the last one. Every fourth frame it
 * leaves four puffs at offsets picked at random from four sets. */
void Shot2D_act1(void *arg) {
    extern Area_8011E36C D_8012B6F4[];
    extern Area_8011E36C D_8012B724[];
    extern Vec16_8011E36C D_8012B74C[][4];
    extern Vec32_8011E36C D_8012BB60;
    extern Vec16_8011E36C D_8012BB70;
    extern Vec16_8011E36C D_8012BB78;
    extern u8 D_8012BB80;
    Actor_8011E36C *actor = arg;
    Work_8011E36C *work = &actor->work;
    Area_8011E36C *area;
    Puff_8011E36C *puff;
    s32 turn;
    u32 dx;
    u32 dz;
    s16 i;
    s32 n;

    switch (actor->stage) {
    case 0:
        actor->stage = 1;
        work->timer = 0x1E;
        actor->flags |= 2;
        if (actor->options & 0x40) {
            actor->speedX = 0;
            D_8012BB80 = 4;
        } else {
            actor->speedX = 0x240;
            D_8012BB80 = 5;
        }
        actor->step = 0x16;
        actor->speedZ = 0;
        work->index = 1;
    case 1:
        if (actor->options & 0x40) {
            area = &D_8012B724[work->index];
        } else {
            area = &D_8012B6F4[work->index];
        }
        D_8012BB70.x = area->x;
        D_8012BB70.y = 0;
        D_8012BB70.z = area->z;
        turn = ((s32 (*)(void *, void *, s32, s32))Vec_turn_step)(&actor->pos, &D_8012BB70, actor->angle, 0x20);
        actor->speedZ = turn * 4;
        actor->bank = (u16)(turn * 8) >> 4;
        actor->angle = (actor->angle + turn) & 0xFFF;
        ((void (*)(void *, s32, s32, s32))Obj_move_by_heading)(actor, actor->speedX, 0, actor->speedZ);
        dx = actor->pos.x - (area->x - (area->width >> 1));
        dz = actor->pos.z - (area->z - (area->depth >> 1));
        if (dx < area->width && dz < area->depth) {
            if (work->index == D_8012BB80) {
                work->flags |= 1;
                actor->speedX = 0;
                actor->speedY = 0;
                actor->speedZ = 0;
                actor->tilt = 0;
                actor->bank = 0;
            }
            work->index++;
        }
        D_8012BB70.x -= actor->pos.x;
        D_8012BB70.z -= actor->pos.z;
        if (D_8012BB70.x * D_8012BB70.x + D_8012BB70.z * D_8012BB70.z > 0x4000) {
            if (actor->speedX < 0x320) {
                actor->speedX += actor->step;
            }
        } else if (actor->speedX > 0x160) {
            actor->speedX -= actor->step;
        }
        break;
    }
    if ((*(u16 *)0x1F800002 & 3) == 0) {
        for (i = 0; i < 4; i++) {
            puff = ((void *(*)(void))Effect_alloc)();
            if (puff == NULL) {
                break;
            }
            puff->active = 1;
            puff->kind = 0x83;
            puff->mode = 1;
            D_8012BB78 = actor->pos;
            D_8012BB60 = actor->fixed;
            n = i * 8 + (work->kind & 3) * 32;
            ((void (*)(void *, void *, s32, s32, s32, s32))Vec_move_by_heading)(&D_8012BB78, &D_8012BB60, actor->angle, (*(Vec16_8011E36C *)(n + (u8 *)D_8012B74C)).x, (*(Vec16_8011E36C *)(n + (u8 *)D_8012B74C)).y, (*(Vec16_8011E36C *)(n + (u8 *)D_8012B74C)).z);
            puff->x = D_8012BB78.x;
            puff->y = D_8012BB78.y;
            puff->z = D_8012BB78.z;
        }
    }
}

extern void (*Shot0F_mode_tbl[])(u8 *, u8 *);

/* Entry of shot 0x0F, a flying object that can be shot down: runs the mode with
   its extra record at 0xCC, then adds a hit sphere of radius 0x200 that takes
   the hits and clears the hit word. */
void Shot0F_main(u8 *actor) {
    *(s32 *)(actor + 0xB4) = 0x808080;
    Shot0F_mode_tbl[actor[8]](actor, actor + 0xCC);
    Hit_sphere_add(actor + 0x14, 0x200, 0, 0x8000, actor[1], (s32)(actor + 0xDC), 0x04880000, 0, 0x80);
    *(s32 *)(actor + 0xDC) = 0;
}

#include "stage_hover_11e7e8.h"
extern s16 Sin64_tbl[];
extern u8 Shot0F_body_box[];
void Shot0F_matrix_set(u8 *actor);

/* Mode 0. First places the object, loads the model and box and gives it 0x180
   life; then bobs on the spot until no scene is running and goes to mode 1. */
void Shot0F_init(u8 *actor, Hover11E7E8 *hover) {
    switch (actor[9]) {
    case 0:
        *(s16 *)(actor + 0x14) = 0x870;
        *(s16 *)(actor + 0x16) = -0x610;
        *(s16 *)(actor + 0x18) = -0x328;
        *(s16 *)(actor + 0x54) = 0;
        *(s16 *)(actor + 0x56) = 0x400;
        *(s16 *)(actor + 0x58) = 0;
        actor[0] |= 6;
        *(ShortPos11E7E8 *)(actor + 0xAC) = *(ShortPos11E7E8 *)(actor + 0x14);
        Obj_model_set((s32)actor, 0);
        *(s32 *)(actor + 0xB4) = 0x808080;
        *(u8 **)(actor + 0x78) = Shot0F_body_box;
        actor[0xD] = 0;
        actor[0xC] = 0;
        hover->active = 1;
        hover->phase = 0;
        hover->b = 0x180;
        hover->a = 0x180;
        actor[0xA] = 0;
        actor[9]++;
        break;
    case 1:
        *(ShortPos11E7E8 *)(actor + 0x2C) = *(ShortPos11E7E8 *)(actor + 0x14);
        *(LongPos11E7E8 *)(actor + 0x34) = *(LongPos11E7E8 *)(actor + 0x1C);
        *(ShortPos11E7E8 *)(actor + 0x5C) = *(ShortPos11E7E8 *)(actor + 0x54);
        *(s16 *)(actor + 0x16) = ((Sin64_tbl[hover->phase] * 0x10) >> 12) - 0x610;
        hover->phase = (hover->phase + 1) & 0x3F;
        if (Scene_work[0] == 0) {
            actor[9] = 0;
            actor[0xA] = 0;
            actor[8]++;
        }
        break;
    }
    *(s32 *)(actor + 0x1C) = *(s16 *)(actor + 0x14) << 16;
    *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
    *(s32 *)(actor + 0x24) = *(s16 *)(actor + 0x18) << 16;
    Shot0F_matrix_set(actor);
    *(ShortPos11E7E8 *)(actor + 0xAC) = *(ShortPos11E7E8 *)(actor + 0x14);
    Shadow_queue_obj((UpdateActor *)actor, 0x12C, 0x200, 0);
}

void Shot0F_damage_take(u8 *, s16 *);

/* Mode 1: the way onto its circle, while it can be damaged. Goes to height -0xC00,
   flies in along x, turns round a circle of radius 0xB00 to heading 0x800 and
   leaves along z; past z 0x1000 it is on mode 2's circle and goes to mode 2. */
void Shot0F_play(u8 *work, s16 *path) {
    typedef struct { s16 x, y, z, pad; } SVec8011EA08;
    typedef struct { s32 x, y, z, pad; } Vec8011EA08;

    *(SVec8011EA08 *)(work + 0x2C) = *(SVec8011EA08 *)(work + 0x14);
    *(Vec8011EA08 *)(work + 0x34) = *(Vec8011EA08 *)(work + 0x1C);
    *(SVec8011EA08 *)(work + 0x5C) = *(SVec8011EA08 *)(work + 0x54);
    Shot0F_damage_take(work, path);
    switch (work[9]) {
    case 0:
        *(s16 *)(work + 0x16) = -0xC00;
        work[9]++;
        break;
    case 1:
        *(u16 *)(work + 0x14) -= 0xC;
        *(s16 *)(work + 0x16) = ((Sin64_tbl[path[2]] * 0x10) >> 12) - 0xC00;
        path[2] = (path[2] + 1) & 0x3F;
        if (*(s16 *)(work + 0x14) < 0) {
            *(s16 *)(work + 0x14) = 0;
            path[1] = 0x800;
            work[9]++;
        }
        break;
    case 2:
        path[1] = (path[1] + 2) & 0xFFF;
        *(u16 *)(work + 0x56) = (*(u16 *)(work + 0x56) + 2) & 0xFFF;
        *(s16 *)(work + 0x14) = (rsin(path[1]) * 0xB00) >> 12;
        *(s16 *)(work + 0x18) = ((rcos(path[1]) * 0xB00) >> 12) + 0x7D8;
        *(s16 *)(work + 0x16) = ((Sin64_tbl[path[2]] * 0x10) >> 12) - 0xC00;
        path[2] = (path[2] + 1) & 0x3F;
        if (*(s16 *)(work + 0x56) == 0x800) {
            work[9]++;
        }
        break;
    case 3:
        *(u16 *)(work + 0x18) += 0xC;
        *(s16 *)(work + 0x16) = ((Sin64_tbl[path[2]] * 0x10) >> 12) - 0xC00;
        path[2] = (path[2] + 1) & 0x3F;
        if (*(s16 *)(work + 0x18) > 0x1000) {
            *(s16 *)(work + 0x14) = -0xB00;
            *(s16 *)(work + 0x16) = -0xC00;
            *(s16 *)(work + 0x18) = 0x1000;
            *(s16 *)(work + 0x56) = 0x800;
            *(s16 *)(work + 0x54) = 0;
            *(s16 *)(work + 0x58) = 0;
            path[1] = 0xC00;
            work[9] = 0;
            work[8]++;
        }
        break;
    }
    *(s32 *)(work + 0x1C) = *(s16 *)(work + 0x14) << 16;
    *(s32 *)(work + 0x20) = *(s16 *)(work + 0x16) << 16;
    *(s32 *)(work + 0x24) = *(s16 *)(work + 0x18) << 16;
    Shot0F_matrix_set(work);
    *(SVec8011EA08 *)(work + 0xAC) = *(SVec8011EA08 *)(work + 0x14);
}

#include "stage_bob_8011ed24.h"

/* Mode 2: flies round a circle of radius 0xB00 about (0, 0x1000), bobbing, for as
   long as it lasts; it can still be damaged. */
void Shot0F_circle(u8 *actor, s16 *bob) {
    *(Vec8011ED24 *)(actor + 0x2C) = *(Vec8011ED24 *)(actor + 0x14);
    *(Fixed8011ED24 *)(actor + 0x34) = *(Fixed8011ED24 *)(actor + 0x1C);
    *(Vec8011ED24 *)(actor + 0x5C) = *(Vec8011ED24 *)(actor + 0x54);
    Shot0F_damage_take(actor, bob);
    bob[1] = (bob[1] + 2) & 0xFFF;
    *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + 2) & 0xFFF;
    *(s16 *)(actor + 0x14) = (u32)(rsin(bob[1]) * 11) >> 4;
    *(s16 *)(actor + 0x18) = ((rcos(bob[1]) * 0xB00) >> 12) + 0x1000;
    *(s16 *)(actor + 0x16) = ((Sin64_tbl[bob[2]] * 0x10) >> 12) - 0xC00;
    bob[2] = (bob[2] + 1) & 0x3F;
    *(s32 *)(actor + 0x1C) = *(s16 *)(actor + 0x14) << 16;
    *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
    *(s32 *)(actor + 0x24) = *(s16 *)(actor + 0x18) << 16;
    Shot0F_matrix_set(actor);
    *(Vec8011ED24 *)(actor + 0xAC) = *(Vec8011ED24 *)(actor + 0x14);
}

void Sce_karma_add(s32);
void Vec_offset_by_heading(void *, s16, s32, s32, s32);
/* Takes the hits on the flying object and runs what follows losing all its life.
   A hit of the right class takes life and flashes it; at 0 it stops counting,
   adds karma entry 0x1B and starts the steps at byte 0xA: a blast behind it
   every 5 frames for 0x15 frames, then an effect of kind 0xB every frame. */
void Shot0F_damage_take(u8 *work, s16 *damageRec) {
    s32 offset[4];
    s16 pos[4];
    u8 *effect;
    u32 damage = *(s32 *)((u8 *)damageRec + 0x10) & 0xFFFFFF;

    if (damage != 0 && (*(s32 *)((u8 *)damageRec + 0x10) & 0x38000000)) {
        if (*(u16 *)damageRec & 1) {
            *(s32 *)((u8 *)damageRec + 0xC) = *(s32 *)((u8 *)damageRec + 8);
            *(s32 *)((u8 *)damageRec + 8) -= damage;
            if (*(s32 *)((u8 *)damageRec + 8) <= 0) {
                *(u16 *)damageRec &= 0xFFFE;
                work[0xC] = 0;
                work[0xA] = 1;
                Sce_karma_add(0x1B);
            }
            Sound_call2(0xA0, work + 0x14);
            *(s32 *)(work + 0xB4) = 0xFFFFFF;
        } else {
            Sound_call2(0x9B, work + 0x14);
        }
    }
    switch (work[0xA]) {
    case 0:
        break;
    case 1:
        if ((s8)(*(s8 *)(work + 0xC) % 5) == 0) {
            effect = Effect_alloc();
            if (effect != NULL) {
                s16 roll = rand();

                effect[0] = 5;
                effect[2] = 0x80;
                effect[3] = 0x41;
                effect[0xD] = 1;
                Vec_offset_by_heading(offset, *(s16 *)(work + 0x56), -0x2000, 0, 0);
                Vec_fixed_to_short(offset, pos);
                if (!(roll & 1)) {
                    pos[0] += (roll >> 2) & 0xF;
                } else {
                    pos[0] -= (roll >> 2) & 0xF;
                }
                /* Both arms add: bit 1 looks meant as the sign of z, as bit 0 is of x. */
                if ((roll >> 1) & 1) {
                    pos[2] += (roll >> 6) & 0xF;
                } else {
                    pos[2] += (roll >> 6) & 0xF;
                }
                *(u16 *)(effect + 0x38) = *(u16 *)(work + 0x14) + pos[0];
                *(u16 *)(effect + 0x3C) = *(u16 *)(work + 0x18) + pos[2];
                *(u16 *)(effect + 0x3A) = *(u16 *)(work + 0x16) + ((roll >> 8) & 0xF);
            }
        }
        work[0xC]++;
        if (*(s8 *)(work + 0xC) == 0x15) {
            work[0xA]++;
        }
        break;
    case 2:
        effect = Effect_alloc();
        if (effect != NULL) {
            effect[0] = 1;
            effect[2] = 0xB;
            effect[3] = 3;
            effect[0xE] = 0x28;
            effect[0xC] = 0;
            effect[0xD] = 0;
            effect[0xF] = 0xC;
            Vec_offset_by_heading(offset, *(s16 *)(work + 0x56), -0x2000, 0, 0);
            Vec_fixed_to_short(offset, pos);
            *(u16 *)(effect + 0x1C) = *(u16 *)(work + 0x14) + pos[0];
            *(u16 *)(effect + 0x1E) = *(u16 *)(work + 0x16);
            *(u16 *)(effect + 0x20) = *(u16 *)(work + 0x18) + pos[2];
            effect[9] = rand() & 0xF;
        }
        break;
    }
}

#include "stage_vec_11f1b4.h"
extern Vec11F1B4 D_80100474;
extern u16 Shot0F_roll_tbl[];
void func_8007BE08(s32, void *);

/* Rebuilds the object's matrix at scale 0x200 with its heading and roll. Once it
   is out of life (byte 0xA not 0) the roll rocks through a table of 36 angles. */
void Shot0F_matrix_set(u8 *actor) {
    Vec11F1B4 scale = D_80100474;

    if (actor[0xA] != 0) {
        *(u16 *)(actor + 0x58) = Shot0F_roll_tbl[actor[0xD] % 36];
        actor[0xD]++;
    }
    *(s32 *)(actor + 0x8C) = 0x1000;
    *(s32 *)(actor + 0x90) = 0;
    *(s32 *)(actor + 0x94) = 0x1000;
    *(s32 *)(actor + 0x98) = 0;
    *(s32 *)(actor + 0x9C) = 0x1000;
    *(s32 *)(actor + 0xA0) = 0;
    *(s32 *)(actor + 0xA4) = 0;
    *(s32 *)(actor + 0xA8) = 0;
    ScaleMatrix(actor + 0x8C, (s32 *)&scale);
    RotMatrixY(*(s16 *)(actor + 0x56), actor + 0x8C);
    func_8007BE08(*(s16 *)(actor + 0x58), actor + 0x8C);
}

/* Entry: runs the mode routine. */
void Shot10_main(u8 *obj) {
    Shot10_mode_tbl[obj[0x8]](obj);
}

extern u8 *Scene_actors;
extern s32 D_8012B838[];

/* Mode 0: takes the position of the actor in scene slot 0, loads the model,
   builds an unturned matrix at scale 0x200 and goes to mode 1. */
void Shot10_init(u8 *actor) {
    u8 *owner = Scene_actors;

    *(EffectVecS *) (actor + 0x14) = *(EffectVecS *) (owner + 0x14);
    *(EffectVecL *) (actor + 0x1C) = *(EffectVecL *) (owner + 0x1C);
    actor[0] |= 6;
    Obj_model_set((s32) actor, 0);
    *(s32 *) (actor + 0xB4) = 0x808080;
    *(s32 *) (actor + 0x78) = 0;
    *(s32 *) (actor + 0x8C) = 0x1000;
    *(s32 *) (actor + 0x90) = 0;
    *(s32 *) (actor + 0x94) = 0x1000;
    *(s32 *) (actor + 0x98) = 0;
    *(s32 *) (actor + 0x9C) = 0x1000;
    *(s32 *) (actor + 0xA0) = 0;
    *(s32 *) (actor + 0xA4) = 0;
    *(s32 *) (actor + 0xA8) = 0;
    actor[8]++;
    ScaleMatrix(actor + 0x8C, D_8012B838);
    *(EffectVecS *) (actor + 0xAC) = *(EffectVecS *) (actor + 0x14);
}

#include "stage_w5_copy_8011f3dc.h"

/* Mode 1: stays at the position of the actor in scene slot 0, with no roll. */
void Shot10_play(u8 *actor) {
    u8 *owner = Scene_actors;

    *(Pair_8011F3DC *)(actor + 0x14) = *(Pair_8011F3DC *)(owner + 0x14);
    *(Rect_8011F3DC *)(actor + 0x1C) = *(Rect_8011F3DC *)(owner + 0x1C);
    *(s16 *)(actor + 0x58) = 0;
    *(Pair_8011F3DC *)(actor + 0xAC) = *(Pair_8011F3DC *)(actor + 0x14);
}

#include "stage_home_vec.h"

/* Mode 2: stays at the position of the actor in scene slot 0, and is drawn 8 to
   one side and the other on alternate frames, so it shakes. */
void Shot10_shake(u8 *work) {
    extern u8 *Scene_actors;
    u8 *owner = Scene_actors;

    *(HomeShortVec *)(work + 0x14) = *(HomeShortVec *)(owner + 0x14);
    *(HomeLongVec *)(work + 0x1C) = *(HomeLongVec *)(owner + 0x1C);
    work[0xC] ^= 1;
    *(HomeShortVec *)(work + 0xAC) = *(HomeShortVec *)(work + 0x14);
    if (work[0xC] & 1) {
        *(u16 *)(work + 0xAC) += 8;
    } else {
        *(u16 *)(work + 0xAC) -= 8;
    }
}

/* Runs the routine for the variant byte. */
void Shot11_main(u8 *obj) {
    D_8012B848[obj[0x3]](obj);
}

#ifndef STAGE_VEC_PAIR_H
#define STAGE_VEC_PAIR_H
#include "types.h"
typedef struct { s16 x, y, z, pad; } StepVec16;
typedef struct { s32 x, y, z, pad; } StepVec32;
#endif

extern void (*D_8012B850[])(u8 *);

/* Variant 0 of shot kind 0x11: keeps the last position and angles, runs the mode,
   builds the matrix, then queues the object for the test against solid objects
   (flag bit 0) and its shadow (flag bit 1). */
void Shot11_path_main(u8 *actor) {
    s32 scale[3];

    *(StepVec16 *)(actor + 0x2C) = *(StepVec16 *)(actor + 0x14);
    *(StepVec32 *)(actor + 0x34) = *(StepVec32 *)(actor + 0x1C);
    *(StepVec16 *)(actor + 0x5C) = *(StepVec16 *)(actor + 0x54);
    D_8012B850[actor[8]](actor);
    RotMatrixYXZ(actor + 0x54, actor + 0x8C);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(actor + 0x8C, scale);
    *(StepVec16 *)(actor + 0xAC) = *(StepVec16 *)(actor + 0x14);
    if (actor[0] & 1) {
        Obj_solid_add((UpdateActor *)actor, 1, -1, 0x01000008);
    }
    if (actor[0] & 2) {
        Shadow_queue_obj((UpdateActor *)actor, 0x104, 0x200, 1);
    }
}

extern u8 Shot11_body_box[];
extern u8 D_8012B904[];
void Shot11_path_play(void *);

typedef struct { u8 b[8]; } Bytes8_80110D70;

/* Part of the init below: sets top speed, animation and box pointers, mode 1 and grey tint, marks all
   four places blocked and runs the play routine once. The name says fade, but nothing fades. */
static inline void StartFade_80110D70(u8 *p) {
    *(s16 *)(p + 0x6E) = 0x400;
    *(void **)(p + 0x78) = Shot11_body_box;
    *(void **)(p + 0x10) = D_8012B904;
    p[8] = 1;
    p[9] = 0;
    *(s32 *)(p + 0xB4) = 0x808080;
    p[0xEE] = 0xF;
    p[0xEF] = 0;
    p[0xF0] = 0;
    p[0xF1] = 0;
    p[0xF2] = 0;
    Shot11_path_play(p);
}

/* Init of the path driver: zeroes its turn and speed, takes a model, starts at path point 1 with
   top speed 0x140; sets the hit box, life 0x400, mode 1 and all four places blocked, then runs
   the play routine once (the inline helper's "fade" is not what it does). */
void Shot11_path_init(u8 *actor) {
    s32 scale[4];

    *(Bytes8_80110D70 *)(actor + 0xAC) = *(Bytes8_80110D70 *)(actor + 0x14);
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x56) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x44) = 0;
    *(s32 *)(actor + 0x48) = 0;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x70) = 0;
    *(s32 *)(actor + 0x74) = 0;
    *(s16 *)(actor + 0x4C) = 2;
    Obj_model_set((s32)actor, 0);
    actor[0xEC] = 1;
    *(s16 *)(actor + 0xEA) = 0x140;
    RotMatrixYXZ(actor + 0x54, actor + 0x8C);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(actor + 0x8C, scale);
    StartFade_80110D70(actor);
}

#include "stage_player_hold.h"

extern s16 D_800B521E;
extern u16 D_800B5260;
extern void (*Shot11_path_act_tbl[])();
extern u8 Shot11_hint_tbl[];

/* Mode 1 of the path variant, only while byte 0xC is 0: runs the action, then speaks. Message 0x15
 * once when the player's life is under half; a list of three hints, one each time player byte 0x71
 * turns negative; and when the player examines it, message 0x13 with input off, then mode 3. */
void Shot11_path_play(void *arg) {
    u8 *shot = arg;
    u8 *work = shot + 0xCC;
    PlayerHold *player = (PlayerHold *)&Player_work;
    u8 hint;

    if (*(s8 *)(shot + 0xC) != 0) {
        return;
    }
    Shot11_blocked_update(shot);
    Shot11_path_act_tbl[shot[9]](shot);
    if (shot[0xF0] == 0 && D_800B521E < (s16)D_800B5260 / 2 && !(*(s32 *)&Moji_flag & 0x08000000)) {
        MojiTaskExec2(0, 0x15);
        shot[0xF0] = 1;
    }
    if (work[0x25] != 0 && player->flags71 >= 0) {
        work[0x25] = 0;
    }
    if (player->flags71 < 0 && work[0x25] == 0 && !(*(s32 *)&Moji_flag & 0x08000000)) {
        MojiTaskExec2(0, Shot11_hint_tbl[work[0x26]]);
        hint = work[0x26];
        work[0x25] = 1;
        if (hint != 2) {
            work[0x26] = hint + 1;
        }
    }
    if (player->held == shot) {
        player->held = 0;
        if (!(*(s32 *)&Moji_flag & 0x08000000)) {
            player->flagsBD |= 0x40;
            Pl_control_take_try(player);
            MojiTaskExec2(0, 0x13);
            shot[8] = 3;
            shot[9] = 0;
        }
    }
}

/* Mode 2: gives the shot's slot back. */
void func_8011F968(void) {
    Shot_free();
}

extern s16 Area_change_pos;
extern s16 Area_change_pos_y;
extern s16 Area_change_pos_z;
extern s16 Area_change_heading;
extern s8 Area_change_state;
extern s8 Area_change_pos_from_list;
extern s8 Area_change_stage_no;
extern s8 Area_change_area_no;
extern s8 Area_change_fade_in;
extern u8 Area_change_fade_out;
extern u8 Game_exit_stage_no, Game_exit_area_no;
extern s16 Screen_fade_state;
s32 Screen_fade_start();
s32 Pl_control_return();

typedef struct {
    u8 pad0[9];
    u8 step;
} Actor_8011F988;

/* Mode 3 of the path driver, once no message is up: starts fade 0xA, asks for a change to stage 3
   area 1 and, when that has gone through and the fade is over, calls Pl_control_return on the player. */
void Shot11_path_leave(void *arg) {
#define actor ((Actor_8011F988 *)arg)

    if (*(s32 *)&Moji_flag & 0x08000000) {
        return;
    }
    if (actor->step == 0) {
        ((void (*)(s32))Screen_fade_start)(0xA);
        actor->step++;
    } else if (actor->step == 1) {
        *(s8 *)&Area_change_state = 1;
        *(s8 *)&Area_change_stage_no = 3;
        *(s8 *)&Area_change_area_no = 1;
        *(s8 *)&Area_change_pos_from_list = 0;
        *(s16 *)&Area_change_pos = -0xCA0;
        *(s16 *)&Area_change_pos_y = -1;
        *(s16 *)&Area_change_pos_z = 0x600;
        *(s16 *)&Area_change_heading = 0xC00;
        *(u8 *)&Area_change_fade_out = 0xFF;
        *(s8 *)&Area_change_fade_in = 2;
        *(s8 *)&Game_exit_stage_no = 3;
        *(s8 *)&Game_exit_area_no = 1;
        actor->step++;
    } else if (*(s8 *)&Area_change_state == 2 && *(s16 *)&Screen_fade_state == 0) {
        *(s8 *)&Area_change_state += 1;
        ((void (*)(void *))Pl_control_return)(&Player_work);
    }
}
#undef actor

extern PathPoint Shot11_path_tbl[];

s32 Vec_distance(PathPoint *from, PathPoint *to);

/* Path action: turns at once to face the next path point, stores the length of that stretch and
   starts driving (action 1). */
void Shot11_path_act_aim(PathActor *actor) {
    actor->angle = Vec_heading(&actor->pos, &Shot11_path_tbl[actor->pathIndex]) & 0xFFF;
    actor->step = 1;
    actor->remaining = actor->distance =
        Vec_distance(&Shot11_path_tbl[actor->pathIndex - 1], &Shot11_path_tbl[actor->pathIndex]);
}

void Shot11_block_break_try(BOSS_WORK *work);
/* Action 1 of the path variant: speeds up to the value at 0xEA, moves and breaks what block it hits.
 * When the distance to the path point grows again the point is passed: take the next one and go to
 * action 2 to turn to it, or to action 3 at point 0xD. */
void Shot11_path_act_drive(u8 *shot) {
    s16 speed;
    s32 distance;
    s32 angle;
    s32 turnGap;

    speed = M2C_FIELD(shot, s16 *, 0x44);
    if (speed != M2C_FIELD(shot, s16 *, 0xEA)) {
        M2C_FIELD(shot, s16 *, 0x44) = speed + M2C_FIELD(shot, u16 *, 0x4C);
    }
    ((void (*)(void *, s32, s32, s32)) Obj_move_by_heading)(shot, M2C_FIELD(shot, s16 *, 0x44), 0, 0);
    ((void (*)(void *)) Shot11_block_break_try)(shot);
    M2C_FIELD(shot, s32 *, 0xE0) = M2C_FIELD(shot, s32 *, 0xDC);
    distance = ((s32 (*)(void *, void *)) Vec_distance)((void *) (shot + 0x14), ((u8 *) Shot11_path_tbl + M2C_FIELD(shot, u8 *, 0xEC) * 8));
    M2C_FIELD(shot, s32 *, 0xDC) = distance;
    if (M2C_FIELD(shot, s32 *, 0xE0) < distance) {
        if (++M2C_FIELD(shot, u8 *, 0xEC) == 0xD) {
            M2C_FIELD(shot, u8 *, 9) = 3;
            M2C_FIELD(shot, u16 *, 0x4C) = 0x200;
            ((void (*)(s32, void *)) Sound_call2)(0x180, (s16 *) (shot + 0x14));
        } else {
            M2C_FIELD(shot, u8 *, 9) = 2;
            angle = ((s32 (*)(void *, void *)) Vec_heading)((s16 *) (shot + 0x14), ((u8 *) Shot11_path_tbl + M2C_FIELD(shot, u8 *, 0xEC) * 8)) & 0xFFF;
            M2C_FIELD(shot, s16 *, 0xE4) = angle;
            turnGap = __builtin_abs(M2C_FIELD(shot, s16 *, 0x56) - angle) & 0xFFF;
            M2C_FIELD(shot, s16 *, 0xE6) = turnGap;
            if (turnGap >= 0x800) {
                M2C_FIELD(shot, s16 *, 0xE6) = 0x1000 - turnGap;
            }
            M2C_FIELD(shot, s16 *, 0xE8) = M2C_FIELD(shot, s16 *, 0xE6) / 2;
        }
    }
}

typedef struct {
    u8 pad0[0x18];
    s16 heading;
    s16 limit, reach;
    u8 pad1E[2];
    u8 point;
} Patrol_80109974;

typedef struct {
    u8 pad0[9];
    u8 stage;
    u8 padA[0xA];
    s16 pos[4];
    u8 pad1C[0x44 - 0x1C];
    s16 speed;
    u8 pad46[6];
    s16 accel;
    u8 pad4E[8];
    s16 angle;
    u8 pad58[0xCC - 0x58];
    Patrol_80109974 patrol;
} Actor_80109974;

#define ABS_80109974(x) __builtin_abs(x)
#define ARRIVE_80109974() \
    actor->angle = actor->patrol.heading; \
    actor->stage = 3; \
    Shot11_path_act_point(actor)

/* Path action: turns toward the new heading 0x14 a frame, the short way round, while driving on;
   on arrival it runs action 3. It compares the whole turn with half of it and neither changes here,
   so it slows down through any turn above 0 (possibly a fault of the original).
   The arrival is written out in all four arms and the frame has 40 unused bytes: both for the match. */
void Shot11_path_act_turn(Actor_80109974 *actor) {
    Patrol_80109974 *patrol = &actor->patrol;

    if (ABS_80109974(actor->angle - actor->patrol.heading) >= 0x800) {
        if (actor->patrol.heading < actor->angle) {
            actor->angle = (actor->angle + 0x14) & 0xFFF;
            if (ABS_80109974(actor->angle - actor->patrol.heading) < 0x800 && actor->angle >= actor->patrol.heading) {
                ARRIVE_80109974();
            }
        } else {
            actor->angle = (actor->angle - 0x14) & 0xFFF;
            if (ABS_80109974(actor->angle - actor->patrol.heading) < 0x800 && actor->patrol.heading >= actor->angle) {
                ARRIVE_80109974();
            }
        }
    } else {
        if (actor->patrol.heading < actor->angle) {
            actor->angle = (actor->angle - 0x14) & 0xFFF;
            if (actor->patrol.heading >= actor->angle) {
                ARRIVE_80109974();
            }
        } else {
            actor->angle = (actor->angle + 0x14) & 0xFFF;
            if (actor->angle >= actor->patrol.heading) {
                ARRIVE_80109974();
            }
        }
    }
    if (patrol->limit > patrol->reach) {
        actor->speed -= actor->accel;
    } else {
        actor->speed += actor->accel;
    }
    Obj_move_by_heading(actor, actor->speed, 0, 0);
    Shot11_block_break_try(actor);
    patrol->heading = Vec_heading(actor->pos, &Shot11_path_tbl[patrol->point]) & 0xFFF;
}
#undef ABS_80109974
#undef ARRIVE_80109974

RODATA_FILE(09);
RODATA_WORDS(D_80100474, "0x00000200, 0x00000200, 0x00000200, 0x00000000");
extern u8 Game_exit_stage_no, Game_exit_area_no;
void Cd_xa_seek(s32);

/* A point of the path. The table starts one point before the path itself. */
typedef struct {
    s16 x, y, z, pad;
} PathPoint_80123A20;
extern PathPoint_80123A20 D_8012B87C[];

/* The part of the actor that follows the scripted path, at actor + 0xCC. */
typedef struct {
    u8 pad0[0x10];
    s32 distance, remaining;
    u8 pad18[0x20 - 0x18];
    u8 pathIndex;
    s8 wait;
    u8 blocked; /* one bit for each place on the path where it has to wait */
    u8 warned;
} PathScript_80123A20;

typedef struct {
    u8 pad0[3];
    u8 x3;
    u8 pad4[4];
    u8 routine, step, stage;
    u8 padB[0x14 - 0xB];
    PathPoint_80123A20 pos;
    u8 pad1C[0x44 - 0x1C];
    s16 speed;
    u8 pad46[0x4C - 0x46];
    s16 slowdown;
    u8 pad4E[0xCC - 0x4E];
    PathScript_80123A20 script;
} ScriptedActor_80123A20;

#define TALKING_80123A20 (*(s32 *)&Moji_flag & 0x08000000)

/* Waits at a path point while its bit is set, sounding the horn once, and
   moves on to the next point as soon as it is clear. */
#define WAIT_WHILE_BLOCKED_80123A20(bit) \
    if (!(script->blocked & (bit))) { \
        actor->stage++; \
    } else { \
        if (script->warned == 0) { \
            Sound_call2(0x17D, (void *)&actor->pos); \
            script->warned = 1; \
        } \
        actor->speed = 0; \
    } \
    if (actor->stage != 0) { \
        actor->step = 0; \
        if (actor->speed == 0) { \
            Sound_call2(0x17C, (void *)&actor->pos); \
        } \
        script->warned = 0; \
        Shot11_path_act_aim((void *)actor); \
        actor->stage = 0

/* Path action at a path point: points 5 7 and 10 wait while that place is blocked, 2 shows messages
   around a wait, 12 talks, backs up and then charges at top speed 0x400, and after point 13 it brakes to a
   stop, becomes variant 1 and sets the game-exit stage and area. Others just drive on.
   The three waits are written out three times for the match. */
void Shot11_path_act_point(ScriptedActor_80123A20 *actor) {
    PathScript_80123A20 *script = &actor->script;

    switch (actor->script.pathIndex) {
    case 2:
        if (actor->stage == 0) {
            if (!TALKING_80123A20) {
                MojiTaskExec2(0, 0x17);
                actor->speed = 0;
                actor->stage++;
            }
        } else if (actor->stage == 1) {
            if (!(script->blocked & 1) && !TALKING_80123A20) {
                actor->stage++;
                Cd_xa_seek(0x140006);
            }
        } else if (actor->stage == 2) {
            MojiTaskExec2(0, 0x16);
            actor->stage++;
        } else if (actor->stage == 3) {
            if (!TALKING_80123A20) {
                actor->step = 0;
                Sound_call2(0x17C, (void *)&actor->pos);
                actor->speed = 0;
                Shot11_path_act_aim((void *)actor);
                actor->stage = 0;
            }
        }
        break;
    case 5:
        WAIT_WHILE_BLOCKED_80123A20(2);
        }
        break;
    case 7:
        WAIT_WHILE_BLOCKED_80123A20(4);
        }
        break;
    case 10:
        WAIT_WHILE_BLOCKED_80123A20(8);
            Cd_xa_seek(0x140009);
        }
        break;
    case 12:
        if (actor->stage == 0) {
            if (script->warned == 0) {
                Sound_call2(0x17D, (void *)&actor->pos);
                script->warned = 1;
            }
            if (!TALKING_80123A20) {
                actor->stage++;
                MojiTaskExec2(0, 0x18);
                script->remaining = script->distance =
                    Vec_distance((void *)&D_8012B87C[script->pathIndex], (void *)&D_8012B87C[script->pathIndex + 2]);
                actor->speed = 0;
            }
        } else if (actor->stage == 1) {
            if (!TALKING_80123A20) {
                actor->step = 4;
                Sound_call2(0x17B, (void *)&actor->pos);
                actor->stage++;
            }
        } else if (script->wait != 0) {
            script->wait--;
        } else {
            actor->step = 1;
            actor->slowdown = 0xF;
            Sound_call2(0x17E, (void *)&actor->pos);
            actor->stage = 0;
        }
        break;
    case 13:
        if (actor->speed > 0) {
            Obj_move_by_heading((void *)actor, actor->speed, 0, 0);
            actor->speed -= actor->slowdown;
        } else {
            actor->x3 = 1;
            actor->speed = 0;
            actor->routine = 0;
            actor->step = 0;
            actor->stage = 0;
            Game_exit_stage_no = 0xC;
            Game_exit_area_no = 0;
        }
        break;
    default:
        actor->step = 0;
        Shot11_path_act_aim((void *)actor);
        break;
    }
}

s32 Vec_move_by_heading(void *, void *, s32, s16, s32, s32);
extern u8 D_8012B88C[][8];

/* Path action: reverses, swinging its heading to 0x800, until it is close to the point after the
   one it is heading for; then stops, waits 60 frames in action 3 and may drive at speed 0x400. */
void Shot11_path_act_reverse(u8 *work) {
    u8 *st = work + 0xCC;
    u8 *pos;

    if (M2C_FIELD(work, s16 *, 0x44) != 0x140) {
        M2C_FIELD(work, s16 *, 0x44) += M2C_FIELD(work, u16 *, 0x4C);
    }
    if (M2C_FIELD(work, s16 *, 0x56) != 0x800) {
        M2C_FIELD(work, s16 *, 0x56) -= 0xA;
        if (M2C_FIELD(work, s16 *, 0x56) < 0x800) {
            M2C_FIELD(work, s16 *, 0x56) = 0x800;
        }
    }
    pos = work + 0x14;
    Vec_move_by_heading(pos, work + 0x1C, M2C_FIELD(work, s16 *, 0x56) + 0x800, M2C_FIELD(work, s16 *, 0x44), 0, 0);
    Shot11_block_break_try((void *)work);
    M2C_FIELD(st, s32 *, 0x10) = Vec_distance((void *)pos, (void *)D_8012B88C[st[0x20]]);
    if (M2C_FIELD(st, s32 *, 0x10) < 0x25D) {
        M2C_FIELD(st, s32 *, 0x14) = M2C_FIELD(st, s32 *, 0x10) = Vec_distance((void *)pos, (void *)D_8012B88C[st[0x20] - 1]);
        work[9] = 3;
        st[0x21] = 0x3C;
        M2C_FIELD(st, s16 *, 0x1E) = 0x400;
        M2C_FIELD(work, s16 *, 0x44) = 0;
    }
}

/* Breaks a map block the object runs into (power 0x8000) and then sets story flags 0x30 and 0x31C
   with a sound. */
void Shot11_block_break_try(BOSS_WORK *work) {
    void *hit = Obj_map_hit_check();

    if (hit != 0) {
        Map_hit_life_get(work);
        Map_break_hit(hit, 0x8000);
        Sce_flag_on(0x30);
        Sce_flag_on(0x31C);
        Sound_call2(0x17F, work->pos);
    }
}

/* The work area starts with four object pointers; clears blocked bit i (byte 0xEE) once object i is
   no longer of kind 0x33. */
void Shot11_blocked_update(void *shot) {
    if (M2C_FIELD(M2C_FIELD(shot, void **, 0xCC), u8 *, 2) != 0x33) {
        M2C_FIELD(shot, u8 *, 0xEE) = (u8) (M2C_FIELD(shot, u8 *, 0xEE) & 0xFE);
    }
    if (M2C_FIELD(M2C_FIELD(shot, void **, 0xD0), u8 *, 2) != 0x33) {
        M2C_FIELD(shot, u8 *, 0xEE) = (u8) (M2C_FIELD(shot, u8 *, 0xEE) & 0xFD);
    }
    if (M2C_FIELD(M2C_FIELD(shot, void **, 0xD4), u8 *, 2) != 0x33) {
        M2C_FIELD(shot, u8 *, 0xEE) = (u8) (M2C_FIELD(shot, u8 *, 0xEE) & 0xFB);
    }
    if (M2C_FIELD(M2C_FIELD(shot, void **, 0xD8), u8 *, 2) != 0x33) {
        M2C_FIELD(shot, u8 *, 0xEE) = (u8) (M2C_FIELD(shot, u8 *, 0xEE) & 0xF7);
    }
}

#ifndef STAGE_VEC_PAIR_H
#define STAGE_VEC_PAIR_H
typedef struct { s16 x, y, z, pad; } StepVec16;
typedef struct { s32 x, y, z, pad; } StepVec32;
#endif

extern void (*D_8012B874[])(u8 *);

/* Variant 1 of shot kind 0x11: keeps the last position and angles, runs the mode,
   builds the matrix, then queues the object for the test against solid objects
   (flag bit 0) and its shadow (flag bit 1). */
void Shot11_examine_main(u8 *actor) {
    s32 scale[3];

    *(StepVec16 *)(actor + 0x2C) = *(StepVec16 *)(actor + 0x14);
    *(StepVec32 *)(actor + 0x34) = *(StepVec32 *)(actor + 0x1C);
    *(StepVec16 *)(actor + 0x5C) = *(StepVec16 *)(actor + 0x54);
    D_8012B874[actor[8]](actor);
    RotMatrixYXZ(actor + 0x54, actor + 0x8C);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(actor + 0x8C, scale);
    *(StepVec16 *)(actor + 0xAC) = *(StepVec16 *)(actor + 0x14);
    if (actor[0] & 1) {
        Obj_solid_add((UpdateActor *)actor, 1, -1, 0x20000008);
    }
    if (actor[0] & 2) {
        Shadow_queue_obj((UpdateActor *)actor, 0x104, 0x200, 1);
    }
}

typedef struct { u8 b[8]; } Bytes8_80111CAC;

/* Init of the standing variant: zeroes motion, takes a model and hit box; mode 3 (examine for a
   message) when byte 0xD is set, else mode 1. */
void Shot11_examine_init(u8 *actor) {
    *(Bytes8_80111CAC *)(actor + 0xAC) = *(Bytes8_80111CAC *)(actor + 0x14);
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x44) = 0;
    *(s32 *)(actor + 0x48) = 0;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x70) = 0;
    *(s32 *)(actor + 0x74) = 0;
    actor[0] |= 6;
    Obj_model_set((s32)actor, 0);
    *(void **)(actor + 0x78) = Shot11_body_box;
    *(void **)(actor + 0x10) = D_8012B904;
    if (*(s8 *)(actor + 0xD) != 0) {
        actor[8] = 3;
    } else {
        actor[8] = 1;
    }
    actor[0xA] = 0;
    *(s32 *)(actor + 0xB4) = 0x808080;
}

extern u16 Game_stage_no;
extern u8 D_800C1B91;

/* Mode 1 of the examined variant. When the player examines it while heading the same way as it does (within
 * 0x180, so from behind), sets the byte at D_800C1B91. In stage 0x1B it first shows message 0xD2 and sets the
 * byte only if the answer is 0. */
void Shot11_examine_play(NpcActor *shot) {
    s32 textFlags;
    s32 facingGap;

    if (*(s8 *)&Game_stage_no == 0x1B) {
        if (shot->phase == 0) {
            if (Player_examine_obj == shot) {
                Player_examine_obj = NULL;
                facingGap = ((Player_heading & 0xFFF) - (*(u16 *)&shot->rot.y & 0xFFF) + 0x180) & 0xFFF;
                if (facingGap < 0x300 && !(*(u32 *)&Moji_flag & 0x08000000)) {
                    Talk_start(&Player_work, 0, 0, 0xD2);
                    shot->phase = 1;
                }
            }
        } else {
            textFlags = *(u32 *)&Moji_flag;
            if (!(textFlags & 0x08000000)) {
                if ((textFlags & 0xFF) == 0) {
                    D_800C1B91 = 1;
                    shot->phase = 0;
                } else if ((textFlags & 0xFF) == 1) {
                    shot->phase = 0;
                }
            }
        }
    } else {
        if (Player_examine_obj == shot) {
            Player_examine_obj = NULL;
            facingGap = ((Player_heading & 0xFFF) - (*(u16 *)&shot->rot.y & 0xFFF) + 0x180) & 0xFFF;
            if (facingGap < 0x300) {
                D_800C1B91 = 1;
            }
        }
    }
}

void Talk_start(void *, s32, s32, s32);
/* Mode 3 of the standing variant: when examined, shows the message numbered by byte 0xC, and can be
   examined again once the message has closed. */
void Shot11_examine_talk(u8 *actor) {
    u8 *player = (u8 *) &Player_work;

    switch (actor[0xA]) {
    case 0:
        actor[0xA]++;
        M2C_FIELD(actor, s32 *, 0x44) = 0;
        M2C_FIELD(actor, s32 *, 0x48) = 0;
    case 1:
        if (M2C_FIELD(player, u8 **, 0x184) == actor) {
            Talk_start(actor + 0x14, 0, 0, M2C_FIELD(actor, s8 *, 0xC));
            actor[0xA]++;
        }
        break;
    case 2:
        if (Talk_work == 0) {
            actor[0xA] = 1;
        }
        break;
    }
}

/* Mode 2: gives the shot's slot back. */
void func_80120890(void) {
    Shot_free();
}

/* Entry: runs the mode routine. */
void Shot16_main(u8 *obj) {
    Shot16_mode_tbl[obj[0x8]](obj);
}

void func_8007AC28(void *, void *);

/* Mode 0: loads the model and builds its matrix from the angles, at scale 0x200
   on two axes and 0x400 on the third, then goes to mode 1. */
void Shot16_init(u8 *actor) {
    s32 rotation[8];

    actor[0] |= 6;
    Obj_model_set((s32)actor, 0);
    *(s32 *)(actor + 0x8C) = 0x200;
    *(s32 *)(actor + 0x94) = 0x200;
    *(s32 *)(actor + 0x9C) = 0x200;
    *(s32 *)(actor + 0x90) = 0;
    *(s32 *)(actor + 0x98) = 0;
    *(s16 *)(actor + 0x9C) = 0x400;
    actor[8]++;
    RotMatrixYXZ(actor + 0x54, rotation);
    func_8007AC28(rotation, actor + 0x8C);
}

void Shot_free(void *);

/* Mode 1: the object is one numbered piece (the variant) of the object at 0xB8.
   When that object's word at 0x2DC names this piece with bit 0 set, the matrix
   is rebuilt at an even scale 0x200. It is freed once its bit in the word at
   0x2D8 is clear. */
void Shot16_play(u8 *actor)
{
    u8 *owner = *(u8 **)(actor + 0xB8);
    u8 *ownerHit = owner + 0x2C8;
    u32 bits = *(u32 *)(owner + 0x2DC);
    s32 matrix[8];

    if (bits >> 1 == actor[3]) {
        if (bits & 1) {
            *(s32 *)(actor + 0x8C) = 0x200;
            *(s32 *)(actor + 0x90) = 0;
            *(s32 *)(actor + 0x94) = 0x200;
            *(s32 *)(actor + 0x98) = 0;
            *(s32 *)(actor + 0x9C) = 0x200;
            RotMatrixYXZ(actor + 0x54, matrix);
            func_8007AC28(matrix, actor + 0x8C);
        }
    }
    if (!(*(u32 *)(ownerHit + 0x10) & (1 << actor[3]))) {
        Shot_free(actor);
    }
}

/* Gives the shot slot back. */
void Shot16_free(void) {
    ((void (*)())Shot_free)();
}

#include "stage_vec_80120a2c.h"
/* Copies the position to the drawn position and builds the matrix from the angles
   with the same scale `size` on all three axes. */
void Shot_matrix_set(u8 *actor, s16 size) {
    s32 scale[4];
    u8 *matrix = actor + 0x8C;

    *(StageVec80120A2C *)(actor + 0xAC) = *(StageVec80120A2C *)(actor + 0x14);
    RotMatrixYXZ(actor + 0x54, matrix);
    scale[2] = scale[1] = scale[0] = size;
    ScaleMatrix(matrix, scale);
}

extern s16 Shot29_corner_tbl[][2];
extern s16 Shot29_corner_turn_tbl[][2];

/* A shot that drives a fixed route with the model of shot kind 4 variant 8.
   Init loads it. After that, when it passes the coordinate of the next corner it
   turns by the table's amount over 8 frames, is freed at a corner whose amount
   is 0, and stays on the floor while it moves. */
void Shot29_main(u8 *actor) {
    s16 floorY;

    switch (actor[8]) {
    case 0:
        actor[0xC] = 0;
        actor[0xD] = 0;
        *(s32 *)(actor + 0x64) = 0;
        *(s16 *)(actor + 0x54) = 0;
        *(s16 *)(actor + 0x58) = 0;
        *(s32 *)(actor + 0x64) = 0;
        *(s32 *)(actor + 0x70) = 0;
        *(s32 *)(actor + 0x74) = 0;
        *(s32 *)(actor + 0xB4) = 0x808080;
        actor[0] |= 6;
        Shot_matrix_set(actor, 0x200);
        actor[2] = 4;
        actor[3] = 8;
        Obj_model_set((s32)actor, (s32)(actor + 3));
        actor[2] = 0x29;
        actor[8]++;
        break;
    case 1:
        if (*(s8 *)(actor + 0xD) == 0) {
            if (*(s16 *)(actor + 0x56) == 0x800) {
                if (*(s16 *)(actor + 0x18) >= Shot29_corner_tbl[*(s8 *)(actor + 0xC)][0]) {
                    actor[0xD] = 8;
                }
            } else if (*(s16 *)(actor + 0x56) == 0x400) {
                if (Shot29_corner_tbl[*(s8 *)(actor + 0xC)][0] >= *(s16 *)(actor + 0x14)) {
                    actor[0xD] = 8;
                }
            }
            if (*(s8 *)(actor + 0xD) == 8) {
                if (Shot29_corner_turn_tbl[*(s8 *)(actor + 0xC)][0] == 0) {
                    Shot_free(actor);
                    break;
                }
                actor[0xC]++;
            }
        } else {
            *(u16 *)(actor + 0x56) += Shot29_corner_turn_tbl[*(s8 *)(actor + 0xC) - 1][0];
            actor[0xD]--;
        }
        Obj_move_by_heading((UpdateActor *)actor, *(s16 *)(actor + 0x44), 0, 0);
        floorY = Obj_ground_height_get(actor);
        *(s16 *)(actor + 0x16) = floorY;
        *(s32 *)(actor + 0x20) = floorY << 16;
        Shot_matrix_set(actor, 0x200);
        break;
    }
}

extern void (*D_8012B93C[])();
extern void (*D_8012B92C[])();

/* Effect 0x0B: byte 0xD says which table is used by variant (byte 3): 0 is an emitter, not
 * drawn; otherwise it is one of the drawn particles that an emitter made. */
void Effect0B_main(u8 *work) {
    void (*handler)();

    if (M2C_FIELD(work, s8 *, 0xD) == 0) {
        handler = D_8012B92C[work[3]];
    } else {
        handler = D_8012B93C[work[3]];
    }
    handler();
}

/* Variant 0 emitter: while its counter (byte 9) is a multiple of 4 it adds a small particle
 * each frame; the counter goes up on about half the frames and the emitter frees itself at 7. */
void Effect0B_var0_emit(u8 *emitter) {
    u8 *particle;

    if (emitter[9] < 7) {
        if (!(emitter[9] & 3)) {
            particle = Effect_alloc();
            if (particle != NULL) {
                particle[0] = 3;
                particle[2] = emitter[2];
                particle[3] = emitter[3];
                particle[0xC] = emitter[0xC];
                particle[0xD] = 1;
                particle[0xE] = 8;
                M2C_FIELD(particle, u16 *, 0x20) = M2C_FIELD(emitter, u16 *, 0x20);
                M2C_FIELD(particle, u16 *, 0x1C) = M2C_FIELD(emitter, u16 *, 0x1C);
                M2C_FIELD(particle, u16 *, 0x1E) = M2C_FIELD(emitter, u16 *, 0x1E);
                M2C_FIELD(particle, s32 *, 0x14) = 0x3D48004E;
                M2C_FIELD(particle, s32 *, 0x18) = 0x2E404040;
                particle[0x22] = 0x20;
                particle[0x23] = 0;
                M2C_FIELD(particle, s16 *, 0x24) = (rand() & 1) + 1;
            }
        }
        emitter[9] += rand() & 1;
    } else {
        Effect_free(emitter);
    }
}

s32 Effect_free(void *);

/* Variant 0 particle: while life (byte 0xE) lasts it rises 1 to 3 units, drifts in x and z,
 * grows every other frame and darkens. Byte 0x22 is the u of its picture: every third frame it
 * moves to the next 32 wide picture, up to u 0x80. Then it frees itself. */
void Effect0B_var0_move(u8 *particle) {
    if ((s8)particle[0xE] > 0) {
        if ((s8)particle[0xE] % 3 == 0) {
            if (particle[0x22] < 0x80) {
                particle[0x22] += 0x20;
            }
        }
        M2C_FIELD(particle, u16 *, 0x1C) += rand() & 1;
        M2C_FIELD(particle, u16 *, 0x20) += rand() & 1;
        if (!(particle[0xE] & 1)) {
            M2C_FIELD(particle, u16 *, 0x1E) = (u16)(M2C_FIELD(particle, u16 *, 0x1E) - 2) - (rand() & 1);
        } else {
            M2C_FIELD(particle, u16 *, 0x1E) = (u16)(M2C_FIELD(particle, u16 *, 0x1E) - 1) - (rand() & 1);
        }
        if (!(particle[0xE] & 1)) {
            M2C_FIELD(particle, u16 *, 0x24) += 1;
        }
        M2C_FIELD(particle, s32 *, 0x18) += 0xFFFDFDFE;
        particle[0xE]--;
    } else {
        Effect_free(particle);
    }
}

/* Variant 1 emitter: while its counter (byte 9) is a multiple of 16 it adds a particle a few
 * units off its position each frame; the counter rises by 0 to 3 and it frees itself at 0x30. */
void Effect0B_var1_emit(u8 *emitter) {
    u8 *particle;

    if (emitter[9] < 0x30) {
        if (!(emitter[9] & 0xF)) {
            particle = Effect_alloc();
            if (particle != NULL) {
                particle[0] = 3;
                particle[2] = emitter[2];
                particle[3] = emitter[3];
                particle[0xC] = emitter[0xC];
                particle[0xD] = 1;
                particle[0xE] = 0x10;
                *(s16 *)(particle + 0x20) = *(u16 *)(emitter + 0x20) + (rand() & 3);
                *(s16 *)(particle + 0x1C) = *(u16 *)(emitter + 0x1C) + (rand() & 3);
                *(s16 *)(particle + 0x1E) = *(u16 *)(emitter + 0x1E) + (rand() & 3);
                *(s32 *)(particle + 0x14) = 0x3D48004E;
                *(s32 *)(particle + 0x18) = 0x2E404040;
                particle[0x22] = 0x20;
                particle[0x23] = 0;
                *(s16 *)(particle + 0x24) = (rand() & 1) + 2;
            }
        }
        emitter[9] += rand() & 3;
    } else {
        Effect_free(emitter);
    }
}

s32 rand(void);

/* Variant 1 particle: as the variant 0 one (rise, drift, grow, darken, free at the end of its
 * life) but it moves to the next picture (u in byte 0x22) only every sixth frame. */
void Effect0B_var1_move(void *particle) {
#define work ((u8 *)particle)

    if (*(s8 *)&work[0xE] > 0) {
        if (*(s8 *)&work[0xE] % 6 == 0) {
            if (work[0x22] < 0x80) {
                work[0x22] += 0x20;
            }
        }
        *(u16 *)(work + 0x1C) += ((s32 (*)(void))rand)() & 1;
        *(u16 *)(work + 0x20) += ((s32 (*)(void))rand)() & 1;
        if (!(work[0xE] & 1)) {
            *(u16 *)(work + 0x1E) = (u16)(*(u16 *)(work + 0x1E) - 2) - (((s32 (*)(void))rand)() & 1);
        } else {
            *(u16 *)(work + 0x1E) = (u16)(*(u16 *)(work + 0x1E) - 1) - (((s32 (*)(void))rand)() & 1);
        }
        if (!(work[0xE] & 1)) {
            *(u16 *)(work + 0x24) += 1;
        }
        *(s32 *)(work + 0x18) += 0xFFFDFDFE;
        work[0xE]--;
    } else {
        ((void (*)(void *))Effect_free)(work);
    }
}
#undef work

/* Variant 2 emitter: while byte 0xF is 1 it adds large particles, up to 0x7F units off down x
 * and z, while its counter is a multiple of 8 (it rises by 0 to 3 a frame). It never frees
 * itself here. */
void Effect0B_var2_emit(u8 *emitter) {
    u8 *particle;

    if (*(s8 *)(emitter + 0xF) == 1) {
        if (!(emitter[9] & 7)) {
            particle = Effect_alloc();
            if (particle != NULL) {
                particle[0] = 3;
                particle[2] = emitter[2];
                particle[3] = emitter[3];
                particle[0xC] = emitter[0xC];
                particle[0xD] = 1;
                particle[0xE] = 0x40 - (rand() & 0xF);
                particle[0xF] = emitter[0xF];
                *(u16 *)(particle + 0x1C) = *(u16 *)(emitter + 0x1C) - (rand() & 0x7F);
                *(u16 *)(particle + 0x20) = *(u16 *)(emitter + 0x20) - (rand() & 0x7F);
                *(u16 *)(particle + 0x1E) = *(u16 *)(emitter + 0x1E);
                *(s32 *)(particle + 0x14) = 0x3D48004E;
                *(s32 *)(particle + 0x18) = 0x2E404040;
                particle[0x22] = 0x20;
                particle[0x23] = 0;
                *(s16 *)(particle + 0x24) = (rand() & 0x3F) + 0xDC;
            }
        }
        emitter[9] += rand() & 3;
    }
}

/* Variant 2 particle: rises 10 to 17 units a frame, drifts down x and z, grows and darkens;
 * frees itself when its life (byte 0xE) runs out. */
void Effect0B_var2_move(u8 *particle) {
    s32 r;
    u16 y;

    if (M2C_FIELD(particle, s8 *, 0xE) > 0) {
        M2C_FIELD(particle, u16 *, 0x1C) -= rand() & 7;
        M2C_FIELD(particle, u16 *, 0x20) -= rand() & 7;
        r = rand() & 7;
        y = M2C_FIELD(particle, u16 *, 0x1E) - 0xA;
        M2C_FIELD(particle, u16 *, 0x1E) = y - r;
        particle[0xE]--;
        M2C_FIELD(particle, u16 *, 0x24) += 2;
        M2C_FIELD(particle, s32 *, 0x18) += 0xFFFEFEFF;
    } else {
        Effect_free(particle);
    }
}

/* Variant 3 emitter: like the variant 0 one, but its particles are large, spread up to 0x3F
 * units and take their life and rising speed from the emitter's bytes 0xE and 0xF. */
void Effect0B_var3_emit(u8 *emitter) {
    u8 *particle;

    if (emitter[9] < 7) {
        if (!(emitter[9] & 3)) {
            particle = (u8 *)Effect_alloc();
            if (particle != NULL) {
                particle[0] = 3;
                particle[2] = emitter[2];
                particle[3] = emitter[3];
                particle[0xC] = emitter[0xC];
                particle[0xD] = 1;
                particle[0xE] = emitter[0xE] - (rand() & 0xF);
                particle[0xF] = emitter[0xF];
                M2C_FIELD(particle, u16 *, 0x1C) = M2C_FIELD(emitter, u16 *, 0x1C) - (rand() & 0x3F);
                M2C_FIELD(particle, u16 *, 0x20) = M2C_FIELD(emitter, u16 *, 0x20) - (rand() & 0x3F);
                M2C_FIELD(particle, u16 *, 0x1E) = M2C_FIELD(emitter, u16 *, 0x1E);
                M2C_FIELD(particle, s32 *, 0x14) = 0x3D48004E;
                M2C_FIELD(particle, s32 *, 0x18) = 0x2E404040;
                particle[0x22] = 0x20;
                particle[0x23] = 0;
                M2C_FIELD(particle, s16 *, 0x24) = (rand() & 0x1F) + 0xA0;
            }
        }
        emitter[9] += rand() & 1;
    } else {
        Effect_free(emitter);
    }
}

#include "stage_fading_spark.h"

/* Variant 3 particle: rises by its speed plus 0 to 3, drifts down x and z, grows and darkens;
 * frees itself when its life runs out. */
void Effect0B_var3_move(FadingSpark *particle) {
    if (particle->life > 0) {
        particle->x -= rand() & 3;
        particle->z -= rand() & 3;
        particle->y -= particle->speed + (rand() & 3);
        particle->life--;
        particle->size += 2;
        particle->color += 0xFFFEFEFF;
    } else {
        Effect_free(particle);
    }
}

extern void (*Effect0C_play_tbl[])();
extern void (*Effect0C_init_tbl[])();

/* Effect 0x0C: byte 0xD says which table is used by variant (byte 3): 0 is an emitter, not
 * drawn; otherwise it is one of the drawn particles that an emitter made. */
void Effect0C_main(u8 *work) {
    void (*handler)();

    if (M2C_FIELD(work, s8 *, 0xD) == 0) {
        handler = Effect0C_init_tbl[work[3]];
    } else {
        handler = Effect0C_play_tbl[work[3]];
    }
    handler();
}

typedef struct { s16 x, y, z, pad; } Drop_801215CC;
extern Drop_801215CC Effect0C_base_tbl[];
extern Drop_801215CC Effect0C_sprite_pos_tbl[][16];

/* Variant 0 until it is set up: once byte 0xF is 1, lays out the sixteen sprites of the group in byte 0xE,
 * spaced 40 apart in height above its base point, and sets byte 0xD. */
void Effect0C_v0_init(u8 *actor) {
    u8 i;

    if (*(s8 *)(actor + 0xF) == 1) {
        for (i = 0; i < 16; i++) {
            Effect0C_sprite_pos_tbl[*(s8 *)(actor + 0xE)][i].x = Effect0C_base_tbl[*(s8 *)(actor + 0xE)].x - (rand() & 0x7F);
            Effect0C_sprite_pos_tbl[*(s8 *)(actor + 0xE)][i].y = Effect0C_base_tbl[*(s8 *)(actor + 0xE)].y - i * 40;
            Effect0C_sprite_pos_tbl[*(s8 *)(actor + 0xE)][i].z = Effect0C_base_tbl[*(s8 *)(actor + 0xE)].z - (rand() & 0x7F);
        }
        actor[0xD] = 1;
    }
}

/* While byte 0xF is 1, draws the group's sixteen sprites: they rise, grow and darken, and one by one
 * start again at the base (at another height once the halfword at 0x26 is 1). */
void Effect0C_v0_play(u8 *actor) {
    extern s16 Effect0C_alt_height_tbl[];
    s32 *packet;
    s8 i;
    s8 first;
    u8 row;
    s8 fade;
    u8 shade;

    if (*(s8 *)(actor + 0xF) == 1) {
        row = actor[9] >> 5;
        first = 0x10 - row;
        if (actor[0xA] != 0) {
            first -= 8;
        } else if (first == 0x10) {
            first = 0;
        }
        fade = actor[9] - row * 32;
        for (i = 0; i < 16; i++) {
            if (i >= first) {
                shade = i - first;
            } else {
                shade = i + row + actor[0xA] * 8;
            }
            packet = Sprite_queue_alloc();
            if (!(actor[9] & 1)) {
                Effect0C_sprite_pos_tbl[*(s8 *)(actor + 0xE)][i].x -= rand() & 7;
                Effect0C_sprite_pos_tbl[*(s8 *)(actor + 0xE)][i].z -= rand() & 3;
            }
            Effect0C_sprite_pos_tbl[*(s8 *)(actor + 0xE)][i].y -= rand() & 7;
            packet[1] = 0x2E404040 - shade * 0x40404 - (fade / 8) * 0x10101;
            packet[2] = (u16)Effect0C_sprite_pos_tbl[*(s8 *)(actor + 0xE)][i].x | (Effect0C_sprite_pos_tbl[*(s8 *)(actor + 0xE)][i].y << 16);
            packet[4] = Effect0C_sprite_pos_tbl[*(s8 *)(actor + 0xE)][i].z;
            packet[6] = shade * 16 + 0x100 + fade / 2;
            packet[3] = 0x3D48001F;
            packet[5] = 0x4E003F;
            packet[7] = 0x201F;
            packet[8] = 0;
            packet[9] = 0x203F;
            if (fade == 0x1F) {
                if (i == first - 1 || (first == 0 && i == 0xF)) {
                    Effect0C_sprite_pos_tbl[*(s8 *)(actor + 0xE)][i].x = Effect0C_base_tbl[*(s8 *)(actor + 0xE)].x - (rand() & 0x7F);
                    Effect0C_sprite_pos_tbl[*(s8 *)(actor + 0xE)][i].y = Effect0C_base_tbl[*(s8 *)(actor + 0xE)].y;
                    Effect0C_sprite_pos_tbl[*(s8 *)(actor + 0xE)][i].z = Effect0C_base_tbl[*(s8 *)(actor + 0xE)].z - (rand() & 0x7F);
                    if (*(u16 *)(actor + 0x26) == 1) {
                        Effect0C_sprite_pos_tbl[*(s8 *)(actor + 0xE)][i].y = Effect0C_alt_height_tbl[*(s8 *)(actor + 0xE)];
                    }
                }
            }
        }
        actor[9]++;
        if (actor[9] == 0) {
            if (actor[0xA] != 0) {
                actor[0xA] = 0;
            } else {
                actor[0xA] = 1;
            }
        }
    }
}


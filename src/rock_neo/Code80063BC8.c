#include "common.h"

/* Keep these routines in link order. */
/* Starts a message for Talk_run; ignored unless the game is in play (routine 3).
   Option 2 skips the player's talk action. The first argument is stored, and no
   reader of it is seen in this file. */
void Talk_start(s32 data, s32 options, s32 slot, s32 message)
{
    typedef struct { s8 active; s8 options; s16 step; s8 slot; s8 message; s16 count; s32 data; } Req_80063BC8;
    /* The slot three fields are also globals of their own in the listing. */
    extern s8 Talk_work;
    extern s8 Talk_options;
    extern s16 Talk_start_step;
    extern u8 Game_work[];
    Req_80063BC8 *req = (Req_80063BC8 *)&Talk_work;

    if ((s8)Game_work[0] == 3) {
        Talk_work = 1;
        Talk_options = options;
        if (options & 2) {
            Talk_start_step = 2;
        } else {
            Talk_start_step = 0;
        }
        req->slot = slot;
        req->message = message;
        req->count = 0;
        req->data = data;
    }
}

/* Runs the message for one frame: puts the player in the talk action, starts the
   text task and waits for it to end. A flinch or knock-down kills the text.
   Options: 1 hides the player; 4 and 8 skip steps at the end; 0x10 holds 0x449. */
void Talk_run(void) {
    typedef struct {
        s8 active;
        u8 options;
        s8 step;
        s8 pad3;
        u8 slot;
        u8 message;
    } Talk_80063C30;
    typedef struct {
        u8 flags;
        u8 pad1[8];
        u8 action;
        u8 phase;
        u8 padB[0x179];
        s32 motion;
        u8 pad188[0x2C1];
        s8 busy;
        u8 pad44A[3];
        s8 turning;
        u8 pad44E[0x1A6];
    } Player_80063C30;
    extern Talk_80063C30 Talk_work;
    extern Player_80063C30 Player_work;
    extern s32 Moji_flag[];
    extern s32 Talk_slot_flag_tbl[];
    void MojiTaskExec2();
    void MojiTaskKill();
    Player_80063C30 *player = &Player_work;
    Talk_80063C30 *talk = &Talk_work;

    if (talk->active != 0) {
        switch (talk->step) {
        case 0:
            player->action = 0x10;
            player->phase = 0;
            player->motion = 0;
            player->turning = 0;
            talk->step++;
            MojiTaskExec2(talk->slot, talk->message);
            if (talk->options & 0x10) {
                player->busy = 1;
            }
            break;
        case 1:
            if (talk->options & 1) {
                player->flags &= 0xFD;
            } else {
                player->flags |= 2;
            }
            if (player->action == 0xB || player->action == 0xC) {
                MojiTaskKill();
            }
            if (!(Moji_flag[0] & Talk_slot_flag_tbl[talk->slot])) {
                if (!(talk->options & 4)) {
                    player->flags |= 2;
                }
                if (!(talk->options & 8) && player->action == 0x10) {
                    player->phase++;
                }
                if (talk->options & 0x10) {
                    player->busy = 0;
                }
                talk->active = 0;
            }
            break;
        case 2:
            player->motion = 0;
            player->turning = 0;
            talk->step++;
            MojiTaskExec2(talk->slot, talk->message);
            break;
        case 3:
            if (talk->options & 1) {
                player->flags &= 0xFD;
            } else {
                player->flags |= 2;
            }
            if (player->action == 0xB || player->action == 0xC) {
                MojiTaskKill();
            }
            if (!(Moji_flag[0] & Talk_slot_flag_tbl[talk->slot])) {
                talk->active = 0;
                player->flags |= 2;
            }
            break;
        }
    }
}


#ifndef STAGE_TALK_UPDATE_H
#define STAGE_TALK_UPDATE_H

#include "stage_actor_update.h"

/* Partial player view. Some stage files define their own PL_WORK2, so the
 * shared declaration leaves that type incomplete. */
typedef struct {
    u8 flags;
    u8 pad1[0x14 - 0x1];
    ActorVector pos;
    u8 pad1C[0xBD - 0x1C];
    u8 xBD;
} TalkPlayer;

struct PL_WORK2;
extern struct PL_WORK2 Player_work;
extern u8 Moji_flag[8];

s16 func_80031BEC(void *, void *, s16, s16);
s32 func_8003A13C(void);
s32 func_80039E18(void);
s32 MojiTaskExec2(s32, s32);

/* Actor that turns to face the player, shows one message and then releases
 * the player. Each stage supplies its own setup and readiness routines. */
static inline void updateTalkingActor(UpdateActor *actor, void (*setup)(UpdateActor *),
                                      s32 (*ready)(UpdateActor *), s32 message) {
    TalkPlayer *player = (TalkPlayer *)&Player_work;
    s16 turn;

    switch (actor->routine) {
    case 0:
        setup(actor);
        actor->routine++;
        break;
    case 1:
        if (ready(actor)) {
            actor->routine++;
        }
        break;
    case 2:
        turn = func_80031BEC(&actor->pos, &player->pos, actor->rot.y, actor->turnRate);
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
        if (turn == 0 && !func_8003A13C()) {
            MojiTaskExec2(0, message);
            func_800322A8(actor, 8, 0);
            actor->step = 0;
            actor->routine++;
        }
        break;
    case 3:
        if (!(*(u32 *)Moji_flag & 0x8000000)) {
            func_80039E18();
            actor->routine++;
        }
        break;
    case 4:
        if (!func_8003A13C()) {
            player->xBD &= ~0x40;
            player->flags |= 2;
            actor->routine = 1;
        }
        break;
    }
    func_80051B68(actor, 1, -1, 0);
}

#endif

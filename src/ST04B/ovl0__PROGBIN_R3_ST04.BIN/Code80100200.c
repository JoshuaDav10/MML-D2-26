#include "common.h"
#include "stage_actor_update.h"
#include "stage_spawn_actor.h"
#include "stage_npc.h"
#include "stage_npc_actor.h"
#include "stage_talk_update.h"
#include "stage_anim_actor.h"
#include "stage_falling_part.h"
#include "stage_treasure_event.h"

typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  x4;       /* 0x04 - event step */
} EVE_WORK;

void func_80101E68(s8);

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_8010AFC0[])(u8 *);
extern void (*D_8010C73C[])(u8 *);
extern void (*D_8010C76C[])(u8 *);
extern void (*D_8010C7BC[])(u8 *);
extern void (*D_8010C858[])(u8 *);
extern void (*D_8010C8B4[])(u8 *);
extern void (*D_8010C920[])(u8 *);
extern void (*D_8010C930[])(u8 *);
extern void (*D_8010C93C[])(u8 *);
extern void (*D_8010C954[])(u8 *);
extern void (*D_8010C968[])(u8 *);
extern void (*D_8010C974[])(u8 *);
extern void (*D_8010C9AC[])(u8 *);
extern void (*D_8010CBB8[])(u8 *);
extern void (*D_80111C84[])(u8 *);
extern void (*D_80111C9C[])(u8 *);
extern void (*D_80111D14[])(u8 *);
extern void (*D_80111D20[])(u8 *);

extern u8 D_8010A570[];
extern u8 D_8010A6F0[];
extern u8 D_8010A6F4[];
extern u8 D_8010A7A8[];
extern u8 D_8010A7AC[];
extern u8 D_8010A808[];

/* Points the scene system's scratchpad slots at this stage's tables. */
void func_80100200(void) {
    *(u8 **)0x1F800058 = D_8010A570;
    *(u8 **)0x1F80005C = D_8010A6F0;
    *(u8 **)0x1F800060 = D_8010A6F4;
    *(u8 **)0x1F800064 = D_8010A7A8;
    *(u8 **)0x1F800068 = D_8010A7AC;
    *(u8 **)0x1F80006C = D_8010A808;
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80100268);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_8010044C);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801004F4);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80100594);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80100890);

void func_80100948(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(24);
        evp->x4 = 0xFF;
    }
}

void func_8010098C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(11);
        evp->x4 = 0xFF;
    }
}

void func_801009D0(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(12);
        evp->x4 = 0xFF;
    }
}

void func_80100A14(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(47);
        evp->x4 = 0xFF;
    }
}

void func_80100A58(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(8);
        evp->x4 = 0xFF;
    }
}

void func_80100A9C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(13);
        evp->x4 = 0xFF;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80100AE0);

void func_80100AFC(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(32);
        evp->x4 = 0xFF;
    }
}

void func_80100B40(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(12);
        evp->x4 = 0xFF;
    }
}

void func_80100B84(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(9);
        evp->x4 = 0xFF;
    }
}

void func_80100BC8(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(14);
        evp->x4 = 0xFF;
    }
}

void func_80100C0C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(25);
        evp->x4 = 0xFF;
    }
}

void func_80100C50(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(16);
        evp->x4 = 0xFF;
    }
}

void func_80100C94(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(19);
        evp->x4 = 0xFF;
    }
}

void func_80100CD8(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(48);
        evp->x4 = 0xFF;
    }
}

void func_80100D1C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(9);
        evp->x4++;
    }
}

void func_80100D68(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(14);
        evp->x4 = 0xFF;
    }
}

void func_80100DAC(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(25);
        evp->x4 = 0xFF;
    }
}

void func_80100DF0(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(16);
        evp->x4 = 0xFF;
    }
}

void func_80100E34(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(19);
        evp->x4 = 0xFF;
    }
}

void func_80100E78(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(48);
        evp->x4 = 0xFF;
    }
}

void func_80100EBC(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(10);
        evp->x4 = 0xFF;
    }
}

void func_80100F00(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(15);
        func_80101E68(55);
        evp->x4 = 0xFF;
    }
}

void func_80100F4C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(26);
        evp->x4 = 0xFF;
    }
}

void func_80100F90(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(17);
        evp->x4 = 0xFF;
    }
}

void func_80100FD4(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(20);
        evp->x4 = 0xFF;
    }
}

void func_80101018(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(49);
        evp->x4 = 0xFF;
    }
}

void func_8010105C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(10);
        evp->x4 = 0xFF;
    }
}

void func_801010A0(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(15);
        func_80101E68(55);
        evp->x4 = 0xFF;
    }
}

void func_801010EC(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(26);
        evp->x4 = 0xFF;
    }
}

void func_80101130(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(17);
        evp->x4 = 0xFF;
    }
}

void func_80101174(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(20);
        evp->x4 = 0xFF;
    }
}

void func_801011B8(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(49);
        evp->x4 = 0xFF;
    }
}

void func_801011FC(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(21);
        evp->x4 = 0xFF;
    }
}

void func_80101240(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(23);
        evp->x4 = 0xFF;
    }
}

void func_80101284(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(27);
        evp->x4 = 0xFF;
    }
}

void func_801012C8(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(18);
        evp->x4 = 0xFF;
    }
}

void func_8010130C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(22);
        evp->x4 = 0xFF;
    }
}

void func_80101350(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(50);
        evp->x4 = 0xFF;
    }
}

void func_80101394(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(21);
        evp->x4 = 0xFF;
    }
}

void func_801013D8(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(23);
        evp->x4 = 0xFF;
    }
}

void func_8010141C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(27);
        evp->x4 = 0xFF;
    }
}

void func_80101460(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(18);
        evp->x4 = 0xFF;
    }
}

void func_801014A4(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(22);
        evp->x4 = 0xFF;
    }
}

void func_801014E8(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(50);
        evp->x4 = 0xFF;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_8010152C);

void func_80101588(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(35);
        evp->x4 = 0xFF;
    }
}

void func_801015CC(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(38);
        evp->x4 = 0xFF;
    }
}

void func_80101610(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(41);
        evp->x4 = 0xFF;
    }
}

void func_80101654(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(44);
        evp->x4 = 0xFF;
    }
}

void func_80101698(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(51);
        evp->x4 = 0xFF;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801016DC);

void func_80101738(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(36);
        evp->x4 = 0xFF;
    }
}

void func_8010177C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(39);
        evp->x4 = 0xFF;
    }
}

void func_801017C0(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(42);
        evp->x4 = 0xFF;
    }
}

void func_80101804(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(45);
        evp->x4 = 0xFF;
    }
}

void func_80101848(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(52);
        evp->x4 = 0xFF;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_8010188C);

void func_801018E8(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(37);
        evp->x4 = 0xFF;
    }
}

void func_8010192C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(40);
        evp->x4 = 0xFF;
    }
}

void func_80101970(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(43);
        evp->x4 = 0xFF;
    }
}

void func_801019B4(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(46);
        evp->x4 = 0xFF;
    }
}

void func_801019F8(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(53);
        evp->x4 = 0xFF;
    }
}

void func_80101A3C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(56);
        evp->x4 = 0xFF;
    }
}

void func_80101A80(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80101E68(57);
        evp->x4 = 0xFF;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80101AC4);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80101B24);

void func_80101B44(u8 *work) {
    D_8010AFC0[work[0x4]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80101B80);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80101C1C);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80101E40);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80101E68);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80101F58);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_8010207C);

void func_8010215C(u8 *work) {
    D_8010C73C[work[0x8]](work);
}

extern u8 D_8010C730[];
void func_8002F9C4(s32, s32);
void func_80102358(UpdateActor *);

/* Sets up a new townsperson: settings for its kind, home position and angle,
 * activity range and first routine, then runs one update. */
void func_80102198(SpawnActor *actor) {
    SpawnState *state = &actor->state;

    actor->flags |= 2;
    if (actor->param) {
        func_8002F9C4((s32)actor, (s32)&actor->param);
    } else {
        func_8002F9C4((s32)actor, 0);
    }
    if (actor->kind == 0x26) {
        actor->x158 = 0x01D701D7;
        actor->x15C.word = 0x1D7;
    } else if (actor->kind == 0x24 || actor->kind == 0x30 ||
               actor->kind == 0x42 || actor->kind == 0x53 ||
               actor->kind == 0x5C || actor->kind == 0x44) {
        actor->x158 = 0x021A021A;
        actor->x15C.word = 0x21A;
    } else if (actor->kind == 0x5E) {
        actor->x158 = 0x020001C0;
        actor->x15C.word = 0x180;
    } else {
        actor->x158 = 0x02000200;
        actor->x15C.word = 0x200;
    }
    actor->x15C.halves.high = 0x4210;
    state->mode = 2;
    state->timer = 0;
    if (actor->options & 0x10) {
        state->range = 10000;
    } else {
        state->range = 5000;
    }
    state->home = actor->pos;
    state->homeAngle = actor->angle;
    actor->table = D_8010C730;
    actor->speed = 0;
    actor->x58 = 0;
    actor->x44 = 0;
    actor->x48 = 0;
    actor->x6E = 0;
    actor->xB0 = 0;
    actor->xB2 = 0;
    actor->x78 = 0;
    actor->routine = 1;
    actor->xA = 0;
    actor->xB = 0;
    actor->step = actor->options & 7;
    func_800322A8(actor, 0, 0);
    func_80102358((UpdateActor *)actor);
}

extern ActorParams D_8010C1E0[];
s32 func_80104AC4(struct ACTOR_WORK *, s16, s32);
void func_8010491C(UpdateActor *);
extern void (*D_8010C748[])(UpdateActor *);

void func_80102358(UpdateActor *actor) {
    ActorParams *params = &D_8010C1E0[actor->kind];
    UpdateState *state = &actor->state;

    if (!(func_80104AC4((struct ACTOR_WORK *)actor, 0, state->range) & 0xFF)) {
        return;
    }
    saveActorPose(actor);
    if (state->flags & 2) {
        func_8010491C(actor);
    }
    D_8010C748[actor->step](actor);

    finishActorUpdate(actor, state, params);
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80102514);

void func_80102534(u8 *work) {
    D_8010C76C[work[0xa]](work);
}

extern u8 D_8010C77C[][16];

s32 func_80104A24(u8 kind);
s32 rand(void);

/* Starts the idle action and picks a random wait from the actor's table row. */
void func_80102570(StageNpc *npc) {
    u8 *waits = D_8010C77C[npc->param0 & 3];

    npc->action = func_80104A24(npc->kind);
    npc->timer = waits[rand() & 0xF];
    npc->step++;
}

s32 func_80104984(u8 kind);

/* When the wait ends, starts the next action and sets how long it lasts. */
void func_801025E0(StageNpc *npc) {
    if (--npc->timer == 0) {
        if (npc->kind == 0x49) {
            npc->timer = 120;
        } else {
            npc->timer = 1;
        }
        npc->action = func_80104984(npc->kind);
        npc->step++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80102654);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801026BC);

void func_801026D8(u8 *work) {
    D_8010C7BC[work[0xa]](work);
}

s32 func_80104A74(void *, s32);

/* Resets the route counters and sets the walking speed. */
void func_80102714(StageNpc *npc) {
    npc->x35C = 0;
    npc->x366 = npc->param0 * 8;
    npc->x35E = npc->x366;
    npc->speedX = func_80104A74(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->step++;
}

extern u8 D_8010C7E8[], D_8010C828[], D_8010C848[];
s32 func_80104A34(u8 kind);

/* Picks a patrolling actor's next move at random: walk, stand, or turn round.
 * The options select one of four tables of choices. */
void func_8010276C(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *delays = D_8010C828;
    u8 *choices = D_8010C7E8 + (actor->options & 0x30);
    u8 choice = choices[rand() & 0xF];

    switch (choice) {
    case 0:
        actor->action = func_80104A34(actor->kind);
        actor->speed = func_80104A74(actor, 1);
        break;
    case 1:
        delays += 0x10;
        actor->action = func_80104A24(actor->kind);
        break;
    default:
        if (state->lane == state->limit) {
            choice = 0xFF;
        } else {
            actor->action = func_80104A34(actor->kind);
            if (state->returning != 0) {
                actor->targetAngle = state->homeAngle;
            } else {
                actor->targetAngle = (state->homeAngle + 0x800) & 0xFFF;
            }
            delays = D_8010C848;
        }
        break;
    }
    state->timer = delays[rand() & 0xF];
    if (choice != 0xFF) {
        actor->phase += choice + 1;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801028D0);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801029B4);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801029DC);

s16 func_80031D5C(s16 target, s16 current, s16 step);

/* Turns towards the target angle, then waits 20 frames in the idle action. */
void func_80102A58(StageNpc *npc) {
    s16 turn = func_80031D5C(npc->targetAngle, npc->angle, 0x40);

    if (turn == 0) {
        npc->timer = 20;
        npc->action = func_80104A24(npc->kind);
        npc->step++;
    }
    npc->angle = (npc->angle + turn) & 0xFFF;
}

/* When the wait ends, starts the next action with a 70 frame timer. */
void func_80102AD4(StageNpc *npc) {
    if (--npc->timer == 0) {
        npc->action = func_80104984(npc->kind);
        npc->timer = 70;
        npc->step++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80102B38);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80102C20);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80102CDC);

/* When the animation ends, starts the turning action and moves to step 8. */
void func_80102D80(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->step = 8;
        npc->action = func_80104A34(npc->kind);
    }
}

void func_80102DC4(u8 *work) {
    D_8010C858[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80102E00);

extern u8 D_8010C874[], D_8010C884[];

/* Picks a patrolling actor's next move at random: walk on, stand, or look behind.
 * D_8010C884 holds sixteen delays for each. */
void func_80102E34(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *delays = D_8010C884;

    switch (D_8010C874[rand() & 0xF]) {
    case 0:
        if (state->lane == 0) {
            actor->phase += 1;
        } else {
            actor->phase += 2;
        }
        if (actor->options & 8) {
            actor->speed = func_80104A74(actor, 2);
            actor->action = 2;
        } else {
            actor->speed = func_80104A74(actor, 1);
            actor->action = func_80104A34(actor->kind);
        }
        delays = D_8010C884;
        break;
    case 1:
        actor->action = func_80104A24(actor->kind);
        delays += 0x10;
        actor->phase += 3;
        break;
    case 2:
        actor->action = func_80104A34(actor->kind);
        delays += 0x20;
        state->laneAngle = (actor->rot.y + 0x800) & 0xFFF;
        actor->phase += 4;
        break;
    }
    state->timer = delays[rand() & 0xF];
}

void func_8002FEA4(NpcActor *, s16, s16, s16);

/* Walks one step of a patrol. The position is reset at either end of the line so
 * that errors do not build up. */
void func_80102FA0(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;

    if (state->reversed == 0 && state->returning == 0 && state->stepsLeft == state->limit) {
        actor->rot.y = state->homeAngle;
        actor->pos = state->home;
        actor->fixed.x = actor->pos.x << 16;
        actor->fixed.y = actor->pos.y << 16;
        actor->fixed.z = actor->pos.z << 16;
    } else if (state->reversed != 0 && state->returning == 0 && state->stepsLeft == 1) {
        actor->rot.y = (state->homeAngle + 0x800) & 0xFFF;
        actor->pos = state->home;
        actor->fixed.x = actor->pos.x << 16;
        actor->fixed.y = actor->pos.y << 16;
        actor->fixed.z = actor->pos.z << 16;
    }
    func_8002FEA4(actor, actor->speed, 0, 0);
    if (--state->stepsLeft == 0) {
        actor->targetAngle = (actor->rot.y + 0x800) & 0xFFF;
        state->lane = 1 - state->lane;
        actor->phase = 1;
    } else if (--state->timer == 0) {
        actor->phase = 1;
    } else if ((u8)func_80104AC4((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
        actor->action = func_80104A24(actor->kind);
        state->timer = 60;
        actor->phase = 6;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80103174);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801032A4);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801032CC);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80103374);

void func_80103400(u8 *work) {
    D_8010C8B4[work[0xa]](work);
}

/* Sets the walking speed and reads the route limits from the parameters. */
void func_8010343C(StageNpc *npc) {
    npc->speedX = func_80104A74(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->x35C = npc->param0 * 16;
    npc->x35E = npc->param1 * 16;
    npc->step++;
}

extern u8 D_8010C8D0[], D_8010C8E0[], D_8010C8F0[], D_8010C900[], D_8010C910[];

/* Picks the next thing a wandering actor does (walk on, stand, run home or turn)
 * from random tables, and how long it lasts. */
void func_80103498(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;
    u8 *choices;
    u8 *runChances;
    u8 *delays;
    u8 choice;
    u16 x;
    u16 z;

    if (actor->kind == 0x2A) {
        choices = D_8010C8E0;
        runChances = D_8010C900;
        delays = D_8010C910;
    } else {
        choices = D_8010C8D0;
        runChances = D_8010C8F0;
        delays = D_8010C910;
    }
    choice = choices[rand() & 0xF];
    switch (choice) {
    case 0:
        if ((actor->options & 8) || runChances[rand() & 0xF]) {
            actor->action = 2;
            actor->speed = func_80104A74(actor, 2);
        } else {
            actor->action = func_80104A34(actor->kind);
            actor->speed = func_80104A74(actor, 1);
        }
        break;
    case 1:
        actor->action = func_80104A24(actor->kind);
        break;
    case 2:
        x = actor->pos.x - state->home.x + (state->width >> 1);
        z = actor->pos.z - state->home.z + (state->depth >> 1);
        if (x < state->width && z < state->depth) {
            actor->speed = func_80104A74(actor, 1);
            actor->action = 2;
        } else {
            choice = 0xFF;
        }
        break;
    default:
        actor->targetAngle = rand() & 0xFFF;
        actor->action = func_80104A34(actor->kind);
        state->nextPhase = 1;
        break;
    }
    state->timer = delays[rand() & 0xF];
    if (choice != 0xFF) {
        actor->phase += choice + 1;
    }
}

/* Walks a wandering actor forward and turns it round at the edge of its area.
 * It stops when the player is in the way. */
void func_801036C0(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;

    if ((u8)func_80104AC4((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
        if (actor->kind == 0x2A) {
            state->savedPhase = actor->phase;
            state->savedAction = actor->action;
            actor->phase = 6;
        } else {
            actor->phase = 1;
        }
        return;
    }
    func_8002FEA4(actor, actor->speed, 0, 0);
    if (actor->pos.x > state->home.x + state->width) {
        actor->pos.x = state->home.x + state->width;
        actor->phase = 5;
        state->nextPhase = 2;
        actor->targetAngle = 0x1000 - actor->rot.y;
        state->timer += 10;
    } else if (actor->pos.x < state->home.x - state->width) {
        actor->pos.x = state->home.x - state->width;
        actor->phase = 5;
        state->nextPhase = 2;
        actor->targetAngle = 0x1000 - actor->rot.y;
        state->timer += 10;
    }
    if (actor->pos.z > state->home.z + state->depth) {
        actor->pos.z = state->home.z + state->depth;
        actor->phase = 5;
        actor->targetAngle = (0x800 - actor->rot.y) & 0xFFF;
        state->nextPhase = 2;
        state->timer += 10;
    } else if (actor->pos.z < state->home.z - state->depth) {
        actor->pos.z = state->home.z - state->depth;
        actor->phase = 5;
        actor->targetAngle = (0x800 - actor->rot.y) & 0xFFF;
        state->nextPhase = 2;
        state->timer += 10;
    }
    actor->fixed.x = actor->pos.x << 16;
    actor->fixed.y = actor->pos.y << 16;
    actor->fixed.z = actor->pos.z << 16;
    if (--state->timer == 0) {
        actor->phase = 1;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80103860);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80103888);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80103930);

/* Prepares a half turn, after which step 1 follows. */
void func_80103994(StageNpc *npc) {
    npc->targetAngle = (npc->angle + 0x800) & 0xFFF;
    npc->action = func_80104A34(npc->kind);
    npc->x366 = 1;
    npc->step = 5;
}

void func_801039E4(u8 *work) {
    D_8010C920[work[0x34b]](work);
}

s32 func_80063BC8(void *, s32, s32, s32);

/* Starts a conversation: remembers the pose to return to and sets the turn rate
 * to an eighth of the angle to the player. */
void func_80103A20(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = func_80104A24(actor->kind);
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80103B0C);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80103BE0);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80103C84);

u8 func_80103C84(NpcActor *actor);

/* Turns back to the angle held before the conversation, then resumes the old
 * action and routine. */
void func_80103D08(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = func_80031D5C(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || func_80103C84(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

void func_80103DCC(u8 *work) {
    D_8010C930[work[0x34b]](work);
}

/* Starts a conversation: remembers the pose to return to and sets the turn rate
 * to an eighth of the angle to the player. */
void func_80103E08(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = func_80104A24(actor->kind);
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80103EF4);

/* Turns back to the angle held before the conversation, then resumes the old
 * action and routine. */
void func_80103FC8(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = func_80031D5C(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || func_80103C84(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

void func_8010408C(u8 *work) {
    D_8010C93C[work[0x34b]](work);
}

/* Starts a conversation. If the player is not in front, the actor takes a turning
 * step first and uses its second voice line. */
void func_801040C8(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;
    u8 voice;

    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    if ((u8)func_80104AC4((struct ACTOR_WORK *)actor, 0xFA, 0xC8)) {
        actor->action = func_80104A24(actor->kind);
        state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        state->step++;
        voice = actor->voice;
    } else {
        /* This keeps the result of the comparison, not the turn itself. */
        if ((state->turnRate = func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x20) > 0)) {
            actor->action = 3;
        } else {
            actor->action = 4;
        }
        state->step = 4;
        voice = actor->voice + 1;
    }
    func_80063BC8(&actor->pos, 0, 0, voice);
}

extern s8 D_800987B0[];

/* Once D_800987B0 clears, picks the closing action and advances the talk. */
void func_8010421C(StageNpc *npc) {
    NpcTalk *talk = &npc->talk;

    if (D_800987B0[0] == 0) {
        talk->flags &= ~4;
        if (talk->turnRate != 0) {
            npc->action = 5;
        } else {
            npc->action = 6;
        }
        talk->step++;
    }
}

/* When the animation ends, leaves the talk and enters the next routine. */
void func_8010426C(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->action = func_80104A24(npc->kind);
        npc->action = npc->talk.arrivalAction;
        npc->talk.flags |= 2;
        npc->routine = npc->nextRoutine & 7;
    }
}

void func_801042D0(u8 *work) {
    D_8010C954[work[0x34b]](work);
}

extern s32 D_800A396C;
s32 func_80031198(ActorVector *, ActorVector *);
void func_80039FAC(ActorFixed *, s32, s32, s32);

/* Starts a conversation with the player held still and the camera aimed at the
 * speaker. */
void func_8010430C(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;
    ActorFixed target;
    ActorVector pos;

    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    player->flags &= ~2;
    /* Going through `player` here would change the code. */
    ((NpcPlayer *)&Player_work)->routine = 0x10;
    ((NpcPlayer *)&Player_work)->step = 0;
    pos = actor->pos;
    target.x = actor->pos.x;
    target.y = actor->pos.y - 0x30;
    target.z = actor->pos.z;
    func_80039FAC(&target, 0x100, func_80031198(&pos, &player->pos), D_800A396C + 0x6C);
    actor->action = func_80104A24(actor->kind);
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    state->step++;
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_8010446C);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801044F4);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801045AC);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80104604);

void func_801046D8(u8 *work) {
    D_8010C968[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80104714);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801047FC);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_8010487C);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_8010491C);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80104984);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80104A24);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80104A34);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80104A74);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80104AC4);

void func_80104B6C(u8 *work) {
    D_8010C974[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80104BA8);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80104CB8);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80104E08);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80104E28);

extern void (*D_8010C984[])(AnimActor *);

/* Saves the previous pose, runs the current routine, then draws the shadow and
 * steps the animation. The first call only counts itself and does not animate. */
void func_80104F7C(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_8010C984[actor->type](actor);
    if (actor->flags & 2) {
        func_8002C8CC((UpdateActor *)actor, 0x30, 0x200, 0);
    }
    if (actor->step != 0) {
        func_80032488((UpdateActor *)actor);
    } else {
        actor->step++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_8010506C);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801051EC);

extern NpcActor *D_800B5334;
extern s32 D_800A396C;
extern ActorFixed D_80111D50;

/* If this is the actor the player is talking to, holds the player still, aims the
 * camera at the actor's head and returns 1. */
s32 func_8010528C(UpdateActor *update) {
    NpcActor *actor = (NpcActor *)update;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    if (D_800B5334 == actor) {
        actor->targetAngle = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        player->flags &= ~2;
        player->xBD |= 0x40;
        player->x184 = 0;
        D_80111D50.x = actor->head.x;
        D_80111D50.y = actor->head.y - 0x20;
        D_80111D50.z = actor->head.z;
        func_80039FAC(&D_80111D50, 0x100, func_80031198(&player->pos, &actor->pos) + 0x800, D_800A396C);
        return 1;
    }
    return 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801053BC);

void func_80105474(u8 *work) {
    D_8010C9AC[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801054B0);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801055F0);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80105794);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801057B4);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801058CC);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80105A8C);

extern void (*D_8010C9CC[])(AnimActor *);

/* Saves the previous pose, runs the current routine, then draws the shadow and
 * steps the animation. The first call only counts itself and does not animate. */
void func_80105B18(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_8010C9CC[actor->type](actor);
    if (actor->flags & 2) {
        func_8002C8CC((UpdateActor *)actor, 0x30, 0x200, 0);
    }
    if (actor->step != 0) {
        func_80032488((UpdateActor *)actor);
    } else {
        actor->step++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80105C08);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80106048);

extern void (*D_8010CA2C[])(AnimActor *);

/* Saves the previous pose, runs the current routine, then draws the shadow and
 * steps the animation. The first call only counts itself and does not animate. */
void func_801060E8(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_8010CA2C[actor->type](actor);
    if (actor->flags & 2) {
        func_8002C8CC((UpdateActor *)actor, 0x30, 0x200, 0);
    }
    if (actor->step != 0) {
        func_80032488((UpdateActor *)actor);
    } else {
        actor->step++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801061D8);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80106568);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801065FC);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801067A8);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80106918);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80106A24);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80106B28);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80106BCC);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80106BEC);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80106C5C);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80106E84);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80106F90);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80107264);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_8010754C);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801076F0);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801077E8);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80107850);

extern void (*D_8010CAA8[])(AnimActor *);

/* Saves the previous pose, runs the current routine, then draws the shadow and
 * steps the animation. The first call only counts itself and does not animate. */
void func_801078A0(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_8010CAA8[actor->type](actor);
    if (actor->flags & 2) {
        func_8002C8CC((UpdateActor *)actor, 0x30, 0x200, 0);
    }
    if (actor->step != 0) {
        func_80032488((UpdateActor *)actor);
    } else {
        actor->step++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80107990);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80107C24);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80107CB8);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80107DB0);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80107EB0);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80107F60);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80107F80);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80107FF4);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801083E4);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_8010849C);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801085EC);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80108794);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801088BC);

void func_801089B8(u8 *work) {
    D_8010CBB8[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801089F4);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80108CAC);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80108D18);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80108E40);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80108EAC);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80108FD0);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80108FD8);

void func_80108FE0(u8 *work) {
    D_80111C84[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_8010901C);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801090CC);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_8010919C);

void func_80109218(u8 *work) {
    D_80111C9C[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80109254);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801092F8);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801094D8);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_8010967C);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80109754);

extern s16 D_80111CB4[];
void func_80031A4C(void *);
void func_8007BAC8(s32, void *);
void func_8007BE08(s32, void *);
void RotMatrixY(s32, void *);
void func_80109A60(FallingPart *);

/* Drop a part from above. While it falls it wobbles, and when it lands it
 * hands control back to its owner and goes away. */
void func_801097E0(FallingPart *part) {
    FallingPart *owner = part->owner;
    s16 landingY;

    switch (part->step) {
    case 0:
        part->fallSpeed = 0x200000;
        part->step = 1;
        part->height.fixed = part->y << 16;
        /* fallthrough */
    case 1:
        if ((owner->xC & 0xFFFF00) == 0x100100) {
            func_80109A60(owner);
        }
        part->step++;
        /* fallthrough */
    case 2:
        landingY = owner->y - 0x50;
        part->height.fixed -= part->fallSpeed;
        part->fallSpeed -= 0x40000;
        part->y = part->height.part.high;
        if (landingY < part->y) {
            owner->x3 = 0;
            owner->routine = 1;
            owner->step = 0;
            owner->height.fixed = 0;
            owner->fallSpeed = 0;
            func_8002F9C4(owner, &owner->x3);
            owner->matrix[0] = 0x1000;
            owner->matrix[1] = 0;
            owner->matrix[2] = 0x1000;
            owner->matrix[3] = 0;
            owner->matrix[4] = 0x1000;
            owner->matrix[5] = 0;
            owner->matrix[6] = 0;
            owner->matrix[7] = 0;
            func_8007BAC8(0, owner->matrix);
            RotMatrixY(owner->count << 6, owner->matrix);
            func_8007BE08(0, owner->matrix);
            func_80031A4C(part);
        } else {
            part->matrix[0] = 0x1000;
            part->matrix[1] = 0;
            part->matrix[2] = 0x1000;
            part->matrix[3] = 0;
            part->matrix[4] = 0x1000;
            part->matrix[5] = 0;
            part->matrix[6] = 0;
            part->matrix[7] = 0;
            func_8007BE08(D_80111CB4[owner->count & 7], part->matrix);
            RotMatrixY(((s8 *)part)[0xF] << 6, part->matrix);
            owner->count++;
        }
        break;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_801099D8);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80109A60);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80109B28);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80109BE8);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80109C8C);

s32 func_80042238(void *);
void func_80042314(void *);
void func_8005C150(s32, s32, s32, s32);
void Sce_flag_on(s32);
s32 func_80109F34(TreasureEvent *);

/* Hold the player, hand over what the object contains (or say that it is
 * empty) and release the player when the message closes. */
void func_80109CCC(TreasureEvent *event) {
    EventPlayer *player = (EventPlayer *)&Player_work;
    s32 zenny;

    switch (event->step) {
    case 0:
        if (func_80042238(player)) {
            player->routine = 3;
            player->step = 0;
            player->x448 = 0x30;
            player->xC = 0;
            event->step++;
        }
        break;
    case 1:
        if ((u8)func_80109F34(event)) {
            if (event->contents == 0) {
                func_80063BC8(&event->pos, 2, 0, event->amount);
            } else if (event->contents != 1) {
                if (event->contents & 0x80) {
                    /* The original scales the amount by ten and straight back. */
                    zenny = (((event->contents & 0x7F) << 8) | (u8)event->amount) * 10;
                    func_8005C150(1, 1, zenny / 10, 0);
                    Sce_flag_on(event->flag + 0x400);
                } else if (event->amount != -1) {
                    func_8005C150(1, 0, (u8)event->amount, 0);
                    Sce_flag_on(event->flag + 0x400);
                } else {
                    func_8005C150(1, 2, 0, 0);
                }
            }
        } else {
            func_8005C150(1, 2, 0, 0);
        }
        event->step++;
        break;
    case 2:
        if (!(*(u32 *)Moji_flag & 0x8000000)) {
            func_80042314(player);
            player->x184 = 0;
            player->flags |= 2;
            event->routine = 1;
            event->step = 0;
        }
        break;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80109EB8);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80109F34);

void func_80109FA0(u8 *work) {
    D_80111D14[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80109FDC);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_80109FE8);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_8010A044);

void func_8010A248(u8 *work) {
    D_80111D20[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_8010A284);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_8010A2D4);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_8010A32C);
INCLUDE_ASM("config/overlay/splat.us.ST04B/../../../asm/ST04B/ovl0__PROGBIN_R3_ST04.BIN/nonmatchings/Code80100200", func_8010A484);

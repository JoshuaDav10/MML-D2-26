#include "common.h"
#include "stage_talk_update.h"
#include "stage_flyer_update.h"
#include "stage_actor_update.h"
#include "stage_npc_actor.h"
#include "auto_draft.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_80117060[])(u8 *);
extern void (*D_801170B8[])(u8 *);

void func_8010A594(u8 *work) {
    D_80117060[work[0x8]](work);
}

RODATA_WORDS(D_80100244, "0x00000000, 0x00000000");
void func_8002F9C4(s32, s32);
void func_8002FFC4(void *, ActorFixed *, s32, s32, s32, s32);
void func_8010A788(UpdateActor *actor);
extern ActorFixed D_8011CA98;
extern s32 D_80117084;
extern s32 D_80117090;

// Set-up: place the actor, then choose its first step and animation from its variant byte.
void func_8010A5D0(UpdateActor *actor) {
    actor->flags |= 2;
    func_8002F9C4((s32)actor, 0);
    M2C_FIELD(actor, s32 *, 0x158) = 0x01D701D7;
    M2C_FIELD(actor, s32 *, 0x15C) = 0x1D7;
    actor->x15E = 0x4210;
    actor->state.flags = 0;
    M2C_FIELD(actor, s32 *, 0x34C) = 0;
    D_8011CA98 = actor->fixed;
    M2C_FIELD(actor, ActorVector *, 0x354) = actor->pos;
    func_8002FFC4((u8 *)actor + 0x354, &D_8011CA98, actor->rot.y, 0x100, 0, 0);
    M2C_FIELD(actor, s16 *, 0x6E) = 0x80;
    M2C_FIELD(actor, s16 *, 0xB0) = 0x80;
    M2C_FIELD(actor, s16 *, 0xB2) = 0x80;
    M2C_FIELD(actor, s32 **, 0x78) = &D_80117084;
    actor->rot.x = 0;
    actor->rot.z = 0;
    M2C_FIELD(actor, s32 *, 0x44) = 0;
    M2C_FIELD(actor, s32 *, 0x48) = 0;
    M2C_FIELD(actor, s32 **, 0x10) = &D_80117090;
    switch (actor->pad3[0]) {
    case 0:
        actor->routine = 1;
        actor->step = 0;
        M2C_FIELD(actor, s16 *, 0xA) = 0;
        func_800322A8(actor, 0, 0);
        break;
    case 1:
        actor->routine = 1;
        actor->step = 2;
        M2C_FIELD(actor, s16 *, 0xA) = 0;
        func_800322A8(actor, 0, 0);
        break;
    case 2:
        actor->routine = 1;
        actor->step = 3;
        M2C_FIELD(actor, s16 *, 0xA) = 0;
        func_800322A8(actor, 0x10, 0x1D);
        break;
    case 3:
        actor->routine = 1;
        actor->step = 4;
        M2C_FIELD(actor, s16 *, 0xA) = 0;
        func_800322A8(actor, 0, 0);
        break;
    case 4:
        actor->routine = 1;
        actor->step = 5;
        M2C_FIELD(actor, s16 *, 0xA) = 0;
        func_800322A8(actor, 0, 0);
        break;
    }
    func_8010A788(actor);
}

extern void (*D_8011706C[])(UpdateActor *);

// Per-frame update: save the previous pose, run the current step, then animate and draw.
void func_8010A788(UpdateActor *actor) {
    saveActorPose(actor);
    *(s16 *)((u8 *)actor + 0x34A) = rand();
    D_8011706C[actor->step](actor);
    if (actor->state.flags & 1) {
        actor->step = 0;
        *(s16 *)((u8 *)actor + 0xA) = 0;
        actor->state.flags &= 0xFFFE;
    }
    if (actor->prevAction != actor->action) {
        func_800322A8(actor, actor->action, 0);
    } else {
        func_80032488(actor);
    }
    if (actor->flags & 2) {
        func_8002C8CC(actor, 0x30, 0x200, 0);
    }
    func_80051B68(actor, 1, -1, 0);
}

INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code8010A594", func_8010A8D4);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code8010A594", func_8010A8F4);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code8010A594", func_8010A914);
M2C_UNK Sce_flag_off(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010A9A8(void *arg0) {
    s32 temp_v1;
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0xA);
    temp_v1 = temp_v0 & 0xFF;
    switch (temp_v1) {                              /* irregular */
    case 0:
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (temp_v0 + 1);
        M2C_FIELD(arg0, s8 *, 0xAC) = 0;
        /* fallthrough */
    case 1:
        if (Sce_flag_test(0x609) != 0) {
            Sce_flag_off(0x609);
            M2C_FIELD(arg0, s8 *, 0xAC) = 0x10;
            M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
        }
        return;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code8010A594", func_8010AA28);
M2C_UNK Sce_flag_on(M2C_UNK);
M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK func_8002FEA4(u8 *, s16, M2C_UNK, M2C_UNK);
M2C_UNK func_8004B414(void *);
extern ActorVector D_801170A4;

// Waits for flag 0x609, then walks the actor to a fixed spot and raises flag 0x607.
void func_8010AB8C(UpdateActor *actor) {
    u8 *work = (u8 *)actor + 0x348;
    s32 dx, dz;

    switch (((u8 *)actor)[0xA]) {
    case 0:
        ((u8 *)actor)[0xA]++;
    case 1:
        if (Sce_flag_test(0x609) != 0) {
            Sce_flag_off(0x609);
            actor->action = 2;
            ((u8 *)actor)[0xA]++;
            *(s16 *)(work + 4) = 0x5A;
        }
        break;
    case 2:
        actor->rot.y = (actor->rot.y + func_80031BEC(&actor->pos, &D_801170A4, actor->rot.y, 0x50)) & 0xFFF;
        func_8002FEA4((u8 *)actor, 0x140, 0, 0);
        func_8004B414(actor);
        dx = actor->pos.x - D_801170A4.x;
        dz = actor->pos.z - D_801170A4.z;
        if (dx * dx + dz * dz < 0x800) {
            Sce_flag_on(0x607);
            ((u8 *)actor)[0xA]++;
        }
        if (((s8 *)actor)[0xA6] == 1) {
            Sound_call(0x10B, 0, 0);
        }
        break;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code8010A594", func_8010ACFC);
void func_8010AFC0(UpdateActor *);

// Per-frame update: save the previous pose, run the behaviour, then animate.
void func_8010AEEC(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    func_8010AFC0(actor);
    if (actor->flags & 2) {
        func_8002C8CC(actor, 0x30, 0x200, 0);
    }
    if (actor->step != 0) {
        func_80032488(actor);
    } else {
        actor->step++;
    }
}

RODATA_WORDS(D_80100294, "0xFFFF1637, 0x00004E3A");
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code8010A594", func_8010AFC0);
void func_8002F9C4(s32, s32);
extern u8 D_801170AC[];

// Initialises the actor's model and height, then resets its step and phase.
void func_8010B2CC(u8 *actor) {
    s32 y;

    *(s16 *)(actor + 0x64) = 0x80;
    actor[0] |= 2;
    func_8002F9C4((s32)actor, (s32)(actor + 3));
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s32 *)(actor + 0x78) = 0;
    y = func_80048E6C(actor);
    *(s16 *)(actor + 0x16) = y;
    *(s32 *)(actor + 0x20) = y << 16;
    *(s16 *)(actor + 0x6E) = 0;
    *(s16 *)(actor + 0xB0) = 0;
    *(s16 *)(actor + 0xB2) = 0;
    *(u8 **)(actor + 0x10) = D_801170AC;
    func_800322A8(actor, 0, 0);
    actor[9] = 0;
    actor[0xA] = 0;
}

void func_8010B444(UpdateActor *);

// Per-frame update: save the previous pose, run the behaviour, then animate.
void func_8010B370(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    func_8010B444(actor);
    if (actor->flags & 2) {
        func_8002C8CC(actor, 0x30, 0x200, 0);
    }
    if (actor->step != 0) {
        func_80032488(actor);
    } else {
        actor->step++;
    }
}

RODATA_FILE(01);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code8010A594", func_8010B444);

// Initialises the actor's model and height, then resets its step.
void func_8010B63C(u8 *actor) {
    s32 y;

    *(s16 *)(actor + 0x64) = 0x80;
    actor[0] |= 2;
    func_8002F9C4((s32)actor, (s32)(actor + 3));
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s32 *)(actor + 0x78) = 0;
    y = func_80048E6C(actor);
    *(s16 *)(actor + 0x16) = y;
    *(s32 *)(actor + 0x20) = y << 16;
    *(s16 *)(actor + 0x6E) = 0;
    *(s16 *)(actor + 0xB0) = 0;
    *(s16 *)(actor + 0xB2) = 0;
    func_800322A8(actor, 0, 0);
    actor[9] = 0;
}

// Places the actor at its fixed starting spot and starts its first animation.
void func_8010B6D0(UpdateActor *actor) {
    u8 *a = (u8 *)actor;

    a[3] = 1;
    *(s32 *)(a + 0x158) = 0x02000200;
    *(s32 *)(a + 0x15C) = 0x200;
    *(s32 *)(a + 0x64) = 0;
    *(s32 *)(a + 0x54) = 0;
    *(s32 *)(a + 0x58) = 0;
    *(s32 *)(a + 0x44) = 0;
    *(s32 *)(a + 0x48) = 0;
    *(s32 *)(a + 0x64) = 0;
    *(s32 *)(a + 0x70) = 0;
    *(s32 *)(a + 0x74) = 0;
    actor->rot.y = 0x800;
    actor->flags |= 2;
    actor->prevRot = actor->rot;
    actor->pos.x = -0x9C0;
    actor->pos.y = -1;
    actor->pos.z = -0x5277;
    actor->x15E = 0x4210;
    actor->fixed.x = actor->prevFixed.x = actor->pos.x << 16;
    actor->fixed.z = actor->prevFixed.z = actor->pos.z << 16;
    actor->fixed.y = actor->prevFixed.y = actor->pos.y << 16;
    func_8002F9C4((s32)actor, (s32)(a + 3));
    func_800322A8(actor, 0, 0);
    actor->routine++;
}

M2C_UNK func_8001DDE4(M2C_UNK);
extern s16 D_800B51C8;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010B7DC(UpdateActor *arg0) {
    if (D_800B51C8 < -0x5153) {
        func_8001DDE4(0x1F);
        arg0->routine += 1;
    }
    func_80032488(arg0);
    func_8002C8CC(arg0, 0x30, 0x200, 0);
    func_80051B68(arg0, 1, -1, 0);
}

M2C_UNK func_8002FEA4(u8 *, s16, M2C_UNK, M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010B858(u8 *arg0) {
    s16 temp_v0;

    if (M2C_FIELD(arg0, s16 *, 0x44) != 0) {
        if (!(*(u16 *)0x1F800002 & 7)) {
            Sound_call2(0x10D, arg0 + 0x14);
        }
        func_8002FEA4(arg0, M2C_FIELD(arg0, s16 *, 0x44), 0, 0);
        temp_v0 = func_80048E6C(arg0);
        M2C_FIELD(arg0, s16 *, 0x16) = temp_v0;
        M2C_FIELD(arg0, s32 *, 0x20) = (s32) (temp_v0 << 0x10);
    } else {
        func_80051B68((UpdateActor *) arg0, 1, -1, 0);
    }
    if (M2C_FIELD(arg0, s8 *, 0xD) == 0) {
        func_80032488((UpdateActor *) arg0);
    } else {
        func_800322A8(arg0, (s32) M2C_FIELD(arg0, s8 *, 0xE), 0);
        M2C_FIELD(arg0, s8 *, 0xD) = 0;
    }
    func_8002C8CC((UpdateActor *) arg0, 0x30, 0x200, 0);
}

void func_8010B930(u8 *work) {
    D_801170B8[work[0x8]](work);
}

extern void (*D_801170C4[])(UpdateActor *);

/* Save the previous pose, run the handler for this kind of actor and draw its shadow. */
void func_8010B96C(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_801170C4[actor->pad3[0]](actor);
    if (actor->flags & 2) {
        func_8002C8CC(actor, 12, 0x200, 0);
    }
}

extern u8 D_801170D4[];
void func_8002F9C4(s32, s32);
/* Set up the actor: flags, drawing values and starting height. */
void func_8010BA38(UpdateActor *actor) {
    s16 height;

    actor->rot.x = 0;
    actor->rot.z = 0;
    actor->turnRate = 0x40;
    actor->flags |= 2;
    func_8002F9C4((s32) actor, 0);
    M2C_FIELD(actor, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(actor, s32 *, 0x15C) = 0x200;
    actor->x15E = 0x4210;
    M2C_FIELD(actor, u8 **, 0x78) = D_801170D4;
    height = func_80048E6C(&actor->flags);
    actor->pos.y = height;
    actor->fixed.y = height << 0x10;
    M2C_FIELD(actor, s16 *, 0x360) = 0xA;
    actor->forward = 0x80;
    M2C_FIELD(actor, s16 *, 0x6E) = 0;
    M2C_FIELD(actor, s16 *, 0xB0) = 0;
    M2C_FIELD(actor, s16 *, 0xB2) = 0;
    M2C_FIELD(actor, s32 *, 0x10) = 0;
    M2C_FIELD(actor, s16 *, 0x362) = 0;
    M2C_FIELD(actor, s16 *, 0x364) = 0;
    actor->x74 = 0;
    M2C_FIELD(actor, s32 *, 0x348) = 0;
    M2C_FIELD(actor, s32 *, 0x34C) = 0;
    actor->rise = 0;
    M2C_FIELD(actor, s16 *, 0x48) = 0;
    M2C_FIELD(actor, s32 *, 0x350) = 0;
    M2C_FIELD(actor, s32 *, 0x354) = 0x80;
    actor->step = 0;
    actor->padA[2] = 0;
}

void func_8010BA38(UpdateActor *);
void func_8010C224(UpdateActor *, s32);
void func_8010C204(UpdateActor *, s32);
u8 func_8010C3F0(UpdateActor *, u32 *);
void func_8010C0B4(UpdateActor *, u32);
void func_8010C13C(UpdateActor *);
void func_8010C37C(UpdateActor *, u32);

RODATA_FILE(02);
void func_8010BB0C(UpdateActor *actor) {
    updateWanderingFlyer(actor, func_8010BA38, func_8010C224, func_8010C204,
                         func_8010C3F0, func_8010C0B4, func_8010C13C,
                         func_8010C37C);
}

s32 func_8010C24C(UpdateActor *);

void func_8010BF4C(UpdateActor *actor) {
    updateTalkingActor(actor, func_8010BA38, func_8010C24C, 0x2A);
}

/* Pick the actor's yaw rate: random when no flags are set, else by flag. */
void func_8010C0B4(UpdateActor *actor, u32 mask) {
    u8 *work = (u8 *)actor;
    s32 flags = mask;
    u8 *st = work + 0x348;
    s32 rate = M2C_FIELD(work, u16 *, 0x362);

    if (flags == 0) {
        rate = (((rand() * *(u16 *)0x1F800002) & 0xF) - 8) * 4;
    } else {
        flags >>= 0xC;
        if (flags & 1) {
            rate = 0x10;
        }
        if (flags & 2) {
            rate = -(s16)rate;
        }
    }
    M2C_FIELD(st, s16 *, 0x18) = 0;
    M2C_FIELD(st, s16 *, 0x1A) = rate;
    M2C_FIELD(st, s16 *, 0x1C) = 0;
}

u32 func_80030254(struct PL_WORK2 *, UpdateActor *);

/* Chooses the routine from the distance to the player. */
void func_8010C13C(UpdateActor *actor) {
    u32 dist = func_80030254(&Player_work, actor);

    if (dist < 0x258) {
        if (dist < 0x190) {
            if (actor->routine != 4) {
                actor->routine = 4;
            }
        } else if (actor->routine != 3) {
            actor->routine = 3;
            func_800322A8(actor, 2, 0);
            func_8010C224(actor, 0);
            func_8010C204(actor, 1);
        }
    } else if ((u32)(actor->routine - 1) >= 2) {
        actor->routine = 1;
        func_800322A8(actor, 1, 0);
        func_8010C224(actor, 0);
        func_8010C204(actor, 1);
    }
}

/* Sets the flag byte at 0x107: 0 when flag is nonzero, otherwise -1. */
void func_8010C204(UpdateActor *actor, s32 flag) {
    s8 value;

    if (flag & 0xFF) {
        *(s8 *)((u8 *)actor + 0x107) = 0;
        return;
    }
    value = -1;
    *(s8 *)((u8 *)actor + 0x107) = value;
}

/* Set or clear the two status bytes. */
void func_8010C224(UpdateActor *actor, s32 flag) {
    if (flag & 0xFF) {
        M2C_FIELD(actor, s8 *, 0xFF) = 0;
        M2C_FIELD(actor, s8 *, 0x103) = 0;
    } else {
        M2C_FIELD(actor, s8 *, 0xFF) = -1;
        M2C_FIELD(actor, s8 *, 0x103) = -1;
    }
}

extern NpcActor *D_800B5334;
extern s32 D_800A396C;
extern ActorFixed D_8011CAA8;
s32 func_80031198(ActorVector *, ActorVector *);
void func_80039FAC(ActorFixed *, s32, s32, s32);

/* If this is the actor the player is talking to, holds the player still, aims the
 * camera at the actor's head and returns 1. */
s32 func_8010C24C(UpdateActor *update) {
    NpcActor *actor = (NpcActor *)update;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    if (D_800B5334 == actor) {
        actor->targetAngle = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        player->flags &= ~2;
        player->xBD |= 0x40;
        player->x184 = 0;
        D_8011CAA8.x = actor->head.x;
        D_8011CAA8.y = actor->head.y - 0x20;
        D_8011CAA8.z = actor->head.z;
        func_80039FAC(&D_8011CAA8, 0x100, func_80031198(&player->pos, &actor->pos) + 0x800, D_800A396C);
        return 1;
    }
    return 0;
}


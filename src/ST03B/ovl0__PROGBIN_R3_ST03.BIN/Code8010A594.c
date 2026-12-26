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

INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code8010A594", func_8010A5D0);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code8010A594", func_8010A788);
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
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code8010A594", func_8010AB8C);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code8010A594", func_8010ACFC);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code8010A594", func_8010AEEC);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code8010A594", func_8010AFC0);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code8010A594", func_8010B2CC);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code8010A594", func_8010B370);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code8010A594", func_8010B444);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code8010A594", func_8010B63C);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code8010A594", func_8010B6D0);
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

INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code8010A594", func_8010BA38);
void func_8010BA38(UpdateActor *);
void func_8010C224(UpdateActor *, s32);
void func_8010C204(UpdateActor *, s32);
u8 func_8010C3F0(UpdateActor *, u32 *);
void func_8010C0B4(UpdateActor *, u32);
void func_8010C13C(UpdateActor *);
void func_8010C37C(UpdateActor *, u32);

void func_8010BB0C(UpdateActor *actor) {
    updateWanderingFlyer(actor, func_8010BA38, func_8010C224, func_8010C204,
                         func_8010C3F0, func_8010C0B4, func_8010C13C,
                         func_8010C37C);
}

s32 func_8010C24C(UpdateActor *);

void func_8010BF4C(UpdateActor *actor) {
    updateTalkingActor(actor, func_8010BA38, func_8010C24C, 0x2A);
}

INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code8010A594", func_8010C0B4);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code8010A594", func_8010C13C);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code8010A594", func_8010C204);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code8010A594", func_8010C224);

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


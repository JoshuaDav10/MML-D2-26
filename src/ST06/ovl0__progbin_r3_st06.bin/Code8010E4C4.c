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
 * func_8010D680 and no later than func_8010E4C4. */

extern void (*D_80125368[])(u8 *);
extern void (*D_801253D0[])(u8 *);
extern void (*D_801253DC[])(u8 *);
extern void (*D_80125418[])(u8 *);
extern void (*D_80125424[])(u8 *);
extern void (*D_8012547C[])(u8 *);
extern void (*D_8012551C[])(u8 *);
extern void (*D_80125568[])(u8 *);
extern void (*D_801258DC[])(u8 *);
extern void (*D_801258E8[])(u8 *);
extern void (*D_80125914[])(u8 *);
extern void (*D_80125A5C[])(u8 *);
extern void (*D_80125A6C[])(u8 *);
extern void (*D_80125A74[])(u8 *);
extern void (*D_8012B22C[])(u8 *);
extern void (*D_8012B674[])(u8 *);
extern void (*D_8012B82C[])(u8 *);
extern void (*D_8012B848[])(u8 *);
extern void (*D_8012B910[])(u8 *);

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8010E4C4);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8010EA84);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8010EB68);
extern void (*D_801251F0[])(UpdateActor *);
void func_800322A8();
void func_80032488(UpdateActor *);
void func_8002C8CC(UpdateActor *, s32, s32, s32);

/* Runs one frame of the actor's routine and animation. */
void func_8010ECE8(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_801251F0[((u8 *)actor)[3]](actor);
    if (actor->prevAction != actor->action) {
        func_800322A8(actor, actor->action, 0);
    } else {
        func_80032488(actor);
    }
    if (actor->flags & 2) {
        func_8002C8CC(actor, 0x30, 0x200, 0);
    }
    actor->prevAction = actor->action;
}

M2C_UNK func_8010EF94();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010EDEC(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 8) == 0) {
        func_8010EF94();
        M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
    }
}

RODATA_FILE(01);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8010EE38);
extern u8 D_801251F8[];
/* Sets up a still actor standing on the floor. */
M2C_UNK func_8010EF94(actor)
    u8 *actor;
{
    s32 y;

    actor[0] |= 2;
    func_8002F9C4((s32)actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s32 *)(actor + 0x78) = 0;
    y = func_80048E6C(actor);
    *(s16 *)(actor + 0x16) = y;
    *(s32 *)(actor + 0x20) = y << 16;
    *(u8 **)(actor + 0x10) = D_801251F8;
    *(s16 *)(actor + 0x6E) = 0;
    *(s16 *)(actor + 0xB0) = 0;
    *(s16 *)(actor + 0xB2) = 0;
    actor[0xAC] = 0;
    actor[0xAD] = 0xFF;
}

extern NpcActor *D_800B5334;
extern s32 D_800A396C;
extern ActorFixed D_8012BA40;
s32 func_80031198(void *, void *);
void func_80039FAC(ActorFixed *, s32, s32, s32);

/* If this is the actor the player is talking to, holds the player still, aims the
 * camera at the actor's head and returns 1. */
s32 func_8010F024(UpdateActor *update) {
    NpcActor *actor = (NpcActor *)update;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    if (D_800B5334 == actor) {
        actor->targetAngle = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        player->flags &= ~2;
        player->xBD |= 0x80;
        player->x184 = 0;
        D_8012BA40.x = actor->head.x;
        D_8012BA40.y = actor->head.y - 0x20;
        D_8012BA40.z = actor->head.z;
        func_80039FAC(&D_8012BA40, 0x100, func_80031198(&player->pos, &actor->pos) + 0x800, D_800A396C);
        return 1;
    }
    return 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8010F154);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8010F35C);
M2C_UNK func_801107A0(UpdateActor *);
M2C_UNK func_80110AF0();
extern s32 (*D_80125218[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F490(UpdateActor *arg0) {
    if (M2C_FIELD(arg0, u16 *, 0x32C) & 2) {
        func_80110AF0();
    }
    D_80125218[arg0->step](arg0);
    if (M2C_FIELD(arg0, u16 *, 0x32C) & 1) {
        func_801107A0(arg0);
        M2C_FIELD(arg0, s16 *, 0xA) = 0;
        M2C_FIELD(arg0, u16 *, 0x32C) = (u16) (M2C_FIELD(arg0, u16 *, 0x32C) & 0xFFFE);
    }
    func_80051B68(arg0, 1, 0, 0x01000008);
    M2C_FIELD(arg0, s32 *, 0x340) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8010F53C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8010F618);
M2C_UNK func_80110AF0();
extern s32 (*D_80125234[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F7E8(void *arg0) {
    if (M2C_FIELD(arg0, u16 *, 0x32C) & 2) {
        func_80110AF0();
    }
    D_80125234[M2C_FIELD(arg0, u8 *, 9)](arg0);
    M2C_FIELD(arg0, s32 *, 0x340) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8010F850);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8010F8B0);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8010FCB4);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8010FD0C);
RODATA_FILE(02);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8010FF90);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80110398);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80110400(void *arg0) {
    s16 temp_v0;

    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        M2C_FIELD(arg0, u8 *, 0xA) = 1U;
        M2C_FIELD(arg0, s8 *, 0xAC) = 1;
        M2C_FIELD(arg0, s16 *, 0x366) = 0x200;
        M2C_FIELD(arg0, s16 *, 0x368) = -0x301;
        M2C_FIELD(arg0, s16 *, 0x36A) = 0x1400;
        return;
    }
    temp_v0 = func_80031BEC(arg0 + 0x14, arg0 + 0x366, M2C_FIELD(arg0, s16 *, 0x56), 0x10);
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(arg0, s16 *, 0x56) + temp_v0) & 0xFFF);
    if ((temp_v0 << 0x10) == 0) {
        M2C_FIELD(arg0, u16 *, 0x32C) = (u16) (M2C_FIELD(arg0, u16 *, 0x32C) | 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80110498);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80110514);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801106A4);
u8 *func_80031618();

/* Spawns a child effect at the given position. */
void func_80110734(u16 *pos) {
    u8 *child = func_80031618();

    if (child != 0) {
        child[0] = 5;
        child[2] = 0x80;
        child[3] = 0x42;
        *(u16 *)(child + 0x38) = pos[0];
        *(u16 *)(child + 0x3A) = pos[1];
        *(u16 *)(child + 0x3C) = pos[2];
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801107A0);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80110A54);
M2C_UNK Sound_call2(M2C_UNK, void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_80110AF0(void *arg0) {
    s32 temp_a0;
    s32 temp_a1;
    void *temp_s1;

    temp_s1 = arg0 + 0x328;
    temp_a0 = M2C_FIELD(arg0, s32 *, 0x340);
    temp_a1 = temp_a0 & 0xFFFFFF;
    M2C_FIELD(arg0, u16 *, 0xB2) = (u16) M2C_FIELD(arg0, u16 *, 0x6E);
    if ((temp_a1 != 0) && (temp_a0 & 0x18000000)) {
        M2C_FIELD(arg0, s16 *, 0x15E) = 0x7FFF;
        M2C_FIELD(arg0, u16 *, 0x6E) = (u16) (M2C_FIELD(arg0, u16 *, 0x6E) - temp_a1);
        Sound_call2(0xA0, arg0 + 0x14);
    }
    if ((s16) M2C_FIELD(arg0, u16 *, 0x6E) <= 0) {
        M2C_FIELD(temp_s1, u16 *, 4) = (u16) ((M2C_FIELD(temp_s1, u16 *, 4) & 0xFFFD) | 4);
        M2C_FIELD(arg0, s8 *, 8) = 2;
        M2C_FIELD(arg0, s8 *, 9) = 1;
        M2C_FIELD(arg0, s16 *, 0xA) = 0;
    }
    return 1;
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80110BA4);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80110CFC);
M2C_UNK func_80111A30(void *);
M2C_UNK func_80111AFC(void *);
M2C_UNK func_80111CF8(void *);
M2C_UNK func_80111DF0();
extern s32 (*D_8012525C[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80110E20(void *arg0) {
    u16 temp_a0;
    void *temp_s1;

    temp_s1 = arg0 + 0x328;
    if (M2C_FIELD(arg0, u16 *, 0x32C) & 2) {
        func_80111DF0();
    }
    D_8012525C[M2C_FIELD(arg0, u8 *, 9)](arg0);
    temp_a0 = M2C_FIELD(arg0, u16 *, 0x32C);
    if (!(temp_a0 & 0x200) && (M2C_FIELD(arg0, u8 *, 9) != 3)) {
        if ((temp_a0 & 0x80) && ((u32) M2C_FIELD(arg0, u32 *, 0x360) < 0x800U)) {
            func_80111A30(arg0);
        } else {
            func_80111AFC(arg0);
        }
    }
    if (M2C_FIELD(temp_s1, u16 *, 4) & 1) {
        func_80111CF8(arg0);
        M2C_FIELD(arg0, s8 *, 0xB) = 0;
        M2C_FIELD(temp_s1, u16 *, 4) = (u16) (M2C_FIELD(temp_s1, u16 *, 4) & 0xFFFE);
    }
    M2C_FIELD(temp_s1, s32 *, 0x18) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80110F18);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801110D8);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80111250(void *arg0) {
    M2C_FIELD(arg0, u16 *, 0x32C) = (u16) (M2C_FIELD(arg0, u16 *, 0x32C) | 1);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80111264);
RODATA_FILE(03);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011146C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011193C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80111A30);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80111AFC);

/* Spawns a child effect at the given position. */
void func_80111BE0(u16 *pos) {
    u8 *child = func_80031618();

    if (child != 0) {
        child[0] = 5;
        child[2] = 0x80;
        child[3] = 0x42;
        *(u16 *)(child + 0x38) = pos[0];
        *(u16 *)(child + 0x3A) = pos[1];
        *(u16 *)(child + 0x3C) = pos[2];
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80111C4C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80111CF8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80111D54);
M2C_UNK Sound_call2(M2C_UNK, void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_80111DF0(void *arg0) {
    s32 temp_a0;
    s32 temp_a1;
    void *temp_s1;

    temp_s1 = arg0 + 0x328;
    temp_a0 = M2C_FIELD(arg0, s32 *, 0x340);
    temp_a1 = temp_a0 & 0xFFFFFF;
    M2C_FIELD(arg0, u16 *, 0xB2) = (u16) M2C_FIELD(arg0, u16 *, 0x6E);
    if ((temp_a1 != 0) && (temp_a0 & 0x18000000)) {
        M2C_FIELD(arg0, s16 *, 0x15E) = 0x7FFF;
        M2C_FIELD(arg0, u16 *, 0x6E) = (u16) (M2C_FIELD(arg0, u16 *, 0x6E) - temp_a1);
        Sound_call2(0xA0, arg0 + 0x14);
    }
    if ((s16) M2C_FIELD(arg0, u16 *, 0x6E) <= 0) {
        M2C_FIELD(temp_s1, u16 *, 4) = (u16) ((M2C_FIELD(temp_s1, u16 *, 4) & 0xFFFD) | 4);
        M2C_FIELD(arg0, s8 *, 9) = 3;
        M2C_FIELD(arg0, s16 *, 0xA) = 0;
        M2C_FIELD(arg0, u8 *, 0xC) = (u8) (M2C_FIELD(arg0, u8 *, 0xC) | 4);
    }
    return 1;
}

void func_80111EA8(u8 *work) {
    D_80125368[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80111EE4);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011201C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801121A8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801121C8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801121E8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011227C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011232C);
M2C_UNK Sce_flag_on(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_80112488(s32 arg0) {
    if (D_800B5334 == arg0) {
        Sce_flag_on(0x605);
        D_800B5334 = NULL;
    }
    return 1;
}

extern void (*D_801253BC[])(AnimActor *);

/* Saves the previous pose, runs the current routine, then draws the shadow and
 * steps the animation. The first call only counts itself and does not animate. */
void func_801124BC(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_801253BC[actor->type](actor);
    if (actor->flags & 2) {
        func_8002C8CC((UpdateActor *)actor, 0x30, 0x200, 0);
    }
    if (actor->step != 0) {
        func_80032488((UpdateActor *)actor);
    } else {
        actor->step++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801125AC);

void func_801129A4(UpdateActor *);
s32 func_80112A60(UpdateActor *);

void func_8011283C(UpdateActor *actor) {
    updateTalkingActor(actor, func_801129A4, func_80112A60, 0x49);
}

extern u8 D_801253C4[];

/* Sets up the actor's starting pose, position and behaviour table. */
void func_801129A4(UpdateActor *arg0) {
    u8 *work = (u8 *)arg0;
    s16 height;

    *(s16 *)(work + 0x56) = 0x12C;
    *(s16 *)(work + 0x54) = 0;
    *(s16 *)(work + 0x58) = 0;
    *(s16 *)(work + 0x64) = 0x80;
    *(s16 *)(work + 0x48) = 0;
    *(s16 *)(work + 0x46) = 0;
    *(s16 *)(work + 0x44) = 0;
    work[0] |= 2;
    func_8002F9C4((s32)work, 0);
    *(s32 *)(work + 0x158) = 0x02000200;
    *(s32 *)(work + 0x15C) = 0x200;
    *(s16 *)(work + 0x15E) = 0x4210;
    *(s32 *)(work + 0x78) = 0;
    height = func_80048E6C(work);
    *(s16 *)(work + 0x16) = height;
    *(s32 *)(work + 0x20) = height << 16;
    *(s16 *)(work + 0x6E) = 0;
    *(s16 *)(work + 0xB0) = 0;
    *(s16 *)(work + 0xB2) = 0;
    *(u8 **)(work + 0x10) = D_801253C4;
    func_800322A8(work, 0, 0);
    work[9] = 0;
}

extern NpcActor *D_800B5334;
extern s32 D_800A396C;
extern ActorFixed D_8012BA60;

/* If this is the actor the player is talking to, holds the player still, aims the
 * camera at the actor's head and returns 1. */
s32 func_80112A60(UpdateActor *update) {
    NpcActor *actor = (NpcActor *)update;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    if (D_800B5334 == actor) {
        actor->targetAngle = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        player->flags &= ~2;
        player->xBD |= 0x40;
        player->x184 = 0;
        D_8012BA60.x = actor->head.x;
        D_8012BA60.y = actor->head.y - 0x20;
        D_8012BA60.z = actor->head.z;
        func_80039FAC(&D_8012BA60, 0x100, func_80031198(&player->pos, &actor->pos) + 0x800, D_800A396C);
        return 1;
    }
    return 0;
}

extern void (*D_801253F0[])(UpdateActor *);
void func_80112B90(UpdateActor *arg0) {
    arg0->x15E = 0x4210;
    if (arg0->flags & 2) {
        func_8002C8CC(arg0, 0x30, 0x200, 0);
    }
    D_801253F0[arg0->pad3[0]](arg0);
    if (arg0->step != 0) {
        func_80051B68(arg0, 3, -1, 0);
    } else {
        func_80051B68(arg0, 1, -1, 0);
    }
}

void func_80112C24(u8 *work) {
    D_801253D0[work[0x8]](work);
}

void func_80112C60(u8 *work) {
    D_801253DC[work[0x8]](work);
}

#include "stage_spawn_112c9c.h"
extern u8 D_801253F8[];

/* Sets up the actor at its starting place. */
void func_80112C9C(u8 *arg) {
    Spawned112C9C *obj = (Spawned112C9C *)arg;

    obj->flags |= 2;
    func_8002F9C4((s32)obj, 0);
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
    func_800322A8(obj, obj->kind, 0);
    obj->done = 0;
    obj->routine++;
}

extern u8 D_800B526D;
extern s16 D_8012BA70;

/* When this actor is the talk partner, frame the player and start talking. */
void func_80112DB8(UpdateActor *actor) {
    u8 *player = (u8 *)&Player_work;
    ActorFixed target;

    if ((u8 *)D_800B5334 == (u8 *)actor) {
        D_800B5334 = 0;
        player[0] &= 0xFD;
        D_800B526D |= 0x80;
        target.x = M2C_FIELD(actor, s16 *, 0x180);
        target.y = M2C_FIELD(actor, s16 *, 0x182) - 0x20;
        target.z = M2C_FIELD(actor, s16 *, 0x184);
        func_80039FAC(&target, 0x100, func_80031198((ActorVector *)(player + 0x14), &actor->pos) + 0x800, D_800A396C);
        func_800322A8(actor, 1, 0);
        D_8012BA70 = func_80031198(&actor->pos, (ActorVector *)(player + 0x14));
        actor->routine = 2;
    } else if ((s8)actor->options == 0) {
        func_80032488(actor);
    } else {
        func_800322A8(actor, (s8)actor->padE[0], 0);
        actor->options = 0;
    }
}

/* Move, then end the actor or start the queued animation. */
void func_80112ED0(UpdateActor *actor) {
    func_8002FEA4(actor, actor->forward, 0, 0);
    if (M2C_FIELD(actor, s8 *, 0xD) == 0) {
        func_80032488(actor);
        return;
    }
    func_800322A8(actor, M2C_FIELD(actor, s8 *, 0xE), 0);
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

/* Saves the spawn pose as the home pose and starts the idle motion. */
void func_80112F34(u8 *arg) {
    Spawned_8010C0F4 *obj = (Spawned_8010C0F4 *)arg;

    obj->flags |= 2;
    func_8002F9C4((s32)obj, 0);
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
    obj->radius = 0x80;
    func_800322A8(obj, obj->kind, 0);
    obj->done = 0;
    obj->routine++;
}

/* Turn to face the target; once aligned and idle, start the next action. */
void func_8011304C(UpdateActor *actor) {
    s16 turn = func_80031D5C(D_8012BA70, actor->rot.y, actor->turnRate);

    actor->rot.y = ((u16)actor->rot.y + turn) & 0xFFF;
    if (turn == 0 && func_8003A13C() == 0) {
        func_80063BC8(&actor->pos, 3, 0, (s8)actor->padA[2]);
        func_800322A8(actor, 8, 0);
        actor->step = 1;
        actor->routine++;
    } else {
        func_80032488(actor);
    }
}

extern s8 D_800987B0;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801130F4(UpdateActor *arg0) {
    if (D_800987B0 == 0) {
        func_80039E18();
        func_800322A8(arg0, 1, 0);
        arg0->routine += 1;
        return;
    }
    func_80032488(arg0);
}

/* Turns toward the saved heading, then hands control back to the player. */
void func_80113158(UpdateActor *actor) {
    u8 *player = (u8 *)&Player_work;
    s16 turn = func_80031D5C(actor->prevRot.y, actor->rot.y, actor->turnRate);

    actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    if (turn == 0 && func_8003A13C() == 0) {
        func_800322A8(actor, 0, 0);
        actor->step = 0;
        D_800B526D &= 0x7F;
        player[0] |= 2;
        actor->routine = 1;
    } else {
        func_80032488(actor);
    }
}

extern void (*D_80125404[])(UpdateActor *);

/* Runs one frame of the actor's routine and animation. */
void func_8011320C(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_80125404[((u8 *)actor)[3]](actor);
    if (actor->prevAction != actor->action) {
        func_800322A8(actor, actor->action, 0);
    } else {
        func_80032488(actor);
    }
    if (actor->flags & 2) {
        func_8002C8CC(actor, 0x50, 0x200, 0);
    }
    actor->prevAction = actor->action;
}

M2C_UNK func_801134B8();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80113310(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 8) == 0) {
        func_801134B8();
        M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
    }
}

RODATA_FILE(04);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011335C);
extern u8 D_8012540C[];
/* Sets up a still actor standing on the floor. */
M2C_UNK func_801134B8(actor)
    u8 *actor;
{
    s32 y;

    actor[0] |= 2;
    func_8002F9C4((s32)actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s32 *)(actor + 0x78) = 0;
    y = func_80048E6C(actor);
    *(s16 *)(actor + 0x16) = y;
    *(s32 *)(actor + 0x20) = y << 16;
    *(u8 **)(actor + 0x10) = D_8012540C;
    *(s16 *)(actor + 0x6E) = 0;
    *(s16 *)(actor + 0xB0) = 0;
    *(s16 *)(actor + 0xB2) = 0;
    actor[0xAC] = 0;
    actor[0xAD] = 0xFF;
}

extern NpcActor *D_800B5334;
extern s32 D_800A396C;
extern ActorFixed D_8012BA78;

/* If this is the actor the player is talking to, holds the player still, aims the
 * camera at the actor's head and returns 1. */
s32 func_80113548(UpdateActor *update) {
    NpcActor *actor = (NpcActor *)update;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    if (D_800B5334 == actor) {
        actor->targetAngle = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        player->flags &= ~2;
        player->xBD |= 0x80;
        player->x184 = 0;
        D_8012BA78.x = actor->head.x;
        D_8012BA78.y = actor->head.y - 0x20;
        D_8012BA78.z = actor->head.z;
        func_80039FAC(&D_8012BA78, 0x100, func_80031198(&player->pos, &actor->pos) + 0x800, D_800A396C);
        return 1;
    }
    return 0;
}

extern void (*D_80125438[])(UpdateActor *);
void func_80113678(UpdateActor *arg0) {
    arg0->x15E = 0x4210;
    if (arg0->flags & 2) {
        func_8002C8CC(arg0, 0x30, 0x200, 0);
    }
    D_80125438[arg0->pad3[0]](arg0);
    if (arg0->step != 0) {
        func_80051B68(arg0, 3, -1, 0);
    } else {
        func_80051B68(arg0, 1, -1, 0);
    }
}

void func_8011370C(u8 *work) {
    D_80125418[work[0x8]](work);
}

void func_80113748(u8 *work) {
    D_80125424[work[0x8]](work);
}

extern u8 D_80125440[];

/* Sets up the actor at its starting place. */
void func_80113784(u8 *arg) {
    Spawned112C9C *obj = (Spawned112C9C *)arg;

    obj->flags |= 2;
    func_8002F9C4((s32)obj, 0);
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
    func_800322A8(obj, obj->kind, 0);
    obj->done = 0;
    obj->routine++;
}

extern s16 D_8012BA88;

/* When this actor is the talk partner, frame the player and start talking. */
void func_801138A0(UpdateActor *actor) {
    u8 *player = (u8 *)&Player_work;
    ActorFixed target;

    if ((u8 *)D_800B5334 == (u8 *)actor) {
        D_800B5334 = 0;
        player[0] &= 0xFD;
        D_800B526D |= 0x80;
        target.x = M2C_FIELD(actor, s16 *, 0x180);
        target.y = M2C_FIELD(actor, s16 *, 0x182) - 0x20;
        target.z = M2C_FIELD(actor, s16 *, 0x184);
        func_80039FAC(&target, 0x100, func_80031198((ActorVector *)(player + 0x14), &actor->pos) + 0x800, D_800A396C);
        func_800322A8(actor, 1, 0);
        D_8012BA88 = func_80031198(&actor->pos, (ActorVector *)(player + 0x14));
        actor->routine = 2;
    } else if ((s8)actor->options == 0) {
        func_80032488(actor);
    } else {
        func_800322A8(actor, (s8)actor->padE[0], 0);
        actor->options = 0;
    }
}

/* Move, then end the actor or start the queued animation. */
void func_801139B8(UpdateActor *actor) {
    func_8002FEA4(actor, actor->forward, 0, 0);
    if (M2C_FIELD(actor, s8 *, 0xD) == 0) {
        func_80032488(actor);
        return;
    }
    func_800322A8(actor, M2C_FIELD(actor, s8 *, 0xE), 0);
    M2C_FIELD(actor, s8 *, 0xD) = 0;
}

void func_8002F9C4(s32, s32);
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

/* Saves the spawn pose as the home pose and starts the idle motion. */
void func_80113A1C(u8 *arg) {
    Spawned_8010E234 *obj = (Spawned_8010E234 *)arg;

    obj->flags |= 2;
    func_8002F9C4((s32)obj, 0);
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
    func_800322A8(obj, obj->kind, 0);
    obj->done = 0;
    obj->routine++;
}

/* Turn to face the target; once aligned and idle, start the next action. */
void func_80113B34(UpdateActor *actor) {
    s16 turn = func_80031D5C(D_8012BA88, actor->rot.y, actor->turnRate);

    actor->rot.y = ((u16)actor->rot.y + turn) & 0xFFF;
    if (turn == 0 && func_8003A13C() == 0) {
        func_80063BC8(&actor->pos, 1, 0, (s8)actor->padA[2]);
        func_800322A8(actor, 8, 0);
        actor->step = 1;
        actor->routine++;
    } else {
        func_80032488(actor);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80113BDC(UpdateActor *arg0) {
    if (D_800987B0 == 0) {
        func_80039E18();
        func_800322A8(arg0, 1, 0);
        arg0->routine += 1;
        return;
    }
    func_80032488(arg0);
}

/* Turns toward the saved heading, then hands control back to the player. */
void func_80113C40(UpdateActor *actor) {
    u8 *player = (u8 *)&Player_work;
    s16 turn = func_80031D5C(actor->prevRot.y, actor->rot.y, actor->turnRate);

    actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    if (turn == 0 && func_8003A13C() == 0) {
        func_800322A8(actor, 0, 0);
        actor->step = 0;
        D_800B526D &= 0x7F;
        player[0] |= 2;
        actor->routine = 1;
    } else {
        func_80032488(actor);
    }
}

extern void (*D_8012544C[])(AnimActor *);

/* Saves the previous pose, runs the current routine, then draws the shadow and
 * steps the animation. The first call only counts itself and does not animate. */
void func_80113CF4(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_8012544C[actor->routine](actor);
    if (actor->flags & 2) {
        func_8002C8CC((UpdateActor *)actor, 0x30, 0x200, 0);
    }
    if (actor->phase != 0) {
        func_80032488((UpdateActor *)actor);
    } else {
        actor->phase++;
    }
}

extern u8 D_80125458[];

/* Sets up the actor's sprite, height and first animation. */
void func_80113DE4(u8 *actor) {
    s16 height;
    s32 unused[4];

    *(s16 *)(actor + 0x64) = 0x80;
    actor[0] |= 2;
    func_8002F9C4((s32)actor, 0);
    *(s32 *)(actor + 0x158) = 0x2000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0x4210;
    height = func_80048E6C(actor);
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
    func_800322A8(actor, 2, 0);
}

RODATA_FILE(05);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80113EA0);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801140DC);

extern void (*D_80125464[])(AnimActor *);

/* Saves the previous pose, runs the current routine, then draws the shadow and
 * steps the animation. The first call only counts itself and does not animate. */
void func_801140FC(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_80125464[actor->routine](actor);
    if (actor->flags & 2) {
        func_8002C8CC((UpdateActor *)actor, 0x30, 0x200, 0);
    }
    if (actor->phase != 0) {
        func_80032488((UpdateActor *)actor);
    } else {
        actor->phase++;
    }
}

extern u8 D_80125470[];

/* Sets up the actor's sprite, height and first animation. */
void func_801141EC(u8 *actor) {
    s16 height;
    s32 unused[4];

    *(s16 *)(actor + 0x64) = 0x80;
    actor[0] |= 2;
    func_8002F9C4((s32)actor, 0);
    *(s32 *)(actor + 0x158) = 0x2000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0x4210;
    height = func_80048E6C(actor);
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
    func_800322A8(actor, 2, 0);
}

RODATA_FILE(06);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801142A8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80114430);

void func_80114450(u8 *work) {
    D_8012547C[work[0x3]](work);
}

M2C_UNK func_80114880(void *);
extern s32 (*D_80125480[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8011448C(void *arg0) {
    D_80125480[M2C_FIELD(arg0, u8 *, 8)]();
    func_80114880(arg0);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801144DC);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80114648);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80114798);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80114880);

void func_8011494C(u8 *work) {
    D_8012551C[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80114988);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80114AE8(void *arg0) {
    M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
}

M2C_UNK Sound_call2(M2C_UNK, void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80114AFC(void *arg0) {
    M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
    Sound_call2(0xFF, arg0 + 0x14);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80114B30);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80114CFC);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80114DC4);
M2C_UNK func_8001B2F0(M2C_UNK);
M2C_UNK func_80031824();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80114EE4(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xC) = 1;
    func_80031824();
    func_8001B2F0(0x12);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80114F10);
M2C_UNK func_800341BC(void *, M2C_UNK, M2C_UNK, M2C_UNK, s32, s32, s32, s32, s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80114F48(void *arg0) {
    func_800341BC(arg0 + 0x1A0, 0x20, 0, 0xA000, (s32) M2C_FIELD(arg0, u8 *, 1), arg0 + 0x2D0, 0x64000010, 0, 0);
    M2C_FIELD(arg0, s32 *, 0x2D0) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80114FA8);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8011505C(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x2D8) = (s32) (M2C_FIELD(arg0, s32 *, 0x2D8) & ~(1 << arg1));
}

extern s32 (*D_80125538[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80115078(UpdateActor *arg0) {
    u8 temp_v0;
    u8 temp_v0_2;

    if (arg0->flags & 2) {
        func_8002C8CC(arg0, 0x30, 0x100, 0);
    }
    D_80125538[arg0->routine](arg0);
    temp_v0 = arg0->padE[0] + 1;
    arg0->padE[0] = temp_v0;
    if ((s8) temp_v0 >= 3) {
        arg0->padE[0] = 0;
        temp_v0_2 = arg0->padAE[0x4E] + 1;
        arg0->padAE[0x4E] = temp_v0_2;
        if ((u32) (temp_v0_2 & 0xFF) >= 5U) {
            arg0->padAE[0x4E] = 1;
        }
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80115128);
M2C_UNK func_8002FEA4(UpdateActor *, M2C_UNK, M2C_UNK, M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801151D8(UpdateActor *arg0) {
    u8 temp_v0;

    func_80032488(arg0);
    func_8002FEA4(arg0, 0x61, 0, 0);
    temp_v0 = arg0->padE[1];
    arg0->padE[1] = temp_v0 + 1;
    if ((s8) temp_v0 == 0x2D) {
        arg0->routine += 1;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80115248(UpdateActor *arg0) {
    func_80032488(arg0);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80115268);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801152B0);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80115330);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801153B0);
extern s32 (*D_80125554[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801154E4(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x15E) = 0x4210;
    D_80125554[M2C_FIELD(arg0, u8 *, 8)]();
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80115524);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801155C8(void *arg0) {
    func_80032488(arg0);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801155E8);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80115670(UpdateActor *arg0) {
    M2C_FIELD(arg0, s16 *, 0x4C) = -0x40;
    arg0->routine = 4;
    func_80032488(arg0);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011569C);

void func_80115764(u8 *work) {
    D_80125568[work[0x3]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801157A0);
/* Actor update: applies the sprite flag, runs the state routine, then sets the move mode from step. */
extern s32 (*D_8012556C[])();

void func_801158B8(UpdateActor *arg0) {
    arg0->x15E = 0x4210;
    if (arg0->flags & 2) {
        func_8002C8CC(arg0, 0x30, 0x200, 0);
    }
    D_8012556C[arg0->routine](arg0);
    if (arg0->step != 0) {
        func_80051B68(arg0, 3, -1, 0);
    } else {
        func_80051B68(arg0, 1, -1, 0);
    }
}

/* Sets up the actor and remembers its starting pose. */
void func_8011594C(UpdateActor *actor) {
    actor->flags |= 2;
    func_8002F9C4((s32)actor, 0);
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
    func_800322A8(actor, *(s8 *)((u8 *)actor + 0xE), 0);
    actor->options = 0;
    actor->routine++;
}

/* Move, then end the actor or start the queued animation. */
void func_80115A58(UpdateActor *actor) {
    func_8002FEA4(actor, actor->forward, 0, 0);
    if (M2C_FIELD(actor, s8 *, 0xD) == 0) {
        func_80032488(actor);
        return;
    }
    func_800322A8(actor, M2C_FIELD(actor, s8 *, 0xE), 0);
    M2C_FIELD(actor, s8 *, 0xD) = 0;
}

extern void (*D_80125580[])(AnimActor *);

/* Saves the previous pose, runs the current routine, then draws the shadow and
 * steps the animation. The first call only counts itself and does not animate. */
void func_80115ABC(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_80125580[actor->routine](actor);
    if (actor->flags & 2) {
        func_8002C8CC((UpdateActor *)actor, 0xC, 0x200, 0);
    }
    if (actor->xB != 0) {
        func_80032488((UpdateActor *)actor);
    } else {
        actor->xB++;
    }
}

#include "stage_st03_vec.h"

void func_800322A8();

// Spawns the actor above the floor with a random drift and timer.
void func_80115BAC(u8 *actor) {
    s32 y;

    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x56) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s16 *)(actor + 0x64) = 0x80;
    actor[0] |= 2;
    *(s16 *)(actor + 0x66) = (rand() & 0xF) - 8;
    func_8002F9C4((s32)actor, 0);
    *(s32 *)(actor + 0x158) = 0x01800180;
    *(s32 *)(actor + 0x15C) = 0x180;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s32 *)(actor + 0x78) = 0;
    y = func_80048E6C(actor) - 0x64;
    *(s16 *)(actor + 0x16) = y;
    *(s32 *)(actor + 0x20) = y << 16;
    *(VecSt03 *)(actor + 0x364) = *(VecSt03 *)(actor + 0x14);
    *(s16 *)(actor + 0x6E) = 0;
    *(s16 *)(actor + 0xB0) = 0;
    *(s16 *)(actor + 0xB2) = 0;
    *(s16 *)(actor + 0x44) = 0x10;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x48) = 0;
    *(s16 *)(actor + 0x34C) = (rand() & 0x7F) | 1;
    func_800322A8(actor, 0, 0);
    actor[8] = 1;
    actor[0xB] = 0;
}

void func_80115E04(SpinningActor *actor);

/* Spins the actor. When the timer runs out, switches to routine 3. */
void func_80115CAC(SpinningActor *actor) {
    actor->angle = (actor->angle + actor->turnRate) & 0xFFF;
    if (--actor->timer == 0) {
        actor->routine = 3;
        actor->step = 0;
    }
    func_80115E04(actor);
}

/* Track the target point: wait until out of range, then turn until reached. */
void func_80115D04(u8 *work) {
    u8 *pos = work + 0x14;
    u8 *target = work + 0x364;

    M2C_FIELD(work, u32 *, 0x350) = func_800302E4((void *)pos, (void *)target) >> 7;
    switch (work[9]) {
    case 0:
        if (M2C_FIELD(work, u32 *, 0x350) < M2C_FIELD(work, s8 *, 0xD) || M2C_FIELD(work, s8 *, 0xD) == 0) {
            goto arrive;
        }
        work[9]++;
        break;
    case 1:
        M2C_FIELD(work, s16 *, 0x56) = (M2C_FIELD(work, u16 *, 0x56) + func_80031BEC(pos, target, M2C_FIELD(work, s16 *, 0x56), M2C_FIELD(work, s16 *, 0x64))) & 0xFFF;
        if (M2C_FIELD(work, u32 *, 0x350) < 2) {
arrive:
            func_80115EE0((void *)work);
            work[8] = 1;
            work[9] = 0;
        }
        break;
    }
    func_80115E04((void *)work);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80115DE4);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80115E04);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80115EE0);
extern void (*D_801255A0[])(u8 *);

/* Runs the current step, then updates the actor and its face. */
void func_80115F34(u8 *actor) {
    WideFaceAnim *face = (WideFaceAnim *)(actor + 0x4E0);

    D_801255A0[actor[9]](actor);
    if (*(s8 *)(actor + 0xD) == 0) {
        func_80032488((UpdateActor *)actor);
    }
    func_80116AD4(actor, face);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80115FA8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80116048);
/* Starts the talk channel once (state byte 0xA at zero), then advances the state byte. */
void func_801160B4(void *arg0) {
    u8 *s1;

    s1 = (u8 *)arg0 + 0x4E0;
    if (*((u8 *)arg0 + 0xA) == 0) {
        func_800322A8(arg0, 1, 0);
        func_80116A8C((s32)arg0, (void *)s1, 1);
        *((u8 *)arg0 + 0xA) = *((u8 *)arg0 + 0xA) + 1;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011611C);
extern s32 D_800C4C58;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8011620C(void *arg0) {
    ChannelPair *temp_s1;

    temp_s1 = arg0 + 0x4E0;
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        func_800322A8(arg0, 3, 0);
        func_80116A8C((s32) arg0, temp_s1, 6);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
    if (D_800C4C58 == 0x23A) {
        func_80116A8C((s32) arg0, temp_s1, 7);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80116294);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80116304(void *arg0) {
    ChannelPair *temp_s1;

    temp_s1 = arg0 + 0x4E0;
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        func_800322A8(arg0, 5, 0);
        M2C_FIELD(arg0, s8 *, 0x118) = 0x16;
        func_80116A8C((s32) arg0, temp_s1, 9);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
    if (D_800C4C58 == 0x1E) {
        func_80116A8C((s32) arg0, temp_s1, 0xA);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80116394(void *arg0) {
    ChannelPair *temp_s1;

    temp_s1 = arg0 + 0x4E0;
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        func_800322A8(arg0, 6, 0);
        M2C_FIELD(arg0, s8 *, 0x118) = 0x15;
        func_80116A8C((s32) arg0, temp_s1, 0xB);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
    if (D_800C4C58 == 0xF2) {
        func_80116A8C((s32) arg0, temp_s1, 0);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80116424);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80116488(void *arg0) {
    ChannelPair *temp_s1;

    temp_s1 = arg0 + 0x4E0;
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        M2C_FIELD(arg0, s16 *, 0x14) = 0;
        M2C_FIELD(arg0, s16 *, 0x16) = 0;
        M2C_FIELD(arg0, s16 *, 0x18) = -0x32;
        func_800322A8(arg0, 7, 0);
        func_80116A8C((s32) arg0, temp_s1, 0xD);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
    if (D_800C4C58 == 0x78) {
        func_80116A8C((s32) arg0, temp_s1, 0xE);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80116520(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        func_800322A8(arg0, 8, 0);
        M2C_FIELD(arg0, s8 *, 0x118) = 8;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80116570(void *arg0) {
    ChannelPair *temp_s1;

    temp_s1 = arg0 + 0x4E0;
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        func_800322A8(arg0, 9, 0);
        func_80116A8C((s32) arg0, temp_s1, 0xF);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
    if (D_800C4C58 == 0x4B) {
        M2C_FIELD(arg0, u8 *, 0xD) = (u8) (M2C_FIELD(arg0, u8 *, 0xD) + 1);
    }
    if (D_800C4C58 == 0x5C) {
        func_80116A8C((s32) arg0, temp_s1, 0x11);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011661C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80116760);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011680C);

/* On the first step, starts animation 13 and advances. */
void func_801168E0(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 13, 0);
        actor[0xA]++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011692C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80116994(void *arg0) {
    ChannelPair *temp_s1;

    temp_s1 = arg0 + 0x4E0;
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        func_800322A8(arg0, 17, 0);
        func_80116A8C((s32) arg0, temp_s1, 0x18);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
    if (D_800C4C58 == 0x23a) {
        M2C_FIELD(arg0, u8 *, 0xD) = (u8) (M2C_FIELD(arg0, u8 *, 0xD) + 1);
    }
    if (D_800C4C58 == 0x258) {
        func_80116A8C((s32) arg0, temp_s1, 0x19);
    }
}

/* On the first step, starts animation 15 and advances. */
void func_80116A40(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 15, 0);
        actor[0xA]++;
    }
}

extern s32 D_801257A4[];
extern s32 D_80125810[];

/* Resets both channels and selects their scripts by index. */
void func_80116A8C(s32 unused, ChannelPair *channels, s32 index) {
    channels->first.timer = 0;
    channels->first.step = 0;
    channels->second.timer = 0;
    channels->second.step = 0;
    channels->second.current = -1;
    channels->first.current = -1;
    channels->firstScript = D_801257A4[index];
    channels->secondScript = D_80125810[index];
}

s32 func_8002D404(s32, s32, s32, s32);
void func_8002D320(void *, s32, s32);

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_80116AD4(u8 *actor, WideFaceAnim *face) {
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
        func_8002D320(*(void **)(actor + 0x88), 0x110010,
                      func_8002D404(face->track[0].frame, 0x2A, 0x40, 6));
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
        func_8002D320(*(void **)(actor + 0x88), 0x130012,
                      func_8002D404(face->track[1].frame, 0x2A, 0x40, 6));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80116C20);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80116D28);
RODATA_FILE(07);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80116DD4);
extern s32 (*D_80125884[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8011710C(void *arg0) {
    D_80125884[M2C_FIELD(arg0, u8 *, 8)]();
    M2C_FIELD(arg0, s32 *, 0x458) = 0;
    M2C_FIELD(arg0, s32 *, 0x4A0) = 0;
    M2C_FIELD(arg0, s32 *, 0x4B0) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80117160);
RODATA_FILE(08);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80117290);
M2C_UNK func_8003187C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80117784(void) {
    func_8003187C();
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801177A4(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0xA);
    if (temp_v0 == 0) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (temp_v0 + 1);
        M2C_FIELD(arg0, s8 *, 0xAC) = 0;
        M2C_FIELD(arg0, u16 *, 0x440) = (u16) (M2C_FIELD(arg0, u16 *, 0x440) | 0x20);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801177D0);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80117BF0);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80117DF4);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80117F4C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801180F8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011837C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80118708);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801187D4);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80118884);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801188E4);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801189B4);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80118B2C);

void func_80118CE4(u8 *work) {
    D_801258DC[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80118D20);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80118D9C);
M2C_UNK func_80031A4C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80118E90(void) {
    func_80031A4C();
}

void func_80118EB0(u8 *work) {
    D_801258E8[work[0x8]](work);
}

void RotMatrixY(s32, void *);
s32 *func_8002D22C(s32, s32);
#define PRIM M2C_FIELD(actor, s32 **, 0x44)
/* Allocate the glow sprite and pick its corner colours by variant. */
void func_80118EEC(u8 *actor) {
    s32 *prim;

    M2C_FIELD(actor, u8 *, 0) |= 6;
    func_8002F9C4((s32) actor, (s32) (actor + 3));
    M2C_FIELD(actor, s32 *, 0x18) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x1C) = 0;
    M2C_FIELD(actor, s32 *, 0x20) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x24) = 0;
    M2C_FIELD(actor, s32 *, 0x28) = 0x1000;
    RotMatrixY(M2C_FIELD(actor, s8 *, 0xC) << 0xA, actor + 0x18);
    M2C_FIELD(actor, s32 *, 0x40) = 0x808080;
    M2C_FIELD(actor, u8 *, 8)++;
    prim = func_8002D22C(M2C_FIELD(actor, s32 *, 0x14), 0x10000);
    PRIM = prim;
    switch (M2C_FIELD(actor, u8 *, 3)) {
    case 0:
        *prim = 0xB7D0B7E7;
        PRIM[1] = 0xA0D0A0E7;
        PRIM[3] = 0xA0FFA0E8;
        PRIM[4] = 0xB7FFB7E8;
        PRIM[6] = 0xCFD0CFE7;
        PRIM[7] = 0xB8D0B8E7;
        PRIM[9] = 0xB8FFB8E8;
        PRIM[10] = 0xCFFFCFE8;
        break;
    case 1:
        *prim = 0xE7D0E7E7;
        PRIM[1] = 0xD0D0D0E7;
        PRIM[3] = 0xD0FFD0E8;
        PRIM[4] = 0xE7FFE7E8;
        PRIM[6] = 0xFFD0FFE7;
        PRIM[7] = 0xE8D0E8E7;
        PRIM[9] = 0xE8FFE8E8;
        PRIM[10] = 0xFFFFFFE8;
        break;
    case 2:
        *prim = 0xA7A0A7B7;
        PRIM[1] = 0x90A090B7;
        PRIM[3] = 0x90CF90B8;
        PRIM[4] = 0xA7CFA7B8;
        PRIM[6] = 0xBFA0BFB7;
        PRIM[7] = 0xA8A0A8B7;
        PRIM[9] = 0xA8CFA8B8;
        PRIM[10] = 0xBFCFBFB8;
        break;
    case 3:
        *prim = 0x87D087E7;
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
s32 func_80048C60(M2C_UNK *);
extern M2C_UNK D_800B51C4;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801191A4(void *arg0) {
    s32 temp_s0;

    temp_s0 = func_80048C60(arg0 + 0x38);
    if ((temp_s0 == func_80048C60(&D_800B51C4)) && (Sce_flag_test(0x7B1) != 0)) {
        M2C_FIELD(arg0, s8 *, 0xB) = 0x18;
        M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
    }
}

extern u8 D_80125904[4][4];

/* Shrink the part along its depth and scroll its four texture quads. */
void func_80119210(u8 *work) {
    s32 unused[4];
    s32 i;
    u8 *prim;

    if (work[0xB] != 0) {
        work[0xB]--;
        M2C_FIELD(work, s32 *, 0x18) = 0x1000;
        M2C_FIELD(work, s32 *, 0x1C) = 0;
        M2C_FIELD(work, s32 *, 0x20) = 0x1000;
        M2C_FIELD(work, s32 *, 0x24) = 0;
        M2C_FIELD(work, s32 *, 0x28) = 0x1000;
        M2C_FIELD(work, s16 *, 0x20) = (work[0xB] << 0xC) / 24;
        RotMatrixY(M2C_FIELD(work, s8 *, 0xC) << 0xA, work + 0x18);
        for (i = 0; i < 4; i++) {
            prim = M2C_FIELD(work, u8 **, 0x44) + i * 0xC;
            prim[1] += D_80125904[i][0];
            prim[3] += D_80125904[i][1];
            prim[5] += D_80125904[i][2];
            prim[7] += D_80125904[i][3];
        }
    } else {
        work[8]++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80119338);
#include "stage_sink_effect.h"

extern u8 D_80125904[][4];

/* Grows the height matrix for 24 frames and scrolls the four primitives. */
void func_801193A4(SinkEffect *fx) {
    s32 pad[4];
    s32 i;

    if (fx->count < 0x18) {
        fx->count++;
        fx->matrix[0] = 0x1000;
        fx->matrix[1] = 0;
        fx->matrix[2] = 0x1000;
        fx->matrix[3] = 0;
        fx->matrix[4] = 0x1000;
        *(s16 *)&fx->matrix[2] = (fx->count << 12) / 24;
        RotMatrixY(fx->dir << 10, fx->matrix);
        for (i = 0; i < 4; i++) {
            SinkPrim *p = &fx->prims[i];

            p->u0 -= D_80125904[i][0];
            p->v0 -= D_80125904[i][1];
            p->u1 -= D_80125904[i][2];
            p->v1 -= D_80125904[i][3];
        }
    } else {
        fx->mode = 1;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801194C8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801194D0);

void func_801194D8(u8 *work) {
    D_80125914[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80119514);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801196E8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801197D0);
M2C_UNK Sce_flag_on(M2C_UNK);
M2C_UNK func_8001D854(M2C_UNK);
M2C_UNK func_80031A4C(void *);
extern s16 D_800AD146;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80119AF8(void *arg0) {
    s32 temp_v0;

    if (M2C_FIELD(arg0, u8 *, 9) == 0) {
        D_800AD146 = 0x7F;
        func_8001D854(0x10);
        M2C_FIELD(arg0, s32 *, 0x14) = 0x12C;
        M2C_FIELD(arg0, u8 *, 9) = (u8) (M2C_FIELD(arg0, u8 *, 9) + 1);
        return;
    }
    temp_v0 = M2C_FIELD(arg0, s32 *, 0x14) - 1;
    M2C_FIELD(arg0, s32 *, 0x14) = temp_v0;
    if (temp_v0 == 0) {
        Sce_flag_on(0x628);
        func_80031A4C(arg0);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80119B78);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80119C8C);

void func_80119EC0(u8 *work) {
    D_80125A5C[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80119EFC);
void func_8011A204();
M2C_UNK func_8011A2B4(s32);
void func_8011ABA8(s32 arg0);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8011A114(s32 arg0) {
    func_8011A204();
    func_8011A2B4(arg0);
    func_8011ABA8(arg0);
}

typedef struct { s16 count; s16 pad2[3]; } Group80129D1C;
extern Group80129D1C groups80129D1C[] asm("D_80125A04");
extern void *D_8012BAC8[];

/* Releases every object of the actor's group, then the actor. */
void func_8011A14C(u8 *actor) {
    s16 i;

    for (i = 0; i < groups80129D1C[actor[3]].count; i++) {
        func_800318D8(D_8012BAC8[i]);
    }
    func_80031A4C(actor);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011A1FC);
extern u8 D_8012BB08[];
typedef struct { s16 count; s16 pad[3]; } Count80129DD4;
extern Count80129DD4 counts80129DD4[] asm("D_80125A04");

// Unpack the packed state words of the actor's group into D_8012BB08.
void func_8011A204(u8 *actor)
{
    s16 i;
    u32 word = 0;

    for (i = 0; i < counts80129DD4[actor[3]].count; i++) {
        if (!(i & 3)) {
            word = *(u32 *)(actor + 0x14 + (i >> 2) * 4);
            D_8012BB08[i] = word;
        } else {
            D_8012BB08[i] = word >> ((i & 3) << 3);
        }
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011A2B4);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011A59C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011A7D8);
/* Returns 0 when the point on the box's far corner lies on the given side within tolerance. */
s32 func_8011AA10(s16 *box, s16 side, s16 gap, s16 slack) {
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
extern GroupInfo D_80125A04[];
extern GroupMember D_8009CF88[];
void func_8011AC6C(GroupMember *member);

/* Runs the update for every member of this object's group. */
void func_8011ABA8(s32 arg0) {
    s16 i;

    for (i = 0; i < D_80125A04[((u8 *)arg0)[3]].count; i++) {
        func_8011AC6C(&D_8009CF88[D_8012BB08[i]]);
    }
}

#define W4BASE ((u8 *)member)
/* Updates a group member's wait timer and speed from its record flags. */
void func_8011AC6C(GroupMember *member) {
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

void func_8011AD50(u8 *work) {
    D_80125A6C[work[0x8]](work);
}

s32 func_8003AC24(M2C_UNK);
extern s32 D_8012BB18;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8011AD8C(void *arg0) {
    s32 temp_v0;

    temp_v0 = func_8003AC24(0x200000);
    D_8012BB18 = 0;
    M2C_FIELD(arg0, s32 *, 0x1C) = temp_v0;
    M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011ADD0);

void func_8011AFD0(u8 *work) {
    D_80125A74[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011B00C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011B164);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011B3E0);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011B444);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011B4E0);

void func_8011B5B4(u8 *work) {
    D_8012B22C[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011B5F0);
void func_8011BF08(u8 *actor);
void func_8011C0CC(u8 *work);
void VectorNormalS(void *, void *);
void func_80033F04(void *, void *, void *, s32, s32);
s32 func_80037694(void *, s32);
void func_8011BFB0(void *);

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
extern void (*D_8012B214[])(void *);
extern void (*D_8012B21C[])(void *);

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
   If it has hit something it bursts; a hit of the kind 0x7FFF bursts it only
   when one of the kind's bits is set. (That burst has no return in the
   original, so the frame goes on.) Otherwise, until its time runs out, it
   turns its aim a step towards the target, takes its speed along the aim,
   speeds up to the kind's top speed and moves; its last four positions are
   kept for the trail. Then the routine of its kind runs.
   The speed is read into a local once for the three products: the compiler
   forgets what it loaded through a pointer at every store through a pointer,
   so reading the field in each product gives three loads where the original
   has one. For the same reason the field is read again for the sum.
   The burst is written out at each of its three places, as the original has
   it; the compiler folds the two that end in return into one. */
void func_8011B998(Shot_8011B998 *shot) {
    Vec16_8011B998 dir;
    Vec16_8011B998 unit;
    Vec32_8011B998 diff;
    s32 hit;
    s32 speed;

    hit = func_80037694(shot, KIND_8011B998.hitKind);
    if (hit != 0) {
        if (hit == 0x7FFF) {
            if (shot->hitBits & KIND_8011B998.hitMask) {
                D_8012B21C[KIND_8011B998.handler](shot);
                func_800318D8((s32)shot);
            }
        } else {
            D_8012B21C[KIND_8011B998.handler](shot);
            func_800318D8((s32)shot);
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
        func_80033F04(&dir, &unit, &shot->aim, KIND_8011B998.turn, KIND_8011B998.turnStep);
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
        func_8011BFB0(shot);
        shot->fixed.x += shot->speedX << 8;
        shot->fixed.y += shot->speedY << 8;
        shot->fixed.z += shot->speedZ << 8;
        shot->drawX = shot->pos.x = ((Halves_8011B998 *)&shot->fixed.x)->hi;
        shot->drawY = shot->pos.y = ((Halves_8011B998 *)&shot->fixed.y)->hi;
        shot->drawZ = shot->pos.z = ((Halves_8011B998 *)&shot->fixed.z)->hi;
    } else {
        D_8012B21C[KIND_8011B998.handler](shot);
        func_800318D8((s32)shot);
        return;
    }
    func_8011BF08((u8 *)shot);
    func_8011C0CC((u8 *)shot);
    D_8012B214[KIND_8011B998.handler](shot);
}
#undef KIND_8011B998
#undef TOO_FAR_8011B998

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011BE10);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8011BE18(s32 arg0) {
    Sound_call2(0x144, arg0 + 0x14);
}

M2C_UNK Sound_call2(M2C_UNK, void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8011BE3C(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xC) = 0xA;
    Sound_call2(0x141, arg0 + 0x14);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011BE6C);
M2C_UNK Sound_call2(M2C_UNK, void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8011BE74(void *arg0) {
    s8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s8 *, 0xC);
    if (temp_v1 != 0) {
        if (temp_v1 == 1) {
            Sound_call2(0x142, arg0 + 0x14);
        }
        M2C_FIELD(arg0, s8 *, 0xC) = (s8) ((u8) M2C_FIELD(arg0, s8 *, 0xC) - 1);
    }
}

M2C_UNK func_8011C060();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8011BEC8(void) {
    func_8011C060();
}

M2C_UNK func_8011C060();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8011BEE8(void) {
    func_8011C060();
}

extern u8 D_8012B0F7[];
extern u8 D_8012B0F9[];
/* Test this part's hit box using its table entry. */
void func_8011BF08(u8 *actor) {
    ((void (*)(void *, s32, s32, s32, s32, void *, s32, s32, s32)) func_800341BC)(
        actor + 0x14, D_8012B0F7[actor[3] * 0x2C], 0, 0x8000, actor[1], actor + 0xC4,
        D_8012B0F9[actor[3] * 0x2C] | 0x040A0000, 0, 0x80);
    *(s32 *) (actor + 0xC4) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011BFB0);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011C060);
extern u8 D_8012B224[][2];
s32 *func_8002D464();

/* Draw four 32-pixel textured squares at the actor's stored positions. */
void func_8011C0CC(u8 *work) {
    s32 i;
    s32 u, v, row, uv0, uv1;
    s32 *prim;

    for (i = 0; i < 4; i++) {
        u = D_8012B224[i][0];
        v = D_8012B224[i][1];
        prim = func_8002D464();
        prim[1] = 0x2E808080;
        prim[2] = M2C_FIELD(work + i * 8, s32 *, 0xD4);
        prim[4] = M2C_FIELD(work + i * 8, s32 *, 0xD8);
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

void func_8011C1AC(u8 *work) {
    D_8012B674[work[0x8]](work);
}

#include "stage_w4_hover_actor.h"
M2C_UNK RotMatrix(void *, void *);
M2C_UNK func_8011CEB4(void *, s32);
extern s32 D_8012B5F0[];
extern HoverSpawn *D_8012B61C[];
extern s32 D_8012B648[];

/* Sets up an actor from its spawn record and places it on the ground. */
void func_8011C1E8(HoverActor *work) {
    s32 scale[4];

    work->unkCC = D_8012B5F0[work->type];
    work->spawns = D_8012B61C[work->type];
    work->unkD4 = D_8012B648[work->type];
    work->flags |= 2;
    work->pos.x = (work->spawns[work->index].x - 0x40) << 9;
    work->pos.y = 0;
    work->pos.z = (work->spawns[work->index].z - 0x40) << 9;
    work->fpos.x = work->pos.x << 16;
    work->fpos.y = work->pos.y << 16;
    work->fpos.z = work->pos.z << 16;
    work->rot.x = 0;
    work->rot.y = (work->spawns[work->index].flags & 0x30) << 6;
    work->rot.z = 0;
    work->unkD8 = work->unkD9 = (work->spawns[work->index].flags & 0x30) >> 4;
    work->prevFpos = work->fpos;
    work->prevPos = work->pos;
    work->prevRot = work->rot;
    work->vel.x = 0;
    work->vel.y = 0;
    work->vel.z = 0;
    work->vel.pad = 0;
    work->range = work->spawns[work->index].range << 4;
    work->unkDB = 0;
    work->unk78 = 0;
    work->pos.y = func_8004920C(&work->pos);
    func_8011CEB4(work, 0x100);
    work->fpos.y = work->pos.y << 16;
    work->home = work->pos;
    RotMatrix(&work->rot, work->matrix);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(work->matrix, scale);
    work->kind = work->spawns[work->index].kind;
    work->colour = 0x808080;
    func_8002F9C4((s32)work, (s32)work + 3);
    work->unkE8 = 0;
    work->unkE6 = 0;
    work->sub = 0;
    work->state++;
}

#include "stage_w5_vec.h"

extern void (*D_8012B684[])(u8 *);
s32 func_8004920C();
M2C_UNK func_8011CEB4();

/* Runs the actor's step, snaps it to the ground and draws it. */
void func_8011C478(u8 *actor) {
    s32 scale[3];

    *(W5Vec16 *)(actor + 0x2C) = *(W5Vec16 *)(actor + 0x14);
    *(W5Vec32 *)(actor + 0x34) = *(W5Vec32 *)(actor + 0x1C);
    *(W5Vec16 *)(actor + 0x5C) = *(W5Vec16 *)(actor + 0x54);
    *(s16 *)(actor + 0x58) = 0;
    *(s16 *)(actor + 0x54) = 0;
    D_8012B684[actor[9]](actor);
    *(s16 *)(actor + 0x16) = func_8004920C(actor + 0x14);
    func_8011CEB4(actor, 0x100);
    *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
    *(W5Vec16 *)(actor + 0xAC) = *(W5Vec16 *)(actor + 0x14);
    RotMatrixYXZ(actor + 0x54, actor + 0x8C);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(actor + 0x8C, scale);
    func_80051B68((UpdateActor *)actor, 1, -1, 0x01000008);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011C5B8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011C5D8);
M2C_UNK func_8011CFE8();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8011C5E0(void *arg0) {
    func_8011CFE8();
    M2C_FIELD(arg0, u8 *, 9) = (u8) (M2C_FIELD(arg0, u8 *, 9) + 1);
}

s32 func_8011C890(void *);
M2C_UNK func_8011CA58(void *);
M2C_UNK func_8011CBE4();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8011C618(void *arg0) {
    func_8011CBE4();
    if ((func_8011C890(arg0) << 0x10) == 0) {
        func_8002FEA4(arg0, (s32) M2C_FIELD(arg0, s16 *, 0x44), 0, 0);
        return;
    }
    M2C_FIELD(arg0, s8 *, 9) = 2;
    M2C_FIELD(arg0, u16 *, 0xDE) = (u16) (M2C_FIELD(arg0, u16 *, 0xDE) + ((s32) (M2C_FIELD(arg0, s16 *, 0x44) * 3) >> 5));
    func_8011CA58(arg0);
}

#include "stage_grid_step.h"

/* Advances the actor along its grid path, snapping to the next cell past 0x400. */
void func_8011C694(u8 *actor) {
    GridStep *step = (GridStep *)(actor + 0xCC);
    s32 angle;
    s8 dir;

    func_8011CBE4(actor);
    step->limit = 0x7FFF;
    step->distance += (*(s16 *)(actor + 0x44) * 3) >> 5;
    if ((s16)step->distance > 0x400) {
        step->distance -= 0x400;
        if (step->data[step->index * 8 + 2] & 0x10) {
            dir = -1;
            angle = (step->heading << 10) + 0xC00;
        } else {
            dir = 1;
            angle = (step->heading << 10) + 0x400;
        }
        *(s16 *)(actor + 0x56) = angle & 0xFFF;
        *(s16 *)(actor + 0x14) = step->x;
        *(s16 *)(actor + 0x18) = step->z;
        if (step->heading == 0) {
            *(s16 *)(actor + 0x14) -= dir * step->distance;
            *(s16 *)(actor + 0x18) -= 0x200;
        } else if (step->heading == 1) {
            *(s16 *)(actor + 0x14) -= 0x200;
            *(s16 *)(actor + 0x18) += dir * step->distance;
        } else if (step->heading == 2) {
            *(s16 *)(actor + 0x14) += dir * step->distance;
            *(s16 *)(actor + 0x18) += 0x200;
        } else {
            *(s16 *)(actor + 0x14) += 0x200;
            *(s16 *)(actor + 0x18) -= dir * step->distance;
        }
        *(s32 *)(actor + 0x1C) = *(s16 *)(actor + 0x14) << 16;
        *(s32 *)(actor + 0x24) = *(s16 *)(actor + 0x18) << 16;
        func_8011CFE8(actor);
        step->distance = 0;
        step->flags &= 0xFE;
        actor[9] = 1;
    } else {
        func_8011CA58(actor);
    }
}

#include "stage_tile_step.h"

/* Checks the actor's tile against the next path step and sets up the turn. */
s32 func_8011C890(void *arg0) {
    u8 *work = arg0;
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
        func_8011CFE8(work);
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

/* Moves the actor along its heading, mirrored by an animation flag, then sets its facing. */
M2C_UNK func_8011CA58(void *arg)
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
    func_80030150(actor + 0x1C, actor + 0x14);
    *(s16 *)(actor + 0x56) = (part[0xC] << 10) + dir * *(u16 *)(part + 0x12);
#undef actor
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011CBE4);
/* Turns an actor by the height difference of the ground at two points around it. */
M2C_UNK func_8011CEB4(void *arg0, s32 reach) {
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
            front = func_8004920C(pos);
            pos[0] += reach;
            back = func_8004920C(pos);
        } else {
            pos[2] -= (s16)reach >> 1;
            front = func_8004920C(pos);
            pos[2] += reach;
            back = func_8004920C(pos);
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
extern Len1218A4 D_8012B23C[];

/* Advances the current move of the actor, or picks the next one at random. */
M2C_UNK func_8011CFE8(u8 *actor) {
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
        *(s16 *)(actor + 0xE6) = (*(s16 *)(actor + 0xE6) + 1) % D_8012B23C[*(s8 *)(actor + 0xC)].count;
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

extern void (*D_8012B6C0[])(UpdateActor *);
/* Run the current routine, animate, and test the hit box at the old position. */
void func_8011D18C(UpdateActor *actor) {
    u16 pos[4];

    D_8012B6C0[actor->routine](actor);
    if (!(actor->pad3[0] & 1)) {
        actor->padE[1]++;
    }
    if ((s8) actor->padE[1] == 6) {
        actor->padE[1] = 0;
    }
    pos[0] = M2C_FIELD(actor, u16 *, 0x90);
    pos[1] = M2C_FIELD(actor, u16 *, 0x92);
    pos[2] = M2C_FIELD(actor, u16 *, 0x94);
    if (!(actor->pad3[0] & 1)) {
        if (actor->padA[0] != 0) {
            func_800341BC(pos, 0x20, 0, 0x4000, actor->x1, (s32 *) ((u8 *) actor + 0x9C), 0x08000000, 0, 0x80);
        } else {
            func_800341BC(pos, 0x20, 0, 0x8000, actor->x1, (s32 *) ((u8 *) actor + 0x9C), 0x08000000, 0, 0x80);
        }
        func_80051BAC(actor);
    }
    func_8002C8CC(actor, 0x3C, 0x200, 0);
}

extern TextureOffset D_8012B690[], D_8012B6A8[];
s32 rsin(s32);
s32 rcos(s32);
void func_80030150(void *, void *);
s16 func_8011DC0C(ThrownObject *);

/* Launch an object: set its speed from the facing angle and prepare its sprite. */
void func_8011D2B4(ThrownObject *object) {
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
    func_80030150(&object->fixed, &object->pos);
    object->prevFixed.x = object->fixed.x - (object->speedX << 10);
    object->prevFixed.y = object->fixed.y;
    object->prevFixed.z = object->fixed.z - (object->speedZ << 10);
    func_80030150(&object->prevFixed, &object->prevPos);
    object->x78 = 0;
    if (object->kind & 0x80) {
        object->u = D_8012B6A8[object->frame].u;
        object->v = D_8012B6A8[object->frame].v;
    } else {
        object->u = D_8012B690[object->frame].u;
        object->v = D_8012B690[object->frame].v;
    }
    object->radius = 0x20;
    object->x74 = 1;
    object->flags |= 2;
    if (func_8011DC0C(object)) {
        object->routine = 3;
        object->xD = 0;
    }
    object->drawX = object->pos.x;
    object->drawY = object->pos.y - 0x10;
    object->drawZ = object->pos.z;
    object->xE &= ~4;
    object->routine++;
}

extern s16 D_800B5206;
s32 func_8011DEA8(ThrownObject *);
void func_8011DF9C(ThrownObject *object, void *request);

/* Fly a thrown object: bounce it back when hit, burst it when destroyed. */
void func_8011D4AC(ThrownObject *obj) {
    s32 unused[6];
    s16 *facing;
    void *effect;

    if (obj->launchSpeed & 0x20000000) {
        facing = &D_800B5206;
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
        effect = func_80031618();
        if (effect != NULL) {
            func_8011DF9C(obj, effect);
        }
        obj->flags = 0;
        func_800318D8((s32)obj);
        return;
    }
    obj->x7C = 0;
move:
    obj->prevFixed = obj->fixed;
    obj->prevPos = obj->pos;
    obj->color = 0x2C808080;
    if (obj->kind & 0x80) {
        obj->u = D_8012B6A8[obj->frame].u;
        obj->v = D_8012B6A8[obj->frame].v;
    } else {
        obj->u = D_8012B690[obj->frame].u;
        obj->v = D_8012B690[obj->frame].v;
    }
    func_8011DEA8(obj);
    func_80030150(&obj->prevFixed, &obj->prevPos);
    func_80030150(&obj->fixed, &obj->pos);
    if (func_8011DC0C(obj)) {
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

/* Turns the object into a sprite at its position, spawns the follow-up and removes it. */
void func_8011D720(ThrownObject *obj) {
    s32 pad[4];
    void *work;

    obj->texture = 0x3D48000E;
    obj->color = 0x2C808080;
    obj->drawX = obj->pos.x = obj->fixed.x >> 16;
    obj->drawY = obj->pos.y = obj->fixed.y >> 16;
    obj->drawZ = obj->pos.z = obj->fixed.z >> 16;
    if (obj->kind & 0x80) {
        obj->u = D_8012B6A8[obj->frame].u;
        obj->v = D_8012B6A8[obj->frame].v;
    } else {
        obj->u = D_8012B690[obj->frame].u;
        obj->v = D_8012B690[obj->frame].v;
    }
    obj->radius = 0x20;
    work = func_80031618();
    if (work != NULL) {
        func_8011DF9C(obj, work);
    }
    obj->flags = 0;
    func_800318D8((s32)obj);
}

/* Bursts a thrown object: hands its sprite to a free effect and removes it.
   Written out at each place it happens, as the original was: the compiler
   merges the copies, and the way it merges them is what gives the original
   layout. One shared `goto` target merges the other way round and does not match. */
#define BURST_THROWN_OBJECT(obj, effect) \
    effect = func_80031618(); \
    if (effect != NULL) { \
        func_8011DF9C(obj, effect); \
    } \
    obj->flags = 0; \
    func_800318D8((s32)obj)

/* A thrown object lying on the ground. A hit sends it flying away from the
   player again; a destroying hit, or the end of its time, bursts it. Near the
   end of its time it flashes, faster in the last half. */
void func_8011D82C(ThrownObject *obj) {
    s32 unused[4]; /* Never used, but the original stack frame has room for it. */
    s16 *facing;
    void *effect;
    s8 timer;
    s16 every;

    if (obj->launchSpeed & 0x20000000) {
        facing = &D_800B5206;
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
            obj->u = D_8012B6A8[obj->frame].u;
            obj->v = D_8012B6A8[obj->frame].v;
        } else {
            obj->u = D_8012B690[obj->frame].u;
            obj->v = D_8012B690[obj->frame].v;
        }
    }
    obj->prevFixed = obj->fixed;
    obj->prevPos = obj->pos;
    func_8011DEA8(obj);
    func_80030150(&obj->prevFixed, &obj->prevPos);
    func_80030150(&obj->fixed, &obj->pos);
    func_8011DC0C(obj);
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
/* Start the effect sprite: colour, position history and texture frame. */
void func_8011DAC0(u8 *actor) {
    EffectVecL unused;
    EffectVecS *pos;
    EffectVecS *old;

    M2C_FIELD(actor, s32 *, 0x88) = 0x3D48000E;
    M2C_FIELD(actor, s32 *, 0x8C) = 0x2C808080;
    M2C_FIELD(actor, s16 *, 0x7C) = 0;
    M2C_FIELD(actor, s8 *, 0x76) = 0;
    func_80030150(actor + 0x1C, actor + 0x14);
    pos = (EffectVecS *) (actor + 0x14);
    old = (EffectVecS *) (actor + 0x90);
    old->x = pos->x;
    old->y = pos->y - 0x10;
    old->z = pos->z;
    *(EffectVecL *) (actor + 0x34) = *(EffectVecL *) (actor + 0x1C);
    *(EffectVecS *) (actor + 0x2C) = *(EffectVecS *) (actor + 0x14);
    if (M2C_FIELD(actor, u8 *, 3) & 0x80) {
        M2C_FIELD(actor, u8 *, 0x96) = D_8012B6A8[M2C_FIELD(actor, s8 *, 0xF)].u;
        M2C_FIELD(actor, u8 *, 0x97) = D_8012B6A8[M2C_FIELD(actor, s8 *, 0xF)].v;
    } else {
        M2C_FIELD(actor, u8 *, 0x96) = D_8012B690[M2C_FIELD(actor, s8 *, 0xF)].u;
        M2C_FIELD(actor, u8 *, 0x97) = D_8012B690[M2C_FIELD(actor, s8 *, 0xF)].v;
    }
    M2C_FIELD(actor, s16 *, 0x98) = 0x20;
    M2C_FIELD(actor, u8 *, 0) |= 2;
}

#include "stage_landing_effect.h"

void func_80031930(void *);
void func_8004AC8C(void *, s32);
void func_8011DFF4(ThrownObject *, void *);

/* Handles what a thrown object touched this frame. On the floor it bounces at
   five eighths of its speed, or stops when it is slow. It makes its sound and
   a puff of dust with its own sprite. Returns 1 once it has come to rest. */
s16 func_8011DC0C(ThrownObject *object) {
    extern s8 D_800C1B60;
    s16 landed = 0;
    s32 touched = func_8004B414(object);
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
            if (D_800C1B60 == 0xB && object->pos.y == -1) {
                func_80031930(object);
                Sound_call2(0x102, &object->pos);
                effect = func_80031618();
                if (effect != 0) {
                    effect->sprite = *(SpriteWords *)&object->texture;
                }
                func_8011DFF4(object, effect);
            } else {
                Sound_call2(0xB3, &object->pos);
                effect = func_80031618();
                if (effect != 0) {
                    effect->active = 1;
                    effect->kind = 0x83;
                    effect->x3 = 0;
                    effect->sprite = *(SpriteWords *)&object->texture;
                }
            }
        } else {
            if (D_800C1B60 != 0xB || object->pos.y != -1) {
                Sound_call2(0xB3, &object->pos);
            }
            effect = func_80031618();
            if (effect != 0) {
                effect->active = 1;
                effect->kind = 0x83;
                effect->x3 = 0;
                effect->sprite = *(SpriteWords *)&object->texture;
            }
        }
        func_8004AC8C(&object->speedX, touched);
    }
    return landed;
}

#define W4A(n) (*(u16 *)((u8 *)object + (n)))
#define W4S(n) (*(s16 *)((u8 *)object + (n)))
#define W4L(n) (*(s32 *)((u8 *)object + (n)))
/* Accelerates, clamps the speed and moves the object. */
s32 func_8011DEA8(ThrownObject *object) {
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

/* Fills an effect request at the object's position. */
void func_8011DF9C(ThrownObject *object, void *request) {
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

/* Fills an effect request at the object's position. */
void func_8011DFF4(ThrownObject *object, void *request) {
    u8 *req = (u8 *)request;

    req[0] = 1;
    req[2] = 0x19;
    req[3] = 0;
    *(DropPos *)(req + 0x38) = *(DropPos *)((u8 *)object + 0x14);
}

#include "stage_st03_pose.h"
extern void (*D_8012B6D4[])(u8 *);
void RotMatrixYXZ(void *, void *);
void ScaleMatrix(void *, s32 *);

/* Saves the pose, runs the current routine and rebuilds the scaled matrix. */
void func_8011E030(u8 *actor) {
    s32 scale[4];

    *(St03Vec *)(actor + 0x2C) = *(St03Vec *)(actor + 0x14);
    *(St03Fix *)(actor + 0x34) = *(St03Fix *)(actor + 0x1C);
    *(St03Vec *)(actor + 0x5C) = *(St03Vec *)(actor + 0x54);
    *(s16 *)(actor + 0xBE) = rand();
    D_8012B6D4[actor[8]](actor);
    RotMatrixYXZ(actor + 0x54, actor + 0x8C);
    scale[2] = scale[1] = scale[0] = 0x200;
    ScaleMatrix(actor + 0x8C, scale);
    func_80051B68(actor, 1, -1, 0x1000008);
}

extern u8 D_8012B6E8[];

/* Initialises the small hazard object. */
void func_8011E128(u8 *actor) {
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
    func_8002F9C4((s32)actor, 0);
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
extern void (*D_8012B6E0[])(u8 *);

/* Runs the current step and records the position, restarting when flagged. */
void func_8011E228(u8 *actor) {
    if (Sce_flag_test(4)) {
        actor[0] |= 2;
    }
    D_8012B6E0[actor[9]](actor);
    *(St03Vec *)(actor + 0xAC) = *(St03Vec *)(actor + 0x14);
    if (*(u16 *)(actor + 0xBC) & 1) {
        actor[9] = 0;
        *(u16 *)(actor + 0xA) = 0;
        *(u16 *)(actor + 0xBC) &= 0xFFFE;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011E2D8);
/* Holds still for thirty frames, then raises the done flag. */
void func_8011E2F8(u8 *actor) {
    u16 *state = (u16 *)(actor + 0xBC);

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        *(s16 *)(actor + 0xC0) = 0x1E;
        *(s16 *)(actor + 0x44) = 0;
        *(s16 *)(actor + 0x46) = 0;
        *(s16 *)(actor + 0x48) = 0;
    case 1:
        if (--*(s16 *)&state[2] < 0) {
            state[0] |= 1;
        }
        break;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011E36C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011E75C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011E7E8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011EA08);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011ED24);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011EEBC);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011F1B4);

void func_8011F2B0(u8 *work) {
    D_8012B82C[work[0x8]](work);
}

extern u8 *D_800C4C6C;
extern s32 D_8012B838[];

// Take over the owner's place, set up the matrix and scale it.
void func_8011F2EC(u8 *actor) {
    u8 *owner = D_800C4C6C;

    *(EffectVecS *) (actor + 0x14) = *(EffectVecS *) (owner + 0x14);
    *(EffectVecL *) (actor + 0x1C) = *(EffectVecL *) (owner + 0x1C);
    actor[0] |= 6;
    func_8002F9C4((s32) actor, 0);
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

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011F3DC);
#include "stage_home_vec.h"

/* Snaps to the owner's position and jitters the drawn copy sideways. */
void func_8011F454(u8 *work) {
    extern u8 *D_800C4C6C;
    u8 *owner = D_800C4C6C;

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

void func_8011F504(u8 *work) {
    D_8012B848[work[0x3]](work);
}

#ifndef STAGE_VEC_PAIR_H
#define STAGE_VEC_PAIR_H
#include "types.h"
typedef struct { s16 x, y, z, pad; } StepVec16;
typedef struct { s32 x, y, z, pad; } StepVec32;
#endif

extern void (*D_8012B850[])(u8 *);

/* Saves the previous transform, runs the current routine and rebuilds the matrix. */
void func_8011F540(u8 *actor) {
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
        func_80051B68((UpdateActor *)actor, 1, -1, 0x01000008);
    }
    if (actor[0] & 2) {
        func_8002C8CC((UpdateActor *)actor, 0x104, 0x200, 1);
    }
}

extern u8 D_8012B8F8[];
extern u8 D_8012B904[];
void func_8011F7A0(void *);

typedef struct { u8 b[8]; } Bytes8_80110D70;

static inline void StartFade_80110D70(u8 *p) {
    *(s16 *)(p + 0x6E) = 0x400;
    *(void **)(p + 0x78) = D_8012B8F8;
    *(void **)(p + 0x10) = D_8012B904;
    p[8] = 1;
    p[9] = 0;
    *(s32 *)(p + 0xB4) = 0x808080;
    p[0xEE] = 0xF;
    p[0xEF] = 0;
    p[0xF0] = 0;
    p[0xF1] = 0;
    p[0xF2] = 0;
    func_8011F7A0(p);
}

/* Resets the actor's motion, builds its scaled matrix and starts the fade. */
void func_8011F688(u8 *actor) {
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
    func_8002F9C4((s32)actor, 0);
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
extern void (*D_8012B860[])();
extern u8 D_8012B8F4[];

/* Runs the current routine of the actor, then its messages: a warning when the
   player's life is under half, a hint each time the player's flag byte goes
   negative, and the parting message when the player lets go of the actor. */
void func_8011F7A0(void *arg) {
    u8 *actor = arg;
    u8 *work = actor + 0xCC;
    PlayerHold *player = (PlayerHold *)&Player_work;
    u8 hint;

    if (*(s8 *)(actor + 0xC) != 0) {
        return;
    }
    func_801203D4(actor);
    D_8012B860[actor[9]](actor);
    if (actor[0xF0] == 0 && D_800B521E < (s16)D_800B5260 / 2 && !(*(s32 *)&Moji_flag & 0x08000000)) {
        MojiTaskExec2(0, 0x15);
        actor[0xF0] = 1;
    }
    if (work[0x25] != 0 && player->flags71 >= 0) {
        work[0x25] = 0;
    }
    if (player->flags71 < 0 && work[0x25] == 0 && !(*(s32 *)&Moji_flag & 0x08000000)) {
        MojiTaskExec2(0, D_8012B8F4[work[0x26]]);
        hint = work[0x26];
        work[0x25] = 1;
        if (hint != 2) {
            work[0x26] = hint + 1;
        }
    }
    if (player->held == actor) {
        player->held = 0;
        if (!(*(s32 *)&Moji_flag & 0x08000000)) {
            player->flagsBD |= 0x40;
            func_80042238(player);
            MojiTaskExec2(0, 0x13);
            actor[8] = 3;
            actor[9] = 0;
        }
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011F968);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011F988);

extern PathPoint D_8012B884[];

s32 func_800302E4(PathPoint *from, PathPoint *to);

/* Faces the next path point and stores the length of the segment to it. */
void func_8011FABC(PathActor *actor) {
    actor->angle = func_80031198(&actor->pos, &D_8012B884[actor->pathIndex]) & 0xFFF;
    actor->step = 1;
    actor->remaining = actor->distance =
        func_800302E4(&D_8012B884[actor->pathIndex - 1], &D_8012B884[actor->pathIndex]);
}

void func_80120368(void *);
/* Fly along the path; at each point choose the next heading. */
void func_8011FB34(u8 *actor) {
    s16 speed;
    s32 dist;
    s32 angle;
    s32 diff;

    speed = M2C_FIELD(actor, s16 *, 0x44);
    if (speed != M2C_FIELD(actor, s16 *, 0xEA)) {
        M2C_FIELD(actor, s16 *, 0x44) = speed + M2C_FIELD(actor, u16 *, 0x4C);
    }
    ((void (*)(void *, s32, s32, s32)) func_8002FEA4)(actor, M2C_FIELD(actor, s16 *, 0x44), 0, 0);
    ((void (*)(void *)) func_80120368)(actor);
    M2C_FIELD(actor, s32 *, 0xE0) = M2C_FIELD(actor, s32 *, 0xDC);
    dist = ((s32 (*)(void *, void *)) func_800302E4)((void *) (actor + 0x14), ((u8 *) D_8012B884 + M2C_FIELD(actor, u8 *, 0xEC) * 8));
    M2C_FIELD(actor, s32 *, 0xDC) = dist;
    if (M2C_FIELD(actor, s32 *, 0xE0) < dist) {
        if (++M2C_FIELD(actor, u8 *, 0xEC) == 0xD) {
            M2C_FIELD(actor, u8 *, 9) = 3;
            M2C_FIELD(actor, u16 *, 0x4C) = 0x200;
            ((void (*)(s32, void *)) Sound_call2)(0x180, (s16 *) (actor + 0x14));
        } else {
            M2C_FIELD(actor, u8 *, 9) = 2;
            angle = ((s32 (*)(void *, void *)) func_80031198)((s16 *) (actor + 0x14), ((u8 *) D_8012B884 + M2C_FIELD(actor, u8 *, 0xEC) * 8)) & 0xFFF;
            M2C_FIELD(actor, s16 *, 0xE4) = angle;
            diff = __builtin_abs(M2C_FIELD(actor, s16 *, 0x56) - angle) & 0xFFF;
            M2C_FIELD(actor, s16 *, 0xE6) = diff;
            if (diff >= 0x800) {
                M2C_FIELD(actor, s16 *, 0xE6) = 0x1000 - diff;
            }
            M2C_FIELD(actor, s16 *, 0xE8) = M2C_FIELD(actor, s16 *, 0xE6) / 2;
        }
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011FC94);
RODATA_FILE(09);
RODATA_WORDS(D_80100474, "0x00000200, 0x00000200, 0x00000200, 0x00000000");
extern u8 D_800C1B89, D_800C1B8A;
void func_8001D648(s32);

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
        func_8011FABC((void *)actor); \
        actor->stage = 0

/* Drives an actor along its scripted path: `pathIndex` is the point it is
   heading for and `stage` counts the steps taken at that point. At some points
   it talks first, at some it waits while the way is blocked, and at the last
   one it slows to a stop and hands over to the next routine.
   The three waits are the same statements written out three times, as the
   original has them: the compiler folds the first two together by itself, and
   it can not fold the third, which has one more call at the end. */
void func_8011FE3C(ScriptedActor_80123A20 *actor) {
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
                func_8001D648(0x140006);
            }
        } else if (actor->stage == 2) {
            MojiTaskExec2(0, 0x16);
            actor->stage++;
        } else if (actor->stage == 3) {
            if (!TALKING_80123A20) {
                actor->step = 0;
                Sound_call2(0x17C, (void *)&actor->pos);
                actor->speed = 0;
                func_8011FABC((void *)actor);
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
            func_8001D648(0x140009);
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
                    func_800302E4((void *)&D_8012B87C[script->pathIndex], (void *)&D_8012B87C[script->pathIndex + 2]);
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
            func_8002FEA4((void *)actor, actor->speed, 0, 0);
            actor->speed -= actor->slowdown;
        } else {
            actor->x3 = 1;
            actor->speed = 0;
            actor->routine = 0;
            actor->step = 0;
            actor->stage = 0;
            D_800C1B89 = 0xC;
            D_800C1B8A = 0;
        }
        break;
    default:
        actor->step = 0;
        func_8011FABC((void *)actor);
        break;
    }
}

s32 func_8002FFC4(void *, void *, s32, s16, s32, s32);
extern u8 D_8012B88C[][8];

/* Speed up along the path and move on when the next point is close. */
void func_80120248(u8 *work) {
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
    func_8002FFC4(pos, work + 0x1C, M2C_FIELD(work, s16 *, 0x56) + 0x800, M2C_FIELD(work, s16 *, 0x44), 0, 0);
    func_80120368((void *)work);
    M2C_FIELD(st, s32 *, 0x10) = func_800302E4((void *)pos, (void *)D_8012B88C[st[0x20]]);
    if (M2C_FIELD(st, s32 *, 0x10) < 0x25D) {
        M2C_FIELD(st, s32 *, 0x14) = M2C_FIELD(st, s32 *, 0x10) = func_800302E4((void *)pos, (void *)D_8012B88C[st[0x20] - 1]);
        work[9] = 3;
        st[0x21] = 0x3C;
        M2C_FIELD(st, s16 *, 0x1E) = 0x400;
        M2C_FIELD(work, s16 *, 0x44) = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80120368);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801203D4(void *arg0) {
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0xCC), u8 *, 2) != 0x33) {
        M2C_FIELD(arg0, u8 *, 0xEE) = (u8) (M2C_FIELD(arg0, u8 *, 0xEE) & 0xFE);
    }
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0xD0), u8 *, 2) != 0x33) {
        M2C_FIELD(arg0, u8 *, 0xEE) = (u8) (M2C_FIELD(arg0, u8 *, 0xEE) & 0xFD);
    }
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0xD4), u8 *, 2) != 0x33) {
        M2C_FIELD(arg0, u8 *, 0xEE) = (u8) (M2C_FIELD(arg0, u8 *, 0xEE) & 0xFB);
    }
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0xD8), u8 *, 2) != 0x33) {
        M2C_FIELD(arg0, u8 *, 0xEE) = (u8) (M2C_FIELD(arg0, u8 *, 0xEE) & 0xF7);
    }
}

#ifndef STAGE_VEC_PAIR_H
#define STAGE_VEC_PAIR_H
typedef struct { s16 x, y, z, pad; } StepVec16;
typedef struct { s32 x, y, z, pad; } StepVec32;
#endif

extern void (*D_8012B874[])(u8 *);

/* Saves the previous transform, runs the current routine and rebuilds the matrix. */
void func_8012047C(u8 *actor) {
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
        func_80051B68((UpdateActor *)actor, 1, -1, 0x20000008);
    }
    if (actor[0] & 2) {
        func_8002C8CC((UpdateActor *)actor, 0x104, 0x200, 1);
    }
}

typedef struct { u8 b[8]; } Bytes8_80111CAC;

/* Stops the actor where it is and picks its next routine. */
void func_801205C4(u8 *actor) {
    *(Bytes8_80111CAC *)(actor + 0xAC) = *(Bytes8_80111CAC *)(actor + 0x14);
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x44) = 0;
    *(s32 *)(actor + 0x48) = 0;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x70) = 0;
    *(s32 *)(actor + 0x74) = 0;
    actor[0] |= 6;
    func_8002F9C4((s32)actor, 0);
    *(void **)(actor + 0x78) = D_8012B8F8;
    *(void **)(actor + 0x10) = D_8012B904;
    if (*(s8 *)(actor + 0xD) != 0) {
        actor[8] = 3;
    } else {
        actor[8] = 1;
    }
    actor[0xA] = 0;
    *(s32 *)(actor + 0xB4) = 0x808080;
}

extern u16 D_800C1B60;
extern u8 D_800C1B91;

/* Notices the player addressing this actor from in front. In area 0x1B it
 * opens message 0xD2 first and reports once the reply is in; anywhere else it
 * reports at once. */
void func_8012067C(NpcActor *actor) {
    s32 flag;
    s32 diff;

    if (*(s8 *)&D_800C1B60 == 0x1B) {
        if (actor->phase == 0) {
            if (D_800B5334 == actor) {
                D_800B5334 = NULL;
                diff = ((D_800B5206 & 0xFFF) - (*(u16 *)&actor->rot.y & 0xFFF) + 0x180) & 0xFFF;
                if (diff < 0x300 && !(*(u32 *)&Moji_flag & 0x08000000)) {
                    func_80063BC8(&Player_work, 0, 0, 0xD2);
                    actor->phase = 1;
                }
            }
        } else {
            flag = *(u32 *)&Moji_flag;
            if (!(flag & 0x08000000)) {
                if ((flag & 0xFF) == 0) {
                    D_800C1B91 = 1;
                    actor->phase = 0;
                } else if ((flag & 0xFF) == 1) {
                    actor->phase = 0;
                }
            }
        }
    } else {
        if (D_800B5334 == actor) {
            D_800B5334 = NULL;
            diff = ((D_800B5206 & 0xFFF) - (*(u16 *)&actor->rot.y & 0xFFF) + 0x180) & 0xFFF;
            if (diff < 0x300) {
                D_800C1B91 = 1;
            }
        }
    }
}

void func_80063BC8(void *, s32, s32, s32);
/* Wait for the player to touch this actor, then show its message. */
void func_801207D4(u8 *actor) {
    u8 *player = (u8 *) &Player_work;

    switch (actor[0xA]) {
    case 0:
        actor[0xA]++;
        M2C_FIELD(actor, s32 *, 0x44) = 0;
        M2C_FIELD(actor, s32 *, 0x48) = 0;
    case 1:
        if (M2C_FIELD(player, u8 **, 0x184) == actor) {
            func_80063BC8(actor + 0x14, 0, 0, M2C_FIELD(actor, s8 *, 0xC));
            actor[0xA]++;
        }
        break;
    case 2:
        if (D_800987B0 == 0) {
            actor[0xA] = 1;
        }
        break;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80120890);

void func_801208B0(u8 *work) {
    D_8012B910[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801208EC);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80120968);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80120A0C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80120A2C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80120AAC);
extern void (*D_8012B93C[])();
extern void (*D_8012B92C[])();

/* Run the handler for the actor's state, or its start-up handler by kind. */
void func_80120C9C(u8 *work) {
    void (*handler)();

    if (M2C_FIELD(work, s8 *, 0xD) == 0) {
        handler = D_8012B92C[work[3]];
    } else {
        handler = D_8012B93C[work[3]];
    }
    handler();
}

/* Emit a puff every few frames, then close. */
void func_80120D08(u8 *actor) {
    u8 *puff;

    if (actor[9] < 7) {
        if (!(actor[9] & 3)) {
            puff = func_80031618();
            if (puff != NULL) {
                puff[0] = 3;
                puff[2] = actor[2];
                puff[3] = actor[3];
                puff[0xC] = actor[0xC];
                puff[0xD] = 1;
                puff[0xE] = 8;
                M2C_FIELD(puff, u16 *, 0x20) = M2C_FIELD(actor, u16 *, 0x20);
                M2C_FIELD(puff, u16 *, 0x1C) = M2C_FIELD(actor, u16 *, 0x1C);
                M2C_FIELD(puff, u16 *, 0x1E) = M2C_FIELD(actor, u16 *, 0x1E);
                M2C_FIELD(puff, s32 *, 0x14) = 0x3D48004E;
                M2C_FIELD(puff, s32 *, 0x18) = 0x2E404040;
                puff[0x22] = 0x20;
                puff[0x23] = 0;
                M2C_FIELD(puff, s16 *, 0x24) = (rand() & 1) + 1;
            }
        }
        actor[9] += rand() & 1;
    } else {
        func_80031988(actor);
    }
}

s32 func_80031988(void *);

/* Drift a smoke puff upward while it fades, then free it. */
void func_80120E00(u8 *work) {
    if ((s8)work[0xE] > 0) {
        if ((s8)work[0xE] % 3 == 0) {
            if (work[0x22] < 0x80) {
                work[0x22] += 0x20;
            }
        }
        M2C_FIELD(work, u16 *, 0x1C) += rand() & 1;
        M2C_FIELD(work, u16 *, 0x20) += rand() & 1;
        if (!(work[0xE] & 1)) {
            M2C_FIELD(work, u16 *, 0x1E) = (u16)(M2C_FIELD(work, u16 *, 0x1E) - 2) - (rand() & 1);
        } else {
            M2C_FIELD(work, u16 *, 0x1E) = (u16)(M2C_FIELD(work, u16 *, 0x1E) - 1) - (rand() & 1);
        }
        if (!(work[0xE] & 1)) {
            M2C_FIELD(work, u16 *, 0x24) += 1;
        }
        M2C_FIELD(work, s32 *, 0x18) += 0xFFFDFDFE;
        work[0xE]--;
    } else {
        func_80031988(work);
    }
}

/* Emits a jittered spark every sixteenth frame, then frees the emitter. */
void func_80120F3C(u8 *emitter) {
    u8 *spark;

    if (emitter[9] < 0x30) {
        if (!(emitter[9] & 0xF)) {
            spark = func_80031618();
            if (spark != NULL) {
                spark[0] = 3;
                spark[2] = emitter[2];
                spark[3] = emitter[3];
                spark[0xC] = emitter[0xC];
                spark[0xD] = 1;
                spark[0xE] = 0x10;
                *(s16 *)(spark + 0x20) = *(u16 *)(emitter + 0x20) + (rand() & 3);
                *(s16 *)(spark + 0x1C) = *(u16 *)(emitter + 0x1C) + (rand() & 3);
                *(s16 *)(spark + 0x1E) = *(u16 *)(emitter + 0x1E) + (rand() & 3);
                *(s32 *)(spark + 0x14) = 0x3D48004E;
                *(s32 *)(spark + 0x18) = 0x2E404040;
                spark[0x22] = 0x20;
                spark[0x23] = 0;
                *(s16 *)(spark + 0x24) = (rand() & 1) + 2;
            }
        }
        emitter[9] += rand() & 3;
    } else {
        func_80031988(emitter);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80121060);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801211A0);
/* Drift and fade the puff until its timer runs out. */
void func_801212C8(u8 *actor) {
    s32 r;
    u16 y;

    if (M2C_FIELD(actor, s8 *, 0xE) > 0) {
        M2C_FIELD(actor, u16 *, 0x1C) -= rand() & 7;
        M2C_FIELD(actor, u16 *, 0x20) -= rand() & 7;
        r = rand() & 7;
        y = M2C_FIELD(actor, u16 *, 0x1E) - 0xA;
        M2C_FIELD(actor, u16 *, 0x1E) = y - r;
        actor[0xE]--;
        M2C_FIELD(actor, u16 *, 0x24) += 2;
        M2C_FIELD(actor, s32 *, 0x18) += 0xFFFEFEFF;
    } else {
        func_80031988(actor);
    }
}

/* Shed a smoke puff every fourth tick for a while, then free the emitter. */
void func_80121378(u8 *work) {
    u8 *puff;

    if (work[9] < 7) {
        if (!(work[9] & 3)) {
            puff = (u8 *)func_80031618();
            if (puff != NULL) {
                puff[0] = 3;
                puff[2] = work[2];
                puff[3] = work[3];
                puff[0xC] = work[0xC];
                puff[0xD] = 1;
                puff[0xE] = work[0xE] - (rand() & 0xF);
                puff[0xF] = work[0xF];
                M2C_FIELD(puff, u16 *, 0x1C) = M2C_FIELD(work, u16 *, 0x1C) - (rand() & 0x3F);
                M2C_FIELD(puff, u16 *, 0x20) = M2C_FIELD(work, u16 *, 0x20) - (rand() & 0x3F);
                M2C_FIELD(puff, u16 *, 0x1E) = M2C_FIELD(work, u16 *, 0x1E);
                M2C_FIELD(puff, s32 *, 0x14) = 0x3D48004E;
                M2C_FIELD(puff, s32 *, 0x18) = 0x2E404040;
                puff[0x22] = 0x20;
                puff[0x23] = 0;
                M2C_FIELD(puff, s16 *, 0x24) = (rand() & 0x1F) + 0xA0;
            }
        }
        work[9] += rand() & 1;
    } else {
        func_80031988(work);
    }
}

#include "stage_fading_spark.h"

/* Drifts and fades the spark until its life runs out. */
void func_801214A4(FadingSpark *spark) {
    if (spark->life > 0) {
        spark->x -= rand() & 3;
        spark->z -= rand() & 3;
        spark->y -= spark->speed + (rand() & 3);
        spark->life--;
        spark->size += 2;
        spark->color += 0xFFFEFEFF;
    } else {
        func_80031988(spark);
    }
}

extern void (*D_8012B950[])();
extern void (*D_8012B94C[])();

/* Run the handler for the actor's state, or its start-up handler by kind. */
void func_80121560(u8 *work) {
    void (*handler)();

    if (M2C_FIELD(work, s8 *, 0xD) == 0) {
        handler = D_8012B94C[work[3]];
    } else {
        handler = D_8012B950[work[3]];
    }
    handler();
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801215CC);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801216D8);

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
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8010ECE8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8010EDEC);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8010EE38);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8010EF94);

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
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8010F490);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8010F53C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8010F618);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8010F7E8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8010F850);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8010F8B0);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8010FCB4);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8010FD0C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8010FF90);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80110398);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80110400);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80110498);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80110514);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801106A4);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80110734);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801107A0);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80110A54);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80110AF0);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80110BA4);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80110CFC);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80110E20);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80110F18);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801110D8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80111250);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80111264);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011146C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011193C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80111A30);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80111AFC);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80111BE0);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80111C4C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80111CF8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80111D54);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80111DF0);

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
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80112488);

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

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801129A4);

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

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80112B90);

void func_80112C24(u8 *work) {
    D_801253D0[work[0x8]](work);
}

void func_80112C60(u8 *work) {
    D_801253DC[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80112C9C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80112DB8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80112ED0);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80112F34);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011304C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801130F4);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80113158);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011320C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80113310);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011335C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801134B8);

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

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80113678);

void func_8011370C(u8 *work) {
    D_80125418[work[0x8]](work);
}

void func_80113748(u8 *work) {
    D_80125424[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80113784);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801138A0);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801139B8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80113A1C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80113B34);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80113BDC);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80113C40);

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

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80113DE4);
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

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801141EC);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801142A8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80114430);

void func_80114450(u8 *work) {
    D_8012547C[work[0x3]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011448C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801144DC);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80114648);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80114798);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80114880);

void func_8011494C(u8 *work) {
    D_8012551C[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80114988);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80114AE8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80114AFC);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80114B30);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80114CFC);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80114DC4);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80114EE4);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80114F10);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80114F48);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80114FA8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011505C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80115078);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80115128);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801151D8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80115248);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80115268);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801152B0);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80115330);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801153B0);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801154E4);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80115524);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801155C8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801155E8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80115670);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011569C);

void func_80115764(u8 *work) {
    D_80125568[work[0x3]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801157A0);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801158B8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011594C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80115A58);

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

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80115BAC);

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

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80115D04);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80115DE4);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80115E04);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80115EE0);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80115F34);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80115FA8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80116048);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801160B4);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011611C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011620C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80116294);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80116304);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80116394);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80116424);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80116488);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80116520);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80116570);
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
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80116994);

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
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80116DD4);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011710C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80117160);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80117290);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80117784);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801177A4);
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
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80118E90);

void func_80118EB0(u8 *work) {
    D_801258E8[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80118EEC);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801191A4);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80119210);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80119338);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801193A4);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801194C8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801194D0);

void func_801194D8(u8 *work) {
    D_80125914[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80119514);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801196E8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801197D0);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80119AF8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80119B78);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80119C8C);

void func_80119EC0(u8 *work) {
    D_80125A5C[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80119EFC);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011A114);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011A14C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011A1FC);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011A204);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011A2B4);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011A59C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011A7D8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011AA10);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011ABA8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011AC6C);

void func_8011AD50(u8 *work) {
    D_80125A6C[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011AD8C);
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
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011B998);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011BE10);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011BE18);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011BE3C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011BE6C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011BE74);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011BEC8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011BEE8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011BF08);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011BFB0);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011C060);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011C0CC);

void func_8011C1AC(u8 *work) {
    D_8012B674[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011C1E8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011C478);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011C5B8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011C5D8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011C5E0);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011C618);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011C694);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011C890);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011CA58);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011CBE4);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011CEB4);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011CFE8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011D18C);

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

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011D4AC);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011D720);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011D82C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011DAC0);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011DC0C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011DEA8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011DF9C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011DFF4);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011E030);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011E128);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011E228);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011E2D8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011E2F8);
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

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011F2EC);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011F3DC);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011F454);

void func_8011F504(u8 *work) {
    D_8012B848[work[0x3]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011F540);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011F688);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011F7A0);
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

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011FB34);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011FC94);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8011FE3C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80120248);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80120368);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801203D4);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8012047C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801205C4);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_8012067C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801207D4);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80120890);

void func_801208B0(u8 *work) {
    D_8012B910[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801208EC);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80120968);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80120A0C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80120A2C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80120AAC);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80120C9C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80120D08);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80120E00);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80120F3C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80121060);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801211A0);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801212C8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80121378);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801214A4);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_80121560);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801215CC);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010E4C4", func_801216D8);

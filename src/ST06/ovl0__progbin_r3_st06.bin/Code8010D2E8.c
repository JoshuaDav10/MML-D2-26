#include "common.h"
#include "stage_talk_update.h"
#include "stage_npc_actor.h"
#include "stage_actor_update.h"

/* Split from Code801004B4.c. Jump tables are aligned to 8 bytes from the
 * start of each original source file, and the tables on either side of
 * this point are aligned differently. The original boundary lies after
 * func_8010CAD8 and no later than func_8010D2E8. */

extern void (*D_80125198[])(u8 *);
extern void (*D_801251A4[])(u8 *);
extern void (*D_801251CC[])(u8 *);

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010D2E8", func_8010D2E8);

void func_8010D7E8(UpdateActor *);
s32 func_8010D8A4(UpdateActor *);

void func_8010D680(UpdateActor *actor) {
    updateTalkingActor(actor, func_8010D7E8, func_8010D8A4, 0x48);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010D2E8", func_8010D7E8);

extern NpcActor *D_800B5334;
extern s32 D_800A396C;
extern ActorFixed D_8012BA20;
s32 func_80031198(ActorVector *, ActorVector *);
void func_80039FAC(ActorFixed *, s32, s32, s32);

/* If this is the actor the player is talking to, holds the player still, aims the
 * camera at the actor's head and returns 1. */
s32 func_8010D8A4(UpdateActor *update) {
    NpcActor *actor = (NpcActor *)update;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    if (D_800B5334 == actor) {
        actor->targetAngle = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        player->flags &= ~2;
        player->xBD |= 0x40;
        player->x184 = 0;
        D_8012BA20.x = actor->head.x;
        D_8012BA20.y = actor->head.y - 0x20;
        D_8012BA20.z = actor->head.z;
        func_80039FAC(&D_8012BA20, 0x100, func_80031198(&player->pos, &actor->pos) + 0x800, D_800A396C);
        return 1;
    }
    return 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010D2E8", func_8010D9D4);

void func_8010DA68(u8 *work) {
    D_80125198[work[0x8]](work);
}

void func_8010DAA4(u8 *work) {
    D_801251A4[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010D2E8", func_8010DAE0);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010D2E8", func_8010DBF4);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010D2E8", func_8010DD0C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010D2E8", func_8010DD70);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010D2E8", func_8010DE88);
extern s8 D_800987B0;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010DF30(UpdateActor *arg0) {
    if (D_800987B0 == 0) {
        func_80039E18();
        func_800322A8(arg0, 1, 0);
        arg0->routine += 1;
        return;
    }
    func_80032488(arg0);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010D2E8", func_8010DF94);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010D2E8", func_8010E048);

void func_8010E0E0(u8 *work) {
    D_801251CC[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010D2E8", func_8010E11C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010D2E8", func_8010E234);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code8010D2E8", func_8010E34C);

#include "common.h"
#include "stage_actor_update.h"
#include "stage_spawn_actor.h"
#include "auto_draft.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_80116E28[])(u8 *);

INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80104FF4", func_80104FF4);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80104FF4", func_80105178);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80104FF4", func_80105360);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80104FF4", func_80105694);
M2C_UNK func_80031824();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80105900(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xC) != 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x380), s8 *, 8) = 0;
    }
    func_80031824();
}

INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80104FF4", func_8010593C);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80104FF4", func_80105BF8);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80104FF4", func_80105C64);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80104FF4", func_80105DC4);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80104FF4", func_80105F14);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80104FF4", func_8010616C);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80104FF4", func_80106398);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80104FF4", func_8010641C);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80104FF4", func_80106508);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80104FF4", func_801065F8);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80104FF4", func_80106880);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80104FF4", func_80106950);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80104FF4", func_80106BBC);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80104FF4", func_80106E54);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80104FF4", func_801070B4);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801071E0(u8 *arg0) {
    *arg0 &= 0xFD;
}

INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80104FF4", func_801071F4);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80104FF4", func_801072F4);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80104FF4", func_8010758C);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80104FF4", func_80107878);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80104FF4", func_80107978);

void func_80107B84(u8 *work) {
    D_80116E28[work[0x8]](work);
}

extern u8 D_80116E1C[];
void func_8002F9C4(s32, s32);
void func_80107D80(UpdateActor *);

/* Sets up a new townsperson: settings for its kind, home position and angle,
 * activity range and first routine, then runs one update. */
void func_80107BC0(SpawnActor *actor) {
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
    actor->table = D_80116E1C;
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
    func_80107D80((UpdateActor *)actor);
}

extern ActorParams D_801168CC[];
s32 func_8010A4EC(struct ACTOR_WORK *, s16, s32);
void func_8010A344(UpdateActor *);
extern void (*D_80116E34[])(UpdateActor *);

void func_80107D80(UpdateActor *actor) {
    ActorParams *params = &D_801168CC[actor->kind];
    UpdateState *state = &actor->state;

    if (!(func_8010A4EC((struct ACTOR_WORK *)actor, 0, state->range) & 0xFF)) {
        return;
    }
    saveActorPose(actor);
    if (state->flags & 2) {
        func_8010A344(actor);
    }
    D_80116E34[actor->step](actor);

    finishActorUpdate(actor, state, params);
}

#include "common.h"
#include "stage_actor_update.h"
#include "stage_face_track.h"
#include "stage_face_anim.h"
#include "stage_spawn_actor.h"
#include "stage_npc.h"
#include "stage_npc_actor.h"
#include "stage_talk_update.h"
#include "stage_sequence_work.h"
#include "stage_palette_anim.h"
#include "stage_falling_part.h"
#include "stage_treasure_event.h"

typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  x4;       /* 0x04 - event step */
} EVE_WORK;

typedef struct SCE_TBL {
    u32  num;
    u8  *list;
} SCE_TBL;

void func_8001DF10(SCE_TBL *st);
void func_80100BA4(int);
extern SCE_TBL D_8010C798;
extern SCE_TBL D_8010C7A8;
extern SCE_TBL D_8010C7B8;
extern SCE_TBL D_8010C7C8;

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_8010C840[])(u8 *);
extern void (*D_8010CF54[])(u8 *);
extern void (*D_8010E1E4[])(u8 *);
extern void (*D_8010E214[])(u8 *);
extern void (*D_8010E264[])(u8 *);
extern void (*D_8010E300[])(u8 *);
extern void (*D_8010E35C[])(u8 *);
extern void (*D_8010E3C8[])(u8 *);
extern void (*D_8010E3D8[])(u8 *);
extern void (*D_8010E3E4[])(u8 *);
extern void (*D_8010E3FC[])(u8 *);
extern void (*D_8010E410[])(u8 *);
extern void (*D_8010E4D4[])(u8 *);
extern void (*D_8010E7A4[])(u8 *);
extern void (*D_8011244C[])(u8 *);
extern void (*D_80112464[])(u8 *);
extern void (*D_801124CC[])(u8 *);
extern void (*D_801124D8[])(u8 *);
extern void (*D_801124E4[])(u8 *);

extern u8 D_8010BC98[];
extern u8 D_8010BDF0[];
extern u8 D_8010BE2C[];
extern u8 D_8010BEC4[];
extern u8 D_8010BF1C[];
extern u8 D_8010BF30[];

/* Points the scene system's scratchpad slots at this stage's tables. */
void func_80100184(void) {
    *(u8 **)0x1F800058 = D_8010BC98;
    *(u8 **)0x1F80005C = D_8010BDF0;
    *(u8 **)0x1F800060 = D_8010BE2C;
    *(u8 **)0x1F800064 = D_8010BEC4;
    *(u8 **)0x1F800068 = D_8010BF1C;
    *(u8 **)0x1F80006C = D_8010BF30;
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801001EC);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80100358);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801003A4);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801003F8);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80100454);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801004D8);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80100534);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801005B8);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80100668);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801006EC);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010072C);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801007B0);

void func_80100834(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_8010C798);
        func_80100BA4(3);
        evp->x4++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80100890);

void func_801008E4(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_8010C798);
        func_80100BA4(3);
        evp->x4++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80100940);

void func_80100994(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_8010C7A8);
        func_80100BA4(3);
        evp->x4++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801009F0);

void func_80100A44(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_8010C7B8);
        func_80100BA4(3);
        evp->x4++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80100AA0);

void func_80100AF4(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_8010C7C8);
        func_80100BA4(3);
        evp->x4++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80100B50);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80100BA4);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80100D54);

void func_80100DB4(u8 *work) {
    D_8010C840[work[0x4]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80100DF0);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80100F00);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80101034);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80101110);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80101118);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801011BC);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801011C4);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801011CC);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80101268);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010129C);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801012DC);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010134C);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010146C);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801014A8);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801014F0);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80101548);

void func_80101608(u8 *work) {
    D_8010CF54[work[0x4]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80101644);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801019B4);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80101A60);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80101BE0);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80101BE8);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80101C64);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80101D3C);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80101E04);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80101E74);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80101F14);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80102068);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80102168);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80102210);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80102628);

extern s32 D_8010D570[];

void func_8010283C(s32 unused, s8 *entry, s32 index) {
    entry[0xE] = 0;
    entry[0xC] = 0;
    entry[0xD] = -1;
    *(s32 *)(entry + 4) = D_8010D570[index];
}

extern s32 D_8010D5A8[];

void func_80102864(s32 unused, s8 *entry, s32 index) {
    entry[0x11] = 0;
    entry[0xF] = 0;
    entry[0x10] = -1;
    *(s32 *)(entry + 8) = D_8010D5A8[index];
}

s32 func_8002D404(s32, s32, s32, s32);
void func_8002D320(void *, s32, s32);

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_8010288C(u8 *actor, FaceAnim *face) {
    s8 next;

    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[0].index = 0;
        } else {
            face->track[0].index++;
        }
    }
    face->track[0].frame = face->frames[0][face->track[0].index];
    if (face->track[0].frame != face->track[0].prevFrame) {
        func_8002D320(*(void **)(actor + 0x88), 0x110010,
                      func_8002D404(face->track[0].frame, 0x2A, 0x33, 6));
    }
    face->track[0].prevFrame = face->track[0].frame;

    next = face->frames[1][face->track[1].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[1].index = 0;
        } else {
            face->track[1].index++;
        }
    }
    face->track[1].frame = face->frames[1][face->track[1].index];
    if (face->track[1].frame != face->track[1].prevFrame) {
        func_8002D320(*(void **)(actor + 0x88), 0x130012,
                      func_8002D404(face->track[1].frame, 0x2A, 0x33, 6));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801029D4);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80102AD4);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80102B14);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80102C00);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80102F88);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80103474);

extern s32 D_8010D714[];

void func_80103690(s32 unused, s8 *entry, s32 index) {
    entry[0xE] = 0;
    entry[0xC] = 0;
    entry[0xD] = -1;
    *(s32 *)(entry + 4) = D_8010D714[index];
}

extern s32 D_8010D748[];

void func_801036B8(s32 unused, s8 *entry, s32 index) {
    entry[0x11] = 0;
    entry[0xF] = 0;
    entry[0x10] = -1;
    *(s32 *)(entry + 8) = D_8010D748[index];
}

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_801036E0(u8 *actor, FaceAnim *face) {
    s8 next;

    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x3F) {
        if (next == 0x7F) {
            face->track[0].index = 0;
        } else {
            face->track[0].index++;
        }
    }
    face->track[0].frame = face->frames[0][face->track[0].index];
    if (face->track[0].frame != face->track[0].prevFrame) {
        func_8002D320(*(void **)(actor + 0x88), 0x110010,
                      func_8002D404(face->track[0].frame, 0x33, 0x37, 5));
    }
    face->track[0].prevFrame = face->track[0].frame;

    next = face->frames[1][face->track[1].index + 1];
    if (next != 0x3F) {
        if (next == 0x7F) {
            face->track[1].index = 0;
        } else {
            face->track[1].index++;
        }
    }
    face->track[1].frame = face->frames[1][face->track[1].index];
    if (face->track[1].frame != face->track[1].prevFrame) {
        func_8002D320(*(void **)(actor + 0x88), 0x130012,
                      func_8002D404(face->track[1].frame, 0x33, 0x37, 5));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80103828);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010390C);

extern s32 D_8010D7B8[];

void func_80103C90(s32 unused, s8 *entry, s32 index) {
    entry[0xE] = 0;
    entry[0xC] = 0;
    entry[0xD] = -1;
    *(s32 *)(entry + 4) = D_8010D7B8[index];
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80103CB8);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80103D74);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80103DB0);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80103EDC);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80103FF4);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80104184);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801042D0);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80104444);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80104800);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010494C);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80104A48);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80104BE0);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80104C9C);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80104F40);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80105058);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801050E8);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801053C4);

void func_801053CC(u8 *work) {
    D_8010E1E4[work[0x8]](work);
}

extern u8 D_8010E1D8[];
void func_8002F9C4(s32, s32);
void func_801055C8(UpdateActor *);

/* Sets up a new townsperson: settings for its kind, home position and angle,
 * activity range and first routine, then runs one update. */
void func_80105408(SpawnActor *actor) {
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
    actor->table = D_8010E1D8;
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
    func_801055C8((UpdateActor *)actor);
}

extern ActorParams D_8010DC88[];
s32 func_80107D34(struct ACTOR_WORK *, s16, s32);
void func_80107B8C(UpdateActor *);
extern void (*D_8010E1F0[])(UpdateActor *);

void func_801055C8(UpdateActor *actor) {
    ActorParams *params = &D_8010DC88[actor->kind];
    UpdateState *state = &actor->state;

    if (!(func_80107D34((struct ACTOR_WORK *)actor, 0, state->range) & 0xFF)) {
        return;
    }
    saveActorPose(actor);
    if (state->flags & 2) {
        func_80107B8C(actor);
    }
    D_8010E1F0[actor->step](actor);

    finishActorUpdate(actor, state, params);
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80105784);

void func_801057A4(u8 *work) {
    D_8010E214[work[0xa]](work);
}

extern u8 D_8010E224[][16];

s32 func_80107C94(u8 kind);
s32 rand(void);

/* Starts the idle action and picks a random wait from the actor's table row. */
void func_801057E0(StageNpc *npc) {
    u8 *waits = D_8010E224[npc->param0 & 3];

    npc->action = func_80107C94(npc->kind);
    npc->timer = waits[rand() & 0xF];
    npc->step++;
}

s32 func_80107BF4(u8 kind);

/* When the wait ends, starts the next action and sets how long it lasts. */
void func_80105850(StageNpc *npc) {
    if (--npc->timer == 0) {
        if (npc->kind == 0x49) {
            npc->timer = 120;
        } else {
            npc->timer = 1;
        }
        npc->action = func_80107BF4(npc->kind);
        npc->step++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801058C4);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010592C);

void func_80105948(u8 *work) {
    D_8010E264[work[0xa]](work);
}

s32 func_80107CE4(void *, s32);

/* Resets the route counters and sets the walking speed. */
void func_80105984(StageNpc *npc) {
    npc->x35C = 0;
    npc->x366 = npc->param0 * 8;
    npc->x35E = npc->x366;
    npc->speedX = func_80107CE4(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->step++;
}

extern u8 D_8010E290[], D_8010E2D0[], D_8010E2F0[];
s32 func_80107CA4(u8 kind);

/* Picks a patrolling actor's next move at random: walk, stand, or turn round.
 * The options select one of four tables of choices. */
void func_801059DC(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *delays = D_8010E2D0;
    u8 *choices = D_8010E290 + (actor->options & 0x30);
    u8 choice = choices[rand() & 0xF];

    switch (choice) {
    case 0:
        actor->action = func_80107CA4(actor->kind);
        actor->speed = func_80107CE4(actor, 1);
        break;
    case 1:
        delays += 0x10;
        actor->action = func_80107C94(actor->kind);
        break;
    default:
        if (state->lane == state->limit) {
            choice = 0xFF;
        } else {
            actor->action = func_80107CA4(actor->kind);
            if (state->returning != 0) {
                actor->targetAngle = state->homeAngle;
            } else {
                actor->targetAngle = (state->homeAngle + 0x800) & 0xFFF;
            }
            delays = D_8010E2F0;
        }
        break;
    }
    state->timer = delays[rand() & 0xF];
    if (choice != 0xFF) {
        actor->phase += choice + 1;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80105B40);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80105C24);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80105C4C);

s16 func_80031D5C(s16 target, s16 current, s16 step);

/* Turns towards the target angle, then waits 20 frames in the idle action. */
void func_80105CC8(StageNpc *npc) {
    s16 turn = func_80031D5C(npc->targetAngle, npc->angle, 0x40);

    if (turn == 0) {
        npc->timer = 20;
        npc->action = func_80107C94(npc->kind);
        npc->step++;
    }
    npc->angle = (npc->angle + turn) & 0xFFF;
}

/* When the wait ends, starts the next action with a 70 frame timer. */
void func_80105D44(StageNpc *npc) {
    if (--npc->timer == 0) {
        npc->action = func_80107BF4(npc->kind);
        npc->timer = 70;
        npc->step++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80105DA8);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80105E90);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80105F4C);

/* When the animation ends, starts the turning action and moves to step 8. */
void func_80105FF0(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->step = 8;
        npc->action = func_80107CA4(npc->kind);
    }
}

void func_80106034(u8 *work) {
    D_8010E300[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80106070);

extern u8 D_8010E31C[], D_8010E32C[];

/* Picks a patrolling actor's next move at random: walk on, stand, or look behind.
 * D_8010E32C holds sixteen delays for each. */
void func_801060A4(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *delays = D_8010E32C;

    switch (D_8010E31C[rand() & 0xF]) {
    case 0:
        if (state->lane == 0) {
            actor->phase += 1;
        } else {
            actor->phase += 2;
        }
        if (actor->options & 8) {
            actor->speed = func_80107CE4(actor, 2);
            actor->action = 2;
        } else {
            actor->speed = func_80107CE4(actor, 1);
            actor->action = func_80107CA4(actor->kind);
        }
        delays = D_8010E32C;
        break;
    case 1:
        actor->action = func_80107C94(actor->kind);
        delays += 0x10;
        actor->phase += 3;
        break;
    case 2:
        actor->action = func_80107CA4(actor->kind);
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
void func_80106210(NpcActor *actor) {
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
    } else if ((u8)func_80107D34((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
        actor->action = func_80107C94(actor->kind);
        state->timer = 60;
        actor->phase = 6;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801063E4);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80106514);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010653C);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801065E4);

void func_80106670(u8 *work) {
    D_8010E35C[work[0xa]](work);
}

/* Sets the walking speed and reads the route limits from the parameters. */
void func_801066AC(StageNpc *npc) {
    npc->speedX = func_80107CE4(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->x35C = npc->param0 * 16;
    npc->x35E = npc->param1 * 16;
    npc->step++;
}

extern u8 D_8010E378[], D_8010E388[], D_8010E398[], D_8010E3A8[], D_8010E3B8[];

/* Picks the next thing a wandering actor does (walk on, stand, run home or turn)
 * from random tables, and how long it lasts. */
void func_80106708(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;
    u8 *choices;
    u8 *runChances;
    u8 *delays;
    u8 choice;
    u16 x;
    u16 z;

    if (actor->kind == 0x2A) {
        choices = D_8010E388;
        runChances = D_8010E3A8;
        delays = D_8010E3B8;
    } else {
        choices = D_8010E378;
        runChances = D_8010E398;
        delays = D_8010E3B8;
    }
    choice = choices[rand() & 0xF];
    switch (choice) {
    case 0:
        if ((actor->options & 8) || runChances[rand() & 0xF]) {
            actor->action = 2;
            actor->speed = func_80107CE4(actor, 2);
        } else {
            actor->action = func_80107CA4(actor->kind);
            actor->speed = func_80107CE4(actor, 1);
        }
        break;
    case 1:
        actor->action = func_80107C94(actor->kind);
        break;
    case 2:
        x = actor->pos.x - state->home.x + (state->width >> 1);
        z = actor->pos.z - state->home.z + (state->depth >> 1);
        if (x < state->width && z < state->depth) {
            actor->speed = func_80107CE4(actor, 1);
            actor->action = 2;
        } else {
            choice = 0xFF;
        }
        break;
    default:
        actor->targetAngle = rand() & 0xFFF;
        actor->action = func_80107CA4(actor->kind);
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
void func_80106930(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;

    if ((u8)func_80107D34((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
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

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80106AD0);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80106AF8);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80106BA0);

/* Prepares a half turn, after which step 1 follows. */
void func_80106C04(StageNpc *npc) {
    npc->targetAngle = (npc->angle + 0x800) & 0xFFF;
    npc->action = func_80107CA4(npc->kind);
    npc->x366 = 1;
    npc->step = 5;
}

void func_80106C54(u8 *work) {
    D_8010E3C8[work[0x34b]](work);
}

s32 func_80063BC8(void *, s32, s32, s32);

/* Starts a conversation: remembers the pose to return to and sets the turn rate
 * to an eighth of the angle to the player. */
void func_80106C90(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = func_80107C94(actor->kind);
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80106D7C);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80106E50);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80106EF4);

u8 func_80106EF4(NpcActor *actor);

/* Turns back to the angle held before the conversation, then resumes the old
 * action and routine. */
void func_80106F78(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = func_80031D5C(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || func_80106EF4(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

void func_8010703C(u8 *work) {
    D_8010E3D8[work[0x34b]](work);
}

/* Starts a conversation: remembers the pose to return to and sets the turn rate
 * to an eighth of the angle to the player. */
void func_80107078(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = func_80107C94(actor->kind);
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80107164);

/* Turns back to the angle held before the conversation, then resumes the old
 * action and routine. */
void func_80107238(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = func_80031D5C(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || func_80106EF4(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

void func_801072FC(u8 *work) {
    D_8010E3E4[work[0x34b]](work);
}

/* Starts a conversation. If the player is not in front, the actor takes a turning
 * step first and uses its second voice line. */
void func_80107338(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;
    u8 voice;

    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    if ((u8)func_80107D34((struct ACTOR_WORK *)actor, 0xFA, 0xC8)) {
        actor->action = func_80107C94(actor->kind);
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
void func_8010748C(StageNpc *npc) {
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
void func_801074DC(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->action = func_80107C94(npc->kind);
        npc->action = npc->talk.arrivalAction;
        npc->talk.flags |= 2;
        npc->routine = npc->nextRoutine & 7;
    }
}

void func_80107540(u8 *work) {
    D_8010E3FC[work[0x34b]](work);
}

extern s32 D_800A396C;
s32 func_80031198(ActorVector *, ActorVector *);
void func_80039FAC(ActorFixed *, s32, s32, s32);

/* Starts a conversation with the player held still and the camera aimed at the
 * speaker. */
void func_8010757C(NpcActor *actor) {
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
    actor->action = func_80107C94(actor->kind);
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    state->step++;
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801076DC);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80107764);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010781C);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80107874);

void func_80107948(u8 *work) {
    D_8010E410[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80107984);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80107A6C);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80107AEC);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80107B8C);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80107BF4);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80107C94);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80107CA4);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80107CE4);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80107D34);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80107DDC);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80107EF8);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80108040);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80108468);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801085AC);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80108758);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80108764);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801087A0);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801088C8);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80108A8C);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80108C48);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80108D10);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80108DBC);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80108EC4);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80108FEC);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80109114);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80109204);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80109324);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801093C8);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80109498);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010957C);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010964C);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80109714);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80109834);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80109944);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80109A38);

void func_80109BB0(u8 *work) {
    D_8010E4D4[work[0x8]](work);
}

void func_80109BEC(u8 *work) {
    D_8010E7A4[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80109C28);

s32 func_80109F20(PaletteAnim *anim);
void func_80109D2C(SequenceWork *work);
void Close_EVE_WORK(void *work);

/* Advances the timer. When the delay has passed and func_80109F20 reports the
 * end, closes the work. The per-frame update runs either way. */
void func_80109CC4(SequenceWork *work) {
    work->timer++;
    if (work->timer > work->delay && func_80109F20(work)) {
        Close_EVE_WORK(work);
    }
    func_80109D2C(work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80109D2C);

extern u16 D_800AD168[];

/* Advance a palette animation to its next step. Returns -1 once it has ended. */
s32 func_80109F20(PaletteAnim *anim) {
    PaletteStep *step = anim->step;
    s8 next;

    anim->from = anim->to;
    next = step->next;
    if (next < 0) {
        if (next == -1) {
            if (anim->duration == anim->timer) {
                return -1;
            }
        } else {
            anim->step = &anim->steps[next & 0x7F];
        }
    } else {
        anim->step++;
    }
    step = anim->step;
    anim->duration = step->duration;
    anim->timer = 0;
    anim->to = &D_800AD168[step->paletteLow + (step->paletteHigh << 8)];
    return 0;
}

void func_80109FD4(u8 *work) {
    D_8011244C[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010A010);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010A0C0);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010A190);

void func_8010A20C(u8 *work) {
    D_80112464[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010A248);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010A2EC);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010A4CC);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010A670);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010A748);

extern s16 D_8011247C[];
void func_80031A4C(void *);
void func_8007BAC8(s32, void *);
void func_8007BE08(s32, void *);
void RotMatrixY(s32, void *);
void func_8010AA54(FallingPart *);

/* Drop a part from above. While it falls it wobbles, and when it lands it
 * hands control back to its owner and goes away. */
void func_8010A7D4(FallingPart *part) {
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
            func_8010AA54(owner);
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
            func_8007BE08(D_8011247C[owner->count & 7], part->matrix);
            RotMatrixY(((s8 *)part)[0xF] << 6, part->matrix);
            owner->count++;
        }
        break;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010A9CC);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010AA54);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010AB1C);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010ABDC);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010AC80);

s32 func_80042238(void *);
void func_80042314(void *);
void func_8005C150(s32, s32, s32, s32);
void Sce_flag_on(s32);
s32 func_8010AF28(TreasureEvent *);

/* Hold the player, hand over what the object contains (or say that it is
 * empty) and release the player when the message closes. */
void func_8010ACC0(TreasureEvent *event) {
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
        if ((u8)func_8010AF28(event)) {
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

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010AEAC);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010AF28);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010AF94);

void func_8010B010(u8 *work) {
    D_801124CC[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010B04C);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010B08C);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010B27C);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010B29C);

void func_8010B508(u8 *work) {
    D_801124D8[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010B544);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010B6E8);

void func_8010B97C(u8 *work) {
    D_801124E4[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010B9B8);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010BB48);

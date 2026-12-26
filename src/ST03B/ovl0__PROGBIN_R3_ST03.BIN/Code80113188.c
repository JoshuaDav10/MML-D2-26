#include "common.h"
#include "stage_sequence_work.h"
#include "stage_palette_anim.h"
#include "auto_draft.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_8011748C[])(u8 *);
extern void (*D_8011C7FC[])(u8 *);
extern void (*D_8011CA5C[])(u8 *);
extern void (*D_8011CA64[])(u8 *);

#include "stage_sink_effect.h"

extern u8 D_8011747C[][4];
void RotMatrixY(s32, void *);

/* Grows the height matrix for 24 frames and scrolls the four primitives. */
void func_80113188(SinkEffect *fx) {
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

            p->u0 -= D_8011747C[i][0];
            p->v0 -= D_8011747C[i][1];
            p->u1 -= D_8011747C[i][2];
            p->v1 -= D_8011747C[i][3];
        }
    } else {
        fx->mode = 1;
    }
}

/* Empty. This 2-instruction body is the single most duplicated function in
 * the game: 342 instances across the level files. */
void func_801132AC(void) {
}

/* Empty. This 2-instruction body is the single most duplicated function in
 * the game: 342 instances across the level files. */
void func_801132B4(void) {
}

void func_801132BC(u8 *work) {
    D_8011748C[work[0x8]](work);
}

void ScaleMatrix(void *, s32 *);
void func_8002F9C4(void *, void *);

/* Initialises an effect actor: unit matrix scaled down and turned about Y. */
void func_801132F8(u8 *actor) {
    s32 scale[4];

    actor[0] |= 6;
    func_8002F9C4(actor, actor + 3);
    M2C_FIELD(actor, s32 *, 0x18) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x1C) = 0;
    M2C_FIELD(actor, s32 *, 0x20) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x24) = 0;
    M2C_FIELD(actor, s32 *, 0x28) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x2C) = 0;
    M2C_FIELD(actor, s32 *, 0x30) = 0;
    M2C_FIELD(actor, s32 *, 0x34) = 0;
    scale[0] = scale[1] = scale[2] = 0x200;
    ScaleMatrix(actor + 0x18, scale);
    RotMatrixY(M2C_FIELD(actor, s8 *, 0xC) << 5, actor + 0x18);
    M2C_FIELD(actor, s32 *, 0x40) = 0x808080;
    M2C_FIELD(actor, s32 *, 0x48) = 0;
    M2C_FIELD(actor, s32 *, 0x4C) = 0;
    actor[8]++;
}

/* Empty. This 2-instruction body is the single most duplicated function in
 * the game: 342 instances across the level files. */
void func_801133AC(void) {
}

void func_801133B4(u8 *work) {
    D_8011C7FC[work[0x8]](work);
}

extern u16 D_800AD168[];
extern PaletteStep *D_8011C6EC[];

/* Starts the palette animation chosen by the actor kind. */
void func_801133F0(PaletteAnim *anim) {
    PaletteStep *step;

    anim->steps = anim->step = D_8011C6EC[anim->kind];
    anim->duration = anim->step->duration;
    step = anim->steps;
    anim->timer = 0;
    anim->to = &D_800AD168[step->paletteLow + (step->paletteHigh << 8)];
    if (func_801136E8(anim) != 0) {
        Close_EVE_WORK(anim);
    }
    anim->pad4[4] = 1;
}

s32 func_801136E8(PaletteAnim *anim);
void func_801134F4(PaletteAnim *anim);
void Close_EVE_WORK(void *work);

/* Advances the timer. When the delay has passed and func_801136E8 reports the
 * end, closes the work. The per-frame update runs either way. */
void func_8011348C(SequenceWork *work) {
    work->timer++;
    if (work->timer > work->delay && func_801136E8(work)) {
        Close_EVE_WORK(work);
    }
    func_801134F4((PaletteAnim *)work);
}

extern PaletteTarget D_8011C758[];

void func_801134F4(PaletteAnim *anim) {
    s32 first = D_8011C758[anim->kind].first;
    u16 blend = D_8011C758[anim->kind].blend;
    s32 count = D_8011C758[anim->kind].count;

    writePalette(anim, first, blend, count);
}

extern u16 D_800AD168[];

/* Advance a palette animation to its next step. Returns -1 once it has ended. */
s32 func_801136E8(PaletteAnim *anim) {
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

extern void (**D_8011C8E4[])(u8 *);

/* Dispatches to the handler for this object's kind and routine. */
void func_8011379C(u8 *actor) {
    D_8011C8E4[actor[3]][actor[8]](actor);
}

extern s32 D_8011C804[];
extern u8 *D_8011C8C0[];
u8 *func_8003AC24(s32);

/* Loads the script resource and selects the sequence for this kind. */
void func_801137E4(u8 *actor) {
    u8 *res = func_8003AC24(D_8011C804[actor[3]]);

    *(u8 **)(actor + 0x20) = res;
    if (res == 0) {
        Close_EVE_WORK(actor);
        return;
    }
    if (actor[3] == 0) {
        actor[0xC] = 0;
    } else if (actor[3] == 2) {
        actor[0xC] = 3;
    } else {
        actor[0xC] = 1;
    }
    actor[0xD] = 0;
    actor[0xE] = D_8011C8C0[*(s8 *)(actor + 0xC)][0];
    actor[8]++;
}

s32 Sce_flag_test(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80113894(void *arg0) {
    if (Sce_flag_test(0x60D) != 0) {
        M2C_FIELD(arg0, s8 *, 9) = 0;
        M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
    }
}

extern s32 Moji_flag;
extern u8 Player_work;
void Sce_flag_off();
s32 func_80042238();
void func_80042314();
void func_80113A30(u8 *actor);
void func_80113C50(void);

/* Steps a short scripted sequence: takes hold of the player, plays two picture sequences with a talk between them, then lets the player go. */
void func_801138D8(void *arg) {
    typedef struct {
        u8 pad0[8];
        u8 mode;
        u8 step;
        u8 padA[2];
        s8 sequence;
        s8 frame;
        u8 timer;
    } Sequence_801138D8;
    typedef struct {
        u8 flags;
        u8 pad1[7];
        u8 mode;
        u8 step;
        u8 padA[2];
        s32 action;
        u8 pad10[0x438];
        u8 timer;
    } Player_801138D8;
    Sequence_801138D8 *work = arg;
    Player_801138D8 *player = (Player_801138D8 *)&Player_work;

    switch (work->step) {
    case 0:
        if (((s32 (*)(void *))func_80042238)(player)) {
            player->mode = 3;
            player->step = 0;
            player->timer = 0x30;
            player->action = 0;
            work->step++;
        }
        break;
    case 2:
        ((void (*)(void))func_80113C50)();
        work->step++;
        break;
    case 3:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            work->sequence = 2;
            work->frame = 0;
            work->timer = D_8011C8C0[work->sequence][0];
            work->step++;
        }
        break;
    case 1:
    case 4:
        ((void (*)(void *))func_80113A30)(work);
        if (work->frame == 4) {
            work->step++;
        }
        break;
    case 5:
        ((void (*)(void *))func_80042314)(player);
        player->flags |= 2;
        ((void (*)(s32))Sce_flag_off)(0x60D);
        work->sequence = 1;
        work->frame = 0;
        work->timer = D_8011C8C0[work->sequence][0];
        work->mode = 1;
        break;
    }
}

#include "stage_st03_panel.h"
extern u8 D_8011C910[];
extern St03PanelRect D_8011C810[];

/* Plays one step of a panel animation script. */
void func_80113A30(u8 *actor) {
    St03PanelRect rect;
    St03Panel panel;
    u8 *step;

    step = D_8011C8C0[*(s8 *)(actor + 0xC)] + *(s8 *)(actor + 0xD) * 2;
    if (step[0] == 0) {
        return;
    }
    func_8002DC84(&panel, *(void **)(actor + 0x20), 0, D_8011C910[actor[3]]);
    if (--*(s8 *)(actor + 0xE) == 0) {
        step += 2;
        actor[0xD]++;
        if (step[0] == 0xFF) {
            actor[0xD] = 0;
            step = D_8011C8C0[*(s8 *)(actor + 0xC)];
        } else if (step[0] == 0) {
            return;
        }
        actor[0xE] = D_8011C8C0[*(s8 *)(actor + 0xC)][0];
    }
    func_8002DD1C(&rect, panel.data, 0);
    rect.b0 = D_8011C810[((s8 *)step)[1]].b0;
    rect.b1 = D_8011C810[((s8 *)step)[1]].b1;
    rect.b2 = D_8011C810[((s8 *)step)[1]].b2;
    rect.b3 = D_8011C810[((s8 *)step)[1]].b3;
    rect.b4 = D_8011C810[((s8 *)step)[1]].b4;
    rect.b5 = D_8011C810[((s8 *)step)[1]].b5;
    rect.b6 = D_8011C810[((s8 *)step)[1]].b6;
    rect.b7 = D_8011C810[((s8 *)step)[1]].b7;
    func_8002DE04(panel.data, 0, &rect);
}

extern u8 D_800C1B88;
u8 func_80113CF8(void);
void Sce_flag_on(s32);
void func_80063BC8(s32, s32, s32, s32);

/* Picks which event message to show and records the first visit. */
void func_80113C50(void) {
    if (func_80113CF8()) {
        if (!Sce_flag_test(0x235)) {
            func_80063BC8(0, 2, 0, 1);
            Sce_flag_on(0x7E5);
            Sce_flag_on(0x7E6);
            Sce_flag_on(0x7E7);
            Sce_flag_on(0x235);
            Sce_flag_on(0x212);
            D_800C1B88 = 0;
        } else {
            func_80063BC8(0, 2, 0, 2);
        }
    } else {
        func_80063BC8(0, 2, 0, 0x22);
    }
}

extern s8 D_800C1B60;
s32 func_8003B2D4(s32, s32);

/* Reports whether the story has reached the point that unlocks this event. */
u8 func_80113CF8(void) {
    if (D_800C1B60 == 0x13) {
        goto none;
    }
    if (Sce_flag_test(0x214)) {
        return 0;
    }
    if (!Sce_flag_test(0x52)) {
        return 0;
    }
    if (!Sce_flag_test(0x522) || func_8003B2D4(6, 0xFC) != 3) {
    none:
        return 0;
    }
    return func_8003B2D4(6, 0x120) == 3;
}

void func_80113D7C(u8 *work) {
    D_8011CA5C[work[0x8]](work);
}

extern u8 D_8011C915[];
extern u8 D_8011C94F[];
extern u8 D_8011C989[];
extern u8 D_8011C9C3[];
extern u8 D_8011C9FD[];

/* Loads both resources and resets the five animation tracks. */
void func_80113DB8(u8 *actor) {
    if ((*(u8 **)(actor + 0x1C) = func_8003AC24(0x130000)) == 0
        || (*(u8 **)(actor + 0x20) = func_8003AC24(0x130200)) == 0) {
        Close_EVE_WORK(actor);
        return;
    }
    actor[0xD] = 0;
    actor[0x10] = 0;
    actor[0xF] = 0;
    actor[0xE] = 0;
    actor[0xC] = 0;
    actor[0x11] = D_8011C915[0];
    actor[0x12] = D_8011C94F[actor[0xD] * 2];
    actor[0x13] = D_8011C989[actor[0xE] * 2];
    actor[0x14] = D_8011C9C3[actor[0xF] * 2];
    actor[0x15] = D_8011C9FD[actor[0x10] * 2];
    actor[8]++;
}

#include "stage_st03_track.h"
extern St03TrackStep D_8011C914[][29];
extern u8 D_8011CA38[][4];
extern u8 D_8011CA39[][4];
extern u8 D_8011CA3A[][4];
extern u8 D_8011CA3B[][4];
extern u8 D_8011CA4C[];
extern u8 D_8011CA54[];
void func_8002DC84(St03TrackWork *, void *, s32, s32);
void func_8002DD1C(u8 *, void *, s32);
void func_8002DE04(void *, s32, u8 *);

/* Advances the five texture animation tracks. */
void func_80113EA4(u8 *actor) {
    u8 rect[8];
    St03TrackWork work;
    u8 *track;
    s16 i;

    for (i = 0; i < 5; i++) {
        track = actor + i;
        if (--track[0x11] == 0) {
            if (D_8011C914[i][++track[0xC]].frame == 0xFF) {
                track[0xC] = 0;
            }
            track[0x11] = D_8011C914[i][track[0xC]].time;
            func_8002DC84(&work, *(void **)(actor + D_8011CA54[i] * 4 + 0x1C), 0, 2);
            func_8002DD1C(rect, work.data, D_8011CA4C[i]);
            rect[0] = D_8011CA38[i][0] + (D_8011C914[i][track[0xC]].frame << 6);
            rect[2] = D_8011CA39[i][0] + (D_8011C914[i][track[0xC]].frame << 6);
            rect[4] = D_8011CA3A[i][0] + (D_8011C914[i][track[0xC]].frame << 6);
            rect[6] = D_8011CA3B[i][0] + (D_8011C914[i][track[0xC]].frame << 6);
            func_8002DE04(work.data, D_8011CA4C[i], rect);
        }
    }
}

void func_801140BC(u8 *work) {
    D_8011CA64[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80113188", func_801140F8);
s32 Sce_flag_test(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80114104(void *arg0) {
    if (Sce_flag_test(0x60C) != 0) {
        M2C_FIELD(arg0, s8 *, 8) = 2;
        M2C_FIELD(arg0, s8 *, 9) = 0;
    }
}

s32 MojiTaskExec();
extern s32 D_8008CE04;
extern s32 D_8008CE3C;
s32 Sound_call();
s32 func_80043340();
s32 func_8003A13C();

typedef struct {
    u8 state;
    u8 pad01[7];
    u8 routine;
    u8 step;
    u8 pad0A[2];
    s32 phase;
    u8 pad10[0x97];
    s8 animEnd;
    u8 padA8[8];
    s16 item;
    u8 padB2[0xD2];
    s32 talkTo;
    u8 pad188[0x2C0];
    u8 pose;
} Player_80114140;

/* Item event: poses the player, shows two messages in turn, then puts the player back in control and clears flag 0x60C. */
void func_80114140(void *arg) {
    u8 *actor = arg;
    Player_80114140 *player = (Player_80114140 *)&Player_work;

    switch (actor[9]) {
    case 0:
        if (((s32 (*)(void *))func_80042238)(player)) {
            player->routine = 3;
            player->step = 0;
            player->phase = 0;
            actor[9]++;
        }
        break;
    case 1:
        player->pose = 0x30;
        actor[9]++;
        break;
    case 2:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            player->pose = 0x36;
            ((void (*)(s32, s32, s32))MojiTaskExec)(0, *(s32 *)&D_8008CE04, -1);
            ((void (*)(s32, s32, s32))Sound_call)(0x13F, 0, 0);
            actor[9]++;
        }
        break;
    case 3:
        if (player->animEnd < 0) {
            ((void (*)(s32, s32))func_80043340)(player->item, 0);
            actor[9]++;
        }
        break;
    case 4:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            ((void (*)(s32, s32, s32))MojiTaskExec)(0, *(s32 *)&D_8008CE3C, -1);
            player->pose = 0x35;
            actor[9]++;
        }
        break;
    case 5:
        if (!(*(s32 *)&Moji_flag & 0x8000000) && player->animEnd < 0) {
            actor[9]++;
        }
        break;
    case 6:
        if (((s32 (*)())func_8003A13C)() == 0) {
            ((void (*)(void *))func_80042314)((void *)&Player_work);
            player->talkTo = 0;
            player->state |= 2;
            actor[8] = 1;
            actor[9] = 0;
            ((void (*)(s32))Sce_flag_off)(0x60C);
        }
        break;
    }
}


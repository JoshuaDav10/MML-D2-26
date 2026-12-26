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

INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80113188", func_801132AC);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80113188", func_801132B4);

void func_801132BC(u8 *work) {
    D_8011748C[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80113188", func_801132F8);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80113188", func_801133AC);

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

INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80113188", func_8011379C);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80113188", func_801137E4);
s32 Sce_flag_test(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80113894(void *arg0) {
    if (Sce_flag_test(0x60D) != 0) {
        M2C_FIELD(arg0, s8 *, 9) = 0;
        M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80113188", func_801138D8);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80113188", func_80113A30);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80113188", func_80113C50);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80113188", func_80113CF8);

void func_80113D7C(u8 *work) {
    D_8011CA5C[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80113188", func_80113DB8);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80113188", func_80113EA4);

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

INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80113188", func_80114140);

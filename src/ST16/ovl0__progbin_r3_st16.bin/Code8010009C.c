#include "common.h"
#include "stage_face_track.h"
#include "stage_face_anim.h"
#include "stage_sequence_work.h"
#include "stage_palette_anim.h"

typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  x4;       /* 0x04 - event step */
} EVE_WORK;

void func_8001DDE4(s32);

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_80103BAC[])(u8 *);
extern void (*D_80103C5C[])(u8 *);
extern void (*D_80103F88[])(u8 *);

extern u8 D_801033D0[];
extern u8 D_80103470[];
extern u8 D_8010348C[];
extern u8 D_80103490[];
extern u8 D_801034AC[];
extern u8 D_801034C0[];
extern u8 D_800B5320;

/* Points the scene system's scratchpad slots at this stage's tables. */
void func_8010009C(void) {
    *(u8 **)0x1F800058 = D_801033D0;
    *(u8 **)0x1F80005C = D_80103470;
    *(u8 **)0x1F800060 = D_8010348C;
    *(u8 **)0x1F800064 = D_80103490;
    *(u8 **)0x1F800068 = D_801034AC;
    *(u8 **)0x1F80006C = D_801034C0;
    D_800B5320 = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_8010010C);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80100270);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80100280);

void func_801002D4(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DDE4(49);
        evp->x4++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80100320);

void func_80100328(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DDE4(50);
        evp->x4++;
    }
}

extern s16 D_800C3564;
extern s16 D_800C3562;
extern s16 D_800C3560;
extern s16 D_800C356A;
extern s8 D_800C356C;
extern u8 D_800C356D;
extern u8 D_800C356E;
extern u8 D_800C356F;
extern u8 D_800C3570;
extern u8 D_800C3571;

/* Requests sound sequence `index` of bank 16 and resets the playback state. */
void func_80100374(u8 index) {
    D_800C356C = -1;
    D_800C356E = 16;
    D_800C356F = index;
    D_800C3564 = 0;
    D_800C3562 = 0;
    D_800C3560 = 0;
    D_800C356A = 0;
    D_800C356D = 0;
    D_800C3571 = 0xFF;
    D_800C3570 = 0xFF;
}

INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801003D8);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80100424);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80100498);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801004D0);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80100560);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801005E4);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80100668);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801006A8);

extern s16 D_800C3564;
extern s16 D_800C3562;
extern s16 D_800C3560;
extern s16 D_800C356A;
extern s8 D_800C356C;
extern u8 D_800C356D;
extern u8 D_800C356E;
extern u8 D_800C356F;
extern u8 D_800C3570;
extern u8 D_800C3571;

/* Requests sound sequence `index` of bank 10 and resets the playback state. */
void func_80100970(u8 index) {
    D_800C356C = -1;
    D_800C356E = 10;
    D_800C356F = index;
    D_800C3564 = 0;
    D_800C3562 = 0;
    D_800C3560 = 0;
    D_800C356A = 0;
    D_800C356D = 0;
    D_800C3571 = 0xFF;
    D_800C3570 = 0xFF;
}

INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801009D4);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80100A08);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80100A74);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80100A7C);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80100B24);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80100BDC);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80100C44);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80100C84);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80100F60);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80100F68);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801010CC);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801010D4);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801011B4);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80101210);

void func_80101264(u8 *work) {
    D_80103BAC[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801012A0);

extern s32 D_80103B8C[];

void func_801014A4(s32 unused, s8 *entry, s32 index) {
    entry[0xE] = 0;
    entry[0xC] = 0;
    entry[0xD] = -1;
    *(s32 *)(entry + 4) = D_80103B8C[index];
}

extern s32 D_80103B9C[];

void func_801014CC(s32 unused, s8 *entry, s32 index) {
    entry[0x11] = 0;
    entry[0xF] = 0;
    entry[0x10] = -1;
    *(s32 *)(entry + 8) = D_80103B9C[index];
}

s32 func_8002D404(s32, s32, s32, s32);
void func_8002D320(void *, s32, s32);

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_801014F4(u8 *actor, FaceAnim *face) {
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
                      func_8002D404(face->track[0].frame, 0x33, 0x37, 5));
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
                      func_8002D404(face->track[1].frame, 0x33, 0x37, 5));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_8010163C);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801016B0);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80101770);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80101790);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801017F4);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801017FC);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80101804);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80101B20);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80101B88);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80101C4C);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80101CE0);

void func_80101CE8(u8 *work) {
    D_80103C5C[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80101D24);

extern s32 D_80103C3C[];

void func_80101F34(s32 unused, s8 *entry, s32 index) {
    entry[0xE] = 0;
    entry[0xC] = 0;
    entry[0xD] = -1;
    *(s32 *)(entry + 4) = D_80103C3C[index];
}

extern s32 D_80103C4C[];

void func_80101F5C(s32 unused, s8 *entry, s32 index) {
    entry[0x11] = 0;
    entry[0xF] = 0;
    entry[0x10] = -1;
    *(s32 *)(entry + 8) = D_80103C4C[index];
}

extern s32 D_80103C44[];

void func_80101F84(s32 unused, s8 *entry, s32 index) {
    entry[0xE] = 0;
    entry[0xC] = 0;
    entry[0xD] = -1;
    *(s32 *)(entry + 4) = D_80103C44[index];
}

extern s32 D_80103C54[];

void func_80101FAC(s32 unused, s8 *entry, s32 index) {
    entry[0x11] = 0;
    entry[0xF] = 0;
    entry[0x10] = -1;
    *(s32 *)(entry + 8) = D_80103C54[index];
}

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_80101FD4(u8 *actor, FaceAnim *face) {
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
                      func_8002D404(face->track[0].frame, 0x33, 0x37, 5));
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
                      func_8002D404(face->track[1].frame, 0x33, 0x37, 5));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_8010211C);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80102190);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_8010223C);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_8010225C);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801022C0);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80102404);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_8010244C);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801024B8);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801026CC);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80102730);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80102788);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801028C8);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_8010291C);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_8010299C);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801029E4);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801029F8);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80102BEC);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80102C50);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80102C58);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80102C98);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80102CF4);

void func_80102D80(u8 *work) {
    D_80103F88[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80102DBC);

s32 func_801030B4(PaletteAnim *anim);
void func_80102EC0(SequenceWork *work);
void Close_EVE_WORK(void *work);

/* Advances the timer. When the delay has passed and func_801030B4 reports the
 * end, closes the work. The per-frame update runs either way. */
void func_80102E58(SequenceWork *work) {
    work->timer++;
    if (work->timer > work->delay && func_801030B4(work)) {
        Close_EVE_WORK(work);
    }
    func_80102EC0(work);
}

INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80102EC0);

extern u16 D_800AD168[];

/* Advance a palette animation to its next step. Returns -1 once it has ended. */
s32 func_801030B4(PaletteAnim *anim) {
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


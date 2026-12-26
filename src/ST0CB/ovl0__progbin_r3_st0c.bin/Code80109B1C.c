#include "common.h"
#include "stage_effect_init.h"
#include "auto_draft.h"

/* Split from Code80100BB0.c. Jump tables are aligned to 8 bytes from the
 * start of each original source file, and the tables on either side of
 * this point are aligned differently. The original boundary lies after
 * func_80105CA8 and no later than func_80109B1C. */

extern void (*D_8010D82C[])(void);
extern void (*D_8010D808[])(void);
extern void (*D_8010D81C[])(void);

typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  x4;       /* 0x04 - "already fired" latch, set to 0xFF */
} EVE_WORK;

/* Views of the actor struct used by the ST0C step/sweep handlers. Kept as
 * separate typedefs (rather than merged into WORK/ACTOR_WORK) because only the
 * OFFSETS matter and separate views cannot shift each other's fields. */
typedef struct SWEEP_WORK {
    u8  pad0[0x9];
    u8  x9;                      /* 0x009 routine */
    u8  padA[0xC - 0xA];
    s16 xC;                      /* 0x00C */
    u8  padE[0x22 - 0xE];
    u8  x22;                     /* 0x022 */
    u8  pad23[0x38 - 0x23];
    s16 x38;                     /* 0x038 */
    s16 x3A;                     /* 0x03A */
} SWEEP_WORK;
s16 x;
s16 y;
s16 z;
s16 unk6;
u16     x16;
s8      routine_0;
s16 x0;
s16 x4;
s16 x6;
s16 x8;
s16 xC;
s16 xE;
void func_800318D8(void);
void func_80031988(void);

INCLUDE_ASM("config/overlay/splat.us.ST0CB/../../../asm/ST0CB/ovl0__progbin_r3_st0c.bin/nonmatchings/Code80109B1C", func_80109B1C);

INCLUDE_ASM("config/overlay/splat.us.ST0CB/../../../asm/ST0CB/ovl0__progbin_r3_st0c.bin/nonmatchings/Code80109B1C", func_80109F28);

INCLUDE_ASM("config/overlay/splat.us.ST0CB/../../../asm/ST0CB/ovl0__progbin_r3_st0c.bin/nonmatchings/Code80109B1C", func_8010A048);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010A0B4(void *arg0) {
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

INCLUDE_ASM("config/overlay/splat.us.ST0CB/../../../asm/ST0CB/ovl0__progbin_r3_st0c.bin/nonmatchings/Code80109B1C", func_8010A15C);

INCLUDE_ASM("config/overlay/splat.us.ST0CB/../../../asm/ST0CB/ovl0__progbin_r3_st0c.bin/nonmatchings/Code80109B1C", func_8010A2A4);

INCLUDE_ASM("config/overlay/splat.us.ST0CB/../../../asm/ST0CB/ovl0__progbin_r3_st0c.bin/nonmatchings/Code80109B1C", func_8010A35C);

INCLUDE_ASM("config/overlay/splat.us.ST0CB/../../../asm/ST0CB/ovl0__progbin_r3_st0c.bin/nonmatchings/Code80109B1C", func_8010A4B4);

void func_8010A570(void) {
    func_800318D8();
}

M2C_UNK func_80051BAC(void *);
extern s32 (*D_8010D7D0[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010A590(void *arg0) {
    D_8010D7D0[M2C_FIELD(arg0, u8 *, 8)]();
    func_80051BAC(arg0);
}

INCLUDE_ASM("config/overlay/splat.us.ST0CB/../../../asm/ST0CB/ovl0__progbin_r3_st0c.bin/nonmatchings/Code80109B1C", func_8010A5E0);

INCLUDE_ASM("config/overlay/splat.us.ST0CB/../../../asm/ST0CB/ovl0__progbin_r3_st0c.bin/nonmatchings/Code80109B1C", func_8010A9E8);

INCLUDE_ASM("config/overlay/splat.us.ST0CB/../../../asm/ST0CB/ovl0__progbin_r3_st0c.bin/nonmatchings/Code80109B1C", func_8010AB60);

INCLUDE_ASM("config/overlay/splat.us.ST0CB/../../../asm/ST0CB/ovl0__progbin_r3_st0c.bin/nonmatchings/Code80109B1C", func_8010ACA4);

INCLUDE_ASM("config/overlay/splat.us.ST0CB/../../../asm/ST0CB/ovl0__progbin_r3_st0c.bin/nonmatchings/Code80109B1C", func_8010ADA4);

INCLUDE_ASM("config/overlay/splat.us.ST0CB/../../../asm/ST0CB/ovl0__progbin_r3_st0c.bin/nonmatchings/Code80109B1C", func_8010AE10);

INCLUDE_ASM("config/overlay/splat.us.ST0CB/../../../asm/ST0CB/ovl0__progbin_r3_st0c.bin/nonmatchings/Code80109B1C", func_8010AF34);

void func_8010B008(void) {
    func_80031988();
}

void func_8010B028(u8 *o) {
    D_8010D808[o[0x8]]();
}

void func_8010B064(StageEffect *effect) {
    initStageEffect(effect);
}

/* Fades and grows the effect until its counter runs out, then closes it. */
void func_8010B2F4(StageEffect *effect) {
    if (--effect->xA.bytes.high == 0) {
        ((void (*)(void *))func_80031988)(effect);
    } else {
        effect->color += 0xFFDFDFE0;
        effect->x24 += 8;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0CB/../../../asm/ST0CB/ovl0__progbin_r3_st0c.bin/nonmatchings/Code80109B1C", func_8010B358);

/* Shrinks and fades the effect, and closes it once its size reaches zero. */
void func_8010B43C(StageEffect *effect) {
    s16 size = effect->x24;

    if (size <= 0) {
        ((void (*)(void *))func_80031988)(effect);
    } else {
        effect->x24 = size - 8;
        effect->color -= effect->x26;
    }
}

/* Fades and resizes the effect until its counter runs out, then closes it. */
void func_8010B490(StageEffect *effect) {
    if (effect->x9 == 0) {
        ((void (*)(void *))func_80031988)(effect);
    } else {
        effect->color += 0xFFF5F5F6;
        effect->x24 += effect->variant;
        effect->x9--;
    }
}

void func_8010B500(EVE_WORK *evp) {
}

void func_8010B508(SWEEP_WORK *work) {
    work->x38 += 2;
    work->x3A -= 1;
    if (work->x3A == -0x64) {
        work->x9++;
    }
}

void func_8010B54C(EVE_WORK *evp) {
}

void func_8010B554(SWEEP_WORK *work) {
    work->x38 -= 2;
    if (++work->x3A == 0) {
        work->x9 = 0;
    }
}

void func_8010B580(u8 *o) {
    D_8010D81C[o[0x9]]();
}

void func_8010B5BC(EVE_WORK *evp) {
}

void func_8010B5C4(SWEEP_WORK *work) {
    work->x38 -= 2;
    work->x3A += 1;
    if (work->x3A == 0x64) {
        work->x9++;
    }
}

void func_8010B608(EVE_WORK *evp) {
}

void func_8010B610(SWEEP_WORK *work) {
    work->x38 += 2;
    work->x3A -= 1;
    if (work->x38 == 0) {
        work->x9 = 0;
    }
}

void func_8010B640(u8 *o) {
    D_8010D82C[o[0x9]]();
}

void func_8010B67C(EVE_WORK *evp) {
}

void func_8010B684(SWEEP_WORK *work) {
    work->xC += 0x11;
}

/* Runs the setup step first and the update step afterwards. */
void func_8010B698(u8 *work) {
    if (work[0x9] == 0) {
        func_8010B67C(work);
    } else {
        func_8010B684(work);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0CB/../../../asm/ST0CB/ovl0__progbin_r3_st0c.bin/nonmatchings/Code80109B1C", func_8010B6D8);

extern s32 (*D_8010D848[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010B7EC(void *arg0) {
    D_8010D848[M2C_FIELD(arg0, u8 *, 8)]();
    M2C_FIELD(arg0, s32 *, 0x48) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST0CB/../../../asm/ST0CB/ovl0__progbin_r3_st0c.bin/nonmatchings/Code80109B1C", func_8010B838);

INCLUDE_ASM("config/overlay/splat.us.ST0CB/../../../asm/ST0CB/ovl0__progbin_r3_st0c.bin/nonmatchings/Code80109B1C", func_8010BAE8);

INCLUDE_ASM("config/overlay/splat.us.ST0CB/../../../asm/ST0CB/ovl0__progbin_r3_st0c.bin/nonmatchings/Code80109B1C", func_8010BBD4);

/* PARKED: the C form needs a symbol reference (lui %hi + lhu %lo folded) to
 * reproduce the target's 7 words, but ST0C ovl0's linker inputs do not define
 * System_timer (0x1F800002) -- the original baked the address in as a literal,
 * so splat never added it to undefined_syms_auto. A raw-address deref builds the
 * address in a register instead and costs a word (8 vs 7). Needs a symbol added
 * to this chunk's linker inputs; not worth destabilising the build for one fn. */

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010BE64(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0x22) = (s8) ((*(u16 *)0x1F800002 * 8) & 0x60);
}


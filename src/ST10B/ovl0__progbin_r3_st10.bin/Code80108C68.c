#include "common.h"
#include "stage_effect_init.h"

/* Split from Code801002EC.c. Jump tables are aligned to 8 bytes from the
 * start of each original source file, and the tables on either side of
 * this point are aligned differently. The original boundary lies after
 * func_801059CC and no later than func_80108C68. */

typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  x4;       /* 0x04 - "already fired" latch, set to 0xFF */
} EVE_WORK;
typedef struct PosXYZ {
    s16 x;
    s16 y;
    s16 z;
    s16 unk6;
} PosXYZ;
typedef struct WORK {
    u8      pad0[0xA];
    u8      xA;                  /* 0x00A routine/step byte */
    u8      padB[0xE - 0xB];
    u8      xE;                  /* 0x00E swing amplitude (units of 8) */
    u8      padF[0x14 - 0xF];
    PosXYZ  pos;                 /* 0x014 */
    s32     posFxX;              /* 0x01C 16.16 fixed-point position */
    s32     posFxY;              /* 0x020 */
    s32     posFxZ;              /* 0x024 */
    u8      pad28[0x46 - 0x28];
    s16     x46;                 /* 0x046 */
    s16     x48;                 /* 0x048 */
    u8      pad4A[0x56 - 0x4A];
    s16     angle;               /* 0x056 */
    u8      pad58[0x64 - 0x58];
    s16     targetAngle;         /* 0x064 */
    u8      pad66[0xA7 - 0x66];
    s8      xA7;                 /* 0x0A7 signed state flag */
    u8      padA8[0x328 - 0xA8];
    s16     x328;                /* 0x328 stepped/clamped angle output */
    u8      pad32A[0x350 - 0x32A];
    s16     x350;                /* 0x350 countdown timer / turn rate */
    s16     homeAngle;           /* 0x352 */
    PosXYZ  homePos;             /* 0x354 */
    s16     x35C;                /* 0x35C direction flag */
    s16     x35E;                /* 0x35E swing counter */
    s16     x360;                /* 0x360 */
    s16     x362;                /* 0x362 second direction flag */
    s16     x364;                /* 0x364 */
    s16     x366;                /* 0x366 swing limit / target step */
} WORK;
typedef struct ENEMY_WORK {
    u8      pad0[0x8];
    u8      routine;             /* 0x008 */
    u8      pad9[0xB - 0x9];
    u8      step;                /* 0x00B */
    s8      timer;               /* 0x00C frame counter */
    u8      padD[0x38 - 0xD];
    u8      name[0x8];           /* 0x038 identifier block (passed by address) */
    u8      pad40[0x46 - 0x40];
    s16     unk46;               /* 0x046 */
    u8      pad48[0x54 - 0x48];
    s16     speed;               /* 0x054 clamped to 0x400 */
    s16     angle;               /* 0x056 facing (12-bit) */
    u8      pad58[0x66 - 0x58];
    s16     targetAngle;         /* 0x066 */
} ENEMY_WORK;
typedef struct BOSS_WORK {
    u8      pad0[0x8];
    u8      routine;             /* 0x008 top-level state */
    u8      step;                /* 0x009 sub-state */
    u8      phase;               /* 0x00A intro/spawn phase counter */
    u8      padB[0x14 - 0xB];
    s16     pos[4];              /* 0x014 position (passed by address) */
    u8      pad1C[0x46 - 0x1C];
    s16     pitch;               /* 0x046 */
    u8      pad48[0x56 - 0x48];
    s16     angle;               /* 0x056 facing (12-bit) */
    u8      pad58[0x66 - 0x58];
    s16     targetPitch;         /* 0x066 */
    u8      pad68[0xAC - 0x68];
    u8      flags;               /* 0x0AC */
    u8      padAD[0x348 - 0xAD];
    u16     timer;               /* 0x348 frame counter (u16: andi+sltiu) */
    s16     targetAngle;         /* 0x34A */
    s16     wobble;              /* 0x34C odd 1..0x7F */
} BOSS_WORK;
typedef struct EFFECT_REQ {
    u8      x0;                  /* 0x000 effect kind */
    u8      pad1;
    u8      x2;                  /* 0x002 sub-kind / flags */
    u8      x3;                  /* 0x003 parameter */
    u8      pad4[0x1C - 0x4];
    s16     x1C;                 /* 0x01C X */
    s16     x1E;                 /* 0x01E Y (-1 = use default) */
    s16     x20;                 /* 0x020 Z */
    u8      pad22[0x38 - 0x22];
    PosXYZ  pos;                 /* 0x038 */
} EFFECT_REQ;
s32  Sce_flag_test(s32 id);
extern void (*D_8011489C[])(u8 *);
extern void (*D_801148E8[])(u8 *);
extern void (*D_80114920[])(u8 *);
extern void (*D_8011494C[])(u8 *);
extern void (*D_80114964[])(u8 *);
extern void (*D_80114A80[])(u8 *);
extern s32  rand(void);
extern s32  func_80048C60(void *);
extern u8   D_800B51C4[];

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_80108C68);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_80108FC4);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_80109074);

void func_8010924C(BOSS_WORK *work) {
    work->routine = 1;
    work->step = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010925C);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_80109488);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_801096CC);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_80109748);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_80109800);

void func_8010988C(BOSS_WORK *work, s32 enable) {
    if (enable) {
        work->timer++;
        if (work->timer >= 0x3D) {
            work->timer = 0;
            /* Flat, left-to-right, constant in the MIDDLE (see LESSONS). */
            work->targetAngle = (work->angle + 0x7D0 + (rand() & 0x3F)) & 0xFFF;
            /* Must come LAST: placed first, the `li 0x14` is delay-slot-safe and
             * gets stolen into the guarding bnez, costing a word. */
            work->step = 0x14;
        }
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_801098FC);

void func_80109A6C(u8 *work) {
    D_8011489C[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_80109AA8);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_80109E50);

void func_8010A2C8(EVE_WORK *evp) {
}

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010A2D0);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010A2F4);

void func_8010A324(EVE_WORK *evp) {
}

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010A32C);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010A380);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010A3A0);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010A3C0);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010A468);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010A518);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010A584);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010A664);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010A700);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010A8C4);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010AB2C);

void func_8010AB98(WORK *work, EFFECT_REQ *req) {
    req->x0 = 7;
    req->x2 = 0x80;
    req->x3 = 0x42;
    req->pos = work->pos;
}

void func_8010ABD8(WORK *work, EFFECT_REQ *req) {
    req->x0 = 3;
    req->x2 = 0x83;
    req->x3 = 0;
    /* Field order (x1C then x1E) is load-bearing even though the target STORES
     * x1E first -- the scheduler does that swap; source order decides which
     * register the lhu gets. See LESSONS. */
    req->x1C = work->pos.x;
    req->x1E = -1;
    req->x20 = work->pos.z;
}

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010AC08);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010ACA4);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010AD74);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010AE98);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010AF4C);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010AF9C);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010B3A4);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010B51C);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010B660);

void func_8010B760(u8 *work) {
    D_801148E8[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010B79C);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010BA54);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010BAC0);

void func_8010BBE8(ENEMY_WORK *work) {
    if (func_80048C60(work->name) == func_80048C60(D_800B51C4)) {
        if (!Sce_flag_test(0x7B1)) {
            work->routine++;
            work->step = 0;
        }
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010BC54);

void func_8010BD78(EVE_WORK *evp) {
}

void func_8010BD80(EVE_WORK *evp) {
}

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010BD88);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010BE48);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010BFA4);

void func_8010C05C(u8 *work) {
    D_80114920[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010C098);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010C1E8);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010C4F0);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010CA70);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010CABC);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010CB24);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010CBD0);

void func_8010CC10(u8 *work) {
    D_8011494C[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010CC4C);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010CCFC);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010CDCC);

void func_8010CE48(u8 *work) {
    D_80114964[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010CE84);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010CF28);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010D108);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010D2AC);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010D384);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010D410);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010D608);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010D690);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010D758);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010D818);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010D8BC);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010D8FC);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010DAE8);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010DB64);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010DBD0);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010DC1C);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010DECC);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010DFB8);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010E248);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010E264);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010E2D0);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010E3C8);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010E504);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010E628);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010E768);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010E890);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010E940);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010EA6C);

void func_8010EB28(u8 *work) {
    D_80114A80[work[0x8]](work);
}

void func_8010EB64(StageEffect *effect) {
    initStageEffect(effect);
}

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010EDF4);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010EE58);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010EF3C);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010EF90);

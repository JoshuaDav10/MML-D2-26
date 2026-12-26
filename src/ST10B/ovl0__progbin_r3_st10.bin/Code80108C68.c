#include "common.h"
#include "stage_effect_init.h"
#include "stage_hazard.h"
#include "stage_actor_update.h"
#include "stage_falling_part.h"
#include "stage_treasure_event.h"
#include "stage_talk_update.h"
#include "auto_draft.h"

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

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010A2D0(s32 arg0) {
    Sound_call2(0x144, arg0 + 0x14);
}

M2C_UNK Sound_call2(M2C_UNK, void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010A2F4(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xC) = 0xA;
    Sound_call2(0x141, arg0 + 0x14);
}

void func_8010A324(EVE_WORK *evp) {
}

M2C_UNK Sound_call2(M2C_UNK, void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010A32C(void *arg0) {
    s8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s8 *, 0xC);
    if (temp_v1 != 0) {
        if (temp_v1 == 1) {
            Sound_call2(0x142, arg0 + 0x14);
        }
        M2C_FIELD(arg0, s8 *, 0xC) = (s8) ((u8) M2C_FIELD(arg0, s8 *, 0xC) - 1);
    }
}

M2C_UNK func_8010A518();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010A380(void) {
    func_8010A518();
}

M2C_UNK func_8010A518();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010A3A0(void) {
    func_8010A518();
}

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010A3C0);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010A468);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010A518);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010A584);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010A664);

extern u8 D_801148A8[], D_801148B4[];
s32 func_80049C24(void *);
void func_800341BC(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);

/* Choose the look, size, strength and lifetime of a hazard from its options. */
void func_8010A700(Hazard *hazard) {
    hazard->flags |= 0x22;
    hazard->spin = 0;
    if (!(hazard->options & 1)) {
        hazard->u = 0x40;
        hazard->v = 0x80;
        if (!(hazard->options & 0x10)) {
            hazard->color = 0x2C808080;
        } else {
            hazard->color = 0x2C6060C0;
        }
        hazard->texture = 0x3D08000E;
    } else {
        if (!(hazard->options & 8)) {
            hazard->u = D_801148A8[0];
            hazard->v = D_801148A8[1];
        } else {
            hazard->u = D_801148B4[0];
            hazard->v = D_801148B4[1];
        }
        hazard->color = 0x2C808080;
        hazard->texture = 0x3D48000E;
    }
    hazard->drawX = hazard->pos.x;
    hazard->drawY = hazard->pos.y;
    hazard->drawZ = hazard->pos.z;
    if (!(hazard->options & 2)) {
        hazard->radius = 0x20;
        if (!(hazard->options & 0x10)) {
            hazard->power = 4;
        } else {
            hazard->power = 0x20;
        }
    } else {
        hazard->radius = 0x10;
        hazard->power = 8;
    }
    if (hazard->options & 0x20) {
        hazard->lifetime = 75;
    } else {
        hazard->lifetime = 240;
    }
    hazard->x10 = 0;
    hazard->x78 = 0;
    hazard->hit = 0;
    func_800341BC(&hazard->pos, hazard->radius, 0, 0xA000, hazard->x1, &hazard->hit,
                  hazard->power | 0x8000000, 0, 0x80);
    if (func_80049C24(hazard)) {
        hazard->routine = 2;
    } else {
        hazard->routine++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010A8C4);

EFFECT_REQ *func_80031618(void);
void func_800318D8(void *work);
void func_8010AB98(WORK *work, EFFECT_REQ *spawned);
void func_8010ABD8(WORK *work, EFFECT_REQ *spawned);

/* Spawns one object, set up by the kind in the low bit of 0x0F, then closes. */
void func_8010AB2C(u8 *work) {
    EFFECT_REQ *spawned = func_80031618();

    if (spawned != 0) {
        if (work[0xF] & 1) {
            func_8010AB98((WORK *)work, spawned);
        } else {
            func_8010ABD8((WORK *)work, spawned);
        }
    }
    work[0] = 0;
    func_800318D8(work);
}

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

M2C_UNK func_80051BAC(void *);
extern s32 (*D_801148E0[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010AF4C(void *arg0) {
    D_801148E0[M2C_FIELD(arg0, u8 *, 8)]();
    func_80051BAC(arg0);
}

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010AF9C);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010B3A4);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010B51C);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010B660);

void func_8010B760(u8 *work) {
    D_801148E8[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010B79C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010BA54(void *arg0) {
    s32 temp_s0;

    temp_s0 = func_80048C60(arg0 + 0x38);
    if ((temp_s0 == func_80048C60(D_800B51C4)) && (Sce_flag_test(0x7B1) != 0)) {
        M2C_FIELD(arg0, s8 *, 0xB) = 0x18;
        M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
    }
}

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

s32 func_80031EF0(void *, s32, M2C_UNK, void *, s32, s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_8010CA70(void *arg0, void *arg1) {
    return func_80031EF0(arg0 + 0x38, ((M2C_FIELD(arg0, u8 *, 3) << 0xA) - 0x400) & 0xC00, 0x1FF, arg1 + 0x14, (s32) M2C_FIELD(arg1, s16 *, 0x56), 0x1FF) & 0xFF;
}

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

M2C_UNK Sound_call2(M2C_UNK, void *);
M2C_UNK func_8010D2AC(void *);
s32 func_8010D608(void *);
extern s32 D_800B5334;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010CE84(void *arg0) {
    s32 temp_v1;

    if (D_800B5334 == arg0) {
        M2C_FIELD(arg0, s8 *, 9) = 1;
        M2C_FIELD(arg0, s8 *, 0xA) = 0;
        return;
    }
    temp_v1 = M2C_FIELD(arg0, s32 *, 0x48);
    if (temp_v1 & 0x20000000) {
        if (func_8010D608(arg0) & 0xFF) {
            M2C_FIELD(arg0, s8 *, 9) = 2;
            return;
        }
        func_8010D2AC(arg0);
        Sound_call2(0x13D, arg0 + 0x38);
        return;
    }
    if (temp_v1 < 0) {
        M2C_FIELD(arg0, s8 *, 9) = 0;
        M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010CF28);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010D108);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010D2AC);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010D384);

extern s16 D_8011497C[];
void func_8002F9C4(s32, s32);
void func_80031A4C(void *);
void func_8007BAC8(s32, void *);
void func_8007BE08(s32, void *);
void RotMatrixY(s32, void *);
void func_8010D690(FallingPart *);

/* Drop a part from above. While it falls it wobbles, and when it lands it
 * hands control back to its owner and goes away. */
void func_8010D410(FallingPart *part) {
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
            func_8010D690(owner);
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
            func_8007BE08(D_8011497C[owner->count & 7], part->matrix);
            RotMatrixY(((s8 *)part)[0xF] << 6, part->matrix);
            owner->count++;
        }
        break;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010D608);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010D690);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010D758);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010D818);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D8BC(void *arg0) {
    if (D_800B5334 == arg0) {
        M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
    }
    if (M2C_FIELD(arg0, s32 *, 0x48) < 0) {
        M2C_FIELD(arg0, u8 *, 8) = 3U;
    }
}

s32 func_80042238(void *);
void func_80042314(void *);
s32 func_80063BC8(void *, s32, s32, s32);
void func_8005C150(s32, s32, s32, s32);
void Sce_flag_on(s32);
s32 func_8010DB64(TreasureEvent *);

/* Hold the player, hand over what the object contains (or say that it is
 * empty) and release the player when the message closes. */
void func_8010D8FC(TreasureEvent *event) {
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
        if ((u8)func_8010DB64(event)) {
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

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010DAE8);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010DB64);

extern s32 (*D_801149A8[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010DBD0(void *arg0) {
    D_801149A8[M2C_FIELD(arg0, u8 *, 8)]();
    M2C_FIELD(arg0, s32 *, 0x48) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010DC1C);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010DECC);

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010DFB8);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E248(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0x22) = (s8) ((*(u16 *)0x1F800002 * 8) & 0x60);
}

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

void func_80031988(void *work);

/* Fades and grows the effect until its counter runs out, then closes it. */
void func_8010EDF4(StageEffect *effect) {
    if (--effect->xA.bytes.high == 0) {
        func_80031988(effect);
    } else {
        effect->color += 0xFFDFDFE0;
        effect->x24 += 8;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST10B/../../../asm/ST10B/ovl0__progbin_r3_st10.bin/nonmatchings/Code80108C68", func_8010EE58);

/* Shrinks and fades the effect, and closes it once its size reaches zero. */
void func_8010EF3C(StageEffect *effect) {
    s16 size = effect->x24;

    if (size <= 0) {
        func_80031988(effect);
    } else {
        effect->x24 = size - 8;
        effect->color -= effect->x26;
    }
}

/* Fades and resizes the effect until its counter runs out, then closes it. */
void func_8010EF90(StageEffect *effect) {
    if (effect->x9 == 0) {
        func_80031988(effect);
    } else {
        effect->color += 0xFFF5F5F6;
        effect->x24 += effect->variant;
        effect->x9--;
    }
}


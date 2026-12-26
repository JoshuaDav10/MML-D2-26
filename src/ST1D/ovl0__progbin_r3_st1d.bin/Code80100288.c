#include "common.h"
#include "stage_effect_init.h"
#include "stage_hazard.h"
#include "stage_actor_update.h"
#include "stage_projectile.h"
#include "stage_sequence_work.h"
#include "stage_palette_anim.h"
#include "auto_draft.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_80114A80[])(u8 *);
extern void (*D_80114D14[])(u8 *);
extern void (*D_80114D68[])(u8 *);
extern void (*D_80114EA8[])(u8 *);
extern void (*D_80114F08[])(u8 *);
extern void (*D_80114F24[])(u8 *);
extern void (*D_801152A0[])(u8 *);
extern void (*D_8011557C[])(u8 *);
extern void (*D_80115584[])(u8 *);
extern void (*D_8011558C[])(u8 *);

extern u8 D_801140A4[];
extern u8 D_80114244[];
extern u8 D_801142A4[];
extern u8 D_801142CC[];
extern u8 D_8011430C[];
extern u8 D_80114394[];
extern u8 D_800B5320;

/* Points the scene system's scratchpad slots at this stage's tables. */
void func_80100288(void) {
    *(u8 **)0x1F800058 = D_801140A4;
    *(u8 **)0x1F80005C = D_80114244;
    *(u8 **)0x1F800060 = D_801142A4;
    *(u8 **)0x1F800064 = D_801142CC;
    *(u8 **)0x1F800068 = D_8011430C;
    *(u8 **)0x1F80006C = D_80114394;
    D_800B5320 = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_801002F8);
extern s32 D_800989FC;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100460(void) {
    D_800989FC = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80100470);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_801004C4);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80100554);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_801005E4);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80100674);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010067C);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80100684);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010068C);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80100720);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80100920);
M2C_UNK func_8003187C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100E38(void) {
    func_8003187C();
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80100E58);

void func_80100FE0(u8 *work) {
    D_80114A80[work[0xb]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010101C);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80101904);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80101DFC);
M2C_UNK Sound_call2(M2C_UNK, void *);
void *func_80036294(u8);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101F08(void *arg0) {
    u8 temp_a0;
    void *temp_v0;

    temp_a0 = M2C_FIELD(arg0, u8 *, 0x43A);
    if (temp_a0 == 0xFF) {
        if (M2C_FIELD(arg0, u8 *, 0xA6) & 4) {
            Sound_call2(0x1C4, arg0 + 0x14);
        }
        if (M2C_FIELD(arg0, u8 *, 0xA6) & 1) {
            M2C_FIELD(arg0, u8 *, 0xC) = (u8) (M2C_FIELD(arg0, u8 *, 0xC) & 0xFD);
        }
        if (M2C_FIELD(arg0, s8 *, 0xA7) == -1) {
            M2C_FIELD(arg0, s8 *, 0xAC) = 6;
            M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
            func_800322A8(arg0, 6, 0);
        }
    } else if ((M2C_FIELD(arg0, s8 *, 0xE) == temp_a0) || (M2C_FIELD(arg0, s8 *, 0xD) == temp_a0)) {
        temp_v0 = func_80036294(temp_a0);
        if (M2C_FIELD(temp_v0, u8 *, 0xA6) & 4) {
            Sound_call2(0x1C4, temp_v0 + 0x14);
        }
        if (M2C_FIELD(temp_v0, u8 *, 0xA6) & 1) {
            M2C_FIELD(temp_v0, u8 *, 0xE) = (u8) (M2C_FIELD(temp_v0, u8 *, 0xE) & 0xFD);
        }
        if (M2C_FIELD(temp_v0, s8 *, 0xA7) == -1) {
            M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
            M2C_FIELD(temp_v0, u8 *, 0xE) = (u8) ((M2C_FIELD(temp_v0, u8 *, 0xE) & 0xF7) | 0x10);
        }
    } else {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80102070);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010253C);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80102614);
void *func_80036294(u8);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801027AC(void *arg0) {
    u8 temp_a0;

    if (M2C_FIELD(arg0, u8 *, 0x43A) == 0xFF) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 7;
        M2C_FIELD(arg0, u8 *, 0xC) = (u8) (M2C_FIELD(arg0, u8 *, 0xC) | 2);
        func_800322A8(arg0, 7, 0);
        M2C_FIELD(arg0, u8 *, 0xB) = 3U;
    } else {
        M2C_FIELD(arg0, s8 *, 0xAC) = 2;
        func_800322A8(arg0, 2, 0);
        temp_a0 = M2C_FIELD(arg0, u8 *, 0x43A);
        if ((M2C_FIELD(arg0, s8 *, 0xE) == temp_a0) || (M2C_FIELD(arg0, s8 *, 0xD) == temp_a0)) {
            M2C_FIELD(func_80036294(temp_a0), s8 *, 0xE) = 0x42;
        }
    }
    M2C_FIELD(arg0, u8 *, 0xB) = (u8) (M2C_FIELD(arg0, u8 *, 0xB) + 1);
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80102864);
extern s32 (*D_80114AA8[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801029F4(void *arg0) {
    if (M2C_FIELD(arg0, s16 *, 0x430) >= 0x5A) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 4;
        func_800322A8(arg0, 4, 0);
        M2C_FIELD(arg0, u8 *, 0xB) = (u8) (M2C_FIELD(arg0, u8 *, 0xB) + 1);
        return;
    }
    D_80114AA8[M2C_FIELD(arg0, u8 *, 9)](arg0);
    M2C_FIELD(arg0, s16 *, 0x430) = (s16) ((u16) M2C_FIELD(arg0, s16 *, 0x430) + 1);
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80102A84);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102B08(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA7) == -1) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 2;
        func_800322A8(arg0, 2, 0);
        M2C_FIELD(arg0, s8 *, 0xB) = 1;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80102B54);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80102D5C);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80102E10);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80102EC0);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80102F24);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010329C);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_801033E4);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_801036B0);
M2C_UNK func_80031824();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103870(void *arg0) {
    func_80031824();
    func_80031988(M2C_FIELD(arg0, void **, 0x36C));
    func_80031988(M2C_FIELD(arg0, void **, 0x370));
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_801038B0);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80103920);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80103D6C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103FB4(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        M2C_FIELD(arg0, u8 *, 0xA) = 1U;
        M2C_FIELD(arg0, s8 *, 0xAC) = 0;
        M2C_FIELD(arg0, s16 *, 0x330) = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80103FD8);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_801040F8);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80104180);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_801043B8);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_801045F0);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010478C);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80104974);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80104B20);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80104C7C);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80105060);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_801052A0);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80105318);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80105580);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80105724);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80105914);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80105B78);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80105B98);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80105CC8);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80105DF4);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80105FB0);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_801062D4);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80106560);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80106868);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80106968);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80106BA0);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80106E6C);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80107110);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_801072C0);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010738C);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_801074C4);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80107788);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80107AF0);
M2C_UNK func_801083E4();
extern s32 (*D_80114C88[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80107EB8(UpdateActor *arg0) {
    s16 temp_v0;

    if (M2C_FIELD(arg0, u16 *, 0x328) & 2) {
        func_801083E4();
    }
    D_80114C88[arg0->step](arg0);
    temp_v0 = M2C_FIELD(arg0, s16 *, 0x332);
    if (temp_v0 != 0) {
        M2C_FIELD(arg0, s16 *, 0x332) = (s16) (temp_v0 - 1);
    }
    if (!(M2C_FIELD(arg0, u16 *, 0x328) & 8)) {
        func_80051B68(arg0, 3, -1, 0);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80107F58);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80107FE4(u8 *arg0) {
    s16 temp_v0;

    M2C_FIELD(arg0, s16 *, 0x330) = 0;
    M2C_FIELD(arg0, u16 *, 0x36E) = (u16) ((M2C_FIELD(arg0, u16 *, 0x36E) + 0x40) & 0xFFF);
    temp_v0 = func_80048E6C(arg0);
    M2C_FIELD(arg0, s16 *, 0x16) = temp_v0;
    M2C_FIELD(arg0, s32 *, 0x20) = (s32) (temp_v0 << 0x10);
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010802C);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_801081D0);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_801083E4);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80108498);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80108670);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80108808);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010911C);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010913C);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_801091F8);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_801092E4);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010944C(void *arg0) {
    s16 temp_v1;
    s16 temp_v1_2;
    s16 var_v0;

    if (M2C_FIELD(arg0, s8 *, 0xE) == 0) {
        temp_v1 = M2C_FIELD(arg0, s16 *, 0x56);
        if (temp_v1 != ((M2C_FIELD(arg0, s16 *, 0x380) - 0x400) & 0xFFF)) {
            var_v0 = temp_v1 - 0x40;
            goto block_6;
        }
        goto block_4;
    }
    temp_v1_2 = M2C_FIELD(arg0, s16 *, 0x56);
    if (temp_v1_2 == ((M2C_FIELD(arg0, s16 *, 0x380) + 0x400) & 0xFFF)) {
block_4:
        M2C_FIELD(arg0, s8 *, 0xA) = 2;
        M2C_FIELD(arg0, s8 *, 0x385) = 5;
    } else {
        var_v0 = temp_v1_2 + 0x40;
block_6:
        M2C_FIELD(arg0, s16 *, 0x56) = var_v0;
    }
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) ((u16) M2C_FIELD(arg0, s16 *, 0x56) & 0xFFF);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801094D4(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0x385) - 1;
    M2C_FIELD(arg0, u8 *, 0x385) = temp_v0;
    if ((temp_v0 << 0x18) == 0) {
        M2C_FIELD(arg0, s16 *, 0x44) = 0x50;
        M2C_FIELD(arg0, u8 *, 0x385) = 0x78U;
        M2C_FIELD(arg0, s8 *, 0xA) = 0;
        M2C_FIELD(arg0, s8 *, 0xAC) = 1;
        M2C_FIELD(arg0, u8 *, 0xCA) = (u8) (M2C_FIELD(arg0, u8 *, 0xCA) & 0xFE);
        func_800322A8(arg0, 1, 0);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80109538);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80109590(void *arg0) {
    s8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, s8 *, 0x385);
    if (temp_v0 == 0) {
        M2C_FIELD(arg0, s8 *, 0xA) = 1;
        return;
    }
    M2C_FIELD(arg0, s8 *, 0x385) = (s8) (temp_v0 - 1);
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_801095C0);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010965C);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80109768);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80109878(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xAC) = 0;
    func_800322A8(arg0, 0, 0);
    M2C_FIELD(arg0, s8 *, 0x385) = 0xA;
    M2C_FIELD(arg0, s8 *, 0x1DE) = 0x5A;
    M2C_FIELD(arg0, s8 *, 0xA) = 1;
    M2C_FIELD(arg0, s8 *, 0x387) = 1;
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_801098C8);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80109990);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80109B00);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80109BF4(void *arg0) {
    s8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, s8 *, 0x385);
    if (temp_v0 != 0) {
        M2C_FIELD(arg0, s8 *, 0x385) = (s8) (temp_v0 - 1);
        return;
    }
    M2C_FIELD(arg0, s8 *, 9) = 0;
    M2C_FIELD(arg0, s16 *, 0x44) = 0x50;
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80109C28);

void func_80109D7C(u8 *work) {
    D_80114D14[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80109DB8);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80109E60(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA6) == 2) {
        M2C_FIELD(arg0, s8 *, 0xA) = 2;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80109E7C(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0x395) = (u8) (M2C_FIELD(arg0, u8 *, 0x395) + 8);
    if (M2C_FIELD(arg0, s8 *, 0xA6) == 1) {
        M2C_FIELD(arg0, s8 *, 0xA) = 3;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80109EA4(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0x395) - 8;
    M2C_FIELD(arg0, u8 *, 0x395) = temp_v0;
    if ((u32) (temp_v0 & 0xFF) < 0x21U) {
        M2C_FIELD(arg0, s8 *, 0xA) = 4;
        M2C_FIELD(arg0, u8 *, 0xCA) = (u8) (M2C_FIELD(arg0, u8 *, 0xCA) & 0xFD);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80109EDC);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80109F78);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010A040);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010A12C);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010A238);
M2C_UNK Sound_call2(M2C_UNK, void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010A41C(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA6) == 1) {
        M2C_FIELD(arg0, s16 *, 0x46) = -0x200;
        M2C_FIELD(arg0, s8 *, 0xA) = 1;
        M2C_FIELD(arg0, s8 *, 0x74) = 1;
        Sound_call2(0x15F, arg0 + 0x14);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010A464);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010A500(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA7) == -1) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 1;
        func_800322A8(arg0, 1, 0);
        M2C_FIELD(arg0, s16 *, 0x44) = 0x50;
        M2C_FIELD(arg0, s8 *, 9) = 0;
        M2C_FIELD(arg0, s8 *, 0xA) = 0;
        M2C_FIELD(arg0, s8 *, 0xF) = 0;
        M2C_FIELD(arg0, s8 *, 0x385) = 0x78;
        M2C_FIELD(arg0, s8 *, 0x384) = 0;
        M2C_FIELD(arg0, u8 *, 0xCA) = (u8) (M2C_FIELD(arg0, u8 *, 0xCA) & 0xFC);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010A570);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010A844);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010A8CC);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010A9CC);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010AA80(void *arg0) {
    func_8010944C(arg0);
    M2C_FIELD(arg0, s8 *, 0x387) = 1;
    M2C_FIELD(arg0, s8 *, 0x64) = 0x10;
    M2C_FIELD(arg0, s8 *, 0x65) = 0x10;
    M2C_FIELD(arg0, s8 *, 0x66) = 0x10;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010AAC0(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xAC) = 2;
    func_800322A8(arg0, 2, 0);
    M2C_FIELD(arg0, s8 *, 0xA) = 3;
    M2C_FIELD(arg0, s16 *, 0x44) = 0x1E0;
    M2C_FIELD(arg0, s16 *, 0x382) = 0x10;
    M2C_FIELD(arg0, s8 *, 0x387) = 0xF;
    M2C_FIELD(arg0, s8 *, 0x64) = 0x10;
    M2C_FIELD(arg0, s8 *, 0x65) = 0x10;
    M2C_FIELD(arg0, s8 *, 0x66) = 0x10;
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010AB28);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010ABE0);
s32 func_8004B414(UpdateActor *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010AC80(UpdateActor *arg0) {
    s32 temp_v0;

    func_80032488(arg0);
    M2C_FIELD(arg0, s32 *, 0xC4) = func_8004B414(arg0);
    temp_v0 = func_80048E6C(&arg0->flags);
    if ((temp_v0 - arg0->prevPos.y) >= 0x10) {
        arg0->step = 5;
        arg0->padA[0] = 0;
        arg0->action = 6;
        func_800322A8(arg0, 6, 0);
        return;
    }
    arg0->pos.y = (s16) temp_v0;
    arg0->fixed.y = temp_v0 << 0x10;
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010AD08);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010ADCC);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010AF10);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010B5B4);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010B5D4);

void func_8010B6BC(u8 *work) {
    D_80114D68[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010B6F8);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010B75C(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA7) == -1) {
        M2C_FIELD(arg0, s8 *, 0xA) = 0;
        M2C_FIELD(arg0, s8 *, 9) = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010B77C);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010B8D0);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010B988);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010BAEC);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010BE74);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010BE94);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010C024);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010C070);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010C55C);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010C5EC);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010C684);
extern M2C_UNK D_800B51C4;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010C718(void *arg0) {
    s16 temp_v0;

    temp_v0 = func_80031BEC(arg0 + 0x14, &D_800B51C4, M2C_FIELD(arg0, u16 *, 0x56) & 0xFFF, 0x20);
    M2C_FIELD(arg0, u16 *, 0x56) = (u16) ((M2C_FIELD(arg0, u16 *, 0x56) + temp_v0) & 0xFFF);
    if (M2C_FIELD(arg0, u8 *, 0x3B4) & 0x10) {
        M2C_FIELD(arg0, s8 *, 9) = 2;
        M2C_FIELD(arg0, s8 *, 0xB) = 0;
        M2C_FIELD(arg0, s16 *, 0x1D8) = 0;
        M2C_FIELD(arg0, u8 *, 0x3B4) = (u8) (M2C_FIELD(arg0, u8 *, 0x3B4) | 0x20);
        return;
    }
    if ((temp_v0 << 0x10) == 0) {
        M2C_FIELD(arg0, s8 *, 9) = 0;
        M2C_FIELD(arg0, s8 *, 0xA) = 0;
        M2C_FIELD(arg0, s16 *, 0x1D8) = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010C7B0(void *arg0) {
    if ((M2C_FIELD(arg0, s8 *, 0xA7) == -1) || (M2C_FIELD(arg0, u8 *, 0xA) == 1)) {
        M2C_FIELD(arg0, u8 *, 0xA) = 1U;
        M2C_FIELD(arg0, u8 *, 0x3B4) = (u8) (M2C_FIELD(arg0, u8 *, 0x3B4) & 0xFB);
        if (M2C_FIELD(arg0, u8 *, 0xAD) != 1) {
            M2C_FIELD(arg0, u8 *, 0xAC) = 1U;
            M2C_FIELD(arg0, u8 *, 0xAD) = 1U;
            func_800322A8(arg0, (s32) M2C_FIELD(arg0, u8 *, 0xAC), 0);
        }
        M2C_FIELD(arg0, s8 *, 9) = 2;
        M2C_FIELD(arg0, s8 *, 0xB) = 0;
        M2C_FIELD(arg0, s16 *, 0x1D8) = 0;
        M2C_FIELD(arg0, u8 *, 0x3B4) = (u8) (M2C_FIELD(arg0, u8 *, 0x3B4) | 0x20);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010C84C);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010C9AC);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010CD64);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010CDE4);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010CF78);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010D084);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010D0A4);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010D27C);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010D424);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010DD38);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010DD58);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010DE14);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010DF00);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E068(void *arg0) {
    s16 temp_v1;
    s16 temp_v1_2;
    s16 var_v0;

    if (M2C_FIELD(arg0, s8 *, 0xE) == 0) {
        temp_v1 = M2C_FIELD(arg0, s16 *, 0x56);
        if (temp_v1 != ((M2C_FIELD(arg0, s16 *, 0x380) - 0x400) & 0xFFF)) {
            var_v0 = temp_v1 - 0x40;
            goto block_6;
        }
        goto block_4;
    }
    temp_v1_2 = M2C_FIELD(arg0, s16 *, 0x56);
    if (temp_v1_2 == ((M2C_FIELD(arg0, s16 *, 0x380) + 0x400) & 0xFFF)) {
block_4:
        M2C_FIELD(arg0, s8 *, 0xA) = 2;
        M2C_FIELD(arg0, s8 *, 0x385) = 5;
    } else {
        var_v0 = temp_v1_2 + 0x40;
block_6:
        M2C_FIELD(arg0, s16 *, 0x56) = var_v0;
    }
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) ((u16) M2C_FIELD(arg0, s16 *, 0x56) & 0xFFF);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E0F0(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0x385) - 1;
    M2C_FIELD(arg0, u8 *, 0x385) = temp_v0;
    if ((temp_v0 << 0x18) == 0) {
        M2C_FIELD(arg0, s16 *, 0x44) = 0x80;
        M2C_FIELD(arg0, u8 *, 0x385) = 0x78U;
        M2C_FIELD(arg0, s8 *, 0xA) = 0;
        M2C_FIELD(arg0, s8 *, 0xAC) = 1;
        M2C_FIELD(arg0, u8 *, 0xCA) = (u8) (M2C_FIELD(arg0, u8 *, 0xCA) & 0xFE);
        func_800322A8(arg0, 1, 0);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010E154);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E1AC(void *arg0) {
    s8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, s8 *, 0x385);
    if (temp_v0 == 0) {
        M2C_FIELD(arg0, s8 *, 0xA) = 1;
        return;
    }
    M2C_FIELD(arg0, s8 *, 0x385) = (s8) (temp_v0 - 1);
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010E1DC);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010E278);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010E384);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E494(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xAC) = 0;
    func_800322A8(arg0, 0, 0);
    M2C_FIELD(arg0, s8 *, 0x385) = 0xA;
    M2C_FIELD(arg0, s8 *, 0x1DE) = 0x5A;
    M2C_FIELD(arg0, s8 *, 0xA) = 1;
    M2C_FIELD(arg0, s8 *, 0x387) = 1;
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010E4E4);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010E5AC);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010E710);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E804(void *arg0) {
    s8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, s8 *, 0x385);
    if (temp_v0 != 0) {
        M2C_FIELD(arg0, s8 *, 0x385) = (s8) (temp_v0 - 1);
        return;
    }
    M2C_FIELD(arg0, s8 *, 9) = 0;
    M2C_FIELD(arg0, s16 *, 0x44) = 0x80;
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010E838);

void func_8010E98C(u8 *work) {
    D_80114EA8[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010E9C8);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010EA70(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA6) == 2) {
        M2C_FIELD(arg0, s8 *, 0xA) = 2;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010EA8C(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0x395) = (u8) (M2C_FIELD(arg0, u8 *, 0x395) + 8);
    if (M2C_FIELD(arg0, s8 *, 0xA6) == 1) {
        M2C_FIELD(arg0, s8 *, 0xA) = 3;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010EAB4(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0x395) - 8;
    M2C_FIELD(arg0, u8 *, 0x395) = temp_v0;
    if ((u32) (temp_v0 & 0xFF) < 0x21U) {
        M2C_FIELD(arg0, s8 *, 0xA) = 4;
        M2C_FIELD(arg0, u8 *, 0xCA) = (u8) (M2C_FIELD(arg0, u8 *, 0xCA) & 0xFD);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010EAEC);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010EB88);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010EC50);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010ED3C);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010EE48);
M2C_UNK Sound_call2(M2C_UNK, void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F02C(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA6) == 1) {
        M2C_FIELD(arg0, s16 *, 0x46) = -0x300;
        M2C_FIELD(arg0, s8 *, 0xA) = 1;
        M2C_FIELD(arg0, s8 *, 0x74) = 1;
        Sound_call2(0x15F, arg0 + 0x14);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010F074);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F110(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA7) == -1) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 1;
        func_800322A8(arg0, 1, 0);
        M2C_FIELD(arg0, s16 *, 0x44) = 0x80;
        M2C_FIELD(arg0, s8 *, 9) = 0;
        M2C_FIELD(arg0, s8 *, 0xA) = 0;
        M2C_FIELD(arg0, s8 *, 0xF) = 0;
        M2C_FIELD(arg0, s8 *, 0x385) = 0x78;
        M2C_FIELD(arg0, s8 *, 0x384) = 0;
        M2C_FIELD(arg0, u8 *, 0xCA) = (u8) (M2C_FIELD(arg0, u8 *, 0xCA) & 0xFC);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010F180);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010F454);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010F4DC);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010F5DC);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F690(void *arg0) {
    func_8010E068(arg0);
    M2C_FIELD(arg0, s8 *, 0x387) = 1;
    M2C_FIELD(arg0, s8 *, 0x64) = 0x10;
    M2C_FIELD(arg0, s8 *, 0x65) = 0x10;
    M2C_FIELD(arg0, s8 *, 0x66) = 0x10;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F6D0(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xAC) = 2;
    func_800322A8(arg0, 2, 0);
    M2C_FIELD(arg0, s8 *, 0xA) = 3;
    M2C_FIELD(arg0, s16 *, 0x44) = 0x2d0;
    M2C_FIELD(arg0, s16 *, 0x382) = 0x10;
    M2C_FIELD(arg0, s8 *, 0x387) = 0xF;
    M2C_FIELD(arg0, s8 *, 0x64) = 0x10;
    M2C_FIELD(arg0, s8 *, 0x65) = 0x10;
    M2C_FIELD(arg0, s8 *, 0x66) = 0x10;
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010F738);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010F7F0);
s32 func_8004B414(UpdateActor *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F890(UpdateActor *arg0) {
    s32 temp_v0;

    func_80032488(arg0);
    M2C_FIELD(arg0, s32 *, 0xC4) = func_8004B414(arg0);
    temp_v0 = func_80048E6C(&arg0->flags);
    if ((temp_v0 - arg0->prevPos.y) >= 0x10) {
        arg0->step = 5;
        arg0->padA[0] = 0;
        arg0->action = 6;
        func_800322A8(arg0, 6, 0);
        return;
    }
    arg0->pos.y = (s16) temp_v0;
    arg0->fixed.y = temp_v0 << 0x10;
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010F918);

extern u8 D_80114EE4[], D_80114EF0[];
s32 func_80049C24(void *);
void func_800341BC(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);

/* Choose the look, size, strength and lifetime of a hazard from its options. */
void func_8010F9B4(Hazard *hazard) {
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
            hazard->u = D_80114EE4[0];
            hazard->v = D_80114EE4[1];
        } else {
            hazard->u = D_80114EF0[0];
            hazard->v = D_80114EF0[1];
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

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010FB78);

void *func_80031618(void);
void func_800318D8(void *work);
void func_8010FE4C(u8 *work, u8 *spawned);
void func_8010FE8C(u8 *work, u8 *spawned);

/* Spawns one object, set up by the kind in the low bit of 0x0F, then closes. */
void func_8010FDE0(u8 *work) {
    u8 *spawned = func_80031618();

    if (spawned != 0) {
        if (work[0xF] & 1) {
            func_8010FE4C(work, spawned);
        } else {
            func_8010FE8C(work, spawned);
        }
    }
    work[0] = 0;
    func_800318D8(work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010FE4C);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010FE8C);

void func_8010FEBC(u8 *work) {
    D_80114F08[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8010FEF8);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_801101C4);

extern u8 D_80114F1C[];
void func_8002FEA4(void *, s32, s32, s32);

/* Move a shot, animate it, leave a trail and check whether it hit something. */
void func_80110420(Projectile *shot) {
    TrailEffect *trail;
    s32 frame;
    u8 next;

    shot->prevFixed = shot->fixed;
    shot->prevPos = shot->pos;
    if (--shot->lifetime == 0) {
        func_800318D8(shot);
    } else {
        frame = shot->frame;
        next = frame == 6 ? 0 : frame + 2;
        shot->frame = next;
        shot->u = D_80114F1C[shot->frame];
        shot->v = D_80114F1C[shot->frame + 1];
        shot->spin = (shot->spin + 8) & 0x3F;
        func_8002FEA4(shot, shot->speedX, shot->speedY, shot->speedZ);
        if (shot->trailTimer == 0 || --shot->trailTimer == 0) {
            trail = func_80031618();
            if (trail) {
                trail->flags = 1;
                trail->type = 15;
                trail->kind = 4;
                trail->variant = 0;
                trail->x = shot->trailX;
                trail->y = shot->trailY;
                trail->z = shot->trailZ;
                shot->trailTimer = 2;
            }
        }
        shot->trailX = shot->pos.x;
        shot->trailY = shot->pos.y;
        shot->trailZ = shot->pos.z;
    }
    if (func_80049C24(shot) || (shot->hit & 0x2000000)) {
        shot->routine = 4;
        shot->u = 0;
        shot->v = 0x40;
    } else if (shot->flags & 1) {
        func_800341BC(&shot->pos, shot->radius + 0x10, 0, 0xA000, shot->x1, &shot->hit,
                      shot->power | 0x8000000, 0, 0x80);
    }
    shot->hit = 0;
}

extern u8 D_80114F1C[];

/* Move a shot, animate it, leave a trail and check whether it hit something. */
void func_80110638(Projectile *shot) {
    TrailEffect *trail;
    s32 frame;
    u8 next;

    shot->prevFixed = shot->fixed;
    shot->prevPos = shot->pos;
    if (--shot->lifetime == 0) {
        func_800318D8(shot);
    } else {
        frame = shot->frame;
        next = frame == 6 ? 0 : frame + 2;
        shot->frame = next;
        shot->u = D_80114F1C[shot->frame];
        shot->v = D_80114F1C[shot->frame + 1];
        shot->spin = (shot->spin + 8) & 0x3F;
        func_8002FEA4(shot, shot->speedX, shot->speedY, shot->speedZ);
        if (shot->trailTimer == 0 || --shot->trailTimer == 0) {
            trail = func_80031618();
            if (trail) {
                trail->flags = 1;
                trail->type = 15;
                trail->kind = 4;
                trail->variant = 0;
                trail->x = shot->trailX;
                trail->y = shot->trailY;
                trail->z = shot->trailZ;
                shot->trailTimer = 2;
            }
        }
        shot->trailX = shot->pos.x;
        shot->trailY = shot->pos.y;
        shot->trailZ = shot->pos.z;
    }
    if (func_80049C24(shot) || (shot->hit & 0x2000000)) {
        shot->routine = 4;
        shot->u = 0;
        shot->v = 0x40;
    } else if (shot->flags & 1) {
        func_800341BC(&shot->pos, shot->radius + 0x10, 0, 0xA000, shot->x1, &shot->hit,
                      shot->power | 0x8000000, 0, 0x80);
    }
    shot->hit = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80110850);

void func_80110870(u8 *work) {
    D_80114F24[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_801108AC);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_801109A4);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80110E64);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80111300);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_801113A4);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8011174C);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80111830);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_801118E0);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80111AF0);
s32 Sce_flag_test(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80111BA8(void *arg0) {
    if (Sce_flag_test(0x5F) != 0) {
        M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80111BEC);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80111C1C);
M2C_UNK func_80031A4C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80111D4C(void) {
    func_80031A4C();
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80111D6C);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80111D78);

void func_80112258(u8 *work) {
    D_801152A0[work[0x8]](work);
}

void func_80112294(StageEffect *effect) {
    initStageEffect(effect);
}

void func_80031988(void *work);

/* Fades and grows the effect until its counter runs out, then closes it. */
void func_80112524(StageEffect *effect) {
    if (--effect->xA.bytes.high == 0) {
        func_80031988(effect);
    } else {
        effect->color += 0xFFDFDFE0;
        effect->x24 += 8;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80112588);

/* Shrinks and fades the effect, and closes it once its size reaches zero. */
void func_8011266C(StageEffect *effect) {
    s16 size = effect->x24;

    if (size <= 0) {
        func_80031988(effect);
    } else {
        effect->x24 = size - 8;
        effect->color -= effect->x26;
    }
}

/* Fades and resizes the effect until its counter runs out, then closes it. */
void func_801126C0(StageEffect *effect) {
    if (effect->x9 == 0) {
        func_80031988(effect);
    } else {
        effect->color += 0xFFF5F5F6;
        effect->x24 += effect->variant;
        effect->x9--;
    }
}

void func_80112730(u8 *work) {
    D_8011557C[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8011276C);

s32 func_80112A64(PaletteAnim *anim);
void func_80112870(SequenceWork *work);
void Close_EVE_WORK(void *work);

/* Advances the timer. When the delay has passed and func_80112A64 reports the
 * end, closes the work. The per-frame update runs either way. */
void func_80112808(SequenceWork *work) {
    work->timer++;
    if (work->timer > work->delay && func_80112A64(work)) {
        Close_EVE_WORK(work);
    }
    func_80112870(work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80112870);

extern u16 D_800AD168[];

/* Advance a palette animation to its next step. Returns -1 once it has ended. */
s32 func_80112A64(PaletteAnim *anim) {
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

void func_80112B18(u8 *work) {
    D_80115584[work[0x8]](work);
}

void func_80112B54(u8 *work) {
    D_8011558C[work[0x3]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80112B90);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80112BB0);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80112D3C);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80112ED0);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80112F64);

extern void (*D_801155C4[])(UpdateActor *);

/* Save the previous pose, run the handler for this kind of actor and draw its shadow. */
void func_80112FD0(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_801155C4[actor->pad3[0]](actor);
    if (actor->flags & 2) {
        func_8002C8CC(actor, 12, 0x200, 0);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_8011309C);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80113238);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80113670);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80113788);
M2C_UNK func_80113BB0();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801138E8(void *arg0) {
    s32 temp_v1;
    u8 temp_v0;
    u8 temp_v0_2;

    temp_v0 = M2C_FIELD(arg0, u8 *, 9);
    temp_v1 = temp_v0 & 0xFF;
    switch (temp_v1) {                              /* irregular */
    case 0:
        M2C_FIELD(arg0, u8 *, 9) = (u8) (temp_v0 + 1);
        /* fallthrough */
    case 1:
        temp_v0_2 = M2C_FIELD(arg0, u8 *, 0xA) - 1;
        M2C_FIELD(arg0, u8 *, 0xA) = temp_v0_2;
        if (!(temp_v0_2 & 0xFF)) {
            M2C_FIELD(arg0, s8 *, 8) = 3;
            M2C_FIELD(arg0, u8 *, 9) = 0U;
        }
        break;
    }
    func_80113BB0();
}

INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80113958);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80113A34);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80113AAC);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80113ACC);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80113B18);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80113BB0);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80113C18);
INCLUDE_ASM("config/overlay/splat.us.ST1D/../../../asm/ST1D/ovl0__progbin_r3_st1d.bin/nonmatchings/Code80100288", func_80113CF8);

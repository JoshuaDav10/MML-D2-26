#include "common.h"
#include "stage_effect_init.h"
#include "stage_actor_update.h"
#include "stage_script_state.h"
#include "stage_thrown_object.h"
#include "stage_sequence_work.h"
#include "stage_palette_anim.h"
#include "auto_draft.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_8011C440[])(u8 *);
extern void (*D_8011C47C[])(u8 *);
extern void (*D_8011C48C[])(u8 *);
extern void (*D_8011C498[])(u8 *);
extern void (*D_8011C4A8[])(u8 *);
extern void (*D_8011C4C4[])(u8 *);
extern void (*D_8011C6F4[])(u8 *);
extern void (*D_8011C70C[])(u8 *);
extern void (*D_8011C7C4[])(u8 *);
extern void (*D_8011C7E4[])(u8 *);
extern void (*D_8011C7F0[])(u8 *);
extern void (*D_8011C88C[])(u8 *);
extern void (*D_8011CA10[])(u8 *);
extern void (*D_8011CA28[])(u8 *);
extern void (*D_8011CA34[])(u8 *);
extern void (*D_8011CA48[])(u8 *);
extern void (*D_8011CA58[])(u8 *);
extern void (*D_8011CA68[])(u8 *);
extern void (*D_8011CA70[])(u8 *);
extern void (*D_8011CA78[])(u8 *);
extern void (*D_8011CA8C[])(u8 *);
extern void (*D_8011CAA0[])(u8 *);
extern void (*D_8011CAB8[])(u8 *);
extern void (*D_8011CAC0[])(u8 *);
extern void (*D_8011CB18[])(u8 *);
extern void (*D_8011CCE4[])(u8 *);
extern void (*D_8011CD2C[])(u8 *);
extern void (*D_8011CD54[])(u8 *);
extern void (*D_8011CE60[])(u8 *);
extern void (*D_8011CE74[])(u8 *);
extern void (*D_8011CF48[])(u8 *);
extern void (*D_8011D21C[])(u8 *);

extern u8 D_8011A4D0[];
extern u8 D_8011A5B0[];
extern u8 D_8011A5D4[];
extern u8 D_8011A604[];
extern u8 D_8011A644[];
extern u8 D_8011A6CC[];

/* Points the scene system's scratchpad slots at this stage's tables. */
void func_80100324(void) {
    *(u8 **)0x1F800058 = D_8011A4D0;
    *(u8 **)0x1F80005C = D_8011A5B0;
    *(u8 **)0x1F800060 = D_8011A5D4;
    *(u8 **)0x1F800064 = D_8011A604;
    *(u8 **)0x1F800068 = D_8011A644;
    *(u8 **)0x1F80006C = D_8011A6CC;
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010038C);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80100598);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80100614);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80100738);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801007F0);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010086C(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x1E) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 9) = 2;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xA) = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010089C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801008A4(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 9) = 0;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xA) = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801008D4(void *arg0) {
    void *temp_a1;

    temp_a1 = M2C_FIELD(arg0, void **, 0x24);
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(temp_a1, s8 *, 9) = 2;
        M2C_FIELD(temp_a1, s32 *, 0x20) = 0xFEF00000;
        M2C_FIELD(temp_a1, s8 *, 0xA) = 0;
        M2C_FIELD(temp_a1, s32 *, 0x1C) = 0;
        M2C_FIELD(temp_a1, s32 *, 0x24) = 0x0D590000;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x14) {
        M2C_FIELD(temp_a1, s8 *, 0xA) = 0;
        M2C_FIELD(temp_a1, s8 *, 9) = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80100920);
extern s8 D_800A2D0B;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801009B0(void *arg0) {
    void *temp_a1;

    temp_a1 = M2C_FIELD(arg0, void **, 0x24);
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(temp_a1, s8 *, 9) = 4;
        M2C_FIELD(temp_a1, s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x78) {
        D_800A2D0B = 1;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0xD2) {
        M2C_FIELD(temp_a1, s8 *, 9) = 5;
        M2C_FIELD(temp_a1, s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x136) {
        M2C_FIELD(temp_a1, s8 *, 9) = 7;
        M2C_FIELD(temp_a1, s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x172) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x2C), s8 *, 9) = 1;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100A3C(void *arg0) {
    void *temp_a0;

    temp_a0 = M2C_FIELD(arg0, void **, 0x24);
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x32) {
        M2C_FIELD(temp_a0, s8 *, 9) = 8;
        M2C_FIELD(temp_a0, s8 *, 0xA) = 0;
        M2C_FIELD(temp_a0, s32 *, 0x20) = (s32) (M2C_FIELD(temp_a0, s32 *, 0x20) + 0x500000);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100A70(void *arg0) {
    void *temp_a0;

    temp_a0 = M2C_FIELD(arg0, void **, 0x2C);
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x3C) {
        M2C_FIELD(temp_a0, s8 *, 9) = 2;
        M2C_FIELD(temp_a0, s8 *, 0xA) = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80100A94);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100BE8(void *arg0) {
    u8 *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, u8 **, 0x2C);
        *temp_v1 &= 0xFD;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 9) = 0xA;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xA) = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100C30(void *arg0) {
    void *temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v0 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v0, s8 *, 9) = 0xB;
        M2C_FIELD(temp_v0, s8 *, 0xA) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x1C) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x20) = 0;
        M2C_FIELD(temp_v0, s16 *, 0x56) = 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 1) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x34), s8 *, 9) = 1;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x34), s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0xD) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x38), s8 *, 9) = 1;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x38), s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x19) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x3C), s8 *, 9) = 1;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x3C), s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x44) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x30), s8 *, 9) = 3;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x30), s8 *, 0xA) = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100D04(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x30), s8 *, 9) = 3;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x30), s8 *, 0xA) = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100D34(void *arg0) {
    void *temp_a0;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_a0 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_a0, s8 *, 9) = 0xC;
        M2C_FIELD(temp_a0, s8 *, 0xA) = 0;
        M2C_FIELD(temp_a0, s32 *, 0x24) = (s32) (M2C_FIELD(temp_a0, s32 *, 0x24) + 0xC80000);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80100D6C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100E9C(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 9) = 0;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xA) = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100ECC(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 9) = 11;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xA) = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80100EFC);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010102C);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801010C4);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80101364);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010141C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010148C(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 9) = 4;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xA) = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801014BC(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 9) = 5;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xA) = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801014EC(void *arg0) {
    void *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_v1, s32 *, 0x1C) = 0x01F40000;
        M2C_FIELD(temp_v1, s32 *, 0x20) = 0xE3FF0000;
        M2C_FIELD(temp_v1, s32 *, 0x24) = 0x01800000;
        M2C_FIELD(temp_v1, s16 *, 0x15E) = 0x4210;
    }
}

void *func_80031618();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101528(void *arg0) {
    void *temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v0 = func_80031618();
        if (temp_v0 != NULL) {
            M2C_FIELD(temp_v0, s8 *, 0) = 1;
            M2C_FIELD(temp_v0, s8 *, 2) = 5;
            M2C_FIELD(temp_v0, s8 *, 0xC) = 5;
            M2C_FIELD(temp_v0, s8 *, 0xE) = 2;
            M2C_FIELD(temp_v0, s16 *, 0x1C) = 0x1F4;
            M2C_FIELD(temp_v0, s16 *, 0x1E) = -0x1D50;
            M2C_FIELD(temp_v0, s8 *, 0xD) = 0;
            M2C_FIELD(temp_v0, s16 *, 0x20) = 0xEC;
        }
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101598(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 9) = 6;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xA) = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801015C8);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80101618);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80101620);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80101660);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80101668);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80101670);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80101678);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101680(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x1E) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 9) = 9;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xA) = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801016B0(void *arg0) {
    void *temp_a1;

    temp_a1 = M2C_FIELD(arg0, void **, 0x28);
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(temp_a1, s8 *, 9) = 3;
        M2C_FIELD(temp_a1, s8 *, 0xA) = 0;
        M2C_FIELD(temp_a1, s32 *, 0x24) = 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x3C) {
        M2C_FIELD(temp_a1, s8 *, 9) = 0;
        M2C_FIELD(temp_a1, s8 *, 0xA) = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801016EC);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101764(void *arg0) {
    void *temp_v1;

    temp_v1 = M2C_FIELD(arg0, void **, 0x24);
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(temp_v1, s32 *, 0x24) = 0xFC380000;
        M2C_FIELD(temp_v1, s8 *, 9) = 0xA;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010178C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101794(void *arg0) {
    void *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x3C) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 9) = 0xB;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xA) = 0;
        temp_v1 = M2C_FIELD(arg0, void **, 0x34);
        M2C_FIELD(temp_v1, u8 *, 0) = (u8) (M2C_FIELD(temp_v1, u8 *, 0) | 2);
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x34), s8 *, 9) = 1;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801017E8(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s32 *, 0x24) = 0xFE400000;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010180C(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 9) = 2;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 0xA) = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010183C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101844(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 9) = 0;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 0xA) = 0;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x34), s8 *, 0xA) = 2;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80101880);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80101888);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010190C);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010194C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101B6C(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0xf) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 9) = 1;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 0xA) = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80101B9C);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80101D80);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101D88(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x23) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 0x128) = 0xC;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101DAC(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 9) = 1;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xA) = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80101DDC);
void *func_80031618();
extern void *D_8012243C;
extern void *D_80122440;
extern void *D_80122444;
extern void *D_80122448;
extern void *D_8012244C;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101DE4(void *arg0) {
    void *temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 9) = 0;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 0xA) = 0;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 9) = 0;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xA) = 0;
        func_80031988(D_8012243C);
        func_80031988(D_80122440);
        func_80031988(D_80122444);
        func_80031988(D_80122448);
        func_80031988(D_8012244C);
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x3C) {
        temp_v0 = func_80031618();
        if (temp_v0 != NULL) {
            M2C_FIELD(temp_v0, s8 *, 0) = 1;
            M2C_FIELD(temp_v0, s8 *, 2) = 5;
            M2C_FIELD(temp_v0, s8 *, 0xC) = 5;
            M2C_FIELD(temp_v0, s8 *, 0xE) = 2;
            M2C_FIELD(temp_v0, s16 *, 0x1C) = -0x100;
            M2C_FIELD(temp_v0, s16 *, 0x1E) = -0x2D8;
            M2C_FIELD(temp_v0, s8 *, 0xD) = 0;
            M2C_FIELD(temp_v0, s16 *, 0x20) = -0x370;
        }
    }
}

M2C_UNK Obj_work_flag_change(M2C_UNK, M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101EF0(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 9) = 2;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 0xA) = 0;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 0x128) = 0xD;
        Obj_work_flag_change(0x40, 0x80);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101F44(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 9) = 0;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xA) = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80101F74);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80101F7C);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80102018);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80102058);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010226C);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80102410);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80102600);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80102864);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80102884);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801029B4);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80102AE0);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80102C9C);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80102FC0);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010324C);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80103554);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80103654);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010388C);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80103B58);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80103DFC);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80103FAC);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80104078);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801041B0);
M2C_UNK func_801044B4();
M2C_UNK func_80104808();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80104474(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 8) != 0) {
        func_80104808();
        return;
    }
    func_801044B4();
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801044B4);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80104524);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010452C(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0xC) = 0x1F4;
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80104544);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801045EC);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80104730);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80104764(s32 arg0) {
    func_80030150(arg0 + 0x1C, arg0 + 0x14);
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010478C);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80104808);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80104864);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80104A08);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80104BE4);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80104DC8);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80104DE8);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80104E64);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801050E8);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801053B8);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80105740);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80105974);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80105D10);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80105DEC);
M2C_UNK func_8010606C();
M2C_UNK func_80106218();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010602C(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 8) != 0) {
        func_80106218();
        return;
    }
    func_8010606C();
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010606C);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80106218);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801062EC);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010648C);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80106584);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801066B8);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801066D8);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010673C);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80106800);

extern void (*D_8011C020[])(UpdateActor *);

/* Save the previous pose, run the handler for this kind of actor and draw its shadow. */
void func_801068A8(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_8011C020[actor->pad3[0]](actor);
    if (actor->flags & 2) {
        func_8002C8CC(actor, 12, 0x200, 0);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80106974);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80106B10);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80106F48);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80107060);
M2C_UNK func_80107488();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801071C0(void *arg0) {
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
    func_80107488();
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80107230);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010730C);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80107384);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801073A4);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801073F0);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80107488);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801074F0);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801075D0);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801076E8);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801078B8);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80107B48);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80107D04);
M2C_UNK func_800318D8(s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80107F00(void *arg0) {
    func_8003187C();
    func_800318D8(M2C_FIELD(arg0, s32 *, 0x514));
    func_800318D8(M2C_FIELD(arg0, s32 *, 0x518));
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80107F40);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80107FAC);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80108220);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801084D4);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801087D0);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80108C18);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80108D48);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80108F80);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80109038);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80109180);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80109638);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801098F0);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80109BD8);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80109F6C);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010A2D4);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010A448);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010A68C);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010A844);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010A9C8);
M2C_UNK func_8003187C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010ACE8(void) {
    func_8003187C();
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010AD08);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010AE00);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010AFF8);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010B1C0);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010B4B0);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010B6C8);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010B8CC);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010B9DC);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010BBF4);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010BDF0);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010BED4);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010C070);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010C294);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010C35C);

extern u8 *D_8011C2A8[];

extern ScriptState D_80122460;

s32 func_8002D404(u8, s32, s32, s32);
void func_8002D320(void *, s32, s32);

/* Selects an animation script by index and applies its first entry. */
void func_8010C5D0(u8 *actor, s32 index) {
    s32 value;

    D_80122460.entry = D_8011C2A8[index];
    D_80122460.frame = 0;
    value = func_8002D404(*D_80122460.entry, 0x2A, 0x33, 6);
    func_8002D320(*(void **)(actor + 0x88), 0x110010, value);
}

extern u8 *D_8011C2E0[];

extern ScriptState D_80122468;

/* Selects an animation script by index and applies its first entry. */
void func_8010C644(u8 *actor, s32 index) {
    s32 value;

    D_80122468.entry = D_8011C2E0[index];
    D_80122468.frame = 0;
    value = func_8002D404(*D_80122468.entry, 0x2A, 0x33, 6);
    func_8002D320(*(void **)(actor + 0x88), 0x130012, value);
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010C6B8);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010C820);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010C930);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010C9C8(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 0;
        func_800322A8(arg0, 0, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010CA18(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0xAC) = 0x10U;
    M2C_FIELD(arg0, s8 *, 0xE) = 0;
    func_800322A8(arg0, (s32) M2C_FIELD(arg0, u8 *, 0xAC), 0);
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

extern void *D_800C4C78;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010CA64(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x32) {
        M2C_FIELD(D_800C4C78, s8 *, 9) = 1;
        M2C_FIELD(D_800C4C78, s8 *, 0xA) = 0;
    }
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x3D) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010CACC(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x3D) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010CAFC(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0xAC) = 0x11U;
    M2C_FIELD(arg0, s8 *, 0xE) = 1;
    func_800322A8(arg0, (s32) M2C_FIELD(arg0, u8 *, 0xAC), 0);
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010CB4C(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x17) {
        M2C_FIELD(arg0, s8 *, 0xC) = 0x1E;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010CB7C(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0xC) - 1;
    M2C_FIELD(arg0, u8 *, 0xC) = temp_v0;
    if ((temp_v0 << 0x18) == 0) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010CBB0(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 0x15D17);
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x2C) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010CBF4(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x3D) {
        M2C_FIELD(arg0, u8 *, 0xAC) = 0x12U;
        M2C_FIELD(arg0, s8 *, 0xE) = 2;
        func_800322A8(arg0, (s32) M2C_FIELD(arg0, u8 *, 0xAC), 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010CC58(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x20) {
        M2C_FIELD(arg0, s8 *, 0xd) = 0x1E;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010CC88(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0xD) - 1;
    M2C_FIELD(arg0, u8 *, 0xD) = temp_v0;
    if ((temp_v0 << 0x18) == 0) {
        M2C_FIELD(D_800C4C78, s8 *, 9) = 0;
        M2C_FIELD(D_800C4C78, s8 *, 0xA) = 0;
        M2C_FIELD(arg0, s8 *, 0xAC) = 0x13;
        func_800322A8(arg0, 0x13, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010CD04(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x2D) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 0x14;
        func_800322A8(arg0, 0x14, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010CD60(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 0x30000);
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x3B) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010CDA0);

void func_8010CDA8(u8 *work) {
    D_8011C440[work[0xa]](work);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010CDE4(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xAC) = 0x15;
    func_800322A8(arg0, 0x15, 0);
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010CE2C(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 0x50000);
}

M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);
extern s32 (*D_8011C474[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010CE40(void *arg0) {
    u8 temp_v1;

    D_8011C474[M2C_FIELD(arg0, u8 *, 0xA)]();
    temp_v1 = *M2C_FIELD(arg0, u8 **, 0x98);
    if ((temp_v1 == 2) || (temp_v1 == 0x16)) {
        Sound_call(0x90, 0, 0x64);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010CEB8(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 0x16;
        func_800322A8(arg0, 0x16, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010CF0C(u8 *work) {
    M2C_FIELD(work, s8 *, 0xAC) = 0x17;
    func_800322A8(work, 0x17, 0);
    M2C_FIELD(work, s8 *, 0x108) = 0x14;
    M2C_FIELD(work, s8 *, 0x114) = 0x15;
    M2C_FIELD(work, u8 *, 0xA) = (u8) (M2C_FIELD(work, u8 *, 0xA) + 1);
}

extern void *D_800C4C70;
extern void *D_800C4CA8;
extern void *D_800C4CAC;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010CF60(u8 *work) {
    if (*M2C_FIELD(work, u8 **, 0x98) == 0x78) {
        M2C_FIELD(D_800C4C70, s8 *, 9) = 1;
        M2C_FIELD(D_800C4CA8, s8 *, 9) = 1;
        func_80031988(D_800C4CAC);
    }
    if (*M2C_FIELD(work, u8 **, 0x98) == 0x7F) {
        M2C_FIELD(work, s8 *, 0xAC) = 0x18;
        func_800322A8(work, 0x18, 0);
    }
}

void func_8010CF0C(u8 *work);
void func_8010CF60(u8 *work);

/* Runs the setup step first and the update step afterwards. */
void func_8010CFF8(u8 *work) {
    if (work[0xA] == 0) {
        func_8010CF0C(work);
    } else {
        func_8010CF60(work);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D038(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 0x19;
        func_800322A8(arg0, 0x19, 0);
        M2C_FIELD(D_800C4C70, s8 *, 9) = 2;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D09C(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xAC) = 0x30;
    func_800322A8(arg0, 0x30, 0);
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D0E4(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x26) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 0x22;
        func_800322A8(arg0, 0x22, 0);
        M2C_FIELD(arg0, s8 *, 0xD) = 0x2F;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D144(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0xD) - 1;
    M2C_FIELD(arg0, u8 *, 0xD) = temp_v0;
    if ((temp_v0 << 0x18) == 0) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
    M2C_FIELD(arg0, s32 *, 0x1C) = (s32) (M2C_FIELD(arg0, s32 *, 0x1C) + 0xFFFE4C42);
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010D184);

void func_8010D18C(u8 *work) {
    D_8011C47C[work[0xa]](work);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D1C8(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xAC) = 0x1a;
    func_800322A8(arg0, 0x1a, 0);
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D210(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 0xfff8db6e);
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x15) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010D254);

void func_8010D25C(u8 *work) {
    D_8011C48C[work[0xa]](work);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D298(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 0x1b;
        func_800322A8(arg0, 0x1b, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D2EC(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xAC) = 0x1c;
    func_800322A8(arg0, 0x1c, 0);
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D334(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x9) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D364(void *arg0) {
    s32 temp_a1;

    temp_a1 = M2C_FIELD(arg0, s32 *, 0x1C);
    M2C_FIELD(arg0, s32 *, 0x1C) = (s32) (temp_a1 + 0xFFFD8000);
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x20) {
        M2C_FIELD(arg0, s32 *, 0x1C) = temp_a1;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010D3A4);

void func_8010D3AC(u8 *work) {
    D_8011C498[work[0xa]](work);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D3E8(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xAC) = 0x1d;
    func_800322A8(arg0, 0x1d, 0);
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D430(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x8) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D460(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 0xfff70000);
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0xd) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D4A0(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 0xFFF70000);
    M2C_FIELD(arg0, s32 *, 0x20) = (s32) (M2C_FIELD(arg0, s32 *, 0x20) + 0x73333);
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x26) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010D4F4);

void func_8010D4FC(u8 *work) {
    D_8011C4A8[work[0xa]](work);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D538(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xAC) = 0x1E;
    func_800322A8(arg0, 0x1E, 0);
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    M2C_FIELD(D_800C4C70, s8 *, 9) = 3;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D590(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 0xffe00000);
}

M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);
extern s32 (*D_8011C4BC[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D5A4(void *arg0) {
    u8 temp_v1;

    D_8011C4BC[M2C_FIELD(arg0, u8 *, 0xA)]();
    temp_v1 = *M2C_FIELD(arg0, u8 **, 0x98);
    if ((temp_v1 == 3) || (temp_v1 == 0xb)) {
        Sound_call(0x91, 0, 0x64);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D61C(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xAC) = 0x1f;
    func_800322A8(arg0, 0x1f, 0);
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D664(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 0xffdf8000);
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x28) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D6A8(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 0xffec0000);
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x3c) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D6E8(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x3f) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D718(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xAC) = 0x20;
    func_800322A8(arg0, 0x20, 0);
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010D760);

void func_8010D768(u8 *work) {
    D_8011C4C4[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010D7A4);
M2C_UNK func_8010C820(void *);
M2C_UNK func_8010C930(void *);
M2C_UNK func_8010D7A4();
extern u16 D_800B51C4;
extern u16 D_800B51C6;
extern u16 D_800B51C8;
extern u16 D_800B51DC;
extern u16 D_800B51DE;
extern u16 D_800B51E0;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D824(void *arg0) {
    D_800B51DC = M2C_FIELD(arg0, u16 *, 0x14);
    D_800B51DE = M2C_FIELD(arg0, u16 *, 0x16);
    D_800B51E0 = M2C_FIELD(arg0, u16 *, 0x18);
    if (M2C_FIELD(arg0, u8 *, 8) != 0) {
        func_8010D7A4();
        func_8010C820(arg0);
    } else {
        func_8010C930(arg0);
    }
    D_800B51C4 = M2C_FIELD(arg0, u16 *, 0x14);
    D_800B51C6 = M2C_FIELD(arg0, u16 *, 0x16);
    D_800B51C8 = M2C_FIELD(arg0, u16 *, 0x18);
}

extern u8 *D_8011C5CC[];

extern ScriptState D_80122478;

/* Selects an animation script by index and applies its first entry. */
void func_8010D8C0(u8 *actor, s32 index) {
    s32 value;

    D_80122478.entry = D_8011C5CC[index];
    D_80122478.frame = 0;
    value = func_8002D404(*D_80122478.entry, 0x2A, 0x33, 6);
    func_8002D320(*(void **)(actor + 0x88), 0x110010, value);
}

extern u8 *D_8011C5F4[];

extern ScriptState D_80122480;

/* Selects an animation script by index and applies its first entry. */
void func_8010D934(u8 *actor, s32 index) {
    s32 value;

    D_80122480.entry = D_8011C5F4[index];
    D_80122480.frame = 0;
    value = func_8002D404(*D_80122480.entry, 0x2A, 0x33, 6);
    func_8002D320(*(void **)(actor + 0x88), 0x130012, value);
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010D9A8);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010DAE0);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010DBF0);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010DC84(s32 arg0) {
    func_80030150(arg0 + 0x1C, arg0 + 0x14);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010DCAC(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0xAC) = 2U;
    func_80030150(arg0 + 0x1C, arg0 + 0x14);
    func_800322A8(arg0, (s32) M2C_FIELD(arg0, u8 *, 0xAC), 0);
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010DD04);
M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);
extern s32 (*D_8011C6EC[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010DD2C(void *arg0) {
    u8 temp_v1;

    D_8011C6EC[M2C_FIELD(arg0, u8 *, 0xA)]();
    temp_v1 = *M2C_FIELD(arg0, u8 **, 0x98);
    if ((temp_v1 == 6) || (temp_v1 == 0x16)) {
        Sound_call(0x90, 0, 0x64);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010DDA4(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0xAC) = 0x12U;
    func_80030150(arg0 + 0x1C, arg0 + 0x14);
    func_800322A8(arg0, (s32) M2C_FIELD(arg0, u8 *, 0xAC), 0);
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010DDFC(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 5) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 0;
        func_800322A8(arg0, 0, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
    func_80030150(arg0 + 0x1C, arg0 + 0x14);
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010DE60);

void func_8010DE68(u8 *work) {
    D_8011C6F4[work[0xa]](work);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010DEA4(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xAC) = 0x13;
    func_800322A8(arg0, 0x13, 0);
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010DEEC(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x59) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 0x14;
        func_800322A8(arg0, 0x14, 0);
        M2C_FIELD(arg0, s8 *, 0xE) = 9;
        M2C_FIELD(arg0, s8 *, 0xF) = 5;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010DF54);
extern s32 (*D_8011C700[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010DF5C(void *arg0) {
    D_8011C700[M2C_FIELD(arg0, u8 *, 0xA)]();
    func_80030150(arg0 + 0x1C, arg0 + 0x14);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010DFB0(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 0x15;
        func_800322A8(arg0, 0x15, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E004(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 0x16;
        func_800322A8(arg0, 0x16, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E058(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 0x17;
        func_800322A8(arg0, 0x17, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK func_8002FEA4(void *, M2C_UNK, M2C_UNK, M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E0AC(void *arg0) {
    u8 temp_v1;

    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 0x18;
        func_800322A8(arg0, 0x18, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
    func_8002FEA4(arg0, -0x17, 0, 0);
    temp_v1 = *M2C_FIELD(arg0, u8 **, 0x98);
    if ((temp_v1 == 2) || (temp_v1 == 0x25)) {
        Sound_call(0x90, 0, 0x64);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E144(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xAC) = 0x19;
    func_800322A8(arg0, 0x19, 0);
    func_80030150(arg0 + 0x1C, arg0 + 0x14);
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010E198);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E1E4(s32 arg0) {
    func_80030150(arg0 + 0x1C, arg0 + 0x14);
}

void func_8010E20C(u8 *work) {
    D_8011C70C[work[0xa]](work);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E248(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 0x1c;
        func_800322A8(arg0, 0x1c, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E29C(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xAC) = 0x1A;
    func_800322A8(arg0, 0x1A, 0);
    M2C_FIELD(arg0, s8 *, 0xC) = 0x2C;
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E2E8(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0xC) - 1;
    M2C_FIELD(arg0, u8 *, 0xC) = temp_v0;
    if ((temp_v0 << 0x18) == 0) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E31C(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0xf) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010E34C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E394(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x20) = (s32) (M2C_FIELD(arg0, s32 *, 0x20) + 0x300000);
}

extern s32 (*D_8011C718[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E3A8(void *arg0) {
    D_8011C718[M2C_FIELD(arg0, u8 *, 0xA)]();
    func_80030150(arg0 + 0x1C, arg0 + 0x14);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E3FC(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        M2C_FIELD(arg0, s32 *, 0x1C) = 0x01F40000;
        M2C_FIELD(arg0, s32 *, 0x20) = 0xE5EA0000;
        M2C_FIELD(arg0, s32 *, 0x24) = 0xFB2C0000;
        M2C_FIELD(arg0, s8 *, 0xAC) = 0x1B;
        func_800322A8(arg0, 0x1B, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
    func_80030150(arg0 + 0x1C, arg0 + 0x14);
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010E474);
M2C_UNK func_8010DAE0(void *);
M2C_UNK func_8010DBF0(void *);
M2C_UNK func_8010E474();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E500(void *arg0) {
    u16 temp_v0_2;
    u8 temp_v0;
    u8 temp_v1;

    D_800B51DC = M2C_FIELD(arg0, u16 *, 0x14);
    D_800B51DE = M2C_FIELD(arg0, u16 *, 0x16);
    D_800B51E0 = M2C_FIELD(arg0, u16 *, 0x18);
    if (M2C_FIELD(arg0, u8 *, 8) != 0) {
        func_8010E474();
        func_8010DAE0(arg0);
    } else {
        func_8010DBF0(arg0);
    }
    temp_v1 = M2C_FIELD(arg0, u8 *, 0xB);
    if ((temp_v1 != 0) && (temp_v1 == 1)) {
        temp_v0 = M2C_FIELD(arg0, u8 *, 0xD) + 1;
        M2C_FIELD(arg0, u8 *, 0xD) = temp_v0;
        if ((s8) temp_v0 == 4) {
            M2C_FIELD(arg0, u8 *, 0xD) = 0U;
            temp_v0_2 = M2C_FIELD(arg0, u16 *, 0x15E) + 0x421;
            M2C_FIELD(arg0, u16 *, 0x15E) = temp_v0_2;
            if ((s16) temp_v0_2 == 0x4210) {
                M2C_FIELD(arg0, u8 *, 0xB) = 0U;
            }
        }
    }
    D_800B51C4 = M2C_FIELD(arg0, u16 *, 0x14);
    D_800B51C6 = M2C_FIELD(arg0, u16 *, 0x16);
    D_800B51C8 = M2C_FIELD(arg0, u16 *, 0x18);
}

extern u8 *D_8011C784[];

extern ScriptState D_80122490;

/* Selects an animation script by index and applies its first entry. */
void func_8010E5F8(u8 *actor, s32 index) {
    s32 value;

    D_80122490.entry = D_8011C784[index];
    D_80122490.frame = 0;
    value = func_8002D404(*D_80122490.entry, 0x2A, 0x33, 6);
    func_8002D320(*(void **)(actor + 0x88), 0x110010, value);
}

extern u8 *D_8011C790[];

extern ScriptState D_80122498;

/* Selects an animation script by index and applies its first entry. */
void func_8010E66C(u8 *actor, s32 index) {
    s32 value;

    D_80122498.entry = D_8011C790[index];
    D_80122498.frame = 0;
    value = func_8002D404(*D_80122498.entry, 0x2A, 0x33, 6);
    func_8002D320(*(void **)(actor + 0x88), 0x130012, value);
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010E6E0);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010E818);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010E928);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010E9BC);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E9C4(void *arg0) {
    func_800322A8(arg0, 0x10, 0);
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010EA04(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x18) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010EA34);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010EAA0(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 0x50000);
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0xe) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010EAE0(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 0x200000);
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x1C) {
        func_800322A8(arg0, 1, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010EB44(void *arg0) {
    u8 temp_v1;

    temp_v1 = *M2C_FIELD(arg0, u8 **, 0x98);
    if ((temp_v1 == 4) || (temp_v1 == 0xC)) {
        Sound_call(0x91, 0, 0x64);
    }
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 0x200000);
}

void func_8010EBA8(u8 *work) {
    D_8011C7C4[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010EBE4);
M2C_UNK func_8010E818(void *);
M2C_UNK func_8010E928(void *);
M2C_UNK func_8010EBE4();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010EC54(void *arg0) {
    D_800B51DC = M2C_FIELD(arg0, u16 *, 0x14);
    D_800B51DE = M2C_FIELD(arg0, u16 *, 0x16);
    D_800B51E0 = M2C_FIELD(arg0, u16 *, 0x18);
    if (M2C_FIELD(arg0, u8 *, 8) != 0) {
        func_8010EBE4();
    } else {
        func_8010E928(arg0);
    }
    func_8010E818(arg0);
    D_800B51C4 = M2C_FIELD(arg0, u16 *, 0x14);
    D_800B51C6 = M2C_FIELD(arg0, u16 *, 0x16);
    D_800B51C8 = M2C_FIELD(arg0, u16 *, 0x18);
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010ECF0);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010ED88(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        func_800322A8(arg0, 0, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010EDD4(void *arg0) {
    func_800322A8(arg0, 0x10, 0);
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

M2C_UNK func_8002FEA4(void *, M2C_UNK, M2C_UNK, M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010EE14(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x12) {
        func_800322A8(arg0, 0x11, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
    func_8002FEA4(arg0, 0x17, 0, 0);
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010EE7C);

void func_8010EEA4(u8 *work) {
    D_8011C7E4[work[0xa]](work);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010EEE0(void *arg0) {
    func_800322A8(arg0, 0x12, 0);
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010EF20(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x77) {
        func_800322A8(arg0, 0x14, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010EF74);

void func_8010EF7C(u8 *work) {
    D_8011C7F0[work[0xa]](work);
}

/* On the first step, starts animation 19 and advances. */
void func_8010EFB8(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 19, 0);
        actor[0xA]++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010F004);
M2C_UNK func_8010ECF0();
M2C_UNK func_8010F004();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F074(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 8) != 0) {
        func_8010F004();
        return;
    }
    func_8010ECF0();
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010F0B4);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010F140);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010F1A0);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010F200);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F260(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        func_800322A8(arg0, 0, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010F2AC);
M2C_UNK func_8010F0B4();
M2C_UNK func_8010F2AC();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F314(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 8) != 0) {
        func_8010F2AC();
        return;
    }
    func_8010F0B4();
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010F354);

extern TextureOffset D_8011C81C[], D_8011C834[];
s32 rsin(s32);
s32 rcos(s32);
void func_80030150(void *, void *);
s16 func_8010FDD4(ThrownObject *);

/* Launch an object: set its speed from the facing angle and prepare its sprite. */
void func_8010F47C(ThrownObject *object) {
    s32 unused[4]; /* Never used, but the original stack frame has room for it. */

    object->xB = 0;
    object->xA = 0;
    object->xC = 0;
    object->xE = 0;
    object->frame = 0;
    object->x7C = 0;
    object->speedX = (u32)(-rsin(object->angle) * object->launchSpeed) >> 4;
    object->speedY = -object->launchLift << 8;
    object->speedZ = (u32)(-rcos(object->angle) * object->launchSpeed) >> 4;
    object->accelX = 0;
    object->accelY = 0x200;
    object->accelZ = 0;
    object->launchSpeed = 0;
    object->texture = 0x3D48000E;
    object->color = 0x2C808080;
    func_80030150(&object->fixed, &object->pos);
    object->prevFixed.x = object->fixed.x - (object->speedX << 10);
    object->prevFixed.y = object->fixed.y;
    object->prevFixed.z = object->fixed.z - (object->speedZ << 10);
    func_80030150(&object->prevFixed, &object->prevPos);
    object->x78 = 0;
    if (object->kind & 0x80) {
        object->u = D_8011C834[object->frame].u;
        object->v = D_8011C834[object->frame].v;
    } else {
        object->u = D_8011C81C[object->frame].u;
        object->v = D_8011C81C[object->frame].v;
    }
    object->radius = 0x20;
    object->x74 = 1;
    object->flags |= 2;
    if (func_8010FDD4(object)) {
        object->routine = 3;
        object->xD = 0;
    }
    object->drawX = object->pos.x;
    object->drawY = object->pos.y - 0x10;
    object->drawZ = object->pos.z;
    object->xE &= ~4;
    object->routine++;
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010F674);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010F8E8);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010F9F4);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010FC88);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8010FDD4);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80110070);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80110164);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801101BC);
extern s32 (*D_8011C860[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801101F8(void *arg0) {
    D_8011C860[M2C_FIELD(arg0, u8 *, 8)]();
    M2C_FIELD(arg0, s32 *, 0xD0) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80110244);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8011032C);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80110834);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80110854);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8011085C);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80110BA0);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80110D24);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80110E58);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80111634);

void func_801116DC(u8 *work) {
    D_8011C88C[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80111718);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80111810);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80111CD0);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8011216C);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801124B0);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80112568);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801126DC);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801127A0);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801128CC);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80112968);
M2C_UNK func_801129D4();
M2C_UNK func_80112B28();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80112994(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 8) != 0) {
        func_80112B28();
        return;
    }
    func_801129D4();
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801129D4);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80112AB4(void *arg0) {
    M2C_FIELD(arg0, u8 *, 9) = (u8) M2C_FIELD(arg0, u8 *, 0xC);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80112AC0(void *arg0) {
    s8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s8 *, 0xD);
    if (temp_v1 != 0xA) {
        M2C_FIELD(arg0, s8 *, 0xD) = (s8) (temp_v1 - 1);
        return;
    }
    M2C_FIELD(arg0, s8 *, 9) = 0;
    M2C_FIELD(arg0, s8 *, 0xC) = 0;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80112AF4(void *arg0) {
    s8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s8 *, 0xD);
    if (temp_v1 == 0x64) {
        M2C_FIELD(arg0, s8 *, 9) = 0;
        M2C_FIELD(arg0, s8 *, 0xC) = 0;
        return;
    }
    M2C_FIELD(arg0, s8 *, 0xD) = (s8) (temp_v1 + 1);
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80112B28);
M2C_UNK func_80112BDC();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80112B9C(u8 *arg0) {
    if (M2C_FIELD(arg0, u8 *, 8) != 0) {
        func_80113EA4(arg0);
        return;
    }
    func_80112BDC();
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80112BDC);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80112C70(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x44) = 0;
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80112C84(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x44) = (s32) (M2C_FIELD(arg0, s32 *, 0x44) + 0x91A2B);
}

M2C_UNK RotMatrixY(s16, void *);
extern s32 (*D_8011CA08[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80112C9C(void *arg0) {
    D_8011CA08[M2C_FIELD(arg0, u8 *, 0xA)]();
    M2C_FIELD(arg0, s32 *, 0x18) = 0x1000;
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    M2C_FIELD(arg0, s32 *, 0x20) = 0x1000;
    M2C_FIELD(arg0, s32 *, 0x24) = 0;
    M2C_FIELD(arg0, s32 *, 0x28) = 0x1000;
    M2C_FIELD(arg0, s32 *, 0x2C) = 0;
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
    M2C_FIELD(arg0, s32 *, 0x34) = 0;
    RotMatrixY(M2C_FIELD(arg0, s16 *, 0x46), arg0 + 0x18);
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80112D14);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80112E80);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80112F70);

void func_80113010(u8 *work) {
    D_8011CA10[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8011304C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80113054(void *arg0) {
    u16 var_v0;

    if (*(u16 *)0x1F800002 & 1) {
        var_v0 = M2C_FIELD(arg0, u16 *, 0x3A) + 2;
    } else {
        var_v0 = M2C_FIELD(arg0, u16 *, 0x3A) - 2;
    }
    M2C_FIELD(arg0, u16 *, 0x3A) = var_v0;
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8011308C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801130A8(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x44) = (s32) (M2C_FIELD(arg0, s32 *, 0x44) + 0x1999a);
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801130C0);

void func_80113130(u8 *work) {
    D_8011CA28[work[0x9]](work);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8011316C(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x18) = 0x1000;
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    M2C_FIELD(arg0, s32 *, 0x20) = 0x1000;
    M2C_FIELD(arg0, s32 *, 0x24) = 0;
    M2C_FIELD(arg0, s32 *, 0x28) = 0x1000;
    M2C_FIELD(arg0, s32 *, 0x2C) = 0;
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
    M2C_FIELD(arg0, s32 *, 0x34) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80113194);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801131D8);

void func_80113280(u8 *work) {
    D_8011CA34[work[0xa]](work);
}

extern void *D_800C4C94;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801132BC(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    M2C_FIELD(D_800C4C94, s8 *, 9) = 1;
    M2C_FIELD(D_800C4C94, s8 *, 0xA) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801132EC);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8011334C);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80113354);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80113390);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801133B4);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8011344C);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801134A0);

void func_801134A8(u8 *work) {
    D_8011CA48[work[0xa]](work);
}

void func_801134E4(u8 *work) {
    D_8011CA58[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80113520);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80113528);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80113544(void *arg0) {
    s32 temp_v0;

    temp_v0 = M2C_FIELD(arg0, s32 *, 0x44) + 0xFFFD8000;
    M2C_FIELD(arg0, s32 *, 0x44) = temp_v0;
    M2C_FIELD(arg0, s16 *, 0x3C) = (s16) (temp_v0 >> 0x10);
}

void func_80113564(u8 *work) {
    D_8011CA68[work[0xa]](work);
}

void func_801135A0(u8 *work) {
    D_8011CA70[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801135DC);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801135E4(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xC) = 0x12;
    M2C_FIELD(arg0, s32 *, 0x44) = 0;
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80113600);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801136A4);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801136D0);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80113724);

void func_8011372C(u8 *work) {
    D_8011CA78[work[0xa]](work);
}

void func_80113768(u8 *work) {
    D_8011CA8C[work[0x9]](work);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801137A4(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xC) != 0) {
        M2C_FIELD(arg0, s32 *, 0x18) = 0x1000;
        M2C_FIELD(arg0, s32 *, 0x1C) = 0;
        M2C_FIELD(arg0, s32 *, 0x20) = 0x1000;
        M2C_FIELD(arg0, s32 *, 0x24) = 0;
        M2C_FIELD(arg0, s32 *, 0x28) = 0x1000;
        M2C_FIELD(arg0, s32 *, 0x2C) = 0;
        M2C_FIELD(arg0, s32 *, 0x30) = 0;
        M2C_FIELD(arg0, s32 *, 0x34) = 0;
        M2C_FIELD(arg0, s32 *, 0x40) = 0x808080;
        M2C_FIELD(arg0, s8 *, 0xC) = 0;
        M2C_FIELD(arg0, u8 *, 0) = (u8) (M2C_FIELD(arg0, u8 *, 0) | 6);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801137FC);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80113804(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xE) = 0;
    M2C_FIELD(arg0, s8 *, 0xD) = 0;
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8011381C);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80113A6C);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80113B00);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80113B2C(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0xD) + 1;
    M2C_FIELD(arg0, u8 *, 0xD) = temp_v0;
    if ((s8) temp_v0 == 2) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
    M2C_FIELD(arg0, u16 *, 0x3C) = (u16) (M2C_FIELD(arg0, u16 *, 0x3C) + 0x20);
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80113B70);

void func_80113B78(u8 *work) {
    D_8011CAA0[work[0xa]](work);
}

void func_80113BB4(u8 *work) {
    D_8011CAB8[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80113BF0);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80113C30);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80113C98);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80113D64);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80113E10);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80113E9C);

void func_80113EA4(u8 *work) {
    D_8011CAC0[work[0x3]](work);
}

extern s32 (*D_8011CAE4[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80113EE0(void *arg0) {
    D_8011CAE4[M2C_FIELD(arg0, u8 *, 8)]();
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80113F2C);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80113FEC);
M2C_UNK func_80031A4C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80114148(void) {
    func_80031A4C();
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80114168);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80114170);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80114370);

void func_80114424(u8 *work) {
    D_8011CB18[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80114460);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80114504);
M2C_UNK func_80031A4C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801145D4(void) {
    func_80031A4C();
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801145F4);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8011466C);
M2C_UNK MojiTaskExec2(M2C_UNK, s8);
M2C_UNK Sce_flag_on(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);
M2C_UNK func_8001D648(M2C_UNK);
s32 func_801159F8(s32, void *);
extern s32 Moji_flag;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80114774(s32 arg0, void *arg1) {
    s8 temp_v1;

    if ((Sce_flag_test(0x622) == 0) && (Sce_flag_test(0x612) == 0)) {
        temp_v1 = M2C_FIELD(arg1, s8 *, 8);
        switch (temp_v1) {                          /* irregular */
        case 0:
            if (func_801159F8(arg0, arg1) != 0) {
                M2C_FIELD(arg1, s8 *, 8) = 1;
                MojiTaskExec2(0, M2C_FIELD(arg1, s8 *, 1));
                return;
            }
            break;
        case 1:
            if (!(Moji_flag & 0x08000000)) {
                func_8001D648(6);
                Sce_flag_on(0x612);
            }
            break;
        }
    }
}

M2C_UNK MojiTaskExec2(M2C_UNK, s8);
M2C_UNK Sce_flag_on(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);
s32 func_801159F8(s32, void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80114838(s32 arg0, void *arg1) {
    s8 temp_v1;

    if ((Sce_flag_test(0x622) == 0) && (Sce_flag_test(0x613) == 0)) {
        temp_v1 = M2C_FIELD(arg1, s8 *, 8);
        switch (temp_v1) {                          /* irregular */
        case 0:
            if (func_801159F8(arg0, arg1) != 0) {
                M2C_FIELD(arg1, s8 *, 8) = 1;
                MojiTaskExec2(0, M2C_FIELD(arg1, s8 *, 1));
                return;
            }
            break;
        case 1:
            if (!(Moji_flag & 0x08000000)) {
                Sce_flag_on(0x613);
            }
            break;
        }
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801148F4);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80114A34);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80114AAC);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80114C88);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80114D90);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80114E98);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80114FE0);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801150CC);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80115210);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80115330);
M2C_UNK MojiTaskExec2(M2C_UNK, s8);
M2C_UNK Obj_work_flag_change(M2C_UNK, M2C_UNK);
M2C_UNK Sce_flag_off(M2C_UNK);
M2C_UNK Sce_flag_on(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);
extern u8 D_800B526D;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80115480(u8 *arg0, void *arg1) {
    s8 temp_v1;

    if ((Sce_flag_test(0x622) == 0) && (Sce_flag_test(0x61D) == 0)) {
        temp_v1 = M2C_FIELD(arg1, s8 *, 8);
        switch (temp_v1) {                          /* irregular */
        case 0:
            if (Sce_flag_test(0x60E) != 0) {
                M2C_FIELD(arg1, s8 *, 8) = 1;
                MojiTaskExec2(0, M2C_FIELD(arg1, s8 *, 1));
                D_800B526D |= 0x40;
                Obj_work_flag_change(0x27E, 1);
                *arg0 |= 1;
                Sce_flag_off(0x60E);
                return;
            }
            break;
        case 1:
            if (!(Moji_flag & 0x08000000)) {
                Sce_flag_on(0x61D);
                D_800B526D &= 0xBF;
                Obj_work_flag_change(0x27E, 2);
                *arg0 |= 1;
            }
            break;
        }
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801155A4(u8 *arg0, void *arg1) {
    s8 temp_v1;

    if ((Sce_flag_test(0x622) == 0) && (Sce_flag_test(0x61E) == 0)) {
        temp_v1 = M2C_FIELD(arg1, s8 *, 8);
        switch (temp_v1) {                          /* irregular */
        case 0:
            if (func_801159F8((s32) arg0, arg1) != 0) {
                M2C_FIELD(arg1, s8 *, 8) = 1;
                MojiTaskExec2(0, M2C_FIELD(arg1, s8 *, 1));
                D_800B526D |= 0x40;
                Obj_work_flag_change(0x27E, 1);
                *arg0 |= 1;
                return;
            }
            break;
        case 1:
            if (!(Moji_flag & 0x08000000)) {
                Sce_flag_on(0x61E);
                D_800B526D &= 0xBF;
                Obj_work_flag_change(0x27E, 2);
                *arg0 |= 1;
                Sce_flag_on(0x622);
            }
            break;
        }
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801156C8);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80115848);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801159F8);

void func_80115A4C(u8 *work) {
    D_8011CCE4[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80115A88);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80115B64);
M2C_UNK Sound_call2(M2C_UNK, void *);
M2C_UNK func_800398E0(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80115BD8(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0xB) - 1;
    M2C_FIELD(arg0, u8 *, 0xB) = temp_v0;
    if (!(temp_v0 & 0xFF)) {
        M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
        func_800398E0(0x1E);
        Sound_call2(0x118, arg0 + 0x38);
    }
    M2C_FIELD(arg0, s16 *, 0x20) = (s16) ((8 - M2C_FIELD(arg0, u8 *, 0xB)) << 9);
}

M2C_UNK Sce_flag_on(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sound_call2(M2C_UNK, void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80115C4C(void *arg0) {
    if (Sce_flag_test(0x61F) != 0) {
        M2C_FIELD(arg0, s8 *, 0xB) = 0x40;
        M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
        Sce_flag_on(0x60A);
        Sound_call2(0x119, arg0 + 0x38);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80115CA4);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80115D38);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80115DF4(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0xB) - 1;
    M2C_FIELD(arg0, u8 *, 0xB) = temp_v0;
    if (!(temp_v0 & 0xFF)) {
        M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
    }
    M2C_FIELD(arg0, s16 *, 0x20) = (s16) (M2C_FIELD(arg0, u8 *, 0xB) << 8);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80115E34(void *arg0) {
    M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80115E48);
M2C_UNK func_80031A4C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80115E50(void) {
    func_80031A4C();
}

void func_80115E70(u8 *work) {
    D_8011CD2C[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80115EAC);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801161D4);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801164A8);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80116658(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0xB) - 1;
    M2C_FIELD(arg0, u8 *, 0xB) = temp_v0;
    if (!(temp_v0 & 0xFF)) {
        M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8011668C);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80116750);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80116A08);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80116A54(void *arg0) {
    M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80116A68(void *arg0) {
    M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
}

M2C_UNK func_80031A4C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80116A7C(void) {
    func_80031A4C();
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80116A9C);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80116B28);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80116B5C);

void func_80116B7C(u8 *work) {
    D_8011CD54[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80116BB8);

void func_80031988(void *work);
void func_80116BB8(u8 *work);

/* Kind 1 has its own update. Other kinds update until step 2 closes them. */
void func_80116D00(u8 *work) {
    if (work[0x3] == 1) {
        func_80116B7C(work);
    } else if (work[0x8] != 2) {
        func_80116BB8(work);
    } else {
        func_80031988(work);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80116D60);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80116E68);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80116ED4);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80117094);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801171C4);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801171CC);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801172DC);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801172FC);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80117368);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801174BC);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801174C4);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801174CC);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80117538);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80117558);
M2C_UNK func_80117740();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801175C4(void *arg0) {
    if (!(M2C_FIELD(arg0, u8 *, 9) & 3)) {
        func_80117740();
    }
    if ((u8) M2C_FIELD(arg0, u8 *, 9) >= 4U) {
        M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
        M2C_FIELD(arg0, u8 *, 0xD) = (u8) (M2C_FIELD(arg0, u8 *, 0xD) + 1);
    }
    M2C_FIELD(arg0, u8 *, 9) = (u8) (M2C_FIELD(arg0, u8 *, 9) + 1);
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80117640);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80117720);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80117740);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80117904);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80117970);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80117A94);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80117B68);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80117B88);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80117CCC);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80117D14);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80117D80);
M2C_UNK func_80117CCC(void *);
M2C_UNK func_80117D14();
M2C_UNK func_80117D80(void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80117F94(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xD) == 0) {
        if (M2C_FIELD(arg0, u8 *, 8) == 0) {
            func_80117D14();
        }
        func_80117D80(arg0);
        return;
    }
    func_80117CCC(arg0);
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80117FF8);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80118050);
M2C_UNK func_80117FF8();
M2C_UNK func_80118050(void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80118190(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xD) == 0) {
        if (M2C_FIELD(arg0, u8 *, 8) == 0) {
            func_80117FF8();
        }
        func_80118050(arg0);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801181E4);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80118264);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801182AC);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801182C0);
M2C_UNK func_80118264(void *);
M2C_UNK func_801182AC();
M2C_UNK func_801182C0(void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801184B4(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xD) == 0) {
        if (M2C_FIELD(arg0, u8 *, 8) == 0) {
            func_801182AC();
        }
        func_801182C0(arg0);
        return;
    }
    func_80118264(arg0);
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80118518);
M2C_UNK func_80118518();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80118520(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xD) == 0) {
        func_80118518();
        return;
    }
    func_80118264(arg0);
}

extern s32 (*D_8011CE50[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80118560(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 8) == 2) {
        func_80031988(arg0);
        return;
    }
    D_8011CE50[M2C_FIELD(arg0, u8 *, 3)]();
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801185BC);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80118648);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8011877C);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80118814);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80118960);
M2C_UNK func_80118960();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80118AA0(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xD) == 0) {
        func_80118960();
        return;
    }
    func_80118814(arg0);
}

void func_80118AE0(u8 *work) {
    D_8011CE60[work[0x8]](work);
}

void func_80118B1C(StageEffect *effect) {
    initStageEffect(effect);
}

/* Fades and grows the effect until its counter runs out, then closes it. */
void func_80118DAC(StageEffect *effect) {
    if (--effect->xA.bytes.high == 0) {
        func_80031988(effect);
    } else {
        effect->color += 0xFFDFDFE0;
        effect->x24 += 8;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80118E10);

/* Shrinks and fades the effect, and closes it once its size reaches zero. */
void func_80118EF4(StageEffect *effect) {
    s16 size = effect->x24;

    if (size <= 0) {
        func_80031988(effect);
    } else {
        effect->x24 = size - 8;
        effect->color -= effect->x26;
    }
}

/* Fades and resizes the effect until its counter runs out, then closes it. */
void func_80118F48(StageEffect *effect) {
    if (effect->x9 == 0) {
        func_80031988(effect);
    } else {
        effect->color += 0xFFF5F5F6;
        effect->x24 += effect->variant;
        effect->x9--;
    }
}

void func_80118FB8(u8 *work) {
    D_8011CE74[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80118FF4);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8011917C);

void func_80119398(u8 *work) {
    D_8011CF48[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_801193D4);
INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80119470);

s32 func_8011974C(PaletteAnim *anim);
void func_80119580(SequenceWork *work);

/* Advances the timer. When the delay has passed and func_8011974C reports the
 * end, closes the work. The per-frame update runs either way. */
void func_80119518(SequenceWork *work) {
    work->timer++;
    if (work->timer > work->delay && func_8011974C(work)) {
        func_80031988(work);
    }
    func_80119580(work);
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80119580);

extern u16 D_800AD168[];

/* Advance a palette animation to its next step. Returns -1 once it has ended. */
s32 func_8011974C(PaletteAnim *anim) {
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

void func_80119800(u8 *work) {
    D_8011D21C[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_8011983C);

s32 func_80119B34(PaletteAnim *anim);
void func_80119940(SequenceWork *work);
void Close_EVE_WORK(void *work);

/* Advances the timer. When the delay has passed and func_80119B34 reports the
 * end, closes the work. The per-frame update runs either way. */
void func_801198D8(SequenceWork *work) {
    work->timer++;
    if (work->timer > work->delay && func_80119B34(work)) {
        Close_EVE_WORK(work);
    }
    func_80119940(work);
}

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80119940);

extern u16 D_800AD168[];

/* Advance a palette animation to its next step. Returns -1 once it has ended. */
s32 func_80119B34(PaletteAnim *anim) {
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

INCLUDE_ASM("config/overlay/splat.us.ST00/../../../asm/ST00/ovl0__PROGBIN_R3_ST00.BIN/nonmatchings/Code80100324", func_80119BE8);

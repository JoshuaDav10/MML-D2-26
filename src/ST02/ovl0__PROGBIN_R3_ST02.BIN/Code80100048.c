#include "common.h"
#include "stage_script_state.h"
#include "stage_sequence_work.h"
#include "stage_palette_anim.h"
#include "auto_draft.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_801076FC[])(u8 *);
extern void (*D_80107710[])(u8 *);
extern void (*D_80107994[])(u8 *);
extern void (*D_801079A0[])(u8 *);
extern void (*D_801079AC[])(u8 *);
extern void (*D_801079BC[])(u8 *);
extern void (*D_80107AAC[])(u8 *);
extern void (*D_80107AB8[])(u8 *);
extern void (*D_80107B44[])(u8 *);
extern void (*D_80107E1C[])(u8 *);

extern u8 D_801067A4[];
extern u8 D_80106844[];
extern u8 D_80106864[];
extern u8 D_80106868[];
extern u8 D_8010688C[];
extern u8 D_801068A8[];

/* Points the scene system's scratchpad slots at this stage's tables. */
void func_80100048(void) {
    *(u8 **)0x1F800058 = D_801067A4;
    *(u8 **)0x1F80005C = D_80106844;
    *(u8 **)0x1F800060 = D_80106864;
    *(u8 **)0x1F800064 = D_80106868;
    *(u8 **)0x1F800068 = D_8010688C;
    *(u8 **)0x1F80006C = D_801068A8;
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801000B0);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80100204);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80100238);

extern s16 D_800C3560;
extern s16 D_800C3562;
extern s16 D_800C3564;
extern s16 D_800C356A;
extern s8 D_800C356C;
extern u8 D_800C356D;
extern u8 D_800C356E;
extern u8 D_800C356F;
extern u8 D_800C3570;
extern u8 D_800C3571;

/* Requests sound sequence `index` of bank 2 and resets the playback state. */
void func_801002C8(u8 index) {
    D_800C356C = -1;
    D_800C356E = 2;
    D_800C356F = index;
    D_800C3560 = 0;
    D_800C3562 = 0;
    D_800C3564 = 0;
    D_800C356A = 0;
    D_800C356D = 0;
    D_800C3571 = 0xFF;
    D_800C3570 = 0xFF;
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_8010032C);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80100450);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80100524);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_8010068C);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80100694);
M2C_UNK Obj_work_flag_change(M2C_UNK, M2C_UNK);
extern s8 D_800BBA90;
extern s32 D_800BBA98;
extern s16 D_800BBAB0;
extern s8 D_800BBAC8;
extern s32 D_800BBAD0;
extern s8 D_800BBC18;
extern s8 D_800BBCC0;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100728(void *arg0) {
    u8 *temp_v1;
    u8 *temp_v1_2;
    u8 *temp_v1_3;
    u8 *temp_v1_4;
    u8 *temp_v1_5;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_801002C8(1U);
        Obj_work_flag_change(0x40, 0x80);
        temp_v1 = M2C_FIELD(arg0, u8 **, 0x24);
        *temp_v1 |= 2;
        temp_v1_2 = M2C_FIELD(arg0, u8 **, 0x28);
        *temp_v1_2 |= 2;
        temp_v1_3 = M2C_FIELD(arg0, u8 **, 0x2C);
        *temp_v1_3 |= 2;
        temp_v1_4 = M2C_FIELD(arg0, u8 **, 0x30);
        *temp_v1_4 &= 0xFD;
        temp_v1_5 = M2C_FIELD(arg0, u8 **, 0x34);
        *temp_v1_5 |= 2;
        D_800BBA90 = 3;
        D_800BBAD0 = 0;
        D_800BBA98 = 0;
        D_800BBAB0 = -0x50;
        D_800BBAC8 = 3;
        D_800BBC18 = 0;
        D_800BBCC0 = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80100828);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100830(void *arg0) {
    void *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v1, s32 *, 0x24) = 0xF7000000;
        M2C_FIELD(temp_v1, s32 *, 0x20) = 0xFE8D0000;
        M2C_FIELD(temp_v1, s32 *, 0x24) = 0xFFA80000;
        M2C_FIELD(temp_v1, s8 *, 9) = 0;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_8010086C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100874(void *arg0) {
    void *var_a1;

    var_a1 = M2C_FIELD(arg0, void **, 0x24);
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(var_a1, s32 *, 0x1C) = 0xF6C10000;
        M2C_FIELD(var_a1, s32 *, 0x20) = 0xFF9F0000;
        M2C_FIELD(var_a1, s32 *, 0x24) = 0xFEA00000;
        M2C_FIELD(var_a1, s8 *, 9) = 1;
        M2C_FIELD(var_a1, s8 *, 0xA) = 0;
        M2C_FIELD(var_a1, s16 *, 0x56) = 0;
        var_a1 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(var_a1, s8 *, 9) = 3;
        M2C_FIELD(var_a1, s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x6C) {
        M2C_FIELD(var_a1, s8 *, 9) = 2;
        M2C_FIELD(var_a1, s8 *, 0xA) = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801008D8);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100914(void *arg0) {
    void *temp_a1;

    temp_a1 = M2C_FIELD(arg0, void **, 0x28);
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x1E) {
        M2C_FIELD(temp_a1, s8 *, 9) = 3;
        M2C_FIELD(temp_a1, s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0xB4) {
        M2C_FIELD(temp_a1, s8 *, 9) = 4;
        M2C_FIELD(temp_a1, s8 *, 0xA) = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100950(void *arg0) {
    void *temp_v1;

    temp_v1 = M2C_FIELD(arg0, void **, 0x24);
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(temp_v1, s8 *, 9) = 4;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80100970);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801009D4(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        D_800BBAB0 = -0x50;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801009F4(void *arg0) {
    void *temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v0 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_v0, s8 *, 9) = 5;
        M2C_FIELD(temp_v0, s8 *, 0xA) = 0;
        D_800BBAB0 = 0x50;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80100A28);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80100B6C);
M2C_UNK Obj_work_flag_change(M2C_UNK, M2C_UNK);
M2C_UNK func_80105724(u8 *, M2C_UNK, M2C_UNK, M2C_UNK, s32);
M2C_UNK func_80105884(u8 *, M2C_UNK, M2C_UNK, M2C_UNK);
extern s32 D_800BBCC4;
extern s32 D_800BBCC8;
extern s16 D_800BBCE0;
extern s16 D_800BBCE2;
extern s8 D_8010A5E4;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100C90(void *arg0) {
    u8 *temp_v1;
    u8 *temp_v1_2;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_801002C8(0U);
        temp_v1 = M2C_FIELD(arg0, u8 **, 0x2C);
        D_8010A5E4 = 0;
        *temp_v1 &= 0xFD;
        temp_v1_2 = M2C_FIELD(arg0, u8 **, 0x30);
        *temp_v1_2 |= 2;
        Obj_work_flag_change(0x40, 0x80);
        D_800BBCC0 = 3;
        D_800BBCC4 = 0;
        D_800BBCC8 = 0;
        D_800BBCE0 = 0;
        D_800BBCE2 = 0x100;
        func_80105884(M2C_FIELD(arg0, u8 **, 0x30), 0x3E8, 0, -0x1F4);
    }
    if ((*(u16 *)0x1F800002 & 7) == 7) {
        func_80105724(M2C_FIELD(arg0, u8 **, 0x30), 0x190, -0x64, 0x12C, 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80100D78);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100E74(void *arg0) {
    void *temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v0 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v0, s16 *, 0x56) = 0x400;
        M2C_FIELD(temp_v0, s8 *, 9) = 6;
        M2C_FIELD(temp_v0, s8 *, 0xA) = 0;
    }
}

extern s8 D_800BBB00;
extern s8 D_800BBB38;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100EA4(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        D_800BBC18 = 0;
        D_800BBB00 = 0;
        D_800BBAC8 = 0;
        D_800BBA90 = 0;
        D_800BBB38 = 3;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100EE4(void *arg0) {
    u8 *temp_v1;
    void *temp_v1_2;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, u8 **, 0x24);
        *temp_v1 &= 0xFD;
        temp_v1_2 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_v1_2, s8 *, 9) = 2;
        M2C_FIELD(temp_v1_2, s8 *, 0xA) = 0;
        D_800BBB38 = 0;
        D_800BBAC8 = 3;
        D_800BBA90 = 3;
    }
    if ((*(u16 *)0x1F800002 & 7) == 7) {
        func_80105724(M2C_FIELD(arg0, u8 **, 0x30), 0x190, -0x64, 0x12C, 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80100F80);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80100F88);
extern s16 D_800BBC02;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801010D4(void *arg0) {
    u8 *temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v0 = M2C_FIELD(arg0, u8 **, 0x30);
        M2C_FIELD(temp_v0, s32 *, 0x1C) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x20) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x24) = 0;
        M2C_FIELD(temp_v0, s8 *, 9) = 3;
        M2C_FIELD(temp_v0, s8 *, 0xA) = 0;
        D_800BBC02 = -0x80;
    }
    if ((*(u16 *)0x1F800002 & 7) == 7) {
        func_80105724(M2C_FIELD(arg0, u8 **, 0x30), 0x190, -0x64, 0x12C, 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80101154);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80101240);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801012A0(void *arg0) {
    if ((*(u16 *)0x1F800002 & 7) == 7) {
        func_80105724(M2C_FIELD(arg0, u8 **, 0x30), 0x190, -0x64, 0x12C, 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801012E8);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80101420);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801014BC(void *arg0) {
    void *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v1, s8 *, 9) = 7;
        M2C_FIELD(temp_v1, s32 *, 0x1C) = 0xF6C00000;
        M2C_FIELD(temp_v1, s32 *, 0x20) = 0xFF9F0000;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
        M2C_FIELD(temp_v1, s32 *, 0x24) = 0xFE620000;
        M2C_FIELD(temp_v1, s16 *, 0x56) = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80101500);
extern s8 D_800BBC50;
extern s8 D_800BBC88;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101588(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0xC) == 0) {
        D_800BBC88 = 0;
        D_800BBC50 = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801015B0);
M2C_UNK Obj_work_flag_change(M2C_UNK, M2C_UNK);
extern s8 D_800BBB70;
extern s8 D_800BBBA8;
extern s8 D_800BBBE0;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010176C(void *arg0) {
    void *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_801002C8(2U);
        D_800BBBE0 = 3;
        D_800BBB70 = 0;
        D_800BBBA8 = 0;
        D_800BBC02 = 0;
        temp_v1 = M2C_FIELD(arg0, void **, 0x30);
        M2C_FIELD(temp_v1, s32 *, 0x1C) = 0x07D00000;
        M2C_FIELD(temp_v1, s32 *, 0x20) = 0xFA880000;
        M2C_FIELD(temp_v1, s32 *, 0x24) = 0xE8900000;
        M2C_FIELD(temp_v1, s8 *, 9) = 5;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
        Obj_work_flag_change(0x40, 0x80);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80101800);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_8010189C);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801018DC);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801019DC);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80101B2C);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80101C80);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80101CC0);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80101FD8);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102040(void *arg0) {
    func_80030150(arg0 + 0x1C, arg0 + 0x14);
    func_80032538(arg0);
    func_800334C4(arg0);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102080(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x44) = 0xFF9C0000;
    M2C_FIELD(arg0, s32 *, 0x48) = 0xF4000000;
    M2C_FIELD(arg0, s32 *, 0x4C) = 0x01000000;
    M2C_FIELD(arg0, s8 *, 0xC) = -0x4C;
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801020B0);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801021D0);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801021D8);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102244(void *arg0) {
    M2C_FIELD(arg0, u8 *, 10) = (u8) (M2C_FIELD(arg0, u8 *, 10) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102258(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 0xfff36886);
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80102270);
extern s32 (*D_801074CC[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102278(void *arg0) {
    D_801074CC[M2C_FIELD(arg0, u8 *, 0xA)]();
    func_80030150(arg0 + 0x1C, arg0 + 0x14);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801022CC(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xC) = 0x4B;
    M2C_FIELD(arg0, s16 *, 0x58) = 0;
    M2C_FIELD(arg0, s16 *, 0x54) = 0;
    M2C_FIELD(arg0, s16 *, 0x56) = 0;
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801022F0(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0xC) - 1;
    M2C_FIELD(arg0, u8 *, 0xC) = temp_v0;
    if ((temp_v0 << 0x18) == 0) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
    M2C_FIELD(arg0, u16 *, 0x56) = (u16) (M2C_FIELD(arg0, u16 *, 0x56) + 5);
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80102330);
M2C_UNK func_8002FEA4(void *, M2C_UNK, M2C_UNK, M2C_UNK);
extern s32 (*D_801074D8[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102338(void *arg0) {
    D_801074D8[M2C_FIELD(arg0, u8 *, 0xA)]();
    func_8002FEA4(arg0, 0x100, 0, 0);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102394(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x48) = 0x04000000;
    M2C_FIELD(arg0, s32 *, 0x4C) = 0xFF000000;
    M2C_FIELD(arg0, s32 *, 0x44) = 0;
    M2C_FIELD(arg0, s8 *, 0xC) = 1;
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801023C0(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0xC) - 1;
    M2C_FIELD(arg0, u8 *, 0xC) = temp_v0;
    if ((temp_v0 << 0x18) == 0) {
        M2C_FIELD(arg0, u8 *, 0xC) = 0x2DU;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801023F4(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0xC) - 1;
    M2C_FIELD(arg0, u8 *, 0xC) = temp_v0;
    if ((temp_v0 << 0x18) == 0) {
        M2C_FIELD(arg0, u8 *, 0xC) = 0x2DU;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
    M2C_FIELD(arg0, s32 *, 0x48) = (s32) (M2C_FIELD(arg0, s32 *, 0x48) + 0xFFE82223);
    M2C_FIELD(arg0, s32 *, 0x4C) = (s32) (M2C_FIELD(arg0, s32 *, 0x4C) + 0x111111);
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80102450);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80102458);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102514(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x44) = 0;
    M2C_FIELD(arg0, s32 *, 0x48) = 0x08000000;
    M2C_FIELD(arg0, s32 *, 0x4C) = 0;
    M2C_FIELD(arg0, s8 *, 0xC) = 0;
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

M2C_UNK func_80105C28(u8 *, M2C_UNK, M2C_UNK, M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102538(u8 *arg0) {
    s8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 0xC) + 1;
    M2C_FIELD(arg0, u8 *, 0xC) = (u8) temp_v1;
    if ((temp_v1 >= 0x46) && (temp_v1 & 1)) {
        func_80105724(arg0, 0, 0x1F4, 0x190, 0);
        func_80105724(arg0, -0x64, 0x1F4, 0x190, 0);
        func_80105724(arg0, 0x64, 0x1F4, 0x190, 0);
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0xC) == 0x5A) {
        func_80105C28(arg0, 0, 0x1F4, 0x258);
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0xC) == 0x64) {
        M2C_FIELD(arg0, u8 *, 0xC) = 0x32U;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 0xA00000);
    M2C_FIELD(arg0, s32 *, 0x20) = (s32) (M2C_FIELD(arg0, s32 *, 0x20) + 0xA0000);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010262C(u8 *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0xC) - 1;
    M2C_FIELD(arg0, u8 *, 0xC) = temp_v0;
    if ((temp_v0 << 0x18) == 0) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 0xA00000);
    if (M2C_FIELD(arg0, u8 *, 0xC) & 1) {
        func_80105724(arg0, 0, 0x1F4, 0x12C, 0);
        func_80105724(arg0, -0x64, 0x1F4, 0x12C, 0);
        func_80105724(arg0, 0x64, 0x1F4, 0x12C, 0);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801026E0);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801026E8);
s32 rsin(s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801027A8(void *arg0) {
    u8 temp_v0;

    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        M2C_FIELD(arg0, u8 *, 0xC) = 0U;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    } else {
        temp_v0 = M2C_FIELD(arg0, u8 *, 0xC) + 1;
        M2C_FIELD(arg0, u8 *, 0xC) = temp_v0;
        M2C_FIELD(arg0, s32 *, 0x20) = (s32) (rsin((s32) (temp_v0 << 0x18) >> 0x12) * 0x320);
    }
    func_80030150(arg0 + 0x1C, arg0 + 0x14);
}

extern s32 (*D_80107504[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102830(u8 *work) {
    D_80107504[M2C_FIELD(work, u8 *, 9)]();
    func_80032538(work);
    func_800334C4(work);
}

void func_80101FD8(u8 *work);
void func_80102830(u8 *work);

/* Runs the setup step first and the update step afterwards. */
void func_80102888(u8 *work) {
    if (work[0x8] == 0) {
        func_80101FD8(work);
    } else {
        func_80102830(work);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801028C8);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80102914);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80102970);
M2C_UNK func_80032538(void *);
M2C_UNK func_800334C4(void *);
extern s32 (*D_80107520[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102990(void *arg0) {
    D_80107520[M2C_FIELD(arg0, u8 *, 8)]();
    func_80030150(arg0 + 0x1C, arg0 + 0x14);
    func_80032538(arg0);
    func_800334C4(arg0);
}

extern u8 *D_801075F0[];

extern ScriptState D_8010A5F8;

s32 func_8002D404(u8, s32, s32, s32);
void func_8002D320(void *, s32, s32);

/* Selects an animation script by index and applies its first entry. */
void func_801029F4(u8 *actor, s32 index) {
    s32 value;

    D_8010A5F8.entry = D_801075F0[index];
    D_8010A5F8.frame = 0;
    value = func_8002D404(*D_8010A5F8.entry, 0x2A, 0x33, 6);
    func_8002D320(*(void **)(actor + 0x88), 0x110010, value);
}

extern u8 *D_80107614[];

extern ScriptState D_8010A600;

/* Selects an animation script by index and applies its first entry. */
void func_80102A68(u8 *actor, s32 index) {
    s32 value;

    D_8010A600.entry = D_80107614[index];
    D_8010A600.frame = 0;
    value = func_8002D404(*D_8010A600.entry, 0x2A, 0x33, 6);
    func_8002D320(*(void **)(actor + 0x88), 0x130012, value);
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80102ADC);
#include "stage_cue_entry.h"
s32 func_80102ADC(void *);
extern u16 D_800C4C50;
extern s32 D_800C4C64;
extern CueEntry *D_8010A608;
extern CueEntry *D_8010A60C;
extern u8 Scene_work[];
/* Fire the scripted cues whose scene and time have come. */
M2C_UNK func_80102C44(u8 *actor) {
    u8 *scene = Scene_work;

    if (*(u8 *) &D_8010A608->scene != 0xFF && D_8010A608->scene == D_800C4C50 && D_8010A608->time == D_800C4C64) {
        func_801029F4(actor, D_8010A608->index);
        D_8010A608++;
    }
    if (*(u8 *) &D_8010A60C->scene != 0xFF && D_8010A60C->scene == *(u16 *) (scene + 8) &&
        D_8010A60C->time == *(s32 *) (scene + 0x1C)) {
        func_80102A68(actor, D_8010A60C->index);
        D_8010A60C++;
    }
    return func_80102ADC(actor);
}

void func_8002F9C4(s32, s32);
extern CueEntry D_80107644;
extern CueEntry D_80107688;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102D54(u8 *work) {
    func_8002F9C4((s32)work, 0);
    func_800322A8(work, 0x10, 0);
    M2C_FIELD(work, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(work, s32 *, 0x15C) = 0x42100200;
    D_8010A608 = &D_80107644;
    D_8010A60C = &D_80107688;
    M2C_FIELD(work, s16 *, 0x56) = 0x800;
    M2C_FIELD(work, u8 *, 8) = (u8) (M2C_FIELD(work, u8 *, 8) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102DDC(void *arg0) {
    func_800322A8(arg0, 0x10, 0);
    M2C_FIELD(arg0, s8 *, 0xB) = 0;
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102E1C(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x20) = (s32) (M2C_FIELD(arg0, s32 *, 0x20) + 0x23333);
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x1B) {
        M2C_FIELD(arg0, u8 *, 0xB) = (u8) (M2C_FIELD(arg0, u8 *, 0xB) + 1);
    }
    if (M2C_FIELD(arg0, u8 *, 0xB) == 4) {
        func_800322A8(arg0, 0x11, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102EA4(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x7) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102ED4(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x20) = (s32) (M2C_FIELD(arg0, s32 *, 0x20) + 0x30000);
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x11) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80102F14);

void func_80102F1C(u8 *work) {
    D_801076FC[work[0xa]](work);
}

void func_800322A8(void *, s32, s32);

/* On the first step, starts animation 18 and advances. */
void func_80102F58(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 18, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 19 and advances. */
void func_80102FA4(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 19, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 20 and advances. */
void func_80102FF0(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 20, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 21 and advances. */
void func_8010303C(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 21, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 22 and advances. */
void func_80103088(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 22, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 23 and advances. */
void func_801030D4(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 23, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 24 and advances. */
void func_80103120(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 24, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 25 and advances. */
void func_8010316C(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 25, 0);
        actor[0xA]++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801031B8(void *arg0) {
    func_800322A8(arg0, 0x1a, 0);
    M2C_FIELD(arg0, s8 *, 0xc) = 0;
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801031F8(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0xC) = (u8) (M2C_FIELD(arg0, u8 *, 0xC) + 1);
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x10) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103230(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 0x268000);
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x18) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80103274);

void func_8010327C(u8 *work) {
    D_80107710[work[0xa]](work);
}

M2C_UNK func_80030150(u8 *, u8 *);
M2C_UNK func_80032488(u8 *);
extern s32 (*D_80107720[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801032B8(u8 *work) {
    D_80107720[M2C_FIELD(work, u8 *, 9)]();
    if (M2C_FIELD(work, s8 *, 0xD) == 0) {
        func_80030150(work + 0x1C, work + 0x14);
        func_80032488(work);
    }
}

void func_80102D54(u8 *work);
void func_801032B8(u8 *work);

/* Runs the setup step first and the update step afterwards. */
void func_80103320(u8 *work) {
    if (work[0x8] == 0) {
        func_80102D54(work);
    } else {
        func_801032B8(work);
    }
}

M2C_UNK func_80102C44(u8 *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103360(u8 *arg0) {
    if (M2C_FIELD(arg0, u8 *, 3) == 0) {
        func_80103320(arg0);
        func_80102C44(arg0);
    }
}

extern u8 *D_8010781C[];

extern ScriptState D_8010A610;

/* Selects an animation script by index and applies its first entry. */
void func_801033A4(u8 *actor, s32 index) {
    s32 value;

    D_8010A610.entry = D_8010781C[index];
    D_8010A610.frame = 0;
    value = func_8002D404(*D_8010A610.entry, 0x33, 0x37, 5);
    func_8002D320(*(void **)(actor + 0x88), 0x110010, value);
}

extern u8 *D_80107844[];

extern ScriptState D_8010A618;

/* Selects an animation script by index and applies its first entry. */
void func_80103418(u8 *actor, s32 index) {
    s32 value;

    D_8010A618.entry = D_80107844[index];
    D_8010A618.frame = 0;
    value = func_8002D404(*D_8010A618.entry, 0x33, 0x37, 5);
    func_8002D320(*(void **)(actor + 0x88), 0x130012, value);
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_8010348C);
s32 func_8010348C(void *);
extern CueEntry *D_8010A620;
extern CueEntry *D_8010A624;
/* Fire the scripted cues whose scene and time have come. */
M2C_UNK func_801035F4(u8 *actor) {
    u8 *scene = Scene_work;

    if (*(u8 *) &D_8010A620->scene != 0xFF && D_8010A620->scene == D_800C4C50 && D_8010A620->time == D_800C4C64) {
        func_801033A4(actor, D_8010A620->index);
        D_8010A620++;
    }
    if (*(u8 *) &D_8010A624->scene != 0xFF && D_8010A624->scene == *(u16 *) (scene + 8) &&
        D_8010A624->time == *(s32 *) (scene + 0x1C)) {
        func_80103418(actor, D_8010A624->index);
        D_8010A624++;
    }
    return func_8010348C(actor);
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80103704);

/* On the first step, starts animation 1 and advances. */
void func_80103788(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 1, 0);
        actor[0xA]++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801037D4(void *arg0) {
    func_800322A8(arg0, 7, 0);
    M2C_FIELD(arg0, s8 *, 0xC) = 0x5A;
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103818(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0xC) = (u8) (M2C_FIELD(arg0, u8 *, 0xC) - 1);
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x1C) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103850(void *arg0) {
    u8 temp_v0;
    void *temp_v1;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0xC) - 1;
    M2C_FIELD(arg0, u8 *, 0xC) = temp_v0;
    if ((temp_v0 << 0x18) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x44);
        M2C_FIELD(temp_v1, u8 *, 8) = (u8) (M2C_FIELD(temp_v1, u8 *, 8) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_8010388C);

/* On the first step, starts animation 7 and advances. */
void func_80103894(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 7, 0);
        actor[0xA]++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801038E0(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0) {
        func_800322A8(arg0, 2, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103934(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x22) {
        func_800322A8(arg0, 0x4, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80103988);

void func_80103990(u8 *work) {
    D_80107994[work[0xa]](work);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801039CC(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0) {
        func_800322A8(arg0, 3, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103A20(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0) {
        func_800322A8(arg0, 1, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80103A74);

void func_80103A7C(u8 *work) {
    D_801079A0[work[0xa]](work);
}

/* On the first step, starts animation 5 and advances. */
void func_80103AB8(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 5, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 6 and advances. */
void func_80103B04(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 6, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 7 and advances. */
void func_80103B50(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 7, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 8 and advances. */
void func_80103B9C(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 8, 0);
        actor[0xA]++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103BE8(void *arg0) {
    func_800322A8(arg0, 0x9, 0);
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103C28(void *arg0) {
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x12) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103C58(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 0x2c0000);
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x17) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80103C98);

void func_80103CA0(u8 *work) {
    D_801079AC[work[0xa]](work);
}

void func_80103CDC(u8 *work) {
    D_801079BC[work[0x9]](work);
}

M2C_UNK func_80030150(u8 *, u8 *);
M2C_UNK func_80032488(u8 *);
M2C_UNK func_801035F4(u8 *);
M2C_UNK func_80103704();
M2C_UNK func_80103D8C(u8 *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103D18(u8 *arg0) {
    if (M2C_FIELD(arg0, u8 *, 8) == 0) {
        func_80103704();
    }
    func_80103CDC(arg0);
    if (M2C_FIELD(arg0, s8 *, 0xC) == 0) {
        func_80030150(arg0 + 0x1C, arg0 + 0x14);
        func_80032488(arg0);
    }
    func_801035F4(arg0);
    func_80103D8C(arg0);
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80103D8C);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80103F08);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103F5C(u8 *arg0) {
    u8 temp_v0;

    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        func_800322A8(arg0, 1, 0);
        M2C_FIELD(arg0, u8 *, 0xC) = 0U;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    } else {
        temp_v0 = M2C_FIELD(arg0, u8 *, 0xC) + 1;
        M2C_FIELD(arg0, u8 *, 0xC) = temp_v0;
        if ((s8) temp_v0 == 0x1E) {
            M2C_FIELD(arg0, s8 *, 9) = 1;
            M2C_FIELD(arg0, u8 *, 0xA) = 0U;
        }
        func_80032488(arg0);
    }
    func_80030150(arg0 + 0x1C, arg0 + 0x14);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103FEC(u8 *arg0) {
    u8 *var_a0;

    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        func_800322A8(arg0, 2, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
        goto block_4;
    }
    func_80032488(arg0);
    var_a0 = arg0 + 0x1C;
    if (*M2C_FIELD(arg0, u8 **, 0x98) == 0x47) {
        M2C_FIELD(arg0, s8 *, 9) = 0;
        M2C_FIELD(arg0, u8 *, 0xA) = 0U;
block_4:
        var_a0 = arg0 + 0x1C;
    }
    func_80030150(var_a0, arg0 + 0x14);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80104070(u8 *arg0) {
    func_80030150(arg0 + 0x1C, arg0 + 0x14);
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        func_800322A8(arg0, 3, 0);
        M2C_FIELD(arg0, s8 *, 0xC) = 0;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
        return;
    }
    func_80032488(arg0);
}

void func_801040D8(u8 *work) {
    D_80107AAC[work[0x9]](work);
}

void func_80103F08(u8 *work);

/* Runs the setup step first and the update step afterwards. */
void func_80104114(u8 *work) {
    if (work[0x8] == 0) {
        func_80103F08(work);
    } else {
        func_801040D8(work);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80104154(u8 *arg0) {
    if (M2C_FIELD(arg0, u8 *, 3) == 0) {
        func_80104114(arg0);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80104184);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80104210);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80104244);

void func_80104264(u8 *work) {
    D_80107AB8[work[0x8]](work);
}

/* Every eighth tick, throw a randomised debris piece and step it forward. */
void func_801042A0(u8 *work) {
    s32 unused[1];
    s32 i;
    u8 *part;

    if (++work[0xB] == 8) {
        part = func_80031618();
        if (part != NULL) {
            part[0] = 1;
            part[3] = 1;
            part[6] = work[6];
            part[0xC] = 0;
            part[0xD] = (rand() & 7) * 2 + 0x40;
            M2C_FIELD(part, u16 *, 0x1C) = M2C_FIELD(work, u16 *, 0x1C) + (rand() & 0xF);
            M2C_FIELD(part, u16 *, 0x1E) = M2C_FIELD(work, u16 *, 0x1E);
            M2C_FIELD(part, u16 *, 0x20) = M2C_FIELD(work, u16 *, 0x20) + (rand() & 0xF);
            M2C_FIELD(part, s32 *, 0x14) = 0x3D48004E;
            part[0x22] = ((rand() & 3) << 5) + 0x20;
            part[0x23] = 0;
            M2C_FIELD(part, s16 *, 0x24) = (s8)work[0xE];
            part[0xF] = work[0xF];
            M2C_FIELD(part, s32 *, 0x28) = M2C_FIELD(work, s32 *, 0x28);
            M2C_FIELD(part, u8 **, 0x2C) = work;
            for (i = 0; i < M2C_FIELD(work, u16 *, 0x26); i++) {
                func_80104264(part);
            }
            M2C_FIELD(work, u16 *, 0x26) = 0;
            work[0xB] = rand() & 3;
        }
    }
}

void func_80031988(void *work);
void func_801042A0(u8 *work);

/* Kind 1 has its own update. Other kinds update until step 2 closes them. */
void func_801043E8(u8 *work) {
    if (work[0x3] == 1) {
        func_80104264(work);
    } else if (work[0x8] != 2) {
        func_801042A0(work);
    } else {
        func_80031988(work);
    }
}

/* Allocates an effect object at the given position and pre-runs it for a few frames. */
u8 *func_80104448(u16 *position, s8 type, s8 variant, s16 frames, s32 param, u8 flag) {
    s32 pad[1];
    s32 i;
    u8 *work = func_80031618();

    if (work != NULL) {
        work[0] = 1;
        work[2] = 0;
        work[3] = 0;
        work[0xC] = 0;
        work[0xE] = type;
        work[0xF] = variant;
        *(u16 *)(work + 0x1C) = position[0];
        *(u16 *)(work + 0x1E) = position[1];
        *(u16 *)(work + 0x20) = position[2];
        *(s16 *)(work + 0x26) = frames;
        if (flag != 0) {
            work[6] |= 0x20;
        } else {
            work[6] &= 0xDF;
        }
        *(s32 *)(work + 0x28) = param;
        for (i = 0; i < frames; i++) {
            func_801042A0(work);
        }
    }
    return work;
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80104550);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_8010469C);
M2C_UNK func_80104550();
M2C_UNK func_8010469C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80104870(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xD) != 0) {
        if (M2C_FIELD(arg0, u8 *, 8) == 0) {
            func_80104550();
            return;
        }
        func_8010469C();
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801048C0);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80104A04);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80104A4C);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80104AB8);
M2C_UNK func_80104A04(void *);
M2C_UNK func_80104A4C();
M2C_UNK func_80104AB8(void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80104CCC(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xD) == 0) {
        if (M2C_FIELD(arg0, u8 *, 8) == 0) {
            func_80104A4C();
        }
        func_80104AB8(arg0);
        return;
    }
    func_80104A04(arg0);
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80104D30);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80104D88);
M2C_UNK func_80104D30();
M2C_UNK func_80104D88(void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80104EC8(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xD) == 0) {
        if (M2C_FIELD(arg0, u8 *, 8) == 0) {
            func_80104D30();
        }
        func_80104D88(arg0);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80104F1C);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80104F9C);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80104FE4);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80104FF8);
M2C_UNK func_80104F9C(void *);
M2C_UNK func_80104FE4();
M2C_UNK func_80104FF8(void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801051EC(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xD) == 0) {
        if (M2C_FIELD(arg0, u8 *, 8) == 0) {
            func_80104FE4();
        }
        func_80104FF8(arg0);
        return;
    }
    func_80104F9C(arg0);
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80105250);
M2C_UNK func_80105250();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80105258(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xD) == 0) {
        func_80105250();
        return;
    }
    func_80104F9C(arg0);
}

extern s32 (*D_80107B04[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80105298(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 8) == 2) {
        func_80031988(arg0);
        return;
    }
    D_80107B04[M2C_FIELD(arg0, u8 *, 3)]();
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801052F4);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80105380);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80105464);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_8010554C);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80105618);

void func_801056E8(u8 *work) {
    D_80107B44[work[0x3]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80105724);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80105884);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_8010592C);
void *func_80031618();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80105A48(s16 arg0, s16 arg1, s16 arg2) {
    void *temp_v0;

    temp_v0 = func_80031618();
    if (temp_v0 != NULL) {
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 2) = 7;
        M2C_FIELD(temp_v0, s8 *, 3) = 3;
        M2C_FIELD(temp_v0, s8 *, 0xC) = 7;
        M2C_FIELD(temp_v0, s16 *, 0x1C) = arg0;
        M2C_FIELD(temp_v0, s16 *, 0x1E) = arg1;
        M2C_FIELD(temp_v0, s16 *, 0x26) = arg2;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80105AB8);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80105C28);

void func_80105D20(u8 *work) {
    D_80107E1C[work[0x8]](work);
}

extern u16 D_800AD168[];
extern PaletteStep *D_80107D0C[];

/* Starts the palette animation chosen by the actor kind. */
void func_80105D5C(PaletteAnim *anim) {
    PaletteStep *step;

    anim->steps = anim->step = D_80107D0C[anim->kind];
    anim->duration = anim->step->duration;
    step = anim->steps;
    anim->timer = 0;
    anim->to = &D_800AD168[step->paletteLow + (step->paletteHigh << 8)];
    if (func_80106054(anim) != 0) {
        Close_EVE_WORK(anim);
    }
    anim->pad4[4] = 1;
}

s32 func_80106054(PaletteAnim *anim);
void func_80105E60(PaletteAnim *anim);
void Close_EVE_WORK(void *work);

/* Advances the timer. When the delay has passed and func_80106054 reports the
 * end, closes the work. The per-frame update runs either way. */
void func_80105DF8(SequenceWork *work) {
    work->timer++;
    if (work->timer > work->delay && func_80106054(work)) {
        Close_EVE_WORK(work);
    }
    func_80105E60((PaletteAnim *)work);
}

extern PaletteTarget D_80107D78[];

void func_80105E60(PaletteAnim *anim) {
    s32 first = D_80107D78[anim->kind].first;
    u16 blend = D_80107D78[anim->kind].blend;
    s32 count = D_80107D78[anim->kind].count;

    writePalette(anim, first, blend, count);
}

extern u16 D_800AD168[];

/* Advance a palette animation to its next step. Returns -1 once it has ended. */
s32 func_80106054(PaletteAnim *anim) {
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

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80106108);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80106200);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_8010628C);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_8010636C);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_8010644C);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_8010652C);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801066DC);
M2C_UNK func_80106108();
extern s32 (*D_80107EA0[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801066E4(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xF) == 0) {
        func_80106108();
        return;
    }
    D_80107EA0[M2C_FIELD(arg0, u8 *, 3)]();
}


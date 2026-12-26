#include "common.h"
#include "stage_effect_init.h"
#include "stage_actor_update.h"
#include "stage_channel_pair.h"
#include "stage_wide_face_anim.h"
#include "stage_thrown_object.h"
#include "stage_projectile.h"
#include "stage_sequence_work.h"
#include "stage_palette_anim.h"
#include "auto_draft.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_80115088[])(u8 *);
extern void (*D_80115244[])(u8 *);
extern void (*D_80115414[])(u8 *);
extern void (*D_801154B0[])(u8 *);
extern void (*D_801154E0[])(u8 *);
extern void (*D_80115500[])(u8 *);
extern void (*D_80115524[])(u8 *);
extern void (*D_80115530[])(u8 *);
extern void (*D_80115544[])(u8 *);
extern void (*D_801159E0[])(u8 *);
extern void (*D_80115A58[])(u8 *);
extern void (*D_80115A74[])(u8 *);
extern void (*D_80115B98[])(u8 *);
extern void (*D_80115BD4[])(u8 *);
extern void (*D_80115C10[])(u8 *);
extern void (*D_80115DB0[])(u8 *);
extern void (*D_80115E10[])(u8 *);
extern void (*D_80115E74[])(u8 *);
extern void (*D_80115ED8[])(u8 *);
extern void (*D_801161A8[])(u8 *);
extern void (*D_801161EC[])(u8 *);
extern void (*D_801161F4[])(u8 *);
extern void (*D_80116200[])(u8 *);

extern u8 D_801144F4[];
extern u8 D_80114634[];
extern u8 D_80114694[];
extern u8 D_80114754[];
extern u8 D_801147D4[];
extern u8 D_8011485C[];

/* Points the scene system's scratchpad slots at this stage's tables. */
void func_801001E8(void) {
    *(u8 **)0x1F800058 = D_801144F4;
    *(u8 **)0x1F80005C = D_80114634;
    *(u8 **)0x1F800060 = D_80114694;
    *(u8 **)0x1F800064 = D_80114754;
    *(u8 **)0x1F800068 = D_801147D4;
    *(u8 **)0x1F80006C = D_8011485C;
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80100250);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_801003B0);
extern s8 D_800C1B62;
extern s8 D_800C1B61;
extern u8 D_800989F8[];
extern void (**D_80114FB8[])(void *);
/* Run the current script step. */
void func_801003F4(void) {
    D_80114FB8[D_800C1B62][D_800C1B61](&D_800989F8);
}

s32 Sce_flag_test(M2C_UNK);
M2C_UNK func_8001DDE4(M2C_UNK);
extern s16 D_800C1CA4;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100448(void *arg0) {
    u8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 4);
    switch (temp_v1) {                              /* irregular */
    case 0:
        D_800C1CA4 = 0;
        M2C_FIELD(arg0, u8 *, 4) = (u8) (M2C_FIELD(arg0, u8 *, 4) + 1);
        return;
    case 1:
        if (Sce_flag_test(0x7B0) != 0) {
            func_8001DDE4(0);
        }
        return;
    }
}

s32 Sce_flag_test(M2C_UNK);
M2C_UNK func_8001DDE4(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801004B4(void) {
    if (Sce_flag_test(0x7B0) != 0) {
        func_8001DDE4(0);
    }
}

s32 Sce_flag_test(M2C_UNK);
M2C_UNK func_8001DDE4(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801004E4(void) {
    if (Sce_flag_test(0x7B0) != 0) {
        func_8001DDE4(0);
    }
}

s32 Sce_flag_test(M2C_UNK);
M2C_UNK func_8001DDE4(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100514(void *arg0) {
    u8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 4);
    switch (temp_v1) {                              /* irregular */
    case 0:
        D_800C1CA4 = 0;
        M2C_FIELD(arg0, u8 *, 4) = (u8) (M2C_FIELD(arg0, u8 *, 4) + 1);
        return;
    case 1:
        if (Sce_flag_test(0x7B0) != 0) {
            func_8001DDE4(0);
        }
        return;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80100580);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_801006DC);

void func_80100748(u8 *work) {
    D_80115088[work[0x4]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80100784);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010098C);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80100A54);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80100B88);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80100C94);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100C9C(void *arg0) {
    void *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x1E) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v1, s8 *, 9) = 4;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
    }
}

void func_80100CC4(u8 *work) {
    D_80115244[work[0x4]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80100D00);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80100EF0);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80100F7C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101024(void *arg0) {
    s32 temp_v1;
    void *temp_a0;

    temp_v1 = M2C_FIELD(arg0, s32 *, 0x10);
    temp_a0 = M2C_FIELD(arg0, void **, 0x24);
    switch (temp_v1) {                              /* irregular */
    case 0xEB:
        M2C_FIELD(temp_a0, s8 *, 9) = 1;
        M2C_FIELD(temp_a0, u8 *, 0xD) = 0U;
        M2C_FIELD(temp_a0, u8 *, 0xE) = 0U;
        return;
    case 0x14F:
        M2C_FIELD(temp_a0, u8 *, 0xD) = (u8) (M2C_FIELD(temp_a0, u8 *, 0xD) + 1);
        M2C_FIELD(temp_a0, u8 *, 0xE) = (u8) (M2C_FIELD(temp_a0, u8 *, 0xE) + 1);
        return;
    case 0x163:
        M2C_FIELD(temp_a0, s8 *, 9) = 2;
        M2C_FIELD(temp_a0, s8 *, 0xA) = 0;
        return;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_801010A0);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_801010A8);
void *func_80031498();
M2C_UNK func_8005D620(void *, M2C_UNK, M2C_UNK, M2C_UNK, s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801010F4(void) {
    void *temp_v0;

    temp_v0 = func_80031498();
    if (temp_v0 != NULL) {
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 2) = 0x17;
        M2C_FIELD(temp_v0, s16 *, 0x14) = -0x104;
        M2C_FIELD(temp_v0, s16 *, 0x16) = 0;
        M2C_FIELD(temp_v0, s16 *, 0x18) = -0x15E0;
        M2C_FIELD(temp_v0, s8 *, 4) = 0;
        M2C_FIELD(temp_v0, s8 *, 3) = 0;
        M2C_FIELD(temp_v0, s8 *, 0xC) = 0;
        M2C_FIELD(temp_v0, s8 *, 0xD) = 0;
        M2C_FIELD(temp_v0, s8 *, 0xE) = 0;
        M2C_FIELD(temp_v0, s8 *, 0xF) = 0;
        M2C_FIELD(temp_v0, s8 *, 8) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x1C) = (s32) (M2C_FIELD(temp_v0, s16 *, 0x14) << 0x10);
        M2C_FIELD(temp_v0, s32 *, 0x20) = (s32) (M2C_FIELD(temp_v0, s16 *, 0x16) << 0x10);
        M2C_FIELD(temp_v0, s32 *, 0x24) = (s32) (M2C_FIELD(temp_v0, s16 *, 0x18) << 0x10);
        func_8005D620(temp_v0, 0, 0, 0x51, 0x7080);
    }
}

void func_80101198(u8 *work) {
    D_80115414[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_801011D4);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_801012CC);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010178C);

void func_80101C28(u8 *work) {
    D_801154B0[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80101C64);
M2C_UNK RotMatrixY(s32, s32);
M2C_UNK ScaleMatrix(s32, M2C_UNK *);
extern M2C_UNK D_801154A0;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101DCC(void *arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x18;
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    M2C_FIELD(arg0, s32 *, 0x24) = 0;
    M2C_FIELD(arg0, s32 *, 0x2C) = 0;
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
    M2C_FIELD(arg0, s32 *, 0x34) = 0;
    M2C_FIELD(arg0, s32 *, 0x4C) = (s32) (M2C_FIELD(arg0, s32 *, 0x4C) + 0x20);
    M2C_FIELD(arg0, s32 *, 0x18) = 0x1000;
    M2C_FIELD(arg0, s32 *, 0x20) = 0x1000;
    M2C_FIELD(arg0, s32 *, 0x28) = 0x1000;
    RotMatrixY(M2C_FIELD(arg0, s32 *, 0x4C), temp_s0);
    ScaleMatrix(temp_s0, &D_801154A0);
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80101E40);

void func_80101EB4(u8 *work) {
    D_801154E0[work[0x3]](work);
}

void func_80101EF0(u8 *work) {
    D_80115500[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80101F2C);
extern s32 (*D_8011550C[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102368(UpdateActor *arg0) {
    D_8011550C[arg0->step]();
    func_80051B68(arg0, 5, -1, 0);
}

M2C_UNK func_80031A4C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801023C4(void) {
    func_80031A4C();
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_801023E4);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80102718);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_801028D8);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80102B7C);
M2C_UNK func_80042314(M2C_UNK *);
extern s16 D_80098A72;
extern s8 D_800C356C;
extern M2C_UNK Player_work;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102D04(void) {
    if ((D_800C356C == 2) && (D_80098A72 == 0)) {
        D_800C356C += 1;
        func_80042314(&Player_work);
    }
}

M2C_UNK MojiTaskExec2(M2C_UNK, M2C_UNK);
extern s32 Moji_flag;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102D5C(void *arg0) {
    if (!(Moji_flag & 0x08000000)) {
        M2C_FIELD(arg0, s8 *, 0xE) = 4;
        M2C_FIELD(arg0, s8 *, 9) = 2;
        Sound_call2(0x176, arg0 + 0x38);
        MojiTaskExec2(0, 0x1B);
    }
}

void func_80102DB4(u8 *work) {
    D_80115524[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80102DF0);

void func_80102E88(u8 *work) {
    D_80115530[work[0x9]](work);
}

M2C_UNK func_80031A4C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102EC4(void) {
    func_80031A4C();
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80102EE4);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80102F6C);

void func_801032A4(u8 *work) {
    D_80115524[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_801032E0);
/* Runs the state routine, then rebuilds the pose matrix at 0x18 from the rotation at 0x30 with unit scale 0x1000. */
extern s32 (*D_80115538[])();
void RotMatrixYXZ(void *, void *);

void func_801032E8(void *arg0) {
    s32 scale[3];

    D_80115538[*((u8 *)arg0 + 8)](arg0);
    RotMatrixYXZ((u8 *)arg0 + 0x30, (u8 *)arg0 + 0x18);
    scale[0] = 0x1000;
    scale[1] = 0x1000;
    scale[2] = 0x1000;
    ScaleMatrix((s32)((u8 *)arg0 + 0x18), scale);
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010335C);

void func_8010343C(u8 *work) {
    D_80115544[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80103478);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_801035A8);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_801035DC);
M2C_UNK func_80031A4C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801035E4(void) {
    func_80031A4C();
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80103604);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010360C);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80103694);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80103718);
M2C_UNK func_80031A4C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801037E8(void) {
    func_80031A4C();
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80103808);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80103810);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_801038E0);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80103950);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_801039DC);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80103B10);
M2C_UNK func_80031A4C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103D84(void) {
    func_80031A4C();
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80103DA4);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80104058);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80104314);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_801044F8);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_801047EC);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80104808);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010487C);
extern u16 D_800B51C4;
s32 func_80048C60(u16 *);

/* Start opening once the event flag is set or the carried object changes. */
void func_80104940(u8 *work) {
    if (Sce_flag_test(0x7B0) != 0) {
        if (Sce_flag_test(0x7B1) == 0) {
        work[0xB] = 0x10;
        M2C_FIELD(work, s32 *, 0x18) = 0x1000;
        M2C_FIELD(work, s32 *, 0x1C) = 0;
        M2C_FIELD(work, s32 *, 0x20) = 0x1000;
        M2C_FIELD(work, s32 *, 0x24) = 0;
        M2C_FIELD(work, s32 *, 0x28) = 0x1000;
        M2C_FIELD(work, s16 *, 0x18) = 0;
        work[8]++;
        RotMatrixY(M2C_FIELD(work, s8 *, 0xC) << 0xA, work + 0x18);
        work[0] |= 2;
        Sce_flag_on(0x7B2);
        Sound_call2(0x106, work + 0x38);
        }
    } else if (M2C_FIELD(work, s32 *, 0x44) != func_80048C60(&D_800B51C4)) {
        work[0xB] = 0x10;
        M2C_FIELD(work, s32 *, 0x18) = 0x1000;
        M2C_FIELD(work, s32 *, 0x1C) = 0;
        M2C_FIELD(work, s32 *, 0x20) = 0x1000;
        M2C_FIELD(work, s32 *, 0x24) = 0;
        M2C_FIELD(work, s32 *, 0x28) = 0x1000;
        M2C_FIELD(work, s16 *, 0x18) = 0;
        work[8]++;
        RotMatrixY(M2C_FIELD(work, s8 *, 0xC) << 0xA, work + 0x18);
        work[0] |= 2;
        Sce_flag_on(0x7B2);
        Sound_call2(0x106, work + 0x38);
        Sce_flag_off(0x7B1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80104A6C);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80104B0C);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80104B38);

void func_80104EDC(u8 *work) {
    D_801159E0[work[0x8]](work);
}

void func_80104F18(StageEffect *effect) {
    initStageEffect(effect);
}

void func_80031988(void *work);

/* Fades and grows the effect until its counter runs out, then closes it. */
void func_801051A8(StageEffect *effect) {
    if (--effect->xA.bytes.high == 0) {
        func_80031988(effect);
    } else {
        effect->color += 0xFFDFDFE0;
        effect->x24 += 8;
    }
}

#include "stage_color_fade.h"

/* Brightens a primitive colour in the channel chosen by kind. */
void func_8010520C(ColorFade *fade) {
    switch (fade->state) {
    case 0:
        fade->state = 1;
        switch (fade->kind) {
        case 0:
            fade->color = 0x2E000080;
            fade->step = 8;
            break;
        case 1:
            fade->color = 0x2E008000;
            fade->step = 0x800;
            break;
        case 2:
            fade->color = 0x2E008080;
            fade->step = 0x808;
            break;
        }
    case 1:
        if (fade->level >= 0x20) {
            fade->state = 2;
            fade->level = 0;
        } else {
            fade->level += 6;
            fade->color += fade->step;
        }
        break;
    case 2:
        break;
    }
}

/* Shrinks and fades the effect, and closes it once its size reaches zero. */
void func_801052F0(StageEffect *effect) {
    s16 size = effect->x24;

    if (size <= 0) {
        func_80031988(effect);
    } else {
        effect->x24 = size - 8;
        effect->color -= effect->x26;
    }
}

/* Fades and resizes the effect until its counter runs out, then closes it. */
void func_80105344(StageEffect *effect) {
    if (effect->x9 == 0) {
        func_80031988(effect);
    } else {
        effect->color += 0xFFF5F5F6;
        effect->x24 += effect->variant;
        effect->x9--;
    }
}

void func_801053B4(u8 *work) {
    D_80115A58[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_801053F0);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80105578);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010583C);

void func_8010585C(u8 *work) {
    D_80115A74[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80105898);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_801059A8);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80105D08);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80105D28);
s32 rand(void);
extern s32 (*D_80115A80[])();

/* Per-frame update: save the pose, run the routine, animate and draw. */
void func_80105E20(UpdateActor *actor) {
    u8 *st;

    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->x15E = 0x4210;
    M2C_FIELD(actor, s16 *, 0x32A) = rand();
    D_80115A80[actor->routine](actor);
    st = (u8 *)actor + 0x328;
    if (actor->prevAction != actor->action) {
        func_800322A8(actor, actor->action, 0);
    } else {
        func_80032488(actor);
    }
    if (actor->flags & 2) {
        func_8002C8CC(actor, 0x30, 0x200, 0);
    }
    if ((actor->flags & 1) && (M2C_FIELD(st, u16 *, 0) & 4)) {
        M2C_FIELD(st, ActorVector *, 0xC) = M2C_FIELD(actor, ActorVector *, 0x180);
        func_800341BC(st + 0xC, 0x50, 0, 0x8000, actor->x1, st + 0x14, M2C_FIELD(st, u16 *, 8) | 0x04880000, 0x800000, 0);
    }
    M2C_FIELD(st, s32 *, 0x14) = 0;
}

extern u8 **D_80098844;
extern u8 D_80115AB8[];

/* Set up the actor: clear its motion, load its health, pick a first state. */
void func_80105FC4(u8 *work) {
    u8 *st = work + 0x328;
    s32 health;
    s32 y;

    work[0] |= 2;
    M2C_FIELD(work, s16 *, 0x54) = 0;
    M2C_FIELD(work, s16 *, 0x58) = 0;
    M2C_FIELD(work, s32 *, 0x64) = 0;
    M2C_FIELD(work, s32 *, 0x44) = 0;
    M2C_FIELD(work, s32 *, 0x48) = 0;
    func_8002F9C4(work, 0);
    M2C_FIELD(work, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(work, s32 *, 0x15C) = 0x200;
    if (work[3] & 0x20) {
        M2C_FIELD(work, s16 *, 0x328) = 0;
    } else {
        M2C_FIELD(work, s16 *, 0x328) = 0xE;
    }
    M2C_FIELD(st, s32 *, 4) = 0;
    if (work[0xC] & 0x10) {
        M2C_FIELD(st, s16 *, 6) = 1;
    }
    M2C_FIELD(st, s32 *, 8) = 0;
    M2C_FIELD(st, s32 *, 0x14) = 0;
    M2C_FIELD(st, s32 *, 0x18) = 0;
    func_80036478(st + 0x24, ((u8 (*)[16])D_80098844[work[2]])[M2C_FIELD(st, s16 *, 6)][0xF], -0x60);
    M2C_FIELD(st, s16 *, 0x34) = 0;
    M2C_FIELD(st, s16 *, 0x36) = 0;
    M2C_FIELD(st, s16 *, 0x38) = 4;
    M2C_FIELD(st, u16 *, 0x3A) = M2C_FIELD(work, u16 *, 0x1A);
    M2C_FIELD(st, s32 *, 0x40) = 0;
    M2C_FIELD(st, s16 *, 0x44) = 0;
    M2C_FIELD(st, s32 *, 0x48) = 0;
    health = ((u8 (*)[16])D_80098844[work[2]])[M2C_FIELD(st, s16 *, 6)][8] * 16;
    M2C_FIELD(work, s16 *, 0xB2) = M2C_FIELD(work, s16 *, 0xB0) = M2C_FIELD(work, s16 *, 0x6E) = health * ((work[0xF] & 0x7F) + 1);
    M2C_FIELD(work, u8 **, 0x78) = D_80115AB8;
    M2C_FIELD(work, s32 *, 0x10) = 0;
    if (work[3] & 0x40) {
        work[8] = 1;
        work[9] = 8;
        M2C_FIELD(work, s16 *, 0xA) = 0;
        M2C_FIELD(work, u16 *, 0x16) += 0x20;
        M2C_FIELD(work, s32 *, 0x20) = M2C_FIELD(work, u16 *, 0x16) << 16;
        func_800322A8(work, 0xC, 0);
    } else {
        y = func_80048E6C(work);
        M2C_FIELD(work, s16 *, 0x16) = y;
        M2C_FIELD(work, s32 *, 0x20) = y << 16;
        work[8] = 1;
        work[9] = 0;
        M2C_FIELD(work, s16 *, 0xA) = 0;
        func_800322A8(work, 0, 0);
    }
    M2C_FIELD(work, s16 *, 0x15E) = 0x4210;
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_801061B4);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80106418);
/* Waits out a delay or a story flag, then moves to the next routine. */
void func_80106438(u8 *actor) {
    u16 *state = (u16 *)(actor + 0x328);
    s32 ready;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        if (actor[3] & 0x80) {
            actor[0xA] = 2;
        }
        actor[0xAC] = 0;
        *(s16 *)(actor + 0x32C) = 0x1E;
        *(s16 *)(actor + 0x330) = 0;
        actor[3] &= 0x7F;
    case 1:
        if ((s16)--state[2] < 0) {
            state[0] |= 1;
        }
        break;
    case 2:
        *(u16 *)(actor + 0x328) |= 0x20;
        if (actor[3] & 0x20) {
            ready = Sce_flag_test(*(u16 *)(actor + 0x362));
        } else {
            if (*(u32 *)(actor + 0x80) <= 0x31FFFF) {
                goto advance;
            }
            ready = *(s32 *)(actor + 0x33C) & 0xFFFFFF;
        }
        if (ready) {
        advance:
            actor[9] = 3;
            *(s16 *)(actor + 0xA) = 0;
        }
        break;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80106568);
#include "stage_effect_vec.h"
#include "stage_guard_state.h"
#ifndef ABS
#define ABS(x) ((x) < 0 ? -(x) : (x))
#endif
/* Walk forward; return to the start when the floor height changes too much. */
void func_80106694(u8 *actor) {
    GuardState *state = (GuardState *) (actor + 0x328);
    s16 height;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 1;
        *(s16 *) (actor + 0x330) = 0;
    case 1:
        if (*(s8 *) (actor + 0xA6) == 1) {
            Sound_call2(0xB0, actor + 0x14);
        }
        *(u16 *) (actor + 0x56) = (*(u16 *) (actor + 0x56) + *(u16 *) (actor + 0x66)) & 0xFFF;
        func_8002FEA4(actor, 0x34, 0, 0);
        state->hit = func_8004B414(actor);
        height = func_80048E6C(actor);
        *(s16 *) (actor + 0x16) = height;
        *(s32 *) (actor + 0x20) = height << 0x10;
        if (ABS(*(s16 *) (actor + 0x16) - *(s16 *) (actor + 0x2E)) > 0x20) {
            *(EffectVecS *) (actor + 0x14) = *(EffectVecS *) (actor + 0x2C);
            *(EffectVecL *) (actor + 0x1C) = *(EffectVecL *) (actor + 0x34);
            actor[9] = 1;
            *(s16 *) (actor + 0xA) = 0;
            if (state->flags & 0x10) {
                actor[0xE] = 4;
            } else {
                actor[0xE] = 2;
            }
        } else if (state->hit & 0xF00) {
            actor[9] = 1;
            *(s16 *) (actor + 0xA) = 0;
            if (state->flags & 0x10) {
                actor[0xE] = 4;
            } else {
                actor[0xE] = 2;
            }
        } else if (state->flags & 0x10) {
            state->flags |= 1;
        }
        break;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80106850);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80106B74);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80106E00);
/* Leap: rise for ten ticks, drift, and flag the landing. */
void func_80107108(u8 *work) {
    u8 *st = work + 0x328;

    switch (work[0xA]) {
    case 0:
        work[0xA] = 1;
        work[0xAC] = 6;
        M2C_FIELD(work, s16 *, 0x32C) = 0xA;
        M2C_FIELD(work, s16 *, 0x330) = 0;
        /* fallthrough */
    case 1:
        if (--M2C_FIELD(st, s16 *, 4) < 0) {
            work[0xA] = 2;
        } else {
            M2C_FIELD(work, s16 *, 0x46) = 0xA - M2C_FIELD(st, s16 *, 4);
        }
        /* fallthrough */
    case 2:
        func_8002FEA4(work, 0, M2C_FIELD(work, s16 *, 0x46) << 7, 0);
        if ((func_8004B414(work) & 0x1000) && M2C_FIELD(st, s16 *, 4) < 0) {
            M2C_FIELD(st, u16 *, 0) |= 1;
        }
        break;
    }
}

extern u8 D_80115AC4[];
extern u8 D_80115AC5[];

typedef struct {
    u16 flags, pad2;
    s16 timer;
    u8 pad6[0x48 - 6];
    s32 hit;
} BounceState_80103654;

/* Bounces the thrown actor a few times, then tracks the player. */
void func_80107208(u8 *actor) {
    BounceState_80103654 *state = (BounceState_80103654 *)(actor + 0x328);
    s32 turn;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 7;
        *(s16 *)(actor + 0x44) = -0x10;
        state->timer = D_80115AC4[0];
        *(s16 *)(actor + 0x330) = 0;
        state->flags &= 0xFFF7;
        if (*(s16 *)(actor + 0x6E) <= 0) {
            state->flags &= 0xFFFB;
        }
    case 1:
        if (state->timer < 0) {
            actor[0xA] = 2;
        }
    case 2:
        state->timer--;
        *(s16 *)(actor + 0x46) = (D_80115AC5[actor[0xB]] - state->timer) << 3;
        func_8002FEA4(actor, *(s16 *)(actor + 0x44) << 4, *(s16 *)(actor + 0x46) << 4, 0);
        state->hit = func_8004B414(actor);
        if (state->hit) {
            if (state->hit & 0xF00) {
                *(s16 *)(actor + 0x44) = 0;
            }
            if (state->hit & 0x1000) {
                Sound_call2(0xDE, actor + 0x14);
                actor[0xB] += 2;
                if (actor[0xB] < 0xA) {
                    actor[0xA] = 1;
                    *(s16 *)(actor + 0x44) = -0x10;
                    actor[0xAC]++;
                    state->timer = D_80115AC4[actor[0xB]];
                    state->flags |= 8;
                } else if (*(s16 *)(actor + 0x6E) <= 0) {
                    state->flags |= 1;
                } else {
                    actor[0xA] = 3;
                    actor[0xAC] = 0x11;
                    state->timer = 0x12;
                }
            }
        }
        break;
    case 3:
        if ((s16)--*(u16 *)(actor + 0x32C) < 0) {
            *(u16 *)(actor + 0x328) |= 9;
        } else {
            turn = func_80031BEC(actor + 0x14, &D_800B51C4, *(s16 *)(actor + 0x56), 0x80);
            *(s16 *)(actor + 0x36C) = turn;
            *(s16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + turn) & 0xFFF;
        }
        break;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80107440);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010770C);
#ifndef ABS
#define ABS(x) ((x) < 0 ? -(x) : (x))
#endif
s32 func_80031BEC(s32, s32, s16, M2C_UNK);
/* Chase the player for a while, staying on level ground. */
void func_801079B0(u8 *actor) {
    GuardState *state = (GuardState *) (actor + 0x328);
    s16 height;
    s16 turn;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 4;
        *(s16 *) (actor + 0x32C) = 0x2D;
        *(s16 *) (actor + 0x330) = ((u8 *) (*(s16 *) (actor + 0x32E) * 0x10 + D_80098844[actor[2]]))[0xA];
    case 1:
        if (*(s8 *) (actor + 0xA6) == 1) {
            Sound_call2(0xB5, actor + 0x14);
        }
        if ((s16) --state->timer <= 0) {
            state->reload = 0x2D;
            state->flags |= 1;
        }
        turn = ((s32 (*)(void *, void *, s32, s32)) func_80031BEC)(actor + 0x14, &D_800B51C4, *(s16 *) (actor + 0x56), 0x20);
        state->turn = turn;
        *(u16 *) (actor + 0x56) = (*(u16 *) (actor + 0x56) + turn) & 0xFFF;
        func_8002FEA4(actor, 0x34, 0, 0);
        state->hit = func_8004B414(actor);
        height = func_80048E6C(actor);
        *(s16 *) (actor + 0x16) = height;
        *(s32 *) (actor + 0x20) = height << 0x10;
        if (ABS(*(s16 *) (actor + 0x16) - *(s16 *) (actor + 0x2E)) > 0x20) {
            *(EffectVecS *) (actor + 0x14) = *(EffectVecS *) (actor + 0x2C);
            *(EffectVecL *) (actor + 0x1C) = *(EffectVecL *) (actor + 0x34);
        }
        break;
    }
}

extern u8 D_80115AE8[];

/* Choose the next move from a weighted table: straight, left, right or stop. */
s32 func_80107B60(u8 *work) {
    s16 sum = 0;
    s16 i;
    s32 roll = M2C_FIELD(work, u16 *, 0x32A) & 0xF;

    for (i = 0; i < 4; i++) {
        sum += D_80115AE8[i];
        if (roll < sum) {
            break;
        }
    }
    work[9] = 2;
    M2C_FIELD(work, s16 *, 0xA) = 0;
    switch (i) {
    case 0:
        M2C_FIELD(work, s16 *, 0x66) = 0;
        break;
    case 1:
        M2C_FIELD(work, s16 *, 0x66) = 0x10;
        break;
    case 2:
        M2C_FIELD(work, s16 *, 0x66) = -0x10;
        break;
    default:
        work[9] = 0;
        break;
    }
    return 1;
}

M2C_UNK func_8002FFC4(void *, void *, s16, M2C_UNK, s32, s32);
s8 *func_80031518();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80107C2C(void *arg0) {
    s8 *temp_v0;
    void *temp_a1;
    void *temp_a1_2;
    void *temp_s1;

    temp_v0 = func_80031518();
    temp_s1 = arg0 + 0x328;
    M2C_FIELD(arg0, s8 **, 0x374) = temp_v0;
    if (temp_v0 != NULL) {
        *temp_v0 = 1;
        if (M2C_FIELD(arg0, s16 *, 0x32E) == 0) {
            M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x374), s8 *, 2) = 6;
            M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x374), s8 *, 3) = 0;
            M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x374), s32 *, 0x20) = (s32) (M2C_FIELD(arg0, s32 *, 0x20) + 0xFFC40000);
            M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x374), s32 *, 0x9C) = 0x20;
            M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x374), s32 *, 0xA0) = 0x10;
            Sound_call2(0xB2, arg0 + 0x14);
        } else {
            M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x374), s8 *, 2) = 9;
            M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x374), s8 *, 3) = 3;
            M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x374), s32 *, 0x20) = (s32) (M2C_FIELD(arg0, s32 *, 0x20) + 0xFFB00000);
        }
        M2C_FIELD(M2C_FIELD(temp_s1, void **, 0x4C), s32 *, 0x1C) = (s32) M2C_FIELD(arg0, s32 *, 0x1C);
        M2C_FIELD(M2C_FIELD(temp_s1, void **, 0x4C), s32 *, 0x24) = (s32) M2C_FIELD(arg0, s32 *, 0x24);
        M2C_FIELD(M2C_FIELD(temp_s1, void **, 0x4C), u16 *, 0x64) = (u16) M2C_FIELD(arg0, u16 *, 0x56);
        temp_a1 = M2C_FIELD(temp_s1, void **, 0x4C);
        func_80030150(temp_a1 + 0x1C, temp_a1 + 0x14);
        temp_a1_2 = M2C_FIELD(temp_s1, void **, 0x4C);
        func_8002FFC4(temp_a1_2 + 0x14, temp_a1_2 + 0x1C, (s16) M2C_FIELD(temp_a1_2, u16 *, 0x64), 0x6E0, 0, 0);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80107D64);

extern void (*D_80115AF4[])(UpdateActor *);

/* Save the previous pose, run the handler for this kind of actor and draw its shadow. */
void func_80108028(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_80115AF4[actor->pad3[0]](actor);
    if (actor->flags & 2) {
        func_8002C8CC(actor, 12, 0x200, 0);
    }
}

void func_8002F9C4(u8 *, s32);
void func_80036478(u8 *, s32, s32);
typedef struct { u8 b[8]; } Bytes8_80106974;
void func_80108C70(Bytes8_80106974 *, s32, s32, s32, s32);
extern u8 D_80115B10[];
extern u8 D_80115B1C[];

/* Initialises the actor, its trail point offset and its health-like value. */
void func_801080F4(u8 *actor) {
    Bytes8_80106974 out;
    s32 value;

    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s16 *)(actor + 0x64) = 0x40;
    actor[0] |= 6;
    func_8002F9C4(actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s32 *)(actor + 0x20) = (*(s16 *)(actor + 0x16) = func_80048E6C(actor)) << 16;
    *(void **)(actor + 0x78) = D_80115B1C;
    *(void **)(actor + 0x10) = D_80115B10;
    *(s16 *)(actor + 0x44) = 0xA;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x48) = 0;
    actor[0x74] = 0;
    *(s16 *)(actor + 0x308) = 0;
    *(Bytes8_80106974 *)(actor + 0x310) = *(Bytes8_80106974 *)(actor + 0x14);
    *(s16 *)(actor + 0x318) = -0x30;
    *(s16 *)(actor + 0x31A) = -0x48;
    *(s16 *)(actor + 0x31E) = 0x48;
    *(s16 *)(actor + 0x31C) = 0;
    *(s32 *)(actor + 0x30C) = 0x08880000;
    *(s16 *)(actor + 0x30A) = 0;
    func_80036478(actor + 0x328, 0, -0x60);
    func_80108C70(&out, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x318), *(s16 *)(actor + 0x31A), *(s16 *)(actor + 0x31C));
    *(Bytes8_80106974 *)(actor + 0x310) = out;
    *(u16 *)(actor + 0x310) += *(u16 *)(actor + 0x14);
    *(u16 *)(actor + 0x312) += *(u16 *)(actor + 0x16);
    *(u16 *)(actor + 0x314) += *(u16 *)(actor + 0x18);
    value = D_80098844[actor[2]][8];
    actor[9] = 0;
    *(s16 *)(actor + 0x6E) = value;
    *(s16 *)(actor + 0xB0) = value;
    *(s16 *)(actor + 0xB2) = value;
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80108290);
/* Actor update: records the previous action, runs the state routine, then sends the sprite and clears a timer. */
extern s32 (*D_80115AFC[])();

void func_801086C8(UpdateActor *arg0) {
    u8 *s1;
    u16 flags;

    arg0->prevAction = arg0->action;
    s1 = (u8 *)arg0 + 0x308;
    arg0->x15E = 0x4210;
    if (arg0->routine != 0) {
        if (func_8003648C((u8 *)arg0 + 0x328, arg0) != 0) {
            flags = *(u16 *)s1 | 1;
        } else {
            flags = *(u16 *)s1 & 0xFFFE;
        }
        *(u16 *)((u8 *)arg0 + 0x308) = flags;
    }
    D_80115AFC[arg0->routine](arg0);
    if (arg0->routine == 0) {
        func_80051B68(arg0, 1, -1, 0x01000000);
    } else {
        func_800341BC(s1 + 8, *(s16 *)(s1 + 0x16), 0, 0x8000, arg0->x1, s1 + 0x18, *(s32 *)(s1 + 4), 0, 0);
    }
    if (arg0->prevAction == arg0->action) {
        func_80032488(arg0);
    }
    *(s32 *)(s1 + 0x18) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_801087E0);
M2C_UNK func_80108C08();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80108940(void *arg0) {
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
    func_80108C08();
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_801089B0);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80108A8C);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80108B04);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80108B24);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80108B70);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80108C08);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80108C70);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80108D50);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80108E68);
extern u8 D_80115B28[];
void func_8003354C(void *);
void func_801091D8(void *);

/* Initialises the enemy from its kind table and picks its opening routine. */
void func_80109040(u8 *actor) {
    u8 *state;

    func_8003354C(actor);
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    actor[0] |= 2;
    func_8002F9C4(actor, 0);
    *(s32 *)(actor + 0x158) = 0x01000100;
    *(s32 *)(actor + 0x15C) = 0x100;
    *(void **)(actor + 0x78) = D_80115B28;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x70) = 0;
    *(s32 *)(actor + 0x74) = 0;
    actor[0x386] = 0;
    actor[0x73] = D_80098844[actor[2]][0xA];
    *(s16 *)(actor + 0xC8) = D_80098844[actor[2]][0xB];
    actor[0x1DC] = 0;
    *(s16 *)(actor + 0x1D8) = 0;
    actor[0x1DD] = 0x1E;
    actor[0x67] = 0;
    actor[0xCA] = 0;
    func_80036478(actor + 0x368, 5, -0x60);
    state = actor + 0x348;
    *(s16 *)(actor + 0xB2) = *(s16 *)(actor + 0xB0) = *(s16 *)(actor + 0x6E) = D_80098844[actor[2]][8] << 4;
    actor[8] = 1;
    if (actor[3] == 0) {
        *(s16 *)(actor + 0x44) = 0x50;
        actor[9] = 0;
        actor[0xA] = 0;
        actor[0xF] = 0;
        actor[0xAC] = 1;
        actor[0x385] = 0x78;
        actor[0x384] = 0;
    } else {
        actor[8] = 3;
        *(s16 *)(actor + 0x44) = 0x1E0;
        actor[0xAC] = 0;
        actor[0x385] = 0x78;
        actor[0x384] = 0;
    }
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s16 *)(actor + 0x4E) = 0x30;
    func_800322A8(actor, actor[0xAC], 0);
    *(s32 *)(state + 8) = 0;
    func_801091D8(actor);
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_801091D8);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80109AEC);
/* Mode check: reset to the held state when the timer is low or the mode is 0x21D, else run the common update; a type-2 actor clears its flag. */
extern u16 D_800C1B60;

void func_80109B0C(UpdateActor *arg0) {
    u8 *s1;

    s1 = (u8 *)arg0 + 0x64;
    if (*(u32 *)((u8 *)arg0 + 0x80) <= 0x80000 || D_800C1B60 == 0x21D) {
        *((u8 *)arg0 + 0x8) = 1;
        *((u8 *)arg0 + 0x9) = 5;
        *((u8 *)arg0 + 0xA) = 0;
        *((u8 *)arg0 + 0xAC) = 6;
        func_800322A8(arg0, 6, 0);
        *((u8 *)arg0 + 0xCA) = *((u8 *)arg0 + 0xCA) | 0x40;
    } else {
        func_80032488(arg0);
    }
    if (*((u8 *)arg0 + 0x3) == 2) {
        *(s16 *)((u8 *)arg0 + 0x15E) = -0x8000;
        s1[2] = 0;
        s1[1] = 0;
        s1[0] = 0;
    }
}

extern void (*D_80115B68[])(u8 *);
/* Run the current state, then fade the colour of variant 2. */
void func_80109BC8(u8 *actor) {
    u16 r;
    u16 g;
    u16 b;

    D_80115B68[actor[0xA]](actor);
    if (actor[3] == 2) {
        r = actor[0x64] & 0x1F;
        g = actor[0x65] & 0x1F;
        b = actor[0x66] & 0x1F;
        M2C_FIELD(actor, u16 *, 0x15E) = r | (g << 5) | (b << 0xA);
        actor[0x64] -= 4;
        actor[0x65] -= 4;
        if ((s8) actor[0x64] < 0) {
            actor[0x64] = 0;
            actor[0x65] = 0;
            M2C_FIELD(actor, u16 *, 0x15E) |= 0x8000;
        }
        if (M2C_FIELD(actor, s16 *, 0x15E) & 0x8000) {
            if ((s8) --actor[0x66] < 0) {
                actor[0x66] = 0;
            }
        }
    }
}

s32 func_80109F90(void *);

/* Walk; turn around when blocked, or stop at the end of a walk cycle. */
void func_80109CB4(u8 *work) {
    s32 unused[1];

    if (M2C_FIELD(work, s32 *, 0xC4) & 0xF00) {
        M2C_FIELD(work, s16 *, 0x380) = (M2C_FIELD(work, u16 *, 0x56) + 0x800) & 0xFFF;
        work[0xA] = 5;
        if (M2C_FIELD(work, s16 *, 0x56) > M2C_FIELD(work, s16 *, 0x380)) {
            work[0xAC] = 0xE;
        } else {
            work[0xAC] = 0xD;
        }
        func_800322A8(work, work[0xAC], 0);
        func_80109F90(work);
        return;
    }
    func_8002FEA4((void *)work, M2C_FIELD(work, s16 *, 0x44), 0, 0);
    if (M2C_FIELD(work, s8 *, 0x385) == 0) {
        if (M2C_FIELD(work, s8 *, 0xA6) == 1) {
            if (!(M2C_FIELD(work, u16 *, 0x1DA) & 1)) {
                if (M2C_FIELD(work, s8 *, 0xF) == 0) {
                    work[0x384]++;
                }
                if (work[0x384] != 1) {
                    work[0x385] = 0x78;
                    work[0xF] = 0;
                    return;
                }
            }
            work[0xA] = 3;
            M2C_FIELD(work, s8 *, 0xD) = -0x80;
            work[0xE] = 0;
            work[0xF] = 3;
            M2C_FIELD(work, ActorVector *, 0x378) = M2C_FIELD(work, ActorVector *, 0x14);
            M2C_FIELD(work, u16 *, 0x380) = M2C_FIELD(work, u16 *, 0x56);
            work[0x385] = 0xA;
            work[0x384] = 0;
        }
    } else {
        M2C_FIELD(work, s8 *, 0x385)--;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80109E1C(void *arg0) {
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
void func_80109EA4(void *arg0) {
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

/* Picks the turning motion from a status bit. */
void func_80109F08(u8 *actor) {
    actor[0xA] = 1;
    actor[0x385] = 0xA;
    if (*(u16 *)(actor + 0x1DA) & 1) {
        actor[0xE] = 0;
        actor[0xAC] = 0xD;
    } else {
        actor[0xE] = 1;
        actor[0xAC] = 0xE;
    }
    func_800322A8(actor, actor[0xAC], 0);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80109F60(void *arg0) {
    s8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, s8 *, 0x385);
    if (temp_v0 == 0) {
        M2C_FIELD(arg0, s8 *, 0xA) = 1;
        return;
    }
    M2C_FIELD(arg0, s8 *, 0x385) = (s8) (temp_v0 - 1);
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80109F90);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010A02C);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010A138);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010A248(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xAC) = 0;
    func_800322A8(arg0, 0, 0);
    M2C_FIELD(arg0, s8 *, 0x385) = 0xA;
    M2C_FIELD(arg0, s8 *, 0x1DE) = 0x5A;
    M2C_FIELD(arg0, s8 *, 0xA) = 1;
    M2C_FIELD(arg0, s8 *, 0x387) = 1;
}

/* Turn toward the player until the wait ends, then start walking. */
void func_8010A298(u8 *work) {
    s8 state;

    M2C_FIELD(work, s8 *, 0x387) = 1;
    if (M2C_FIELD(work, s8 *, 0x385) != 0) {
        M2C_FIELD(work, s8 *, 0x385)--;
        M2C_FIELD(work, u16 *, 0x56) = (M2C_FIELD(work, u16 *, 0x56) + func_80031BEC(work + 0x14, &D_800B51C4, M2C_FIELD(work, s16 *, 0x56), 0x80)) & 0xFFF;
    } else {
        state = 2;
        work[0xAC] = state;
        func_800322A8(work, 2, 0);
        if (work[3] == 2) {
            work[0x387] = 7;
            work[0x64] = 0;
            work[0x65] = 0;
            work[0x66] = 0;
        }
        M2C_FIELD(work, s16 *, 0x44) = 0x1E0;
        work[0xA] = state;
        M2C_FIELD(work, s16 *, 0x382) = 0x10;
    }
}

s32 func_80031DCC(void *, s32, s32, void *, s32, s32);
void func_8010A02C(void *);
void func_8010A4D0(u8 *);
void func_8010A5F8(void *);
extern u8 D_800B51CC[];
extern s16 D_800B5206;
/* Watch for the player and pick the attack while the timer runs. */
void func_8010A360(u8 *actor) {
    if ((func_80031DCC(actor + 0x1C, *(s16 *) (actor + 0x56), 0x400, D_800B51CC, D_800B5206, 0x400) == 0 ||
         actor[0x1DE] == 0)) {
        if (actor[3] == 2 && actor[0x1DE] == 0) {
            actor[9] = 5;
            actor[0xA] = 0;
            actor[0xAC] = 6;
            func_800322A8(actor, 6, 0);
            actor[0xCA] |= 0x40;
        } else {
            actor[0xA] = 3;
            actor[0x385] = 0x14;
            actor[0xCB] = 0;
            actor[0xCA] |= 0x80;
            func_8010A4D0(actor);
        }
    } else {
        actor[0x1DE]--;
        if (*(u32 *) (actor + 0x80) <= 0x1387F) {
            actor[0xAC] = 4;
            actor[9] = 2;
            actor[0xCA] |= 2;
            func_800322A8(actor, actor[0xAC], 0);
            Sound_call2(0x15B, actor + 0x14);
            *(u16 *) (actor + 0xC8) = D_80098844[actor[2]][0xC];
            func_8010A5F8(actor);
        } else {
            func_8010A02C(actor);
        }
    }
}

/* Turns back on hitting a wall, otherwise keeps moving. */
void func_8010A4D0(u8 *actor) {
    if (*(s32 *)(actor + 0xC4) & 0xF00) {
        *(s16 *)(actor + 0x44) = 0x50;
        actor[0xA] = 5;
        actor[9] = 0;
        *(s16 *)(actor + 0x380) = (*(u16 *)(actor + 0x56) + 0x800) & 0xFFF;
        if (*(s16 *)(actor + 0x380) < *(s16 *)(actor + 0x56)) {
            actor[0xAC] = 0xE;
        } else {
            actor[0xAC] = 0xD;
        }
        func_800322A8(actor, actor[0xAC], 0);
        func_80109F90(actor);
    } else if (*(s8 *)(actor + 0x385) != 0) {
        func_8002FEA4(actor, *(s16 *)(actor + 0x44), 0, 0);
        actor[0x385]--;
    } else if (*(s8 *)(actor + 0xA6) != 1) {
        func_8002FEA4(actor, *(s16 *)(actor + 0x44), 0, 0);
    } else {
        actor[9] = 0;
        *(s16 *)(actor + 0x44) = 0x50;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010A5C4(void *arg0) {
    s8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, s8 *, 0x385);
    if (temp_v0 != 0) {
        M2C_FIELD(arg0, s8 *, 0x385) = (s8) (temp_v0 - 1);
        return;
    }
    M2C_FIELD(arg0, s8 *, 9) = 0;
    M2C_FIELD(arg0, s16 *, 0x44) = 0x50;
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010A5F8);

void func_8010A74C(u8 *work) {
    D_80115B98[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010A788);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010A830(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA6) == 2) {
        M2C_FIELD(arg0, s8 *, 0xA) = 2;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010A84C(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0x395) = (u8) (M2C_FIELD(arg0, u8 *, 0x395) + 8);
    if (M2C_FIELD(arg0, s8 *, 0xA6) == 1) {
        M2C_FIELD(arg0, s8 *, 0xA) = 3;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010A874(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0x395) - 8;
    M2C_FIELD(arg0, u8 *, 0x395) = temp_v0;
    if ((u32) (temp_v0 & 0xFF) < 0x21U) {
        M2C_FIELD(arg0, s8 *, 0xA) = 4;
        M2C_FIELD(arg0, u8 *, 0xCA) = (u8) (M2C_FIELD(arg0, u8 *, 0xCA) & 0xFD);
    }
}

/* On animation end, choose the next state for this variant. */
void func_8010A8AC(u8 *actor) {
    u8 *state = actor + 0x348;
    u8 *motion = actor + 0xC4;

    if (*(s8 *) (actor + 0xA7) == -1) {
        actor[0x386] = 0x3C;
        if (actor[3] != 2) {
            actor[9] = 0;
            actor[0xA] = 6;
        } else {
            actor[9] = 8;
            actor[0xA] = 0;
        }
        if (motion[6] & 0x80) {
            motion[7] = 0;
            motion[6] |= 0x80;
        }
        *(s16 *) (state + 0x3A) = 0x10;
        actor[0xAC] = 1;
        func_800322A8(actor, 1, 0);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010A948);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010AA10);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010AAFC);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010AC08);
M2C_UNK Sound_call2(M2C_UNK, void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010ADEC(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA6) == 1) {
        M2C_FIELD(arg0, s16 *, 0x46) = -0x200;
        M2C_FIELD(arg0, s8 *, 0xA) = 1;
        M2C_FIELD(arg0, s8 *, 0x74) = 1;
        Sound_call2(0x15F, arg0 + 0x14);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010AE34);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010AED0(void *arg0) {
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

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010AF40);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010B214);
extern s32 (*D_80115BC0[])();

/* Run the state handler, then fade the actor's tint out step by step. */
void func_8010B29C(u8 *work) {
    s8 delay;

    D_80115BC0[work[0xA]]();
    delay = M2C_FIELD(work, s8 *, 0x387);
    if (delay == 0) {
        M2C_FIELD(work, s16 *, 0x15E) = (M2C_FIELD(work, s8 *, 0x64) & 0x1F) | ((M2C_FIELD(work, s8 *, 0x65) & 0x1F) << 5) | ((M2C_FIELD(work, s8 *, 0x66) & 0x1F) << 10);
        M2C_FIELD(work, s8 *, 0x64) -= 4;
        M2C_FIELD(work, s8 *, 0x65) -= 4;
        if (M2C_FIELD(work, s8 *, 0x64) < 0) {
            M2C_FIELD(work, s8 *, 0x64) = 0;
            M2C_FIELD(work, s8 *, 0x65) = 0;
            M2C_FIELD(work, s16 *, 0x15E) |= 0x8000;
        }
        if (M2C_FIELD(work, s16 *, 0x15E) & 0x8000) {
            if (--M2C_FIELD(work, s8 *, 0x66) < 0) {
                M2C_FIELD(work, s8 *, 0x66) = 0;
            }
        }
    } else {
        M2C_FIELD(work, s8 *, 0x387) = delay - 1;
        M2C_FIELD(work, s16 *, 0x15E) = 0x4210;
    }
}

/* Starts the hit reaction on the side chosen by a status bit and tints the actor. */
void func_8010B39C(u8 *actor) {
    u8 *state = actor + 0x348;
    u8 *tint = actor + 0x64;

    if (*(u16 *)(actor + 0x1DA) & 1) {
        actor[0xAC] = 0xD;
        func_800322A8(actor, 0xD, 0);
        actor[0xE] = 0;
        *(u16 *)(actor + 0x380) = *(u16 *)(actor + 0x56);
    } else {
        actor[0xAC] = 0xE;
        func_800322A8(actor, 0xE, 0);
        actor[0xE] = 1;
        *(u16 *)(actor + 0x380) = *(u16 *)(actor + 0x56);
    }
    actor[0xA] = 1;
    state[0x3F] = 1;
    tint[0] = 0x10;
    tint[1] = 0x10;
    tint[2] = 0x10;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010B450(void *arg0) {
    func_80109E1C(arg0);
    M2C_FIELD(arg0, s8 *, 0x387) = 1;
    M2C_FIELD(arg0, s8 *, 0x64) = 0x10;
    M2C_FIELD(arg0, s8 *, 0x65) = 0x10;
    M2C_FIELD(arg0, s8 *, 0x66) = 0x10;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010B490(void *arg0) {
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

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010B4F8);
/* Turn toward the stored heading, then switch state when it is reached. */
void func_8010B5B0(u8 *actor) {
    s16 heading = *(s16 *) (actor + 0x56);
    s16 target = *(s16 *) (actor + 0x380);

    if (heading == target) {
        *(s16 *) (actor + 0x44) = 0x50;
        actor[9] = 0;
        actor[0xA] = 0;
        actor[0xF] = 0;
        actor[0x384] = 0;
        actor[0xAC] = 1;
        actor[0xCA] &= 0xFE;
        func_800322A8(actor, 1, 0);
    } else if (target < heading) {
        *(s16 *) (actor + 0x56) = heading - 0x80;
    } else {
        *(s16 *) (actor + 0x56) = heading + 0x80;
    }
    *(u16 *) (actor + 0x56) &= 0xFFF;
}

s32 func_8004B414(UpdateActor *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010B650(UpdateActor *arg0) {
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

void func_8010B6D8(u8 *work) {
    D_80115BD4[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010B714);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010B840);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010B98C);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010BBBC);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010BC50);
/* Check the ground and walls, stepping back if the floor height changed. */
void func_8010BCD8(UpdateActor *actor) {
    u8 *st = (u8 *)actor + 0x348;
    s32 y;

    M2C_FIELD(actor, s32 *, 0x35C) = 0;
    if (func_8004B414(actor) & 0xF00) {
        M2C_FIELD(actor, s32 *, 0x35C) |= 1;
    }
    if ((s8)actor->x74 == 0) {
        y = func_80048E6C((u8 *)actor);
        if (y != actor->prevPos.y) {
            if ((s8)actor->pad75[0] == 0) {
                actor->pos = actor->prevPos;
                actor->fixed = actor->prevFixed;
                M2C_FIELD(actor, s32 *, 0x35C) |= 4;
            }
        } else {
            actor->pos.y = y;
            actor->fixed.y = y << 16;
        }
        M2C_FIELD(st, s32 *, 0x14) |= 2;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010BDD0);
M2C_UNK func_8010BDD0();
M2C_UNK func_8010C524();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010BE08(void *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x37C) - 1;
    M2C_FIELD(arg0, u16 *, 0x37C) = temp_v0;
    if (!(temp_v0 & 0xFFFF)) {
        func_8010C524();
        return;
    }
    func_8010BDD0();
}

M2C_UNK func_8010BDD0(void *);
M2C_UNK func_8010C50C(void *);
M2C_UNK func_8010C550();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010BE54(void *arg0) {
    u16 temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x35C) & 5) {
        func_8010C550();
        return;
    }
    temp_v0 = M2C_FIELD(arg0, u16 *, 0x37E) - 1;
    M2C_FIELD(arg0, u16 *, 0x37E) = temp_v0;
    if (!(temp_v0 & 0xFFFF)) {
        func_8010C50C(arg0);
        return;
    }
    func_8002FEA4(arg0, (s32) M2C_FIELD(arg0, s16 *, 0x44), (s32) M2C_FIELD(arg0, s16 *, 0x46), (s32) M2C_FIELD(arg0, s16 *, 0x48));
    func_8010BDD0(arg0);
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010BEE4);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010BF48);

void func_8010C02C(u8 *work) {
    D_80115C10[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010C068);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010C148);
M2C_UNK func_8010C584();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010C280(void *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x380) - 1;
    M2C_FIELD(arg0, u16 *, 0x380) = temp_v0;
    if (!(temp_v0 & 0xFFFF)) {
        func_8010C584();
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010C2BC);

void func_8010C39C(u8 *work);
void func_8010C41C(u8 *work);

/* Runs the setup step first and the update step afterwards. */
void func_8010C35C(u8 *work) {
    if (work[0xA] == 0) {
        func_8010C39C(work);
    } else {
        func_8010C41C(work);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010C39C);
M2C_UNK func_8010C490();
M2C_UNK func_8010C4B4(u8 *);
M2C_UNK func_8010C550(u8 *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010C41C(u8 *work) {
    func_8010C490();
    if (M2C_FIELD(work, s8 *, 0x74) == 0) {
        if (M2C_FIELD(work, u8 *, 9) == 6) {
            M2C_FIELD(work, s8 *, 0xAC) = 4;
            M2C_FIELD(work, u8 *, 9) = 7U;
            M2C_FIELD(work, s8 *, 0xA) = 0;
            return;
        }
        func_8010C550(work);
        return;
    }
    func_8010C4B4(work);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_8010C490(void *arg0) {
    s32 temp_v0;

    temp_v0 = M2C_FIELD(arg0, s32 *, 0x35C) & 1;
    if (temp_v0 != 0) {
        M2C_FIELD(arg0, s16 *, 0x44) = 0;
        M2C_FIELD(arg0, s16 *, 0x48) = 0;
    }
    return temp_v0;
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010C4B4);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010C504);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010C50C);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010C524);

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_8010C550(u8 *arg0) {
    s16 temp_v0;

    if (M2C_FIELD(arg0, u8 *, 0xAC) != 1) {
        M2C_FIELD(arg0, u8 *, 0xAC) = 1U;
    }
    M2C_FIELD(arg0, s8 *, 9) = 2;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    temp_v0 = (M2C_FIELD(arg0, u16 *, 0x56) + 0x800) & 0xFFF;
    M2C_FIELD(arg0, s16 *, 0x384) = temp_v0;
    return (s32) temp_v0;
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010C584);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010C5B4);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010C5D4);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010C70C);
M2C_UNK func_8010D984(s32, s32);
M2C_UNK func_8010DB28(s32);
M2C_UNK func_8010DEF8(s32);
extern s32 (*D_80115C2C[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010C830(s32 arg0) {
    s16 temp_v0;
    s16 temp_v1;
    s32 var_a1;
    u16 var_v0;
    void *temp_s1;

    temp_s1 = arg0 + 0x328;
    if (func_8003648C(arg0 + 0x350, arg0) != 0) {
        var_v0 = M2C_FIELD(arg0, u16 *, 0x32C) | 0x20;
    } else {
        var_v0 = M2C_FIELD(arg0, u16 *, 0x32C) & 0xFFDF;
    }
    M2C_FIELD(arg0, u16 *, 0x32C) = var_v0;
    if (M2C_FIELD(temp_s1, u16 *, 4) & 2) {
        func_8010DEF8(arg0);
    }
    D_80115C2C[M2C_FIELD(arg0, u8 *, 9)](arg0);
    temp_v1 = M2C_FIELD(arg0, s16 *, 0x2C);
    var_a1 = 0;
    if (temp_v1 < -0x500) {
        var_a1 = M2C_FIELD(arg0, s16 *, 0x14) >= -0x500;
    }
    if ((temp_v1 >= -0x2FF) && (M2C_FIELD(arg0, s16 *, 0x14) < -0x2FF)) {
        var_a1 = 2;
    }
    if ((M2C_FIELD(arg0, s16 *, 0x2C) >= 0x101) && (M2C_FIELD(arg0, s16 *, 0x14) < 0x101)) {
        var_a1 = 3;
    }
    if ((M2C_FIELD(arg0, s16 *, 0x2C) < -0x100) && (M2C_FIELD(arg0, s16 *, 0x14) >= -0x100)) {
        var_a1 = 4;
    }
    if (var_a1 != 0) {
        func_8010D984(arg0, var_a1 - 1);
    }
    if (M2C_FIELD(temp_s1, u16 *, 4) & 1) {
        func_8010DB28(arg0);
        M2C_FIELD(arg0, s16 *, 0xA) = 0;
        M2C_FIELD(temp_s1, u16 *, 4) = (u16) (M2C_FIELD(temp_s1, u16 *, 4) & 0xFFFE);
    }
    temp_v0 = M2C_FIELD(temp_s1, s16 *, 0xE);
    if (temp_v0 != 0) {
        M2C_FIELD(temp_s1, s16 *, 0xE) = (s16) (temp_v0 - 1);
    }
    M2C_FIELD(temp_s1, s32 *, 0x18) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010C9CC);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010CAA4(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xAC) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010CAAC);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010CB98);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010CDB0);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010D1E4);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010D374);
M2C_UNK func_8010D8FC(void *);
M2C_UNK func_8010DA30(void *, M2C_UNK, M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D6C0(void *arg0) {
    u16 temp_v0;
    u8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 0xB);
    switch (temp_v1) {                              /* irregular */
    case 0:
        M2C_FIELD(arg0, s8 *, 0xAC) = 5;
        M2C_FIELD(arg0, u8 *, 0xB) = 1U;
        return;
    case 1:
        if (M2C_FIELD(arg0, s8 *, 0xA7) == -1) {
            M2C_FIELD(arg0, u16 *, 0x330) = 0x3CU;
            M2C_FIELD(arg0, s8 *, 0xAC) = 6;
            M2C_FIELD(arg0, u8 *, 0xB) = 2U;
            return;
        }
        return;
    case 2:
        func_8010DA30(arg0, 2, 0x10);
        if (!(M2C_FIELD(arg0, u16 *, 0x330) & 0xF)) {
            func_8010D8FC(arg0);
        }
        temp_v0 = M2C_FIELD(arg0, u16 *, 0x330) - 1;
        M2C_FIELD(arg0, u16 *, 0x330) = temp_v0;
        if ((temp_v0 << 0x10) == 0) {
            M2C_FIELD(arg0, s8 *, 0xAC) = 7;
            M2C_FIELD(arg0, u8 *, 0xB) = 3U;
            return;
        }
        break;
    case 3:
        if (M2C_FIELD(arg0, s8 *, 0xA7) == -1) {
            M2C_FIELD(arg0, u16 *, 0x32C) = (u16) (M2C_FIELD(arg0, u16 *, 0x32C) | 1);
        }
        break;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D7D8(void *arg0) {
    u8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 0xB);
    switch (temp_v1) {                              /* irregular */
    case 0:
        M2C_FIELD(arg0, s8 *, 0xAC) = 3;
        M2C_FIELD(arg0, u8 *, 0xB) = 1U;
        return;
    case 1:
        if (M2C_FIELD(arg0, s8 *, 0xA7) == -1) {
            M2C_FIELD(arg0, u16 *, 0x32C) = (u16) (M2C_FIELD(arg0, u16 *, 0x32C) | 1);
        }
        return;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D834(void *arg0) {
    u8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 0xB);
    switch (temp_v1) {                              /* irregular */
    case 0:
        M2C_FIELD(arg0, s8 *, 0xAC) = 4;
        M2C_FIELD(arg0, u8 *, 0xB) = 1U;
        return;
    case 1:
        if (M2C_FIELD(arg0, s8 *, 0xA7) == -1) {
            M2C_FIELD(arg0, u16 *, 0x32C) = (u16) (M2C_FIELD(arg0, u16 *, 0x32C) | 1);
        }
        return;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010D890);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010D8FC);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010D984);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010D9F8);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010DA30);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010DB28);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010DCCC);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010DDD0);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010DEF8);
extern void (*D_80115C58[])(u8 *);

/* Runs the current step, then updates the actor and its face. */
void func_8010E03C(u8 *actor) {
    WideFaceAnim *face = (WideFaceAnim *)(actor + 0x500);

    D_80115C58[actor[9]](actor);
    if (*(s8 *)(actor + 0xD) == 0) {
        func_80032488((UpdateActor *)actor);
    }
    func_8010E5DC(actor, face);
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010E0B0);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010E1AC);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010E28C);
extern s32 D_800C4C58;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E304(void *arg0) {
    ChannelPair *temp_s1;

    temp_s1 = arg0 + 0x500;
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        func_800322A8(arg0, 0x11, 0);
        M2C_FIELD(arg0, s8 *, 0x10B) = -1;
        M2C_FIELD(arg0, s8 *, 0x117) = -1;
        M2C_FIELD(arg0, s8 *, 0x143) = 0;
        M2C_FIELD(arg0, s8 *, 0x147) = 0;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
    switch (D_800C4C58) {                           /* irregular */
    case 0xBF:
        func_8010E594((s32) arg0, temp_s1, 2);
        return;
    case 0xC9:
        func_8010E594((s32) arg0, temp_s1, 3);
        return;
    case 0xCD:
        func_8010E594((s32) arg0, temp_s1, 4);
        M2C_FIELD(arg0, s8 *, 0x14B) = 0;
        M2C_FIELD(arg0, s8 *, 0x14F) = 0;
        return;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010E3EC);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010E454);

extern s32 D_80115D54[];
extern s32 D_80115D78[];

/* Resets both channels and selects their scripts by index. */
void func_8010E594(s32 unused, ChannelPair *channels, s32 index) {
    channels->first.timer = 0;
    channels->first.step = 0;
    channels->second.timer = 0;
    channels->second.step = 0;
    channels->second.current = -1;
    channels->first.current = -1;
    channels->firstScript = D_80115D54[index];
    channels->secondScript = D_80115D78[index];
}

s32 func_8002D404(s32, s32, s32, s32);
void func_8002D320(void *, s32, s32);

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_8010E5DC(u8 *actor, WideFaceAnim *face) {
    s16 next;

    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x3FFF) {
        if (next == 0x7FFF) {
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
    if (next != 0x3FFF) {
        if (next == 0x7FFF) {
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

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010E728);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010E800);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E8A0(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xE) == 0) {
        M2C_FIELD(arg0, u16 *, 0x16) = (u16) (M2C_FIELD(arg0, u16 *, 0x16) - 6);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E8C8(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        func_800322A8(arg0, 1, 0);
        M2C_FIELD(arg0, u8 *, 0xD) = 0U;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
    if (M2C_FIELD(arg0, u8 *, 0xA4) == 0x56) {
        M2C_FIELD(arg0, u8 *, 0xD) = (u8) (M2C_FIELD(arg0, u8 *, 0xD) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E934(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xE) == 0) {
        M2C_FIELD(arg0, u16 *, 0x16) = (u16) (M2C_FIELD(arg0, u16 *, 0x16) + 3);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E95C(void *arg0) {
    u16 var_v0;
    u16 var_v0_2;
    u8 temp_v1;
    u8 temp_v1_2;

    temp_v1 = M2C_FIELD(arg0, u8 *, 0xA4);
    if (temp_v1 < 0x5EU) {
        var_v0 = M2C_FIELD(arg0, u16 *, 0x16) + 5;
        goto block_4;
    }
    if (temp_v1 < 0x6FU) {
        var_v0 = M2C_FIELD(arg0, u16 *, 0x16) - 1;
block_4:
        M2C_FIELD(arg0, u16 *, 0x16) = var_v0;
    }
    temp_v1_2 = M2C_FIELD(arg0, u8 *, 0xA4);
    if (temp_v1_2 < 0x67U) {
        var_v0_2 = M2C_FIELD(arg0, u16 *, 0x18) + 0xB;
        goto block_9;
    }
    if (temp_v1_2 < 0x6FU) {
        var_v0_2 = M2C_FIELD(arg0, u16 *, 0x18) - 0x10;
block_9:
        M2C_FIELD(arg0, u16 *, 0x18) = var_v0_2;
    }
}

void func_8010E9DC(u8 *work) {
    D_80115DB0[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010EA18);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010EB70);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010ED0C);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010EE98);
/* Check the ground and walls, stepping back if the floor height changed. */
void func_8010EFF8(UpdateActor *actor) {
    u8 *st = (u8 *)actor + 0x4E0;
    s32 y;

    M2C_FIELD(actor, s32 *, 0x4e0) = 0;
    if (func_8004B414(actor) & 0xF00) {
        M2C_FIELD(actor, s32 *, 0x4e0) |= 1;
    }
    if ((s8)actor->x74 == 0) {
        y = func_80048E6C((u8 *)actor);
        if (y != actor->prevPos.y) {
            if ((s8)actor->pad75[0] == 0) {
                actor->pos = actor->prevPos;
                actor->fixed = actor->prevFixed;
                M2C_FIELD(actor, s32 *, 0x4e0) |= 4;
            }
        } else {
            actor->pos.y = y;
            actor->prevFixed.y = y << 16;
        }
        M2C_FIELD(st, s32 *, 0x0) |= 2;
    }
}

M2C_UNK func_8010F888();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F0F0(void) {
    func_8010F888();
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010F110);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010F268);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010F424);
M2C_UNK func_8010F888();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F4C4(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA7) != 0) {
        func_8010F888();
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010F4F4);

void func_8010F5AC(u8 *work) {
    D_80115E10[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010F5E8);
M2C_UNK func_8010F9AC();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F660(void *arg0) {
    func_8010F9AC();
    func_8002FEA4(arg0, (s32) M2C_FIELD(arg0, s16 *, 0x44), (s32) M2C_FIELD(arg0, s16 *, 0x46), (s32) M2C_FIELD(arg0, s16 *, 0x48));
    M2C_FIELD(arg0, s16 *, 0x46) = (s16) ((u16) M2C_FIELD(arg0, s16 *, 0x46) + M2C_FIELD(arg0, u16 *, 0x4E));
    if (M2C_FIELD(arg0, s8 *, 0xA7) != 0) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 8;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010F6C8);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010F7BC);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010F888);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F8B8(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xAC) = 2;
    M2C_FIELD(arg0, s16 *, 0x48) = 0;
    M2C_FIELD(arg0, s16 *, 0x46) = 0;
    M2C_FIELD(arg0, s16 *, 0x44) = 0;
    M2C_FIELD(arg0, s16 *, 0x50) = 0;
    M2C_FIELD(arg0, s16 *, 0x4E) = 0;
    M2C_FIELD(arg0, s16 *, 0x4C) = 0;
    M2C_FIELD(arg0, s8 *, 9) = 2;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F8E4(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xAC) = 3;
    M2C_FIELD(arg0, s16 *, 0x56A) = 0x39;
    M2C_FIELD(arg0, s8 *, 9) = 3;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F900(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xAC) = 6;
    M2C_FIELD(arg0, s16 *, 0x570) = 1;
    M2C_FIELD(arg0, s16 *, 0x48) = 0;
    M2C_FIELD(arg0, s16 *, 0x46) = 0;
    M2C_FIELD(arg0, s16 *, 0x44) = 0;
    M2C_FIELD(arg0, s16 *, 0x50) = 0;
    M2C_FIELD(arg0, s16 *, 0x4E) = 0;
    M2C_FIELD(arg0, s16 *, 0x4C) = 0;
    M2C_FIELD(arg0, s8 *, 9) = 6;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8010F934);
s32 func_80031BEC(s32, s32, s16, M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_8010F9AC(void *arg0) {
    s32 temp_v0;

    temp_v0 = func_80031BEC(arg0 + 0x14, arg0 + 0x4E4, M2C_FIELD(arg0, s16 *, 0x56), 0x80);
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(arg0, s16 *, 0x56) + temp_v0) & 0xFFF);
    return temp_v0;
}

M2C_UNK Sce_flag_on(M2C_UNK);
M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK func_8001D854(M2C_UNK);
M2C_UNK func_8003187C(void *);
extern u8 D_80098788;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F9F8(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 9) == 0) {
        if (D_80098788 == 0) {
            func_8001D854(0x10);
            M2C_FIELD(arg0, u8 *, 9) = (u8) (M2C_FIELD(arg0, u8 *, 9) + 1);
        }
    } else if (D_80098788 == 0) {
        Sce_flag_on(0x50);
        Sound_call(0x27, 0, 0);
        func_8003187C(arg0);
    }
}

void func_800341BC(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);
extern void (*D_80115E60[])(UpdateActor *);
/* Run the current routine, animate, and test the hit box at the old position. */
void func_8010FA90(UpdateActor *actor) {
    u16 pos[4];

    D_80115E60[actor->routine](actor);
    if (!(actor->pad3[0] & 1)) {
        actor->padE[1]++;
    }
    if ((s8) actor->padE[1] == 6) {
        actor->padE[1] = 0;
    }
    pos[0] = M2C_FIELD(actor, u16 *, 0x90);
    pos[1] = M2C_FIELD(actor, u16 *, 0x92);
    pos[2] = M2C_FIELD(actor, u16 *, 0x94);
    if (!(actor->pad3[0] & 1)) {
        if (actor->padA[0] != 0) {
            func_800341BC(pos, 0x20, 0, 0x4000, actor->x1, (s32 *) ((u8 *) actor + 0x9C), 0x08000000, 0, 0x80);
        } else {
            func_800341BC(pos, 0x20, 0, 0x8000, actor->x1, (s32 *) ((u8 *) actor + 0x9C), 0x08000000, 0, 0x80);
        }
        func_80051BAC(actor);
    }
    func_8002C8CC(actor, 0x3C, 0x200, 0);
}

extern TextureOffset D_80115E30[], D_80115E48[];
s32 rsin(s32);
s32 rcos(s32);
void func_80030150(void *, void *);
s16 func_80110510(ThrownObject *);

/* Launch an object: set its speed from the facing angle and prepare its sprite. */
void func_8010FBB8(ThrownObject *object) {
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
        object->u = D_80115E48[object->frame].u;
        object->v = D_80115E48[object->frame].v;
    } else {
        object->u = D_80115E30[object->frame].u;
        object->v = D_80115E30[object->frame].v;
    }
    object->radius = 0x20;
    object->x74 = 1;
    object->flags |= 2;
    if (func_80110510(object)) {
        object->routine = 3;
        object->xD = 0;
    }
    object->drawX = object->pos.x;
    object->drawY = object->pos.y - 0x10;
    object->drawZ = object->pos.z;
    object->xE &= ~4;
    object->routine++;
}

s32 func_801107AC(ThrownObject *);
s32 func_801108A0(ThrownObject *, void *);

/* Fly a thrown object: bounce it back when hit, burst it when destroyed. */
void func_8010FDB0(ThrownObject *obj) {
    s32 unused[6];
    s16 *facing;
    void *effect;

    if (obj->launchSpeed & 0x20000000) {
        facing = &D_800B5206;
        obj->speedX = (-rsin(*facing) * 32) >> 4;
        obj->speedY = -0x1000;
        obj->speedZ = (-rcos(*facing) * 32) >> 4;
        obj->xA = 1;
        obj->launchSpeed = 0;
    } else if (obj->xA != 0) {
        if (!(obj->launchSpeed & 0x1C000000)) {
            goto alive;
        }
        goto burst;
    } else if (obj->launchSpeed & 0x1A000000) {
        goto burst;
    }
alive:
    obj->launchSpeed = 0;
    if (!(obj->kind & 1)) {
        if (obj->x7C == 0) {
            goto move;
        }
burst:
        obj->launchSpeed = 0;
        effect = func_80031618();
        if (effect != NULL) {
            func_801108A0(obj, effect);
        }
        obj->flags = 0;
        func_800318D8((s32)obj);
        return;
    }
    obj->x7C = 0;
move:
    obj->prevFixed = obj->fixed;
    obj->prevPos = obj->pos;
    obj->color = 0x2C808080;
    if (obj->kind & 0x80) {
        obj->u = D_80115E48[obj->frame].u;
        obj->v = D_80115E48[obj->frame].v;
    } else {
        obj->u = D_80115E30[obj->frame].u;
        obj->v = D_80115E30[obj->frame].v;
    }
    func_801107AC(obj);
    func_80030150(&obj->prevFixed, &obj->prevPos);
    func_80030150(&obj->fixed, &obj->pos);
    if (func_80110510(obj)) {
        obj->routine = 3;
        obj->xD = 0;
    }
    if (obj->xC >= 0x96) {
        obj->routine = 3;
        obj->xD = 0;
    } else {
        obj->xC++;
    }
    obj->drawX = obj->pos.x;
    obj->drawY = obj->pos.y - 0x10;
    obj->drawZ = obj->pos.z;
    obj->pad75[1] = 0;
}

/* Turns the object into a sprite at its position, spawns the follow-up and removes it. */
void func_80110024(ThrownObject *obj) {
    s32 pad[4];
    void *work;

    obj->texture = 0x3D48000E;
    obj->color = 0x2C808080;
    obj->drawX = obj->pos.x = obj->fixed.x >> 16;
    obj->drawY = obj->pos.y = obj->fixed.y >> 16;
    obj->drawZ = obj->pos.z = obj->fixed.z >> 16;
    if (obj->kind & 0x80) {
        obj->u = D_80115E48[obj->frame].u;
        obj->v = D_80115E48[obj->frame].v;
    } else {
        obj->u = D_80115E30[obj->frame].u;
        obj->v = D_80115E30[obj->frame].v;
    }
    obj->radius = 0x20;
    work = func_80031618();
    if (work != NULL) {
        func_801108A0(obj, work);
    }
    obj->flags = 0;
    func_800318D8((s32)obj);
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80110130);
/* Start the effect sprite: colour, position history and texture frame. */
void func_801103C4(u8 *actor) {
    EffectVecL unused;
    EffectVecS *pos;
    EffectVecS *old;

    M2C_FIELD(actor, s32 *, 0x88) = 0x3D48000E;
    M2C_FIELD(actor, s32 *, 0x8C) = 0x2C808080;
    M2C_FIELD(actor, s16 *, 0x7C) = 0;
    M2C_FIELD(actor, s8 *, 0x76) = 0;
    func_80030150(actor + 0x1C, actor + 0x14);
    pos = (EffectVecS *) (actor + 0x14);
    old = (EffectVecS *) (actor + 0x90);
    old->x = pos->x;
    old->y = pos->y - 0x10;
    old->z = pos->z;
    *(EffectVecL *) (actor + 0x34) = *(EffectVecL *) (actor + 0x1C);
    *(EffectVecS *) (actor + 0x2C) = *(EffectVecS *) (actor + 0x14);
    if (M2C_FIELD(actor, u8 *, 3) & 0x80) {
        M2C_FIELD(actor, u8 *, 0x96) = D_80115E48[M2C_FIELD(actor, s8 *, 0xF)].u;
        M2C_FIELD(actor, u8 *, 0x97) = D_80115E48[M2C_FIELD(actor, s8 *, 0xF)].v;
    } else {
        M2C_FIELD(actor, u8 *, 0x96) = D_80115E30[M2C_FIELD(actor, s8 *, 0xF)].u;
        M2C_FIELD(actor, u8 *, 0x97) = D_80115E30[M2C_FIELD(actor, s8 *, 0xF)].v;
    }
    M2C_FIELD(actor, s16 *, 0x98) = 0x20;
    M2C_FIELD(actor, u8 *, 0) |= 2;
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80110510);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_801107AC);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_801108A0);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_801108F8);

void func_80110934(u8 *work) {
    D_80115E74[work[0x8]](work);
}

s32 func_80030254(void *, void *);
typedef struct { u8 b[8]; } Bytes8_80110970;
typedef struct { s32 w[4]; } Words4_80110970;

/* Sets up a shot's sprite, then aims its velocity according to its kind. */
void func_80110970(u8 *obj) {
    u8 *player = (u8 *)&Player_work;

    *(s32 *)(obj + 0x88) = 0x3D08000E;
    *(s32 *)(obj + 0x8C) = 0x2C808080;
    *(s32 *)(obj + 0x10) = 0;
    *(s32 *)(obj + 0x78) = 0;
    obj[0] |= 0x22;
    *(s16 *)(obj + 0x90) = *(s16 *)(obj + 0x14) = *(s32 *)(obj + 0x1C) >> 16;
    *(s16 *)(obj + 0x92) = *(s16 *)(obj + 0x16) = *(s32 *)(obj + 0x20) >> 16;
    *(s16 *)(obj + 0x94) = *(s16 *)(obj + 0x18) = *(s32 *)(obj + 0x24) >> 16;
    *(Words4_80110970 *)(obj + 0x34) = *(Words4_80110970 *)(obj + 0x1C);
    *(Bytes8_80110970 *)(obj + 0x2C) = *(Bytes8_80110970 *)(obj + 0x14);
    obj[0x96] = 0xE0;
    obj[0x97] = 0x20;
    *(s16 *)(obj + 0x98) = 0x20;
    obj[0xD] = 0x14;
    *(s16 *)(obj + 0x9A) = 0;
    switch (obj[3]) {
    case 3:
        *(s16 *)(obj + 0x98) = 0x30;
        *(s32 *)(obj + 0x8C) = 0x2C8080FF;
        obj[0xD] = 0x28;
    case 0:
        obj[8] = 1;
        obj[9] = 0;
        obj[0xA] = 0;
        obj[0xB] = 0x78;
        obj[0xE] = 0;
        *(s16 *)(obj + 0x44) = (u32)(-rsin(*(s16 *)(obj + 0x64)) * 9) >> 10;
        *(s16 *)(obj + 0x46) = (*(s16 *)(player + 0x3EA) - *(s16 *)(obj + 0x16)) / ((func_80030254(obj, player) + 0x24) / 36);
        *(s16 *)(obj + 0x48) = (u32)(-rcos(*(s16 *)(obj + 0x64)) * 9) >> 10;
        *(s16 *)(obj + 0x4C) = 0;
        *(s16 *)(obj + 0x4E) = 0;
        *(s16 *)(obj + 0x50) = 0;
        break;
    case 1:
        obj[8] = 2;
        obj[0xB] = 0x3C;
        obj[9] = 0;
        obj[0xA] = 0;
        obj[0xE] = 0;
        *(s16 *)(obj + 0x44) = 0x200;
        *(s16 *)(obj + 0x46) = 0;
        *(s16 *)(obj + 0x48) = 0;
        *(s16 *)(obj + 0x4C) = 0;
        *(s16 *)(obj + 0x4E) = 0;
        *(s16 *)(obj + 0x50) = 0;
        *(s16 *)(obj + 0x54) = 0;
        *(s16 *)(obj + 0x58) = 0;
        *(s16 *)(obj + 0x56) = *(u16 *)(obj + 0x64);
        break;
    case 2:
        obj[8] = 3;
        obj[0xB] = 0x3C;
        obj[9] = 0;
        obj[0xA] = 0;
        obj[0xE] = 0;
        *(s16 *)(obj + 0x46) = 0;
        *(s16 *)(obj + 0x48) = 0;
        *(s16 *)(obj + 0x4C) = 0;
        *(s16 *)(obj + 0x4E) = 0;
        *(s16 *)(obj + 0x50) = 0;
        *(s16 *)(obj + 0x54) = 0;
        *(s16 *)(obj + 0x58) = 0;
        *(s16 *)(obj + 0x44) = *(s8 *)(obj + 0xC) << 4;
        *(s16 *)(obj + 0x56) = *(u16 *)(obj + 0x64);
        break;
    }
    if (func_80049C24(obj)) {
        func_800318D8(obj);
    }
    *(s32 *)(obj + 0x9C) = 0;
    Sound_call2(0x1AF, obj + 0x14);
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80110C3C);

extern u8 D_80115E88[];
void func_800318D8(void *);
void func_8002FEA4(void *, s32, s32, s32);
TrailEffect *func_80031618(void);
s32 func_80049C24(void *);
void func_800341BC(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);

/* Move a shot, animate it, leave a trail and check whether it hit something. */
void func_80110E98(Projectile *shot) {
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
        shot->u = D_80115E88[shot->frame];
        shot->v = D_80115E88[shot->frame + 1];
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

extern u8 D_80115E88[];

/* Move a shot, animate it, leave a trail and check whether it hit something. */
void func_801110B0(Projectile *shot) {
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
        shot->u = D_80115E88[shot->frame];
        shot->v = D_80115E88[shot->frame + 1];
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

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_801112C8);
s32 func_8003648C(s32, s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_801112E8(s32 arg0) {
    return func_8003648C(arg0 + 0xCC, arg0) != 0;
}

s32 func_8003648C(s32, s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_8011130C(s32 arg0) {
    return func_8003648C(arg0 + 0xCC, arg0) == 0;
}

extern u8 D_80115E90[];
/* Set up the hovering actor and measure its height above the floor. */
void func_80111330(u8 *actor) {
    u8 *part = actor + 0xCC;
    s32 ground;

    actor[0] |= 6;
    func_8002F9C4((s32) actor, 0);
    *(u8 **) (actor + 0x78) = D_80115E90;
    actor[0x74] = 1;
    actor[0xC] = 0;
    *(s16 *) (actor + 0x44) = 0;
    *(s16 *) (actor + 0x56) = rand() & 0xFFF;
    *(s32 *) (actor + 0xB4) = 0x808080;
    *(s32 *) (actor + 0xE4) = 0x02000000;
    ((void (*)(void *, s32, s32)) func_80036478)(part, 1, -0x60);
    *(s32 *) (actor + 0xEC) = 0;
    *(s32 *) (actor + 0xE8) = 0;
    *(s16 *) (actor + 0xDC) = rand() & 0xFFF;
    ground = func_80048E6C(actor);
    *(s16 *) (actor + 0xDE) = ground;
    if ((s16) ground - 0x82 < *(s16 *) (actor + 0x16)) {
        *(s16 *) (actor + 0x16) = ground - 0x82;
        *(s16 *) (actor + 0xE0) = 0x82;
    } else {
        *(s16 *) (actor + 0xE0) = *(s16 *) (actor + 0x16) - ground;
    }
    *(s16 *) (part + 0x16) = -0x82;
    actor[8]++;
}

/* Slow to a stop while bobbing and turning, keeping level with the ground. */
void func_80111430(u8 *work) {
    u8 *st = work + 0xCC;
    s16 floor;
    s16 diff;

    if (func_801112E8((s32)work) != 0) {
        work[9] = 1;
        M2C_FIELD(work, s16 *, 0x46) = 0;
        M2C_FIELD(work, u16 *, 0x66) = M2C_FIELD(work, u16 *, 0x56);
    }
    M2C_FIELD(work, s16 *, 0xDC) += 0x22;
    M2C_FIELD(work, s32 *, 0x20) = ((M2C_FIELD(work, s16 *, 0xDE) + M2C_FIELD(work, s16 *, 0xE0)) << 16) + rsin(M2C_FIELD(work, s16 *, 0xDC)) * 0x190;
    M2C_FIELD(work, u16 *, 0x56) = (M2C_FIELD(work, u16 *, 0x56) + 0x14) & 0xFFF;
    M2C_FIELD(work, s16 *, 0x44) -= 5;
    if (M2C_FIELD(work, s16 *, 0x44) < 0) {
        M2C_FIELD(work, s16 *, 0x44) = 0;
    }
    func_8002FFC4(work + 0x14, work + 0x1C, M2C_FIELD(work, s16 *, 0x66), M2C_FIELD(work, s16 *, 0x44), 0, 0);
    if (func_8004B414((void *)work) == 0) {
        floor = func_80048E6C(work);
        diff = floor - M2C_FIELD(work, u16 *, 0xDE);
        if (diff >= 0 ? diff > 10 : -diff > 10) {
            if (diff >= 0) {
                M2C_FIELD(st, u16 *, 0x12) += 10;
            } else {
                M2C_FIELD(st, u16 *, 0x12) -= 10;
            }
        } else {
            M2C_FIELD(st, u16 *, 0x12) = floor;
        }
        M2C_FIELD(work, s32 *, 0x20) = ((M2C_FIELD(st, s16 *, 0x12) + M2C_FIELD(st, s16 *, 0x14)) << 16) + rsin(M2C_FIELD(st, s16 *, 0x10)) * 0x190;
        func_80030150(work + 0x1C, work + 0x14);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_801115E0);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_801118E4);
s16 func_8001E83C(M2C_UNK, M2C_UNK, s16, s16);
extern s32 (*D_80115E9C[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801119D0(void *arg0) {
    s32 temp_v1;
    s32 temp_v1_2;
    void *temp_s1;

    temp_v1 = M2C_FIELD(arg0, s32 *, 0xE8);
    temp_s1 = arg0 + 0xCC;
    if (temp_v1 != 0) {
        if (temp_v1 & 0x20000000) {
            M2C_FIELD(arg0, s8 *, 0xC) = 1;
            M2C_FIELD(arg0, u8 *, 9) = 2U;
            M2C_FIELD(arg0, s16 *, 0x66) = func_8001E83C(0, 0, M2C_FIELD(arg0, s16 *, 0xF0), M2C_FIELD(arg0, s16 *, 0xF4));
        }
        if (M2C_FIELD(arg0, s32 *, 0xE8) & 0x02000000) {
            M2C_FIELD(arg0, u8 *, 9) = 2U;
        }
        temp_v1_2 = M2C_FIELD(arg0, s32 *, 0xE8);
        if ((temp_v1_2 & 0x08000000) && (temp_v1_2 & 0xFFFFFF)) {
            M2C_FIELD(arg0, u8 *, 9) = 2U;
        }
    }
    D_80115E9C[M2C_FIELD(arg0, u8 *, 9)](arg0);
    func_800341BC(arg0 + 0x14, 0x20, 0, 0x8000, (s32) M2C_FIELD(arg0, u8 *, 1), temp_s1 + 0x1C, 0x04080000, 0x800000, 0);
    M2C_FIELD(temp_s1, s32 *, 0x1C) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80111AE0);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80111B00);

extern void (*D_80115EC0[])(UpdateActor *);

/* Save the previous pose, run the handler for its current routine and draw its shadow. */
void func_80111C7C(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_80115EC0[actor->routine](actor);
    if (actor->flags & 2) {
        func_8002C8CC(actor, 0x30, 0x200, 0);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80111D48);
M2C_UNK Sce_flag_on(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);
extern s32 D_800B5334;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80111E10(UpdateActor *arg0) {
    if (D_800B5334 == arg0) {
        if (Sce_flag_test(0x635) == 0) {
            Sce_flag_on(0x635);
            arg0->step = 0;
            arg0->routine += 1;
        }
    }
    func_80051B68(arg0, 1, -1, 0);
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80111E7C);

void func_80111FB8(u8 *work) {
    D_80115ED8[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80111FF4);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_801121D0);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801123AC(void *arg0) {
    func_800341BC(arg0 + 0x14, (M2C_FIELD(arg0, s8 *, 0xF) * 3) + 0x40, 0, 0xA000, (s32) M2C_FIELD(arg0, u8 *, 1), arg0 + 0xBC, 0x08000020, 0, 0x80);
    M2C_FIELD(arg0, s32 *, 0xBC) = 0;
    M2C_FIELD(arg0, s32 *, 0xC0) = 0;
    M2C_FIELD(arg0, s32 *, 0xC4) = 0;
    M2C_FIELD(arg0, s32 *, 0xC8) = 0;
}

void func_80112428(u8 *work) {
    D_801161A8[work[0x8]](work);
}

extern u16 D_800AD168[];
extern PaletteStep *D_80116098[];

/* Starts the palette animation chosen by the actor kind. */
void func_80112464(PaletteAnim *anim) {
    PaletteStep *step;

    anim->steps = anim->step = D_80116098[anim->kind];
    anim->duration = anim->step->duration;
    step = anim->steps;
    anim->timer = 0;
    anim->to = &D_800AD168[step->paletteLow + (step->paletteHigh << 8)];
    if (func_8011275C(anim) != 0) {
        Close_EVE_WORK(anim);
    }
    anim->pad4[4] = 1;
}

s32 func_8011275C(PaletteAnim *anim);
void func_80112568(PaletteAnim *anim);
void Close_EVE_WORK(void *work);

/* Advances the timer. When the delay has passed and func_8011275C reports the
 * end, closes the work. The per-frame update runs either way. */
void func_80112500(SequenceWork *work) {
    work->timer++;
    if (work->timer > work->delay && func_8011275C(work)) {
        Close_EVE_WORK(work);
    }
    func_80112568((PaletteAnim *)work);
}

extern PaletteTarget D_80116104[];

void func_80112568(PaletteAnim *anim) {
    s32 first = D_80116104[anim->kind].first;
    u16 blend = D_80116104[anim->kind].blend;
    s32 count = D_80116104[anim->kind].count;

    writePalette(anim, first, blend, count);
}

extern u16 D_800AD168[];

/* Advance a palette animation to its next step. Returns -1 once it has ended. */
s32 func_8011275C(PaletteAnim *anim) {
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

void func_80112810(u8 *work) {
    D_801161EC[work[0x8]](work);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8011284C(void *arg0) {
    M2C_FIELD(arg0, s8 *, 9) = 0;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    M2C_FIELD(arg0, s8 *, 0xB) = 0;
    M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
}

#include "stage_texture_scroll.h"
extern ScrollEntry D_801161B0[];
extern u8 *D_80098934;
s32 func_8007C8A8(void *, ScrollRect *, s32, s32);

/* Scroll a wrapping texture, at full and half size, by moving video memory. */
void func_80112868(u8 *work) {
    ScrollRect rect;
    s32 kind = work[3];
    s32 scroll = work[0xA];
    ScrollMovePrim *prim;

    if (Sce_flag_test(D_801161B0[kind].flag) == 0) {
        return;
    }
    if (M2C_FIELD(work, s8 *, 0xC) != 2) {
        prim = (*(ScrollMovePrim **)0x1F800070)++;
        
        rect.x = D_801161B0[kind].bigX;
        rect.y = D_801161B0[kind].bigY + scroll;
        rect.w = 0x10;
        rect.h = 0x40 - scroll;
        func_8007C8A8(prim, &rect, D_801161B0[kind].bigX, D_801161B0[kind].bigY - 0x40);
        SCROLL_ADD_PRIM(D_80098934 + 0x88, prim);
        if (scroll != 0) {
            prim = (*(ScrollMovePrim **)0x1F800070)++;
            
            rect.y = D_801161B0[kind].bigY;
            rect.h = scroll;
            func_8007C8A8(prim, &rect, D_801161B0[kind].bigX, D_801161B0[kind].bigY - scroll);
            SCROLL_ADD_PRIM(D_80098934 + 0x88, prim);
        }
    }
    scroll >>= 1;
    if (M2C_FIELD(work, s8 *, 0xC) != 1) {
        prim = (*(ScrollMovePrim **)0x1F800070)++;
        
        rect.x = D_801161B0[kind].smallX;
        rect.y = D_801161B0[kind].smallY + scroll;
        rect.w = 8;
        rect.h = 0x20 - scroll;
        func_8007C8A8(prim, &rect, D_801161B0[kind].smallX, D_801161B0[kind].smallY - 0x20);
        SCROLL_ADD_PRIM(D_80098934 + 0x88, prim);
        if (scroll != 0) {
            prim = (*(ScrollMovePrim **)0x1F800070)++;
            
            rect.y = D_801161B0[kind].smallY;
            rect.h = scroll;
            func_8007C8A8(prim, &rect, D_801161B0[kind].smallX, D_801161B0[kind].smallY - scroll);
            SCROLL_ADD_PRIM(D_80098934 + 0x88, prim);
        }
    }
    if (work[0xB] != 0) {
        work[0xA] = (work[0xA] + D_801161B0[kind].speed) & 0x3F;
    } else {
        work[0xA] = (work[0xA] - D_801161B0[kind].speed) & 0x3F;
    }
}

void func_80112C00(u8 *work) {
    D_801161F4[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80112C3C);

void func_80112D70(u8 *work) {
    D_80116200[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80112DAC);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80112DCC);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80112ECC);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80113084);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80113110);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_80113148);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_801131A4);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_801131F0);
INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_8011323C);
s32 Sce_flag_test(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_80113290(void *arg0) {
    if ((Sce_flag_test(0x531) != 0) || (Sce_flag_test(0x532) != 0) || (Sce_flag_test(0x533) != 0)) {
        M2C_FIELD(arg0, s8 *, 0xD) = 1;
        return 1;
    }
    return 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST14/../../../asm/ST14/ovl0__progbin_r3_st14.bin/nonmatchings/Code801001E8", func_801132F4);

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_80113330(void) {
    return 1;
}

void *func_800317AC(s32);
/* Spawn a follow-up effect in a free slot, then close this one. */
void func_80113338(void *work) {
    s32 i;
    u8 *slot;

    for (i = 0x1F; i >= 0; i--) {
        slot = func_800317AC(i);
        if (slot != NULL) {
            slot[0] = 1;
            slot[2] = 0;
            break;
        }
    }
    Close_EVE_WORK(work);
}


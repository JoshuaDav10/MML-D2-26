#include "common.h"
#include "stage_effect_init.h"
#include "stage_actor_update.h"
#include "stage_thrown_object.h"
#include "stage_projectile.h"
#include "auto_draft.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_8011DD64[])(u8 *);
extern void (*D_8011E060[])(u8 *);
extern void (*D_8011E09C[])(u8 *);
extern void (*D_8011E0D8[])(u8 *);
extern void (*D_8011E134[])(u8 *);
extern void (*D_8011E2BC[])(u8 *);
extern void (*D_8011E314[])(u8 *);
extern void (*D_8011E398[])(u8 *);
extern void (*D_8011E3AC[])(u8 *);
extern void (*D_8011E3BC[])(u8 *);
extern void (*D_8011E41C[])(u8 *);
extern void (*D_8011E424[])(u8 *);

extern u8 D_8011CCBC[];
extern u8 D_8011CDCC[];
extern u8 D_8011CDD8[];
extern u8 D_8011CE28[];
extern u8 D_8011CE68[];
extern u8 D_8011CEF0[];

/* Points the scene system's scratchpad slots at this stage's tables. */
void func_80100330(void) {
    *(u8 **)0x1F800058 = D_8011CCBC;
    *(u8 **)0x1F80005C = D_8011CDCC;
    *(u8 **)0x1F800060 = D_8011CDD8;
    *(u8 **)0x1F800064 = D_8011CE28;
    *(u8 **)0x1F800068 = D_8011CE68;
    *(u8 **)0x1F80006C = D_8011CEF0;
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80100398);
M2C_UNK Sce_flag_on(M2C_UNK);
extern s32 D_800989FC;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801005F4(void) {
    Sce_flag_on(0x16);
    D_800989FC = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010061C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80100670);
s32 Sce_flag_test(M2C_UNK);
M2C_UNK func_8001DDE4(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010071C(void) {
    if (Sce_flag_test(0x7B0) != 0) {
        func_8001DDE4(0);
    }
}

void func_8010074C(u8 *work) {
    D_8011DD64[work[0x4]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80100788);
M2C_UNK func_8001EC0C();
M2C_UNK func_8001F070();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100AF8(void) {
    func_8001EC0C();
    func_8001F070();
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80100B20);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80100BF0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80100D14);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80100DF4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010116C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801012B4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80101580);
M2C_UNK func_80031824();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101740(void *arg0) {
    func_80031824();
    func_80031988(M2C_FIELD(arg0, void **, 0x36C));
    func_80031988(M2C_FIELD(arg0, void **, 0x370));
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80101780);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801017F0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80101C3C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101E84(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        M2C_FIELD(arg0, u8 *, 0xA) = 1U;
        M2C_FIELD(arg0, s8 *, 0xAC) = 0;
        M2C_FIELD(arg0, s16 *, 0x330) = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80101EA8);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80101FC8);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80102050);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80102288);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801024C0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010265C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80102844);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801029F0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80102B4C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80102F30);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80103170);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801031E8);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80103450);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801035F4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801037E4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80103A48);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80103A68);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80103B98);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80103CC4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80103E80);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801041A4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80104430);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80104738);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80104838);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80104A70);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80104D3C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80104FE0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80105190);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010525C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80105394);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80105658);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80105870);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801059D4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80105D20);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80105D40);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80105F58);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80106238);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801063A4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80106424);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80106550);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801067E4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80106904);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80106AFC);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80106B78);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80106C44);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80106D1C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80106FCC);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80107334);
M2C_UNK func_80107C28();
extern s32 (*D_8011DF18[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801076FC(UpdateActor *arg0) {
    s16 temp_v0;

    if (M2C_FIELD(arg0, u16 *, 0x328) & 2) {
        func_80107C28();
    }
    D_8011DF18[arg0->step](arg0);
    temp_v0 = M2C_FIELD(arg0, s16 *, 0x332);
    if (temp_v0 != 0) {
        M2C_FIELD(arg0, s16 *, 0x332) = (s16) (temp_v0 - 1);
    }
    if (!(M2C_FIELD(arg0, u16 *, 0x328) & 8)) {
        func_80051B68(arg0, 3, -1, 0);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010779C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80107828(u8 *arg0) {
    s16 temp_v0;

    M2C_FIELD(arg0, s16 *, 0x330) = 0;
    M2C_FIELD(arg0, u16 *, 0x36E) = (u16) ((M2C_FIELD(arg0, u16 *, 0x36E) + 0x40) & 0xFFF);
    temp_v0 = func_80048E6C(arg0);
    M2C_FIELD(arg0, s16 *, 0x16) = temp_v0;
    M2C_FIELD(arg0, s32 *, 0x20) = (s32) (temp_v0 << 0x10);
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80107870);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80107A14);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80107C28);
extern s32 (*D_8011DF34[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80107CDC(void *arg0) {
    D_8011DF34[M2C_FIELD(arg0, u8 *, 8)]();
    M2C_FIELD(arg0, s32 *, 0x35c) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80107D28);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80107E54);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80108098);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801080B8);
M2C_UNK func_80063BC8(void *, M2C_UNK, M2C_UNK, s32);
extern s32 Moji_flag;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80108384(void *arg0) {
    s32 temp_a0;
    u8 temp_a0_2;
    u8 temp_a1;

    temp_a1 = M2C_FIELD(arg0, u8 *, 0xA);
    temp_a0 = temp_a1 & 0xFF;
    switch (temp_a0) {                              /* irregular */
    case 0:
        temp_a0_2 = M2C_FIELD(arg0, u8 *, 0xA4);
        if ((temp_a0_2 == 0xF) || (temp_a0_2 == 0x23)) {
            M2C_FIELD(arg0, u8 *, 0xA) = (u8) (temp_a1 + 1);
            M2C_FIELD(arg0, s8 *, 0xAC) = 0x15;
            func_80063BC8(arg0 + 0x14, 2, 0, M2C_FIELD(arg0, s8 *, 0xC) + 6);
            return;
        }
        return;
    case 1:
        if (Moji_flag >= 0) {
            M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) | 1);
        }
        break;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80108430);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010870C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801088B0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80108A8C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80108C70);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80108C90);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80108D0C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80108F90);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80109260);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801095E8);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010981C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80109BB8);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80109C94);

extern void (*D_8011DFBC[])(UpdateActor *);

/* Save the previous pose, run the handler for this kind of actor and draw its shadow. */
void func_80109ED4(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_8011DFBC[actor->pad3[0]](actor);
    if (actor->flags & 2) {
        func_8002C8CC(actor, 12, 0x200, 0);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80109FA0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010A13C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010A574);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010A68C);
M2C_UNK func_8010AAB4();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010A7EC(void *arg0) {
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
    func_8010AAB4();
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010A85C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010A938);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010A9B0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010A9D0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010AA1C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010AAB4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010AB1C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010ABFC);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010AD14);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010AEEC);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010B084);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010B998);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010B9B8);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010BA74);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010BB60);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010BCC8(void *arg0) {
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
void func_8010BD50(void *arg0) {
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

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010BDB4);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010BE0C(void *arg0) {
    s8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, s8 *, 0x385);
    if (temp_v0 == 0) {
        M2C_FIELD(arg0, s8 *, 0xA) = 1;
        return;
    }
    M2C_FIELD(arg0, s8 *, 0x385) = (s8) (temp_v0 - 1);
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010BE3C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010BED8);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010BFE4);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010C0F4(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xAC) = 0;
    func_800322A8(arg0, 0, 0);
    M2C_FIELD(arg0, s8 *, 0x385) = 0xA;
    M2C_FIELD(arg0, s8 *, 0x1DE) = 0x5A;
    M2C_FIELD(arg0, s8 *, 0xA) = 1;
    M2C_FIELD(arg0, s8 *, 0x387) = 1;
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010C144);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010C20C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010C37C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010C470(void *arg0) {
    s8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, s8 *, 0x385);
    if (temp_v0 != 0) {
        M2C_FIELD(arg0, s8 *, 0x385) = (s8) (temp_v0 - 1);
        return;
    }
    M2C_FIELD(arg0, s8 *, 9) = 0;
    M2C_FIELD(arg0, s16 *, 0x44) = 0x50;
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010C4A4);

void func_8010C5F8(u8 *work) {
    D_8011E060[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010C634);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010C6DC(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA6) == 2) {
        M2C_FIELD(arg0, s8 *, 0xA) = 2;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010C6F8(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0x395) = (u8) (M2C_FIELD(arg0, u8 *, 0x395) + 8);
    if (M2C_FIELD(arg0, s8 *, 0xA6) == 1) {
        M2C_FIELD(arg0, s8 *, 0xA) = 3;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010C720(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0x395) - 8;
    M2C_FIELD(arg0, u8 *, 0x395) = temp_v0;
    if ((u32) (temp_v0 & 0xFF) < 0x21U) {
        M2C_FIELD(arg0, s8 *, 0xA) = 4;
        M2C_FIELD(arg0, u8 *, 0xCA) = (u8) (M2C_FIELD(arg0, u8 *, 0xCA) & 0xFD);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010C758);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010C7F4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010C8BC);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010C9A8);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010CAB4);
M2C_UNK Sound_call2(M2C_UNK, void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010CC98(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA6) == 1) {
        M2C_FIELD(arg0, s16 *, 0x46) = -0x200;
        M2C_FIELD(arg0, s8 *, 0xA) = 1;
        M2C_FIELD(arg0, s8 *, 0x74) = 1;
        Sound_call2(0x15F, arg0 + 0x14);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010CCE0);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010CD7C(void *arg0) {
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

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010CDEC);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010D0C0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010D148);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010D248);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D2FC(void *arg0) {
    func_8010BCC8(arg0);
    M2C_FIELD(arg0, s8 *, 0x387) = 1;
    M2C_FIELD(arg0, s8 *, 0x64) = 0x10;
    M2C_FIELD(arg0, s8 *, 0x65) = 0x10;
    M2C_FIELD(arg0, s8 *, 0x66) = 0x10;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D33C(void *arg0) {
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

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010D3A4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010D45C);
s32 func_8004B414(UpdateActor *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D4FC(UpdateActor *arg0) {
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

void func_8010D584(u8 *work) {
    D_8011E09C[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010D5C0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010D6EC);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010D838);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010DA68);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010DAFC);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010DB84);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010DC7C);
M2C_UNK func_8010DC7C();
M2C_UNK func_8010E3D0();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010DCB4(void *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x37C) - 1;
    M2C_FIELD(arg0, u16 *, 0x37C) = temp_v0;
    if (!(temp_v0 & 0xFFFF)) {
        func_8010E3D0();
        return;
    }
    func_8010DC7C();
}

M2C_UNK func_8010DC7C(void *);
M2C_UNK func_8010E3B8(void *);
M2C_UNK func_8010E3FC();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010DD00(void *arg0) {
    u16 temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x35C) & 5) {
        func_8010E3FC();
        return;
    }
    temp_v0 = M2C_FIELD(arg0, u16 *, 0x37E) - 1;
    M2C_FIELD(arg0, u16 *, 0x37E) = temp_v0;
    if (!(temp_v0 & 0xFFFF)) {
        func_8010E3B8(arg0);
        return;
    }
    func_8002FEA4(arg0, (s32) M2C_FIELD(arg0, s16 *, 0x44), (s32) M2C_FIELD(arg0, s16 *, 0x46), (s32) M2C_FIELD(arg0, s16 *, 0x48));
    func_8010DC7C(arg0);
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010DD90);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010DDF4);

void func_8010DED8(u8 *work) {
    D_8011E0D8[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010DF14);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010DFF4);
M2C_UNK func_8010E430();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E12C(void *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x380) - 1;
    M2C_FIELD(arg0, u16 *, 0x380) = temp_v0;
    if (!(temp_v0 & 0xFFFF)) {
        func_8010E430();
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010E168);

void func_8010E248(u8 *work);
void func_8010E2C8(u8 *work);

/* Runs the setup step first and the update step afterwards. */
void func_8010E208(u8 *work) {
    if (work[0xA] == 0) {
        func_8010E248(work);
    } else {
        func_8010E2C8(work);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010E248);
M2C_UNK func_8010E33C();
M2C_UNK func_8010E360(u8 *);
M2C_UNK func_8010E3FC(u8 *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E2C8(u8 *work) {
    func_8010E33C();
    if (M2C_FIELD(work, s8 *, 0x74) == 0) {
        if (M2C_FIELD(work, u8 *, 9) == 6) {
            M2C_FIELD(work, s8 *, 0xAC) = 4;
            M2C_FIELD(work, u8 *, 9) = 7U;
            M2C_FIELD(work, s8 *, 0xA) = 0;
            return;
        }
        func_8010E3FC(work);
        return;
    }
    func_8010E360(work);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_8010E33C(void *arg0) {
    s32 temp_v0;

    temp_v0 = M2C_FIELD(arg0, s32 *, 0x35C) & 1;
    if (temp_v0 != 0) {
        M2C_FIELD(arg0, s16 *, 0x44) = 0;
        M2C_FIELD(arg0, s16 *, 0x48) = 0;
    }
    return temp_v0;
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010E360);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010E3B0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010E3B8);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010E3D0);

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_8010E3FC(u8 *arg0) {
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

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010E430);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010E460);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010E480);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010E7BC);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010E94C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010EA34);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010EAC8);
s16 func_80031BEC(void *, M2C_UNK *, s16, M2C_UNK);
extern M2C_UNK D_800B51C4;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010EB04(void *arg0) {
    s16 temp_v0;

    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        temp_v0 = func_80031BEC(arg0 + 0x14, &D_800B51C4, M2C_FIELD(arg0, s16 *, 0x56), 0x400);
        if (temp_v0 >= 0) {
            if (temp_v0 < 0x69) {

            } else {
                goto block_5;
            }
        } else if (-temp_v0 >= 0x69) {
block_5:
            M2C_FIELD(arg0, s8 *, 0xAC) = 0x10;
        }
        M2C_FIELD(arg0, u8 *, 9) = (u8) (M2C_FIELD(arg0, u8 *, 9) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010EB94);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010EC64);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010ED68(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 2;
        M2C_FIELD(arg0, u8 *, 9) = (u8) (M2C_FIELD(arg0, u8 *, 9) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010ED90);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010EDD4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010EE7C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010EEB0(void *arg0) {
    u16 temp_v0;

    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        temp_v0 = M2C_FIELD(arg0, u16 *, 0x34C) - 1;
        M2C_FIELD(arg0, u16 *, 0x34C) = temp_v0;
        if ((temp_v0 << 0x10) == 0) {
            M2C_FIELD(arg0, s8 *, 0xAC) = 0;
            M2C_FIELD(arg0, u8 *, 9) = (u8) (M2C_FIELD(arg0, u8 *, 9) + 1);
        }
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010EEF4(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        M2C_FIELD(arg0, s8 *, 8) = 1;
        M2C_FIELD(arg0, s8 *, 9) = 0;
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) & 0xFFFD);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010EF20);

void func_8010F020(u8 *work) {
    D_8011E134[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010F05C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010F0A4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010F1B8);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010F2D4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010F3A0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010F4A4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010F51C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010F780);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F888(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        M2C_FIELD(arg0, s8 *, 8) = 2;
        M2C_FIELD(arg0, s8 *, 9) = 0;
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) & 0xFFFD);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010F8B4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010F8E8);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010FA68);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010FBB8);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010FD88);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80110018);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801101D4);
M2C_UNK func_8003187C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801103D0(void *arg0) {
    func_8003187C();
    func_800318D8(M2C_FIELD(arg0, void **, 0x514));
    func_800318D8(M2C_FIELD(arg0, void **, 0x518));
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80110410);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8011047C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801106F0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801109A4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80110CA0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801110E8);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80111218);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80111450);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80111508);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80111650);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80111B08);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80111DC0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801120A8);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8011243C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801127A4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80112918);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80112B5C);

extern TextureOffset D_8011E278[], D_8011E290[];
s32 rsin(s32);
s32 rcos(s32);
void func_80030150(void *, void *);
s16 func_801135DC(ThrownObject *);

/* Launch an object: set its speed from the facing angle and prepare its sprite. */
void func_80112C84(ThrownObject *object) {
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
        object->u = D_8011E290[object->frame].u;
        object->v = D_8011E290[object->frame].v;
    } else {
        object->u = D_8011E278[object->frame].u;
        object->v = D_8011E278[object->frame].v;
    }
    object->radius = 0x20;
    object->x74 = 1;
    object->flags |= 2;
    if (func_801135DC(object)) {
        object->routine = 3;
        object->xD = 0;
    }
    object->drawX = object->pos.x;
    object->drawY = object->pos.y - 0x10;
    object->drawZ = object->pos.z;
    object->xE &= ~4;
    object->routine++;
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80112E7C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801130F0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801131FC);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80113490);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801135DC);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80113878);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8011396C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801139C4);

void func_80113A00(u8 *work) {
    D_8011E2BC[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80113A3C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80113D08);

extern u8 D_8011E2D0[];
void func_800318D8(void *);
void func_8002FEA4(void *, s32, s32, s32);
TrailEffect *func_80031618(void);
s32 func_80049C24(void *);
void func_800341BC(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);

/* Move a shot, animate it, leave a trail and check whether it hit something. */
void func_80113F64(Projectile *shot) {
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
        shot->u = D_8011E2D0[shot->frame];
        shot->v = D_8011E2D0[shot->frame + 1];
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

extern u8 D_8011E2D0[];

/* Move a shot, animate it, leave a trail and check whether it hit something. */
void func_8011417C(Projectile *shot) {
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
        shot->u = D_8011E2D0[shot->frame];
        shot->v = D_8011E2D0[shot->frame + 1];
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

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80114394);
extern s32 (*D_8011E2D8[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801143B4(void *arg0) {
    D_8011E2D8[M2C_FIELD(arg0, u8 *, 8)]();
    M2C_FIELD(arg0, s32 *, 0xD0) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80114400);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801144E8);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801149F0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80114A10);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80114A18);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80114D5C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80114EE0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80115014);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801157F0);
extern s32 (*D_8011E304[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80115898(void *arg0) {
    D_8011E304[M2C_FIELD(arg0, u8 *, 8)]();
    M2C_FIELD(arg0, s32 *, 0xbc) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801158E4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80115A0C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80115BD0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80115BF0);

void func_80115D78(u8 *work) {
    D_8011E314[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80115DB4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80115E60);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8011600C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801160BC(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0xE8) != 0) {
        M2C_FIELD(arg0, s16 *, 0x54) = 0x40;
        M2C_FIELD(arg0, s16 *, 0x44) = 0xC8;
        M2C_FIELD(arg0, s16 *, 0x10A) = 0x20;
        M2C_FIELD(arg0, s16 *, 0xD2) = 0x5A;
        M2C_FIELD(arg0, s16 *, 0x46) = 0;
        M2C_FIELD(arg0, s16 *, 0x4E) = 0;
        M2C_FIELD(arg0, s8 *, 9) = 4;
        M2C_FIELD(arg0, s8 *, 0xA) = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80116104);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801161E0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801162EC);

void func_801163B4(u8 *work);
void func_801163F0(u8 *work);

/* Runs the setup step first and the update step afterwards. */
void func_80116374(u8 *work) {
    if (work[0xA] == 0) {
        func_801163B4(work);
    } else {
        func_801163F0(work);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801163B4(u8 *work) {
    s16 temp_v1;

    temp_v1 = M2C_FIELD(work, s16 *, 0x54);
    if (temp_v1 == 0xC0) {
        M2C_FIELD(work, u8 *, 0xA) = (u8) (M2C_FIELD(work, u8 *, 0xA) + 1);
        return;
    }
    M2C_FIELD(work, s16 *, 0x54) = (s16) (temp_v1 + 0x20);
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801163F0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801164BC);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8011650C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8011656C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8011661C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801166C4);

void func_8011678C(u8 *work);
void func_80116800(u8 *work);

/* Runs the setup step first and the update step afterwards. */
void func_8011674C(u8 *work) {
    if (work[0xA] == 0) {
        func_8011678C(work);
    } else {
        func_80116800(work);
    }
}

extern s32 D_800B51C4;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8011678C(u8 *work) {
    s16 temp_v0;

    temp_v0 = func_80031BEC(work + 0x14, &D_800B51C4, M2C_FIELD(work, s16 *, 0x56), 0x80);
    if ((temp_v0 << 0x10) != 0) {
        M2C_FIELD(work, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(work, s16 *, 0x56) + temp_v0) & 0xFFF);
        return;
    }
    M2C_FIELD(work, u8 *, 0xA) = (u8) (M2C_FIELD(work, u8 *, 0xA) + 1);
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80116800);

void func_80116968(u8 *work);
void func_80116A30(u8 *work);

/* Runs the setup step first and the update step afterwards. */
void func_80116928(u8 *work) {
    if (work[0xA] == 0) {
        func_80116968(work);
    } else {
        func_80116A30(work);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80116968);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80116A30(u8 *work) {
    if (M2C_FIELD(work, s32 *, 0xEC) & 1) {
        M2C_FIELD(work, s16 *, 0x44) = 0;
    }
    if (M2C_FIELD(work, s8 *, 0x74) == 0) {
        M2C_FIELD(work, s16 *, 0xD0) = 0x1E;
        M2C_FIELD(work, s8 *, 9) = 3;
        M2C_FIELD(work, s8 *, 0xA) = 0;
        return;
    }
    func_8002FEA4(work, (s32) M2C_FIELD(work, s16 *, 0x44), (s32) M2C_FIELD(work, s16 *, 0x46), (s32) M2C_FIELD(work, s16 *, 0x48));
    M2C_FIELD(work, s16 *, 0x46) = (s16) ((u16) M2C_FIELD(work, s16 *, 0x46) + M2C_FIELD(work, u16 *, 0x4E));
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80116AB8);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80116BB8);

void func_80116BD8(u8 *work) {
    D_8011E398[work[0x8]](work);
}

void func_80116C14(StageEffect *effect) {
    initStageEffect(effect);
}

void func_80031988(void *work);

/* Fades and grows the effect until its counter runs out, then closes it. */
void func_80116EA4(StageEffect *effect) {
    if (--effect->xA.bytes.high == 0) {
        func_80031988(effect);
    } else {
        effect->color += 0xFFDFDFE0;
        effect->x24 += 8;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80116F08);

/* Shrinks and fades the effect, and closes it once its size reaches zero. */
void func_80116FEC(StageEffect *effect) {
    s16 size = effect->x24;

    if (size <= 0) {
        func_80031988(effect);
    } else {
        effect->x24 = size - 8;
        effect->color -= effect->x26;
    }
}

/* Fades and resizes the effect until its counter runs out, then closes it. */
void func_80117040(StageEffect *effect) {
    if (effect->x9 == 0) {
        func_80031988(effect);
    } else {
        effect->color += 0xFFF5F5F6;
        effect->x24 += effect->variant;
        effect->x9--;
    }
}

void func_801170B0(u8 *work) {
    D_8011E3AC[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801170EC);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80117180);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801171FC);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80117204);

void func_8011720C(u8 *work) {
    D_8011E3BC[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80117248);
s32 func_80048C60(M2C_UNK *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80117300(void *arg0) {
    if (func_80048C60(&D_800B51C4) == M2C_FIELD(arg0, u16 *, 0xC)) {
        M2C_FIELD(arg0, u8 *, 4) = (u8) (M2C_FIELD(arg0, u8 *, 4) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80117354);

void func_80117488(u8 *work) {
    D_8011E41C[work[0x8]](work);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801174C4(void *arg0) {
    M2C_FIELD(arg0, s8 *, 9) = 0;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    M2C_FIELD(arg0, s8 *, 0xB) = 0;
    M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801174E0);

void func_80117878(u8 *work) {
    D_8011E424[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801178B4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801179AC);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80117E6C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80118308);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8011864C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80118704);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80118878);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8011893C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80118A68);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80118B04);
extern s32 (*D_8011E4D8[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80118B30(void *arg0) {
    D_8011E4D8[M2C_FIELD(arg0, u8 *, 8)]();
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80118B7C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80118C3C);
M2C_UNK func_80031A4C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80118D98(void) {
    func_80031A4C();
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80118DB8);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80118DC0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80118FC0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80119074);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80119374);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80119390);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80119404);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801194C8);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801195F4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80119694);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801196C0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80119A5C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80119D50);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80119D6C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80119DE0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80119EA4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80119FD0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8011A070);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8011A09C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8011A440);

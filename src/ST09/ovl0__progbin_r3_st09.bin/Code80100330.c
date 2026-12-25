#include "common.h"
#include "stage_effect_init.h"
#include "stage_actor_update.h"
#include "stage_thrown_object.h"
#include "stage_projectile.h"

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
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801005F4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010061C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80100670);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010071C);

void func_8010074C(u8 *work) {
    D_8011DD64[work[0x4]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80100788);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80100AF8);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80100B20);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80100BF0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80100D14);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80100DF4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010116C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801012B4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80101580);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80101740);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80101780);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801017F0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80101C3C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80101E84);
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
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801076FC);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010779C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80107828);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80107870);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80107A14);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80107C28);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80107CDC);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80107D28);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80107E54);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80108098);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801080B8);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80108384);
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
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010A7EC);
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
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010BCC8);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010BD50);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010BDB4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010BE0C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010BE3C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010BED8);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010BFE4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010C0F4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010C144);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010C20C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010C37C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010C470);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010C4A4);

void func_8010C5F8(u8 *work) {
    D_8011E060[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010C634);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010C6DC);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010C6F8);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010C720);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010C758);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010C7F4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010C8BC);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010C9A8);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010CAB4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010CC98);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010CCE0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010CD7C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010CDEC);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010D0C0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010D148);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010D248);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010D2FC);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010D33C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010D3A4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010D45C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010D4FC);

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
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010DCB4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010DD00);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010DD90);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010DDF4);

void func_8010DED8(u8 *work) {
    D_8011E0D8[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010DF14);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010DFF4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010E12C);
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
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010E2C8);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010E33C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010E360);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010E3B0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010E3B8);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010E3D0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010E3FC);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010E430);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010E460);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010E480);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010E7BC);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010E94C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010EA34);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010EAC8);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010EB04);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010EB94);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010EC64);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010ED68);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010ED90);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010EDD4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010EE7C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010EEB0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010EEF4);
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
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010F888);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010F8B4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010F8E8);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010FA68);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010FBB8);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8010FD88);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80110018);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801101D4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801103D0);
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
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801143B4);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80114400);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801144E8);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801149F0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80114A10);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80114A18);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80114D5C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80114EE0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80115014);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801157F0);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80115898);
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
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801160BC);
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

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801163B4);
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

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_8011678C);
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
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80116A30);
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
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80117300);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80117354);

void func_80117488(u8 *work) {
    D_8011E41C[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_801174C4);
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
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80118B30);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80118B7C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80118C3C);
INCLUDE_ASM("config/overlay/splat.us.ST09/../../../asm/ST09/ovl0__progbin_r3_st09.bin/nonmatchings/Code80100330", func_80118D98);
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

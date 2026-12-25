#include "common.h"
#include "stage_actor_update.h"

typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  x4;       /* 0x04 - event step */
} EVE_WORK;

typedef struct SCE_TBL {
    u32  num;
    u8  *list;
} SCE_TBL;

void func_8001DF10(SCE_TBL *st);
void func_80100988(void);
extern SCE_TBL D_80117294;
extern SCE_TBL D_8011729C;

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_80117500[])(u8 *);
extern void (*D_80117534[])(u8 *);
extern void (*D_80117540[])(u8 *);
extern void (*D_80117590[])(u8 *);
extern void (*D_801175AC[])(u8 *);
extern void (*D_80117630[])(u8 *);
extern void (*D_80117660[])(u8 *);
extern void (*D_80117664[])(u8 *);
extern void (*D_80117670[])(u8 *);
extern void (*D_80117720[])(u8 *);
extern void (*D_80117740[])(u8 *);
extern void (*D_80117764[])(u8 *);
extern void (*D_80117770[])(u8 *);
extern void (*D_80117784[])(u8 *);
extern void (*D_80117838[])(u8 *);
extern void (*D_80118208[])(u8 *);
extern void (*D_80118238[])(u8 *);
extern void (*D_80118288[])(u8 *);
extern void (*D_80118324[])(u8 *);
extern void (*D_80118380[])(u8 *);
extern void (*D_801183EC[])(u8 *);
extern void (*D_801183FC[])(u8 *);
extern void (*D_80118408[])(u8 *);
extern void (*D_80118420[])(u8 *);
extern void (*D_80118434[])(u8 *);
extern void (*D_801184E4[])(u8 *);
extern void (*D_80118570[])(u8 *);
extern void (*D_801189D4[])(u8 *);
extern void (*D_80118C34[])(u8 *);
extern void (*D_80118C3C[])(u8 *);
extern void (*D_80118C48[])(u8 *);
extern void (*D_80118C60[])(u8 *);

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801002E8);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80100350);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801004D8);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010051C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801005BC);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80100664);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801006DC);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801007D0);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80100800);

void func_80100808(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_80117294);
        evp->x4 = 0xFF;
    }
}

void func_80100854(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_8011729C);
        func_80100988();
        evp->x4 = 0xFF;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801008A8);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80100920);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80100968);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80100988);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801009C8);

void func_80100B70(u8 *work) {
    D_80117500[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80100BAC);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80100CA0);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80100DDC);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80100FA4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010103C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80101134);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80101174);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801011FC);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010123C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010127C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801012E8);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010150C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010160C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80101614);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80101704);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801017DC);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010181C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010185C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801018E4);

void func_80101938(u8 *work) {
    D_80117534[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80101974);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80101A84);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80101ADC);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80101B28);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80101B84);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80101BD8);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80101BF8);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80101C4C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80101C94);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80101D1C);

void func_80101D3C(u8 *work) {
    D_80117540[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80101D78);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80101E4C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80101F30);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80101F60);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80102088);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80102280);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801024F4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80102600);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80102894);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801029E0);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80102C7C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80102D70);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80102DC8);

void func_80102E04(u8 *work) {
    D_80117590[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80102E40);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010310C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80103368);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80103580);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80103798);

void func_801037B8(u8 *work) {
    D_801175AC[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801037F4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801038A0);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80103A4C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80103AFC);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80103B44);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80103C20);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80103D2C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80103DB4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80103DF4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80103E30);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80103EFC);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80103F4C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80103FAC);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010405C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80104104);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010418C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801041CC);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80104240);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80104368);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801043A8);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80104470);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801044F8);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801045F8);

void func_80104618(u8 *work) {
    D_80117630[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80104654);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801048E4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80104948);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80104A2C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80104A80);

void func_80104AF0(u8 *work) {
    D_80117660[work[0x3]](work);
}

void func_80104B2C(u8 *work) {
    D_80117664[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80104B68);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80104C9C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80104F10);

void func_80104F54(u8 *work) {
    D_80117670[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80104F90);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80105088);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80105548);

void func_801059E4(u8 *work) {
    D_80117720[work[0x3]](work);
}

void func_80105A20(u8 *work) {
    D_80117740[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80105A5C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80105E98);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80105EF4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80105F14);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80106248);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80106408);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801066AC);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80106834);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010688C);

void func_801068E4(u8 *work) {
    D_80117764[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80106920);

void func_801069B8(u8 *work) {
    D_80117770[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801069F4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80106A14);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80106A9C);

void func_80106DD4(u8 *work) {
    D_80117764[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80106E10);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80106E18);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80106E8C);

void func_80106F6C(u8 *work) {
    D_80117784[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80106FA8);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801070D8);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010710C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80107114);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80107134);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010713C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801071C4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80107248);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80107318);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80107338);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80107340);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80107410);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80107480);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010750C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80107640);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801078B4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801078D4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801079DC);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80107A38);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80107B1C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80107C48);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80107D40);

void func_80107DA0(u8 *work) {
    D_80117838[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80107DDC);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80108090);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010834C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80108530);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80108824);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80108840);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801088B4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80108978);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80108AA4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80108B44);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80108B70);

void func_80108F14(u8 *work) {
    D_80118208[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80108F50);

extern ActorParams D_80117CAC[];
s32 func_8010B87C(struct ACTOR_WORK *, s16, s32);
void func_8010B6D4(UpdateActor *);
extern void (*D_80118214[])(UpdateActor *);

void func_80109110(UpdateActor *actor) {
    ActorParams *params = &D_80117CAC[actor->kind];
    UpdateState *state = &actor->state;

    if (!(func_8010B87C((struct ACTOR_WORK *)actor, 0, state->range) & 0xFF)) {
        return;
    }
    saveActorPose(actor);
    if (state->flags & 2) {
        func_8010B6D4(actor);
    }
    D_80118214[actor->step](actor);

    finishActorUpdate(actor, state, params);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801092CC);

void func_801092EC(u8 *work) {
    D_80118238[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80109328);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80109398);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010940C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80109474);

void func_80109490(u8 *work) {
    D_80118288[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801094CC);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80109524);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80109688);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010976C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80109794);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80109810);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010988C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801098F0);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801099D8);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80109A94);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80109B38);

void func_80109B7C(u8 *work) {
    D_80118324[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80109BB8);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80109BEC);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80109D58);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80109F2C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010A05C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010A084);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010A12C);

void func_8010A1B8(u8 *work) {
    D_80118380[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010A1F4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010A250);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010A478);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010A618);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010A640);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010A6E8);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010A74C);

void func_8010A79C(u8 *work) {
    D_801183EC[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010A7D8);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010A8C4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010A998);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010AA3C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010AAC0);

void func_8010AB84(u8 *work) {
    D_801183FC[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010ABC0);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010ACAC);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010AD80);

void func_8010AE44(u8 *work) {
    D_80118408[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010AE80);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010AFD4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010B024);

void func_8010B088(u8 *work) {
    D_80118420[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010B0C4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010B224);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010B2AC);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010B364);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010B3BC);

void func_8010B490(u8 *work) {
    D_80118434[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010B4CC);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010B5B4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010B634);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010B6D4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010B73C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010B7DC);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010B7EC);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010B82C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010B87C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010B924);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010B9F0);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010BB8C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010BFC4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010C0DC);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010C23C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010C2AC);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010C388);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010C400);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010C420);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010C46C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010C504);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010C56C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010C64C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010C764);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010C93C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010CAD4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010D3E8);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010D408);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010D4C4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010D5B0);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010D718);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010D7A0);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010D804);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010D85C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010D88C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010D928);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010D9F8);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010DA34);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010DB44);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010DB94);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010DC5C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010DDCC);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010DEC0);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010DEF4);

void func_8010E048(u8 *work) {
    D_801184E4[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010E084);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010E12C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010E148);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010E170);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010E1A8);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010E244);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010E30C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010E3F8);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010E504);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010E6E8);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010E730);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010E7CC);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010E83C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010EB10);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010EB98);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010EC98);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010ED4C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010ED8C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010EDF4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010EEAC);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010EF4C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010EFD4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010F310);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010F4A0);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010F588);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010F61C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010F658);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010F6E8);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010F7B8);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010F8BC);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010F8E4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010F928);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010F9D0);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010FA04);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010FA48);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010FA74);

void func_8010FB74(u8 *work) {
    D_80118570[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010FBB0);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010FBF8);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010FD0C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010FE28);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010FEF4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010FFF8);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80110070);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801102D4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801103DC);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80110408);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8011043C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801105BC);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8011070C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80110870);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801109F0);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80110A10);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80110D6C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80110E1C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80110FF4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80111004);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80111230);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80111474);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801114F0);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801115A8);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80111634);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801116A4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80111814);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801119CC);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80111B50);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80111E70);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80111E90);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80111F88);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80112180);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80112348);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80112638);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80112850);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80112A54);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80112B64);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80112D7C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80112F78);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8011305C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801131F8);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8011341C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801134E4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80113758);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80113794);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801137D0);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801138B8);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801138C0);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80113910);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80113958);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801139A8);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801139E8);

void func_80113C58(u8 *work) {
    D_801189D4[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80113C94);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80113D30);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80113D98);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80113F8C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80114040);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80114088);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80114138);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8011417C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801142D4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801144F4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8011459C);

void func_80114620(u8 *work) {
    D_80118C34[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8011465C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80114748);

void func_80114960(u8 *work) {
    D_80118C3C[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8011499C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801149A8);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801149E4);

void func_80114B8C(u8 *work) {
    D_80118C48[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80114BC8);

void func_80114CF0(u8 *work) {
    D_80118C60[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80114D2C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80114E98);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80114F98);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80115060);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801150B0);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801150D4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801150F4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80115268);

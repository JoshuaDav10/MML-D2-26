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
extern SCE_TBL D_80119890;

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_801198A0[])(u8 *);
extern void (*D_80119D08[])(u8 *);
extern void (*D_8011A2E8[])(u8 *);
extern void (*D_8011B170[])(u8 *);
extern void (*D_8011B1A0[])(u8 *);
extern void (*D_8011B1F0[])(u8 *);
extern void (*D_8011B28C[])(u8 *);
extern void (*D_8011B2E8[])(u8 *);
extern void (*D_8011B354[])(u8 *);
extern void (*D_8011B364[])(u8 *);
extern void (*D_8011B370[])(u8 *);
extern void (*D_8011B388[])(u8 *);
extern void (*D_8011B39C[])(u8 *);
extern void (*D_8011B42C[])(u8 *);
extern void (*D_8011B610[])(u8 *);
extern void (*D_8011B658[])(u8 *);
extern void (*D_8011B76C[])(u8 *);
extern void (*D_8011BC60[])(u8 *);
extern void (*D_8011BCBC[])(u8 *);
extern void (*D_8011BD50[])(u8 *);
extern void (*D_8011BE54[])(u8 *);
extern void (*D_8011BE60[])(u8 *);
extern void (*D_8011BE6C[])(u8 *);
extern void (*D_8011BE94[])(u8 *);
extern void (*D_8011C164[])(u8 *);
extern void (*D_8011C16C[])(u8 *);
extern void (*D_8011C178[])(u8 *);
extern void (*D_8011C404[])(u8 *);
extern void (*D_8011C40C[])(u8 *);
extern void (*D_8011C41C[])(u8 *);

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010037C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801003E4);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80100570);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80100598);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801005EC);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010069C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801006F0);

void func_801007BC(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_80119890);
        evp->x4 = 0xFF;
    }
}

void func_80100808(u8 *work) {
    D_801198A0[work[0x4]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80100844);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80100A64);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80100AF8);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80100C34);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80100CAC);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80100D10);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80100D74);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80100E2C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80100E8C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80100F84);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80100FA8);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80100FDC);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80101048);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80101070);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80101110);

void func_80101234(u8 *work) {
    D_80119D08[work[0x4]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80101270);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80101480);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80101524);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801016A4);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010179C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80101864);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80101890);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801018BC);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801018E8);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80101914);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801019B0);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80101BD0);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80101C24);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80101C54);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80101CC8);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80101D40);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80101D98);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80101E2C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80101E90);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80101FB4);

void func_80102234(u8 *work) {
    D_8011A2E8[work[0x4]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80102270);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80102430);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801024DC);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010255C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801026E4);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80102704);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801027F4);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801028E8);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010295C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80102AA8);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80102B30);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80102BDC);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80102CB4);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80102D90);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80102DD8);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80102F24);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80102F98);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80103020);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801030BC);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80103144);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80103238);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80103240);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801033C8);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80103410);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010355C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801035D0);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80103724);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801037AC);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80103858);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801038C0);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010395C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80103A1C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80103BC0);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80103BC8);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80103C10);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80103D5C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80103DE0);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80103E68);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80103F3C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80103FC4);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010403C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801040E8);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801041A8);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80104254);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801042DC);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80104364);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80104404);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010444C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80104598);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801045F8);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801048FC);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80105118);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801053B0);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801053E4);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80105404);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010552C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80105790);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801058E4);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80105DC8);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80105DF4);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801060E0);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801060F8);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80106228);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80106278);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80106550);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80106838);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801068C8);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80106958);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801069E4);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80106A70);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80106B08);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80106C90);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80106E4C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80106F6C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801070B0);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801070D0);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80107130);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801071A0);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801071D0);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80107298);

void func_801072A0(u8 *work) {
    D_8011B170[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801072DC);

extern ActorParams D_8011AC14[];
s32 func_80109C08(struct ACTOR_WORK *, s16, s32);
void func_80109A60(UpdateActor *);
extern void (*D_8011B17C[])(UpdateActor *);

void func_8010749C(UpdateActor *actor) {
    ActorParams *params = &D_8011AC14[actor->kind];
    UpdateState *state = &actor->state;

    if (!(func_80109C08((struct ACTOR_WORK *)actor, 0, state->range) & 0xFF)) {
        return;
    }
    saveActorPose(actor);
    if (state->flags & 2) {
        func_80109A60(actor);
    }
    D_8011B17C[actor->step](actor);

    finishActorUpdate(actor, state, params);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80107658);

void func_80107678(u8 *work) {
    D_8011B1A0[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801076B4);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80107724);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80107798);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80107800);

void func_8010781C(u8 *work) {
    D_8011B1F0[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80107858);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801078B0);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80107A14);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80107AF8);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80107B20);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80107B9C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80107C18);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80107C7C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80107D64);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80107E20);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80107EC4);

void func_80107F08(u8 *work) {
    D_8011B28C[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80107F44);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80107F78);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801080E4);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801082B8);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801083E8);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80108410);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801084B8);

void func_80108544(u8 *work) {
    D_8011B2E8[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80108580);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801085DC);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80108804);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801089A4);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801089CC);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80108A74);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80108AD8);

void func_80108B28(u8 *work) {
    D_8011B354[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80108B64);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80108C50);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80108D24);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80108DC8);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80108E4C);

void func_80108F10(u8 *work) {
    D_8011B364[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80108F4C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80109038);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010910C);

void func_801091D0(u8 *work) {
    D_8011B370[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010920C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80109360);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801093B0);

void func_80109414(u8 *work) {
    D_8011B388[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80109450);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801095B0);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80109638);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801096F0);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80109748);

void func_8010981C(u8 *work) {
    D_8011B39C[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80109858);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80109940);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801099C0);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80109A60);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80109AC8);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80109B68);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80109B78);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80109BB8);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80109C08);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80109CB0);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80109DF4);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80109FA0);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80109FAC);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80109FE8);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010A110);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010A2D4);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010A490);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010A558);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010A604);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010A70C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010A834);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010A95C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010AA4C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010AB6C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010AC10);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010ACE0);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010ADC4);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010AE94);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010AF98);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010B0B8);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010B118);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010B288);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010B2D4);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010B320);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010B394);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010B3F4);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010B470);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010B4BC);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010B6D8);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010B8D4);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010B914);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010BAFC);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010BBA0);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010BE88);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010BED8);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010C060);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010C1EC);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010C264);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010C3B0);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010C69C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010C8C0);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010CC38);

void func_8010CC58(u8 *work) {
    D_8011B42C[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010CC94);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010CD90);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010CEA0);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010CEC0);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010CEE0);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010D118);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010D288);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010D494);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010D558);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010D6AC);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010D8D0);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010DA20);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010DB7C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010DC28);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010DDD8);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010DEF4);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010E34C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010E36C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010E574);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010E5F0);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010E698);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010E72C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010E7C0);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010E854);

void func_8010E8A0(u8 *work) {
    D_8011B610[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010E8DC);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010EC84);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010F0FC);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010F104);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010F128);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010F158);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010F160);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010F1B4);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010F1D4);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010F1F4);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010F29C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010F34C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010F3B8);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010F498);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010F534);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010F6F8);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010F960);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010F9CC);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010FA0C);

void func_8010FA3C(u8 *work) {
    D_8011B658[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010FA78);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010FB6C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010FC18);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80110058);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8011010C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801101EC);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801102A4);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80110540);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8011083C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80110964);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80110B5C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80110DD0);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80110EDC);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80111170);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801112BC);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80111558);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8011164C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801116A4);

void func_801116E0(u8 *work) {
    D_8011B76C[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8011171C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8011180C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80111884);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80111934);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80111970);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80111A9C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80111BB4);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80111D44);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80111E90);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80112004);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801123C0);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8011250C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80112608);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801127A0);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8011285C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80112B00);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80112C18);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80112CA8);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80112D10);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80112F18);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80113120);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801131F0);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8011325C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80113324);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80113410);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8011349C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801134D0);

void func_801134F0(u8 *work) {
    D_8011BC60[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8011352C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80113674);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801136D4);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801137DC);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80113848);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8011396C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80113A40);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80113A60);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80113ACC);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80113BC4);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80113D00);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80113E24);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80113F64);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8011408C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8011413C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80114268);

void func_80114324(u8 *work) {
    D_8011BCBC[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80114360);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801145F0);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80114654);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80114738);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8011478C);

void func_801147FC(u8 *work) {
    D_8011BD50[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80114838);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80114A14);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80114B24);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80114B44);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80114C94);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80114DAC);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80114E3C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80114E5C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80114F1C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80114F54);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80114FB4);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80115048);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80115068);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80115270);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80115478);

void func_801154F4(u8 *work) {
    D_8011BE54[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80115530);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80115570);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80115760);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80115780);

void func_801159EC(u8 *work) {
    D_8011BE60[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80115A28);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80115BCC);

void func_80115E60(u8 *work) {
    D_8011BE6C[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80115E9C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8011602C);

void func_80116134(u8 *work) {
    D_8011BE94[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80116170);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80116228);

void func_80116304(u8 *work) {
    D_8011C164[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80116340);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801163DC);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80116444);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80116638);

void func_801166EC(u8 *work) {
    D_8011C16C[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80116728);

void func_80116A2C(u8 *work) {
    D_8011C178[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80116A68);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80116A88);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801170A8);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80117220);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80117300);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8011754C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80117830);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80117938);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80117A74);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80117B14);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80117C50);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80117DD8);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80117DFC);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80117E2C);

void func_80117ED0(u8 *work) {
    D_8011C404[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80117F0C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80117F30);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801183FC);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80118404);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80118448);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80118450);

void func_8011847C(u8 *work) {
    D_8011C40C[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801184B8);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801184C0);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80118504);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8011850C);

void func_8011853C(u8 *work) {
    D_8011C41C[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80118578);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80118580);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80118594);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801185D4);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801186E8);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80118730);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80118758);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801187D4);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80118824);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80118854);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801188B4);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80118978);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80118A74);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80118B38);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80118C34);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80118D00);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80118D40);

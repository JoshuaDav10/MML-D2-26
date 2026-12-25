#include "common.h"
#include "stage_actor_update.h"
#include "stage_talk_update.h"
#include "stage_flyer_update.h"
#include "stage_hop_actor.h"
#include "stage_spawn_actor.h"
#include "stage_npc.h"
#include "stage_npc_actor.h"
#include "stage_flying_actor.h"
#include "stage_anim_actor.h"
#include "stage_spinning_actor.h"
#include "stage_hazard.h"
#include "stage_thrown_object.h"
#include "stage_path_actor.h"
#include "stage_falling_part.h"
#include "stage_treasure_event.h"
#include "stage_sequence_work.h"
#include "stage_palette_anim.h"

typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  x4;       /* 0x04 - event step */
} EVE_WORK;

void func_80105C18(s8);

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_8012EF08[])(u8 *);
extern void (*D_80130AFC[])(u8 *);
extern void (*D_801310E8[])(u8 *);
extern void (*D_80131118[])(u8 *);
extern void (*D_80131168[])(u8 *);
extern void (*D_80131204[])(u8 *);
extern void (*D_80131260[])(u8 *);
extern void (*D_801312CC[])(u8 *);
extern void (*D_801312DC[])(u8 *);
extern void (*D_801312E8[])(u8 *);
extern void (*D_80131300[])(u8 *);
extern void (*D_80131314[])(u8 *);
extern void (*D_80131320[])(u8 *);
extern void (*D_801317FC[])(u8 *);
extern void (*D_80131830[])(u8 *);
extern void (*D_80132124[])(u8 *);
extern void (*D_801321B4[])(u8 *);
extern void (*D_801322A0[])(u8 *);
extern void (*D_801322A8[])(u8 *);
extern void (*D_801322B8[])(u8 *);
extern void (*D_801323CC[])(u8 *);
extern void (*D_80132408[])(u8 *);
extern void (*D_80137618[])(u8 *);
extern void (*D_80137644[])(u8 *);
extern void (*D_8013764C[])(u8 *);
extern void (*D_80137664[])(u8 *);
extern void (*D_80137690[])(u8 *);
extern void (*D_801376A8[])(u8 *);
extern void (*D_80137744[])(u8 *);
extern void (*D_801378A0[])(u8 *);
extern void (*D_80137A80[])(u8 *);
extern void (*D_80137D98[])(u8 *);

extern u8 D_8012D9C4[];
extern u8 D_8012DB04[];
extern u8 D_8012DB2C[];
extern u8 D_8012DBEC[];
extern u8 D_8012DC1C[];
extern u8 D_8012DC30[];

/* Points the scene system's scratchpad slots at this stage's tables. */
void func_8010088C(void) {
    *(u8 **)0x1F800058 = D_8012D9C4;
    *(u8 **)0x1F80005C = D_8012DB04;
    *(u8 **)0x1F800060 = D_8012DB2C;
    *(u8 **)0x1F800064 = D_8012DBEC;
    *(u8 **)0x1F800068 = D_8012DC1C;
    *(u8 **)0x1F80006C = D_8012DC30;
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801008F4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80100B5C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80100BDC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80100C9C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80100D90);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80100E08);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010105C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801011A0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80101220);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80101228);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010127C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80101330);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801013E0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80101420);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801016E8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801016F0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801017C4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801019DC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80101A70);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80101BE4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80101C24);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80101ED0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80101F1C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80101FC0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80102008);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801020B4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80102130);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80102150);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010216C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80102188);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801021D4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801021F4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80102374);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801023AC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010249C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801024FC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80102588);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80102854);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801028B8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801028D0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80102944);

void func_80102A6C(u8 *work) {
    D_8012EF08[work[0x4]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80102AA8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80102BDC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80102E3C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010301C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801032A0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80103558);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80103560);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80103610);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80103660);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801036C8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80103734);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010373C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80103744);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80103768);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801037CC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801038C4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80103A58);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80103B10);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80103E68);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80104000);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80104250);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801044F4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80104774);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80104BD0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80104E08);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80104FFC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80105220);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801052D8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010573C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010582C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80105944);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80105AA8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80105BF0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80105C18);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80105D08);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80105E2C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80105F2C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010602C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80106074);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80106098);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801060D4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80106514);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010651C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80106524);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80106564);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80106670);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801066D4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801067A0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801067D0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80106840);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010689C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801068A4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801068F4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80106934);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80106B28);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80106C08);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80106CCC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80106E38);

void func_80107010(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80105C18(7);
        evp->x4 = 0xFF;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80107054);

void func_801070D0(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80105C18(7);
        func_80105C18(24);
        evp->x4 = 0xFF;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010711C);

void func_80107198(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80105C18(11);
        evp->x4 = 0xFF;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801071DC);

void func_80107258(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80105C18(11);
        evp->x4 = 0xFF;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010729C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801072A4);

void func_80107320(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80105C18(12);
        evp->x4 = 0xFF;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80107364);

void func_801073E0(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80105C18(12);
        func_80105C18(25);
        evp->x4 = 0xFF;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010742C);

void func_801074A8(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80105C18(14);
        func_80105C18(25);
        evp->x4 = 0xFF;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801074F4);

void func_80107570(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80105C18(14);
        evp->x4 = 0xFF;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801075B4);

void func_80107660(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80105C18(16);
        evp->x4 = 0xFF;
    }
}

void func_801076A4(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80105C18(26);
        evp->x4 = 0xFF;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801076E8);

void func_80107794(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80105C18(18);
        evp->x4 = 0xFF;
    }
}

void func_801077D8(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80105C18(26);
        evp->x4 = 0xFF;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010781C);

void func_801078C8(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80105C18(20);
        evp->x4 = 0xFF;
    }
}

void func_8010790C(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80105C18(27);
        evp->x4 = 0xFF;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80107950);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801079D0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80107CC8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80107CEC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80107D68);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80107DB4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80107E08);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80107FF0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80108324);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80108590);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801085CC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80108888);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801088F4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80108A54);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80108BA4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80108DFC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80109028);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801090AC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80109198);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80109288);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80109510);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801095E0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010984C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80109AE4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80109D44);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80109E70);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80109E84);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80109F84);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010A21C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010A508);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010A608);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010A814);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010A860);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010A9EC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010AC70);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010AC90);

void func_8002FEA4(void *, s32, s32, s32);
s32 func_8004B414(void *);

/* Make an actor hop: crouch, rise and fall along an arc, then land and recover. */
void func_8010ACFC(HopActor *actor) {
    HopState *state = &actor->state;
    s32 contact;

    switch (actor->step) {
    case 0:
        actor->step++;
        actor->action = 0x21;
        actor->speedX = 13;
        actor->speedY = -24;
        actor->x110 = 7;
        state->timer = 4;
        state->x8 = 0;
        state->flags &= ~8;
        /* fallthrough */
    case 1:
        if (--state->timer >= 0) {
            if (state->timer < 2) {
                func_8002FEA4(actor, actor->speedX, actor->speedY, 0);
                func_8004B414(actor);
            }
            break;
        }
        state->timer = 7;
        actor->action = 0x22;
        actor->step++;
        /* fallthrough */
    case 2:
        state->timer--;
        actor->speedY = (4 - state->timer) << 3;
        func_8002FEA4(actor, actor->speedX * 16, actor->speedY * 16, 0);
        contact = func_8004B414(actor);
        if (contact) {
            if (contact & 0xF00) {
                actor->speedX = 0;
            }
            if ((contact & 0x1000) && state->timer <= 0) {
                state->timer = 18;
                actor->action = 0x23;
                actor->step++;
            }
        }
        break;
    case 3:
        if (--state->timer < 0) {
            actor->x110 = 6;
            state->flags |= 0x109;
        }
        break;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010AECC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010B0C4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010B438);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010B5BC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010B814);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010B8B0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010B9E4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010BAD0);

void func_8010BBC0(u8 *work) {
    D_80130AFC[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010BBFC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010BD0C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010BE44);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010BE64);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010BF3C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010BFA4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010BFF8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010C1A8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010C1F4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010C37C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010C644);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010C664);

/* Make an actor hop: crouch, rise and fall along an arc, then land and recover. */
void func_8010C6D0(HopActor *actor) {
    HopState *state = &actor->state;
    s32 contact;

    switch (actor->step) {
    case 0:
        actor->step++;
        actor->action = 0x21;
        actor->speedX = 13;
        actor->speedY = -24;
        actor->x110 = 7;
        state->timer = 4;
        state->x8 = 0;
        state->flags &= ~8;
        /* fallthrough */
    case 1:
        if (--state->timer >= 0) {
            if (state->timer < 2) {
                func_8002FEA4(actor, actor->speedX, actor->speedY, 0);
                func_8004B414(actor);
            }
            break;
        }
        state->timer = 7;
        actor->action = 0x22;
        actor->step++;
        /* fallthrough */
    case 2:
        state->timer--;
        actor->speedY = (4 - state->timer) << 3;
        func_8002FEA4(actor, actor->speedX * 16, actor->speedY * 16, 0);
        contact = func_8004B414(actor);
        if (contact) {
            if (contact & 0xF00) {
                actor->speedX = 0;
            }
            if ((contact & 0x1000) && state->timer <= 0) {
                state->timer = 18;
                actor->action = 0x23;
                actor->step++;
            }
        }
        break;
    case 3:
        if (--state->timer < 0) {
            actor->x110 = 6;
            state->flags |= 9;
        }
        break;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010C8A0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010CA98);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010CE38);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010CFC4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010D1A8);

void func_8010D400(u8 *work) {
    D_801310E8[work[0x8]](work);
}

extern u8 D_801310DC[];
void func_8002F9C4(s32, s32);
void func_8010D5FC(UpdateActor *);

/* Sets up a new townsperson: settings for its kind, home position and angle,
 * activity range and first routine, then runs one update. */
void func_8010D43C(SpawnActor *actor) {
    SpawnState *state = &actor->state;

    actor->flags |= 2;
    if (actor->param) {
        func_8002F9C4((s32)actor, (s32)&actor->param);
    } else {
        func_8002F9C4((s32)actor, 0);
    }
    if (actor->kind == 0x26) {
        actor->x158 = 0x01D701D7;
        actor->x15C.word = 0x1D7;
    } else if (actor->kind == 0x24 || actor->kind == 0x30 ||
               actor->kind == 0x42 || actor->kind == 0x53 ||
               actor->kind == 0x5C || actor->kind == 0x44) {
        actor->x158 = 0x021A021A;
        actor->x15C.word = 0x21A;
    } else if (actor->kind == 0x5E) {
        actor->x158 = 0x020001C0;
        actor->x15C.word = 0x180;
    } else {
        actor->x158 = 0x02000200;
        actor->x15C.word = 0x200;
    }
    actor->x15C.halves.high = 0x4210;
    state->mode = 2;
    state->timer = 0;
    if (actor->options & 0x10) {
        state->range = 10000;
    } else {
        state->range = 5000;
    }
    state->home = actor->pos;
    state->homeAngle = actor->angle;
    actor->table = D_801310DC;
    actor->speed = 0;
    actor->x58 = 0;
    actor->x44 = 0;
    actor->x48 = 0;
    actor->x6E = 0;
    actor->xB0 = 0;
    actor->xB2 = 0;
    actor->x78 = 0;
    actor->routine = 1;
    actor->xA = 0;
    actor->xB = 0;
    actor->step = actor->options & 7;
    func_800322A8(actor, 0, 0);
    func_8010D5FC((UpdateActor *)actor);
}

extern ActorParams D_80130B8C[];
s32 func_8010FD68(struct ACTOR_WORK *, s16, s32);
void func_8010FBC0(UpdateActor *);
extern void (*D_801310F4[])(UpdateActor *);

void func_8010D5FC(UpdateActor *actor) {
    ActorParams *params = &D_80130B8C[actor->kind];
    UpdateState *state = &actor->state;

    if (!(func_8010FD68((struct ACTOR_WORK *)actor, 0, state->range) & 0xFF)) {
        return;
    }
    saveActorPose(actor);
    if (state->flags & 2) {
        func_8010FBC0(actor);
    }
    D_801310F4[actor->step](actor);

    finishActorUpdate(actor, state, params);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010D7B8);

void func_8010D7D8(u8 *work) {
    D_80131118[work[0xa]](work);
}

extern u8 D_80131128[][16];

s32 func_8010FCC8(u8 kind);

/* Starts the idle action and picks a random wait from the actor's table row. */
void func_8010D814(StageNpc *npc) {
    u8 *waits = D_80131128[npc->param0 & 3];

    npc->action = func_8010FCC8(npc->kind);
    npc->timer = waits[rand() & 0xF];
    npc->step++;
}

s32 func_8010FC28(u8 kind);

/* When the wait ends, starts the next action and sets how long it lasts. */
void func_8010D884(StageNpc *npc) {
    if (--npc->timer == 0) {
        if (npc->kind == 0x49) {
            npc->timer = 120;
        } else {
            npc->timer = 1;
        }
        npc->action = func_8010FC28(npc->kind);
        npc->step++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010D8F8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010D960);

void func_8010D97C(u8 *work) {
    D_80131168[work[0xa]](work);
}

s32 func_8010FD18(void *, s32);

/* Resets the route counters and sets the walking speed. */
void func_8010D9B8(StageNpc *npc) {
    npc->x35C = 0;
    npc->x366 = npc->param0 * 8;
    npc->x35E = npc->x366;
    npc->speedX = func_8010FD18(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->step++;
}

extern u8 D_80131194[], D_801311D4[], D_801311F4[];
s32 func_8010FCD8(u8 kind);

/* Picks a patrolling actor's next move at random: walk, stand, or turn round.
 * The options select one of four tables of choices. */
void func_8010DA10(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *delays = D_801311D4;
    u8 *choices = D_80131194 + (actor->options & 0x30);
    u8 choice = choices[rand() & 0xF];

    switch (choice) {
    case 0:
        actor->action = func_8010FCD8(actor->kind);
        actor->speed = func_8010FD18(actor, 1);
        break;
    case 1:
        delays += 0x10;
        actor->action = func_8010FCC8(actor->kind);
        break;
    default:
        if (state->lane == state->limit) {
            choice = 0xFF;
        } else {
            actor->action = func_8010FCD8(actor->kind);
            if (state->returning != 0) {
                actor->targetAngle = state->homeAngle;
            } else {
                actor->targetAngle = (state->homeAngle + 0x800) & 0xFFF;
            }
            delays = D_801311F4;
        }
        break;
    }
    state->timer = delays[rand() & 0xF];
    if (choice != 0xFF) {
        actor->phase += choice + 1;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010DB74);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010DC58);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010DC80);

/* Turns towards the target angle, then waits 20 frames in the idle action. */
void func_8010DCFC(StageNpc *npc) {
    s16 turn = func_80031D5C(npc->targetAngle, npc->angle, 0x40);

    if (turn == 0) {
        npc->timer = 20;
        npc->action = func_8010FCC8(npc->kind);
        npc->step++;
    }
    npc->angle = (npc->angle + turn) & 0xFFF;
}

/* When the wait ends, starts the next action with a 70 frame timer. */
void func_8010DD78(StageNpc *npc) {
    if (--npc->timer == 0) {
        npc->action = func_8010FC28(npc->kind);
        npc->timer = 70;
        npc->step++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010DDDC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010DEC4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010DF80);

/* When the animation ends, starts the turning action and moves to step 8. */
void func_8010E024(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->step = 8;
        npc->action = func_8010FCD8(npc->kind);
    }
}

void func_8010E068(u8 *work) {
    D_80131204[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010E0A4);

extern u8 D_80131220[], D_80131230[];

/* Picks a patrolling actor's next move at random: walk on, stand, or look behind.
 * D_80131230 holds sixteen delays for each. */
void func_8010E0D8(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *delays = D_80131230;

    switch (D_80131220[rand() & 0xF]) {
    case 0:
        if (state->lane == 0) {
            actor->phase += 1;
        } else {
            actor->phase += 2;
        }
        if (actor->options & 8) {
            actor->speed = func_8010FD18(actor, 2);
            actor->action = 2;
        } else {
            actor->speed = func_8010FD18(actor, 1);
            actor->action = func_8010FCD8(actor->kind);
        }
        delays = D_80131230;
        break;
    case 1:
        actor->action = func_8010FCC8(actor->kind);
        delays += 0x10;
        actor->phase += 3;
        break;
    case 2:
        actor->action = func_8010FCD8(actor->kind);
        delays += 0x20;
        state->laneAngle = (actor->rot.y + 0x800) & 0xFFF;
        actor->phase += 4;
        break;
    }
    state->timer = delays[rand() & 0xF];
}

/* Walks one step of a patrol. The position is reset at either end of the line so
 * that errors do not build up. */
void func_8010E244(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;

    if (state->reversed == 0 && state->returning == 0 && state->stepsLeft == state->limit) {
        actor->rot.y = state->homeAngle;
        actor->pos = state->home;
        actor->fixed.x = actor->pos.x << 16;
        actor->fixed.y = actor->pos.y << 16;
        actor->fixed.z = actor->pos.z << 16;
    } else if (state->reversed != 0 && state->returning == 0 && state->stepsLeft == 1) {
        actor->rot.y = (state->homeAngle + 0x800) & 0xFFF;
        actor->pos = state->home;
        actor->fixed.x = actor->pos.x << 16;
        actor->fixed.y = actor->pos.y << 16;
        actor->fixed.z = actor->pos.z << 16;
    }
    func_8002FEA4(actor, actor->speed, 0, 0);
    if (--state->stepsLeft == 0) {
        actor->targetAngle = (actor->rot.y + 0x800) & 0xFFF;
        state->lane = 1 - state->lane;
        actor->phase = 1;
    } else if (--state->timer == 0) {
        actor->phase = 1;
    } else if ((u8)func_8010FD68((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
        actor->action = func_8010FCC8(actor->kind);
        state->timer = 60;
        actor->phase = 6;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010E418);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010E548);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010E570);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010E618);

void func_8010E6A4(u8 *work) {
    D_80131260[work[0xa]](work);
}

/* Sets the walking speed and reads the route limits from the parameters. */
void func_8010E6E0(StageNpc *npc) {
    npc->speedX = func_8010FD18(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->x35C = npc->param0 * 16;
    npc->x35E = npc->param1 * 16;
    npc->step++;
}

extern u8 D_8013127C[], D_8013128C[], D_8013129C[], D_801312AC[], D_801312BC[];

/* Picks the next thing a wandering actor does (walk on, stand, run home or turn)
 * from random tables, and how long it lasts. */
void func_8010E73C(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;
    u8 *choices;
    u8 *runChances;
    u8 *delays;
    u8 choice;
    u16 x;
    u16 z;

    if (actor->kind == 0x2A) {
        choices = D_8013128C;
        runChances = D_801312AC;
        delays = D_801312BC;
    } else {
        choices = D_8013127C;
        runChances = D_8013129C;
        delays = D_801312BC;
    }
    choice = choices[rand() & 0xF];
    switch (choice) {
    case 0:
        if ((actor->options & 8) || runChances[rand() & 0xF]) {
            actor->action = 2;
            actor->speed = func_8010FD18(actor, 2);
        } else {
            actor->action = func_8010FCD8(actor->kind);
            actor->speed = func_8010FD18(actor, 1);
        }
        break;
    case 1:
        actor->action = func_8010FCC8(actor->kind);
        break;
    case 2:
        x = actor->pos.x - state->home.x + (state->width >> 1);
        z = actor->pos.z - state->home.z + (state->depth >> 1);
        if (x < state->width && z < state->depth) {
            actor->speed = func_8010FD18(actor, 1);
            actor->action = 2;
        } else {
            choice = 0xFF;
        }
        break;
    default:
        actor->targetAngle = rand() & 0xFFF;
        actor->action = func_8010FCD8(actor->kind);
        state->nextPhase = 1;
        break;
    }
    state->timer = delays[rand() & 0xF];
    if (choice != 0xFF) {
        actor->phase += choice + 1;
    }
}

/* Walks a wandering actor forward and turns it round at the edge of its area.
 * It stops when the player is in the way. */
void func_8010E964(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;

    if ((u8)func_8010FD68((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
        if (actor->kind == 0x2A) {
            state->savedPhase = actor->phase;
            state->savedAction = actor->action;
            actor->phase = 6;
        } else {
            actor->phase = 1;
        }
        return;
    }
    func_8002FEA4(actor, actor->speed, 0, 0);
    if (actor->pos.x > state->home.x + state->width) {
        actor->pos.x = state->home.x + state->width;
        actor->phase = 5;
        state->nextPhase = 2;
        actor->targetAngle = 0x1000 - actor->rot.y;
        state->timer += 10;
    } else if (actor->pos.x < state->home.x - state->width) {
        actor->pos.x = state->home.x - state->width;
        actor->phase = 5;
        state->nextPhase = 2;
        actor->targetAngle = 0x1000 - actor->rot.y;
        state->timer += 10;
    }
    if (actor->pos.z > state->home.z + state->depth) {
        actor->pos.z = state->home.z + state->depth;
        actor->phase = 5;
        actor->targetAngle = (0x800 - actor->rot.y) & 0xFFF;
        state->nextPhase = 2;
        state->timer += 10;
    } else if (actor->pos.z < state->home.z - state->depth) {
        actor->pos.z = state->home.z - state->depth;
        actor->phase = 5;
        actor->targetAngle = (0x800 - actor->rot.y) & 0xFFF;
        state->nextPhase = 2;
        state->timer += 10;
    }
    actor->fixed.x = actor->pos.x << 16;
    actor->fixed.y = actor->pos.y << 16;
    actor->fixed.z = actor->pos.z << 16;
    if (--state->timer == 0) {
        actor->phase = 1;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010EB04);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010EB2C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010EBD4);

/* Prepares a half turn, after which step 1 follows. */
void func_8010EC38(StageNpc *npc) {
    npc->targetAngle = (npc->angle + 0x800) & 0xFFF;
    npc->action = func_8010FCD8(npc->kind);
    npc->x366 = 1;
    npc->step = 5;
}

void func_8010EC88(u8 *work) {
    D_801312CC[work[0x34b]](work);
}

s32 func_80063BC8(void *, s32, s32, s32);

/* Starts a conversation: remembers the pose to return to and sets the turn rate
 * to an eighth of the angle to the player. */
void func_8010ECC4(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = func_8010FCC8(actor->kind);
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010EDB0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010EE84);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010EF28);

u8 func_8010EF28(NpcActor *actor);

/* Turns back to the angle held before the conversation, then resumes the old
 * action and routine. */
void func_8010EFAC(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = func_80031D5C(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || func_8010EF28(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

void func_8010F070(u8 *work) {
    D_801312DC[work[0x34b]](work);
}

/* Starts a conversation: remembers the pose to return to and sets the turn rate
 * to an eighth of the angle to the player. */
void func_8010F0AC(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = func_8010FCC8(actor->kind);
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010F198);

/* Turns back to the angle held before the conversation, then resumes the old
 * action and routine. */
void func_8010F26C(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = func_80031D5C(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || func_8010EF28(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

void func_8010F330(u8 *work) {
    D_801312E8[work[0x34b]](work);
}

/* Starts a conversation. If the player is not in front, the actor takes a turning
 * step first and uses its second voice line. */
void func_8010F36C(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;
    u8 voice;

    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    if ((u8)func_8010FD68((struct ACTOR_WORK *)actor, 0xFA, 0xC8)) {
        actor->action = func_8010FCC8(actor->kind);
        state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        state->step++;
        voice = actor->voice;
    } else {
        /* This keeps the result of the comparison, not the turn itself. */
        if ((state->turnRate = func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x20) > 0)) {
            actor->action = 3;
        } else {
            actor->action = 4;
        }
        state->step = 4;
        voice = actor->voice + 1;
    }
    func_80063BC8(&actor->pos, 0, 0, voice);
}

extern s8 D_800987B0[];

/* Once D_800987B0 clears, picks the closing action and advances the talk. */
void func_8010F4C0(StageNpc *npc) {
    NpcTalk *talk = &npc->talk;

    if (D_800987B0[0] == 0) {
        talk->flags &= ~4;
        if (talk->turnRate != 0) {
            npc->action = 5;
        } else {
            npc->action = 6;
        }
        talk->step++;
    }
}

/* When the animation ends, leaves the talk and enters the next routine. */
void func_8010F510(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->action = func_8010FCC8(npc->kind);
        npc->action = npc->talk.arrivalAction;
        npc->talk.flags |= 2;
        npc->routine = npc->nextRoutine & 7;
    }
}

void func_8010F574(u8 *work) {
    D_80131300[work[0x34b]](work);
}

extern s32 D_800A396C;
s32 func_80031198(void *, void *);
void func_80039FAC(ActorFixed *, s32, s32, s32);

/* Starts a conversation with the player held still and the camera aimed at the
 * speaker. */
void func_8010F5B0(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;
    ActorFixed target;
    ActorVector pos;

    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    player->flags &= ~2;
    /* Going through `player` here would change the code. */
    ((NpcPlayer *)&Player_work)->routine = 0x10;
    ((NpcPlayer *)&Player_work)->step = 0;
    pos = actor->pos;
    target.x = actor->pos.x;
    target.y = actor->pos.y - 0x30;
    target.z = actor->pos.z;
    func_80039FAC(&target, 0x100, func_80031198(&pos, &player->pos), D_800A396C + 0x6C);
    actor->action = func_8010FCC8(actor->kind);
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    state->step++;
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010F710);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010F798);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010F850);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010F8A8);

void func_8010F97C(u8 *work) {
    D_80131314[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010F9B8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010FAA0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010FB20);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010FBC0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010FC28);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010FCC8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010FCD8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010FD18);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010FD68);

void func_8010FE10(u8 *work) {
    D_80131320[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010FE4C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010FF58);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801100BC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801100DC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801100FC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80110154);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801101C0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80110214);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80110344);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801103D8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011049C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80110550);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011061C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011070C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801107D8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80110850);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80110970);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80110A00);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80110B78);

extern void (*D_80131364[])(UpdateActor *);

/* Save the previous pose, run the handler for this kind of actor and draw its shadow. */
void func_80110B98(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_80131364[actor->pad3[0]](actor);
    if (actor->flags & 2) {
        func_8002C8CC(actor, 12, 0x200, 0);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80110C64);
void func_80110C64(UpdateActor *);
void func_80111450(UpdateActor *, s32);
void func_80111430(UpdateActor *, s32);
u8 func_8011161C(FlyingActor *actor, u32 *height);
void func_801112E0(UpdateActor *, u32);
void func_80111368(UpdateActor *);
void func_801115A8(UpdateActor *, u32);

void func_80110D38(UpdateActor *actor) {
    updateWanderingFlyer(actor, func_80110C64, func_80111450, func_80111430,
                         func_8011161C, func_801112E0, func_80111368,
                         func_801115A8);
}

s32 func_80111478(UpdateActor *);

void func_80111178(UpdateActor *actor) {
    updateTalkingActor(actor, func_80110C64, func_80111478, 0x2A);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801112E0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80111368);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80111430);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80111450);

extern NpcActor *D_800B5334;
extern s32 D_800A396C;
extern ActorFixed D_80137E80;

/* If this is the actor the player is talking to, holds the player still, aims the
 * camera at the actor's head and returns 1. */
s32 func_80111478(UpdateActor *update) {
    NpcActor *actor = (NpcActor *)update;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    if (D_800B5334 == actor) {
        actor->targetAngle = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        player->flags &= ~2;
        player->xBD |= 0x40;
        player->x184 = 0;
        D_80137E80.x = actor->head.x;
        D_80137E80.y = actor->head.y - 0x20;
        D_80137E80.z = actor->head.z;
        func_80039FAC(&D_80137E80, 0x100, func_80031198(&player->pos, &actor->pos) + 0x800, D_800A396C);
        return 1;
    }
    return 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801115A8);

void func_80031824(void *actor);
s32 func_80048DAC(s16 *position);

/* Moves the actor and reports its height through `height`. Returns 1 when the
 * new position is outside the map and the actor was removed. */
u8 func_8011161C(FlyingActor *actor, u32 *height) {
    func_8002FEA4(actor, actor->speedX, actor->speedY, 0);
    if (func_80048DAC(&actor->x)) {
        func_80031824(actor);
        return 1;
    }
    *height = func_8004B414(actor);
    return 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011168C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801116F0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011178C);

/* Removes the actor when it falls too far below the ground. Otherwise applies
 * gravity, moves it and updates its animation unless the move removed it. */
void func_80111820(FlyingActor *actor) {
    u32 height = (s16)func_80048E6C((u8 *)actor) - 2000;

    if (actor->y < height) {
        func_80031824(actor);
    }
    actor->speedY -= 0x10;
    if (!func_8011161C(actor, &height)) {
        func_80032488(actor);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80111898);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80111CEC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80111F80);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011214C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80112230);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80112264);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80112284);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80112444);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801126CC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80112B58);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80113100);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801132AC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801134E0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011366C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801137AC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801139EC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80113E6C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801143D8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801144D4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801145D0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011466C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801146EC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011472C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011476C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011493C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80114AE0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80114B8C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80114CA0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80114DB8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80114FF4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801151E8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80115430);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801157E4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80115B98);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80115CA4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80115DD8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80115E98);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801160F8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80116254);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80116380);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80116528);

extern void (*D_801317DC[])(AnimActor *);

/* Saves the previous pose, runs the current routine, then draws the shadow and
 * steps the animation. The first call only counts itself and does not animate. */
void func_80116578(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_801317DC[actor->routine](actor);
    if (actor->flags & 2) {
        func_8002C8CC((UpdateActor *)actor, 0xC, 0x200, 0);
    }
    if (actor->xB != 0) {
        func_80032488((UpdateActor *)actor);
    } else {
        actor->xB++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80116668);

void func_801168C0(SpinningActor *actor);

/* Spins the actor. When the timer runs out, switches to routine 3. */
void func_80116768(SpinningActor *actor) {
    actor->angle = (actor->angle + actor->turnRate) & 0xFFF;
    if (--actor->timer == 0) {
        actor->routine = 3;
        actor->step = 0;
    }
    func_801168C0(actor);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801167C0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801168A0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801168C0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011699C);

void func_801169F0(u8 *work) {
    D_801317FC[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80116A2C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80116B70);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80116CD0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80116CF0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80116D10);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80116DA4);

extern void (*D_80131820[])(AnimActor *);

/* Saves the previous pose, runs the current routine, then draws the shadow and
 * steps the animation. The first call only counts itself and does not animate. */
void func_80116E8C(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_80131820[actor->type](actor);
    if (actor->flags & 2) {
        func_8002C8CC((UpdateActor *)actor, 0x30, 0x200, 0);
    }
    if (actor->step != 0) {
        func_80032488((UpdateActor *)actor);
    } else {
        actor->step++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80116F7C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80117130);

extern NpcActor *D_800B5334;
extern s32 D_800A396C;
extern ActorFixed D_80137F68;

/* If this is the actor the player is talking to, holds the player still, aims the
 * camera at the actor's head and returns 1. */
s32 func_801171D0(UpdateActor *update) {
    NpcActor *actor = (NpcActor *)update;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    if (D_800B5334 == actor) {
        actor->targetAngle = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        player->flags &= ~2;
        player->xBD |= 0x40;
        player->x184 = 0;
        D_80137F68.x = actor->head.x;
        D_80137F68.y = actor->head.y - 0x20;
        D_80137F68.z = actor->head.z;
        func_80039FAC(&D_80137F68, 0x100, func_80031198(&player->pos, &actor->pos) + 0x800, D_800A396C);
        return 1;
    }
    return 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80117300);

void func_80117344(u8 *work) {
    D_80131830[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80117380);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80117490);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801175C8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801175E8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80117608);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801176C0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011777C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801178EC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801179D4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80117AD8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80117CFC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80117DFC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80117FC4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80118090);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011822C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801183FC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80118460);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80118640);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80118684);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801186FC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80118748);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801187DC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801188C0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80118BD0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80118D1C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80118D74);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80118DE0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80118FF8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80119188);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801193C8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011948C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011953C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80119718);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011986C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80119A90);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80119BE0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80119D90);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80119E3C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80119EE8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011A094);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011A194);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011A7C8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011A7E8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011A87C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011A988);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011A9EC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011ADB4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011AFA0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011B094);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011B0B4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011B3CC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011B3FC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011B52C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011B534);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011B8F0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011B8F8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011BCF4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011BF0C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011C09C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011C198);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011C5D8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011C720);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011C9B0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011CC64);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011CE1C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011CF8C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011D044);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011D0E8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011D1E0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011D580);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011D6F8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011D830);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011DA0C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011DDF8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011DE74);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011DFD4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011E334);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011E490);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011E704);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011E750);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011E92C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011EB14);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011EBAC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011EBFC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011EC1C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011EFF8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011F5A0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011F660);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011F720);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011F988);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011FA7C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011FBA4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011FC88);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011FD90);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011FEC8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80120050);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801200DC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80120120);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80120268);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80120348);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80120434);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801204C4);

extern u8 D_80131CC4[], D_80131CD0[];
s32 func_80049C24(void *);
void func_800341BC(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);

/* Choose the look, size, strength and lifetime of a hazard from its options. */
void func_80120560(Hazard *hazard) {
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
            hazard->u = D_80131CC4[0];
            hazard->v = D_80131CC4[1];
        } else {
            hazard->u = D_80131CD0[0];
            hazard->v = D_80131CD0[1];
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

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80120724);

u8 *func_80031618(void);
void func_800318D8(void *work);
void func_801209F8(u8 *work, u8 *spawned);
void func_80120A38(u8 *work, u8 *spawned);

/* Spawns one object, set up by the kind in the low bit of 0x0F, then closes. */
void func_8012098C(u8 *work) {
    u8 *spawned = func_80031618();

    if (spawned != 0) {
        if (work[0xF] & 1) {
            func_801209F8(work, spawned);
        } else {
            func_80120A38(work, spawned);
        }
    }
    work[0] = 0;
    func_800318D8(work);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801209F8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80120A38);

void func_80120A68(u8 *work) {
    D_80132124[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80120AA4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80120D34);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80120E74);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80120E94);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80120E9C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80120ED4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80120F50);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012114C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80121314);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801214A0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80121770);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801218A4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80121A48);

extern TextureOffset D_80132140[], D_80132158[];
s32 rsin(s32);
s32 rcos(s32);
void func_80030150(void *, void *);
s16 func_801224C8(ThrownObject *);

/* Launch an object: set its speed from the facing angle and prepare its sprite. */
void func_80121B70(ThrownObject *object) {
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
        object->u = D_80132158[object->frame].u;
        object->v = D_80132158[object->frame].v;
    } else {
        object->u = D_80132140[object->frame].u;
        object->v = D_80132140[object->frame].v;
    }
    object->radius = 0x20;
    object->x74 = 1;
    object->flags |= 2;
    if (func_801224C8(object)) {
        object->routine = 3;
        object->xD = 0;
    }
    object->drawX = object->pos.x;
    object->drawY = object->pos.y - 0x10;
    object->drawZ = object->pos.z;
    object->xE &= ~4;
    object->routine++;
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80121D68);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80121FDC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801220E8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012237C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801224C8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80122764);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80122858);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801228B0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801228EC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80122A9C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80122BA4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80122C34);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80122C54);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80122E60);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80122E74);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80122E88);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80122FE4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80123094);

void func_801230E8(u8 *work) {
    D_801321B4[work[0x3]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80123124);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012326C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80123384);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012354C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012356C);

extern PathPoint D_801321F0[];

s32 func_800302E4(PathPoint *from, PathPoint *to);

/* Faces the next path point and stores the length of the segment to it. */
void func_801236A0(PathActor *actor) {
    actor->angle = func_80031198(&actor->pos, &D_801321F0[actor->pathIndex]) & 0xFFF;
    actor->step = 1;
    actor->remaining = actor->distance =
        func_800302E4(&D_801321F0[actor->pathIndex - 1], &D_801321F0[actor->pathIndex]);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80123718);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80123878);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80123A20);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80123E2C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80123F4C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80123FB8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80124060);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801241A8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80124260);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801243B8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80124474);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80124494);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801244B8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801244DC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801245DC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012478C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80124A90);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80124B7C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80124C8C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80124CAC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80124E28);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80124E88);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80124F9C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80125124);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801251FC);

void func_80125354(u8 *work) {
    D_801322A0[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80125390);

void func_801253B0(u8 *work) {
    D_801322A8[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801253EC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80125400);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012551C);

void func_80125600(u8 *work) {
    D_801322B8[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012563C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80125678);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80125724);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80125880);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80125C54);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80125C84);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80125C8C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80125D5C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80125D68);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80125E58);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80125F34);

void func_80125FBC(u8 *work) {
    D_801323CC[work[0xb]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80125FF8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80126034);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012603C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801260D0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80126160);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80126440);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012649C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80126508);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012656C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801266F0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801267B0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80126940);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80126990);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80126D98);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80126F10);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80127054);

void func_80127154(u8 *work) {
    D_80132408[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80127190);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80127224);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801272A0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801272A8);

void func_801272B0(u8 *work) {
    D_80137618[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801272EC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801275A4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80127610);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80127738);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801277A4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801278C8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801278D0);

void func_801278D8(u8 *work) {
    D_80137644[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80127914);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801279A8);

void func_801279D0(u8 *work) {
    D_8013764C[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80127A0C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80127AD0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80127C28);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80127C48);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80127D08);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80127E64);

void func_80127F1C(u8 *work) {
    D_80137664[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80127F58);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801280A8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801283B0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80128930);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012897C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801289E4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80128A90);

void func_80128AD0(u8 *work) {
    D_80137690[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80128B0C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80128BBC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80128C8C);

void func_80128D08(u8 *work) {
    D_801376A8[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80128D44);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80128DE8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80128FC8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012916C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80129244);

extern s16 D_801376C0[];
void func_80031A4C(void *);
void func_8007BAC8(s32, void *);
void func_8007BE08(s32, void *);
void RotMatrixY(s32, void *);
void func_80129550(FallingPart *);

/* Drop a part from above. While it falls it wobbles, and when it lands it
 * hands control back to its owner and goes away. */
void func_801292D0(FallingPart *part) {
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
            func_80129550(owner);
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
            func_8007BE08(D_801376C0[owner->count & 7], part->matrix);
            RotMatrixY(((s8 *)part)[0xF] << 6, part->matrix);
            owner->count++;
        }
        break;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801294C8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80129550);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80129618);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801296D8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012977C);

s32 func_80042238(void *);
void func_80042314(void *);
void func_8005C150(s32, s32, s32, s32);
void Sce_flag_on(s32);
s32 func_80129A24(TreasureEvent *);

/* Hold the player, hand over what the object contains (or say that it is
 * empty) and release the player when the message closes. */
void func_801297BC(TreasureEvent *event) {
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
        if ((u8)func_80129A24(event)) {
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

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801299A8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80129A24);

void func_80129A90(u8 *work) {
    D_80137744[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80129ACC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80129CE4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80129D1C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80129DCC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80129DD4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80129E84);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012A16C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012A3A8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012A5E0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012A778);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012A83C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012A920);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012A96C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012AA30);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012AB24);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012AFA0);

void func_8012B078(u8 *work) {
    D_801378A0[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012B0B4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012B15C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012B298);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012B314);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012B44C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012B484);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012B544);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012B680);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012B788);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012B8FC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012B948);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012BA14);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012BB3C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012BBF8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012BD2C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012BF74);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012C1F4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012C29C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012C344);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012C4F4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012C6A0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012C830);

void func_8012C9B0(u8 *work) {
    D_80137A80[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012C9EC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012CA40);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012CBA8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012CC18);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012CC84);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012CD7C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012CEB8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012CFDC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012D11C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012D244);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012D2F4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012D420);

void func_8012D4DC(u8 *work) {
    D_80137D98[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012D518);

s32 func_8012D810(PaletteAnim *anim);
void func_8012D61C(SequenceWork *work);
void Close_EVE_WORK(void *work);

/* Advances the timer. When the delay has passed and func_8012D810 reports the
 * end, closes the work. The per-frame update runs either way. */
void func_8012D5B4(SequenceWork *work) {
    work->timer++;
    if (work->timer > work->delay && func_8012D810(work)) {
        Close_EVE_WORK(work);
    }
    func_8012D61C(work);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012D61C);

extern u16 D_800AD168[];

/* Advance a palette animation to its next step. Returns -1 once it has ended. */
s32 func_8012D810(PaletteAnim *anim) {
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


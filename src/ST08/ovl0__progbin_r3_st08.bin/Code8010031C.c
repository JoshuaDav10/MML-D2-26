#include "common.h"
#include "stage_actor_update.h"
#include "stage_talk_update.h"
#include "stage_flyer_update.h"
#include "stage_spawn_actor.h"
#include "stage_npc.h"
#include "stage_npc_actor.h"
#include "stage_flying_actor.h"
#include "stage_anim_actor.h"
#include "stage_spinning_actor.h"
#include "stage_path_actor.h"
#include "stage_falling_part.h"
#include "stage_treasure_event.h"
#include "stage_sequence_work.h"
#include "stage_palette_anim.h"
#include "auto_draft.h"

typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  x4;       /* 0x04 - event step */
} EVE_WORK;

typedef struct SCE_TBL {
    u32  num;
    u8  *list;
} SCE_TBL;

void func_8001DF10(SCE_TBL *st);
extern SCE_TBL D_80112F90;
extern SCE_TBL D_80112F70;

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_80113228[])(u8 *);
extern void (*D_8011330C[])(u8 *);
extern void (*D_80113874[])(u8 *);
extern void (*D_801138A4[])(u8 *);
extern void (*D_801138F4[])(u8 *);
extern void (*D_80113990[])(u8 *);
extern void (*D_801139EC[])(u8 *);
extern void (*D_80113A58[])(u8 *);
extern void (*D_80113A68[])(u8 *);
extern void (*D_80113A74[])(u8 *);
extern void (*D_80113A8C[])(u8 *);
extern void (*D_80113AA0[])(u8 *);
extern void (*D_80113AAC[])(u8 *);
extern void (*D_80113AB4[])(u8 *);
extern void (*D_80113AC4[])(u8 *);
extern void (*D_80113B30[])(u8 *);
extern void (*D_80113FC4[])(u8 *);
extern void (*D_80113FF8[])(u8 *);
extern void (*D_801140FC[])(u8 *);
extern void (*D_80114134[])(u8 *);
extern void (*D_80114160[])(u8 *);
extern void (*D_80114178[])(u8 *);
extern void (*D_80114214[])(u8 *);
extern void (*D_80114224[])(u8 *);
extern void (*D_80114394[])(u8 *);
extern void (*D_8011833C[])(u8 *);
extern void (*D_8011847C[])(u8 *);
extern void (*D_80118508[])(u8 *);

extern u8 D_8011206C[];
extern u8 D_8011220C[];
extern u8 D_80112210[];
extern u8 D_801122D0[];
extern u8 D_80112300[];
extern u8 D_8011234C[];

/* Points the scene system's scratchpad slots at this stage's tables. */
void func_8010031C(void) {
    *(u8 **)0x1F800058 = D_8011206C;
    *(u8 **)0x1F80005C = D_8011220C;
    *(u8 **)0x1F800060 = D_80112210;
    *(u8 **)0x1F800064 = D_801122D0;
    *(u8 **)0x1F800068 = D_80112300;
    *(u8 **)0x1F80006C = D_8011234C;
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80100384);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80100578);
/* Runs the first event handler when flag 0x1FF is clear, else the table handler for the pair of indices. */
extern s32 (*D_80113110[])();
extern s32 *D_801130D0[];
extern s32 D_800989F8[];
extern s8 D_800C1B61;
extern s8 D_800C1B62;

void func_801005F0(void) {
    s32 *row;

    if (Sce_flag_test(0x1FF) == 0) {
        D_80113110[D_800C1B61]((void *)D_800989F8);
    }
    if (Sce_flag_test(0x1FF) != 0) {
        row = D_801130D0[D_800C1B62];
        ((void (*)(void *))row[D_800C1B61])((void *)D_800989F8);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80100690);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100708(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        M2C_FIELD(arg0, u8 *, 4) = 0xFFU;
    }
}

extern s16 D_800C3560;
extern s16 D_800C3562;
extern u16 D_800C3564;
extern s16 D_800C356A;
extern s8 D_800C356C;
extern s8 D_800C356D;
extern s8 D_800C356E;
extern s8 D_800C356F;
extern s8 D_800C3570;
extern s8 D_800C3571;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100724(s8 arg0, s8 arg1, s16 arg2, s16 arg3, u16 arg4) {
    D_800C356C = 2;
    D_800C356E = arg0;
    D_800C356F = arg1;
    D_800C3560 = arg2;
    D_800C3562 = arg3;
    D_800C356A = 0;
    D_800C356D = 0;
    D_800C3571 = 0xA;
    D_800C3570 = 2;
    D_800C3564 = arg4;
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80100788);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801008D8);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80100984);

void func_80100A48(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_80112F90);
        evp->x4 = 0xFF;
    }
}

extern SCE_TBL D_80112F80;
void func_8001E20C(s32);
void func_8001E460(s32, s32, s32);

/* Waits on story flags before starting the next sequence. */
void func_80100A94(u8 *work) {
    switch (work[4]) {
    case 0:
        func_8001DF10(&D_80112F80);
        if (Sce_flag_test(0x37) != 0) {
            func_8001E20C(2);
            func_8001E20C(3);
        }
        work[4]++;
        break;
    case 1:
        if (Sce_flag_test(0x225) != 0 || Sce_flag_test(0x37) != 0) {
            func_8001E460(4, 0, 0);
            work[4] = 0xFF;
        }
        break;
    }
}

void func_80100B48(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_80112F70);
        evp->x4 = 0xFF;
    }
}

/* Waits on story flags before starting the next sequence. */
void func_80100B94(u8 *work) {
    switch (work[4]) {
    case 0:
        func_8001DF10(&D_80112F80);
        if (Sce_flag_test(0x37) != 0) {
            func_8001E20C(2);
            func_8001E20C(3);
        }
        work[4]++;
        break;
    case 1:
        if (Sce_flag_test(0x225) != 0 || Sce_flag_test(0x37) != 0) {
            func_8001E460(4, 0, 0);
            work[4] = 0xFF;
        }
        break;
    }
}

void func_80100C48(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_80112F70);
        evp->x4 = 0xFF;
    }
}

/* Waits on story flags before starting the next sequence. */
void func_80100C94(u8 *work) {
    switch (work[4]) {
    case 0:
        func_8001DF10(&D_80112F80);
        if (Sce_flag_test(0x37) != 0) {
            func_8001E20C(2);
            func_8001E20C(3);
        }
        work[4]++;
        break;
    case 1:
        if (Sce_flag_test(0x225) != 0 || Sce_flag_test(0x37) != 0) {
            func_8001E460(4, 0, 0);
            work[4] = 0xFF;
        }
        break;
    }
}

void func_80100D48(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_80112F70);
        evp->x4 = 0xFF;
    }
}

/* Waits on story flags before starting the next sequence. */
void func_80100D94(u8 *work) {
    switch (work[4]) {
    case 0:
        func_8001DF10(&D_80112F80);
        if (Sce_flag_test(0x37) != 0) {
            func_8001E20C(2);
            func_8001E20C(3);
        }
        work[4]++;
        break;
    case 1:
        if (Sce_flag_test(0x225) != 0 || Sce_flag_test(0x37) != 0) {
            func_8001E460(4, 0, 0);
            work[4] = 0xFF;
        }
        break;
    }
}

void func_80100E48(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_80112F70);
        evp->x4 = 0xFF;
    }
}

extern SCE_TBL D_80112F88;

/* Waits on story flags before starting the next sequence. */
void func_80100E94(u8 *work) {
    switch (work[4]) {
    case 0:
        func_8001DF10(&D_80112F88);
        if (Sce_flag_test(0x37) != 0) {
            func_8001E20C(5);
            func_8001E20C(6);
        }
        work[4]++;
        break;
    case 1:
        if (Sce_flag_test(0x225) != 0 || Sce_flag_test(0x37) != 0) {
            func_8001E460(4, 0, 0);
            work[4] = 0xFF;
        }
        break;
    }
}

/* Waits on story flags before starting the next sequence. */
void func_80100F48(u8 *work) {
    switch (work[4]) {
    case 0:
        func_8001DF10(&D_80112F88);
        if (Sce_flag_test(0x37) != 0) {
            func_8001E20C(5);
            func_8001E20C(6);
        }
        work[4]++;
        break;
    case 1:
        if (Sce_flag_test(0x225) != 0 || Sce_flag_test(0x37) != 0) {
            func_8001E460(4, 0, 0);
            work[4] = 0xFF;
        }
        break;
    }
}

extern SCE_TBL D_80112F98;

/* Waits on story flags before starting the next sequence. */
void func_80100FFC(u8 *work) {
    switch (work[4]) {
    case 0:
        func_8001DF10(&D_80112F98);
        if (Sce_flag_test(0x37) != 0) {
            func_8001E20C(5);
            func_8001E20C(6);
        }
        work[4]++;
        break;
    case 1:
        if (Sce_flag_test(0x225) != 0 || Sce_flag_test(0x37) != 0) {
            func_8001E460(4, 0, 0);
            work[4] = 0xFF;
        }
        break;
    }
}

void func_80101424(void);
extern SCE_TBL D_80112FA0;

/* Starts the area script, then ends once either flag is set. */
void func_801010B0(u8 *work) {
    switch (work[4]) {
    case 0:
        func_80101424();
        func_8001DF10(&D_80112FA0);
        if (Sce_flag_test(0x37) != 0) {
            func_8001E20C(5);
            func_8001E20C(6);
        }
        work[4]++;
        break;
    case 1:
        if (Sce_flag_test(0x225) != 0 || Sce_flag_test(0x37) != 0) {
            func_8001E460(4, 0, 0);
            work[4] = 0xFF;
        }
        break;
    }
}

extern SCE_TBL D_80112FA8;

/* Starts the area script, then ends once either flag is set. */
void func_8010116C(u8 *work) {
    switch (work[4]) {
    case 0:
        func_80101424();
        func_8001DF10(&D_80112FA8);
        if (Sce_flag_test(0x37) != 0) {
            func_8001E20C(5);
            func_8001E20C(6);
        }
        work[4]++;
        break;
    case 1:
        if (Sce_flag_test(0x225) != 0 || Sce_flag_test(0x37) != 0) {
            func_8001E460(4, 0, 0);
            work[4] = 0xFF;
        }
        break;
    }
}

s32 Sce_flag_test(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_80101228(void *arg0) {
    if ((M2C_FIELD(arg0, u8 *, 4) == 0) && (Sce_flag_test(0x22E) != 0) && (Sce_flag_test(0x22F) == 0)) {
        Sce_flag_on(0x22F);
    }
    Sce_flag_on(0x1FF);
    return 0;
}

M2C_UNK Sce_flag_off(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);
M2C_UNK func_8001DDE4(M2C_UNK);
M2C_UNK func_8001EB98(M2C_UNK *);
extern s8 D_800C1B62;
extern M2C_UNK D_80113190;
extern M2C_UNK D_801131A4;

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_80101280(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        if (D_800C1B62 < 8) {
            Sce_flag_off(0x22D);
        }
        if ((Sce_flag_test(0x22D) != 0) && (Sce_flag_test(0x22E) == 0)) {
            func_8001DDE4(0x55);
        }
        if ((Sce_flag_test(0x22E) != 0) && (Sce_flag_test(0x22F) != 0)) {
            func_8001EB98(&D_80113190);
        }
        if ((Sce_flag_test(0x55) != 0) && (Sce_flag_test(0x233) == 0)) {
            func_8001EB98(&D_801131A4);
        }
        Sce_flag_on(0x7E6);
    }
    Sce_flag_on(0x1FF);
    return 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80101360);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80101404);
#include "stage_home_vec.h"

/* Looks up the model for a stored vector and hands it on. */
void func_80101424(void) {
    extern HomeShortVec D_80100004;
    void func_8003AC9C(s32, s32);
    HomeShortVec v = D_80100004;

    func_8003AC9C(func_80048C60((M2C_UNK *)&v), 0x80100000);
}

extern s8 D_800B51B8;
extern s8 D_800B51B9;
extern u8 D_800B526D;
extern s32 D_800B55D8;
extern s32 D_800B55DC;
extern s32 D_800B55E0;
extern s16 D_800B55E8;
extern s16 D_800B55EA;
extern s16 D_800B55EC;
extern s16 D_800B55F0;
extern s16 D_800B55F2;
extern s16 D_800B55F4;
extern s8 D_800B55F8;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101478(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    D_800B51B8 = 3;
    D_800B51B9 = 1;
    D_800B55E8 = arg0;
    D_800B55EA = arg1;
    D_800B55EC = arg2;
    D_800B55D8 = arg0 << 0x10;
    D_800B55DC = arg1 << 0x10;
    D_800B55E0 = arg2 << 0x10;
    D_800B55F0 = 0;
    D_800B55F2 = arg3;
    D_800B55F4 = 0;
    D_800B55F8 = 0;
    D_800B526D |= 0x10;
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80101508);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010159C(s16 arg0, s16 arg1, u16 arg2, s16 arg3) {
    D_800C356C = 1;
    D_800C356E = 8;
    D_800C356F = 2;
    D_800C3560 = arg0;
    D_800C3562 = arg1;
    D_800C3564 = arg2;
    D_800C356A = arg3;
    D_800C356D = 0;
    D_800C3571 = 0xA;
    D_800C3570 = 2;
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80101604);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80101798);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80101858);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801018CC);
M2C_UNK func_801018CC();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101F84(void) {
    func_801018CC();
}

void func_80101FA4(u8 *work) {
    D_80113228[work[0x4]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80101FE0);
M2C_UNK func_80017C30(M2C_UNK);
s32 func_8001DE84();
M2C_UNK func_8001EC0C();
M2C_UNK func_8001F070();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801020C4(void *arg0) {
    u8 var_v0;

    if (M2C_FIELD(arg0, u8 *, 8) != 0xFF) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0xA4), M2C_UNK (**)(), 4)();
        if (func_8001DE84() != 0) {
            func_80017C30(0xA);
            M2C_FIELD(arg0, s8 *, 5) = 0;
            var_v0 = M2C_FIELD(arg0, u8 *, 4) + 1;
            goto block_4;
        }
    } else {
        M2C_FIELD(arg0, s8 *, 5) = 0;
        var_v0 = M2C_FIELD(arg0, u8 *, 4) + 2;
block_4:
        M2C_FIELD(arg0, u8 *, 4) = var_v0;
    }
    func_8001EC0C();
    func_8001F070();
}

M2C_UNK func_8001EC0C();
M2C_UNK func_8001F070();
extern s16 D_80098A72;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102158(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 8) != 0xFF) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0xA4), M2C_UNK (**)(), 4)();
    }
    if (D_80098A72 == 0) {
        M2C_FIELD(arg0, u8 *, 4) = (u8) (M2C_FIELD(arg0, u8 *, 4) + 1);
    }
    func_8001EC0C();
    func_8001F070();
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801021D8);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80102320);
M2C_UNK func_80017C30(M2C_UNK);
M2C_UNK func_8001F158();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102328(void *arg0) {
    u8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 6);
    switch (temp_v1) {                              /* irregular */
    case 0:
        func_80017C30(0xA);
        M2C_FIELD(arg0, u8 *, 6) = (u8) (M2C_FIELD(arg0, u8 *, 6) + 1);
        return;
    case 1:
        if (D_80098A72 == 0) {
            func_8001F158();
        }
        return;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801023A4);
RODATA_FILE(01);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80102498);
M2C_UNK Sce_flag_off(M2C_UNK);
M2C_UNK func_8001D494(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK func_8001E390(M2C_UNK);
M2C_UNK func_8001E3F0(M2C_UNK);
M2C_UNK func_80039820();
extern s8 D_800A395C;
extern u8 D_800B51BA;
extern u8 D_80118514;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102A24(void *arg0) {
    u8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 5);
    switch (temp_v1) {                              /* irregular */
    case 0:
        D_800B526D |= 0x10;
        if (D_80118514 != 0) {
            D_800B55E8 = -0x514;
            D_800B55EC = 0x692;
            D_800B55D8 = 0xFAEC0000;
            D_800B55E0 = 0x06920000;
            func_80031824(M2C_FIELD(arg0, void **, 0x24));
            func_80031824(M2C_FIELD(arg0, void **, 0x28));
        }
        D_800B55F2 = 0x400;
        M2C_FIELD(arg0, u8 *, 5) = (u8) (M2C_FIELD(arg0, u8 *, 5) + 1);
        return;
    case 1:
        func_8001D494(0, 1, 0);
        Sce_flag_off(0x549);
        Sce_flag_on(0x37);
        func_8001E3F0(0x18);
        func_8001E390(0x2E8);
        func_80042314(&Player_work);
        D_800A395C = 1;
        D_800B51BA += 1;
        func_80039820();
        M2C_FIELD(arg0, s8 *, 0) = 0;
        return;
    }
}
/* Warning: struct PL_WORK2 is not defined (only forward-declared) */

void func_80102B58(u8 *work) {
    D_8011330C[work[0x4]](work);
}

void func_80102B94(u8 *work) {
    D_80113874[work[0x8]](work);
}

extern u8 D_80113868[];
void func_8002F9C4(s32, s32);
void func_80102D90(UpdateActor *);

/* Sets up a new townsperson: settings for its kind, home position and angle,
 * activity range and first routine, then runs one update. */
void func_80102BD0(SpawnActor *actor) {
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
    actor->table = D_80113868;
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
    func_80102D90((UpdateActor *)actor);
}

extern ActorParams D_80113318[];
s32 func_801054FC(struct ACTOR_WORK *, s16, s32);
void func_80105354(UpdateActor *);
extern void (*D_80113880[])(UpdateActor *);

void func_80102D90(UpdateActor *actor) {
    ActorParams *params = &D_80113318[actor->kind];
    UpdateState *state = &actor->state;

    if (!(func_801054FC((struct ACTOR_WORK *)actor, 0, state->range) & 0xFF)) {
        return;
    }
    saveActorPose(actor);
    if (state->flags & 2) {
        func_80105354(actor);
    }
    D_80113880[actor->step](actor);

    finishActorUpdate(actor, state, params);
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80102F4C);

void func_80102F6C(u8 *work) {
    D_801138A4[work[0xa]](work);
}

extern u8 D_801138B4[][16];

s32 func_8010545C(u8 kind);

/* Starts the idle action and picks a random wait from the actor's table row. */
void func_80102FA8(StageNpc *npc) {
    u8 *waits = D_801138B4[npc->param0 & 3];

    npc->action = func_8010545C(npc->kind);
    npc->timer = waits[rand() & 0xF];
    npc->step++;
}

s32 func_801053BC(u8 kind);

/* When the wait ends, starts the next action and sets how long it lasts. */
void func_80103018(StageNpc *npc) {
    if (--npc->timer == 0) {
        if (npc->kind == 0x49) {
            npc->timer = 120;
        } else {
            npc->timer = 1;
        }
        npc->action = func_801053BC(npc->kind);
        npc->step++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010308C(void *arg0) {
    s16 temp_v0;
    s16 temp_v0_2;

    temp_v0 = M2C_FIELD(arg0, s16 *, 0x350);
    if (((temp_v0 == 0) || (temp_v0_2 = temp_v0 - 1, M2C_FIELD(arg0, s16 *, 0x350) = temp_v0_2, ((temp_v0_2 << 0x10) == 0))) && (M2C_FIELD(arg0, s8 *, 0xA7) < 0)) {
        if (M2C_FIELD(arg0, u8 *, 2) == 0x49) {
            M2C_FIELD(arg0, s8 *, 0xAC) = 9;
            M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
            return;
        }
        M2C_FIELD(arg0, u8 *, 0xA) = 0U;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801030F4);

void func_80103110(u8 *work) {
    D_801138F4[work[0xa]](work);
}

s32 func_801054AC(void *, s32);

/* Resets the route counters and sets the walking speed. */
void func_8010314C(StageNpc *npc) {
    npc->x35C = 0;
    npc->x366 = npc->param0 * 8;
    npc->x35E = npc->x366;
    npc->speedX = func_801054AC(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->step++;
}

extern u8 D_80113920[], D_80113960[], D_80113980[];
s32 func_8010546C(u8 kind);

/* Picks a patrolling actor's next move at random: walk, stand, or turn round.
 * The options select one of four tables of choices. */
void func_801031A4(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *delays = D_80113960;
    u8 *choices = D_80113920 + (actor->options & 0x30);
    u8 choice = choices[rand() & 0xF];

    switch (choice) {
    case 0:
        actor->action = func_8010546C(actor->kind);
        actor->speed = func_801054AC(actor, 1);
        break;
    case 1:
        delays += 0x10;
        actor->action = func_8010545C(actor->kind);
        break;
    default:
        if (state->lane == state->limit) {
            choice = 0xFF;
        } else {
            actor->action = func_8010546C(actor->kind);
            if (state->returning != 0) {
                actor->targetAngle = state->homeAngle;
            } else {
                actor->targetAngle = (state->homeAngle + 0x800) & 0xFFF;
            }
            delays = D_80113980;
        }
        break;
    }
    state->timer = delays[rand() & 0xF];
    if (choice != 0xFF) {
        actor->phase += choice + 1;
    }
}

/* Patrol update: count down, turn around or pick the next action. */
void func_80103308(NpcActor *actor) {
    func_8002FEA4(actor, actor->speed, 0, 0);
    if (--actor->state.patrol.lane == 0) {
        if (actor->state.patrol.returning != 0) {
            actor->targetAngle = (actor->padE[1] & 0xF) << 8;
        } else {
            actor->targetAngle = ((u8) actor->padE[1] >> 4) << 8;
        }
        actor->phase = 5;
    } else if (--actor->state.patrol.timer == 0) {
        actor->phase = 1;
    } else if (func_801054FC((void *) actor, 0x40, 0x64) & 0xFF) {
        actor->action = func_8010545C(actor->kind);
        actor->state.patrol.timer = 0x3C;
        actor->phase = 9;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801033EC);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80103414);

/* Turns towards the target angle, then waits 20 frames in the idle action. */
void func_80103490(StageNpc *npc) {
    s16 turn = func_80031D5C(npc->targetAngle, npc->angle, 0x40);

    if (turn == 0) {
        npc->timer = 20;
        npc->action = func_8010545C(npc->kind);
        npc->step++;
    }
    npc->angle = (npc->angle + turn) & 0xFFF;
}

/* When the wait ends, starts the next action with a 70 frame timer. */
void func_8010350C(StageNpc *npc) {
    if (--npc->timer == 0) {
        npc->action = func_801053BC(npc->kind);
        npc->timer = 70;
        npc->step++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103570(void *arg0) {
    u16 temp_v0;
    u8 temp_a0;
    u8 temp_a0_2;
    void *temp_s1;

    temp_s1 = arg0 + 0x348;
    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        temp_a0 = M2C_FIELD(arg0, u8 *, 2);
        if (temp_a0 != 0x49) {
            M2C_FIELD(arg0, s8 *, 0xAC) = func_8010545C(temp_a0);
        }
    }
    temp_v0 = M2C_FIELD(temp_s1, u16 *, 8) - 1;
    M2C_FIELD(temp_s1, u16 *, 8) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        temp_a0_2 = M2C_FIELD(arg0, u8 *, 2);
        if (temp_a0_2 == 0x49) {
            M2C_FIELD(arg0, s8 *, 0xAC) = 9;
            M2C_FIELD(arg0, u8 *, 0xA) = 0xAU;
        } else {
            M2C_FIELD(arg0, s8 *, 0xAC) = func_8010546C(temp_a0_2);
            M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
        }
        if (M2C_FIELD(temp_s1, s16 *, 0x14) != 0) {
            M2C_FIELD(arg0, u16 *, 0x64) = (u16) M2C_FIELD(temp_s1, u16 *, 0xA);
        } else {
            M2C_FIELD(arg0, u16 *, 0x64) = (u16) ((M2C_FIELD(temp_s1, u16 *, 0xA) + 0x800) & 0xFFF);
        }
        M2C_FIELD(temp_s1, u16 *, 0x16) = (u16) M2C_FIELD(temp_s1, u16 *, 0x1E);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80103658);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103714(struct ACTOR_WORK *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x350) - 1;
    M2C_FIELD(arg0, u16 *, 0x350) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        if (func_801054FC(arg0, 0x40, 0x64) & 0xFF) {
            if (M2C_FIELD(arg0, s16 *, 0x35E) >= (M2C_FIELD(arg0, s16 *, 0x366) - 5)) {
                M2C_FIELD(arg0, u16 *, 0x350) = 0x3CU;
                return;
            }
            M2C_FIELD(arg0, s8 *, 0xAC) = func_8010546C(M2C_FIELD(arg0, u8 *, 2));
            M2C_FIELD(arg0, s8 *, 0xA) = 4;
            M2C_FIELD(arg0, s16 *, 0x64) = (s16) ((M2C_FIELD(arg0, u16 *, 0x56) + 0x800) & 0xFFF);
            return;
        }
        M2C_FIELD(arg0, s8 *, 0xA) = 1;
    }
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

/* When the animation ends, starts the turning action and moves to step 8. */
void func_801037B8(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->step = 8;
        npc->action = func_8010546C(npc->kind);
    }
}

void func_801037FC(u8 *work) {
    D_80113990[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80103838);

extern u8 D_801139AC[], D_801139BC[];

/* Picks a patrolling actor's next move at random: walk on, stand, or look behind.
 * D_801139BC holds sixteen delays for each. */
void func_8010386C(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *delays = D_801139BC;

    switch (D_801139AC[rand() & 0xF]) {
    case 0:
        if (state->lane == 0) {
            actor->phase += 1;
        } else {
            actor->phase += 2;
        }
        if (actor->options & 8) {
            actor->speed = func_801054AC(actor, 2);
            actor->action = 2;
        } else {
            actor->speed = func_801054AC(actor, 1);
            actor->action = func_8010546C(actor->kind);
        }
        delays = D_801139BC;
        break;
    case 1:
        actor->action = func_8010545C(actor->kind);
        delays += 0x10;
        actor->phase += 3;
        break;
    case 2:
        actor->action = func_8010546C(actor->kind);
        delays += 0x20;
        state->laneAngle = (actor->rot.y + 0x800) & 0xFFF;
        actor->phase += 4;
        break;
    }
    state->timer = delays[rand() & 0xF];
}

void func_8002FEA4(void *, s16, s16, s16);

/* Walks one step of a patrol. The position is reset at either end of the line so
 * that errors do not build up. */
void func_801039D8(NpcActor *actor) {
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
    } else if ((u8)func_801054FC((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
        actor->action = func_8010545C(actor->kind);
        state->timer = 60;
        actor->phase = 6;
    }
}

/* Turn toward the target angle and walk, or flip direction when aligned. */
void func_80103BAC(u8 *work) {
    u8 *st = work + 0x348;
    s16 turn;

    turn = func_80031D5C(M2C_FIELD(work, s16 *, 0x64), M2C_FIELD(work, s16 *, 0x56), M2C_FIELD(work, s8 *, 0xF));
    if ((M2C_FIELD(work, s16 *, 0x362) == 0 && turn < 0) || (M2C_FIELD(work, s16 *, 0x362) != 0 && turn > 0)) {
        turn = -turn;
    }
    if (turn == 0) {
        M2C_FIELD(st, s16 *, 0x14) = 1 - M2C_FIELD(st, u16 *, 0x14);
        M2C_FIELD(st, s16 *, 0x18) = M2C_FIELD(st, u16 *, 0x1E);
        M2C_FIELD(st, s16 *, 0x16) = 1 - M2C_FIELD(st, u16 *, 0x16);
        work[0xA] = 1;
    } else if (--M2C_FIELD(st, s16 *, 8) != 0) {
        if ((u8)func_801054FC((void *)work, 0x40, 0x64)) {
            work[0xAC] = func_8010545C(work[2]);
            M2C_FIELD(st, s16 *, 8) = 0x3C;
            work[0xA] = 6;
            return;
        }
    } else {
        work[0xA] = 1;
    }
    M2C_FIELD(work, s16 *, 0x56) = (M2C_FIELD(work, u16 *, 0x56) + turn) & 0xFFF;
    func_8002FEA4((void *)work, M2C_FIELD(work, s16 *, 0x44), 0, 0);
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80103CDC);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80103D04);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103DAC(struct ACTOR_WORK *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x350) - 1;
    M2C_FIELD(arg0, u16 *, 0x350) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        if (func_801054FC(arg0, 0x40, 0x64) & 0xFF) {
            M2C_FIELD(arg0, s8 *, 0xAC) = func_8010546C(M2C_FIELD(arg0, u8 *, 2));
            M2C_FIELD(arg0, u16 *, 0x350) = 0x64U;
            M2C_FIELD(arg0, s8 *, 0xA) = 5;
            M2C_FIELD(arg0, s16 *, 0x364) = (s16) ((M2C_FIELD(arg0, u16 *, 0x56) + 0x800) & 0xFFF);
            return;
        }
        M2C_FIELD(arg0, s8 *, 0xA) = 1;
    }
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

void func_80103E38(u8 *work) {
    D_801139EC[work[0xa]](work);
}

/* Sets the walking speed and reads the route limits from the parameters. */
void func_80103E74(StageNpc *npc) {
    npc->speedX = func_801054AC(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->x35C = npc->param0 * 16;
    npc->x35E = npc->param1 * 16;
    npc->step++;
}

extern u8 D_80113A08[], D_80113A18[], D_80113A28[], D_80113A38[], D_80113A48[];

/* Picks the next thing a wandering actor does (walk on, stand, run home or turn)
 * from random tables, and how long it lasts. */
void func_80103ED0(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;
    u8 *choices;
    u8 *runChances;
    u8 *delays;
    u8 choice;
    u16 x;
    u16 z;

    if (actor->kind == 0x2A) {
        choices = D_80113A18;
        runChances = D_80113A38;
        delays = D_80113A48;
    } else {
        choices = D_80113A08;
        runChances = D_80113A28;
        delays = D_80113A48;
    }
    choice = choices[rand() & 0xF];
    switch (choice) {
    case 0:
        if ((actor->options & 8) || runChances[rand() & 0xF]) {
            actor->action = 2;
            actor->speed = func_801054AC(actor, 2);
        } else {
            actor->action = func_8010546C(actor->kind);
            actor->speed = func_801054AC(actor, 1);
        }
        break;
    case 1:
        actor->action = func_8010545C(actor->kind);
        break;
    case 2:
        x = actor->pos.x - state->home.x + (state->width >> 1);
        z = actor->pos.z - state->home.z + (state->depth >> 1);
        if (x < state->width && z < state->depth) {
            actor->speed = func_801054AC(actor, 1);
            actor->action = 2;
        } else {
            choice = 0xFF;
        }
        break;
    default:
        actor->targetAngle = rand() & 0xFFF;
        actor->action = func_8010546C(actor->kind);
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
void func_801040F8(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;

    if ((u8)func_801054FC((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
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

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80104298);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801042C0(struct ACTOR_WORK *arg0) {
    u16 temp_v0_2;
    u8 temp_v0;

    if (func_801054FC(arg0, 0x40, 0x64) & 0xFF) {
        temp_v0 = M2C_FIELD(arg0, u8 *, 0xA);
        M2C_FIELD(arg0, u8 *, 0xA) = 6U;
        M2C_FIELD(arg0, s16 *, 0x360) = (s16) temp_v0;
        M2C_FIELD(arg0, s16 *, 0x362) = (s16) M2C_FIELD(arg0, u8 *, 0xAC);
        M2C_FIELD(arg0, u8 *, 0xAC) = func_8010545C(M2C_FIELD(arg0, u8 *, 2));
        return;
    }
    temp_v0_2 = M2C_FIELD(arg0, u16 *, 0x350) - 1;
    M2C_FIELD(arg0, u16 *, 0x350) = temp_v0_2;
    if ((temp_v0_2 << 0x10) == 0) {
        M2C_FIELD(arg0, u8 *, 0xA) = 1U;
    }
    func_8002FEA4(arg0, M2C_FIELD(arg0, s16 *, 0x44), 0, 0);
    M2C_FIELD(arg0, u16 *, 0x56) = (u16) ((M2C_FIELD(arg0, u16 *, 0x56) + 0x80) & 0xFFF);
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80104368);

/* Prepares a half turn, after which step 1 follows. */
void func_801043CC(StageNpc *npc) {
    npc->targetAngle = (npc->angle + 0x800) & 0xFFF;
    npc->action = func_8010546C(npc->kind);
    npc->x366 = 1;
    npc->step = 5;
}

void func_8010441C(u8 *work) {
    D_80113A58[work[0x34b]](work);
}

s32 func_80063BC8(void *, s32, s32, s32);

/* Starts a conversation: remembers the pose to return to and sets the turn rate
 * to an eighth of the angle to the player. */
void func_80104458(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = func_8010545C(actor->kind);
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

extern s8 D_800987B0[];
extern u8 Moji_flag[8];
/* Turns the actor toward the player and switches motion once the message flag allows. */
void func_80104544(u8 *actor) {
    u8 *st = actor + 0x348;
    u8 *pl = (u8 *)&Player_work;

    if (!(actor[0xD] & 0x40)) {
        ((struct { s16 v; } *)(actor + 0x56))->v = (*(u16 *)(actor + 0x56) + func_80031BEC(actor + 0x14, pl + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x34E))) & 0xFFF;
        if (*(s32 *)Moji_flag & 0x200000) {
            actor[0xAC] = func_801053BC(actor[2]);
            st[3] = st[3] + 1;
        }
    }
    if (D_800987B0[0] == 0) {
        st[3] = 3;
        *(u16 *)st &= 0xFFFB;
        actor[0xAC] = func_8010545C(actor[2]);
    }
}

extern M2C_UNK D_800B51C4;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80104618(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(arg0, s16 *, 0x56) + func_80031BEC(arg0 + 0x14, &D_800B51C4, M2C_FIELD(arg0, s16 *, 0x56), M2C_FIELD(arg0, s16 *, 0x34E))) & 0xFFF);
    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        M2C_FIELD(arg0, s8 *, 0xAC) = func_8010545C(M2C_FIELD(arg0, u8 *, 2));
        M2C_FIELD(arg0, u8 *, 0x34B) = (u8) (M2C_FIELD(arg0, u8 *, 0x34B) - 1);
    }
    if (*D_800987B0 == 0) {
        M2C_FIELD(arg0, u8 *, 0x34B) = 3U;
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) & 0xFFFB);
        M2C_FIELD(arg0, s8 *, 0xAC) = func_8010545C(M2C_FIELD(arg0, u8 *, 2));
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801046BC);

u8 func_801046BC(NpcActor *actor);

/* Turns back to the angle held before the conversation, then resumes the old
 * action and routine. */
void func_80104740(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = func_80031D5C(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || func_801046BC(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

void func_80104804(u8 *work) {
    D_80113A68[work[0x34b]](work);
}

/* Starts a conversation: remembers the pose to return to and sets the turn rate
 * to an eighth of the angle to the player. */
void func_80104840(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = func_8010545C(actor->kind);
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

/* Turns the actor toward the player and switches motion once the message flag allows. */
void func_8010492C(u8 *actor) {
    u8 *st = actor + 0x348;
    u8 *pl = (u8 *)&Player_work;

    if (!(actor[0xD] & 0x40)) {
        ((struct { s16 v; } *)(actor + 0x56))->v = (*(u16 *)(actor + 0x56) + func_80031BEC(actor + 0x14, pl + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x34E))) & 0xFFF;
        if (*(s32 *)Moji_flag & 0x200000) {
            actor[0xAC] = func_801053BC(actor[2]);
            st[3] = st[3] + 1;
        }
    }
    if (D_800987B0[0] == 0) {
        st[3] = 3;
        *(u16 *)st &= 0xFFFB;
        actor[0xAC] = func_8010545C(actor[2]);
    }
}

/* Turns back to the angle held before the conversation, then resumes the old
 * action and routine. */
void func_80104A00(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = func_80031D5C(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || func_801046BC(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

void func_80104AC4(u8 *work) {
    D_80113A74[work[0x34b]](work);
}

/* Starts a conversation. If the player is not in front, the actor takes a turning
 * step first and uses its second voice line. */
void func_80104B00(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;
    u8 voice;

    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    if ((u8)func_801054FC((struct ACTOR_WORK *)actor, 0xFA, 0xC8)) {
        actor->action = func_8010545C(actor->kind);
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
void func_80104C54(StageNpc *npc) {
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
void func_80104CA4(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->action = func_8010545C(npc->kind);
        npc->action = npc->talk.arrivalAction;
        npc->talk.flags |= 2;
        npc->routine = npc->nextRoutine & 7;
    }
}

void func_80104D08(u8 *work) {
    D_80113A8C[work[0x34b]](work);
}

extern s32 D_800A396C;
s32 func_80031198(void *, void *);
void func_80039FAC(ActorFixed *, s32, s32, s32);

/* Starts a conversation with the player held still and the camera aimed at the
 * speaker. */
void func_80104D44(NpcActor *actor) {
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
    actor->action = func_8010545C(actor->kind);
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    state->step++;
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80104EA4);
extern M2C_UNK D_800B51C4;
extern s8 Game_work;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80104F2C(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(arg0, s16 *, 0x56) + func_80031BEC(arg0 + 0x14, &D_800B51C4, M2C_FIELD(arg0, s16 *, 0x56), M2C_FIELD(arg0, s16 *, 0x34E))) & 0xFFF);
    if (*D_800987B0 == 0) {
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) & 0xFFFB);
        M2C_FIELD(arg0, u8 *, 0x34B) = (u8) (M2C_FIELD(arg0, u8 *, 0x34B) + 2);
        M2C_FIELD(arg0, s8 *, 0xAC) = func_8010545C(M2C_FIELD(arg0, u8 *, 2));
        func_80039E18();
        return;
    }
    if (Game_work == 6) {
        M2C_FIELD(arg0, u8 *, 0x34B) = (u8) (M2C_FIELD(arg0, u8 *, 0x34B) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80104FE4);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010503C);

void func_80105110(u8 *work) {
    D_80113AA0[work[0x34b]](work);
}

/* Start turning toward the player. */
void func_8010514C(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    u8 old = actor->action;

    actor->action = 8;
    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = old;
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &D_800B51C4, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80105234);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801052B4(void *arg0) {
    s16 temp_s1;

    temp_s1 = func_80031D5C(M2C_FIELD(arg0, s16 *, 0x34C), M2C_FIELD(arg0, s16 *, 0x56), M2C_FIELD(arg0, s16 *, 0x34E));
    if ((M2C_FIELD(arg0, s8 *, 0xA7) < 0) && ((temp_s1 << 0x10) == 0)) {
        M2C_FIELD(arg0, u8 *, 0xAC) = func_8010545C(M2C_FIELD(arg0, u8 *, 2));
        M2C_FIELD(arg0, u8 *, 0xAC) = (u8) M2C_FIELD(arg0, u8 *, 0x34A);
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) | 2);
        M2C_FIELD(arg0, s8 *, 9) = (s8) (M2C_FIELD(arg0, u8 *, 0xD) & 7);
    }
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(arg0, s16 *, 0x56) + temp_s1) & 0xFFF);
}

extern NpcActor *D_800B5334;

/* If this actor is the current talk partner, pick its reply state by kind. */
void func_80105354(UpdateActor *actor) {
    u8 *work = (u8 *)actor;
    u8 *talk = (u8 *)D_800B5334;
    u8 *st = work + 0x348;

    if (talk == work) {
        if (talk[2] == 0x34) {
            talk[9] = 6;
        } else if (talk[2] == 0x11) {
            talk[9] = 7;
        } else if (talk[2] == 0x49) {
            talk[9] = 8;
        } else {
            talk[9] = 4;
        }
        st[3] = 0;
        M2C_FIELD(st, u16 *, 0) = (M2C_FIELD(st, u16 *, 0) | 4) & 0xFFFD;
    }
}

/* Picks the talking motion number for a character kind. */
s32 func_801053BC(u8 kind) {
    switch (kind) {
    case 0x0:
    case 0x50:
        return 0;
    case 0x11:
        return 1;
    case 0x39:
        return 0;
    case 0x2A:
        return 9;
    case 0x53:
        return (rand() & 1) | 8;
    default:
        return 8;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010545C);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010546C);
extern u8 D_801137F8[];
/* Pick a height or size value for this actor kind. */
s32 func_801054AC(void *arg, s32 mode) {
    NpcActor *actor = arg;
    if ((mode & 0xFF) != 1) {
        if (actor->kind == 0x2A) {
            return 0x40;
        }
        if (actor->kind == 5) {
            return 0x140;
        }
        return 0x180;
    }
    return D_801137F8[actor->kind];
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801054FC);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801055A4);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80105718);

void func_80105B60(u8 *work) {
    D_80113AAC[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80105B9C);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80105C2C);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80105D54);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80105F1C);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801060C0);

void func_80106218(u8 *work) {
    D_80113AB4[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80106254);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80106428);

void func_801066D8(u8 *work) {
    D_80113AC4[work[0x9]](work);
}

extern u8 D_800C4C4C;
extern s32 (*D_80113ACC[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80106714(void *arg0) {
    if (D_800C4C4C == 0xB) {
        func_80031824(arg0);
        return;
    }
    D_80113ACC[M2C_FIELD(arg0, u8 *, 8)]();
}

extern void (*D_80113AD8[])(UpdateActor *);

/* Save the previous pose, run the handler for this kind of actor and draw its shadow. */
void func_80106770(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_80113AD8[actor->pad3[0]](actor);
    if (actor->flags & 2) {
        func_8002C8CC(actor, 12, 0x200, 0);
    }
}

extern u8 D_80113AE8[];
/* Set up the actor: flags, drawing values and starting height. */
void func_8010683C(UpdateActor *actor) {
    s16 height;

    actor->rot.x = 0;
    actor->rot.z = 0;
    actor->turnRate = 0x40;
    actor->flags |= 2;
    func_8002F9C4((s32) actor, 0);
    M2C_FIELD(actor, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(actor, s32 *, 0x15C) = 0x200;
    actor->x15E = 0x4210;
    M2C_FIELD(actor, u8 **, 0x78) = D_80113AE8;
    height = func_80048E6C(&actor->flags);
    actor->pos.y = height;
    actor->fixed.y = height << 0x10;
    M2C_FIELD(actor, s16 *, 0x360) = 0xA;
    actor->forward = 0x80;
    M2C_FIELD(actor, s16 *, 0x6E) = 0;
    M2C_FIELD(actor, s16 *, 0xB0) = 0;
    M2C_FIELD(actor, s16 *, 0xB2) = 0;
    M2C_FIELD(actor, s32 *, 0x10) = 0;
    M2C_FIELD(actor, s16 *, 0x362) = 0;
    M2C_FIELD(actor, s16 *, 0x364) = 0;
    actor->x74 = 0;
    M2C_FIELD(actor, s32 *, 0x348) = 0;
    M2C_FIELD(actor, s32 *, 0x34C) = 0;
    actor->rise = 0;
    M2C_FIELD(actor, s16 *, 0x48) = 0;
    M2C_FIELD(actor, s32 *, 0x350) = 0;
    M2C_FIELD(actor, s32 *, 0x354) = 0x80;
    actor->step = 0;
    actor->padA[2] = 0;
}

void func_8010683C(UpdateActor *);
void func_80107028(UpdateActor *, s32);
void func_80107008(UpdateActor *, s32);
u8 func_801071F4(FlyingActor *actor, u32 *height);
void func_80106EB8(UpdateActor *, u32);
void func_80106F40(UpdateActor *);
void func_80107180(UpdateActor *, u32);

void func_80106910(UpdateActor *actor) {
    updateWanderingFlyer(actor, func_8010683C, func_80107028, func_80107008,
                         func_801071F4, func_80106EB8, func_80106F40,
                         func_80107180);
}

s32 func_80107050(UpdateActor *);

void func_80106D50(UpdateActor *actor) {
    updateTalkingActor(actor, func_8010683C, func_80107050, 0x2A);
}

/* Pick the actor's yaw rate: random when no flags are set, else by flag. */
void func_80106EB8(UpdateActor *actor, u32 mask) {
    u8 *work = (u8 *)actor;
    s32 flags = mask;
    u8 *st = work + 0x348;
    s32 rate = M2C_FIELD(work, u16 *, 0x362);

    if (flags == 0) {
        rate = (((rand() * *(u16 *)0x1F800002) & 0xF) - 8) * 4;
    } else {
        flags >>= 0xC;
        if (flags & 1) {
            rate = 0x10;
        }
        if (flags & 2) {
            rate = -(s16)rate;
        }
    }
    M2C_FIELD(st, s16 *, 0x18) = 0;
    M2C_FIELD(st, s16 *, 0x1A) = rate;
    M2C_FIELD(st, s16 *, 0x1C) = 0;
}

u32 func_80030254(struct PL_WORK2 *, UpdateActor *);

/* Chooses the routine from the distance to the player. */
void func_80106F40(UpdateActor *actor) {
    u32 dist = func_80030254(&Player_work, actor);

    if (dist < 0x258) {
        if (dist < 0x190) {
            if (actor->routine != 4) {
                actor->routine = 4;
            }
        } else if (actor->routine != 3) {
            actor->routine = 3;
            func_800322A8(actor, 2, 0);
            func_80107028(actor, 0);
            func_80107008(actor, 1);
        }
    } else if ((u32)(actor->routine - 1) >= 2) {
        actor->routine = 1;
        func_800322A8(actor, 1, 0);
        func_80107028(actor, 0);
        func_80107008(actor, 1);
    }
}

/* Sets the flag byte at 0x107: 0 when flag is nonzero, otherwise -1. */
void func_80107008(UpdateActor *actor, s32 flag) {
    s8 value;

    if (flag & 0xFF) {
        *(s8 *)((u8 *)actor + 0x107) = 0;
        return;
    }
    value = -1;
    *(s8 *)((u8 *)actor + 0x107) = value;
}

/* Set or clear the two status bytes. */
void func_80107028(UpdateActor *actor, s32 flag) {
    if (flag & 0xFF) {
        M2C_FIELD(actor, s8 *, 0xFF) = 0;
        M2C_FIELD(actor, s8 *, 0x103) = 0;
    } else {
        M2C_FIELD(actor, s8 *, 0xFF) = -1;
        M2C_FIELD(actor, s8 *, 0x103) = -1;
    }
}

extern NpcActor *D_800B5334;
extern s32 D_800A396C;
extern ActorFixed D_80118518;

/* If this is the actor the player is talking to, holds the player still, aims the
 * camera at the actor's head and returns 1. */
s32 func_80107050(UpdateActor *update) {
    NpcActor *actor = (NpcActor *)update;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    if (D_800B5334 == actor) {
        actor->targetAngle = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        player->flags &= ~2;
        player->xBD |= 0x40;
        player->x184 = 0;
        D_80118518.x = actor->head.x;
        D_80118518.y = actor->head.y - 0x20;
        D_80118518.z = actor->head.z;
        func_80039FAC(&D_80118518, 0x100, func_80031198(&player->pos, &actor->pos) + 0x800, D_800A396C);
        return 1;
    }
    return 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80107180);

void func_80031824(void *actor);
s32 func_80048DAC(s16 *position);
s32 func_8004B414(FlyingActor *actor);

/* Moves the actor and reports its height through `height`. Returns 1 when the
 * new position is outside the map and the actor was removed. */
u8 func_801071F4(FlyingActor *actor, u32 *height) {
    func_8002FEA4(actor, actor->speedX, actor->speedY, 0);
    if (func_80048DAC(&actor->x)) {
        func_80031824(actor);
        return 1;
    }
    *height = func_8004B414(actor);
    return 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80107264);
/* Save the pose (position, fixed point, rotation), then run the routine at offset 8. */
typedef struct { s16 x, y, z, pad; } ActorVec16;
typedef struct { s32 x, y, z, pad; } ActorVec32;
extern void (*D_80113AE0[])();

void func_801072C8(u8 *actor) {
    *(ActorVec16 *)(actor + 0x2C) = *(ActorVec16 *)(actor + 0x14);
    *(ActorVec32 *)(actor + 0x34) = *(ActorVec32 *)(actor + 0x1C);
    *(ActorVec16 *)(actor + 0x5C) = *(ActorVec16 *)(actor + 0x54);
    D_80113AE0[actor[8]](actor);
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80107364);

/* Removes the actor when it falls too far below the ground. Otherwise applies
 * gravity, moves it and updates its animation unless the move removed it. */
void func_801073F8(FlyingActor *actor) {
    u32 height = (s16)func_80048E6C((u8 *)actor) - 2000;

    if (actor->y < height) {
        func_80031824(actor);
    }
    actor->speedY -= 0x10;
    if (!func_801071F4(actor, &height)) {
        func_80032488(actor);
    }
}

extern void (*D_80113AF4[])(AnimActor *);

/* Saves the previous pose, runs the current routine, then draws the shadow and
 * steps the animation. The first call only counts itself and does not animate. */
void func_80107470(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_80113AF4[actor->routine](actor);
    if (actor->flags & 2) {
        func_8002C8CC((UpdateActor *)actor, 0x30, 0x200, 0);
    }
    if (actor->phase != 0) {
        func_80032488((UpdateActor *)actor);
    } else {
        actor->phase++;
    }
}

M2C_UNK func_80107620(void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80107560(void *arg0) {
    u8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 9);
    switch (temp_v1) {                              /* irregular */
    case 0:
        func_80107620(arg0);
        M2C_FIELD(arg0, u8 *, 9) = (u8) (M2C_FIELD(arg0, u8 *, 9) + 1);
        return;
    case 1:
        if (D_80098A72 == 0) {
            MojiTaskExec2(0, 3);
            M2C_FIELD(arg0, u8 *, 9) = (u8) (M2C_FIELD(arg0, u8 *, 9) + 1);
        }
        /* fallthrough */
    case 2:
        func_8002FEA4(arg0, 0x90, 0, 0);
        return;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80107620);

extern void (*D_80113AF8[])(AnimActor *);

/* Saves the previous pose, runs the current routine, then draws the shadow and
 * steps the animation. The first call only counts itself and does not animate. */
void func_801076BC(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_80113AF8[actor->routine](actor);
    if (actor->flags & 2) {
        func_8002C8CC((UpdateActor *)actor, 0x30, 0x200, 0);
    }
    if (actor->phase != 0) {
        func_80032488((UpdateActor *)actor);
    } else {
        actor->phase++;
    }
}

RODATA_FILE(02);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801077AC);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80107AE4(u8 *arg0) {
    s16 temp_v0;

    M2C_FIELD(arg0, s16 *, 0x54) = 0;
    M2C_FIELD(arg0, s16 *, 0x58) = 0;
    M2C_FIELD(arg0, s16 *, 0x64) = 0x80;
    M2C_FIELD(arg0, u8 *, 0) |= 2;
    func_8002F9C4((s32) arg0, 0);
    M2C_FIELD(arg0, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(arg0, s32 *, 0x15C) = 0x200;
    M2C_FIELD(arg0, s16 *, 0x15E) = 0x4210;
    M2C_FIELD(arg0, s32 *, 0x78) = 0;
    temp_v0 = func_80048E6C(arg0);
    M2C_FIELD(arg0, s16 *, 0x16) = temp_v0;
    M2C_FIELD(arg0, s32 *, 0x20) = (s32) (temp_v0 << 0x10);
    M2C_FIELD(arg0, s16 *, 0x6E) = 0;
    M2C_FIELD(arg0, s16 *, 0xB0) = 0;
    M2C_FIELD(arg0, s16 *, 0xB2) = 0;
    func_800322A8(arg0, 0, 0);
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
}

extern void (*D_80113AFC[])(AnimActor *);

/* Saves the previous pose, runs the current routine, then draws the shadow and
 * steps the animation. The first call only counts itself and does not animate. */
void func_80107B80(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_80113AFC[actor->routine](actor);
    if (actor->flags & 2) {
        func_8002C8CC((UpdateActor *)actor, 0xC, 0x200, 0);
    }
    if (actor->xB != 0) {
        func_80032488((UpdateActor *)actor);
    } else {
        actor->xB++;
    }
}

#include "stage_st03_vec.h"

void func_800322A8();

// Spawns the actor above the floor with a random drift and timer.
void func_80107C70(u8 *actor) {
    s32 y;

    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x56) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s16 *)(actor + 0x64) = 0x80;
    actor[0] |= 2;
    *(s16 *)(actor + 0x66) = (rand() & 0xF) - 8;
    func_8002F9C4((s32)actor, 0);
    *(s32 *)(actor + 0x158) = 0x01800180;
    *(s32 *)(actor + 0x15C) = 0x180;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s32 *)(actor + 0x78) = 0;
    y = func_80048E6C(actor) - 0x64;
    *(s16 *)(actor + 0x16) = y;
    *(s32 *)(actor + 0x20) = y << 16;
    *(VecSt03 *)(actor + 0x364) = *(VecSt03 *)(actor + 0x14);
    *(s16 *)(actor + 0x6E) = 0;
    *(s16 *)(actor + 0xB0) = 0;
    *(s16 *)(actor + 0xB2) = 0;
    *(s16 *)(actor + 0x44) = 0x10;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x48) = 0;
    *(s16 *)(actor + 0x34C) = (rand() & 0x7F) | 1;
    func_800322A8(actor, 0, 0);
    actor[8] = 1;
    actor[0xB] = 0;
}

void func_80107EC8(SpinningActor *actor);

/* Spins the actor. When the timer runs out, switches to routine 3. */
void func_80107D70(SpinningActor *actor) {
    actor->angle = (actor->angle + actor->turnRate) & 0xFFF;
    if (--actor->timer == 0) {
        actor->routine = 3;
        actor->step = 0;
    }
    func_80107EC8(actor);
}

/* Track the target point: wait until out of range, then turn until reached. */
void func_80107DC8(u8 *work) {
    u8 *pos = work + 0x14;
    u8 *target = work + 0x364;

    M2C_FIELD(work, u32 *, 0x350) = func_800302E4((void *)pos, (void *)target) >> 7;
    switch (work[9]) {
    case 0:
        if (M2C_FIELD(work, u32 *, 0x350) < M2C_FIELD(work, s8 *, 0xD) || M2C_FIELD(work, s8 *, 0xD) == 0) {
            goto arrive;
        }
        work[9]++;
        break;
    case 1:
        M2C_FIELD(work, s16 *, 0x56) = (M2C_FIELD(work, u16 *, 0x56) + func_80031BEC(pos, target, M2C_FIELD(work, s16 *, 0x56), M2C_FIELD(work, s16 *, 0x64))) & 0xFFF;
        if (M2C_FIELD(work, u32 *, 0x350) < 2) {
arrive:
            func_80107FA4((void *)work);
            work[8] = 1;
            work[9] = 0;
        }
        break;
    }
    func_80107EC8((void *)work);
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80107EA8);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80107EC8);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80107FA4);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80107FF8);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80108040);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80108180);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801082F0);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801084C0(u8 *arg0) {
    s16 temp_a1;
    s16 temp_v0;

    temp_a1 = M2C_FIELD(arg0, s16 *, 0x44);
    if (temp_a1 != 0) {
        func_8002FEA4(arg0, temp_a1, 0, 0);
        temp_v0 = func_80048E6C(arg0);
        M2C_FIELD(arg0, s16 *, 0x16) = temp_v0;
        M2C_FIELD(arg0, s32 *, 0x20) = (s32) (temp_v0 << 0x10);
    }
    if (M2C_FIELD(arg0, s8 *, 0xE) == 0) {
        func_80032488((UpdateActor *) arg0);
        return;
    }
    func_800322A8(arg0, (s32) M2C_FIELD(arg0, s8 *, 0xD), 0);
    M2C_FIELD(arg0, s8 *, 0xE) = 0;
}

void func_80108540(u8 *work) {
    D_80113B30[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010857C);
extern s32 (*D_80113B3C[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010859C(UpdateActor *arg0) {
    D_80113B3C[arg0->routine]();
    if (arg0->flags & 2) {
        func_8002C8CC(arg0, 0x3C, 0x200, 0);
    }
}

extern s32 (*D_80113B48[])();

/* Per-frame update: save the pose, run the routine, animate and draw. */
void func_80108608(AnimActor *actor) {
    u8 *st;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    M2C_FIELD(actor, u8 *, 0xAD) = M2C_FIELD(actor, u8 *, 0xAC);
    D_80113B48[actor->routine](actor);
    st = (u8 *)actor + 0x348;
    if (M2C_FIELD(actor, u8 *, 0xB) != 0) {
        func_80032488((void *)actor);
    } else {
        M2C_FIELD(actor, u8 *, 0xB)++;
    }
    if (actor->flags & 2) {
        func_8002C8CC((void *)actor, 0x30, 0x200, 0);
    }
    if (actor->routine != 7) {
        func_80051B68((void *)actor, 2, -1, 0);
    }
    if (actor->routine == 1) {
        M2C_FIELD(st, AnimVector *, 0x14) = actor->pos;
        M2C_FIELD(st, u16 *, 0x16) -= 0x1E;
    }
    M2C_FIELD(st, s32 *, 0xC) = 0;
}

extern u8 D_80113B68[];
extern u8 D_80113B74[];
extern u16 D_80113B80[];
typedef struct { u8 b[8]; } Bytes8_8010876C;

/* Initialises the actor and picks its starting routine from its kind. */
void func_8010876C(u8 *actor) {
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x56) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s16 *)(actor + 0x64) = 0x40;
    actor[0] |= 2;
    func_8002F9C4((s32)actor, 0);
    *(u16 *)(actor + 0x158) = *(u16 *)(actor + 0x15A) = *(u16 *)(actor + 0x15C) = D_80113B80[*(s8 *)(actor + 0xE)];
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(void **)(actor + 0x78) = D_80113B74;
    *(s32 *)(actor + 0x20) = (*(s16 *)(actor + 0x16) = func_80048E6C(actor)) << 16;
    *(Bytes8_8010876C *)(actor + 0x36C) = *(Bytes8_8010876C *)(actor + 0x14);
    *(void **)(actor + 0x10) = D_80113B68;
    *(s32 *)(actor + 0x350) = 0x7FFFFFFF;
    *(s16 *)(actor + 0x6E) = 0;
    *(s16 *)(actor + 0xB0) = 0;
    *(s16 *)(actor + 0xB2) = 0;
    *(s16 *)(actor + 0x44) = 0;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x48) = 0;
    actor[0x74] = 0;
    actor[0xE] = 0;
    actor[0xF] = 0;
    actor[8] = 0;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
    *(s16 *)(actor + 0x348) = 0;
    *(s32 *)(actor + 0x354) = 0;
    *(s32 *)(actor + 0x358) = 0;
    switch (actor[3]) {
    case 0:
    default:
        func_800322A8(actor, 1, 0);
        actor[8] = 1;
        break;
    case 1:
        func_800322A8(actor, 3, 0);
        actor[8] = 3;
        break;
    case 2:
        func_800322A8(actor, 2, 0);
        actor[8] = 7;
        actor[0] &= 0xFD;
        break;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801088EC);
s32 func_801093EC();
s32 func_801095A0();
void func_801094A4();
s32 func_800302E4();
void func_80109370();
void func_80109530();

typedef struct {
    u16 flags;
    s16 heading;
    s16 timer;
    s16 pad6;
    u32 distance;
    s32 hit;
    u8 pad10[0x24 - 0x10];
    s16 target[4];
} Walk_8010890C;

typedef struct {
    u8 pad0[8];
    u8 routine, stage;
    u8 padA[3];
    u8 reach;
    u8 padE[6];
    s16 pos[4];
    u8 pad1C[0x44 - 0x1C];
    s16 speed, rise;
    u8 pad48[0x56 - 0x48];
    s16 angle;
    u8 pad58[0x64 - 0x58];
    s16 turnRate;
    s16 turn;
    u8 pad68[0xA7 - 0x68];
    s8 animEnd;
    u8 padA8[4];
    u8 action;
    u8 padAD[0x348 - 0xAD];
    Walk_8010890C walk;
} Actor_8010890C;

/* The walking-about routine of an enemy that patrols.
   A hit with bit 0x20000000 or a sighting ends it (routines 6 and 4).
   Stage 0 and 1: walk, faster when the player is nearer than 300, turning by
   `turn` each frame; when the home point is farther than `reach`, go to stage
   10. Every so often stop for a while (stages 2 and 3).
   Stage 10, 11, 15: turn to the home point, walk towards it for a time.
   Stage 20: turn to the heading kept in `walk`, then walk again.
   The countdown at the end of stages 3 and 15 is written out twice, as the
   original has it: the compiler folds the two copies into the later one,
   which is why the code of stage 3 sits after that of stage 15. One copy
   shared through a fall from 15 into 3 gives a different order of two
   instructions in stage 15, and a third copy in stage 2 moves `walk` to
   another register. */
void func_8010890C(Actor_8010890C *actor) {
    Walk_8010890C *walk = &actor->walk;
    s32 floor;
    s8 reach;
    s16 turn;

    if (actor->walk.hit & 0x20000000) {
        ((void (*)(s32))func_8001E3F0)(2);
        actor->routine = 6;
        actor->stage = 0;
        return;
    }
    if (((s32 (*)(void *))func_801093EC)(actor) != 0) {
        actor->routine = 4;
        actor->stage = 0;
        return;
    }
    actor->walk.distance = ((u32 (*)(void *, void *))func_80030254)(&Player_work, actor);
    switch (actor->stage) {
    case 0:
        walk->timer = rand() & 0xFF;
        actor->stage++;
    case 1:
        if ((u8)((s32 (*)(void *))func_801095A0)(actor) == 0) {
            break;
        }
        if (walk->distance < 0x12C) {
            actor->speed = 0x80;
            if (actor->action != 2) {
                ((void (*)(void *, s32, s32))func_800322A8)(actor, 2, 0);
            }
        } else {
            actor->speed = 0x40;
            if (actor->action != 1) {
                ((void (*)(void *, s32, s32))func_800322A8)(actor, 1, 0);
            }
        }
        ((void (*)(void *, s16, s16, s16))func_8002FEA4)(actor, actor->speed, 0, 0);
        floor = ((s32 (*)(void *))func_8004B414)(actor);
        ((void (*)(void *, s32))func_801094A4)(actor, floor);
        reach = actor->reach;
        if (reach != 0 && reach < ((s32 (*)(void *, void *))func_800302E4)(actor->pos, walk->target) >> 7) {
            actor->speed = 0x80;
            if (actor->action != 2) {
                ((void (*)(void *, s32, s32))func_800322A8)(actor, 2, 0);
            }
            walk->timer = (s8)actor->reach << 2;
            actor->stage = 0xA;
            break;
        }
        ((void (*)(void *, s32))func_80109370)(actor, floor);
        actor->angle = (actor->angle + actor->turn) & 0xFFF;
        ((void (*)(void *, s32))func_80109530)(actor, floor);
        if (actor->rise != 0) {
            break;
        }
        if (walk->timer == 0) {
            actor->stage++;
            walk->timer = (rand() & 0x1F) + 1;
        } else {
            walk->timer--;
        }
        break;
    case 2:
        if (actor->animEnd < 0) {
            ((void (*)(void *, s32, s32))func_800322A8)(actor, 0, 0);
            actor->speed = 0;
            actor->rise = 0;
            actor->stage++;
        }
    case 3:
        walk->timer--;
        if (walk->timer == 0) {
            actor->stage = 0;
        }
        break;
    case 10:
        turn = ((s16 (*)(void *, void *, s16, s16))func_80031BEC)(actor->pos, walk->target, actor->angle, actor->turnRate);
        actor->angle = (actor->angle + turn) & 0xFFF;
        if (turn == 0) {
            actor->stage++;
        }
        break;
    case 11:
        if ((u8)((s32 (*)(void *))func_801095A0)(actor) == 0) {
            break;
        }
    case 15:
        ((void (*)(void *, s16, s16, s16))func_8002FEA4)(actor, actor->speed, 0, 0);
        ((void (*)(void *, s32))func_801094A4)(actor, ((s32 (*)(void *))func_8004B414)(actor));
        walk->timer--;
        if (walk->timer == 0) {
            actor->stage = 0;
        }
        break;
    case 20:
        turn = ((s16 (*)(s16, s16, s16))func_80031D5C)(walk->heading, actor->angle, actor->turnRate);
        actor->angle = (actor->angle + turn) & 0xFFF;
        if (turn == 0) {
            actor->stage = 1;
        }
        break;
    }
}

void func_80108C68(UpdateActor *arg0) {
    u32 distance;
    s32 step;

    distance = func_80030254(&Player_work, arg0);
    step = arg0->step;
    M2C_FIELD(arg0, u32 *, 0x350) = distance;
    switch (step) {                              /* irregular */
    case 0:
        if (distance < 0x12CU) {
            func_800322A8(arg0, 4, 0);
            arg0->padA[1] = 0;
            arg0->step += 1;
            return;
        }
        return;
    case 1:
        if (arg0->seqCode < 0) {
            func_800322A8(arg0, 0, 0);
            arg0->routine = 1;
            arg0->step = 0;
            arg0->padA[1] = 0;
        }
        break;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80108D18);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80108EF0);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80108F00);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010912C);
/* Pick the actor's turn rate: random when no flags are set, else by flag. */
void func_80109370(u8 *work, s32 flags) {
    s32 rate = M2C_FIELD(work, u16 *, 0x66);

    if (flags == 0) {
        rate = (((rand() * *(u16 *)0x1F800002) & 0xF) - 8) * 4;
    } else {
        if (flags & 0x500) {
            rate = 0x10;
        }
        if (flags & 0xA00) {
            rate = -(s16)rate;
        }
    }
    M2C_FIELD(work, s16 *, 0x66) = rate;
}

typedef struct { s32 x, y, z; } LookTarget_801093EC;
extern LookTarget_801093EC D_80118528;
typedef struct { u8 flags; u8 pad1[0xBD - 1]; u8 state; } PlayerHead_801093EC;

/* If this actor is waiting for the camera, aims the camera at its head. */
s32 func_801093EC(u8 *actor) {
    u8 *target = (u8 *)D_800B5334;
    PlayerHead_801093EC *player = (PlayerHead_801093EC *)&Player_work;

    if (target == actor) {
        ((struct { NpcActor *p; } *)&D_800B5334)->p = 0;
        player->flags &= 0xFD;
        ((PlayerHead_801093EC *)&Player_work)->state |= 0x40;
        D_80118528.x = *(s16 *)(target + 0x180);
        D_80118528.y = *(s16 *)(target + 0x182) - 0x20;
        D_80118528.z = *(s16 *)(target + 0x184);
        func_80039FAC((void *)&D_80118528, 0x100, func_80031198((void *)((u8 *)player + 0x14), (void *)(target + 0x14)) + 0x800, D_800A396C);
        return 1;
    }
    return 0;
}

// Applies gravity and snaps the actor to the floor once it lands.
void func_801094A4(u8 *actor, s32 flags) {
    s32 floor = func_80048E6C(actor);
    s32 speed, y;

    if (!(flags & 0x1000)) {
        speed = *(u16 *)(actor + 0x46) + 4;
        y = *(u16 *)(actor + 0x16) + speed;
        *(s16 *)(actor + 0x16) = y;
        *(s16 *)(actor + 0x46) = speed;
        if ((s16)y <= (s16)floor) {
            goto done;
        }
    }
    *(s16 *)(actor + 0x16) = floor;
    *(s16 *)(actor + 0x46) = 0;
done:
    *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80109530);

extern struct PL_WORK2 Player_work;
void func_800322A8(void *, s32, s32);
s32 func_80030418(void *, void *, s16 *, u8 *);
extern ActorVector D_800B5274;

/* Steps toward the player while the chase timer is under 100. Returns 1 when
 * the timer is up or the step was blocked, 0 otherwise. A step that leaves it
 * standing 61 frames in a row turns it around and moves it to step 0x14. */
s32 func_801095A0(NpcActor *actor) {
    u8 hit[16];
    s16 probe[3];
    u8 idle;

    if (*(u32 *)((u8 *)actor + 0x350) < 100) {
        *(ActorVector *)((u8 *)actor + 0xC4) = actor->head;
        D_800B5274 = *(ActorVector *)&D_800B51C4;
        probe[0] = 2;
        probe[1] = 9;
        probe[2] = 4;
        if (!(func_80030418(actor, &Player_work, probe, hit) & 0x10)) {
            /* Not blocked: go back to the position saved at 0x2C. */
            actor->pos = *(ActorVector *)((u8 *)actor + 0x2C);
            actor->fixed = *(ActorFixed *)((u8 *)actor + 0x34);
            if (actor->action != 0) {
                func_800322A8(actor, 0, 0);
                actor->xB = 0;
            } else {
                idle = actor->xB + 1;
                actor->xB = idle;
                if (idle >= 61) {
                    func_800322A8(actor, 1, 0);
                    actor->step = 0x14;
                    *(s16 *)((u8 *)actor + 0x34A) = ((u16)actor->rot.y + 0x800) & 0xFFF;
                }
            }
            return 0;
        }
        return 1;
    }
    return 1;
}

void func_80109710(u8 *work) {
    D_80113FC4[work[0x8]](work);
}

#include "stage_w4_hover_actor.h"
M2C_UNK RotMatrix(void *, void *);
M2C_UNK func_8010A418(void *, s32);
extern s32 D_80113F40[];
extern HoverSpawn *D_80113F6C[];
extern s32 D_80113F98[];

/* Sets up an actor from its spawn record and places it on the ground. */
void func_8010974C(HoverActor *work) {
    s32 scale[4];

    work->unkCC = D_80113F40[work->type];
    work->spawns = D_80113F6C[work->type];
    work->unkD4 = D_80113F98[work->type];
    work->flags |= 2;
    work->pos.x = (work->spawns[work->index].x - 0x40) << 9;
    work->pos.y = 0;
    work->pos.z = (work->spawns[work->index].z - 0x40) << 9;
    work->fpos.x = work->pos.x << 16;
    work->fpos.y = work->pos.y << 16;
    work->fpos.z = work->pos.z << 16;
    work->rot.x = 0;
    work->rot.y = (work->spawns[work->index].flags & 0x30) << 6;
    work->rot.z = 0;
    work->unkD8 = work->unkD9 = (work->spawns[work->index].flags & 0x30) >> 4;
    work->prevFpos = work->fpos;
    work->prevPos = work->pos;
    work->prevRot = work->rot;
    work->vel.x = 0;
    work->vel.y = 0;
    work->vel.z = 0;
    work->vel.pad = 0;
    work->range = work->spawns[work->index].range << 4;
    work->unkDB = 0;
    work->unk78 = 0;
    work->pos.y = func_8004920C(&work->pos);
    func_8010A418(work, 0x100);
    work->fpos.y = work->pos.y << 16;
    work->home = work->pos;
    RotMatrix(&work->rot, work->matrix);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(work->matrix, scale);
    work->kind = work->spawns[work->index].kind;
    work->colour = 0x808080;
    func_8002F9C4((s32)work, (s32)work + 3);
    work->unkE8 = 0;
    work->unkE6 = 0;
    work->sub = 0;
    work->state++;
}

extern void (*D_80113FD4[])(u8 *);
s32 func_8004920C();
M2C_UNK func_8010A418();

/* Runs the actor's step, snaps it to the ground and draws it. */
void func_801099DC(u8 *actor) {
    s32 scale[3];

    *(ActorVec16 *)(actor + 0x2C) = *(ActorVec16 *)(actor + 0x14);
    *(ActorVec32 *)(actor + 0x34) = *(ActorVec32 *)(actor + 0x1C);
    *(ActorVec16 *)(actor + 0x5C) = *(ActorVec16 *)(actor + 0x54);
    *(s16 *)(actor + 0x58) = 0;
    *(s16 *)(actor + 0x54) = 0;
    D_80113FD4[actor[9]](actor);
    *(s16 *)(actor + 0x16) = func_8004920C(actor + 0x14);
    func_8010A418(actor, 0x100);
    *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
    *(ActorVec16 *)(actor + 0xAC) = *(ActorVec16 *)(actor + 0x14);
    RotMatrixYXZ(actor + 0x54, actor + 0x8C);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(actor + 0x8C, scale);
    func_80051B68((UpdateActor *)actor, 1, -1, 0x01000008);
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80109B1C);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80109B3C);
M2C_UNK func_8010A54C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80109B44(void *arg0) {
    func_8010A54C();
    M2C_FIELD(arg0, u8 *, 9) = (u8) (M2C_FIELD(arg0, u8 *, 9) + 1);
}

s32 func_80109DF4(void *);
M2C_UNK func_80109FBC(void *);
M2C_UNK func_8010A148();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80109B7C(void *arg0) {
    func_8010A148();
    if ((func_80109DF4(arg0) << 0x10) == 0) {
        func_8002FEA4(arg0, (s32) M2C_FIELD(arg0, s16 *, 0x44), 0, 0);
        return;
    }
    M2C_FIELD(arg0, s8 *, 9) = 2;
    M2C_FIELD(arg0, u16 *, 0xDE) = (u16) (M2C_FIELD(arg0, u16 *, 0xDE) + ((s32) (M2C_FIELD(arg0, s16 *, 0x44) * 3) >> 5));
    func_80109FBC(arg0);
}

#include "stage_grid_step.h"

/* Advances the actor along its grid path, snapping to the next cell past 0x400. */
void func_80109BF8(u8 *actor) {
    GridStep *step = (GridStep *)(actor + 0xCC);
    s32 angle;
    s8 dir;

    func_8010A148(actor);
    step->limit = 0x7FFF;
    step->distance += (*(s16 *)(actor + 0x44) * 3) >> 5;
    if ((s16)step->distance > 0x400) {
        step->distance -= 0x400;
        if (step->data[step->index * 8 + 2] & 0x10) {
            dir = -1;
            angle = (step->heading << 10) + 0xC00;
        } else {
            dir = 1;
            angle = (step->heading << 10) + 0x400;
        }
        *(s16 *)(actor + 0x56) = angle & 0xFFF;
        *(s16 *)(actor + 0x14) = step->x;
        *(s16 *)(actor + 0x18) = step->z;
        if (step->heading == 0) {
            *(s16 *)(actor + 0x14) -= dir * step->distance;
            *(s16 *)(actor + 0x18) -= 0x200;
        } else if (step->heading == 1) {
            *(s16 *)(actor + 0x14) -= 0x200;
            *(s16 *)(actor + 0x18) += dir * step->distance;
        } else if (step->heading == 2) {
            *(s16 *)(actor + 0x14) += dir * step->distance;
            *(s16 *)(actor + 0x18) += 0x200;
        } else {
            *(s16 *)(actor + 0x14) += 0x200;
            *(s16 *)(actor + 0x18) -= dir * step->distance;
        }
        *(s32 *)(actor + 0x1C) = *(s16 *)(actor + 0x14) << 16;
        *(s32 *)(actor + 0x24) = *(s16 *)(actor + 0x18) << 16;
        func_8010A54C(actor);
        step->distance = 0;
        step->flags &= 0xFE;
        actor[9] = 1;
    } else {
        func_80109FBC(actor);
    }
}

#include "stage_tile_step.h"

/* Checks the actor's tile against the next path step and sets up the turn. */
s32 func_80109DF4(void *arg0) {
    u8 *work = arg0;
    TileStepPart *part = (TileStepPart *)(work + 0xCC);
    u8 dir;
    u8 flip;
    s16 z;
    s16 x;
    s32 tileX;
    u16 base;
    s32 add;
    s32 result;

    if ((work[0xDB] & 0xE0) == 0x40) {
        func_8010A54C(work);
        work[0xDB] &= 0xBF;
        return 0;
    }
    result = 0;
    dir = *(s16 *)(work + 0x56) >> 10;
    tileX = *(s16 *)(work + 0x14) >> 9;
    x = tileX + 0x40;
    part->dir = dir;
    z = (*(s16 *)(work + 0x18) >> 9) + 0x40;
    if (dir == 0) {
        z++;
    } else if (dir == 1) {
        x++;
    }
    if (x == part->table[part->step].x && z == part->table[part->step].z) {
        flip = (part->table[part->step].flags & 0x10) >> 4;
        part->offset = (*(u16 *)(work + 0x14) & 0x1FF) + (*(u16 *)(work + 0x18) & 0x1FF);
        if (part->dir < 2) {
            part->offset = 0x200 - part->offset;
        }
        part->x = x - 0x40;
        part->z = z - 0x40;
        if (part->dir & 1) {
            base = z - 0x41;
            part->z = base + (((((part->dir >> 1) & 1) + flip + 1) & 1) << 1);
        } else {
            add = ((((part->dir >> 1) & 1) + flip) & 1);
            base = part->x - 1;
            part->x = base + add * 2;
        }
        part->x <<= 9;
        part->z <<= 9;
        if (flip) {
            part->nextDir = (part->dir + 3) & 3;
        } else {
            part->nextDir = (part->dir + 1) & 3;
        }
        result = 1;
    }
    return result;
}

/* Moves the actor along its heading, mirrored by an animation flag, then sets its facing. */
M2C_UNK func_80109FBC(void *arg)
{
#define actor ((u8 *)arg)
    s8 dir;
    s32 side;
    s32 forward;
    s32 sine;
    u8 *part;

    dir = 1;
    part = actor + 0xCC;
    if ((*(u8 **)(actor + 0xCC))[actor[0xDA] * 8 + 2] & 0x10) {
        dir = -1;
    }
    side = rcos(*(s16 *)(actor + 0xDE)) << 13;
    sine = rsin(*(s16 *)(actor + 0xDE));
    *(s32 *)(actor + 0x1C) = *(s16 *)(actor + 0xE2) << 16;
    *(volatile s32 *)(actor + 0x24) = *(s16 *)(actor + 0xE4) << 16;
    forward = sine << 13;
    if (actor[0xD8] == 0) {
        *(s32 *)(actor + 0x24) -= forward;
        *(s32 *)(actor + 0x1C) += dir * side;
    } else if (actor[0xD8] == 1) {
        *(s32 *)(actor + 0x1C) -= forward;
        *(s32 *)(actor + 0x24) -= dir * side;
    } else if (actor[0xD8] == 2) {
        *(s32 *)(actor + 0x24) += forward;
        *(s32 *)(actor + 0x1C) -= dir * side;
    } else {
        *(s32 *)(actor + 0x1C) += forward;
        *(s32 *)(actor + 0x24) += dir * side;
    }
    func_80030150(actor + 0x1C, actor + 0x14);
    *(s16 *)(actor + 0x56) = (part[0xC] << 10) + dir * *(u16 *)(part + 0x12);
#undef actor
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010A148);
/* Turns an actor by the height difference of the ground at two points around it. */
M2C_UNK func_8010A418(void *arg0, s32 reach) {
#define actor ((u8 *)arg0)
    s16 pos[3];
    s16 flags;
    s16 front;
    s16 back;
    s32 speed;

    if ((s16)reach != 0) {
        flags = *(s16 *)(actor + 0x56) >> 10;
        pos[0] = *(u16 *)(actor + 0x14);
        pos[1] = *(u16 *)(actor + 0x16) - 0x80;
        pos[2] = *(u16 *)(actor + 0x18);
        if (flags & 1) {
            pos[0] -= (s16)reach >> 1;
            front = func_8004920C(pos);
            pos[0] += reach;
            back = func_8004920C(pos);
        } else {
            pos[2] -= (s16)reach >> 1;
            front = func_8004920C(pos);
            pos[2] += reach;
            back = func_8004920C(pos);
        }
        *(u16 *)(actor + 0x54) += ((flags & 2) - 1) * (back - front) * 3;
        speed = *(s16 *)(actor + 0x4C);
        if (speed > 0) {
            *(u16 *)(actor + 0x54) -= speed >> 1;
        } else {
            *(u16 *)(actor + 0x54) -= speed << 1;
        }
    }
#undef actor
}

#include "stage_pick_1218a4.h"
extern Len1218A4 D_80113B8C[];

/* Advances the current move of the actor, or picks the next one at random. */
M2C_UNK func_8010A54C(u8 *actor) {
    Set1218A4 *set = (Set1218A4 *)(actor + 0xCC);
    Step1218A4 *step = (Step1218A4 *)(*(s8 *)(actor + 0xD) * 8 + *(s32 *)(actor + 0xD0));
    u8 move;
    s16 i;
    s32 chance;
    s32 roll;

    if (step->b4 == 6) {
        if (actor[9] == 0) {
            *(s16 *)(actor + 0xE6) = step->b5;
        }
        actor[0xDA] = (*(u8 **)(actor + 0xD4))[*(s16 *)(actor + 0xE6)];
        *(s16 *)(actor + 0xE6) = (*(s16 *)(actor + 0xE6) + 1) % D_80113B8C[*(s8 *)(actor + 0xC)].count;
    } else {
        for (i = 0; i < 4; i++) {
            if (actor[9] == 0) {
                move = ((Seq1218A4 *)set->steps)[*(s8 *)(actor + 0xD)].next[i];
                if (i == 2) {
                    break;
                }
            } else {
                move = ((Move1218A4 *)set->moves)[set->move].next[i];
                if (i == 3) {
                    break;
                }
            }
            roll = rand() >> (i * 4);
            chance = set->moves[move].b2 & 0xF;
            if ((roll & 0xF) < chance) {
                break;
            }
            if (chance == 0) {
                break;
            }
        }
        set->move = move;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010A6F0);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010A7E4);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010A8E8);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010A8F0);

void func_8010A910(u8 *work) {
    D_80113FF8[work[0x3]](work);
}

/* Save the pose, run the routine, rebuild the scale matrix, copy the position and apply flags. */
extern void (*D_80114000[])();
void RotMatrixYXZ(void *, void *);
void ScaleMatrix(void *, s32 *);

void func_8010A94C(u8 *actor) {
    s32 scale[3];

    *(ActorVec16 *)(actor + 0x2C) = *(ActorVec16 *)(actor + 0x14);
    *(ActorVec32 *)(actor + 0x34) = *(ActorVec32 *)(actor + 0x1C);
    *(ActorVec16 *)(actor + 0x5C) = *(ActorVec16 *)(actor + 0x54);
    D_80114000[actor[8]](actor);
    RotMatrixYXZ(actor + 0x54, actor + 0x8C);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(actor + 0x8C, scale);
    *(ActorVec16 *)(actor + 0xAC) = *(ActorVec16 *)(actor + 0x14);
    if (actor[0] & 1) {
        func_80051B68(actor, 1, -1, 0x01000008);
    }
    if (actor[0] & 2) {
        func_8002C8CC(actor, 0x104, 0x200, 1);
    }
}

extern u8 D_801140A8[];
extern u8 D_801140B4[];
void func_8010ABAC(void *);

typedef struct { u8 b[8]; } Bytes8_80110D70;

static inline void StartFade_80110D70(u8 *p) {
    *(s16 *)(p + 0x6E) = 0x400;
    *(void **)(p + 0x78) = D_801140A8;
    *(void **)(p + 0x10) = D_801140B4;
    p[8] = 1;
    p[9] = 0;
    *(s32 *)(p + 0xB4) = 0x808080;
    p[0xEE] = 0xF;
    p[0xEF] = 0;
    p[0xF0] = 0;
    p[0xF1] = 0;
    p[0xF2] = 0;
    func_8010ABAC(p);
}

/* Resets the actor's motion, builds its scaled matrix and starts the fade. */
void func_8010AA94(u8 *actor) {
    s32 scale[4];

    *(Bytes8_80110D70 *)(actor + 0xAC) = *(Bytes8_80110D70 *)(actor + 0x14);
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x56) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x44) = 0;
    *(s32 *)(actor + 0x48) = 0;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x70) = 0;
    *(s32 *)(actor + 0x74) = 0;
    *(s16 *)(actor + 0x4C) = 2;
    func_8002F9C4((s32)actor, 0);
    actor[0xEC] = 1;
    *(s16 *)(actor + 0xEA) = 0x140;
    RotMatrixYXZ(actor + 0x54, actor + 0x8C);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(actor + 0x8C, scale);
    StartFade_80110D70(actor);
}

#include "stage_player_hold.h"

extern s16 D_800B521E;
extern u16 D_800B5260;
extern void (*D_80114010[])();
extern u8 D_801140A4[];

/* Runs the current routine of the actor, then its messages: a warning when the
   player's life is under half, a hint each time the player's flag byte goes
   negative, and the parting message when the player lets go of the actor. */
void func_8010ABAC(void *arg) {
    u8 *actor = arg;
    u8 *work = actor + 0xCC;
    PlayerHold *player = (PlayerHold *)&Player_work;
    u8 hint;

    if (*(s8 *)(actor + 0xC) != 0) {
        return;
    }
    func_8010B7E0(actor);
    D_80114010[actor[9]](actor);
    if (actor[0xF0] == 0 && D_800B521E < (s16)D_800B5260 / 2 && !(*(s32 *)&Moji_flag & 0x08000000)) {
        MojiTaskExec2(0, 0x15);
        actor[0xF0] = 1;
    }
    if (work[0x25] != 0 && player->flags71 >= 0) {
        work[0x25] = 0;
    }
    if (player->flags71 < 0 && work[0x25] == 0 && !(*(s32 *)&Moji_flag & 0x08000000)) {
        MojiTaskExec2(0, D_801140A4[work[0x26]]);
        hint = work[0x26];
        work[0x25] = 1;
        if (hint != 2) {
            work[0x26] = hint + 1;
        }
    }
    if (player->held == actor) {
        player->held = 0;
        if (!(*(s32 *)&Moji_flag & 0x08000000)) {
            player->flagsBD |= 0x40;
            func_80042238(player);
            MojiTaskExec2(0, 0x13);
            actor[8] = 3;
            actor[9] = 0;
        }
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010AD74);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010AD94);

extern PathPoint D_80114034[];

s32 func_800302E4(PathPoint *from, PathPoint *to);

/* Faces the next path point and stores the length of the segment to it. */
void func_8010AEC8(PathActor *actor) {
    actor->angle = func_80031198(&actor->pos, &D_80114034[actor->pathIndex]) & 0xFFF;
    actor->step = 1;
    actor->remaining = actor->distance =
        func_800302E4(&D_80114034[actor->pathIndex - 1], &D_80114034[actor->pathIndex]);
}

void func_8010B774(void *);
/* Fly along the path; at each point choose the next heading. */
void func_8010AF40(u8 *actor) {
    s16 speed;
    s32 dist;
    s32 angle;
    s32 diff;

    speed = M2C_FIELD(actor, s16 *, 0x44);
    if (speed != M2C_FIELD(actor, s16 *, 0xEA)) {
        M2C_FIELD(actor, s16 *, 0x44) = speed + M2C_FIELD(actor, u16 *, 0x4C);
    }
    ((void (*)(void *, s32, s32, s32)) func_8002FEA4)(actor, M2C_FIELD(actor, s16 *, 0x44), 0, 0);
    ((void (*)(void *)) func_8010B774)(actor);
    M2C_FIELD(actor, s32 *, 0xE0) = M2C_FIELD(actor, s32 *, 0xDC);
    dist = ((s32 (*)(void *, void *)) func_800302E4)((void *) (actor + 0x14), ((u8 *) D_80114034 + M2C_FIELD(actor, u8 *, 0xEC) * 8));
    M2C_FIELD(actor, s32 *, 0xDC) = dist;
    if (M2C_FIELD(actor, s32 *, 0xE0) < dist) {
        if (++M2C_FIELD(actor, u8 *, 0xEC) == 0xD) {
            M2C_FIELD(actor, u8 *, 9) = 3;
            M2C_FIELD(actor, u16 *, 0x4C) = 0x200;
            ((void (*)(s32, void *)) Sound_call2)(0x180, (s16 *) (actor + 0x14));
        } else {
            M2C_FIELD(actor, u8 *, 9) = 2;
            angle = ((s32 (*)(void *, void *)) func_80031198)((s16 *) (actor + 0x14), ((u8 *) D_80114034 + M2C_FIELD(actor, u8 *, 0xEC) * 8)) & 0xFFF;
            M2C_FIELD(actor, s16 *, 0xE4) = angle;
            diff = __builtin_abs(M2C_FIELD(actor, s16 *, 0x56) - angle) & 0xFFF;
            M2C_FIELD(actor, s16 *, 0xE6) = diff;
            if (diff >= 0x800) {
                M2C_FIELD(actor, s16 *, 0xE6) = 0x1000 - diff;
            }
            M2C_FIELD(actor, s16 *, 0xE8) = M2C_FIELD(actor, s16 *, 0xE6) / 2;
        }
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010B0A0);
RODATA_FILE(03);
extern u8 D_800C1B89, D_800C1B8A;
void func_8001D648(s32);

/* A point of the path. The table starts one point before the path itself. */
typedef struct {
    s16 x, y, z, pad;
} PathPoint_80123A20;
extern PathPoint_80123A20 D_8011402C[];

/* The part of the actor that follows the scripted path, at actor + 0xCC. */
typedef struct {
    u8 pad0[0x10];
    s32 distance, remaining;
    u8 pad18[0x20 - 0x18];
    u8 pathIndex;
    s8 wait;
    u8 blocked; /* one bit for each place on the path where it has to wait */
    u8 warned;
} PathScript_80123A20;

typedef struct {
    u8 pad0[3];
    u8 x3;
    u8 pad4[4];
    u8 routine, step, stage;
    u8 padB[0x14 - 0xB];
    PathPoint_80123A20 pos;
    u8 pad1C[0x44 - 0x1C];
    s16 speed;
    u8 pad46[0x4C - 0x46];
    s16 slowdown;
    u8 pad4E[0xCC - 0x4E];
    PathScript_80123A20 script;
} ScriptedActor_80123A20;

#define TALKING_80123A20 (*(s32 *)&Moji_flag & 0x08000000)

/* Waits at a path point while its bit is set, sounding the horn once, and
   moves on to the next point as soon as it is clear. */
#define WAIT_WHILE_BLOCKED_80123A20(bit) \
    if (!(script->blocked & (bit))) { \
        actor->stage++; \
    } else { \
        if (script->warned == 0) { \
            Sound_call2(0x17D, (void *)&actor->pos); \
            script->warned = 1; \
        } \
        actor->speed = 0; \
    } \
    if (actor->stage != 0) { \
        actor->step = 0; \
        if (actor->speed == 0) { \
            Sound_call2(0x17C, (void *)&actor->pos); \
        } \
        script->warned = 0; \
        func_8010AEC8((void *)actor); \
        actor->stage = 0

/* Drives an actor along its scripted path: `pathIndex` is the point it is
   heading for and `stage` counts the steps taken at that point. At some points
   it talks first, at some it waits while the way is blocked, and at the last
   one it slows to a stop and hands over to the next routine.
   The three waits are the same statements written out three times, as the
   original has them: the compiler folds the first two together by itself, and
   it can not fold the third, which has one more call at the end. */
void func_8010B248(ScriptedActor_80123A20 *actor) {
    PathScript_80123A20 *script = &actor->script;

    switch (actor->script.pathIndex) {
    case 2:
        if (actor->stage == 0) {
            if (!TALKING_80123A20) {
                MojiTaskExec2(0, 0x17);
                actor->speed = 0;
                actor->stage++;
            }
        } else if (actor->stage == 1) {
            if (!(script->blocked & 1) && !TALKING_80123A20) {
                actor->stage++;
                func_8001D648(0x140006);
            }
        } else if (actor->stage == 2) {
            MojiTaskExec2(0, 0x16);
            actor->stage++;
        } else if (actor->stage == 3) {
            if (!TALKING_80123A20) {
                actor->step = 0;
                Sound_call2(0x17C, (void *)&actor->pos);
                actor->speed = 0;
                func_8010AEC8((void *)actor);
                actor->stage = 0;
            }
        }
        break;
    case 5:
        WAIT_WHILE_BLOCKED_80123A20(2);
        }
        break;
    case 7:
        WAIT_WHILE_BLOCKED_80123A20(4);
        }
        break;
    case 10:
        WAIT_WHILE_BLOCKED_80123A20(8);
            func_8001D648(0x140009);
        }
        break;
    case 12:
        if (actor->stage == 0) {
            if (script->warned == 0) {
                Sound_call2(0x17D, (void *)&actor->pos);
                script->warned = 1;
            }
            if (!TALKING_80123A20) {
                actor->stage++;
                MojiTaskExec2(0, 0x18);
                script->remaining = script->distance =
                    func_800302E4((void *)&D_8011402C[script->pathIndex], (void *)&D_8011402C[script->pathIndex + 2]);
                actor->speed = 0;
            }
        } else if (actor->stage == 1) {
            if (!TALKING_80123A20) {
                actor->step = 4;
                Sound_call2(0x17B, (void *)&actor->pos);
                actor->stage++;
            }
        } else if (script->wait != 0) {
            script->wait--;
        } else {
            actor->step = 1;
            actor->slowdown = 0xF;
            Sound_call2(0x17E, (void *)&actor->pos);
            actor->stage = 0;
        }
        break;
    case 13:
        if (actor->speed > 0) {
            func_8002FEA4((void *)actor, actor->speed, 0, 0);
            actor->speed -= actor->slowdown;
        } else {
            actor->x3 = 1;
            actor->speed = 0;
            actor->routine = 0;
            actor->step = 0;
            actor->stage = 0;
            D_800C1B89 = 0xC;
            D_800C1B8A = 0;
        }
        break;
    default:
        actor->step = 0;
        func_8010AEC8((void *)actor);
        break;
    }
}

s32 func_8002FFC4(void *, void *, s32, s16, s32, s32);
extern u8 D_8011403C[][8];

/* Speed up along the path and move on when the next point is close. */
void func_8010B654(u8 *work) {
    u8 *st = work + 0xCC;
    u8 *pos;

    if (M2C_FIELD(work, s16 *, 0x44) != 0x140) {
        M2C_FIELD(work, s16 *, 0x44) += M2C_FIELD(work, u16 *, 0x4C);
    }
    if (M2C_FIELD(work, s16 *, 0x56) != 0x800) {
        M2C_FIELD(work, s16 *, 0x56) -= 0xA;
        if (M2C_FIELD(work, s16 *, 0x56) < 0x800) {
            M2C_FIELD(work, s16 *, 0x56) = 0x800;
        }
    }
    pos = work + 0x14;
    func_8002FFC4(pos, work + 0x1C, M2C_FIELD(work, s16 *, 0x56) + 0x800, M2C_FIELD(work, s16 *, 0x44), 0, 0);
    func_8010B774((void *)work);
    M2C_FIELD(st, s32 *, 0x10) = func_800302E4((void *)pos, (void *)D_8011403C[st[0x20]]);
    if (M2C_FIELD(st, s32 *, 0x10) < 0x25D) {
        M2C_FIELD(st, s32 *, 0x14) = M2C_FIELD(st, s32 *, 0x10) = func_800302E4((void *)pos, (void *)D_8011403C[st[0x20] - 1]);
        work[9] = 3;
        st[0x21] = 0x3C;
        M2C_FIELD(st, s16 *, 0x1E) = 0x400;
        M2C_FIELD(work, s16 *, 0x44) = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010B774);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010B7E0(void *arg0) {
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0xCC), u8 *, 2) != 0x33) {
        M2C_FIELD(arg0, u8 *, 0xEE) = (u8) (M2C_FIELD(arg0, u8 *, 0xEE) & 0xFE);
    }
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0xD0), u8 *, 2) != 0x33) {
        M2C_FIELD(arg0, u8 *, 0xEE) = (u8) (M2C_FIELD(arg0, u8 *, 0xEE) & 0xFD);
    }
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0xD4), u8 *, 2) != 0x33) {
        M2C_FIELD(arg0, u8 *, 0xEE) = (u8) (M2C_FIELD(arg0, u8 *, 0xEE) & 0xFB);
    }
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0xD8), u8 *, 2) != 0x33) {
        M2C_FIELD(arg0, u8 *, 0xEE) = (u8) (M2C_FIELD(arg0, u8 *, 0xEE) & 0xF7);
    }
}

/* Save the pose, run the routine, rebuild the scale matrix, copy the position and apply flags. */
extern void (*D_80114024[])();

void func_8010B888(u8 *actor) {
    s32 scale[3];

    *(ActorVec16 *)(actor + 0x2C) = *(ActorVec16 *)(actor + 0x14);
    *(ActorVec32 *)(actor + 0x34) = *(ActorVec32 *)(actor + 0x1C);
    *(ActorVec16 *)(actor + 0x5C) = *(ActorVec16 *)(actor + 0x54);
    D_80114024[actor[8]](actor);
    RotMatrixYXZ(actor + 0x54, actor + 0x8C);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix(actor + 0x8C, scale);
    *(ActorVec16 *)(actor + 0xAC) = *(ActorVec16 *)(actor + 0x14);
    if (actor[0] & 1) {
        func_80051B68(actor, 1, -1, 0x20000008);
    }
    if (actor[0] & 2) {
        func_8002C8CC(actor, 0x104, 0x200, 1);
    }
}

typedef struct { u8 b[8]; } Bytes8_80111CAC;

/* Stops the actor where it is and picks its next routine. */
void func_8010B9D0(u8 *actor) {
    *(Bytes8_80111CAC *)(actor + 0xAC) = *(Bytes8_80111CAC *)(actor + 0x14);
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x44) = 0;
    *(s32 *)(actor + 0x48) = 0;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x70) = 0;
    *(s32 *)(actor + 0x74) = 0;
    actor[0] |= 6;
    func_8002F9C4((s32)actor, 0);
    *(void **)(actor + 0x78) = D_801140A8;
    *(void **)(actor + 0x10) = D_801140B4;
    if (*(s8 *)(actor + 0xD) != 0) {
        actor[8] = 3;
    } else {
        actor[8] = 1;
    }
    actor[0xA] = 0;
    *(s32 *)(actor + 0xB4) = 0x808080;
}

extern s16 D_800B5206;
extern u16 D_800C1B60;
extern u8 D_800C1B91;

/* Notices the player addressing this actor from in front. In area 0x1B it
 * opens message 0xD2 first and reports once the reply is in; anywhere else it
 * reports at once. */
void func_8010BA88(NpcActor *actor) {
    s32 flag;
    s32 diff;

    if (*(s8 *)&D_800C1B60 == 0x1B) {
        if (actor->phase == 0) {
            if (D_800B5334 == actor) {
                D_800B5334 = NULL;
                diff = ((D_800B5206 & 0xFFF) - (*(u16 *)&actor->rot.y & 0xFFF) + 0x180) & 0xFFF;
                if (diff < 0x300 && !(*(u32 *)&Moji_flag & 0x08000000)) {
                    func_80063BC8(&Player_work, 0, 0, 0xD2);
                    actor->phase = 1;
                }
            }
        } else {
            flag = *(u32 *)&Moji_flag;
            if (!(flag & 0x08000000)) {
                if ((flag & 0xFF) == 0) {
                    D_800C1B91 = 1;
                    actor->phase = 0;
                } else if ((flag & 0xFF) == 1) {
                    actor->phase = 0;
                }
            }
        }
    } else {
        if (D_800B5334 == actor) {
            D_800B5334 = NULL;
            diff = ((D_800B5206 & 0xFFF) - (*(u16 *)&actor->rot.y & 0xFFF) + 0x180) & 0xFFF;
            if (diff < 0x300) {
                D_800C1B91 = 1;
            }
        }
    }
}

/* Wait for the player to touch this actor, then show its message. */
void func_8010BBE0(u8 *actor) {
    u8 *player = (u8 *) &Player_work;

    switch (actor[0xA]) {
    case 0:
        actor[0xA]++;
        M2C_FIELD(actor, s32 *, 0x44) = 0;
        M2C_FIELD(actor, s32 *, 0x48) = 0;
    case 1:
        if (M2C_FIELD(player, u8 **, 0x184) == actor) {
            func_80063BC8(actor + 0x14, 0, 0, M2C_FIELD(actor, s8 *, 0xC));
            actor[0xA]++;
        }
        break;
    case 2:
        if (D_800987B0[0] == 0) {
            actor[0xA] = 1;
        }
        break;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010BC9C);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010BCBC);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010BD3C);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010BDC0);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010BECC);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010C0E4);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010C268);
extern s32 (*D_801140C0[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010C37C(void *arg0) {
    if (D_800C4C4C == 0xB) {
        func_800318D8(arg0);
        return;
    }
    D_801140C0[M2C_FIELD(arg0, u8 *, 8)]();
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010C3D8);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010C4AC);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010C544);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010C670);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010C784);
s32 func_80036294(u8);
extern s32 (*D_801140F4[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010CB24(void *arg0) {
    D_801140F4[M2C_FIELD(arg0, u8 *, 8)](arg0, func_80036294(M2C_FIELD(arg0, u8 *, 0xF)));
}

void func_8010CB78(u8 *work) {
    D_801140FC[work[0x8]](work);
}

void RotMatrixY(s32, void *);
s32 *func_8002D22C(s32, s32);
#define PRIM M2C_FIELD(actor, s32 **, 0x44)
/* Allocate the glow sprite and pick its corner colours by variant. */
void func_8010CBB4(u8 *actor) {
    s32 *prim;

    M2C_FIELD(actor, u8 *, 0) |= 6;
    func_8002F9C4((s32) actor, (s32) (actor + 3));
    M2C_FIELD(actor, s32 *, 0x18) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x1C) = 0;
    M2C_FIELD(actor, s32 *, 0x20) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x24) = 0;
    M2C_FIELD(actor, s32 *, 0x28) = 0x1000;
    RotMatrixY(M2C_FIELD(actor, s8 *, 0xC) << 0xA, actor + 0x18);
    M2C_FIELD(actor, s32 *, 0x40) = 0x808080;
    M2C_FIELD(actor, u8 *, 8)++;
    prim = func_8002D22C(M2C_FIELD(actor, s32 *, 0x14), 0x10000);
    PRIM = prim;
    switch (M2C_FIELD(actor, u8 *, 3)) {
    case 0:
        *prim = 0xB7D0B7E7;
        PRIM[1] = 0xA0D0A0E7;
        PRIM[3] = 0xA0FFA0E8;
        PRIM[4] = 0xB7FFB7E8;
        PRIM[6] = 0xCFD0CFE7;
        PRIM[7] = 0xB8D0B8E7;
        PRIM[9] = 0xB8FFB8E8;
        PRIM[10] = 0xCFFFCFE8;
        break;
    case 1:
        *prim = 0xE7D0E7E7;
        PRIM[1] = 0xD0D0D0E7;
        PRIM[3] = 0xD0FFD0E8;
        PRIM[4] = 0xE7FFE7E8;
        PRIM[6] = 0xFFD0FFE7;
        PRIM[7] = 0xE8D0E8E7;
        PRIM[9] = 0xE8FFE8E8;
        PRIM[10] = 0xFFFFFFE8;
        break;
    case 2:
        *prim = 0xA7A0A7B7;
        PRIM[1] = 0x90A090B7;
        PRIM[3] = 0x90CF90B8;
        PRIM[4] = 0xA7CFA7B8;
        PRIM[6] = 0xBFA0BFB7;
        PRIM[7] = 0xA8A0A8B7;
        PRIM[9] = 0xA8CFA8B8;
        PRIM[10] = 0xBFCFBFB8;
        break;
    case 3:
        *prim = 0x87D087E7;
        PRIM[1] = 0x70D070E7;
        PRIM[3] = 0x70FF70E8;
        PRIM[4] = 0x87FF87E8;
        PRIM[6] = 0x9FD09FE7;
        PRIM[7] = 0x88D088E7;
        PRIM[9] = 0x88FF88E8;
        PRIM[10] = 0x9FFF9FE8;
        break;
    }
}

s32 Sce_flag_test(M2C_UNK);
s32 func_80048C60(M2C_UNK *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010CE6C(void *arg0) {
    s32 temp_s0;

    temp_s0 = func_80048C60(arg0 + 0x38);
    if ((temp_s0 == func_80048C60(&D_800B51C4)) && (Sce_flag_test(0x7B1) != 0)) {
        M2C_FIELD(arg0, s8 *, 0xB) = 0x18;
        M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
    }
}

extern u8 D_80114118[4][4];

/* Shrink the part along its depth and scroll its four texture quads. */
void func_8010CED8(u8 *work) {
    s32 unused[4];
    s32 i;
    u8 *prim;

    if (work[0xB] != 0) {
        work[0xB]--;
        M2C_FIELD(work, s32 *, 0x18) = 0x1000;
        M2C_FIELD(work, s32 *, 0x1C) = 0;
        M2C_FIELD(work, s32 *, 0x20) = 0x1000;
        M2C_FIELD(work, s32 *, 0x24) = 0;
        M2C_FIELD(work, s32 *, 0x28) = 0x1000;
        M2C_FIELD(work, s16 *, 0x20) = (work[0xB] << 0xC) / 24;
        RotMatrixY(M2C_FIELD(work, s8 *, 0xC) << 0xA, work + 0x18);
        for (i = 0; i < 4; i++) {
            prim = M2C_FIELD(work, u8 **, 0x44) + i * 0xC;
            prim[1] += D_80114118[i][0];
            prim[3] += D_80114118[i][1];
            prim[5] += D_80114118[i][2];
            prim[7] += D_80114118[i][3];
        }
    } else {
        work[8]++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010D000);
#include "stage_sink_effect.h"

extern u8 D_80114118[][4];

/* Grows the height matrix for 24 frames and scrolls the four primitives. */
void func_8010D06C(SinkEffect *fx) {
    s32 pad[4];
    s32 i;

    if (fx->count < 0x18) {
        fx->count++;
        fx->matrix[0] = 0x1000;
        fx->matrix[1] = 0;
        fx->matrix[2] = 0x1000;
        fx->matrix[3] = 0;
        fx->matrix[4] = 0x1000;
        *(s16 *)&fx->matrix[2] = (fx->count << 12) / 24;
        RotMatrixY(fx->dir << 10, fx->matrix);
        for (i = 0; i < 4; i++) {
            SinkPrim *p = &fx->prims[i];

            p->u0 -= D_80114118[i][0];
            p->v0 -= D_80114118[i][1];
            p->u1 -= D_80114118[i][2];
            p->v1 -= D_80114118[i][3];
        }
    } else {
        fx->mode = 1;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010D190);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010D198);
/* Runs the routine, then sends a copy of the vector at prevFixed.y (minus 80) to the effect helper. */
extern s32 (*D_80114128[])();

void func_8010D1A0(UpdateActor *arg0) {
    ActorVector tmp;

    func_80051B68(arg0, 7, 0, 0);
    D_80114128[arg0->routine](arg0);
    tmp = *(ActorVector *)&arg0->prevFixed.y;
    tmp.y -= 0x50;
    func_800341BC(&tmp, 0x64, 0, 0x8000, arg0->x1, arg0->pad48, 0x04000000, 0, 0x80);
    *(s32 *)arg0->pad48 = 0;
}

extern u16 D_800C1B60;
extern u8 D_80114144[];
/* Set up the object and apply the saved state of its story flags. */
void func_8010D260(u8 *actor) {
    s32 unused[4];
    s8 index;

    actor[0] |= 6;
    func_8002F9C4((s32) actor, (s32) (actor + 3));
    *(s32 *) (actor + 0x18) = 0x1000;
    *(s32 *) (actor + 0x1C) = 0;
    *(s32 *) (actor + 0x20) = 0x1000;
    *(s32 *) (actor + 0x24) = 0;
    *(s32 *) (actor + 0x28) = 0x1000;
    *(s32 *) (actor + 0x2C) = 0;
    *(s32 *) (actor + 0x30) = 0;
    *(s32 *) (actor + 0x34) = 0;
    RotMatrixY((actor[3] & 3) << 0xA, actor + 0x18);
    *(s32 *) (actor + 0x40) = 0x808080;
    *(u8 **) (actor + 0x10) = D_80114144;
    *(s32 *) (actor + 0x48) = 0;
    *(s32 *) (actor + 0x4C) = 0;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xC] = 0;
    actor[0xF] = 0x28;
    actor[8]++;
    if (D_800C1B60 == 0x105) {
        index = *(s8 *) (actor + 0xD);
        if (Sce_flag_test(index * 4 + 0x681) != 0) {
            func_80031A4C(actor);
        } else if (Sce_flag_test(index * 4 + 0x682) != 0) {
            actor[0xC] |= 2;
            actor[3] += 4;
            func_8002F9C4((s32) actor, (s32) (actor + 3));
        } else if (Sce_flag_test(index * 4 + 0x683) != 0) {
            actor[0xC] |= 1;
        }
    }
}

s32 func_8010DED4(void *);

/* Advance the state when the player is near, or when hit. */
void func_8010D3BC(u8 *work) {
    if (func_8010DE88(work, &Player_work) & 0xFF) {
        if (func_8010DED4(work) != 0) {
            work[8]++;
        }
        if (M2C_FIELD(work, s32 *, 0x48) & 0x20000000) {
            work[8]++;
            work[9] = 3;
            work[0xA] = 0;
        }
    }
    if (M2C_FIELD(work, s32 *, 0x48) < 0) {
        work[0xC] |= 8;
        work[9] = 3;
        work[0xA] = 0x1E;
        work[8]++;
    }
}

void func_8010D474(u8 *work) {
    D_80114134[work[0x9]](work);
}

extern s32 D_8008CACC[];
void MojiTaskExec(s32, s32, s32);
void MojiTaskKill(void);

/* Shows a message and releases the player when it closes or the player is hit. */
void func_8010D4B0(u8 *actor) {
    u8 *player = (u8 *)&Player_work;
    u8 step = actor[0xA];

    switch (step) {
    case 0:
        D_800B51B9 = 0x10;
        D_800B51BA = 0;
        actor[0xA]++;
        break;
    case 1:
        MojiTaskExec(0, D_8008CACC[actor[0xB]], -1);
        actor[0xA]++;
        break;
    case 2:
        if (!(*(u32 *)Moji_flag & 0x8000000)) {
            actor[0xA] = step + 1;
        }
        break;
    case 3:
        if (func_8003A13C() == 0) {
            D_800B5334 = 0;
            D_800B51B9 = 0;
            D_800B51BA = 0;
            actor[8] = 1;
            actor[9] = 0;
            actor[0xA] = 0;
        }
        break;
    }
    if ((u8)(player[9] - 0xB) < 2) {
        MojiTaskKill();
        *(s32 *)(player + 0x184) = 0;
        actor[8] = 1;
        actor[9] = 0;
        actor[0xA] = 0;
    }
}

RODATA_WORDS(D_801001D8, "0x02400300, 0x673A0180");
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010D600);
void func_80031A4C(void *);
void func_8010DF3C(void);
extern s32 D_8008CE00, D_8008CE04, D_8008CE0C, D_8008CE3C;
s32 func_8004324C(void *);
void func_80043340(s32, s32);
void func_8010DFE8(s32, s32);

typedef struct { s16 x, y, z, pad; } Vec16_801283B0;
typedef struct { s16 x, z; } Offset_801283B0;
extern Offset_801283B0 D_80114150[];

typedef struct {
    s8 active;
    u8 x1, kind, sub;
    u8 pad4[5];
    u8 x9;
    u8 padA[2];
    u8 xC, xD, xE, xF;
    u8 pad10[0x1C - 0x10];
    s16 x, y, z;
    u8 pad22[0x38 - 0x22];
    Vec16_801283B0 pos;
} Effect_801283B0;

typedef struct {
    u8 state, x1, x2, facing;
    u8 pad4[4];
    u8 routine, sub, stage, count, flags, who;
    s8 timer;
    u8 xF;
    u8 pad10[8];
    s32 matrix[8];
    Vec16_801283B0 pos;
    u8 pad40[4];
    Effect_801283B0 *effect;
} Actor_801283B0;

typedef struct {
    u8 pad0[9];
    u8 routine, stage;
    u8 padB[0xA7 - 0xB];
    s8 animEnd;
    u8 padA8[8];
    s16 xB0;
    u8 padB2[0xBD - 0xB2];
    u8 hold;
    u8 padBE[0x184 - 0xBE];
    s32 x184;
} Player_801283B0;

#define TALKING_801283B0 (*(s32 *)Moji_flag & 0x08000000)

/* A scripted scene between the player and a character, one step per stage.
   Stage 0 holds the player. Stage 1 picks one of two openings at random
   (stages 10 and 20), or goes to 30 when the scene was already played.
   10 to 17: a sound, two lines of text, the player's reaction, then on to 40.
   20 to 24: the character turns a quarter eight times, dropping an effect
   each time, says a line, then on to 40.
   30, 31: an effect is started above the character; wait for it to end.
   40, 41: let the player go and end the scene.
   After the switch: if the player was hit meanwhile (routines 0xB and 0xC)
   the text is closed and the scene ends at once.
   Every arm is written out in full, also where arms end alike. The compiler
   folds the alike ends together, and which copy it keeps gives the original's
   order of the code: writing a shared end once does not. */
void func_8010D908(Actor_801283B0 *actor) {
    Player_801283B0 *player = (Player_801283B0 *)&Player_work;
    Effect_801283B0 *effect;

    switch (actor->stage) {
    case 0:
        player->hold |= 0x40;
        if (func_8004324C(player) == 0) {
            player->routine = 0x10;
            player->stage = 0;
            actor->stage++;
        }
        break;
    case 1:
        if (actor->flags & 2) {
            actor->stage = 0x1E;
            break;
        }
        if (rand() & 1) {
            func_8010DFE8(actor->who, 1);
            actor->stage = 0x14;
            actor->flags |= 2;
            break;
        }
        actor->timer = 0x10;
        actor->stage = 0xA;
        break;
    case 10:
        if (actor->timer != 0) {
            actor->timer--;
            break;
        }
        Sound_call2(0x13E, (s16 *)&actor->pos);
        actor->timer = 0x10;
        actor->stage++;
        break;
    case 11:
        if (actor->timer != 0) {
            actor->timer--;
            break;
        }
        MojiTaskExec(0, D_8008CE00, -1);
        actor->stage++;
        break;
    case 12:
        if (!TALKING_801283B0) {
            player->routine = 0x14;
            player->stage = 0;
            MojiTaskExec(0, D_8008CE04, -1);
            Sound_call2(0x13F, (s16 *)&actor->pos);
            func_80043340(player->xB0, 0);
            actor->stage++;
        }
        break;
    case 13:
        if (player->animEnd < 0) {
            actor->stage++;
        }
        break;
    case 14:
        if (!TALKING_801283B0) {
            func_8001E3F0(0);
            actor->stage++;
        }
        break;
    case 15:
        if (!TALKING_801283B0) {
            MojiTaskExec(0, D_8008CE3C, -1);
            player->routine = 0x13;
            player->stage = 0;
            actor->stage++;
        }
        break;
    case 16:
        if (!TALKING_801283B0 && player->animEnd < 0) {
            player->routine = 0x10;
            player->stage = 0;
            actor->stage++;
        }
        break;
    case 17:
        if (!TALKING_801283B0 && player->animEnd < 0) {
            actor->stage = 0x28;
        }
        break;
    case 20:
        actor->facing += 4;
        func_8002F9C4((s32)actor, (s32)&actor->facing);
        actor->matrix[0] = 0x1000;
        actor->matrix[1] = 0;
        actor->matrix[2] = 0x1000;
        actor->matrix[3] = 0;
        actor->matrix[4] = 0x1000;
        actor->matrix[5] = 0;
        actor->matrix[6] = 0;
        actor->matrix[7] = 0;
        RotMatrixY((actor->facing & 3) << 10, actor->matrix);
        actor->count = 0;
        actor->stage++;
        Sound_call2(0xA4, (s16 *)&actor->pos);
        break;
    case 21:
        effect = (Effect_801283B0 *)func_80031618();
        if (effect == NULL) {
            break;
        }
        effect->active = 1;
        effect->kind = 0xB;
        effect->sub = 3;
        effect->xE = 0x14;
        effect->xC = 0;
        effect->xD = 0;
        effect->xF = 8;
        effect->x = actor->pos.x + D_80114150[actor->facing & 3].x;
        effect->y = actor->pos.y - 0xC8;
        effect->z = actor->pos.z;
        effect->x9 = 4;
        actor->timer = 2;
        actor->stage++;
        break;
    case 22:
        if (actor->timer != 0) {
            actor->timer--;
            break;
        }
        if (actor->count < 8) {
            actor->stage--;
            actor->count++;
            break;
        }
        actor->count = 0;
        actor->stage++;
        break;
    case 23:
        MojiTaskExec(0, D_8008CE0C, -1);
        actor->stage++;
        break;
    case 24:
        if (!TALKING_801283B0) {
            actor->stage = 0x28;
        }
        break;
    case 30:
        effect = (Effect_801283B0 *)func_80031618();
        if (effect == NULL) {
            break;
        }
        effect->active = 5;
        effect->kind = 0x80;
        effect->sub = 0x41;
        effect->pos = actor->pos;
        effect->pos.y = actor->pos.y - 0x64;
        actor->effect = effect;
        actor->state &= 0xFD;
        if (!(actor->flags & 8)) {
            func_8010DF3C();
        }
        func_8001E3F0(1);
        actor->flags |= 4;
        func_8010DFE8(actor->who, 0);
        actor->stage++;
        break;
    case 31:
        effect = actor->effect;
        if (effect->active == 0) {
            actor->stage = 0x28;
        }
        break;
    case 40:
        if (func_8003A13C() == 0) {
            if (!(actor->flags & 8)) {
                player->routine = 0x10;
                player->stage = 2;
                player->x184 = 0;
                player->hold &= 0xBF;
            }
            actor->stage++;
        }
        break;
    case 41:
        actor->routine = 1;
        actor->sub = 0;
        actor->stage = 0;
        if (actor->flags & 4) {
            func_80031A4C(actor);
        }
        break;
    }
    if (player->routine == 0xB || player->routine == 0xC) {
        MojiTaskKill();
        player->x184 = 0;
        player->hold &= 0xBF;
        actor->routine = 1;
        actor->sub = 0;
        actor->stage = 0;
        if (actor->flags & 4) {
            func_80031A4C(actor);
        }
    }
}
#undef TALKING_801283B0

s32 func_80031EF0(void *, s32, M2C_UNK, void *, s32, s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_8010DE88(void *arg0, void *arg1) {
    return func_80031EF0(arg0 + 0x38, ((M2C_FIELD(arg0, u8 *, 3) << 0xA) - 0x400) & 0xC00, 0x1FF, arg1 + 0x14, (s32) M2C_FIELD(arg1, s16 *, 0x56), 0x1FF) & 0xFF;
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010DED4);
/* Keep the pair of story flags in step. */
void func_8010DF3C(void) {
    if (Sce_flag_test(0x220) != 0 && Sce_flag_test(0x221) != 0) {
        Sce_flag_off(0x220);
        Sce_flag_off(0x221);
        ((void (*)(s32)) func_8001E390)(0x2E0);
    } else if (Sce_flag_test(0x220) == 0 && Sce_flag_test(0x221) != 0) {
        Sce_flag_on(0x220);
    } else if (Sce_flag_test(0x220) != 0 && Sce_flag_test(0x221) == 0) {
        Sce_flag_off(0x220);
        Sce_flag_on(0x221);
    } else {
        Sce_flag_on(0x220);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010DFE8);

void func_8010E028(u8 *work) {
    D_80114160[work[0x8]](work);
}

extern u8 D_80114184[];
/* Set up the model matrix, colour and data table. */
void func_8010E064(u8 *actor) {
    s32 unused[4];

    actor[0] |= 6;
    if (actor[3] == 0) {
        s32 param = M2C_FIELD(actor, s16 *, 0x3E);

        M2C_FIELD(actor, s16 *, 0x3E) = 0;
        M2C_FIELD(actor, s32 *, 0x44) = param;
    }
    func_8002F9C4((s32) actor, (s32) (actor + 3));
    M2C_FIELD(actor, s32 *, 0x18) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x1C) = 0;
    M2C_FIELD(actor, s32 *, 0x20) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x24) = 0;
    M2C_FIELD(actor, s32 *, 0x28) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x2C) = 0;
    M2C_FIELD(actor, s32 *, 0x30) = 0;
    M2C_FIELD(actor, s32 *, 0x34) = 0;
    RotMatrixY(M2C_FIELD(actor, s8 *, 0xF) << 6, actor + 0x18);
    M2C_FIELD(actor, s32 *, 0x40) = 0x808080;
    M2C_FIELD(actor, u8 **, 0x10) = D_80114184;
    M2C_FIELD(actor, s32 *, 0x48) = 0;
    M2C_FIELD(actor, s32 *, 0x4C) = 0;
    actor[8]++;
}

extern s32 (*D_8011416C[])();

/* Run the handler for this kind, then draw it a little above its position. */
void func_8010E114(u8 *work) {
    ActorVector pos;

    D_8011416C[work[3]]();
    if (work[3] != 2) {
        func_80051B68((void *)work, 7, 0, 0);
        pos = M2C_FIELD(work, ActorVector *, 0x38);
        pos.y -= 0x2D;
        func_800341BC(&pos, 0x28, 0, 0x8000, work[1], work + 0x48, 0x04000000, 0, 0x80);
        M2C_FIELD(work, s32 *, 0x48) = 0;
    }
}

u8 *func_80031618(void);
void func_80031A4C(void *);

/* Spawns an effect just above the actor, then removes the actor. */
void func_8010E1E4(u8 *actor) {
    u8 *effect = func_80031618();

    if (effect != NULL) {
        effect[0] = 5;
        effect[2] = 0x80;
        effect[3] = 0x41;
        M2C_FIELD(effect, ActorVector *, 0x38) = M2C_FIELD(actor, ActorVector *, 0x38);
        M2C_FIELD(effect, u16 *, 0x3A) = M2C_FIELD(actor, u16 *, 0x3A) - 0x28;
        func_80031A4C(actor);
    }
}

void func_8010E260(u8 *work) {
    D_80114178[work[0x9]](work);
}

void func_8010E6C4(void *arg0);
s32 func_8010EA20(void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E29C(void *arg0) {
    s32 temp_v1;

    if (D_800B5334 == arg0) {
        M2C_FIELD(arg0, s8 *, 9) = 1;
        M2C_FIELD(arg0, s8 *, 0xA) = 0;
        return;
    }
    temp_v1 = M2C_FIELD(arg0, s32 *, 0x48);
    if (temp_v1 & 0x20000000) {
        if (func_8010EA20(arg0) & 0xFF) {
            M2C_FIELD(arg0, s8 *, 9) = 2;
            return;
        }
        func_8010E6C4(arg0);
        Sound_call2(0x13D, arg0 + 0x38);
        return;
    }
    if (temp_v1 < 0) {
        M2C_FIELD(arg0, s8 *, 9) = 0;
        M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
    }
}

typedef struct {
    u8 flags;
    u8 pad1[7];
    u8 routine, step;
    u8 padA[2];
    s32 xC;
    u8 pad10[0x448 - 0x10];
    u8 x448;
} EventPlayer_801092F8;

/* Chest event: opens, hands out the contents, then releases the player. */
void func_8010E340(u8 *event) {
    u8 *player = (u8 *)&Player_work;
    u32 zenny;

    switch (event[0xA]) {
    case 0:
        if (func_80042238(player)) {
            ((EventPlayer_801092F8 *)&Player_work)->routine = 3;
            ((EventPlayer_801092F8 *)&Player_work)->step = 0;
            ((EventPlayer_801092F8 *)&Player_work)->x448 = 0x30;
            ((EventPlayer_801092F8 *)&Player_work)->xC = 0;
            event[0xA]++;
        }
        break;
    case 1:
        if ((u8)func_8010EA20(event)) {
            if (*(s8 *)(event + 0xD) == 0) {
                func_80063BC8(event + 0x38, 2, 0, *(s8 *)(event + 0xE));
            } else if (*(s8 *)(event + 0xD) != 1) {
                if (*(s8 *)(event + 0xD) & 0x80) {
                    zenny = (((*(s8 *)(event + 0xD) & 0x7F) << 8) | event[0xE]) * 10;
                    func_8005C150(0, 1, zenny / 10, 0);
                    Sce_flag_on(*(s8 *)(event + 0xC) + 0x400);
                } else if (*(s8 *)(event + 0xE) != -1) {
                    func_8005C150(0, 0, (u8)*(s8 *)(event + 0xE), 0);
                    Sce_flag_on(*(s8 *)(event + 0xC) + 0x400);
                } else {
                    func_8005C150(0, 2, 0, 0);
                }
            }
        } else {
            func_8005C150(0, 2, 0, 0);
        }
        event[0xA]++;
        break;
    case 2:
        if (!(*(u32 *)Moji_flag & 0x8000000)) {
            func_80042314(player);
            D_800B5334 = 0;
            player[0] |= 2;
            event[9] = 0;
            event[0xA] = 0;
        }
        break;
    }
}

extern s16 D_80114190[];
void func_8007BE08(s32, void *);

// A part that swings round by sixteen steps, with a sound at the start and a voice at the end.
void func_8010E520(FallingPart *part) {

    switch (part->xA) {
    case 0:
        if (M2C_FIELD(part, s8 *, 0xD) != 1) {
            Sound_call2(0x13C, (u8 *)part + 0x38);
        }
        M2C_FIELD(part, u8 *, 0xF) = (part->count + 0x10) & 0x3F;
        part->xA++;
        /* fall through */
    case 1:
        part->xA++;
        /* fall through */
    case 2:
        if (M2C_FIELD(part, s8 *, 0xF) != part->count) {
            part->matrix[0] = 0x1000;
            part->matrix[1] = 0;
            part->matrix[2] = 0x1000;
            part->matrix[3] = 0;
            part->matrix[4] = 0x1000;
            part->matrix[5] = 0;
            part->matrix[6] = 0;
            part->matrix[7] = 0;
            func_8007BE08((s16)((u16 *)D_80114190)[part->count & 7] >> 2, part->matrix);
            RotMatrixY(part->count << 6, part->matrix);
            part->count = (part->count + 1) & 0x3F;
        } else if (part->xA == 2) {
            part->xA++;
        }
        break;
    case 3:
        if (M2C_FIELD(part, s8 *, 0xD) == 1 && M2C_FIELD(part, s8 *, 0xE) != -1) {
            func_80063BC8((u8 *)part + 0x38, 2, 0, M2C_FIELD(part, s8 *, 0xE));
        }
        part->xA++;
        break;
    case 4:
        if (!(*(s32 *)Moji_flag & 0x08000000)) {
            part->step = 0;
            part->xA = 0;
            M2C_FIELD(part, s32 *, 0x48) = 0;
        }
        break;
    }
}

u8 *func_80031734(void);

/* Splits off a copy above the actor and re-initialises the actor's own model. */
void func_8010E6C4(void *arg0) {
    u8 *actor = arg0;
    u8 *copy = func_80031734();

    if (copy != NULL) {
        copy[0] = actor[0];
        copy[3] = 2;
        copy[2] = actor[2];
        M2C_FIELD(copy, ActorVector *, 0x38) = M2C_FIELD(actor, ActorVector *, 0x38);
        M2C_FIELD(copy, u16 *, 0x3A) = M2C_FIELD(actor, u16 *, 0x3A) - 0x50;
        copy[9] = 0;
        copy[0xB] = 0;
        M2C_FIELD(copy, u8 **, 0x44) = actor;
        func_8002F9C4((s32)copy, (s32)(copy + 3));
        actor[3] = 1;
        func_8002F9C4((s32)actor, (s32)(actor + 3));
        M2C_FIELD(actor, s32 *, 0x18) = 0x1000;
        M2C_FIELD(actor, s32 *, 0x1C) = 0;
        M2C_FIELD(actor, s32 *, 0x20) = 0x1000;
        M2C_FIELD(actor, s32 *, 0x24) = 0;
        M2C_FIELD(actor, s32 *, 0x28) = 0x1000;
        M2C_FIELD(actor, s32 *, 0x2C) = 0;
        M2C_FIELD(actor, s32 *, 0x30) = 0;
        M2C_FIELD(actor, s32 *, 0x34) = 0;
        RotMatrixY(((signed char *)actor)[0xF] << 6, actor + 0x18);
        actor[9] = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010E79C);

extern s16 D_80114190[];
void func_80031A4C(void *);
void func_8007BAC8(s32, void *);
void func_8007BE08(s32, void *);
void RotMatrixY(s32, void *);
void func_8010EAA8(FallingPart *);

/* Drop a part from above. While it falls it wobbles, and when it lands it
 * hands control back to its owner and goes away. */
void func_8010E828(FallingPart *part) {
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
            func_8010EAA8(owner);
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
            func_8007BE08(D_80114190[owner->count & 7], part->matrix);
            RotMatrixY(((s8 *)part)[0xF] << 6, part->matrix);
            owner->count++;
        }
        break;
    }
}

/* Tells whether the event's object may appear: its flag is set and it has not been taken. */
s32 func_8010EA20(void *arg0) {
    u32 kind = M2C_FIELD(arg0, u32 *, 0xC) & 0xFFFF00;
    s32 flag = M2C_FIELD(arg0, s32 *, 0x44);

    if (kind == 0x100100) {
        goto none;
    }
    if (flag != 0) {
        if (Sce_flag_test(flag) == 0) {
            goto none;
        }
    }
    if (Sce_flag_test(((signed char *)arg0)[0xC] + 0x400) != 0) {
        goto none;
    }
    if (((signed char *)arg0)[0xE] != -1) {
        return 1;
    }
none:
    return 0;
}

u8 *func_80031418(void);

/* Drops three pieces around the broken object. */
void func_8010EAA8(FallingPart *arg0) {
    u8 *source = (u8 *)arg0;
    u8 *piece;
    u8 i;

    for (i = 0; i < 3; i++) {
        piece = func_80031418();
        if (piece != NULL) {
            piece[0] = 1;
            piece[2] = 0x10;
            piece[4] = 1;
            M2C_FIELD(piece, ActorVector *, 0x14) = M2C_FIELD(source, ActorVector *, 0x38);
            M2C_FIELD(piece, s16 *, 0x56) = i * 0x600;
            M2C_FIELD(piece, s32 *, 0x1C) = M2C_FIELD(piece, s16 *, 0x14) << 16;
            M2C_FIELD(piece, s32 *, 0x20) = M2C_FIELD(piece, s16 *, 0x16) << 16;
            M2C_FIELD(piece, s32 *, 0x24) = M2C_FIELD(piece, s16 *, 0x18) << 16;
        }
    }
}

/* Runs the routine, then sends a copy of the vector at prevFixed.y (minus 45) to the effect helper. */
extern s32 (*D_801141A0[])();

void func_8010EB70(UpdateActor *arg0) {
    ActorVector tmp;

    func_80051B68(arg0, 7, 0, 0);
    D_801141A0[arg0->routine](arg0);
    tmp = *(ActorVector *)&arg0->prevFixed.y;
    tmp.y -= 0x2D;
    func_800341BC(&tmp, 0x32, 0, 0x8000, arg0->x1, arg0->pad48, 0x04000000, 0, 0x80);
    *(s32 *)arg0->pad48 = 0;
}

extern u8 D_801141B0[];
/* Set up the model matrix, colour and data table. */
void func_8010EC30(u8 *actor) {
    s32 unused[4];
    u8 flags = actor[0];
    s32 param = M2C_FIELD(actor, s16 *, 0x3E);

    M2C_FIELD(actor, s16 *, 0x3E) = 0;
    actor[0] = flags | 6;
    M2C_FIELD(actor, s32 *, 0x44) = param;
    func_8002F9C4((s32) actor, (s32) (actor + 3));
    M2C_FIELD(actor, s32 *, 0x18) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x1C) = 0;
    M2C_FIELD(actor, s32 *, 0x20) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x24) = 0;
    M2C_FIELD(actor, s32 *, 0x28) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x2C) = 0;
    M2C_FIELD(actor, s32 *, 0x30) = 0;
    M2C_FIELD(actor, s32 *, 0x34) = 0;
    RotMatrixY(M2C_FIELD(actor, s8 *, 0xF) << 10, actor + 0x18);
    M2C_FIELD(actor, s32 *, 0x40) = 0x808080;
    M2C_FIELD(actor, u8 **, 0x10) = D_801141B0;
    M2C_FIELD(actor, s32 *, 0x48) = 0;
    M2C_FIELD(actor, s32 *, 0x4C) = 0;
    actor[8]++;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010ECD4(void *arg0) {
    if (D_800B5334 == arg0) {
        M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
    }
    if (M2C_FIELD(arg0, s32 *, 0x48) < 0) {
        M2C_FIELD(arg0, u8 *, 8) = 3U;
    }
}

s32 func_80042238(void *);
void func_80042314(void *);
void func_8005C150(s32, s32, s32, s32);
void Sce_flag_on(s32);
s32 func_8010EF7C(TreasureEvent *);

/* Hold the player, hand over what the object contains (or say that it is
 * empty) and release the player when the message closes. */
void func_8010ED14(TreasureEvent *event) {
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
        if ((u8)func_8010EF7C(event)) {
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

/* Spawns an effect just above the actor, then removes the actor. */
void func_8010EF00(u8 *actor) {
    u8 *effect = func_80031618();

    if (effect != NULL) {
        effect[0] = 5;
        effect[2] = 0x80;
        effect[3] = 0x41;
        M2C_FIELD(effect, ActorVector *, 0x38) = M2C_FIELD(actor, ActorVector *, 0x38);
        M2C_FIELD(effect, u16 *, 0x3A) = M2C_FIELD(actor, u16 *, 0x3A) - 0x28;
        func_80031A4C(actor);
    }
}

/* Tells whether the treasure event is available: its flag is set and it has not been taken. */
s32 func_8010EF7C(TreasureEvent *event) {

    if (M2C_FIELD(event, s32 *, 0x44) != 0) {
        if (Sce_flag_test(M2C_FIELD(event, s32 *, 0x44)) == 0) {
            goto none;
        }
    }
    if (Sce_flag_test(((signed char *)event)[0xC] + 0x400) != 0) {
        goto none;
    }
    if (((signed char *)event)[0xE] != -1) {
        return 1;
    }
none:
    return 0;
}

void func_8010EFE8(u8 *work) {
    D_80114214[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010F024);
void func_8010F32C();
M2C_UNK func_8010F3DC(s32);
void func_8010FCD0(s32 arg0);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F23C(s32 arg0) {
    func_8010F32C();
    func_8010F3DC(arg0);
    func_8010FCD0(arg0);
}

typedef struct { s16 count; s16 pad2[3]; } Group80129D1C;
extern Group80129D1C groups80129D1C[] asm("D_801141BC");
extern void *D_80118548[];

/* Releases every object of the actor's group, then the actor. */
void func_8010F274(u8 *actor) {
    s16 i;

    for (i = 0; i < groups80129D1C[actor[3]].count; i++) {
        func_800318D8(D_80118548[i]);
    }
    func_80031A4C(actor);
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010F324);
extern u8 D_80118588[];
typedef struct { s16 count; s16 pad[3]; } Count80129DD4;
extern Count80129DD4 counts80129DD4[] asm("D_801141BC");

// Unpack the packed state words of the actor's group into D_80118588.
void func_8010F32C(u8 *actor)
{
    s16 i;
    u32 word = 0;

    for (i = 0; i < counts80129DD4[actor[3]].count; i++) {
        if (!(i & 3)) {
            word = *(u32 *)(actor + 0x14 + (i >> 2) * 4);
            D_80118588[i] = word;
        } else {
            D_80118588[i] = word >> ((i & 3) << 3);
        }
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010F3DC);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010F6C4);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010F900);
/* Returns 0 when the point on the box's far corner lies on the given side within tolerance. */
s32 func_8010FB38(s16 *box, s16 side, s16 gap, s16 slack) {
    s16 x = box[0];
    s16 y = box[1];
    s16 px = box[2];
    s16 py = box[3];
    s8 miss = 1;

    switch (side) {
    case 0:
        if (py == y - gap && px >= x - slack && px <= x + 1) {
            miss = 0;
        }
        break;
    case 1:
        if (px == x - gap && py >= y - 1 && py <= y + slack) {
            miss = 0;
        }
        break;
    case 2:
        if (py == y + gap && px >= x - 1 && px <= x + slack) {
            miss = 0;
        }
        break;
    case 3:
        if (px == x + gap && py >= y - slack && py <= y + 1) {
            miss = 0;
        }
        break;
    }
    return miss;
}

#include "stage_w3_group.h"
extern GroupInfo D_801141BC[];
extern GroupMember D_8009CF88[];
void func_8010FD94(GroupMember *member);

/* Runs the update for every member of this object's group. */
void func_8010FCD0(s32 arg0) {
    s16 i;

    for (i = 0; i < D_801141BC[((u8 *)arg0)[3]].count; i++) {
        func_8010FD94(&D_8009CF88[D_80118588[i]]);
    }
}

#define W4BASE ((u8 *)member)
/* Updates a group member's wait timer and speed from its record flags. */
void func_8010FD94(GroupMember *member) {
    u8 attr = (*(u8 **)(W4BASE + 0xCC))[W4BASE[0xDA] * 8 + 2];
    u8 flags = W4BASE[0xDB];
    u8 group = attr & 0xE0;

    if (!(flags & 0x20)) {
        if (flags & 0x10) {
            *(s16 *)(W4BASE + 0xDC) = 0;
            if (*(s16 *)(W4BASE + 0x44) == 0) {
                if (attr & 0x80) {
                    W4BASE[0xDB] |= 0x60;
                    if (group == 0x80) {
                        *(s16 *)(W4BASE + 0xE8) = 0xF;
                    } else if (group == 0xA0) {
                        *(s16 *)(W4BASE + 0xE8) = 0x1E;
                    } else {
                        *(s16 *)(W4BASE + 0xE8) = 0xF0;
                    }
                } else {
                    W4BASE[0xDB] |= 0x20;
                }
                *(s16 *)(W4BASE + 0x4C) = 0;
            }
        } else if (!(flags & 2)) {
            if (flags & 1) {
                *(s16 *)(W4BASE + 0xDC) = 0x140;
            } else {
                *(s16 *)(W4BASE + 0xDC) = (*(u8 **)(W4BASE + 0xD0))[*(s8 *)(W4BASE + 0xD) * 8 + 2] << 4;
            }
        }
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010FE78);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_8010FFB0);

void func_80110084(u8 *work) {
    D_80114224[work[0x3]](work);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801100C0(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    D_800B51B8 = 3;
    D_800B51B9 = 1;
    D_800B55E8 = arg0;
    D_800B55EA = arg1;
    D_800B55EC = arg2;
    D_800B55D8 = arg0 << 0x10;
    D_800B55DC = arg1 << 0x10;
    D_800B55E0 = arg2 << 0x10;
    D_800B55F0 = 0;
    D_800B55F2 = arg3;
    D_800B55F4 = 0;
    D_800B55F8 = 0;
    D_800B526D |= 0x10;
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80110150);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80110314);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801103A8);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80110434);
M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK func_8001D854(M2C_UNK);
M2C_UNK func_80110150(void *);
extern u8 D_80098788;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801104C8(void *arg0) {
    u8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 9);
    switch (temp_v1) {                              /* irregular */
    case 0:
        if (func_80042238(&Player_work) != 0) {
            func_80110150(arg0);
            func_8001D854(0x10);
            func_801100C0(0, -1, 0x300, 0);
            M2C_FIELD(arg0, u8 *, 9) = (u8) (M2C_FIELD(arg0, u8 *, 9) + 1);
            return;
        }
        return;
    case 1:
        if ((D_80098A72 == 0) && (D_80098788 == 0)) {
            Sound_call(0x21, 1, 0);
            MojiTaskExec2(0, 0xD);
            M2C_FIELD(arg0, u8 *, 9) = 0U;
            M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
        }
        break;
    }
}
RODATA_FILE(04);
/* Warning: struct PL_WORK2 is not defined (only forward-declared) */

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_801105AC);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80110A54);

void func_80110BA0(u8 *work) {
    D_80114394[work[0x8]](work);
}

extern s32 (*D_801143A0[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80110BDC(void *arg0) {
    D_801143A0[M2C_FIELD(arg0, u8 *, 8)]();
    M2C_FIELD(arg0, s32 *, 0x48) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80110C28);
M2C_UNK func_800341BC(s32 *, M2C_UNK, M2C_UNK, M2C_UNK, s32, u8 *, s32, s32, s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80110CC0(UpdateActor *arg0) {
    func_80051B68(arg0, 7, 0, 0);
    if (D_800B5334 == arg0) {
        D_800B5334 = NULL;
    }
    func_800341BC(&arg0->prevFixed.y, 0x28, 0, 0x8000, (s32) arg0->x1, arg0->pad48, 0x04000000, 0, 0x80);
}

extern void (*D_80118064[])();
extern void (*D_80118054[])();

/* Run the handler for the actor's state, or its start-up handler by kind. */
void func_80110D44(u8 *work) {
    void (*handler)();

    if (M2C_FIELD(work, s8 *, 0xD) == 0) {
        handler = D_80118054[work[3]];
    } else {
        handler = D_80118064[work[3]];
    }
    handler();
}

/* Emit a puff every few frames, then close. */
void func_80110DB0(u8 *actor) {
    u8 *puff;

    if (actor[9] < 7) {
        if (!(actor[9] & 3)) {
            puff = func_80031618();
            if (puff != NULL) {
                puff[0] = 3;
                puff[2] = actor[2];
                puff[3] = actor[3];
                puff[0xC] = actor[0xC];
                puff[0xD] = 1;
                puff[0xE] = 8;
                M2C_FIELD(puff, u16 *, 0x20) = M2C_FIELD(actor, u16 *, 0x20);
                M2C_FIELD(puff, u16 *, 0x1C) = M2C_FIELD(actor, u16 *, 0x1C);
                M2C_FIELD(puff, u16 *, 0x1E) = M2C_FIELD(actor, u16 *, 0x1E);
                M2C_FIELD(puff, s32 *, 0x14) = 0x3D48004E;
                M2C_FIELD(puff, s32 *, 0x18) = 0x2E404040;
                puff[0x22] = 0x20;
                puff[0x23] = 0;
                M2C_FIELD(puff, s16 *, 0x24) = (rand() & 1) + 1;
            }
        }
        actor[9] += rand() & 1;
    } else {
        func_80031988(actor);
    }
}

s32 func_80031988(void *);

/* Drift a smoke puff upward while it fades, then free it. */
void func_80110EA8(u8 *work) {
    if ((s8)work[0xE] > 0) {
        if ((s8)work[0xE] % 3 == 0) {
            if (work[0x22] < 0x80) {
                work[0x22] += 0x20;
            }
        }
        M2C_FIELD(work, u16 *, 0x1C) += rand() & 1;
        M2C_FIELD(work, u16 *, 0x20) += rand() & 1;
        if (!(work[0xE] & 1)) {
            M2C_FIELD(work, u16 *, 0x1E) = (u16)(M2C_FIELD(work, u16 *, 0x1E) - 2) - (rand() & 1);
        } else {
            M2C_FIELD(work, u16 *, 0x1E) = (u16)(M2C_FIELD(work, u16 *, 0x1E) - 1) - (rand() & 1);
        }
        if (!(work[0xE] & 1)) {
            M2C_FIELD(work, u16 *, 0x24) += 1;
        }
        M2C_FIELD(work, s32 *, 0x18) += 0xFFFDFDFE;
        work[0xE]--;
    } else {
        func_80031988(work);
    }
}

/* Emits a jittered spark every sixteenth frame, then frees the emitter. */
void func_80110FE4(u8 *emitter) {
    u8 *spark;

    if (emitter[9] < 0x30) {
        if (!(emitter[9] & 0xF)) {
            spark = func_80031618();
            if (spark != NULL) {
                spark[0] = 3;
                spark[2] = emitter[2];
                spark[3] = emitter[3];
                spark[0xC] = emitter[0xC];
                spark[0xD] = 1;
                spark[0xE] = 0x10;
                *(s16 *)(spark + 0x20) = *(u16 *)(emitter + 0x20) + (rand() & 3);
                *(s16 *)(spark + 0x1C) = *(u16 *)(emitter + 0x1C) + (rand() & 3);
                *(s16 *)(spark + 0x1E) = *(u16 *)(emitter + 0x1E) + (rand() & 3);
                *(s32 *)(spark + 0x14) = 0x3D48004E;
                *(s32 *)(spark + 0x18) = 0x2E404040;
                spark[0x22] = 0x20;
                spark[0x23] = 0;
                *(s16 *)(spark + 0x24) = (rand() & 1) + 2;
            }
        }
        emitter[9] += rand() & 3;
    } else {
        func_80031988(emitter);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80111108);
INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80111248);
/* Drift and fade the puff until its timer runs out. */
void func_80111370(u8 *actor) {
    s32 r;
    u16 y;

    if (M2C_FIELD(actor, s8 *, 0xE) > 0) {
        M2C_FIELD(actor, u16 *, 0x1C) -= rand() & 7;
        M2C_FIELD(actor, u16 *, 0x20) -= rand() & 7;
        r = rand() & 7;
        y = M2C_FIELD(actor, u16 *, 0x1E) - 0xA;
        M2C_FIELD(actor, u16 *, 0x1E) = y - r;
        actor[0xE]--;
        M2C_FIELD(actor, u16 *, 0x24) += 2;
        M2C_FIELD(actor, s32 *, 0x18) += 0xFFFEFEFF;
    } else {
        func_80031988(actor);
    }
}

/* Shed a smoke puff every fourth tick for a while, then free the emitter. */
void func_80111420(u8 *work) {
    u8 *puff;

    if (work[9] < 7) {
        if (!(work[9] & 3)) {
            puff = (u8 *)func_80031618();
            if (puff != NULL) {
                puff[0] = 3;
                puff[2] = work[2];
                puff[3] = work[3];
                puff[0xC] = work[0xC];
                puff[0xD] = 1;
                puff[0xE] = work[0xE] - (rand() & 0xF);
                puff[0xF] = work[0xF];
                M2C_FIELD(puff, u16 *, 0x1C) = M2C_FIELD(work, u16 *, 0x1C) - (rand() & 0x3F);
                M2C_FIELD(puff, u16 *, 0x20) = M2C_FIELD(work, u16 *, 0x20) - (rand() & 0x3F);
                M2C_FIELD(puff, u16 *, 0x1E) = M2C_FIELD(work, u16 *, 0x1E);
                M2C_FIELD(puff, s32 *, 0x14) = 0x3D48004E;
                M2C_FIELD(puff, s32 *, 0x18) = 0x2E404040;
                puff[0x22] = 0x20;
                puff[0x23] = 0;
                M2C_FIELD(puff, s16 *, 0x24) = (rand() & 0x1F) + 0xA0;
            }
        }
        work[9] += rand() & 1;
    } else {
        func_80031988(work);
    }
}

#include "stage_fading_spark.h"

/* Drifts and fades the spark until its life runs out. */
void func_8011154C(FadingSpark *spark) {
    if (spark->life > 0) {
        spark->x -= rand() & 3;
        spark->z -= rand() & 3;
        spark->y -= spark->speed + (rand() & 3);
        spark->life--;
        spark->size += 2;
        spark->color += 0xFFFEFEFF;
    } else {
        func_80031988(spark);
    }
}

void func_80111608(u8 *work) {
    D_8011833C[work[0x8]](work);
}

extern u16 D_800AD168[];
extern PaletteStep *D_8011822C[];

/* Starts the palette animation chosen by the actor kind. */
void func_80111644(PaletteAnim *anim) {
    PaletteStep *step;

    anim->steps = anim->step = D_8011822C[anim->kind];
    anim->duration = anim->step->duration;
    step = anim->steps;
    anim->timer = 0;
    anim->to = &D_800AD168[step->paletteLow + (step->paletteHigh << 8)];
    if (func_8011193C(anim) != 0) {
        Close_EVE_WORK(anim);
    }
    anim->pad4[4] = 1;
}

s32 func_8011193C(PaletteAnim *anim);
void func_80111748(PaletteAnim *anim);
void Close_EVE_WORK(void *work);

/* Advances the timer. When the delay has passed and func_8011193C reports the
 * end, closes the work. The per-frame update runs either way. */
void func_801116E0(SequenceWork *work) {
    work->timer++;
    if (work->timer > work->delay && func_8011193C(work)) {
        Close_EVE_WORK(work);
    }
    func_80111748((PaletteAnim *)work);
}

extern PaletteTarget D_80118298[];

void func_80111748(PaletteAnim *anim) {
    s32 first = D_80118298[anim->kind].first;
    u16 blend = D_80118298[anim->kind].blend;
    s32 count = D_80118298[anim->kind].count;

    writePalette(anim, first, blend, count);
}

extern u16 D_800AD168[];

/* Advance a palette animation to its next step. Returns -1 once it has ended. */
s32 func_8011193C(PaletteAnim *anim) {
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

void func_801119F0(u8 *work) {
    D_8011847C[work[0x8]](work);
}

extern u8 D_80118345;
extern u8 D_8011837F[];
extern u8 D_801183B9[];
extern u8 D_801183F3[];
extern u8 D_8011842D[];
s32 func_8003AC24();

/* Allocates the work block and loads the first frame of each animation channel. */
void func_80111A2C(u8 *actor) {
    if ((*(s32 *)(actor + 0x20) = func_8003AC24(0x40100)) == 0) {
        Close_EVE_WORK(actor);
        return;
    }
    actor[0x15] = 0;
    actor[0x18] = 0;
    actor[0x17] = 0;
    actor[0x16] = 0;
    actor[0x14] = 0;
    actor[0x19] = D_80118345;
    actor[0x1A] = D_8011837F[actor[0x15] * 2];
    actor[0x1B] = D_801183B9[actor[0x16] * 2];
    actor[0x1C] = D_801183F3[actor[0x17] * 2];
    actor[0x1D] = D_8011842D[actor[0x18] * 2];
    actor[8]++;
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80111B08);

void func_80111D24(u8 *work) {
    D_80118508[work[0x8]](work);
}

extern u8 D_80118485;
extern u8 D_801184BF[];
extern u8 D_801184F9[];
extern u8 D_80118533[];
extern u8 D_8011856D[];

/* Allocates the work block and loads the first frame of each animation channel. */
void func_80111D60(u8 *actor) {
    if ((*(s32 *)(actor + 0x1c) = func_8003AC24(0x30100)) == 0) {
        Close_EVE_WORK(actor);
        return;
    }
    actor[0x15] = 0;
    actor[0x18] = 0;
    actor[0x17] = 0;
    actor[0x16] = 0;
    actor[0x14] = 0;
    actor[0x16] = D_80118485;
    actor[0x17] = D_801184BF[actor[0x15] * 2];
    actor[0x18] = D_801184F9[actor[0x16] * 2];
    actor[0x19] = D_80118533[actor[0x17] * 2];
    actor[0x1a] = D_8011856D[actor[0x18] * 2];
    actor[8]++;
}

INCLUDE_ASM("config/overlay/splat.us.ST08/../../../asm/ST08/ovl0__progbin_r3_st08.bin/nonmatchings/Code8010031C", func_80111E3C);

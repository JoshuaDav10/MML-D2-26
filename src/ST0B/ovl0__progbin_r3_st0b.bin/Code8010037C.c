#include "common.h"
#include "stage_actor_update.h"
#include "stage_channel_pair.h"
#include "stage_wide_face_anim.h"
#include "stage_spawn_actor.h"
#include "stage_npc.h"
#include "stage_npc_actor.h"
#include "stage_talk_update.h"
#include "stage_hazard.h"
#include "stage_thrown_object.h"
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

extern u8 D_801190DC[];
extern u8 D_801191A8[];
extern u8 D_801191DC[];
extern u8 D_80119260[];
extern u8 D_801192C8[];
extern u8 D_801192FC[];

/* Points the scene system's scratchpad slots at this stage's tables. */
void func_8010037C(void) {
    *(u8 **)0x1F800058 = D_801190DC;
    *(u8 **)0x1F80005C = D_801191A8;
    *(u8 **)0x1F800060 = D_801191DC;
    *(u8 **)0x1F800064 = D_80119260;
    *(u8 **)0x1F800068 = D_801192C8;
    *(u8 **)0x1F80006C = D_801192FC;
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801003E4);
M2C_UNK func_8001DEE4();
extern s32 D_800989FC;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100570(void) {
    func_8001DEE4();
    D_800989FC = 0;
}

extern s8 D_800C1B62;
extern s8 D_800C1B61;
extern u8 D_800989F8[];
extern void (**D_80119814[])(void *);
/* Run the current script step. */
void func_80100598(void) {
    D_80119814[D_800C1B62][D_800C1B61](&D_800989F8);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801005EC);
s32 Sce_flag_test(M2C_UNK);
M2C_UNK func_8001DDE4(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010069C(void *arg0) {
    if ((M2C_FIELD(arg0, u8 *, 5) == 0) && (Sce_flag_test(0x1D) != 0)) {
        func_8001DDE4(0x23);
        M2C_FIELD(arg0, u8 *, 5) = 0xFFU;
    }
}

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
M2C_UNK func_80101110(u8, u8, u8, M2C_UNK);
extern u8 D_80119D04;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100C34(void *arg0) {
    if (D_80119D04 != 0) {
        func_80101110(D_80119D04, D_80119D04, D_80119D04, 2);
        D_80119D04 -= 1;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x64) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xD) = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80100CAC);
M2C_UNK func_80031824(s32);
M2C_UNK func_8003187C(s32);
M2C_UNK func_80101070(M2C_UNK, M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100D10(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_8003187C(M2C_FIELD(arg0, s32 *, 0x24));
        func_8003187C(M2C_FIELD(arg0, s32 *, 0x28));
        func_80031824(M2C_FIELD(arg0, s32 *, 0x2C));
        func_80101070(0, 2);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100D74(void *arg0) {
    u8 *temp_v0;
    u8 *temp_v0_2;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x1E) {
        temp_v0 = func_80031618();
        if (temp_v0 != NULL) {
            M2C_FIELD(temp_v0, u8 *, 0) = 1;
            M2C_FIELD(temp_v0, s8 *, 2) = 5;
            M2C_FIELD(temp_v0, s8 *, 0xC) = 5;
            M2C_FIELD(temp_v0, s8 *, 0xE) = 2;
            M2C_FIELD(temp_v0, s16 *, 0x1C) = -0x1068;
            M2C_FIELD(temp_v0, s16 *, 0x1E) = -0x1CF;
            M2C_FIELD(temp_v0, s8 *, 0xD) = 0;
            M2C_FIELD(temp_v0, s16 *, 0x20) = -0x15EF;
        }
        temp_v0_2 = func_80031618();
        if (temp_v0_2 != NULL) {
            M2C_FIELD(temp_v0_2, u8 *, 0) = 1;
            M2C_FIELD(temp_v0_2, s8 *, 2) = 5;
            M2C_FIELD(temp_v0_2, s8 *, 0xC) = 5;
            M2C_FIELD(temp_v0_2, s8 *, 0xE) = 2;
            M2C_FIELD(temp_v0_2, s16 *, 0x1C) = -0x1068;
            M2C_FIELD(temp_v0_2, s16 *, 0x1E) = -0x1CF;
            M2C_FIELD(temp_v0_2, s8 *, 0xD) = 0;
            M2C_FIELD(temp_v0_2, s16 *, 0x20) = -0x1630;
        }
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80100E2C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80100E8C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100F84(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0xA) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 0xD) = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100FA8(void *arg0) {
    void *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v1, s8 *, 9) = 5;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 9) = 4;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80100FDC);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101048(void *arg0) {
    void *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_v1, s8 *, 9) = 5;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80101070);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80101110);

void func_80101234(u8 *work) {
    D_80119D08[work[0x4]](work);
}

RODATA_FILE(01);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80101270);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80101480);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80101524);
extern s16 D_8011A2C0[];
extern s32 D_800BC7D4;

// Follows the animation frame counter: frame 0x1E ends three parts and starts a shake, later frames flash the screen.
void func_801016A4(u8 *work) {
    switch (M2C_FIELD(work, s32 *, 0x10)) {
    case 0x1E:
        M2C_FIELD(work, u8 **, 0x24)[0xD] = 0;
        M2C_FIELD(work, u8 **, 0x28)[0xD] = 0;
        M2C_FIELD(work, u8 **, 0x3C)[0xD] = 0;
        work[6]++;
        break;
    case 0x23:
    case 0x3A:
    case 0x3E:
        work[7]++;
        break;
    case 0x37:
    case 0x3B:
    case 0x3F:
        work[7] = 0;
        break;
    }
    if (work[6] != 0) {
        D_800BC7D4 = D_8011A2C0[*(u16 *)0x1F800002 & 3] << 16;
    }
    if (work[7] != 0) {
        func_80101E90(0x80, 0x80, 0x80, 2);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010179C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101864(void *arg0) {
    void *temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v0 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_v0, s8 *, 9) = 0x2;
        M2C_FIELD(temp_v0, s8 *, 0xA) = 0;
        M2C_FIELD(temp_v0, s8 *, 0xD) = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101890(void *arg0) {
    void *temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v0 = M2C_FIELD(arg0, void **, 0x3c);
        M2C_FIELD(temp_v0, s8 *, 9) = 0x2;
        M2C_FIELD(temp_v0, s8 *, 0xA) = 0;
        M2C_FIELD(temp_v0, s8 *, 0xD) = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801018BC(void *arg0) {
    void *temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v0 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v0, s8 *, 9) = 0x3;
        M2C_FIELD(temp_v0, s8 *, 0xA) = 0;
        M2C_FIELD(temp_v0, s8 *, 0xD) = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801018E8(void *arg0) {
    void *temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v0 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v0, s8 *, 9) = 0x4;
        M2C_FIELD(temp_v0, s8 *, 0xA) = 0;
        M2C_FIELD(temp_v0, s8 *, 0xD) = 0;
    }
}

M2C_UNK func_80017C30(M2C_UNK);
M2C_UNK func_8001EAE8(M2C_UNK *);
M2C_UNK func_80101E2C(M2C_UNK);
M2C_UNK func_80101FB4(void *);
extern M2C_UNK D_80119D50;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101914(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_8003187C(M2C_FIELD(arg0, s32 *, 0x24));
        func_8003187C(M2C_FIELD(arg0, s32 *, 0x28));
        func_80031824(M2C_FIELD(arg0, s32 *, 0x3C));
        func_8001EAE8(&D_80119D50);
        M2C_FIELD(M2C_FIELD(arg0, s32 *, 0x24), s8 *, 9) = 2;
        func_80101E2C(5);
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x46) {
        func_80017C30(0xE);
    }
    func_80101FB4(arg0);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801019B0);
M2C_UNK func_8001EAE8(M2C_UNK *);
extern M2C_UNK D_80119D28;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101BD0(void *arg0) {
    s32 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s32 *, 0x10);
    switch (temp_v1) {                              /* irregular */
    case 0x96:
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xD) = 0;
        return;
    case 0xB4:
        func_8001EAE8(&D_80119D28);
        return;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101C24(void *arg0) {
    void *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v1, u8 *, 0xD) = (u8) (M2C_FIELD(temp_v1, u8 *, 0xD) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80101C54);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80101CC8);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101D40(void *arg0) {
    void *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 9) = 7;
        temp_v1 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v1, u8 *, 0xD) = (u8) (M2C_FIELD(temp_v1, u8 *, 0xD) + 1);
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x1E) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 0xD) = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80101D98);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80101E2C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80101E90);
RODATA_WORDS(D_801000B8, "0xFF9CFF48, 0x0000FE0C, 0xFD440064, 0x000000C8, 0xFF8800DC, 0x0000FFF6, 0xFF38FF4C, 0x000000FA, 0xFF6A0082, 0x0000FED4, 0xFE5CFF24, 0x0000FF24, 0xFE70FF38, 0x0000FED4, 0xFCE0FFD7, 0x00000078");
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80101FB4);

void func_80102234(u8 *work) {
    D_8011A2E8[work[0x4]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80102270);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80102430);
M2C_UNK func_8001EC0C();
M2C_UNK func_8001F070();
extern s16 D_80098A72;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801024DC(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 8) != 0xFF) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0xA4), M2C_UNK (**)(), 4)();
    }
    if (D_80098A72 == 0) {
        M2C_FIELD(arg0, u8 *, 4) = (u8) (M2C_FIELD(arg0, u8 *, 4) + 1);
    }
    func_8001EC0C();
    func_8001F070();
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010255C);
M2C_UNK func_8001F158();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801026E4(void) {
    func_8001F158();
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80102704);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801027F4);
extern void (*D_8011A420[])(u8 *);

/* Runs the current step, then updates the actor and its face. */
void func_801028E8(u8 *actor) {
    WideFaceAnim *face = (WideFaceAnim *)(actor + 0x4E0);

    D_8011A420[actor[9]](actor);
    if (*(s8 *)(actor + 0xD) == 0) {
        func_80032488((UpdateActor *)actor);
    }
    func_80102DD8(actor, face);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010295C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80102AA8);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80102B30);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80102BDC);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80102CB4);

extern s32 D_8011A520[];
extern s32 D_8011A548[];

/* Resets both channels and selects their scripts by index. */
void func_80102D90(s32 unused, ChannelPair *channels, s32 index) {
    channels->first.timer = 0;
    channels->first.step = 0;
    channels->second.timer = 0;
    channels->second.step = 0;
    channels->second.current = -1;
    channels->first.current = -1;
    channels->firstScript = D_8011A520[index];
    channels->secondScript = D_8011A548[index];
}

s32 func_8002D404(s32, s32, s32, s32);
void func_8002D320(void *, s32, s32);

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_80102DD8(u8 *actor, WideFaceAnim *face) {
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
        func_8002D320(*(void **)(actor + 0x88), 0x10000F,
                      func_8002D404(face->track[0].frame, 0x33, 0x37, 5));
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
        func_8002D320(*(void **)(actor + 0x88), 0x120011,
                      func_8002D404(face->track[1].frame, 0x33, 0x37, 5));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

extern void (*D_8011A570[])(u8 *);

/* Runs the current step, then updates the actor and its face. */
void func_80102F24(u8 *actor) {
    WideFaceAnim *face = (WideFaceAnim *)(actor + 0x4E0);

    D_8011A570[actor[9]](actor);
    if (*(s8 *)(actor + 0xD) == 0) {
        func_80032488((UpdateActor *)actor);
    }
    func_80103410(actor, face);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102F98(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(arg0, s32 *, 0x15C) = 0x42100200;
    M2C_FIELD(arg0, u8 *, 0) = (u8) (M2C_FIELD(arg0, u8 *, 0) | 2);
    func_8002F9C4((s32) arg0, 0);
    func_800322A8(arg0, 1, 0);
    func_801033C8((s32) arg0, arg0 + 0x4E0, 0);
    M2C_FIELD(arg0, s8 *, 9) = 1;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    M2C_FIELD(arg0, u8 *, 0xD) = (u8) (M2C_FIELD(arg0, u8 *, 0xD) + 1);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80103020);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801030BC(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(arg0, s32 *, 0x15C) = 0x42100200;
    M2C_FIELD(arg0, u8 *, 0) = (u8) (M2C_FIELD(arg0, u8 *, 0) | 2);
    func_8002F9C4((s32) arg0, 0);
    func_800322A8(arg0, 2, 0);
    func_801033C8((s32) arg0, arg0 + 0x4E0, 0xB);
    M2C_FIELD(arg0, s8 *, 9) = 3;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    M2C_FIELD(arg0, u8 *, 0xD) = (u8) (M2C_FIELD(arg0, u8 *, 0xD) + 1);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80103144);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80103238);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80103240);

extern s32 D_8011A6E4[];
extern s32 D_8011A720[];

/* Resets both channels and selects their scripts by index. */
void func_801033C8(s32 unused, ChannelPair *channels, s32 index) {
    channels->first.timer = 0;
    channels->first.step = 0;
    channels->second.timer = 0;
    channels->second.step = 0;
    channels->second.current = -1;
    channels->first.current = -1;
    channels->firstScript = D_8011A6E4[index];
    channels->secondScript = D_8011A720[index];
}

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_80103410(u8 *actor, WideFaceAnim *face) {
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
        func_8002D320(*(void **)(actor + 0x88), 0x10000F,
                      func_8002D404(face->track[0].frame, 0x33, 0x37, 5));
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
        func_8002D320(*(void **)(actor + 0x88), 0x120011,
                      func_8002D404(face->track[1].frame, 0x33, 0x37, 5));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

extern void (*D_8011A75C[])(u8 *);

/* Runs the current step, then updates the actor and its face. */
void func_8010355C(u8 *actor) {
    WideFaceAnim *face = (WideFaceAnim *)(actor + 0x4E0);

    D_8011A75C[actor[9]](actor);
    if (*(s8 *)(actor + 0xD) == 0) {
        func_80032488((UpdateActor *)actor);
    }
    func_80103C10(actor, face);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801035D0);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80103724);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801037AC);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80103858);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801038C0);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010395C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80103A1C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80103BC0);

extern s32 D_8011A8D0[];
extern s32 D_8011A904[];

/* Resets both channels and selects their scripts by index. */
void func_80103BC8(s32 unused, ChannelPair *channels, s32 index) {
    channels->first.timer = 0;
    channels->first.step = 0;
    channels->second.timer = 0;
    channels->second.step = 0;
    channels->second.current = -1;
    channels->first.current = -1;
    channels->firstScript = D_8011A8D0[index];
    channels->secondScript = D_8011A904[index];
}

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_80103C10(u8 *actor, WideFaceAnim *face) {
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
                      func_8002D404(face->track[0].frame, 0x2A, 0x40, 6));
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
                      func_8002D404(face->track[1].frame, 0x2A, 0x40, 6));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80103D5C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103DE0(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(arg0, s32 *, 0x15C) = 0x42100200;
    M2C_FIELD(arg0, u8 *, 0) = (u8) (M2C_FIELD(arg0, u8 *, 0) | 2);
    func_8002F9C4((s32) arg0, 0);
    func_800322A8(arg0, 1, 0);
    func_80104404((s32) arg0, arg0 + 0x4E0, 0);
    M2C_FIELD(arg0, s8 *, 9) = 1;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    M2C_FIELD(arg0, u8 *, 0xD) = (u8) (M2C_FIELD(arg0, u8 *, 0xD) + 1);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80103E68);
extern s32 D_800C4C58;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103F3C(void *arg0) {
    ChannelPair *temp_s1;

    temp_s1 = arg0 + 0x4E0;
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        func_800322A8(arg0, 2, 0);
        func_80104404((s32) arg0, temp_s1, 3);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
    if (D_800C4C58 == 0x28) {
        func_80104404((s32) arg0, temp_s1, 2);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103FC4(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(arg0, s32 *, 0x15C) = 0x42100200;
    M2C_FIELD(arg0, u8 *, 0) = (u8) (M2C_FIELD(arg0, u8 *, 0) | 2);
    func_8002F9C4((s32) arg0, 0);
    func_800322A8(arg0, 3, 0);
    M2C_FIELD(arg0, s8 *, 9) = 4;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    M2C_FIELD(arg0, u8 *, 0xD) = (u8) (M2C_FIELD(arg0, u8 *, 0xD) + 1);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010403C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801040E8);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801041A8);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80104254(void *arg0) {
    ChannelPair *temp_s1;

    temp_s1 = arg0 + 0x4E0;
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        func_800322A8(arg0, 6, 0);
        func_80104404((s32) arg0, temp_s1, 9);
        M2C_FIELD(arg0, s8 *, 0xD) = 0;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
    if (D_800C4C58 == 0xDC) {
        func_80104404((s32) arg0, temp_s1, 0xA);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801042DC(void *arg0) {
    ChannelPair *temp_s1;

    temp_s1 = arg0 + 0x4E0;
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        func_800322A8(arg0, 7, 0);
        func_80104404((s32) arg0, temp_s1, 9);
        M2C_FIELD(arg0, s8 *, 0xD) = 0;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
    if (D_800C4C58 == 0x127) {
        func_80104404((s32) arg0, temp_s1, 0xB);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80104364);

extern s32 D_8011AA90[];
extern s32 D_8011AAC0[];

/* Resets both channels and selects their scripts by index. */
void func_80104404(s32 unused, ChannelPair *channels, s32 index) {
    channels->first.timer = 0;
    channels->first.step = 0;
    channels->second.timer = 0;
    channels->second.step = 0;
    channels->second.current = -1;
    channels->first.current = -1;
    channels->firstScript = D_8011AA90[index];
    channels->secondScript = D_8011AAC0[index];
}

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_8010444C(u8 *actor, WideFaceAnim *face) {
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
                      func_8002D404(face->track[0].frame, 0x2A, 0x40, 6));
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
                      func_8002D404(face->track[1].frame, 0x2A, 0x40, 6));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

extern s32 (*D_8011AAF8[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80104598(void *arg0) {
    D_8011AAF8[M2C_FIELD(arg0, u8 *, 8)]();
    M2C_FIELD(arg0, s32 *, 0x464) = 0;
    M2C_FIELD(arg0, s32 *, 0x418) = 0;
    M2C_FIELD(arg0, s32 *, 0x398) = 0;
    M2C_FIELD(arg0, s32 *, 0x3AC) = 0;
    M2C_FIELD(arg0, s32 *, 0x3F0) = 0;
    M2C_FIELD(arg0, s32 *, 0x404) = 0;
}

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

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801060E0(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x438) = 0;
    M2C_FIELD(arg0, s16 *, 0x43A) = 0;
    M2C_FIELD(arg0, u8 *, 0x434) = (u8) (M2C_FIELD(arg0, u8 *, 0x434) + 1);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801060F8);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80106228(void *arg0) {
    u8 *temp_v1;

    M2C_FIELD(arg0, s16 *, 0x15E) = 0x4210;
    M2C_FIELD(arg0, s16 *, 0x440) = 0;
    M2C_FIELD(arg0, s16 *, 0x442) = 0;
    M2C_FIELD(arg0, u8 *, 0x43C) = (u8) (M2C_FIELD(arg0, u8 *, 0x43C) + 1);
    M2C_FIELD(arg0, u8 *, 0xD) = (u8) (M2C_FIELD(arg0, u8 *, 0xD) + 1);
    temp_v1 = M2C_FIELD(arg0, u8 **, 0x450);
    M2C_FIELD(arg0, u16 *, 0x380) = (u16) (M2C_FIELD(arg0, u16 *, 0x380) & 0xBFFF);
    *temp_v1 |= 2;
    M2C_FIELD(arg0, s16 *, 0x45E) = 0;
}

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
M2C_UNK func_801053B0();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801070B0(void) {
    func_801053B0();
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801070D0);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80107130(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(arg0, s32 *, 0x15C) = 0x42100200;
    M2C_FIELD(arg0, u8 *, 0) = (u8) (M2C_FIELD(arg0, u8 *, 0) | 2);
    func_8002F9C4((s32) arg0, (s32) (arg0 + 3));
    func_800322A8(arg0, 0, 0);
    M2C_FIELD(arg0, s8 *, 0xD) = 0;
    M2C_FIELD(arg0, s8 *, 9) = 1;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801071A0(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        M2C_FIELD(arg0, u16 *, 0x14) = (u16) (M2C_FIELD(arg0, u16 *, 0x14) + 2);
        M2C_FIELD(arg0, u16 *, 0x16) = (u16) (M2C_FIELD(arg0, u16 *, 0x16) - 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801071D0);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80107298);

void func_801072A0(u8 *work) {
    D_8011B170[work[0x8]](work);
}

extern u8 D_8011B164[];
void func_8002F9C4(s32, s32);
void func_8010749C(UpdateActor *);

/* Sets up a new townsperson: settings for its kind, home position and angle,
 * activity range and first routine, then runs one update. */
void func_801072DC(SpawnActor *actor) {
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
    actor->table = D_8011B164;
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
    func_8010749C((UpdateActor *)actor);
}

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

extern u8 D_8011B1B0[][16];

s32 func_80109B68(u8 kind);
s32 rand(void);

/* Starts the idle action and picks a random wait from the actor's table row. */
void func_801076B4(StageNpc *npc) {
    u8 *waits = D_8011B1B0[npc->param0 & 3];

    npc->action = func_80109B68(npc->kind);
    npc->timer = waits[rand() & 0xF];
    npc->step++;
}

s32 func_80109AC8(u8 kind);

/* When the wait ends, starts the next action and sets how long it lasts. */
void func_80107724(StageNpc *npc) {
    if (--npc->timer == 0) {
        if (npc->kind == 0x49) {
            npc->timer = 120;
        } else {
            npc->timer = 1;
        }
        npc->action = func_80109AC8(npc->kind);
        npc->step++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80107798(void *arg0) {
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

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80107800);

void func_8010781C(u8 *work) {
    D_8011B1F0[work[0xa]](work);
}

s32 func_80109BB8(void *, s32);

/* Resets the route counters and sets the walking speed. */
void func_80107858(StageNpc *npc) {
    npc->x35C = 0;
    npc->x366 = npc->param0 * 8;
    npc->x35E = npc->x366;
    npc->speedX = func_80109BB8(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->step++;
}

extern u8 D_8011B21C[], D_8011B25C[], D_8011B27C[];
s32 func_80109B78(u8 kind);

/* Picks a patrolling actor's next move at random: walk, stand, or turn round.
 * The options select one of four tables of choices. */
void func_801078B0(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *delays = D_8011B25C;
    u8 *choices = D_8011B21C + (actor->options & 0x30);
    u8 choice = choices[rand() & 0xF];

    switch (choice) {
    case 0:
        actor->action = func_80109B78(actor->kind);
        actor->speed = func_80109BB8(actor, 1);
        break;
    case 1:
        delays += 0x10;
        actor->action = func_80109B68(actor->kind);
        break;
    default:
        if (state->lane == state->limit) {
            choice = 0xFF;
        } else {
            actor->action = func_80109B78(actor->kind);
            if (state->returning != 0) {
                actor->targetAngle = state->homeAngle;
            } else {
                actor->targetAngle = (state->homeAngle + 0x800) & 0xFFF;
            }
            delays = D_8011B27C;
        }
        break;
    }
    state->timer = delays[rand() & 0xF];
    if (choice != 0xFF) {
        actor->phase += choice + 1;
    }
}

/* Patrol update: count down, turn around or pick the next action. */
void func_80107A14(NpcActor *actor) {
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
    } else if (func_80109C08((void *) actor, 0x40, 0x64) & 0xFF) {
        actor->action = func_80109B68(actor->kind);
        actor->state.patrol.timer = 0x3C;
        actor->phase = 9;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80107AF8);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80107B20);

s16 func_80031D5C(s16 target, s16 current, s16 step);

/* Turns towards the target angle, then waits 20 frames in the idle action. */
void func_80107B9C(StageNpc *npc) {
    s16 turn = func_80031D5C(npc->targetAngle, npc->angle, 0x40);

    if (turn == 0) {
        npc->timer = 20;
        npc->action = func_80109B68(npc->kind);
        npc->step++;
    }
    npc->angle = (npc->angle + turn) & 0xFFF;
}

/* When the wait ends, starts the next action with a 70 frame timer. */
void func_80107C18(StageNpc *npc) {
    if (--npc->timer == 0) {
        npc->action = func_80109AC8(npc->kind);
        npc->timer = 70;
        npc->step++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80107C7C(void *arg0) {
    u16 temp_v0;
    u8 temp_a0;
    u8 temp_a0_2;
    void *temp_s1;

    temp_s1 = arg0 + 0x348;
    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        temp_a0 = M2C_FIELD(arg0, u8 *, 2);
        if (temp_a0 != 0x49) {
            M2C_FIELD(arg0, s8 *, 0xAC) = func_80109B68(temp_a0);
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
            M2C_FIELD(arg0, s8 *, 0xAC) = func_80109B78(temp_a0_2);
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

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80107D64);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80107E20(struct ACTOR_WORK *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x350) - 1;
    M2C_FIELD(arg0, u16 *, 0x350) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        if (func_80109C08(arg0, 0x40, 0x64) & 0xFF) {
            if (M2C_FIELD(arg0, s16 *, 0x35E) >= (M2C_FIELD(arg0, s16 *, 0x366) - 5)) {
                M2C_FIELD(arg0, u16 *, 0x350) = 0x3CU;
                return;
            }
            M2C_FIELD(arg0, s8 *, 0xAC) = func_80109B78(M2C_FIELD(arg0, u8 *, 2));
            M2C_FIELD(arg0, s8 *, 0xA) = 4;
            M2C_FIELD(arg0, s16 *, 0x64) = (s16) ((M2C_FIELD(arg0, u16 *, 0x56) + 0x800) & 0xFFF);
            return;
        }
        M2C_FIELD(arg0, s8 *, 0xA) = 1;
    }
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

/* When the animation ends, starts the turning action and moves to step 8. */
void func_80107EC4(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->step = 8;
        npc->action = func_80109B78(npc->kind);
    }
}

void func_80107F08(u8 *work) {
    D_8011B28C[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80107F44);

extern u8 D_8011B2A8[], D_8011B2B8[];

/* Picks a patrolling actor's next move at random: walk on, stand, or look behind.
 * D_8011B2B8 holds sixteen delays for each. */
void func_80107F78(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *delays = D_8011B2B8;

    switch (D_8011B2A8[rand() & 0xF]) {
    case 0:
        if (state->lane == 0) {
            actor->phase += 1;
        } else {
            actor->phase += 2;
        }
        if (actor->options & 8) {
            actor->speed = func_80109BB8(actor, 2);
            actor->action = 2;
        } else {
            actor->speed = func_80109BB8(actor, 1);
            actor->action = func_80109B78(actor->kind);
        }
        delays = D_8011B2B8;
        break;
    case 1:
        actor->action = func_80109B68(actor->kind);
        delays += 0x10;
        actor->phase += 3;
        break;
    case 2:
        actor->action = func_80109B78(actor->kind);
        delays += 0x20;
        state->laneAngle = (actor->rot.y + 0x800) & 0xFFF;
        actor->phase += 4;
        break;
    }
    state->timer = delays[rand() & 0xF];
}

void func_8002FEA4(NpcActor *, s16, s16, s16);

/* Walks one step of a patrol. The position is reset at either end of the line so
 * that errors do not build up. */
void func_801080E4(NpcActor *actor) {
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
    } else if ((u8)func_80109C08((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
        actor->action = func_80109B68(actor->kind);
        state->timer = 60;
        actor->phase = 6;
    }
}

/* Turn toward the target angle and walk, or flip direction when aligned. */
void func_801082B8(u8 *work) {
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
        if ((u8)func_80109C08((void *)work, 0x40, 0x64)) {
            work[0xAC] = func_80109B68(work[2]);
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

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801083E8);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80108410);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801084B8(struct ACTOR_WORK *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x350) - 1;
    M2C_FIELD(arg0, u16 *, 0x350) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        if (func_80109C08(arg0, 0x40, 0x64) & 0xFF) {
            M2C_FIELD(arg0, s8 *, 0xAC) = func_80109B78(M2C_FIELD(arg0, u8 *, 2));
            M2C_FIELD(arg0, u16 *, 0x350) = 0x64U;
            M2C_FIELD(arg0, s8 *, 0xA) = 5;
            M2C_FIELD(arg0, s16 *, 0x364) = (s16) ((M2C_FIELD(arg0, u16 *, 0x56) + 0x800) & 0xFFF);
            return;
        }
        M2C_FIELD(arg0, s8 *, 0xA) = 1;
    }
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

void func_80108544(u8 *work) {
    D_8011B2E8[work[0xa]](work);
}

/* Sets the walking speed and reads the route limits from the parameters. */
void func_80108580(StageNpc *npc) {
    npc->speedX = func_80109BB8(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->x35C = npc->param0 * 16;
    npc->x35E = npc->param1 * 16;
    npc->step++;
}

extern u8 D_8011B304[], D_8011B314[], D_8011B324[], D_8011B334[], D_8011B344[];

/* Picks the next thing a wandering actor does (walk on, stand, run home or turn)
 * from random tables, and how long it lasts. */
void func_801085DC(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;
    u8 *choices;
    u8 *runChances;
    u8 *delays;
    u8 choice;
    u16 x;
    u16 z;

    if (actor->kind == 0x2A) {
        choices = D_8011B314;
        runChances = D_8011B334;
        delays = D_8011B344;
    } else {
        choices = D_8011B304;
        runChances = D_8011B324;
        delays = D_8011B344;
    }
    choice = choices[rand() & 0xF];
    switch (choice) {
    case 0:
        if ((actor->options & 8) || runChances[rand() & 0xF]) {
            actor->action = 2;
            actor->speed = func_80109BB8(actor, 2);
        } else {
            actor->action = func_80109B78(actor->kind);
            actor->speed = func_80109BB8(actor, 1);
        }
        break;
    case 1:
        actor->action = func_80109B68(actor->kind);
        break;
    case 2:
        x = actor->pos.x - state->home.x + (state->width >> 1);
        z = actor->pos.z - state->home.z + (state->depth >> 1);
        if (x < state->width && z < state->depth) {
            actor->speed = func_80109BB8(actor, 1);
            actor->action = 2;
        } else {
            choice = 0xFF;
        }
        break;
    default:
        actor->targetAngle = rand() & 0xFFF;
        actor->action = func_80109B78(actor->kind);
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
void func_80108804(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;

    if ((u8)func_80109C08((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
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

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801089A4);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801089CC(struct ACTOR_WORK *arg0) {
    u16 temp_v0_2;
    u8 temp_v0;

    if (func_80109C08(arg0, 0x40, 0x64) & 0xFF) {
        temp_v0 = M2C_FIELD(arg0, u8 *, 0xA);
        M2C_FIELD(arg0, u8 *, 0xA) = 6U;
        M2C_FIELD(arg0, s16 *, 0x360) = (s16) temp_v0;
        M2C_FIELD(arg0, s16 *, 0x362) = (s16) M2C_FIELD(arg0, u8 *, 0xAC);
        M2C_FIELD(arg0, u8 *, 0xAC) = func_80109B68(M2C_FIELD(arg0, u8 *, 2));
        return;
    }
    temp_v0_2 = M2C_FIELD(arg0, u16 *, 0x350) - 1;
    M2C_FIELD(arg0, u16 *, 0x350) = temp_v0_2;
    if ((temp_v0_2 << 0x10) == 0) {
        M2C_FIELD(arg0, u8 *, 0xA) = 1U;
    }
    func_8002FEA4((NpcActor *) arg0, M2C_FIELD(arg0, s16 *, 0x44), 0, 0);
    M2C_FIELD(arg0, u16 *, 0x56) = (u16) ((M2C_FIELD(arg0, u16 *, 0x56) + 0x80) & 0xFFF);
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80108A74);

/* Prepares a half turn, after which step 1 follows. */
void func_80108AD8(StageNpc *npc) {
    npc->targetAngle = (npc->angle + 0x800) & 0xFFF;
    npc->action = func_80109B78(npc->kind);
    npc->x366 = 1;
    npc->step = 5;
}

void func_80108B28(u8 *work) {
    D_8011B354[work[0x34b]](work);
}

s32 func_80063BC8(void *, s32, s32, s32);

/* Starts a conversation: remembers the pose to return to and sets the turn rate
 * to an eighth of the angle to the player. */
void func_80108B64(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = func_80109B68(actor->kind);
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

extern s8 D_800987B0[];
extern u8 Moji_flag[8];
/* Turns the actor toward the player and switches motion once the message flag allows. */
void func_80108C50(u8 *actor) {
    u8 *st = actor + 0x348;
    u8 *pl = (u8 *)&Player_work;

    if (!(actor[0xD] & 0x40)) {
        ((struct { s16 v; } *)(actor + 0x56))->v = (*(u16 *)(actor + 0x56) + func_80031BEC(actor + 0x14, pl + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x34E))) & 0xFFF;
        if (*(s32 *)Moji_flag & 0x200000) {
            actor[0xAC] = func_80109AC8(actor[2]);
            st[3] = st[3] + 1;
        }
    }
    if (D_800987B0[0] == 0) {
        st[3] = 3;
        *(u16 *)st &= 0xFFFB;
        actor[0xAC] = func_80109B68(actor[2]);
    }
}

extern M2C_UNK D_800B51C4;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80108D24(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(arg0, s16 *, 0x56) + func_80031BEC(arg0 + 0x14, &D_800B51C4, M2C_FIELD(arg0, s16 *, 0x56), M2C_FIELD(arg0, s16 *, 0x34E))) & 0xFFF);
    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        M2C_FIELD(arg0, s8 *, 0xAC) = func_80109B68(M2C_FIELD(arg0, u8 *, 2));
        M2C_FIELD(arg0, u8 *, 0x34B) = (u8) (M2C_FIELD(arg0, u8 *, 0x34B) - 1);
    }
    if (*D_800987B0 == 0) {
        M2C_FIELD(arg0, u8 *, 0x34B) = 3U;
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) & 0xFFFB);
        M2C_FIELD(arg0, s8 *, 0xAC) = func_80109B68(M2C_FIELD(arg0, u8 *, 2));
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80108DC8);

u8 func_80108DC8(NpcActor *actor);

/* Turns back to the angle held before the conversation, then resumes the old
 * action and routine. */
void func_80108E4C(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = func_80031D5C(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || func_80108DC8(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

void func_80108F10(u8 *work) {
    D_8011B364[work[0x34b]](work);
}

/* Starts a conversation: remembers the pose to return to and sets the turn rate
 * to an eighth of the angle to the player. */
void func_80108F4C(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = func_80109B68(actor->kind);
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

/* Turns the actor toward the player and switches motion once the message flag allows. */
void func_80109038(u8 *actor) {
    u8 *st = actor + 0x348;
    u8 *pl = (u8 *)&Player_work;

    if (!(actor[0xD] & 0x40)) {
        ((struct { s16 v; } *)(actor + 0x56))->v = (*(u16 *)(actor + 0x56) + func_80031BEC(actor + 0x14, pl + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x34E))) & 0xFFF;
        if (*(s32 *)Moji_flag & 0x200000) {
            actor[0xAC] = func_80109AC8(actor[2]);
            st[3] = st[3] + 1;
        }
    }
    if (D_800987B0[0] == 0) {
        st[3] = 3;
        *(u16 *)st &= 0xFFFB;
        actor[0xAC] = func_80109B68(actor[2]);
    }
}

/* Turns back to the angle held before the conversation, then resumes the old
 * action and routine. */
void func_8010910C(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = func_80031D5C(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || func_80108DC8(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

void func_801091D0(u8 *work) {
    D_8011B370[work[0x34b]](work);
}

/* Starts a conversation. If the player is not in front, the actor takes a turning
 * step first and uses its second voice line. */
void func_8010920C(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;
    u8 voice;

    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    if ((u8)func_80109C08((struct ACTOR_WORK *)actor, 0xFA, 0xC8)) {
        actor->action = func_80109B68(actor->kind);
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
void func_80109360(StageNpc *npc) {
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
void func_801093B0(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->action = func_80109B68(npc->kind);
        npc->action = npc->talk.arrivalAction;
        npc->talk.flags |= 2;
        npc->routine = npc->nextRoutine & 7;
    }
}

void func_80109414(u8 *work) {
    D_8011B388[work[0x34b]](work);
}

extern s32 D_800A396C;
s32 func_80031198(ActorVector *, ActorVector *);
void func_80039FAC(ActorFixed *, s32, s32, s32);

/* Starts a conversation with the player held still and the camera aimed at the
 * speaker. */
void func_80109450(NpcActor *actor) {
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
    actor->action = func_80109B68(actor->kind);
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    state->step++;
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801095B0);
extern M2C_UNK D_800B51C4;
extern s8 Game_work;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80109638(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(arg0, s16 *, 0x56) + func_80031BEC(arg0 + 0x14, &D_800B51C4, M2C_FIELD(arg0, s16 *, 0x56), M2C_FIELD(arg0, s16 *, 0x34E))) & 0xFFF);
    if (*D_800987B0 == 0) {
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) & 0xFFFB);
        M2C_FIELD(arg0, u8 *, 0x34B) = (u8) (M2C_FIELD(arg0, u8 *, 0x34B) + 2);
        M2C_FIELD(arg0, s8 *, 0xAC) = func_80109B68(M2C_FIELD(arg0, u8 *, 2));
        func_80039E18();
        return;
    }
    if (Game_work == 6) {
        M2C_FIELD(arg0, u8 *, 0x34B) = (u8) (M2C_FIELD(arg0, u8 *, 0x34B) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801096F0);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80109748);

void func_8010981C(u8 *work) {
    D_8011B39C[work[0x34b]](work);
}

/* Start turning toward the player. */
void func_80109858(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    u8 old = actor->action;

    actor->action = 8;
    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = old;
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &D_800B51C4, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80109940);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801099C0(void *arg0) {
    s16 temp_s1;

    temp_s1 = func_80031D5C(M2C_FIELD(arg0, s16 *, 0x34C), M2C_FIELD(arg0, s16 *, 0x56), M2C_FIELD(arg0, s16 *, 0x34E));
    if ((M2C_FIELD(arg0, s8 *, 0xA7) < 0) && ((temp_s1 << 0x10) == 0)) {
        M2C_FIELD(arg0, u8 *, 0xAC) = func_80109B68(M2C_FIELD(arg0, u8 *, 2));
        M2C_FIELD(arg0, u8 *, 0xAC) = (u8) M2C_FIELD(arg0, u8 *, 0x34A);
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) | 2);
        M2C_FIELD(arg0, s8 *, 9) = (s8) (M2C_FIELD(arg0, u8 *, 0xD) & 7);
    }
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(arg0, s16 *, 0x56) + temp_s1) & 0xFFF);
}

extern NpcActor *D_800B5334;

/* If this actor is the current talk partner, pick its reply state by kind. */
void func_80109A60(UpdateActor *actor) {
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
s32 func_80109AC8(u8 kind) {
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

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80109B68);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80109B78);
extern u8 D_8011B0F4[];
/* Pick a height or size value for this actor kind. */
s32 func_80109BB8(void *arg, s32 mode) {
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
    return D_8011B0F4[actor->kind];
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80109C08);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80109CB0);
#include "stage_trail_work.h"
u8 *func_80031418(void);
/* Spawn a trail effect of the given style. */
u8 *func_80109DF4(u8 *owner, u8 style, s32 data) {
    u8 *effect;
    TrailWork *trail;
    u8 i;
    u8 j;

    effect = func_80031418();
    if (effect == NULL) {
        return NULL;
    }
    trail = (TrailWork *) (effect + 0x88);
    effect[0] = 1;
    effect[2] = 0x12;
    effect[4] = 0;
    effect[3] = style;
    *(s32 *) (effect + 0xC) = 0;
    switch ((s8) style) {
    case 0:
        effect[0x88] = 0;
        effect[0x8B] = 3;
        effect[0x93] = 1;
        *(s32 *) (effect + 0x98) = 0x2E808080;
        break;
    case 1:
        effect[0x88] = 1;
        effect[0x8B] = 6;
        effect[0x93] = 1;
        *(s32 *) (effect + 0x98) = 0x2E404040;
        break;
    case 3:
        effect[0x88] = 4;
        effect[0x8B] = 6;
        effect[0x93] = 2;
        *(s32 *) (effect + 0x98) = 0x2E404040;
        break;
    default:
        func_80031824(effect);
        return NULL;
    }
    trail->alpha = 0x3F;
    trail->owner = owner[1];
    trail->timer = 0;
    for (i = 0; i < trail->count; i++) {
        trail->length[i] = 7;
        for (j = 0; j < 8; j++) {
            TrailPoint *point = &trail->row[i].point[j];

            point->data = data;
            point->a = 0;
            point->b = 0;
            point->c = 0;
        }
        data += 8;
    }
    return effect;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80109FA0(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s8 *, 0x89) = (s8) (arg1 & 0x3F);
}

/* Calls the handler selected by byte 3, passing the actor and its sub-block at 0x88. */
extern s32 (*D_8011B3A8[])();

void func_80109FAC(u8 *actor) {
    D_8011B3A8[actor[3]](actor, actor + 0x88);
}

extern s16 D_800C1B6C;
extern s16 D_800C1B6E;
void func_8010A558(u8 *arg0, s32 arg1, s32 arg2);

/* Draw one to three smoke columns, more as health falls, growing each. */
void func_80109FE8(void *unused, u8 *smoke) {
    s16 max = D_800C1B6E;
    u8 columns;
    u8 count;
    u8 i;
    u8 j;
    u8 *column;
    u8 *level;

    if (max / 4 >= D_800C1B6C) {
        columns = 3;
    } else if (max / 2 >= D_800C1B6C) {
        columns = 2;
    } else {
        columns = max / 4 * 3 >= D_800C1B6C;
    }
    for (i = 0; i < columns; i++) {
        column = smoke + i;
        count = column[4] >> 3;
        for (j = 0; j < count; j++) {
            func_8010A558(smoke, i, j);
        }
        level = smoke + i;
        if (level[4] < 0x40) {
            level[4]++;
        }
    }
}

RODATA_FILE(02);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010A110);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010A2D4);
typedef struct { u8 pad0[4]; u8 length[8]; s32 ticks; } Trails_80108B14;

/* Draws each of six growing trails and lengthens them. */
void func_8010A490(s32 unused, u8 *trail) {
    u8 i;
    u8 j;
    u32 count;

    for (i = 0; i < 6; i++) {
        j = 0;
        if (((Trails_80108B14 *)trail)->length[i] >> 3) {
            count = ((Trails_80108B14 *)trail)->length[i] >> 3;
            do {
                func_8010A558(trail, i, j);
                j++;
            } while (j < count);
        }
        if (((Trails_80108B14 *)trail)->length[i] < 0x40) {
            ((Trails_80108B14 *)trail)->length[i]++;
        }
    }
    *(s32 *)(trail + 0xC) += 1;
}

/* Two-stage draw: the first handler gets the actor and the slot pointer; the second runs when bit slot of byte 1 is set. */
extern s32 (*D_8011B3B8[])();
extern s32 (*D_8011B3CC[])();

void func_8010A558(u8 *arg0, s32 arg1, s32 arg2) {
    u8 *s2;
    s32 s0;

    s0 = arg1 & 0xFF;
    s2 = arg0 + ((s0 << 7) + 0x14) + ((arg2 & 0xFF) << 4);
    D_8011B3B8[(s8)arg0[0]](arg0, s2);
    if (((s32)arg0[1] >> s0) & 1) {
        D_8011B3CC[(s8)arg0[0xB]](s2, *(s32 *)(arg0 + 0x10));
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010A604);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010A70C);
extern int rand(void);
typedef struct { u16 x, y, z; } Point_80108EB8;
typedef struct {
    Point_80108EB8 *origin;
    u8 state, frame;
    s16 life;
    u16 size, x, y, z;
} Spark_80108EB8;

/* Spawns a spark beside its origin, then drifts it with random jitter. */
void func_8010A834(s32 unused, Spark_80108EB8 *spark) {
    s16 r = rand();
    u16 life;

    if (spark->state == 0) {
        spark->state++;
        spark->life = 0x40 - (r & 7);
        spark->size = 0xC4 - ((r >> 2) & 7);
        spark->frame = 0;
        spark->x = spark->origin->x + ((r >> 4) & 0x3F);
        spark->y = spark->origin->y;
        spark->z = spark->origin->z - ((r >> 6) & 0x3F);
    } else {
        life = spark->life - 1;
        spark->frame++;
        spark->life = life;
        spark->size += 3;
        spark->x += 0xC;
        spark->x += r & 7;
        spark->y -= 0xC;
        spark->y -= (r >> 2) & 7;
        spark->z += 0x10;
        spark->z += (r >> 4) & 7;
        if (spark->life == 0) {
            spark->state = 0;
        }
    }
}

/* Rising spark. A fresh spark starts near its origin with a random life and
 * size; a live one drifts up, grows, and frees its slot when life runs out. */
void func_8010A95C(s32 unused, Spark_80108EB8 *spark) {
    s16 r = rand();

    if (spark->state == 0) {
        spark->state++;
        spark->life = 0x40 - (r & 7);
        spark->size = 0x40 - ((r >> 2) & 7);
        spark->frame = 0;
        spark->x = spark->origin->x - ((r >> 4) & 0x1F);
        spark->y = spark->origin->y;
        spark->z = spark->origin->z - ((r >> 6) & 0x1F);
    } else {
        spark->frame += 2;
        spark->life--;
        spark->size += 2;
        spark->y -= 8;
        spark->y -= r & 7;
        if (spark->life == 0) {
            spark->state = 0;
        }
    }
}

void func_8010AA4C(void *arg0, void *arg1) {
    s32 randomValue;
    s32 bits;
    s32 step;
    u8 oldStep;

    randomValue = rand();
    oldStep = M2C_FIELD(arg1, u8 *, 4);
    step = oldStep & 0xFF;
    if (step == 0) {
        M2C_FIELD(arg1, u8 *, 4) = (u8) (oldStep + 1);
        bits = randomValue << 0x10;
        M2C_FIELD(arg1, s16 *, 6) = (u16) (0x40 - (randomValue & 3));
        M2C_FIELD(arg1, s16 *, 8) = (s16) (7 - ((bits >> 0x12) & 1));
        M2C_FIELD(arg1, u8 *, 5) = 0U;
        M2C_FIELD(arg1, s16 *, 0xA) = (s16) (M2C_FIELD(M2C_FIELD(arg1, void **, 0), u16 *, 0) - ((bits >> 0x14) & 3));
        M2C_FIELD(arg1, u16 *, 0xC) = (u16) (M2C_FIELD(M2C_FIELD(arg1, void **, 0), u16 *, 2) - ((bits >> 0x16) & 3));
        M2C_FIELD(arg1, s16 *, 0xE) = (s16) (M2C_FIELD(M2C_FIELD(arg1, void **, 0), u16 *, 4) - ((bits >> 0x18) & 3));
        return;
    } else if (step == 1) {
        M2C_FIELD(arg1, u8 *, 5) = (u8) (M2C_FIELD(arg1, u8 *, 5) + 1);
        M2C_FIELD(arg1, s16 *, 6) = (u16) (M2C_FIELD(arg1, s16 *, 6) - 1);
        M2C_FIELD(arg1, u16 *, 0xC) = (u16) (M2C_FIELD(arg1, u16 *, 0xC) - 1);
        if ((s16) M2C_FIELD(arg1, s16 *, 6) == 0) {
            if (M2C_FIELD(arg0, s32 *, 0xC) >= 0x12D) {
                M2C_FIELD(arg1, u8 *, 4) = 2U;
                return;
            }
            M2C_FIELD(arg1, u8 *, 4) = 0U;
        } else {
            return;
        }
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010AB6C);
extern u8 D_8011B3D8[];
    s32 y;

/* Draw the particle's 32-pixel animation frame, fading with its age. */
void func_8010AC10(u8 *part, s32 color) {
    s32 u = D_8011B3D8[(s16)M2C_FIELD(part, u16 *, 6) >> 2];
    s32 *prim = func_8002D464();
    s32 y;

    prim[1] = color - part[5] * 0x10101;
    y = M2C_FIELD(part, s16 *, 0xC) << 16;
    prim[2] = M2C_FIELD(part, u16 *, 0xA) | y;
    prim[4] = M2C_FIELD(part, s16 *, 0xE);
    prim[3] = u | 0x3D480000;
    prim[5] = (u + 0x1F) | 0x4E0000;
    prim[7] = u | 0x1F00;
    prim[9] = (u + 0x1F) | 0x1F00;
    prim[6] = M2C_FIELD(part, u16 *, 8);
    prim[8] = 8;
}

/* Builds the textured primitive for one glyph-like sprite record. */
void func_8010ACE0(u8 *record, s32 color) {
    s32 *prim;
    s32 uv;

    if (record[4] < 2) {
        uv = D_8011B3D8[*(s16 *)(record + 6) >> 2];
        prim = func_8002D464();
        prim[1] = color - record[5] * 0x10101;
        prim[2] = *(u16 *)(record + 0xA) | (*(s16 *)(record + 0xC) << 16);
        prim[4] = *(s16 *)(record + 0xE);
        prim[3] = uv | 0x3D480000;
        prim[5] = (uv + 0x1F) | 0x2E0000;
        prim[7] = uv | 0x1F00;
        prim[9] = (uv + 0x1F) | 0x1F00;
        prim[6] = *(u16 *)(record + 8);
        prim[8] = 8;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010ADC4);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010AE94);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010AF98);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010B0B8);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010B118);

/* On the first step, starts animation 2 and advances. */
void func_8010B288(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 2, 0);
        actor[0xA]++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010B2D4(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        func_800322A8(arg0, 3, 0);
        M2C_FIELD(arg0, s8 *, 0xD) = 0;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010B320);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010B394);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010B3F4(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0) = (u8) (M2C_FIELD(arg0, u8 *, 0) | 2);
    func_8002F9C4((s32) arg0, 0);
    M2C_FIELD(arg0, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(arg0, s32 *, 0x15C) = 0x200;
    M2C_FIELD(arg0, s16 *, 0x15E) = 0x4210;
    func_800322A8(arg0, 1, 0);
    M2C_FIELD(arg0, s8 *, 9) = 1;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    M2C_FIELD(arg0, u8 *, 0xD) = (u8) (M2C_FIELD(arg0, u8 *, 0xD) + 1);
}

/* On the first step, starts animation 1 and advances. */
void func_8010B470(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 1, 0);
        actor[0xA]++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010B4BC);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010B6D8);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010B8D4(void *arg0, s16 arg1) {
    s32 var_a2;
    void *var_v1;

    var_a2 = 0;
    if (M2C_FIELD(arg0, u8 *, 3) == 0) {
        M2C_FIELD(arg0, s16 *, 0x15E) = arg1;
        return;
    }
    M2C_FIELD(arg0, s16 *, 0x15E) = 0;
    var_v1 = arg0;
    do {
        M2C_FIELD(var_v1, s16 *, 0x186) = arg1;
        var_a2 += 1;
        var_v1 += 8;
    } while (var_a2 < 3);
    M2C_FIELD(arg0, s16 *, 0x19E) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010B914);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010BAFC);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010BBA0);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010BE88);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010BED8);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010C060);
M2C_UNK func_8003648C(s32, void *);
M2C_UNK func_800364B0(s32, void *, s16);
M2C_UNK func_8010BE88();
M2C_UNK func_8010C264(void *, void *);
M2C_UNK func_8010C3B0(void *, void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010C1EC(void *arg0, void *arg1) {
    s32 temp_a0;

    func_8010BE88();
    temp_a0 = arg1 + 0x3C;
    if (M2C_FIELD(arg0, u8 *, 3) == 0) {
        func_800364B0(temp_a0, arg0, M2C_FIELD(arg1, s16 *, 0x1A));
        func_8010C3B0(arg0, arg1);
        return;
    }
    func_8003648C(temp_a0, arg0);
    func_8010C264(arg0, arg1);
}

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

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E574(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(arg0, s32 *, 0x15C) = 0x200;
    M2C_FIELD(arg0, s16 *, 0x15E) = 0x4210;
    M2C_FIELD(arg0, u8 *, 0) = (u8) (M2C_FIELD(arg0, u8 *, 0) | 2);
    func_8002F9C4((s32) arg0, arg0 + 3);
    func_800322A8(arg0, 0, 0);
    M2C_FIELD(arg0, s8 *, 0xD) = 0;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    M2C_FIELD(arg0, s8 *, 0xB) = 0;
    M2C_FIELD(arg0, u8 *, 9) = (u8) (M2C_FIELD(arg0, u8 *, 9) + 1);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010E5F0);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010E698);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010E72C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010E7C0);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E854(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        func_800322A8(arg0, 0, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

void func_8010E8A0(u8 *work) {
    D_8011B610[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010E8DC);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010EC84);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010F0FC);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F104(s32 arg0) {
    Sound_call2(0x144, arg0 + 0x14);
}

M2C_UNK Sound_call2(M2C_UNK, void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F128(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xC) = 0xA;
    Sound_call2(0x141, arg0 + 0x14);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010F158);
M2C_UNK Sound_call2(M2C_UNK, void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F160(void *arg0) {
    s8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s8 *, 0xC);
    if (temp_v1 != 0) {
        if (temp_v1 == 1) {
            Sound_call2(0x142, arg0 + 0x14);
        }
        M2C_FIELD(arg0, s8 *, 0xC) = (s8) ((u8) M2C_FIELD(arg0, s8 *, 0xC) - 1);
    }
}

M2C_UNK func_8010F34C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F1B4(void) {
    func_8010F34C();
}

M2C_UNK func_8010F34C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F1D4(void) {
    func_8010F34C();
}

void func_800341BC(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);
extern u8 D_8011B4DB[];
extern u8 D_8011B4DD[];
/* Test this part's hit box using its table entry. */
void func_8010F1F4(u8 *actor) {
    ((void (*)(void *, s32, s32, s32, s32, void *, s32, s32, s32)) func_800341BC)(
        actor + 0x14, D_8011B4DB[actor[3] * 0x2C], 0, 0x8000, actor[1], actor + 0xC4,
        D_8011B4DD[actor[3] * 0x2C] | 0x040A0000, 0, 0x80);
    *(s32 *) (actor + 0xC4) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010F29C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010F34C);
extern u8 D_8011B608[][2];

/* Draw four 32-pixel textured squares at the actor's stored positions. */
void func_8010F3B8(u8 *work) {
    s32 i;
    s32 u, v, row, uv0, uv1;
    s32 *prim;

    for (i = 0; i < 4; i++) {
        u = D_8011B608[i][0];
        v = D_8011B608[i][1];
        prim = func_8002D464();
        prim[1] = 0x2E808080;
        prim[2] = M2C_FIELD(work + i * 8, s32 *, 0xD4);
        prim[4] = M2C_FIELD(work + i * 8, s32 *, 0xD8);
        row = v << 8;
        uv0 = u | 0x3D480000;
        prim[3] = row | uv0;
        uv1 = (u + 0x1F) | 0x2E0000;
        prim[5] = row | uv1;
        prim[7] = ((v + 0x1F) << 8) | u;
        prim[9] = ((v + 0x1F) << 8) | (u + 0x1F);
        prim[6] = 0x14;
    }
}

/* Save the pose (position, fixed point, rotation), then run the routine at offset 8. */
typedef struct { s16 x, y, z, pad; } ActorVec16;
typedef struct { s32 x, y, z, pad; } ActorVec32;
extern void (*D_8011B634[])();

void func_8010F498(u8 *actor) {
    *(ActorVec16 *)(actor + 0x2C) = *(ActorVec16 *)(actor + 0x14);
    *(ActorVec32 *)(actor + 0x34) = *(ActorVec32 *)(actor + 0x1C);
    *(ActorVec16 *)(actor + 0x5C) = *(ActorVec16 *)(actor + 0x54);
    D_8011B634[actor[8]](actor);
}

extern u8 D_8011B61C[], D_8011B628[];
s32 func_80049C24(void *);
void func_800341BC(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);

/* Choose the look, size, strength and lifetime of a hazard from its options. */
void func_8010F534(Hazard *hazard) {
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
            hazard->u = D_8011B61C[0];
            hazard->v = D_8011B61C[1];
        } else {
            hazard->u = D_8011B628[0];
            hazard->v = D_8011B628[1];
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

void func_8002CA10(void *, s32, s32, s32);
void func_80037738(s32, s32);
extern u8 D_8011B61D[], D_8011B629[];
/* Thrown spark: spin or cycle its frames, fall, and check for hits. */
void func_8010F6F8(u8 *actor) {
    s32 frame;
    s32 hit;

    M2C_FIELD(actor, u8 *, 0xB)--;
    if (!(M2C_FIELD(actor, u8 *, 0xF) & 1)) {
        M2C_FIELD(actor, u16 *, 0x9A) = (M2C_FIELD(actor, u16 *, 0x9A) + 8) & 0x3F;
    } else {
        frame = (0xF0 - M2C_FIELD(actor, u8 *, 0xB)) % 6;
        if (!(M2C_FIELD(actor, u8 *, 0xF) & 8)) {
            M2C_FIELD(actor, u8 *, 0x96) = D_8011B61C[frame * 2];
            M2C_FIELD(actor, u8 *, 0x97) = D_8011B61D[frame * 2];
        } else {
            M2C_FIELD(actor, u8 *, 0x96) = D_8011B628[frame * 2];
            M2C_FIELD(actor, u8 *, 0x97) = D_8011B629[frame * 2];
        }
        M2C_FIELD(actor, s32 *, 0x8C) = 0x2C808080;
        func_8002CA10(actor + 0x14, 0x30, 0x200, 0);
    }
    if ((M2C_FIELD(actor, u8 *, 0xB) != 0) && (M2C_FIELD(actor, s16 *, 0x16) < 0)) {
        M2C_FIELD(actor, u16 *, 0x44) += M2C_FIELD(actor, u16 *, 0x4C);
        M2C_FIELD(actor, u16 *, 0x46) += M2C_FIELD(actor, u16 *, 0x4E);
        M2C_FIELD(actor, u16 *, 0x48) += M2C_FIELD(actor, u16 *, 0x50);
        M2C_FIELD(actor, s32 *, 0x1C) += M2C_FIELD(actor, s16 *, 0x44) << 8;
        M2C_FIELD(actor, s32 *, 0x20) += M2C_FIELD(actor, s16 *, 0x46) << 8;
        M2C_FIELD(actor, s32 *, 0x24) += M2C_FIELD(actor, s16 *, 0x48) << 8;
        func_80030150(actor + 0x1C, actor + 0x14);
        M2C_FIELD(actor, u16 *, 0x90) = M2C_FIELD(actor, u16 *, 0x14);
        M2C_FIELD(actor, u16 *, 0x92) = M2C_FIELD(actor, u16 *, 0x16);
        M2C_FIELD(actor, u16 *, 0x94) = M2C_FIELD(actor, u16 *, 0x18);
    } else {
        M2C_FIELD(actor, u8 *, 0) = 0;
        func_800318D8(actor);
    }
    if (M2C_FIELD(actor, s32 *, 0xBC) & 0x02000000) {
        M2C_FIELD(actor, s32 *, 0xBC) = 0;
        M2C_FIELD(actor, u8 *, 8)++;
    } else {
        func_800341BC(actor + 0x14, M2C_FIELD(actor, u16 *, 0x98), 0, 0xA000, M2C_FIELD(actor, u8 *, 1),
                      (s32 *) (actor + 0xBC), M2C_FIELD(actor, s8 *, 0xE) | 0x08000000, 0, 0x80);
        M2C_FIELD(actor, s32 *, 0xBC) = 0;
        hit = func_80049C24(actor);
        if (hit != 0) {
            M2C_FIELD(actor, u8 *, 8)++;
        }
        if (!(M2C_FIELD(actor, u8 *, 0xF) & 4)) {
            func_80037738(hit, 0x28);
        }
    }
}

u8 *func_80031618(void);
void func_800318D8(void *work);
void func_8010F9CC(u8 *work, u8 *spawned);
void func_8010FA0C(u8 *work, u8 *spawned);

/* Spawns one object, set up by the kind in the low bit of 0x0F, then closes. */
void func_8010F960(u8 *work) {
    u8 *spawned = func_80031618();

    if (spawned != 0) {
        if (work[0xF] & 1) {
            func_8010F9CC(work, spawned);
        } else {
            func_8010FA0C(work, spawned);
        }
    }
    work[0] = 0;
    func_800318D8(work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010F9CC);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010FA0C);

void func_8010FA3C(u8 *work) {
    D_8011B658[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010FA78);
ActorVector func_8011010C(u8 *actor);
void func_801102A4(u8 *actor);

/* Leaper, step 0 of its jump. Counts the frame and keeps the last position.
 * On the first pass it picks where to land and plays the launch sound; after
 * that it flies. */
void func_8010FB6C(u8 *actor) {
    *(s32 *)(actor + 0xCC) += 1;
    *(u16 *)(actor + 0x90) = *(u16 *)(actor + 0x14);
    *(u16 *)(actor + 0x92) = *(u16 *)(actor + 0x16);
    *(u16 *)(actor + 0x94) = *(u16 *)(actor + 0x18);
    if (actor[0xB] == 0) {
        actor[0xC] = 1;
        actor[0x8]++;
        *(ActorVector *)(actor + 0xA4) = func_8011010C(actor);
        Sound_call2(0xF1, actor + 0x14);
    } else {
        func_801102A4(actor);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010FC18);
void func_80110540(u8 *actor);

/* One frame of the leap flash. For the first four frames its colour fades
 * from bright green; after that it goes dark and stops being drawn. Ends
 * itself once every spark has finished, otherwise draws the sparks. */
void func_80110058(u8 *actor) {
    u8 red;
    u8 green;
    u8 blue;

    if (*(u32 *)(actor + 0xCC) < 4) {
        red = 0x40 - *(u32 *)(actor + 0xCC) * 0x10;
        green = 0xE0 - *(u32 *)(actor + 0xCC) * 0x38;
        blue = red;
        *(s32 *)(actor + 0x8C) = 0x2E000000 | (blue << 16) | (green << 8) | red;
    } else {
        *(s32 *)(actor + 0x8C) = 0x2E000000;
        actor[0] &= ~2;
    }
    (*(s32 *)(actor + 0xCC))++;
    if (actor[0xB] == 0) {
        func_800318D8(actor);
    } else {
        func_80110540(actor);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8011010C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801101EC);
typedef struct {
    s16 start;  /* frame on which this spark appears */
    s16 radius; /* distance from the body at that frame */
    u16 angle;
    s16 height;
} LeapSpark;

extern LeapSpark D_8011B668[24];

/* Leaper in flight: draws its ring of 24 sparks. Each spark lives for 16
 * frames from its own start frame, closing in on the body while it turns
 * and brightens. When a spark ends, one pending step is used up. */
void func_801102A4(u8 *actor) {
    ActorVector pos;
    s32 *prim;
    s16 angle;
    s16 frame;
    s16 rise;
    s16 radius;
    u8 red;
    u8 green;
    u8 blue;
    u8 i;

    for (i = 0; i < 24; i++) {
        frame = *(s32 *)(actor + 0xCC);
        if (D_8011B668[i].start < frame && frame < D_8011B668[i].start + 0x10) {
            prim = func_8002D464();
            frame = *(s32 *)(actor + 0xCC) - D_8011B668[i].start;
            angle = (D_8011B668[i].angle + frame * 0x18) & 0xFFF;
            rise = D_8011B668[i].height - frame * (D_8011B668[i].height / 16);
            radius = D_8011B668[i].radius - frame * (D_8011B668[i].radius / 16);
            if (frame < 8) {
                red = (frame + 1) * 12;
                green = (frame + 1) * 28;
                blue = red;
            } else {
                red = 0x60;
                green = 0xE0;
                blue = 0x60;
            }
            pos.x = *(s16 *)(actor + 0x14) + ((rsin(angle) * radius) >> 12);
            pos.z = *(s16 *)(actor + 0x18) + ((rcos(angle) * radius) >> 12);
            pos.y = *(s16 *)(actor + 0x16) + rise;
            prim[1] = 0x2E000000 | (blue << 16) | (green << 8) | red;
            prim[2] = (pos.y << 16) + pos.x;
            prim[4] = pos.z;
            prim[3] = 0x3D482040;
            prim[5] = 0x2E205F;
            prim[7] = 0x3F40;
            prim[9] = 0x3F5F;
            prim[6] = 0x40;
            prim[8] = 0;
        }
        if (frame == D_8011B668[i].start + 0x10) {
            actor[0xB]--;
            *(u16 *)(actor + 0x98) += 8;
        }
    }
}

/* Draws the 24 leap sparks. Each one waits for its start frame, growing
 * slowly; for the 16 frames after that it grows at half the rate and fades.
 * A spark that reaches its last frame is counted off. */
void func_80110540(u8 *actor) {
    ActorVector pos;
    s32 *prim;
    s16 angle;
    s16 elapsed;
    s16 rise;
    s16 radius;
    u8 red;
    u8 green;
    u8 blue;
    u8 i;

    for (i = 0; i < 24; i++) {
        if (*(u32 *)(actor + 0xCC) < D_8011B668[i].start + 0x10) {
            prim = func_8002D464();
            if (*(u32 *)(actor + 0xCC) < D_8011B668[i].start) {
                red = 0x60;
                green = 0xE0;
                blue = 0x60;
                angle = D_8011B668[i].angle;
                rise = (D_8011B668[i].height / 16) * *(u32 *)(actor + 0xCC);
                radius = (D_8011B668[i].radius / 16) * *(u32 *)(actor + 0xCC);
            } else {
                elapsed = *(u32 *)(actor + 0xCC) - D_8011B668[i].start;
                red = 0x60 - elapsed * 6;
                green = 0xE0 - elapsed * 14;
                blue = red;
                angle = D_8011B668[i].angle;
                rise = D_8011B668[i].start * (D_8011B668[i].height / 16);
                radius = D_8011B668[i].start * (D_8011B668[i].radius / 16);
                rise += elapsed * (D_8011B668[i].height / 32);
                radius += elapsed * (D_8011B668[i].radius / 32);
            }
            pos.x = *(s16 *)(actor + 0x14) + ((rsin(angle) * radius) >> 12);
            pos.z = *(s16 *)(actor + 0x18) + ((rcos(angle) * radius) >> 12);
            pos.y = *(s16 *)(actor + 0x16) + rise;
            prim[1] = 0x2E000000 | (blue << 16) | (green << 8) | red;
            prim[2] = (pos.y << 16) + pos.x;
            prim[4] = pos.z;
            prim[3] = 0x3D482040;
            prim[5] = 0x2E205F;
            prim[7] = 0x3F40;
            prim[9] = 0x3F5F;
            prim[6] = 0x30;
            prim[8] = 0;
        }
        if (*(u32 *)(actor + 0xCC) == D_8011B668[i].start + 0x10) {
            actor[0xB]--;
        }
    }
}

extern void (*D_8011B758[])(UpdateActor *);
/* Run the current routine, animate, and test the hit box at the old position. */
void func_8011083C(UpdateActor *actor) {
    u16 pos[4];

    D_8011B758[actor->routine](actor);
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

extern TextureOffset D_8011B728[], D_8011B740[];
s32 rsin(s32);
s32 rcos(s32);
void func_80030150(void *, void *);
s16 func_801112BC(ThrownObject *);

/* Launch an object: set its speed from the facing angle and prepare its sprite. */
void func_80110964(ThrownObject *object) {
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
        object->u = D_8011B740[object->frame].u;
        object->v = D_8011B740[object->frame].v;
    } else {
        object->u = D_8011B728[object->frame].u;
        object->v = D_8011B728[object->frame].v;
    }
    object->radius = 0x20;
    object->x74 = 1;
    object->flags |= 2;
    if (func_801112BC(object)) {
        object->routine = 3;
        object->xD = 0;
    }
    object->drawX = object->pos.x;
    object->drawY = object->pos.y - 0x10;
    object->drawZ = object->pos.z;
    object->xE &= ~4;
    object->routine++;
}

extern s16 D_800B5206;
s32 func_80111558(ThrownObject *);
s32 func_8011164C(ThrownObject *, void *);

/* Fly a thrown object: bounce it back when hit, burst it when destroyed. */
void func_80110B5C(ThrownObject *obj) {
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
            func_8011164C(obj, effect);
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
        obj->u = D_8011B740[obj->frame].u;
        obj->v = D_8011B740[obj->frame].v;
    } else {
        obj->u = D_8011B728[obj->frame].u;
        obj->v = D_8011B728[obj->frame].v;
    }
    func_80111558(obj);
    func_80030150(&obj->prevFixed, &obj->prevPos);
    func_80030150(&obj->fixed, &obj->pos);
    if (func_801112BC(obj)) {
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
void func_80110DD0(ThrownObject *obj) {
    s32 pad[4];
    void *work;

    obj->texture = 0x3D48000E;
    obj->color = 0x2C808080;
    obj->drawX = obj->pos.x = obj->fixed.x >> 16;
    obj->drawY = obj->pos.y = obj->fixed.y >> 16;
    obj->drawZ = obj->pos.z = obj->fixed.z >> 16;
    if (obj->kind & 0x80) {
        obj->u = D_8011B740[obj->frame].u;
        obj->v = D_8011B740[obj->frame].v;
    } else {
        obj->u = D_8011B728[obj->frame].u;
        obj->v = D_8011B728[obj->frame].v;
    }
    obj->radius = 0x20;
    work = func_80031618();
    if (work != NULL) {
        func_8011164C(obj, work);
    }
    obj->flags = 0;
    func_800318D8((s32)obj);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80110EDC);
#include "stage_effect_vec.h"
/* Start the effect sprite: colour, position history and texture frame. */
void func_80111170(u8 *actor) {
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
        M2C_FIELD(actor, u8 *, 0x96) = D_8011B740[M2C_FIELD(actor, s8 *, 0xF)].u;
        M2C_FIELD(actor, u8 *, 0x97) = D_8011B740[M2C_FIELD(actor, s8 *, 0xF)].v;
    } else {
        M2C_FIELD(actor, u8 *, 0x96) = D_8011B728[M2C_FIELD(actor, s8 *, 0xF)].u;
        M2C_FIELD(actor, u8 *, 0x97) = D_8011B728[M2C_FIELD(actor, s8 *, 0xF)].v;
    }
    M2C_FIELD(actor, s16 *, 0x98) = 0x20;
    M2C_FIELD(actor, u8 *, 0) |= 2;
}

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
/* Calls the handler selected by byte 3, passing the actor and its sub-block at 0x88. */
extern s32 (*D_8011BB84[])();

void func_80111934(u8 *actor) {
    D_8011BB84[actor[3]](actor, actor + 0xcc);
}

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
RODATA_WORDS(D_80100278, "0xF448F76B, 0xF510F2B8, 0x0000F254");
RODATA_WORDS(D_80100284, "0x00000200, 0x00000200, 0x00000200");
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

/* Every eighth tick, throw a randomised debris piece and step it forward. */
void func_8011352C(u8 *work) {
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
                func_801134F0(part);
            }
            M2C_FIELD(work, u16 *, 0x26) = 0;
            work[0xB] = rand() & 3;
        }
    }
}

void func_80031988(void *work);
void func_8011352C(u8 *work);

/* Kind 1 has its own update. Other kinds update until step 2 closes them. */
void func_80113674(u8 *work) {
    if (work[0x3] == 1) {
        func_801134F0(work);
    } else if (work[0x8] != 2) {
        func_8011352C(work);
    } else {
        func_80031988(work);
    }
}

/* Allocates an effect object at the given position and pre-runs it for a few frames. */
u8 *func_801136D4(u16 *position, s8 type, s8 variant, s16 frames, s32 param, u8 flag) {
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
            func_8011352C(work);
        }
    }
    return work;
}

extern void (*D_8011BC6C[])();
extern void (*D_8011BC74[])();

/* Run the handler for the actor's state, or its start-up handler by kind. */
void func_801137DC(u8 *work) {
    void (*handler)();

    if (M2C_FIELD(work, s8 *, 0xD) == 0) {
        handler = D_8011BC74[work[3]];
    } else {
        handler = D_8011BC6C[work[8]];
    }
    handler();
}

/* Sheds a particle every sixteenth frame and frees the emitter after one round. */
void func_80113848(u8 *emitter) {
    u8 *particle;

    if (!(emitter[0xB] & 0xF)) {
        particle = func_80031618();
        particle[0] = 3;
        particle[2] = emitter[0xC];
        particle[3] = emitter[3];
        particle[0xC] = emitter[0xC];
        particle[0xD] = 1;
        particle[0xE] = emitter[0xE];
        *(u16 *)(particle + 0x1C) = *(u16 *)(emitter + 0x1C);
        *(u16 *)(particle + 0x1E) = *(u16 *)(emitter + 0x1E);
        *(u16 *)(particle + 0x20) = *(u16 *)(emitter + 0x20);
        if (*(s8 *)(particle + 0xE) == 7) {
            *(s32 *)(particle + 0x14) = 0x3D48000E;
        } else {
            *(s32 *)(particle + 0x14) = 0x3D48002E;
        }
        *(s32 *)(particle + 0x18) = 0x2E000000;
        particle[0x22] = 0xA0;
        particle[0x23] = 0x60;
        *(s16 *)(particle + 0x24) = 0x10;
        if (particle[3] == 0) {
            particle[0xB] = 0x4E;
        } else {
            particle[0xB] = 0xF0;
        }
    }
    if (emitter[0xB] >= 0x10) {
        func_80031988(emitter);
    }
    emitter[0xB]++;
}

/* Moves the actor's position by a table step while its timer byte is in range, then counts the timer down and advances the state byte at zero. */
extern s32 D_8011BC7C[];

void func_8011396C(void *arg0) {
    u8 *a;
    u8 c;

    a = (u8 *)arg0;
    switch (a[3]) {
    case 0:
        c = a[0xB];
        if (c >= 0x3F) {
            goto add;
        }
        if (c < 0x21) {
            *(s32 *)(a + 0x18) = *(s32 *)(a + 0x18) - (D_8011BC7C[(s8)a[0xE]] << 2);
        }
        break;
    case 1:
        if (a[0xB] < 0xE1) {
            break;
        }
add:
        *(s32 *)(a + 0x18) = *(s32 *)(a + 0x18) + (D_8011BC7C[(s8)a[0xE]] << 3);
        break;
    }
    a[0xB] = a[0xB] - 1;
    if (a[0xB] == 0) {
        a[8] = a[8] + 1;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80113A40);
extern void (*D_8011BCAC[])();
extern void (*D_8011BC9C[])();

/* Run the handler for the actor's state, or its start-up handler by kind. */
void func_80113A60(u8 *work) {
    void (*handler)();

    if (M2C_FIELD(work, s8 *, 0xD) == 0) {
        handler = D_8011BC9C[work[3]];
    } else {
        handler = D_8011BCAC[work[3]];
    }
    handler();
}

/* Emit a puff every few frames, then close. */
void func_80113ACC(u8 *actor) {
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

/* Drift a smoke puff upward while it fades, then free it. */
void func_80113BC4(u8 *work) {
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
void func_80113D00(u8 *emitter) {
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

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80113E24);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80113F64);
/* Drift and fade the puff until its timer runs out. */
void func_8011408C(u8 *actor) {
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
void func_8011413C(u8 *work) {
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
void func_80114268(FadingSpark *spark) {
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

void func_80114324(u8 *work) {
    D_8011BCBC[work[0x8]](work);
}

#include "stage_effect_init.h"
void func_80114360(StageEffect *effect) {
    initStageEffect(effect);
}

/* Fades and grows the effect until its counter runs out, then closes it. */
void func_801145F0(StageEffect *effect) {
    if (--effect->xA.bytes.high == 0) {
        func_80031988(effect);
    } else {
        effect->color += 0xFFDFDFE0;
        effect->x24 += 8;
    }
}

#include "stage_color_fade.h"

/* Brightens a primitive colour in the channel chosen by kind. */
void func_80114654(ColorFade *fade) {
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
void func_80114738(StageEffect *effect) {
    s16 size = effect->x24;

    if (size <= 0) {
        func_80031988(effect);
    } else {
        effect->x24 = size - 8;
        effect->color -= effect->x26;
    }
}

/* Fades and resizes the effect until its counter runs out, then closes it. */
void func_8011478C(StageEffect *effect) {
    if (effect->x9 == 0) {
        func_80031988(effect);
    } else {
        effect->color += 0xFFF5F5F6;
        effect->x24 += effect->variant;
        effect->x9--;
    }
}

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
void *func_8002D464();
extern s32 (*D_8011BE20[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80114E5C(void *arg0) {
    u32 temp_v1;
    void *temp_v0;

    D_8011BE20[M2C_FIELD(arg0, u8 *, 8)]();
    if (M2C_FIELD(arg0, u8 *, 3) != 0) {
        temp_v0 = func_8002D464();
        M2C_FIELD(temp_v0, s32 *, 4) = (s32) M2C_FIELD(arg0, s32 *, 0x18);
        M2C_FIELD(temp_v0, s32 *, 8) = (s32) M2C_FIELD(arg0, s32 *, 0x1C);
        M2C_FIELD(temp_v0, s32 *, 0x10) = (s32) M2C_FIELD(arg0, s32 *, 0x20);
        M2C_FIELD(temp_v0, s32 *, 0xC) = (s32) M2C_FIELD(arg0, s32 *, 0x34);
        M2C_FIELD(temp_v0, s32 *, 0x14) = (s32) M2C_FIELD(arg0, s32 *, 0x38);
        temp_v1 = M2C_FIELD(arg0, u32 *, 0x3C);
        M2C_FIELD(temp_v0, s32 *, 0x1C) = (s32) (temp_v1 & 0xFFFF);
        M2C_FIELD(temp_v0, u32 *, 0x24) = (u32) (temp_v1 >> 0x10);
        M2C_FIELD(temp_v0, s32 *, 0x18) = (s32) M2C_FIELD(arg0, u16 *, 0x24);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80114F1C(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 3) == 0) {
        M2C_FIELD(arg0, u8 *, 0) = (u8) (M2C_FIELD(arg0, u8 *, 0) | 2);
    }
    M2C_FIELD(arg0, s16 *, 0x30) = 0x10;
    M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80114F54(void *arg0) {
    u16 temp_v0;

    M2C_FIELD(arg0, u16 *, 0x1C) = (u16) (M2C_FIELD(arg0, u16 *, 0x1C) + M2C_FIELD(arg0, u16 *, 0x28));
    temp_v0 = M2C_FIELD(arg0, u16 *, 0x2A) + M2C_FIELD(arg0, u16 *, 0x2E);
    M2C_FIELD(arg0, u16 *, 0x2A) = temp_v0;
    M2C_FIELD(arg0, u16 *, 0x1E) = (u16) (M2C_FIELD(arg0, u16 *, 0x1E) + temp_v0);
    M2C_FIELD(arg0, u16 *, 0x20) = (u16) (M2C_FIELD(arg0, u16 *, 0x20) + M2C_FIELD(arg0, u16 *, 0x2C));
    if ((s16) M2C_FIELD(arg0, u16 *, 0x2A) >= 0) {
        M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80114FB4);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80115048);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80115068);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80115270);
void *func_80036294(s8);
extern s8 D_800C1B60;
extern s32 (*D_8011BE48[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80115478(void *arg0) {
    void *temp_a0;

    temp_a0 = func_80036294(M2C_FIELD(arg0, s8 *, 0xC));
    if ((D_800C1B60 != 0xD) || (M2C_FIELD(temp_a0, s8 *, 0xC) != 0)) {
        D_8011BE48[M2C_FIELD(arg0, u8 *, 3)](arg0);
    }
}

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

extern u16 D_800AD168[];
extern PaletteStep *D_8011C054[];

/* Starts the palette animation chosen by the actor kind. */
void func_80116340(PaletteAnim *anim) {
    PaletteStep *step;

    anim->steps = anim->step = D_8011C054[anim->kind];
    anim->duration = anim->step->duration;
    step = anim->steps;
    anim->timer = 0;
    anim->to = &D_800AD168[step->paletteLow + (step->paletteHigh << 8)];
    if (func_80116638(anim) != 0) {
        Close_EVE_WORK(anim);
    }
    anim->pad4[4] = 1;
}

s32 func_80116638(PaletteAnim *anim);
void func_80116444(PaletteAnim *anim);
void Close_EVE_WORK(void *work);

/* Advances the timer. When the delay has passed and func_80116638 reports the
 * end, closes the work. The per-frame update runs either way. */
void func_801163DC(SequenceWork *work) {
    work->timer++;
    if (work->timer > work->delay && func_80116638(work)) {
        Close_EVE_WORK(work);
    }
    func_80116444((PaletteAnim *)work);
}

extern PaletteTarget D_8011C0C0[];

void func_80116444(PaletteAnim *anim) {
    s32 first = D_8011C0C0[anim->kind].first;
    u16 blend = D_8011C0C0[anim->kind].blend;
    s32 count = D_8011C0C0[anim->kind].count;

    writePalette(anim, first, blend, count);
}

extern u16 D_800AD168[];

/* Advance a palette animation to its next step. Returns -1 once it has ended. */
s32 func_80116638(PaletteAnim *anim) {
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

void func_801166EC(u8 *work) {
    D_8011C16C[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80116728);

void func_80116A2C(u8 *work) {
    D_8011C178[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80116A68);
RODATA_FILE(03);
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
extern s16 D_800C1B6C;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80117DD8(void *arg0) {
    if (D_800C1B6C == 0) {
        M2C_FIELD(arg0, s8 *, 9) = 5;
        M2C_FIELD(arg0, s8 *, 0xA) = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80117DFC);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80117E2C);

void func_80117ED0(u8 *work) {
    D_8011C404[work[0x8]](work);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80117F0C(void *arg0) {
    M2C_FIELD(arg0, s8 *, 9) = 0;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    M2C_FIELD(arg0, s8 *, 0xB) = 0;
    M2C_FIELD(arg0, s8 *, 0xC) = 0;
    M2C_FIELD(arg0, s8 *, 0xD) = 0;
    M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
}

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

void func_80118578(u8 *work);
void func_80118580(u8 *work);

/* Runs the setup step first and the update step afterwards. */
void func_80118594(u8 *work) {
    if (work[0x9] == 0) {
        func_80118578(work);
    } else {
        func_80118580(work);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801185D4);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801186E8);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80118730);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80118758(void *arg0) {
    s8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s8 *, 0xD);
    switch (temp_v1) {                              /* irregular */
    case 0:
        M2C_FIELD(arg0, s8 *, 0x448) = 0xD;
        M2C_FIELD(arg0, u8 *, 0xE) = 0U;
        M2C_FIELD(arg0, s8 *, 0xD) = (s8) ((u8) M2C_FIELD(arg0, s8 *, 0xD) + 1);
        return;
    case 1:
        M2C_FIELD(arg0, u8 *, 0xE) = (u8) (M2C_FIELD(arg0, u8 *, 0xE) + 1);
        M2C_FIELD(arg0, s32 *, 0x430) = (s32) (M2C_FIELD(arg0, s32 *, 0x430) + 0xFFFB0000);
        if ((s8) M2C_FIELD(arg0, u8 *, 0xE) == 0x1E) {
            M2C_FIELD(arg0, s8 *, 0xC) = 0;
            M2C_FIELD(arg0, s8 *, 0xD) = 0;
        }
        return;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801187D4(void *arg0) {
    s8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s8 *, 0xD);
    switch (temp_v1) {                              /* irregular */
    case 0:
        M2C_FIELD(arg0, s8 *, 0x448) = 0xC;
        M2C_FIELD(arg0, s8 *, 0xD) = (s8) ((u8) M2C_FIELD(arg0, s8 *, 0xD) + 1);
        return;
    case 1:
        M2C_FIELD(arg0, s32 *, 0x430) = (s32) (M2C_FIELD(arg0, s32 *, 0x430) + 0x50000);
        return;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80118824);
extern s32 (*D_80120314[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80118854(void *arg0) {
    D_80120314[M2C_FIELD(arg0, s8 *, 0xC)]();
    func_80030150(arg0 + 0x428, arg0 + 0x438);
    func_80030150(arg0 + 0x1C, arg0 + 0x14);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801188B4);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80118978);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80118A74);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80118B38);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80118C34);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80118D00);
RODATA_FILE(04);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80118D40);

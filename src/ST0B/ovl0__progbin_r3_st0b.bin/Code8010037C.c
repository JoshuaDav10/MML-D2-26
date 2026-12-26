#include "common.h"
#include "stage_effect_init.h"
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

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80100598);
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

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80101270);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80101480);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80101524);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801016A4);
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
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801028E8);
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

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80102F24);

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

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010355C);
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

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80107A14);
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

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801082B8);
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

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80108C50);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80108D24);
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

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80109038);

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

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80109858);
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

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80109A60);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80109AC8);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80109B68);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80109B78);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80109BB8);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80109C08);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80109CB0);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80109DF4);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80109FA0(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s8 *, 0x89) = (s8) (arg1 & 0x3F);
}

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

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010F1F4);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010F29C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010F34C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010F3B8);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010F498);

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

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010F6F8);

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
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010FB6C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8010FC18);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80110058);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8011010C);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801101EC);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_801102A4);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80110540);
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_8011083C);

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

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80114654);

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

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80116340);

s32 func_80116638(PaletteAnim *anim);
void func_80116444(SequenceWork *work);
void Close_EVE_WORK(void *work);

/* Advances the timer. When the delay has passed and func_80116638 reports the
 * end, closes the work. The per-frame update runs either way. */
void func_801163DC(SequenceWork *work) {
    work->timer++;
    if (work->timer > work->delay && func_80116638(work)) {
        Close_EVE_WORK(work);
    }
    func_80116444(work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80116444);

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
INCLUDE_ASM("config/overlay/splat.us.ST0B/../../../asm/ST0B/ovl0__progbin_r3_st0b.bin/nonmatchings/Code8010037C", func_80118D40);

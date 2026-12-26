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
#include "auto_draft.h"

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

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100B5C(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 8) = 5;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 9) = 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x3C) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 8) = 9;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 9) = 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x5A) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 8) = 6;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 9) = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80100BDC);
M2C_UNK func_8002D320(s32, M2C_UNK, s32);
s32 func_8002D404(s8, M2C_UNK, M2C_UNK, M2C_UNK);
extern s8 D_8012E45E;
extern s8 D_8012E45F;
extern void *D_80137DA0;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100C9C(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x1E) {
        M2C_FIELD(D_80137DA0, s16 *, 0x442) = 0x800;
        M2C_FIELD(D_80137DA0, u8 *, 0) = (u8) (M2C_FIELD(D_80137DA0, u8 *, 0) ^ 2);
        M2C_FIELD(D_80137DA0, s8 *, 0x448) = 0x30;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 8) = 2;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xD) = 9;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xE) = 0xF;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0xAC) {
        func_8002D320(M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s32 *, 0x88), 0x10000F, func_8002D404(D_8012E45E, 0x33, 0x37, 5));
        func_8002D320(M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s32 *, 0x88), 0x120011, func_8002D404(D_8012E45F, 0x33, 0x37, 5));
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80100D90);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80100E08);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010105C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801011A0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80101220);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101228(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        MojiTaskExec2(0, 0xE);
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 8) = 8;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 0xF) = 0;
    }
}

M2C_UNK func_8002D320(s32, M2C_UNK, s32);
s32 func_8002D404(s8, M2C_UNK, M2C_UNK, M2C_UNK);
extern s8 D_8012E45C;
extern s8 D_8012E45D;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010127C(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_8002D320(M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s32 *, 0x88), 0x10000F, func_8002D404(D_8012E45C, 0x33, 0x37, 5));
        func_8002D320(M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s32 *, 0x88), 0x120011, func_8002D404(D_8012E45D, 0x33, 0x37, 5));
        MojiTaskExec2(0, 8);
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xF) = 0;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 8) = 4;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80101330);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801013E0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80101420);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801016E8);
void *func_80031418();
void *func_80031498();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801016F0(void) {
    void *temp_v0;
    void *temp_v0_2;

    temp_v0 = func_80031498();
    if (temp_v0 != NULL) {
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 2) = 9;
        M2C_FIELD(temp_v0, s8 *, 4) = 5;
        M2C_FIELD(temp_v0, s32 *, 0x1C) = 0x072C0000;
        M2C_FIELD(temp_v0, s32 *, 0x20) = 0xFFFF0000;
        M2C_FIELD(temp_v0, s8 *, 3) = 0;
        M2C_FIELD(temp_v0, s8 *, 0xC) = 0;
        M2C_FIELD(temp_v0, s8 *, 0xD) = 0;
        M2C_FIELD(temp_v0, s8 *, 0xE) = 0;
        M2C_FIELD(temp_v0, s8 *, 0xF) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x24) = 0x145F0000;
        func_80030150(temp_v0 + 0x1C, temp_v0 + 0x14);
    }
    temp_v0_2 = func_80031418();
    if (temp_v0_2 != NULL) {
        M2C_FIELD(temp_v0_2, s8 *, 0) = 1;
        M2C_FIELD(temp_v0_2, s8 *, 2) = 0x2A;
        M2C_FIELD(temp_v0_2, s32 *, 0x1C) = 0x07EC0000;
        M2C_FIELD(temp_v0_2, s32 *, 0x20) = 0xFFFF0000;
        M2C_FIELD(temp_v0_2, s8 *, 4) = 0;
        M2C_FIELD(temp_v0_2, s8 *, 3) = 0;
        M2C_FIELD(temp_v0_2, s8 *, 0xC) = 0;
        M2C_FIELD(temp_v0_2, s8 *, 0xD) = 0;
        M2C_FIELD(temp_v0_2, s8 *, 0xE) = 0;
        M2C_FIELD(temp_v0_2, s8 *, 0xF) = 0;
        M2C_FIELD(temp_v0_2, s32 *, 0x24) = 0x145F0000;
        func_80030150(temp_v0_2 + 0x1C, temp_v0_2 + 0x14);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801017C4);
M2C_UNK func_8001E6C0(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK func_8001EAE8(M2C_UNK *);
extern u8 D_800A395A;
extern u8 D_800A395B;
extern M2C_UNK *D_800BC7F0;
extern M2C_UNK D_8012E7FC;
extern M2C_UNK D_8012E874;
extern M2C_UNK D_8012EE28;
extern s8 D_80137DBC;
extern s8 D_80137DF8;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801019DC(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0xB) = (u8) D_800A395A;
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) D_800A395B;
    func_8001E6C0(0, 0, 0);
    D_800BC7F0 = &D_8012E874;
    func_8001EAE8(&D_8012E7FC);
    M2C_FIELD(arg0, M2C_UNK **, 0xA4) = &D_8012EE28;
    M2C_FIELD(arg0, u8 *, 0xB) = 0U;
    M2C_FIELD(arg0, u8 *, 0xA) = 0U;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    D_80137DF8 = 0;
    D_80137DBC = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80101A70);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80101BE4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80101C24);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80101ED0);
extern s8 D_80137DC4;
extern s8 D_80137DC5;
extern s8 D_80137DC6;
extern s8 D_80137DD4;
extern s8 D_80137DD5;
extern s8 D_80137DD6;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101F1C(void *arg0) {
    void *temp_a1;
    void *temp_a2;
    void *temp_a3;

    temp_a3 = M2C_FIELD(arg0, void **, 0x34);
    temp_a1 = M2C_FIELD(arg0, void **, 0x38);
    temp_a2 = M2C_FIELD(arg0, void **, 0x3C);
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(temp_a3, s16 *, 0xA) = 0;
        M2C_FIELD(temp_a1, s16 *, 0xA) = 0;
        M2C_FIELD(temp_a2, s16 *, 0xA) = 0;
        D_80137DBC = 1;
        D_80137DC4 = 0x40;
        D_80137DC5 = 0x40;
        D_80137DC6 = 0x10;
        D_80137DD4 = 0x48;
        D_80137DD5 = 0x48;
        D_80137DD6 = 0x12;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x64) {
        M2C_FIELD(temp_a1, s16 *, 0xA) = 1;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x6C) {
        M2C_FIELD(temp_a3, s16 *, 0xA) = 1;
        M2C_FIELD(temp_a2, s16 *, 0xA) = 1;
    }
}

M2C_UNK func_801028D0(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101FC0(void *arg0) {
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x2C);
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_801028D0(3);
        M2C_FIELD(temp_s0, s8 *, 9) = 0;
        M2C_FIELD(temp_s0, s16 *, 0xA) = 0;
        D_80137DBC = 0;
    }
}

M2C_UNK func_801028D0(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102008(void *arg0) {
    void *temp_s0;
    void *temp_s1;
    void *temp_s2;

    temp_s1 = M2C_FIELD(arg0, void **, 0x34);
    temp_s2 = M2C_FIELD(arg0, void **, 0x38);
    temp_s0 = M2C_FIELD(arg0, void **, 0x3C);
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_801028D0(1);
        M2C_FIELD(temp_s1, s16 *, 0xA) = 2;
        M2C_FIELD(temp_s2, s16 *, 0xA) = 2;
        M2C_FIELD(temp_s0, s16 *, 0xA) = 2;
        D_80137DBC = 1;
        D_80137DC4 = 0x40;
        D_80137DC5 = 0x40;
        D_80137DC6 = 0x10;
        D_80137DD4 = 0x48;
        D_80137DD5 = 0x48;
        D_80137DD6 = 0x12;
    }
}

M2C_UNK func_801028D0(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801020B4(void *arg0) {
    void *temp_s0;
    void *temp_s1;
    void *temp_s2;
    void *temp_s3;

    temp_s0 = M2C_FIELD(arg0, void **, 0x34);
    temp_s1 = M2C_FIELD(arg0, void **, 0x38);
    temp_s2 = M2C_FIELD(arg0, void **, 0x3C);
    temp_s3 = M2C_FIELD(arg0, void **, 0x2C);
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_801028D0(3);
        M2C_FIELD(temp_s0, s8 *, 8) = 2;
        M2C_FIELD(temp_s1, s8 *, 8) = 2;
        M2C_FIELD(temp_s2, s8 *, 8) = 2;
        M2C_FIELD(temp_s3, s16 *, 0xA) = 1;
        D_80137DBC = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102130(void *arg0) {
    void *temp_v1;

    temp_v1 = M2C_FIELD(arg0, void **, 0x2C);
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(temp_v1, s8 *, 9) = 0;
        M2C_FIELD(temp_v1, s16 *, 0xA) = 2;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80102150);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010216C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102188(void *arg0) {
    u8 *temp_v1;
    void *temp_a1;

    temp_a1 = M2C_FIELD(arg0, void **, 0x24);
    temp_v1 = M2C_FIELD(arg0, u8 **, 0x2C);
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        *temp_v1 &= 0xFD;
        M2C_FIELD(temp_a1, s8 *, 9) = 1;
        M2C_FIELD(temp_a1, s16 *, 0xA) = 0;
        func_801028D0(1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801021D4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801021F4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80102374);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801023AC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010249C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801024FC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80102588);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102854(void *arg0) {
    void *temp_a1;
    void *temp_s0;

    temp_a1 = M2C_FIELD(arg0, void **, 0x2C);
    temp_s0 = M2C_FIELD(arg0, void **, 0x30);
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(temp_a1, s8 *, 0xD) = 1;
        M2C_FIELD(temp_a1, u8 *, 0xE) = (u8) (M2C_FIELD(temp_a1, u8 *, 0xE) + 1);
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x122) {
        func_8003187C(temp_a1, temp_a1);
        M2C_FIELD(temp_s0, s8 *, 0xF) = 1;
    }
}

extern s8 D_800B5318;
extern s8 D_800B5319;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801028B8(void) {
    D_800B5318 = 0;
    D_800B5319 = 0;
}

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
M2C_UNK func_8001EAE8(M2C_UNK *);
M2C_UNK func_80103744();
extern M2C_UNK D_8012EF3C;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801036C8(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_80103744();
    }
    if (M2C_FIELD(arg0, u8 *, 7) == 1) {
        func_8001EAE8(&D_8012EF3C);
        M2C_FIELD(arg0, u8 *, 7) = (u8) (M2C_FIELD(arg0, u8 *, 7) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80103734);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010373C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_80103744(void *arg0) {
    void *temp_v0;
    void *temp_v1;

    temp_v1 = M2C_FIELD(arg0, void **, 0x24);
    M2C_FIELD(temp_v1, u8 *, 8) = (u8) (M2C_FIELD(temp_v1, u8 *, 8) + 1);
    temp_v0 = M2C_FIELD(arg0, void **, 0x24);
    M2C_FIELD(temp_v0, s8 *, 9) = 0;
    return (s32) temp_v0;
}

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
extern u8 *D_80138038[];
s32 Sce_flag_off(s32);
s32 Sce_flag_test(s32);

// Each time scenario flag 0x606 is raised, clear it and send the other object to its next step.
void func_8010573C(u8 *work) {
    u8 *other = D_80138038[0];

    switch (M2C_FIELD(work, s8 *, 2)) {
    case 0:
        if (Sce_flag_test(0x606)) {
            Sce_flag_off(0x606);
            other[9] = 1;
            M2C_FIELD(other, s16 *, 0xA) = 0;
            work[2]++;
        }
        break;
    case 1:
        if (Sce_flag_test(0x606)) {
            Sce_flag_off(0x606);
            other[9] = 0;
            M2C_FIELD(other, s16 *, 0xA) = 0;
            work[2]++;
        }
        break;
    case 2:
        if (Sce_flag_test(0x606)) {
            Sce_flag_off(0x606);
            other[9] = 2;
            M2C_FIELD(other, s16 *, 0xA) = 0;
            work[2]++;
        }
        break;
    case 3:
        if (Sce_flag_test(0x606)) {
            Sce_flag_off(0x606);
            other[9] = 3;
            M2C_FIELD(other, s16 *, 0xA) = 0;
            work[2]++;
        }
        break;
    case 4:
        break;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010582C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80105944);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80105AA8);
M2C_UNK func_8001EC0C();
M2C_UNK func_8001F070();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80105BF0(void) {
    func_8001EC0C();
    func_8001F070();
}

#include "stage_st03_model_set.h"
extern u8 *D_800C4C6C[];
extern u32 D_8012F454;
extern St03ModelSet D_80130668[];
extern u8 *D_80138038[];

/* Loads every model of a set, records its pointer and marks its slot bit. */
void func_80105C18(s8 set) {
    St03ModelSet *models;
    s16 i;
    s32 id;
    u8 *model;

    models = &D_80130668[set];
    D_8012F454 = 0;
    for (i = 0; i < models->count; i++) {
        id = models->entries[i].id;
        func_8001EAE8(&models->entries[i]);
        model = D_80138038[id] = D_800C4C6C[id];
        model[6] &= 0xDF;
        D_8012F454 |= 0x80000000 >> id;
    }
}

extern u32 D_8012F454;
extern u8 *D_80138038[];
s32 func_8002FE74(u8);
typedef void (*QueuedFn_80103BA0)(u8 *);

/* Runs the handler of every object queued in the bit mask. */
void func_80105D08(void) {
    s32 i;
    u8 *obj;
    s32 kind;

    for (i = 0; D_8012F454 != 0; i++) {
        if (D_8012F454 & (0x80000000 >> i)) {
            obj = D_80138038[i];
            kind = func_8002FE74(obj[1]);
            switch (kind) {
            case 0x20:
                obj[8] = 2;
                (*(QueuedFn_80103BA0 ***)0x1F800058)[obj[2]][obj[4]](obj);
                break;
            case 0x60:
                obj[8] = 2;
                (*(QueuedFn_80103BA0 **)0x1F800060)[obj[2]](obj);
                break;
            }
            D_8012F454 &= ~(0x80000000 >> i);
        }
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80105E2C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80105F2C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010602C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80106074);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80106098);
RODATA_FILE(01);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801060D4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80106514);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010651C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80106524);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80106564);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80106670);
M2C_UNK func_80017C30(M2C_UNK);
M2C_UNK func_8001E6C0(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK func_8001EAE8(M2C_UNK *);
M2C_UNK func_8001F158();
extern s16 D_80098A72;
extern s32 D_800B55D8;
extern s32 D_800B55DC;
extern s32 D_800B55E0;
extern s16 D_800B55E8;
extern s16 D_800B55EA;
extern s16 D_800B55EC;
extern s16 D_800B55F2;
extern M2C_UNK D_80130774;
extern M2C_UNK D_80130788;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801066D4(void *arg0) {
    if (D_80098A72 == 0) {
        func_8001EAE8(&D_80130774);
        D_800B55E8 = -0x100;
        D_800B55EA = -1;
        D_800B55EC = 0xB00;
        D_800B55D8 = 0xFF000000;
        D_800B55DC = 0xFFFF0000;
        D_800B55E0 = 0x0B000000;
        D_800B55F2 = 0x200;
        M2C_FIELD(arg0, s8 *, 7) = 1;
        func_8001E6C0(0, 0, 0);
        D_800BC7F0 = &D_80130788;
        func_80017C30(1);
        func_8001F158();
    }
}

M2C_UNK func_8001F158();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801067A0(void *arg0) {
    if (D_80098A72 == 0) {
        M2C_FIELD(arg0, s8 *, 0xA) = 1;
        func_8001F158();
    }
}

M2C_UNK func_8001F158();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801067D0(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 1) {
        MojiTaskExec2(0, 0x79);
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xE) = 8;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xD) = 1;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x3D) {
        func_8001F158();
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80106840);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010689C);
M2C_UNK Obj_work_flag_change(M2C_UNK, M2C_UNK);
M2C_UNK Sce_flag_off(M2C_UNK);
extern M2C_UNK D_801307FC;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801068A4(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0xA4) = &D_801307FC;
    M2C_FIELD(arg0, s8 *, 0xB) = 0;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s8 *, 7) = 0;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    Obj_work_flag_change(0x56, 5);
    Sce_flag_off(0x246);
}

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

s32 func_80048E18(M2C_UNK *);
M2C_UNK func_80105E2C(M2C_UNK);
s32 func_80107D68();
extern M2C_UNK D_80130984;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80107054(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        if (!(func_80107D68() & 0xFF)) {
            func_80105C18(8);
            if (func_80048E18(&D_80130984) == 0x100) {
                func_80105E2C(3);
            }
        }
        M2C_FIELD(arg0, u8 *, 4) = 0xFFU;
    }
}

void func_801070D0(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80105C18(7);
        func_80105C18(24);
        evp->x4 = 0xFF;
    }
}

s32 func_80048E18(M2C_UNK *);
M2C_UNK func_80105E2C(M2C_UNK);
s32 func_80107D68();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010711C(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        if (!(func_80107D68() & 0xFF)) {
            func_80105C18(9);
            if (func_80048E18(&D_80130984) == 0x100) {
                func_80105E2C(7);
            }
        }
        M2C_FIELD(arg0, u8 *, 4) = 0xFFU;
    }
}

void func_80107198(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80105C18(11);
        evp->x4 = 0xFF;
    }
}

s32 func_80048E18(M2C_UNK *);
M2C_UNK func_80105E2C(M2C_UNK);
s32 func_80107D68();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801071DC(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        if (!(func_80107D68() & 0xFF)) {
            func_80105C18(9);
            if (func_80048E18(&D_80130984) == 0x100) {
                func_80105E2C(7);
            }
        }
        M2C_FIELD(arg0, u8 *, 4) = 0xFFU;
    }
}

void func_80107258(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80105C18(11);
        evp->x4 = 0xFF;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010729C);
s32 func_80048E18(M2C_UNK *);
M2C_UNK func_80105E2C(M2C_UNK);
s32 func_80107D68();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801072A4(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        if (!(func_80107D68() & 0xFF)) {
            func_80105C18(10);
            if (func_80048E18(&D_80130984) == 0x100) {
                func_80105E2C(8);
            }
        }
        M2C_FIELD(arg0, u8 *, 4) = 0xFFU;
    }
}

void func_80107320(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80105C18(12);
        evp->x4 = 0xFF;
    }
}

s32 func_80048E18(M2C_UNK *);
M2C_UNK func_80105E2C(M2C_UNK);
s32 func_80107D68();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80107364(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        if (!(func_80107D68() & 0xFF)) {
            func_80105C18(10);
            if (func_80048E18(&D_80130984) == 0x100) {
                func_80105E2C(8);
            }
        }
        M2C_FIELD(arg0, u8 *, 4) = 0xFFU;
    }
}

void func_801073E0(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80105C18(12);
        func_80105C18(25);
        evp->x4 = 0xFF;
    }
}

s32 func_80048E18(M2C_UNK *);
M2C_UNK func_80105E2C(M2C_UNK);
s32 func_80107D68();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010742C(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        if (!(func_80107D68() & 0xFF)) {
            func_80105C18(0xD);
            if (func_80048E18(&D_80130984) == 0x100) {
                func_80105E2C(0);
            }
        }
        M2C_FIELD(arg0, u8 *, 4) = 0xFFU;
    }
}

void func_801074A8(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80105C18(14);
        func_80105C18(25);
        evp->x4 = 0xFF;
    }
}

s32 func_80048E18(M2C_UNK *);
M2C_UNK func_80105E2C(M2C_UNK);
s32 func_80107D68();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801074F4(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        if (!(func_80107D68() & 0xFF)) {
            func_80105C18(0xD);
            if (func_80048E18(&D_80130984) == 0x100) {
                func_80105E2C(0);
            }
        }
        M2C_FIELD(arg0, u8 *, 4) = 0xFFU;
    }
}

void func_80107570(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_80105C18(14);
        evp->x4 = 0xFF;
    }
}

s32 Sce_flag_test(M2C_UNK);
s32 func_80048E18(M2C_UNK *);
M2C_UNK func_80105E2C(M2C_UNK);
s32 func_80107D68();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801075B4(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        if (!(func_80107D68() & 0xFF)) {
            func_80105C18(0xF);
            if (func_80048E18(&D_80130984) == 0x100) {
                func_80105E2C(0);
            }
        }
        if ((Sce_flag_test(0x209) != 0) && (Sce_flag_test(0x211) == 0)) {
            func_80105E2C(5);
            func_80105E2C(6);
        }
        M2C_FIELD(arg0, u8 *, 4) = 0xFFU;
    }
}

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

s32 Sce_flag_test(M2C_UNK);
s32 func_80048E18(M2C_UNK *);
M2C_UNK func_80105E2C(M2C_UNK);
s32 func_80107D68();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801076E8(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        if (!(func_80107D68() & 0xFF)) {
            func_80105C18(0x11);
            if (func_80048E18(&D_80130984) == 0x100) {
                func_80105E2C(0);
            }
        }
        if ((Sce_flag_test(0x209) != 0) && (Sce_flag_test(0x211) == 0)) {
            func_80105E2C(5);
            func_80105E2C(6);
        }
        M2C_FIELD(arg0, u8 *, 4) = 0xFFU;
    }
}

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

s32 Sce_flag_test(M2C_UNK);
s32 func_80048E18(M2C_UNK *);
M2C_UNK func_80105E2C(M2C_UNK);
s32 func_80107D68();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010781C(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        if (!(func_80107D68() & 0xFF)) {
            func_80105C18(0x13);
            if (func_80048E18(&D_80130984) == 0x100) {
                func_80105E2C(0);
            }
        }
        if ((Sce_flag_test(0x209) != 0) && (Sce_flag_test(0x211) == 0)) {
            func_80105E2C(5);
            func_80105E2C(6);
        }
        M2C_FIELD(arg0, u8 *, 4) = 0xFFU;
    }
}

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

s32 Sce_flag_test(M2C_UNK);
M2C_UNK func_80105E2C(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80107950(void *arg0) {
    M2C_UNK var_a0;

    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        func_80105C18(0x15);
        if (Sce_flag_test(0x234) != 0) {
            func_80105E2C(5);
            var_a0 = 7;
        } else {
            func_80105E2C(4);
            var_a0 = 6;
        }
        func_80105E2C(var_a0);
        Sce_flag_on(0x6F);
        M2C_FIELD(arg0, u8 *, 4) = 0xFFU;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801079D0);

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_80107CC8(void *arg0) {
    M2C_FIELD(arg0, s8 *, 4) = 0;
    Sce_flag_on(0x1FF);
    return 0;
}

void *func_80031418();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80107CEC(void) {
    s8 temp_v0;
    s8 var_s0;
    void *temp_v0_2;

    var_s0 = 0;
    do {
        temp_v0_2 = func_80031418();
        if (temp_v0_2 != NULL) {
            M2C_FIELD(temp_v0_2, s8 *, 0) = 1;
            M2C_FIELD(temp_v0_2, s8 *, 2) = 0x32;
            M2C_FIELD(temp_v0_2, s8 *, 4) = 0;
            M2C_FIELD(temp_v0_2, s8 *, 3) = 0;
            M2C_FIELD(temp_v0_2, s8 *, 0xC) = var_s0;
        }
        temp_v0 = var_s0 + 1;
        var_s0 = temp_v0;
    } while (temp_v0 < 2);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80107D68);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80107DB4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80107E08);
#include "stage_st03_carry.h"

extern u8 **D_80098844;
void func_8002F9C4(s32, s32);
void func_800322A8(void *, s32, s32);
UpdateActor *func_80031518(void);
s32 func_80048E6C(u8 *);

/* Sets up the enemy according to its spawn variant, with its carried object. */
void func_80107FF0(UpdateActor *actor) {
    St03CarryState *state = (St03CarryState *)((u8 *)actor + 0x348);
    s32 y;
    s32 health;

    actor->flags |= 2;
    if ((((u8 *)actor)[3] & 0xF0) != 0x50) {
        actor->rot.x = 0;
        actor->rot.z = 0;
        actor->rot.y = (((u8 *)actor)[0xC] << 9) & 0xE00;
    }
    ((u8 *)actor)[0xC] &= 0xF0;
    *(s32 *)(((u8 *)actor) + 0x64) = 0;
    func_8002F9C4((s32)actor, 0);
    *(s32 *)(((u8 *)actor) + 0x158) = 0x2000200;
    *(s32 *)(((u8 *)actor) + 0x15C) = 0x200;
    state->flags = 0xE;
    *(s32 *)(((u8 *)actor) + 0x34C) = 0;
    *(s32 *)(((u8 *)actor) + 0x350) = 0;
    *(s32 *)(((u8 *)actor) + 0x35C) = 0;
    *(s32 *)(((u8 *)actor) + 0x360) = 0;
    func_80036478(((u8 *)actor) + 0x36C, 0, -0x60);
    *(s32 *)(((u8 *)actor) + 0x37C) = 0x7FFFFFFF;
    health = D_80098844[((u8 *)actor)[2]][8];
    *(s32 *)(((u8 *)actor) + 0x78) = 0;
    *(s16 *)(((u8 *)actor) + 0x6E) = health;
    *(s16 *)(((u8 *)actor) + 0xB0) = health;
    *(s16 *)(((u8 *)actor) + 0xB2) = health;
    if ((((u8 *)actor)[3] & 0xF0) != 0x50) {
        y = func_80048E6C(((u8 *)actor));
        actor->pos.y = y;
        actor->fixed.y = y << 16;
    }
    actor->routine = 1;
    switch (((u8 *)actor)[3] & 0xF0) {
    case 0:
        actor->step = 0;
        func_800322A8(actor, 0, 0);
        break;
    case 0x10:
        actor->step = 0xE;
        func_800322A8(actor, 1, 0);
        break;
    case 0x20:
        actor->step = 0xD;
        func_800322A8(actor, 0xC, 0);
        break;
    case 0x30:
        actor->step = 0x10;
        actor->flags &= 0xFD;
        state->flags = (state->flags & 0xFFF9) | 0x20;
        func_800322A8(actor, 0xA, 0);
        break;
    case 0x40:
        actor->step = 0xF;
        ((u8 *)actor)[0xD] = 0;
        actor->flags &= 0xFD;
        state->flags = (state->flags & 0xFFF9) | 0x20;
        func_800322A8(actor, 0, 0);
        break;
    case 0x50:
        actor->step = 0xB;
        func_800322A8(actor, 0x25, 0);
        break;
    }
    ((u8 *)actor)[3] &= 0xF;
    *(u16 *)(((u8 *)actor) + 0xA) = 0;
    if (*(s8 *)(((u8 *)actor) + 0xC) != 0) {
        state->child = func_80031518();
        if (state->child != 0) {
            state->child->flags = 1;
            state->child->kind = 6;
            ((u8 *)state->child)[3] = 0x80;
            state->child->pos.x = actor->pos.x;
            state->child->pos.y = actor->pos.y - 0x64;
            state->child->pos.z = actor->pos.z;
            state->child->fixed.x = state->child->pos.x << 16;
            state->child->fixed.y = state->child->pos.y << 16;
            state->child->fixed.z = state->child->pos.z << 16;
            state->child->routine = 4;
            *(s32 *)((u8 *)state->child + 0x9C) = 0x20;
            *(s32 *)((u8 *)state->child + 0xA0) = 0x10;
        }
    }
    actor->x15E = 0x4210;
}

RODATA_WORDS(D_801002E0, "0x0000FF00, 0x00001B00");
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80108324);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80108590(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xC) != 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x380), s8 *, 8) = 0;
    }
    func_80031824(arg0);
}

void func_8002FEA4(void *, s32, s32, s32);
u8 *func_80031618(void);
void func_80047148(void *, void *);
s32 func_8004B414(void *);

/* Bursts into pieces, then bounces and flickers until gone. */
void func_801085CC(u8 *actor) {
    u8 *state = actor + 0x348;
    u8 *piece;
    s16 i;
    u16 *src;
    s32 t;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        *(s16 *)(actor + 0x34C) = 0x40;
        *(s16 *)(actor + 0x4E) = 0x40;
        *(u16 *)(actor + 0x348) &= 0xFFFD;
        *(s16 *)(actor + 0x34E) = 0;
        actor[0xC] = 0;
        actor[0xAC] = 0;
        *(s16 *)(actor + 0x4C) = 0x30;
        for (i = 0; i < 6; i++) {
            piece = func_80031618();
            if (piece == 0) {
                break;
            }
            piece[0] = 3;
            piece[2] = 0x83;
            src = (u16 *)(actor + i * 8 + 0x180);
            *(u16 *)(piece + 0x1C) = src[0];
            *(u16 *)(piece + 0x1E) = src[1];
            *(u16 *)(piece + 0x20) = src[2];
        }
        ((s8 *)actor)[0xFB] = -1;
        ((s8 *)actor)[0x103] = -1;
        ((s8 *)actor)[0x107] = -1;
        ((s8 *)actor)[0x10B] = -1;
        ((s8 *)actor)[0x10F] = -1;
        func_80047148(actor, actor + 0x180);
    case 1:
        t = *(u16 *)(state + 4) - 1;
        *(u16 *)(state + 4) = t;
        if ((s16)t <= 0) {
            actor[0xA] = 2;
        } else {
            *(s16 *)(actor + 0x46) = (*(u16 *)(actor + 0x4C) - t) * 2;
        }
    case 2:
        actor[0] |= 2;
        *(u16 *)(state + 6) = (*(u16 *)(state + 6) + 1) & 3;
        if (*(s16 *)(actor + 0x6E) <= 0 && *(u16 *)(state + 6) == 0) {
            actor[0] &= 0xFD;
        }
        func_8002FEA4(actor, 0, *(s16 *)(actor + 0x46) << 4, 0);
        *(u16 *)(actor + 0x16) -= 0x34;
        *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
        if (func_8004B414(actor) & 0x1000) {
            if (++actor[0xB] == 3) {
                *(s16 *)(state + 4) = 0x16;
                actor[0xA] = 3;
            } else {
                actor[0xA] = 1;
                actor[0] |= 2;
                *(s16 *)(actor + 0x4C) >>= 1;
                *(s16 *)(actor + 0x4E) >>= 1;
                *(s16 *)(state + 4) = *(s16 *)(actor + 0x4E);
            }
        }
        *(u16 *)(actor + 0x16) += 0x34;
        *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
        break;
    case 3:
        actor[0] ^= 2;
        if (--*(s16 *)(actor + 0x34C) < 0) {
            *(u16 *)(actor + 0x348) |= 1;
        }
        break;
    }
}

#include "stage_st03_part_actor.h"

/* Waits two seconds, then raises the done flag. */
void func_80108888(St03PartActor *actor) {
    St03PartState *state = &actor->state;

    switch (actor->phase) {
    case 0:
        actor->state.timer = 0x78;
        actor->phase = 1;
        actor->action = 0;
    case 1:
        if (--state->timer < 0) {
            state->flags |= 1;
        }
        break;
    }
}

#include "stage_st03_walker.h"

/* Walks along a turning path until the timer runs out. */
void func_801088F4(St03Walker *actor) {
    St03WalkState *state = &actor->state;

    switch (actor->phase) {
    case 0:
        actor->phase = 1;
        actor->action = 1;
        actor->state.timer = 0x5A;
    case 1:
        if (--state->timer < 0) {
            state->flags |= 1;
        } else {
            actor->rot.y = (actor->rot.y + actor->turn) & 0xFFF;
            func_8002FEA4(actor, 0x30, 0, 0);
            st03WalkGround(actor);
        }
        break;
    }
}

/* Walks straight ahead until the timer runs out. */
void func_80108A54(St03Walker *actor) {
    St03WalkState *state = &actor->state;

    switch (actor->phase) {
    case 0:
        actor->phase = 1;
        actor->action = 0xA;
        actor->state.timer = 0xF;
    case 1:
        if (--state->timer < 0) {
            state->flags |= 1;
        } else {
            func_8002FEA4(actor, 0x80, 0, 0);
            st03WalkGround(actor);
        }
        break;
    }
}

extern struct PL_WORK2 Player_work;
s16 func_80031BEC(void *, void *, s16, s16);
s32 func_80031E60(void *, s32, s32, void *, s32, s32);

/* Prowls while turning toward the player and starts an attack when lined up. */
void func_80108BA4(St03Walker *actor) {
    St03WalkState *state = &actor->state;
    St03Walker *player = (St03Walker *)&Player_work;
    s16 delta;

    switch (actor->phase) {
    case 0:
        actor->phase = 1;
        actor->forward = 8;
        actor->turn = 0x10;
        if (actor->xC != 0) {
            actor->state.range = 0x80000;
            actor->action = 9;
        } else {
            actor->state.range = 0x8000;
            actor->action = 2;
        }
    case 1:
        if (!(state->flags & 0x10)) {
            state->flags |= 1;
        } else if (func_80031E60(&player->fixed, player->rot.y, 0x800, &actor->fixed, actor->rot.y, 0x400)) {
            actor->turn = 0x80;
            actor->step = 5;
            *(u16 *)&actor->phase = 0;
            actor->action = actor->prevAction;
        } else {
            delta = ((s32 (*)(void *, void *, s32, s32))func_80031BEC)(&actor->pos, &player->pos, actor->rot.y, (s16)actor->turn);
            if ((delta >= 0 ? delta < 0x10 : -delta < 0x10) && actor->x80 < state->range) {
                if (actor->xC != 0) {
                    actor->step = 6;
                } else {
                    actor->step = 7;
                }
                *(u16 *)&actor->phase = 0;
                actor->action = actor->prevAction;
            } else {
                actor->rot.y = (actor->rot.y + delta) & 0xFFF;
                func_8002FEA4(actor, actor->forward << 4, 0, 0);
                st03WalkGround(actor);
            }
        }
        break;
    }
}

/* Runs toward the player, attacking when lined up and in range. */
void func_80108DFC(St03Walker *actor) {
    St03WalkState *state = &actor->state;
    St03Walker *player = (St03Walker *)&Player_work;
    s16 delta;
    s32 hit;
    s32 y;

    switch (actor->phase) {
    case 0:
        actor->phase = 1;
        actor->forward = 0xC;
        actor->turn = 0x18;
        actor->action = 9;
        if (actor->xC != 0) {
            actor->state.range = 0x80000;
        } else {
            actor->state.range = 0x8000;
        }
    case 1:
        if (!(state->flags & 0x10)) {
            state->flags |= 1;
            break;
        }
        delta = func_80031BEC(&actor->pos, &player->pos, actor->rot.y, (s16)actor->turn);
        if ((s16)__builtin_abs(delta) < 0x10 && actor->x80 < state->range) {
            if (actor->xC != 0) {
                actor->step = 6;
            } else {
                actor->step = 7;
            }
            *(u16 *)&actor->phase = 0;
            actor->action = actor->prevAction;
            break;
        }
        actor->rot.y = (actor->rot.y + func_80031BEC(&player->pos, &actor->pos, actor->rot.y, (s16)actor->turn)) & 0xFFF;
        func_8002FEA4(actor, actor->forward << 4, 0, 0);
        hit = func_8004B414(actor);
        y = func_80048E6C((u8 *)actor);
        actor->pos.y = y;
        actor->fixed.y = y << 16;
        if (actor->pos.y - actor->prevPos.y > 0x10) {
            actor->step = 0xC;
            *(u16 *)&actor->phase = 0;
            actor->pos = actor->prevPos;
            actor->fixed = actor->prevFixed;
        } else if (hit & 0xF00) {
            actor->rot.y = (actor->rot.y + 0x800) & 0xFFF;
        } else if (!(state->pad2 & 0x1FF)) {
            actor->step = 0xA;
            *(u16 *)&actor->phase = 0;
        }
        break;
    }
}

/* Keeps turning until the part timer runs out, then raises the done flag. */
void func_80109028(St03PartActor *actor) {
    St03PartState *state = &actor->state;

    switch (actor->phase) {
    case 0:
        actor->phase = 1;
        actor->action = 1;
        actor->state.x8 = 0;
    case 1:
        if (--state->timer < 0) {
            state->flags |= 1;
        } else {
            actor->angle = (actor->angle + actor->turn) & 0xFFF;
        }
        break;
    }
}

extern M2C_UNK D_800B51C4;

/* Turns toward or away from a fixed point until aligned. */
void func_801090AC(u8 *actor) {
    u16 *state = (u16 *)(actor + 0x348);
    s16 delta;

    switch (actor[0xA]) {
    case 0:
        actor[0xAC] = 1;
        actor[0xA] = 1;
        *(s16 *)(actor + 0x350) = 0;
    case 1:
        if (actor[3] < 2 && *(s8 *)(actor + 0xC) == 0) {
            delta = func_80031BEC(&D_800B51C4, actor + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x66));
        } else {
            delta = func_80031BEC(actor + 0x14, &D_800B51C4, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x66));
        }
        if (delta == 0) {
            *state |= 1;
        } else {
            *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + delta) & 0xFFF;
        }
        break;
    }
}

/* Winds up, launches the child part, then raises the done flag. */
void func_80109198(St03PartActor *actor) {
    St03PartState *state = &actor->state;

    switch (actor->phase) {
    case 0:
        actor->state.timer = 0xF;
        actor->action = 0x30;
        actor->phase = 1;
        actor->state.x8 = 0;
    case 1:
        if (--state->timer < 0) {
            state->child->routine = 0;
            state->child->angle = actor->angle;
            state->child->x9C = 0x20;
            state->child->xA0 = 0x10;
            actor->xC = 0;
            state->timer = 8;
            actor->phase = 2;
    case 2:
            if (--state->timer < 0) {
                state->flags |= 1;
            }
        }
        break;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80109288);
#include "stage_st03_leaper.h"

/* Two timed poses before raising the done flags. */
void func_80109510(St03Leaper *actor) {
    St03LeapState *state = &actor->state;

    switch (actor->phase) {
    case 0:
        actor->state.timer = 0xA;
        actor->phase = 1;
        actor->action = 0x20;
        actor->state.x8 = 0;
        actor->x110 = 7;
        actor->state.flags &= 0xFFF7;
    case 1:
        if (--state->timer < 0) {
            state->timer = 0xA;
            actor->action = 8;
            actor->x110 = 6;
        }
    case 2:
        if (--state->timer < 0) {
            state->flags |= 9;
        }
        break;
    }
}

/* Leaps forward in an arc, lands and recovers, blinking while airborne. */
void func_801095E0(St03Leaper *actor) {
    St03LeapState *state = &actor->state;
    s32 hit;
    s32 t;
    s32 r;

    switch (actor->phase) {
    case 0:
        actor->state.timer = 4;
        actor->phase = 1;
        actor->action = 0x21;
        actor->forward = 0xD;
        actor->rise = -0x18;
        actor->state.flags &= 0xFFF7;
        actor->rot.y &= 0xFFF;
        actor->state.x8 = 0;
        actor->x110 = 7;
        if (actor->xC != 0) {
            actor->state.child->routine = 0;
            actor->state.child->angle = actor->rot.y;
            actor->state.child->x9C = 0x20;
            actor->state.child->xA0 = 0x10;
            actor->xC = 0;
        }
    case 1:
        if (--state->timer >= 0) {
            if (state->timer < 2) {
                func_8002FEA4(actor, actor->forward, actor->rise, 0);
                func_8004B414(actor);
            }
            break;
        }
        state->timer = 7;
        actor->phase = 2;
        actor->action = 0x22;
    case 2:
        t = (u16)state->timer - 1;
        r = 4 - t;
        state->timer = t;
        actor->rise = r * 8;
        func_8002FEA4(actor, actor->forward << 4, (s16)(r * 8) << 4, 0);
        hit = func_8004B414(actor);
        if (hit != 0) {
            if (hit & 0xF00) {
                actor->forward = 0;
            }
            if ((hit & 0x1000) && state->timer <= 0) {
                state->timer = 0x12;
                actor->phase = 3;
                actor->action = 0x23;
            }
        }
        break;
    case 3:
        if (--actor->state.timer < 0) {
            actor->state.flags |= 1;
            actor->x110 = 6;
            actor->state.flags |= 8;
        }
        break;
    }
    actor->flags |= 2;
    state->blink = (state->blink + 1) & 3;
    if (actor->x6E <= 0 && state->blink == 0) {
        actor->flags &= 0xFD;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010984C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80109AE4);
/* Steps through three timed poses, finishing early when interrupted. */
void func_80109D44(u8 *actor) {
    u16 *flags = (u16 *)(actor + 0x348);
    s16 *timer;

    switch (actor[0xA]) {
    case 0:
        *(s16 *)(actor + 0x34C) = 0xE;
        actor[0xA] = 1;
        *(s16 *)(actor + 0x350) = 0;
        actor[0xAC] = 0xC;
    case 1:
        if (--*(s16 *)&flags[2] >= 0) {
            break;
        }
        flags[2] = (flags[1] & 0x1F) + 8;
        actor[0xA] = 2;
        actor[0xAC] = 0xD;
    case 2:
        if (--*(s16 *)&flags[2] >= 0) {
            break;
        }
        flags[2] = 7;
        actor[0xA] = 3;
        actor[0xAC] = 0xE;
    case 3:
        if (--*(s16 *)&flags[2] < 0) {
            flags[0] |= 1;
        }
        break;
    }
    if (flags[0] & 0x10) {
        actor[0xD] = 0;
        flags[0] |= 1;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80109E70(u8 *arg0) {
    *arg0 &= 0xFD;
}

// Sinks for eight frames, waits, then rises for eight frames and stops being drawn as solid.
void func_80109E84(UpdateActor *actor) {
    UpdateState *state = &actor->state;

    switch (actor->padA[0]) {
    case 1:
        actor->padA[0] = 2;
        actor->action = 0x11;
        actor->flags |= 2;
        M2C_FIELD(state, s16 *, 4) = 8;
        M2C_FIELD(state, s16 *, 8) = 0;
        M2C_FIELD(actor, s8 *, 0x10B) = -1;
        M2C_FIELD(actor, s8 *, 0x10F) = -1;
        /* fall through */
    case 2:
        M2C_FIELD(state, s16 *, 4)--;
        if (M2C_FIELD(state, s16 *, 4) < 0) {
            actor->padA[0] = 3;
            actor->action = 10;
        } else {
            actor->pos.y -= 4;
        }
        break;
    case 4:
        actor->padA[0] = 5;
        actor->action = 0x11;
        M2C_FIELD(state, s16 *, 4) = 8;
        /* fall through */
    case 5:
        M2C_FIELD(state, s16 *, 4)--;
        if (M2C_FIELD(state, s16 *, 4) < 0) {
            actor->padA[0] = 6;
            actor->flags &= ~2;
        } else {
            actor->pos.y += 8;
        }
        break;
    case 0:
    case 3:
        break;
    }
}

/* Spawns a carried object, turns toward the target with it, then throws it. */
void func_80109F84(UpdateActor *actor) {
    St03CarryState *state = (St03CarryState *)((u8 *)actor + 0x348);

    switch (((u8 *)actor)[0xA]) {
    case 0:
        ((u8 *)actor)[0xD] = 0;
        state->child = func_80031518();
        if (state->child == 0) {
            actor->step = 0xF;
            *(u16 *)((u8 *)actor + 0xA) = 0;
            ((u8 *)actor)[0xD] = 1;
            break;
        }
        state->child->flags = 1;
        state->child->routine = 4;
        state->child->kind = 6;
        ((u8 *)state->child)[3] = 0x80;
        actor->action = 0x30;
        state->timer = 0xF;
        ((u8 *)actor)[0xA] = 1;
        state->x8 = 0;
        ((s8 *)actor)[0x10B] = -1;
        ((s8 *)actor)[0x10F] = -1;
        actor->flags |= 2;
    case 1:
        if (--state->timer >= 0) {
            actor->rot.y = (actor->rot.y + ((s32 (*)(void *, void *, s32, s32))func_80031BEC)(&actor->pos, &D_800B51C4, actor->rot.y, 0x40)) & 0xFFF;
            actor->pos.y -= 4;
            actor->fixed.y = actor->pos.y << 16;
            state->child->pos.x = actor->pos.x;
            state->child->pos.y = actor->pos.y - 0x64;
            state->child->pos.z = actor->pos.z;
            state->child->fixed.x = state->child->pos.x << 16;
            state->child->fixed.y = state->child->pos.y << 16;
            state->child->fixed.z = state->child->pos.z << 16;
            break;
        }
        state->child->routine = 0;
        state->child->turnRate = actor->rot.y;
        *(s32 *)((u8 *)state->child + 0x9C) = 0x18;
        *(s32 *)((u8 *)state->child + 0xA0) = 8;
        ((u8 *)actor)[0xC] = 0;
        state->timer = 8;
        ((u8 *)actor)[0xA] = 2;
    case 2:
        if (--state->timer >= 0) {
            break;
        }
        ((u8 *)actor)[0xA] = 3;
        actor->action = 0x11;
        state->timer = 8;
    case 3:
        if (--state->timer < 0) {
            actor->step = 0xF;
            *(u16 *)((u8 *)actor + 0xA) = 0;
            ((u8 *)actor)[0xD] = 1;
            actor->flags &= 0xFD;
        } else {
            actor->pos.y += 8;
            actor->fixed.y = actor->pos.y << 16;
        }
        break;
    }
}

#include "stage_st03_part_pose.h"
extern UpdateActor *D_80138094;
extern UpdateActor *D_801380A0[];
extern void func_80030934(void *, void *, s32, s32);

/* Carries the helper actor over to a part, then tears that part off. */
void func_8010A21C(UpdateActor *actor) {
    UpdateActor *helper = D_80138094;
    St03CarryState *state = (St03CarryState *)((u8 *)actor + 0x348);

    switch (((u8 *)actor)[0xA]) {
    case 0:
        ((u8 *)actor)[0xA] = 1;
        actor->action = 0x30;
        ((s8 *)actor)[0x10B] = -1;
        ((s8 *)actor)[0x10F] = -1;
        state->timer = 0xF;
        ((u8 *)actor)[0xD] = 0;
        state->x8 = 0;
        actor->flags |= 2;
        helper->step = 5;
        *(u16 *)((u8 *)helper + 0xA) = 0;
    case 1:
        if (--state->timer >= 0) {
            actor->rot.y = (actor->rot.y + func_80031BEC(&actor->pos, &D_801380A0[((s8 *)actor)[0xE]]->pos, actor->rot.y, 0x40)) & 0xFFF;
            actor->pos.y -= 4;
            actor->fixed.y = actor->pos.y << 16;
            helper->pos.x = actor->pos.x;
            helper->pos.y = actor->pos.y - 0x50;
            helper->pos.z = actor->pos.z;
            helper->fixed.x = helper->pos.x << 16;
            helper->fixed.y = helper->pos.y << 16;
            helper->fixed.z = helper->pos.z << 16;
            helper->rot.y = actor->rot.y;
            break;
        }
        ((u8 *)actor)[0xA] = 2;
        ((u8 *)actor)[0xC] = 0;
        state->timer = 8;
        helper->step = 2;
        *(u16 *)((u8 *)helper + 0xA) = 0;
        {
            St03PartPose *part = (St03PartPose *)D_801380A0[((s8 *)actor)[0xE]];
            part->saved = part->pose;
        }
        ((St03PartPose *)D_801380A0[((s8 *)actor)[0xE]])->saved.y -= 0x140;
        func_80030934(helper, D_801380A0[((s8 *)actor)[0xE]], 0x18, 0);
        *(u8 *)((u8 *)D_801380A0[((s8 *)D_801380A0[((s8 *)actor)[0xE]])[0xD]] + 0xF) &= 0xBF;
    case 2:
        if (--state->timer >= 0) {
            break;
        }
        ((u8 *)actor)[0xA] = 3;
        actor->action = 0x11;
        state->timer = 8;
    case 3:
        if (--state->timer < 0) {
            actor->step = 0xF;
            *(u16 *)((u8 *)actor + 0xA) = 0;
            ((u8 *)actor)[0xD] = 1;
            actor->flags &= 0xFD;
        } else {
            actor->pos.y += 8;
            actor->fixed.y = actor->pos.y << 16;
        }
        break;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010A508);
extern ActorVector D_80100384;
s32 func_80031198(void *, void *);

/* Accumulates hit damage and picks the knockdown or stagger reaction. */
s32 func_8010A608(u8 *actor) {
    ActorVector spot = D_80100384;
    u8 *state = actor + 0x348;
    u32 hit = *(u32 *)(actor + 0x35C);
    s32 damage;
    s16 angle;

    damage = hit & 0xFFFFFF;
    if (damage && (hit & 0x38000000)) {
        if (*(s16 *)(actor + 0x6E) <= 0) {
            *(u16 *)(actor + 0x348) = (*(u16 *)(actor + 0x348) & 0xFFFB) | 8;
            damage = D_80098844[actor[2]][9];
        }
        if (*(u16 *)(actor + 0x348) & 8) {
            *(u16 *)(actor + 0x352) += damage;
            if ((*(u32 *)(actor + 0x35C) & 0x20000000) || *(s16 *)(actor + 0x352) >= D_80098844[actor[2]][9]
                || *(s16 *)(actor + 0x16) != func_80048E6C(actor)) {
            if (*(u16 *)(state + 0x22) & 1) {
                angle = func_80031198(actor + 0x14, state + 0x1C);
                if (((*(s16 *)(actor + 0x56) - angle + 0x400) & 0xFFF) < 0x800) {
                    actor[9] = 0xB;
                    *(u16 *)(actor + 0x56) = angle;
                } else {
                    actor[9] = 0xA;
                    *(u16 *)(actor + 0x56) = (angle + 0x800) & 0xFFF;
                }
            } else {
                angle = func_80031198(&spot, state + 0x1C);
                if (((angle - *(s16 *)(actor + 0x56) + 0x400) & 0xFFF) < 0x800) {
                    actor[9] = 0xA;
                    *(u16 *)(actor + 0x56) = angle;
                } else {
                    actor[9] = 0xB;
                    *(u16 *)(actor + 0x56) = (angle + 0x800) & 0xFFF;
                }
            }
            *(u16 *)(state + 0xA) = 0;
            } else {
                actor[9] = 9;
            }
            *(u16 *)(actor + 0xA) = 0;
        }
        *(u16 *)(actor + 0x15E) = 0x7FFF;
    }
    return 1;
}

extern s32 (*D_80130AAC[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010A814(void *arg0) {
    D_80130AAC[M2C_FIELD(arg0, u8 *, 8)]();
    M2C_FIELD(arg0, s32 *, 0x35c) = 0;
}

extern u8 **D_80098844;
extern u8 D_80130ACC[];
s32 func_80036478(void *, s32, s32);
s32 func_8010A9EC(void *);

/* Set up the actor: clear its motion, load its health, pick a first state. */
void func_8010A860(u8 *work) {
    work[0] |= 2;
    func_8002F9C4((s32)work, 0);
    M2C_FIELD(work, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(work, s32 *, 0x15C) = 0x200;
    M2C_FIELD(work, s16 *, 0x15E) = 0x4210;
    M2C_FIELD(work, s16 *, 0x54) = 0;
    M2C_FIELD(work, s16 *, 0x58) = 0;
    M2C_FIELD(work, s32 *, 0x64) = 0;
    M2C_FIELD(work, s32 *, 0x44) = 0;
    M2C_FIELD(work, s32 *, 0x48) = 0;
    M2C_FIELD(work, u16 *, 0x348) = 0x10E;
    M2C_FIELD(work, s32 *, 0x34C) = 0;
    M2C_FIELD(work, s32 *, 0x350) = 0;
    M2C_FIELD(work, s32 *, 0x35C) = 0;
    M2C_FIELD(work, s32 *, 0x360) = 0;
    M2C_FIELD(work, s16 *, 0x37C) = 0;
    func_80036478(work + 0x36C, 0, -0x60);
    M2C_FIELD(work, s16 *, 0x37E) = 0x12C;
    M2C_FIELD(work, s16 *, 0xB2) = M2C_FIELD(work, s16 *, 0xB0) = M2C_FIELD(work, s16 *, 0x6E) = D_80098844[work[2]][0x18];
    M2C_FIELD(work, u8 **, 0x78) = D_80130ACC;
    M2C_FIELD(work, s32 *, 0x10) = 0;
    switch (work[3]) {
    case 0:
        work[8] = 1;
        work[9] = 0;
        M2C_FIELD(work, s16 *, 0xA) = 0;
        func_800322A8(work, 0, 0);
        break;
    case 1:
        work[8] = 1;
        work[9] = 2;
        M2C_FIELD(work, s16 *, 0xA) = 0;
        func_800322A8(work, 0, 0);
        M2C_FIELD(work, u16 *, 0x348) &= 0xFEFF;
        break;
    case 2:
        work[8] = 1;
        work[9] = 3;
        M2C_FIELD(work, s16 *, 0xA) = 0;
        func_800322A8(work, 0, 0);
        break;
    }
    func_8010A9EC(work);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010A9EC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010AC70);
#include "stage_bits_state.h"
/* Latch the request bit while the counter is non-zero. */
void func_8010AC90(u8 *actor) {
    BitsState *state = (BitsState *) (actor + 0x348);

    switch (actor[0xA]) {
    case 0:
        actor[0xA]++;
        actor[0xAC] = 0;
    case 1:
        if ((state->flags & 0x10) || (state->unk14 & 0xFFFFFF)) {
            state->flags |= 1;
        }
        break;
    }
}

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

RODATA_FILE(02);
RODATA_WORDS(D_80100384, "0x00000000, 0x00000000");
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010AECC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010B0C4);
typedef struct { u8 b[8]; } Bytes8_8010B438;
typedef struct { s32 w[4]; } Words4_8010B438;

/* Walks toward the player, turning back at walls and ledges, until the timer lapses. */
void func_8010B438(u8 *actor) {
    u8 *state = actor + 0x348;
    u8 *player = (u8 *)&Player_work;
    s32 hit;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        *(s16 *)(actor + 0x44) = 0xC0;
        *(s16 *)(actor + 0x66) = 0x18;
        actor[0xAC] = 9;
    case 1:
        *(s16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + func_80031BEC(player + 0x14, actor + 0x14, *(s16 *)(actor + 0x56), 0x18)) & 0xFFF;
        func_8002FEA4(actor, *(s16 *)(actor + 0x44), 0, 0);
        hit = func_8004B414(actor);
        *(s32 *)(actor + 0x20) = (*(s16 *)(actor + 0x16) = func_80048E6C(actor)) << 16;
        if ((hit & 0xF00) || ((*(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E)) >= 0 ? (*(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E)) : -(*(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E))) > 0x10) {
            *(Bytes8_8010B438 *)(actor + 0x14) = *(Bytes8_8010B438 *)(actor + 0x2C);
            *(Words4_8010B438 *)(actor + 0x1C) = *(Words4_8010B438 *)(actor + 0x34);
            *(s16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + 0x800) & 0xFFF;
        }
        if (!(*(u16 *)(state + 2) & 0x1FF)) {
            actor[9] = 1;
            *(s16 *)(actor + 0xA) = 0;
        }
        break;
    }
}

extern u8 D_80130AEC[];
s32 func_80031F84(void *, void *, s16, s32);

/* Apply damage: lose health, scatter four pieces on death, else stagger. */
s32 func_8010B5BC(u8 *work) {
    u8 *st = work + 0x348;
    s32 damage = M2C_FIELD(work, s32 *, 0x35C) & 0xFFFFFF;
    s16 i;
    s32 turn;
    u8 *part;
    u8 *joint1;
    u8 *joint2;
    u8 *joint3;

    if (damage != 0) {
        if (M2C_FIELD(work, s32 *, 0x35C) & 0x38000000) {
            M2C_FIELD(work, s16 *, 0xB2) = M2C_FIELD(work, u16 *, 0x6E);
            M2C_FIELD(work, s16 *, 0x6E) -= damage;
            if (M2C_FIELD(work, s16 *, 0x6E) <= 0) {
                M2C_FIELD(work, s16 *, 0x6E) = M2C_FIELD(work, s16 *, 0xB2) = -1;
                M2C_FIELD(work, u16 *, 0x348) &= 0xFFF3;
                damage = D_80098844[work[2]][0x19];
                for (i = 0; i < 4; i++) {
                    part = (u8 *)func_80031618();
                    if (part == NULL) {
                        break;
                    }
                    part[0] = 1;
                    part[2] = 0x83;
                    part[3] = 3;
                    joint1 = work + D_80130AEC[i] * 8;
                    M2C_FIELD(part, u16 *, 0x1C) = M2C_FIELD(joint1, u16 *, 0x180);
                    joint2 = work + D_80130AEC[i] * 8;
                    M2C_FIELD(part, u16 *, 0x1E) = M2C_FIELD(joint2, u16 *, 0x182) - i * 12;
                    joint3 = work + D_80130AEC[i] * 8;
                    M2C_FIELD(part, u16 *, 0x20) = M2C_FIELD(joint3, u16 *, 0x184);
                }
                work[9] = 3;
                M2C_FIELD(work, s16 *, 0xA) = 0;
            }
            if (M2C_FIELD(st, u16 *, 0) & 8) {
                M2C_FIELD(st, s16 *, 0xA) += damage;
                if ((M2C_FIELD(st, s32 *, 0x14) & 0x20000000) || M2C_FIELD(st, s16 *, 0xA) >= D_80098844[work[2]][0x19]) {
                    Sound_call2(0xA2, (void *)(work + 0x14));
                    turn = func_80031F84(work + 0x14, st + 0x1C, M2C_FIELD(work, s16 *, 0x56), 0);
                    M2C_FIELD(work, s16 *, 0x56) = turn + 0x800;
                    if (turn & 0xFFFF0000) {
                        work[9] = 1;
                    } else {
                        work[9] = 2;
                    }
                    M2C_FIELD(st, s16 *, 0xA) = 0;
                }
                M2C_FIELD(work, s16 *, 0xA) = 0;
            } else {
                Sound_call2(0xA0, (void *)(work + 0x14));
            }
            M2C_FIELD(work, s16 *, 0x15E) = 0x7FFF;
        } else {
            Sound_call2(0xA3, (void *)(work + 0x14));
        }
    }
    return 1;
}

/* Save the pose (position, fixed point, rotation), then run the routine at offset 8. */
typedef struct { s16 x, y, z, pad; } ActorVec16;
typedef struct { s32 x, y, z, pad; } ActorVec32;
extern void (*D_80130AF0[])();

void func_8010B814(u8 *actor) {
    *(ActorVec16 *)(actor + 0x2C) = *(ActorVec16 *)(actor + 0x14);
    *(ActorVec32 *)(actor + 0x34) = *(ActorVec32 *)(actor + 0x1C);
    *(ActorVec16 *)(actor + 0x5C) = *(ActorVec16 *)(actor + 0x54);
    D_80130AF0[actor[8]](actor);
}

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

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010BFA4(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0xA);
    if (temp_v0 == 0) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (temp_v0 + 1);
        M2C_FIELD(arg0, s8 *, 0xAC) = 0x21;
        Sound_call2(0xDA, arg0 + 0x14);
        M2C_FIELD(arg0, s8 *, 0x110) = 7;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010BFF8);
extern s32 (*D_80130B3C[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010C1A8(void *arg0) {
    D_80130B3C[M2C_FIELD(arg0, u8 *, 8)]();
    M2C_FIELD(arg0, s32 *, 0x35c) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010C1F4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010C37C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010C644);
/* Latch the request bit while the counter is non-zero. */
void func_8010C664(u8 *actor) {
    BitsState *state = (BitsState *) (actor + 0x348);

    switch (actor[0xA]) {
    case 0:
        actor[0xA]++;
        actor[0xAC] = 0;
    case 1:
        if ((state->flags & 0x10) || (state->unk14 & 0xFFFFFF)) {
            state->flags |= 1;
        }
        break;
    }
}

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

RODATA_FILE(03);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010C8A0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010CA98);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010CE38);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010CFC4);
extern u8 D_80130B88[];

/* Apply damage: lose health, scatter four pieces on death, else stagger. */
s32 func_8010D1A8(u8 *work) {
    u8 *st = work + 0x348;
    s32 damage = M2C_FIELD(work, s32 *, 0x35C) & 0xFFFFFF;
    s16 i;
    s32 turn;
    u8 *part;
    u8 *joint1;
    u8 *joint2;
    u8 *joint3;

    if (damage != 0) {
        if (M2C_FIELD(work, s32 *, 0x35C) & 0x38000000) {
            M2C_FIELD(work, s16 *, 0xB2) = M2C_FIELD(work, u16 *, 0x6E);
            M2C_FIELD(work, s16 *, 0x6E) -= damage;
            if (M2C_FIELD(work, s16 *, 0x6E) <= 0) {
                M2C_FIELD(work, s16 *, 0x6E) = M2C_FIELD(work, s16 *, 0xB2) = -1;
                M2C_FIELD(work, u16 *, 0x348) &= 0xFFF3;
                damage = D_80098844[work[2]][0x19];
                for (i = 0; i < 4; i++) {
                    part = (u8 *)func_80031618();
                    if (part == NULL) {
                        break;
                    }
                    part[0] = 1;
                    part[2] = 0x83;
                    part[3] = 3;
                    joint1 = work + D_80130B88[i] * 8;
                    M2C_FIELD(part, u16 *, 0x1C) = M2C_FIELD(joint1, u16 *, 0x180);
                    joint2 = work + D_80130B88[i] * 8;
                    M2C_FIELD(part, u16 *, 0x1E) = M2C_FIELD(joint2, u16 *, 0x182) - i * 12;
                    joint3 = work + D_80130B88[i] * 8;
                    M2C_FIELD(part, u16 *, 0x20) = M2C_FIELD(joint3, u16 *, 0x184);
                }
                work[9] = 3;
                M2C_FIELD(work, s16 *, 0xA) = 0;
            }
            if (M2C_FIELD(st, u16 *, 0) & 8) {
                M2C_FIELD(st, s16 *, 0xA) += damage;
                if ((M2C_FIELD(st, s32 *, 0x14) & 0x20000000) || M2C_FIELD(st, s16 *, 0xA) >= D_80098844[work[2]][0x19]) {
                    Sound_call2(0xA2, (void *)(work + 0x14));
                    turn = func_80031F84(work + 0x14, st + 0x1C, M2C_FIELD(work, s16 *, 0x56), 0);
                    M2C_FIELD(work, s16 *, 0x56) = turn + 0x800;
                    if (turn & 0xFFFF0000) {
                        work[9] = 1;
                    } else {
                        work[9] = 2;
                    }
                    M2C_FIELD(st, s16 *, 0xA) = 0;
                }
                M2C_FIELD(work, s16 *, 0xA) = 0;
            } else {
                Sound_call2(0xA0, (void *)(work + 0x14));
            }
            M2C_FIELD(work, s16 *, 0x15E) = 0x7FFF;
        } else {
            Sound_call2(0xA3, (void *)(work + 0x14));
        }
    }
    return 1;
}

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

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D8F8(void *arg0) {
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

/* Patrol update: count down, turn around or pick the next action. */
void func_8010DB74(NpcActor *actor) {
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
    } else if (func_8010FD68((void *) actor, 0x40, 0x64) & 0xFF) {
        actor->action = func_8010FCC8(actor->kind);
        actor->state.patrol.timer = 0x3C;
        actor->phase = 9;
    }
}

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

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010DDDC(void *arg0) {
    u16 temp_v0;
    u8 temp_a0;
    u8 temp_a0_2;
    void *temp_s1;

    temp_s1 = arg0 + 0x348;
    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        temp_a0 = M2C_FIELD(arg0, u8 *, 2);
        if (temp_a0 != 0x49) {
            M2C_FIELD(arg0, s8 *, 0xAC) = func_8010FCC8(temp_a0);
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
            M2C_FIELD(arg0, s8 *, 0xAC) = func_8010FCD8(temp_a0_2);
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

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010DEC4);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010DF80(struct ACTOR_WORK *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x350) - 1;
    M2C_FIELD(arg0, u16 *, 0x350) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        if (func_8010FD68(arg0, 0x40, 0x64) & 0xFF) {
            if (M2C_FIELD(arg0, s16 *, 0x35E) >= (M2C_FIELD(arg0, s16 *, 0x366) - 5)) {
                M2C_FIELD(arg0, u16 *, 0x350) = 0x3CU;
                return;
            }
            M2C_FIELD(arg0, s8 *, 0xAC) = func_8010FCD8(M2C_FIELD(arg0, u8 *, 2));
            M2C_FIELD(arg0, s8 *, 0xA) = 4;
            M2C_FIELD(arg0, s16 *, 0x64) = (s16) ((M2C_FIELD(arg0, u16 *, 0x56) + 0x800) & 0xFFF);
            return;
        }
        M2C_FIELD(arg0, s8 *, 0xA) = 1;
    }
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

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

/* Turn toward the target angle and walk, or flip direction when aligned. */
void func_8010E418(u8 *work) {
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
        if ((u8)func_8010FD68((void *)work, 0x40, 0x64)) {
            work[0xAC] = func_8010FCC8(work[2]);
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

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010E548);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010E570);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E618(struct ACTOR_WORK *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x350) - 1;
    M2C_FIELD(arg0, u16 *, 0x350) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        if (func_8010FD68(arg0, 0x40, 0x64) & 0xFF) {
            M2C_FIELD(arg0, s8 *, 0xAC) = func_8010FCD8(M2C_FIELD(arg0, u8 *, 2));
            M2C_FIELD(arg0, u16 *, 0x350) = 0x64U;
            M2C_FIELD(arg0, s8 *, 0xA) = 5;
            M2C_FIELD(arg0, s16 *, 0x364) = (s16) ((M2C_FIELD(arg0, u16 *, 0x56) + 0x800) & 0xFFF);
            return;
        }
        M2C_FIELD(arg0, s8 *, 0xA) = 1;
    }
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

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

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010EB2C(struct ACTOR_WORK *arg0) {
    u16 temp_v0_2;
    u8 temp_v0;

    if (func_8010FD68(arg0, 0x40, 0x64) & 0xFF) {
        temp_v0 = M2C_FIELD(arg0, u8 *, 0xA);
        M2C_FIELD(arg0, u8 *, 0xA) = 6U;
        M2C_FIELD(arg0, s16 *, 0x360) = (s16) temp_v0;
        M2C_FIELD(arg0, s16 *, 0x362) = (s16) M2C_FIELD(arg0, u8 *, 0xAC);
        M2C_FIELD(arg0, u8 *, 0xAC) = func_8010FCC8(M2C_FIELD(arg0, u8 *, 2));
        return;
    }
    temp_v0_2 = M2C_FIELD(arg0, u16 *, 0x350) - 1;
    M2C_FIELD(arg0, u16 *, 0x350) = temp_v0_2;
    if ((temp_v0_2 << 0x10) == 0) {
        M2C_FIELD(arg0, u8 *, 0xA) = 1U;
    }
    func_8002FEA4(arg0, (s32) M2C_FIELD(arg0, s16 *, 0x44), 0, 0);
    M2C_FIELD(arg0, u16 *, 0x56) = (u16) ((M2C_FIELD(arg0, u16 *, 0x56) + 0x80) & 0xFFF);
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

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

extern s8 D_800987B0[];
extern u8 Moji_flag[8];
/* Turns the actor toward the player and switches motion once the message flag allows. */
void func_8010EDB0(u8 *actor) {
    u8 *st = actor + 0x348;
    u8 *pl = (u8 *)&Player_work;

    if (!(actor[0xD] & 0x40)) {
        ((struct { s16 v; } *)(actor + 0x56))->v = (*(u16 *)(actor + 0x56) + func_80031BEC(actor + 0x14, pl + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x34E))) & 0xFFF;
        if (*(s32 *)Moji_flag & 0x200000) {
            actor[0xAC] = func_8010FC28(actor[2]);
            st[3] = st[3] + 1;
        }
    }
    if (D_800987B0[0] == 0) {
        st[3] = 3;
        *(u16 *)st &= 0xFFFB;
        actor[0xAC] = func_8010FCC8(actor[2]);
    }
}

extern M2C_UNK D_800B51C4;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010EE84(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(arg0, s16 *, 0x56) + func_80031BEC(arg0 + 0x14, &D_800B51C4, M2C_FIELD(arg0, s16 *, 0x56), M2C_FIELD(arg0, s16 *, 0x34E))) & 0xFFF);
    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        M2C_FIELD(arg0, s8 *, 0xAC) = func_8010FCC8(M2C_FIELD(arg0, u8 *, 2));
        M2C_FIELD(arg0, u8 *, 0x34B) = (u8) (M2C_FIELD(arg0, u8 *, 0x34B) - 1);
    }
    if (*D_800987B0 == 0) {
        M2C_FIELD(arg0, u8 *, 0x34B) = 3U;
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) & 0xFFFB);
        M2C_FIELD(arg0, s8 *, 0xAC) = func_8010FCC8(M2C_FIELD(arg0, u8 *, 2));
    }
}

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

/* Turns the actor toward the player and switches motion once the message flag allows. */
void func_8010F198(u8 *actor) {
    u8 *st = actor + 0x348;
    u8 *pl = (u8 *)&Player_work;

    if (!(actor[0xD] & 0x40)) {
        ((struct { s16 v; } *)(actor + 0x56))->v = (*(u16 *)(actor + 0x56) + func_80031BEC(actor + 0x14, pl + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x34E))) & 0xFFF;
        if (*(s32 *)Moji_flag & 0x200000) {
            actor[0xAC] = func_8010FC28(actor[2]);
            st[3] = st[3] + 1;
        }
    }
    if (D_800987B0[0] == 0) {
        st[3] = 3;
        *(u16 *)st &= 0xFFFB;
        actor[0xAC] = func_8010FCC8(actor[2]);
    }
}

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
extern M2C_UNK D_800B51C4;
extern s8 Game_work;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F798(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(arg0, s16 *, 0x56) + func_80031BEC(arg0 + 0x14, &D_800B51C4, M2C_FIELD(arg0, s16 *, 0x56), M2C_FIELD(arg0, s16 *, 0x34E))) & 0xFFF);
    if (*D_800987B0 == 0) {
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) & 0xFFFB);
        M2C_FIELD(arg0, u8 *, 0x34B) = (u8) (M2C_FIELD(arg0, u8 *, 0x34B) + 2);
        M2C_FIELD(arg0, s8 *, 0xAC) = func_8010FCC8(M2C_FIELD(arg0, u8 *, 2));
        func_80039E18();
        return;
    }
    if (Game_work == 6) {
        M2C_FIELD(arg0, u8 *, 0x34B) = (u8) (M2C_FIELD(arg0, u8 *, 0x34B) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010F850);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010F8A8);

void func_8010F97C(u8 *work) {
    D_80131314[work[0x34b]](work);
}

/* Start turning toward the player. */
void func_8010F9B8(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    u8 old = actor->action;

    actor->action = 8;
    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = old;
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &D_800B51C4, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010FAA0);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010FB20(void *arg0) {
    s16 temp_s1;

    temp_s1 = func_80031D5C(M2C_FIELD(arg0, s16 *, 0x34C), M2C_FIELD(arg0, s16 *, 0x56), M2C_FIELD(arg0, s16 *, 0x34E));
    if ((M2C_FIELD(arg0, s8 *, 0xA7) < 0) && ((temp_s1 << 0x10) == 0)) {
        M2C_FIELD(arg0, u8 *, 0xAC) = func_8010FCC8(M2C_FIELD(arg0, u8 *, 2));
        M2C_FIELD(arg0, u8 *, 0xAC) = (u8) M2C_FIELD(arg0, u8 *, 0x34A);
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) | 2);
        M2C_FIELD(arg0, s8 *, 9) = (s8) (M2C_FIELD(arg0, u8 *, 0xD) & 7);
    }
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(arg0, s16 *, 0x56) + temp_s1) & 0xFFF);
}

extern NpcActor *D_800B5334;

/* If this actor is the current talk partner, pick its reply state by kind. */
void func_8010FBC0(UpdateActor *actor) {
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
s32 func_8010FC28(u8 kind) {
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

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010FCC8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8010FCD8);
extern u8 D_8013106C[];
/* Pick a height or size value for this actor kind. */
s32 func_8010FD18(void *arg, s32 mode) {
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
    return D_8013106C[actor->kind];
}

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
RODATA_FILE(04);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80110214);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80110344);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801103D8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011049C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80110550(UpdateActor *arg0, void *arg1, void *arg2) {
    s32 temp_v1;
    u16 temp_v0;

    temp_v1 = M2C_FIELD(arg2, s32 *, 4);
    if (temp_v1 > 0x8000) {
        arg0->pos.y += temp_v1 >> 0x10;
        arg0->fixed.y += M2C_FIELD(arg2, s32 *, 4);
        temp_v0 = M2C_FIELD(arg2, u16 *, 0) + 1;
        M2C_FIELD(arg2, u16 *, 0) = temp_v0;
        if ((s16) temp_v0 == 0x10) {
            M2C_FIELD(arg2, u16 *, 0) = 0U;
            M2C_FIELD(arg2, s32 *, 4) = (s32) (M2C_FIELD(arg2, s32 *, 4) - 0x8000);
        }
    } else if ((M2C_FIELD(arg1, u8 *, 9) == 4) && (M2C_FIELD(arg1, s32 *, 0x10) >= 0x79)) {
        M2C_FIELD(arg2, s16 *, 8) = 0;
        M2C_FIELD(arg2, s16 *, 0xA) = 0xE;
        M2C_FIELD(arg2, s16 *, 0xC) = 0;
        arg0->routine += 1;
    }
    func_80032488(arg0);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011061C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011070C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801107D8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80110850);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80110970(void *arg0) {
    M2C_FIELD(arg0, s8 *, 2) = 0;
    M2C_FIELD(arg0, u8 *, 0) = (u8) (M2C_FIELD(arg0, u8 *, 0) | 2);
    func_8002F9C4((s32) arg0, 0);
    M2C_FIELD(arg0, s8 *, 2) = 0xC;
    M2C_FIELD(arg0, s16 *, 0x15C) = 0x200;
    M2C_FIELD(arg0, s16 *, 0x54) = 0;
    M2C_FIELD(arg0, s16 *, 0x58) = 0;
    M2C_FIELD(arg0, s32 *, 0x64) = 0;
    M2C_FIELD(arg0, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(arg0, s16 *, 0x348) = 1;
    M2C_FIELD(arg0, s32 *, 0x34C) = 0;
    func_800322A8(arg0, 9, 0);
    M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80110A00);
M2C_UNK func_8003187C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80110B78(void) {
    func_8003187C();
}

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

extern u8 D_80131374[];
/* Set up the actor: flags, drawing values and starting height. */
void func_80110C64(UpdateActor *actor) {
    s16 height;

    actor->rot.x = 0;
    actor->rot.z = 0;
    actor->turnRate = 0x40;
    actor->flags |= 2;
    func_8002F9C4((s32) actor, 0);
    M2C_FIELD(actor, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(actor, s32 *, 0x15C) = 0x200;
    actor->x15E = 0x4210;
    M2C_FIELD(actor, u8 **, 0x78) = D_80131374;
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

void func_80110C64(UpdateActor *);
void func_80111450(UpdateActor *, s32);
void func_80111430(UpdateActor *, s32);
u8 func_8011161C(FlyingActor *actor, u32 *height);
void func_801112E0(UpdateActor *, u32);
void func_80111368(UpdateActor *);
void func_801115A8(UpdateActor *, u32);

RODATA_FILE(05);
void func_80110D38(UpdateActor *actor) {
    updateWanderingFlyer(actor, func_80110C64, func_80111450, func_80111430,
                         func_8011161C, func_801112E0, func_80111368,
                         func_801115A8);
}

s32 func_80111478(UpdateActor *);

void func_80111178(UpdateActor *actor) {
    updateTalkingActor(actor, func_80110C64, func_80111478, 0x2A);
}

/* Pick the actor's yaw rate: random when no flags are set, else by flag. */
void func_801112E0(UpdateActor *actor, u32 mask) {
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
void func_80111368(UpdateActor *actor) {
    u32 dist = func_80030254(&Player_work, actor);

    if (dist < 0x258) {
        if (dist < 0x190) {
            if (actor->routine != 4) {
                actor->routine = 4;
            }
        } else if (actor->routine != 3) {
            actor->routine = 3;
            func_800322A8(actor, 2, 0);
            func_80111450(actor, 0);
            func_80111430(actor, 1);
        }
    } else if ((u32)(actor->routine - 1) >= 2) {
        actor->routine = 1;
        func_800322A8(actor, 1, 0);
        func_80111450(actor, 0);
        func_80111430(actor, 1);
    }
}

/* Sets the flag byte at 0x107: 0 when flag is nonzero, otherwise -1. */
void func_80111430(UpdateActor *actor, s32 flag) {
    s8 value;

    if (flag & 0xFF) {
        *(s8 *)((u8 *)actor + 0x107) = 0;
        return;
    }
    value = -1;
    *(s8 *)((u8 *)actor + 0x107) = value;
}

/* Set or clear the two status bytes. */
void func_80111450(UpdateActor *actor, s32 flag) {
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
/* Save the pose (position, fixed point, rotation), then run the routine at offset 8. */
typedef struct { s16 x, y, z, pad; } PoseVec16;
typedef struct { s32 x, y, z, pad; } PoseVec32;
extern void (*D_8013136C[])();

void func_801116F0(u8 *actor) {
    *(PoseVec16 *)(actor + 0x2C) = *(PoseVec16 *)(actor + 0x14);
    *(PoseVec32 *)(actor + 0x34) = *(PoseVec32 *)(actor + 0x1C);
    *(PoseVec16 *)(actor + 0x5C) = *(PoseVec16 *)(actor + 0x54);
    D_8013136C[actor[8]](actor);
}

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
RODATA_FILE(06);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80111F80);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011214C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80112230(void *arg0) {
    func_80031824(arg0);
    func_80031824(M2C_FIELD(arg0, void **, 0x36C));
}

M2C_UNK func_80112284();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80112264(void) {
    func_80112284();
}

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
RODATA_FILE(07);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80113E6C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801143D8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801144D4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801145D0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011466C);
extern s32 (*D_80131424[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801146EC(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 3);
    M2C_FIELD(arg0, u8 *, 0xA) = temp_v0;
    D_80131424[temp_v0]();
}

extern s32 (*D_80131430[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8011472C(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 3);
    M2C_FIELD(arg0, u8 *, 0xA) = temp_v0;
    D_80131430[temp_v0]();
}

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

#include "stage_st03_vec.h"

void func_800322A8();

// Spawns the actor above the floor with a random drift and timer.
void func_80116668(u8 *actor) {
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

/* Track the target point: wait until out of range, then turn until reached. */
void func_801167C0(u8 *work) {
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
            func_8011699C((void *)work);
            work[8] = 1;
            work[9] = 0;
        }
        break;
    }
    func_801168C0((void *)work);
}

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

RODATA_WORDS(D_801004E0, "0x00000000");
RODATA_FILE(08);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80116F7C);
extern M2C_UNK D_80131824;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80117130(u8 *arg0) {
    s16 temp_v0;

    M2C_FIELD(arg0, s16 *, 0x64) = 0x80;
    M2C_FIELD(arg0, u8 *, 0) |= 2;
    func_8002F9C4((s32) arg0, 0);
    M2C_FIELD(arg0, s32 *, 0x158) = 0x01D701D7;
    M2C_FIELD(arg0, s32 *, 0x15C) = 0x1D7;
    M2C_FIELD(arg0, s16 *, 0x15E) = 0x4210;
    M2C_FIELD(arg0, s32 *, 0x78) = 0;
    temp_v0 = func_80048E6C(arg0);
    M2C_FIELD(arg0, s16 *, 0x16) = temp_v0;
    M2C_FIELD(arg0, s32 *, 0x20) = (s32) (temp_v0 << 0x10);
    M2C_FIELD(arg0, s16 *, 0x6E) = 0;
    M2C_FIELD(arg0, s16 *, 0xB0) = 0;
    M2C_FIELD(arg0, s16 *, 0xB2) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0x10) = &D_80131824;
    func_800322A8(arg0, 0, 0);
    M2C_FIELD(arg0, s8 *, 9) = 0;
}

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
M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK func_8001D854(M2C_UNK);
extern u8 D_80098788;
extern s16 D_800AD146;
extern s8 D_800B51B8;
extern s8 D_800B51B9;
extern s8 D_800B55F8;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80117FC4(void *arg0) {
    u8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 0xB);
    switch (temp_v1) {                              /* irregular */
    case 0:
        if (func_80042238(&Player_work) != 0) {
            D_800B51B8 = 3;
            D_800B51B9 = 0;
            D_800B55F8 = 0;
            func_8001D854(0x10);
            D_800AD146 = 0x64;
            M2C_FIELD(arg0, u8 *, 0xB) = (u8) (M2C_FIELD(arg0, u8 *, 0xB) + 1);
            return;
        }
        return;
    case 1:
        if (D_80098788 == 0) {
            Sound_call(0xB, 0, 0);
            M2C_FIELD(arg0, u8 *, 0xB) = 0U;
            M2C_FIELD(arg0, u8 *, 9) = (u8) (M2C_FIELD(arg0, u8 *, 9) + 1);
        }
        break;
    }
}
/* Warning: struct PL_WORK2 is not defined (only forward-declared) */

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80118090);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011822C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801183FC(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0xF) + 1;
    M2C_FIELD(arg0, u8 *, 0xF) = temp_v0;
    if ((s8) temp_v0 == 8) {
        MojiTaskExec2(0, 4);
        M2C_FIELD(arg0, s8 *, 0xC) = 0;
        M2C_FIELD(arg0, s8 *, 0xE) = 0;
        M2C_FIELD(arg0, u8 *, 0xF) = 0U;
        M2C_FIELD(arg0, u8 *, 9) = (u8) (M2C_FIELD(arg0, u8 *, 9) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80118460);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80118640);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80118684);
extern s32 (*D_801318D8[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801186FC(UpdateActor *arg0) {
    func_80032488(arg0);
    D_801318D8[arg0->step](arg0);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80118748);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801187DC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801188C0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80118BD0);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80118D1C(UpdateActor *arg0) {
    if (arg0->step == 0) {
        func_800322A8(arg0, 0x11, 0);
        arg0->step += 1;
        return;
    }
    func_80032488(arg0);
}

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
M2C_UNK func_80036470(void *);
s32 func_80119D90(void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8011A094(void *arg0, void *arg1) {
    u16 var_v0;

    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        M2C_FIELD(arg1, s16 *, 4) = (s16) ((M2C_FIELD(arg1, u16 *, 2) & 0x1F) + 0x40);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
    func_8002FEA4(arg0, 0xC0, 0, 0);
    if (M2C_FIELD(arg1, u16 *, 0) & 8) {
        func_8003648C((s32) (arg1 + 0x28), (s32) arg0);
        if ((func_80119D90(arg0) != 0) || (M2C_FIELD(arg1, s16 *, 4) == 0)) {
            var_v0 = (M2C_FIELD(arg1, u16 *, 0) & 0xFF9F) | 1;
            goto block_8;
        }
    } else {
        func_80036470(arg1 + 0x28);
        if (M2C_FIELD(arg1, s16 *, 4) == 0) {
            M2C_FIELD(arg1, s16 *, 6) = 0x20;
            var_v0 = (M2C_FIELD(arg1, u16 *, 0) & 0xFF9F) | 0x19;
block_8:
            M2C_FIELD(arg1, u16 *, 0) = var_v0;
        }
    }
    M2C_FIELD(arg1, s16 *, 4) = (s16) ((u16) M2C_FIELD(arg1, s16 *, 4) - 1);
}

RODATA_FILE(09);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011A194);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011A7C8);
/* Actor update: applies the sprite flag, runs the state routine, then sets the move mode from step. */
extern s32 (*D_80131974[])();

void func_8011A7E8(UpdateActor *arg0) {
    arg0->x15E = 0x4210;
    if (arg0->flags & 2) {
        func_8002C8CC(arg0, 0x30, 0x200, 0);
    }
    D_80131974[arg0->routine](arg0);
    if (arg0->step != 0) {
        func_80051B68(arg0, 3, -1, 0);
    } else {
        func_80051B68(arg0, 1, -1, 0);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011A87C);
/* Move, then end the actor or start the queued animation. */
void func_8011A988(UpdateActor *actor) {
    func_8002FEA4(actor, actor->forward, 0, 0);
    if (M2C_FIELD(actor, s8 *, 0xD) == 0) {
        func_80032488(actor);
        return;
    }
    func_800322A8(actor, M2C_FIELD(actor, s8 *, 0xE), 0);
    M2C_FIELD(actor, s8 *, 0xD) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011A9EC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011ADB4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011AFA0);
M2C_UNK func_8003187C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8011B094(void) {
    func_8003187C();
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011B0B4);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8011B3CC(void *arg0) {
    s16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, s16 *, 0x444);
    if (temp_v0 != 0) {
        M2C_FIELD(arg0, s16 *, 0x444) = (s16) (temp_v0 - 1);
        return;
    }
    M2C_FIELD(arg0, s8 *, 9) = 1;
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011B3FC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011B52C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011B534);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011B8F0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011B8F8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011BCF4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011BF0C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011C09C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011C198);
/* Walker settling onto the ground. Step 0 sets a 28-frame wait. Step 1 counts
 * it down, moves forward, snaps to the floor height, and goes back to its
 * last good position if the floor is more than 32 units above or below it. */
void func_8011C5D8(u8 *actor) {
    u16 *wait = (u16 *)(actor + 0x440);
    s32 floor;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        actor[0xAC] = 0x20;
        *(s16 *)(actor + 0x44) = 0;
        wait[2] = 0x1C;
        wait[4] = 0;
        wait[0] &= ~4;
        /* fall through */
    case 1:
        if ((s16)--wait[2] <= 0) {
            wait[0] |= 5;
        }
        func_8002FEA4(actor, *(s16 *)(actor + 0x44) << 3, 0, 0);
        func_8004B414(actor);
        floor = func_80048E6C(actor);
        *(s16 *)(actor + 0x16) = floor;
        *(s32 *)(actor + 0x20) = floor << 16;
        if (((*(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E) < 0)
                 ? *(s16 *)(actor + 0x2E) - *(s16 *)(actor + 0x16)
                 : *(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E)) > 0x20) {
            *(ActorVector *)(actor + 0x14) = *(ActorVector *)(actor + 0x2C);
            *(ActorFixed *)(actor + 0x1C) = *(ActorFixed *)(actor + 0x34);
        }
        break;
    }
}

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
extern s32 (*D_80131A5C[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8011DDF8(UpdateActor *arg0) {
    D_80131A5C[arg0->routine]();
    if ((arg0->flags & 2) && (M2C_FIELD(arg0, s32 *, 0x524) != 0)) {
        func_8002C8CC(arg0, 0x20, 0x200, 0);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011DE74);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011DFD4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011E334);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011E490);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8011E704(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xF) == 0) {
        func_800322A8(arg0, 2, 0);
        M2C_FIELD(arg0, s8 *, 0xF) = (s8) ((u8) M2C_FIELD(arg0, s8 *, 0xF) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011E750);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8011E92C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8011EB14(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x54) = 0;
    M2C_FIELD(arg0, s16 *, 0x58) = 0;
    M2C_FIELD(arg0, s32 *, 0x64) = 0;
    M2C_FIELD(arg0, s16 *, 0x502) = 1;
    M2C_FIELD(arg0, s16 *, 0x500) = 1;
    M2C_FIELD(arg0, s32 *, 0x504) = 0;
    M2C_FIELD(arg0, s32 *, 0x508) = 0;
    M2C_FIELD(arg0, s32 *, 0x50C) = 0;
    M2C_FIELD(arg0, s32 *, 0x510) = 0;
    M2C_FIELD(arg0, u8 *, 0) = (u8) (M2C_FIELD(arg0, u8 *, 0) | 2);
    func_8002F9C4((s32) arg0, 0);
    M2C_FIELD(arg0, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(arg0, s32 *, 0x15C) = 0x200;
    func_800322A8(arg0, 0, 0);
    M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
    func_8011EBAC(arg0);
}

M2C_UNK func_8011F5A0(void *);
extern s32 (*D_80131B1C[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8011EBAC(void *arg0) {
    D_80131B1C[M2C_FIELD(arg0, u8 *, 9)]();
    func_8011F5A0(arg0);
}

M2C_UNK func_8003187C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8011EBFC(void) {
    func_8003187C();
}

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

void func_8002CA10(void *, s32, s32, s32);
void func_80037738(s32, s32);
extern u8 D_80131CC5[], D_80131CD1[];
/* Thrown spark: spin or cycle its frames, fall, and check for hits. */
void func_80120724(u8 *actor) {
    s32 frame;
    s32 hit;

    M2C_FIELD(actor, u8 *, 0xB)--;
    if (!(M2C_FIELD(actor, u8 *, 0xF) & 1)) {
        M2C_FIELD(actor, u16 *, 0x9A) = (M2C_FIELD(actor, u16 *, 0x9A) + 8) & 0x3F;
    } else {
        frame = (0xF0 - M2C_FIELD(actor, u8 *, 0xB)) % 6;
        if (!(M2C_FIELD(actor, u8 *, 0xF) & 8)) {
            M2C_FIELD(actor, u8 *, 0x96) = D_80131CC4[frame * 2];
            M2C_FIELD(actor, u8 *, 0x97) = D_80131CC5[frame * 2];
        } else {
            M2C_FIELD(actor, u8 *, 0x96) = D_80131CD0[frame * 2];
            M2C_FIELD(actor, u8 *, 0x97) = D_80131CD1[frame * 2];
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
M2C_UNK func_801218A4();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80120E9C(void *arg0) {
    func_801218A4();
    M2C_FIELD(arg0, u8 *, 9) = (u8) (M2C_FIELD(arg0, u8 *, 9) + 1);
}

s32 func_8012114C(void *);
M2C_UNK func_80121314(void *);
M2C_UNK func_801214A0();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80120ED4(void *arg0) {
    func_801214A0();
    if ((func_8012114C(arg0) << 0x10) == 0) {
        func_8002FEA4(arg0, (s32) M2C_FIELD(arg0, s16 *, 0x44), 0, 0);
        return;
    }
    M2C_FIELD(arg0, s8 *, 9) = 2;
    M2C_FIELD(arg0, u16 *, 0xDE) = (u16) (M2C_FIELD(arg0, u16 *, 0xDE) + ((s32) (M2C_FIELD(arg0, s16 *, 0x44) * 3) >> 5));
    func_80121314(arg0);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80120F50);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012114C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80121314);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801214A0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80121770);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801218A4);
extern void (*D_80132170[])(UpdateActor *);
/* Run the current routine, animate, and test the hit box at the old position. */
void func_80121A48(UpdateActor *actor) {
    u16 pos[4];

    D_80132170[actor->routine](actor);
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

extern s16 D_800B5206;
s32 func_80122764(ThrownObject *);
s32 func_80122858(ThrownObject *, void *);

/* Fly a thrown object: bounce it back when hit, burst it when destroyed. */
void func_80121D68(ThrownObject *obj) {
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
            func_80122858(obj, effect);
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
        obj->u = D_80132158[obj->frame].u;
        obj->v = D_80132158[obj->frame].v;
    } else {
        obj->u = D_80132140[obj->frame].u;
        obj->v = D_80132140[obj->frame].v;
    }
    func_80122764(obj);
    func_80030150(&obj->prevFixed, &obj->prevPos);
    func_80030150(&obj->fixed, &obj->pos);
    if (func_801224C8(obj)) {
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
void func_80121FDC(ThrownObject *obj) {
    s32 pad[4];
    void *work;

    obj->texture = 0x3D48000E;
    obj->color = 0x2C808080;
    obj->drawX = obj->pos.x = obj->fixed.x >> 16;
    obj->drawY = obj->pos.y = obj->fixed.y >> 16;
    obj->drawZ = obj->pos.z = obj->fixed.z >> 16;
    if (obj->kind & 0x80) {
        obj->u = D_80132158[obj->frame].u;
        obj->v = D_80132158[obj->frame].v;
    } else {
        obj->u = D_80132140[obj->frame].u;
        obj->v = D_80132140[obj->frame].v;
    }
    obj->radius = 0x20;
    work = func_80031618();
    if (work != NULL) {
        func_80122858(obj, work);
    }
    obj->flags = 0;
    func_800318D8((s32)obj);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801220E8);
#include "stage_effect_vec.h"
/* Start the effect sprite: colour, position history and texture frame. */
void func_8012237C(u8 *actor) {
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
        M2C_FIELD(actor, u8 *, 0x96) = D_80132158[M2C_FIELD(actor, s8 *, 0xF)].u;
        M2C_FIELD(actor, u8 *, 0x97) = D_80132158[M2C_FIELD(actor, s8 *, 0xF)].v;
    } else {
        M2C_FIELD(actor, u8 *, 0x96) = D_80132140[M2C_FIELD(actor, s8 *, 0xF)].u;
        M2C_FIELD(actor, u8 *, 0x97) = D_80132140[M2C_FIELD(actor, s8 *, 0xF)].v;
    }
    M2C_FIELD(actor, s16 *, 0x98) = 0x20;
    M2C_FIELD(actor, u8 *, 0) |= 2;
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801224C8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80122764);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80122858);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801228B0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801228EC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80122A9C);
#include "stage_st03_pose.h"
extern void (*D_80132190[])(u8 *);

/* Runs the current step and records the position, restarting when flagged. */
void func_80122BA4(u8 *actor) {
    D_80132190[actor[9]](actor);
    *(St03Vec *)(actor + 0xAC) = *(St03Vec *)(actor + 0x14);
    if (*(u16 *)(actor + 0xBC) & 1) {
        actor[9] = 0;
        *(u16 *)(actor + 0xA) = 0;
        *(u16 *)(actor + 0xBC) &= 0xFFFE;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80122C34);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80122C54);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80122E60(u8 *arg0) {
    *arg0 &= 0xFD;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80122E74(u8 *arg0) {
    *arg0 |= 2;
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80122E88);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80122FE4);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80123094(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        func_800318D8(arg0);
        Sce_flag_on(0x611);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

void func_801230E8(u8 *work) {
    D_801321B4[work[0x3]](work);
}

/* Save the pose, run the routine, rebuild the scale matrix, copy the position and apply flags. */
extern void (*D_801321BC[])();
void RotMatrixYXZ(void *, void *);
void ScaleMatrix(void *, s32 *);

void func_80123124(u8 *actor) {
    s32 scale[3];

    *(ActorVec16 *)(actor + 0x2C) = *(ActorVec16 *)(actor + 0x14);
    *(ActorVec32 *)(actor + 0x34) = *(ActorVec32 *)(actor + 0x1C);
    *(ActorVec16 *)(actor + 0x5C) = *(ActorVec16 *)(actor + 0x54);
    D_801321BC[actor[8]](actor);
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

extern u8 D_80132264[];
extern u8 D_80132270[];
void func_80123384(void *);

typedef struct { u8 b[8]; } Bytes8_80110D70;

static inline void StartFade_80110D70(u8 *p) {
    *(s16 *)(p + 0x6E) = 0x400;
    *(void **)(p + 0x78) = D_80132264;
    *(void **)(p + 0x10) = D_80132270;
    p[8] = 1;
    p[9] = 0;
    *(s32 *)(p + 0xB4) = 0x808080;
    p[0xEE] = 0xF;
    p[0xEF] = 0;
    p[0xF0] = 0;
    p[0xF1] = 0;
    p[0xF2] = 0;
    func_80123384(p);
}

/* Resets the actor's motion, builds its scaled matrix and starts the fade. */
void func_8012326C(u8 *actor) {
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

void func_80123F4C(void *);
/* Fly along the path; at each point choose the next heading. */
void func_80123718(u8 *actor) {
    s16 speed;
    s32 dist;
    s32 angle;
    s32 diff;

    speed = M2C_FIELD(actor, s16 *, 0x44);
    if (speed != M2C_FIELD(actor, s16 *, 0xEA)) {
        M2C_FIELD(actor, s16 *, 0x44) = speed + M2C_FIELD(actor, u16 *, 0x4C);
    }
    ((void (*)(void *, s32, s32, s32)) func_8002FEA4)(actor, M2C_FIELD(actor, s16 *, 0x44), 0, 0);
    ((void (*)(void *)) func_80123F4C)(actor);
    M2C_FIELD(actor, s32 *, 0xE0) = M2C_FIELD(actor, s32 *, 0xDC);
    dist = ((s32 (*)(void *, void *)) func_800302E4)((void *) (actor + 0x14), ((u8 *) D_801321F0 + M2C_FIELD(actor, u8 *, 0xEC) * 8));
    M2C_FIELD(actor, s32 *, 0xDC) = dist;
    if (M2C_FIELD(actor, s32 *, 0xE0) < dist) {
        if (++M2C_FIELD(actor, u8 *, 0xEC) == 0xD) {
            M2C_FIELD(actor, u8 *, 9) = 3;
            M2C_FIELD(actor, u16 *, 0x4C) = 0x200;
            ((void (*)(s32, void *)) Sound_call2)(0x180, (s16 *) (actor + 0x14));
        } else {
            M2C_FIELD(actor, u8 *, 9) = 2;
            angle = ((s32 (*)(void *, void *)) func_80031198)((s16 *) (actor + 0x14), ((u8 *) D_801321F0 + M2C_FIELD(actor, u8 *, 0xEC) * 8)) & 0xFFF;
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

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80123878);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80123A20);
s32 func_8002FFC4(void *, void *, s32, s16, s32, s32);
extern u8 D_801321F8[][8];

/* Speed up along the path and move on when the next point is close. */
void func_80123E2C(u8 *work) {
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
    func_80123F4C((void *)work);
    M2C_FIELD(st, s32 *, 0x10) = func_800302E4((void *)pos, (void *)D_801321F8[st[0x20]]);
    if (M2C_FIELD(st, s32 *, 0x10) < 0x25D) {
        M2C_FIELD(st, s32 *, 0x14) = M2C_FIELD(st, s32 *, 0x10) = func_800302E4((void *)pos, (void *)D_801321F8[st[0x20] - 1]);
        work[9] = 3;
        st[0x21] = 0x3C;
        M2C_FIELD(st, s16 *, 0x1E) = 0x400;
        M2C_FIELD(work, s16 *, 0x44) = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80123F4C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80123FB8(void *arg0) {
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
extern void (*D_801321E0[])();

void func_80124060(u8 *actor) {
    s32 scale[3];

    *(ActorVec16 *)(actor + 0x2C) = *(ActorVec16 *)(actor + 0x14);
    *(ActorVec32 *)(actor + 0x34) = *(ActorVec32 *)(actor + 0x1C);
    *(ActorVec16 *)(actor + 0x5C) = *(ActorVec16 *)(actor + 0x54);
    D_801321E0[actor[8]](actor);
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
void func_801241A8(u8 *actor) {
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
    *(void **)(actor + 0x78) = D_80132264;
    *(void **)(actor + 0x10) = D_80132270;
    if (*(s8 *)(actor + 0xD) != 0) {
        actor[8] = 3;
    } else {
        actor[8] = 1;
    }
    actor[0xA] = 0;
    *(s32 *)(actor + 0xB4) = 0x808080;
}

extern u16 D_800C1B60;
extern u8 D_800C1B91;

/* Notices the player addressing this actor from in front. In area 0x1B it
 * opens message 0xD2 first and reports once the reply is in; anywhere else it
 * reports at once. */
void func_80124260(NpcActor *actor) {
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
void func_801243B8(u8 *actor) {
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

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80124474);
s32 func_8003648C(s32, s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_80124494(s32 arg0) {
    return func_8003648C(arg0 + 0xCC, arg0) != 0;
}

s32 func_8003648C(s32, s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_801244B8(s32 arg0) {
    return func_8003648C(arg0 + 0xCC, arg0) == 0;
}

extern u8 D_8013227C[];
/* Set up the hovering actor and measure its height above the floor. */
void func_801244DC(u8 *actor) {
    u8 *part = actor + 0xCC;
    s32 ground;

    actor[0] |= 6;
    func_8002F9C4((s32) actor, 0);
    *(u8 **) (actor + 0x78) = D_8013227C;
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
void func_801245DC(u8 *work) {
    u8 *st = work + 0xCC;
    s16 floor;
    s16 diff;

    if (func_80124494((s32)work) != 0) {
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

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012478C);

// Sinks a falling object and spawns a splash once it drops past the floor.
void func_80124A90(u8 *actor) {
    u8 *splash;

    if (*(s8 *)(actor + 0xC) == 1) {
        *(s16 *)(actor + 0x56) += 0x190;
        *(s16 *)(actor + 0x54) += 0x190;
        func_8002FFC4(actor + 0x14, actor + 0x1C, *(s16 *)(actor + 0x66), 0x200, 0, 0);
    }
    if ((*(s32 *)(actor + 0xE4) += 0x330000) > 0x2FFFFFF) {
        splash = (u8 *)func_80031618();
        if (splash != 0) {
            splash[0] = 5;
            splash[2] = 0x80;
            splash[3] = 0x42;
            *(VecSt03 *)(splash + 0x38) = *(VecSt03 *)(actor + 0x14);
        }
        actor[8] = 2;
        func_80047148(actor, actor + 0x14);
    }
    func_8004B414((void *)actor);
}

s16 func_8001E83C(M2C_UNK, M2C_UNK, s16, s16);
extern s32 (*D_80132288[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80124B7C(void *arg0) {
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
    D_80132288[M2C_FIELD(arg0, u8 *, 9)](arg0);
    func_800341BC(arg0 + 0x14, 0x20, 0, 0x8000, (s32) M2C_FIELD(arg0, u8 *, 1), temp_s1 + 0x1C, 0x04080000, 0x800000, 0);
    M2C_FIELD(temp_s1, s32 *, 0x1C) = 0;
}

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

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801253EC(void *arg0) {
    M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80125400);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012551C);

void func_80125600(u8 *work) {
    D_801322B8[work[0x8]](work);
}

extern s32 (*D_801322C4[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8012563C(void *arg0) {
    D_801322C4[M2C_FIELD(arg0, s8 *, 0xC)]();
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80125678);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80125724);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80125880);
M2C_UNK func_80052528();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80125C54(void *arg0) {
    func_80052528();
    func_800318D8(arg0);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80125C84);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80125C8C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80125D5C(void *arg0) {
    M2C_FIELD(arg0, s8 *, 9) = 1;
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80125D68);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80125E58);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80125F34);

void func_80125FBC(u8 *work) {
    D_801323CC[work[0xb]](work);
}

extern s32 (*D_801323E4[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80125FF8(void *arg0) {
    D_801323E4[M2C_FIELD(arg0, s8 *, 0xC)]();
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80126034);
M2C_UNK func_801267B0(void *, M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8012603C(void *arg0) {
    s16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, s16 *, 0x44);
    if (temp_v0 < 0x20) {
        M2C_FIELD(arg0, s16 *, 0x44) = 0;
        M2C_FIELD(arg0, s16 *, 0x4C) = 0;
        M2C_FIELD(arg0, u8 *, 0xB) = (u8) (M2C_FIELD(arg0, u8 *, 0xB) + 1);
    } else {
        M2C_FIELD(arg0, s16 *, 0x44) = (s16) (temp_v0 - 0x20);
    }
    if (M2C_FIELD(arg0, s16 *, 0x44) < 0x100) {
        if (temp_v0 >= 0x101) {
            Sound_call2(0x18B, arg0 + 0x14);
        }
    }
    func_801267B0(arg0, 1);
}

M2C_UNK func_801267B0(void *, M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801260D0(void *arg0) {
    void *temp_v0;

    if ((M2C_FIELD(arg0, s32 *, 0xBC) & 0x08FFFFFF) == 0x08000000) {
        temp_v0 = M2C_FIELD(arg0, void **, 0xB8);
        M2C_FIELD(temp_v0, s16 *, 0x4C) = 0;
        M2C_FIELD(temp_v0, s16 *, 0x44) = 0;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0xB8), s8 *, 8) = 4;
        M2C_FIELD(arg0, s16 *, 0x44) = 0x300;
        M2C_FIELD(arg0, s16 *, 0x50) = 0;
        M2C_FIELD(arg0, s16 *, 0x4E) = 0;
        M2C_FIELD(arg0, s16 *, 0x4C) = 0;
        M2C_FIELD(arg0, u8 *, 0xB) = (u8) (M2C_FIELD(arg0, u8 *, 0xB) + 1);
        Sound_call2(0x18A, arg0 + 0x14);
    }
    func_801267B0(arg0, 1);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80126160);
M2C_UNK func_80039820();
extern s8 D_800A395C;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80126440(void *arg0) {
    if (*M2C_FIELD(arg0, s8 **, 0xB8) == 0) {
        D_800A395C = 1;
        func_80039820();
        M2C_FIELD(arg0, u8 *, 0xB) = (u8) (M2C_FIELD(arg0, u8 *, 0xB) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012649C);
extern s32 D_800B51BC;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80126508(void *arg0) {
    if (func_80042238(&Player_work) != 0) {
        D_800B51B8 = 3;
        D_800B51B9 = 0;
        D_800B51BC = 0;
        M2C_FIELD(arg0, u8 *, 0xC) = (u8) (M2C_FIELD(arg0, u8 *, 0xC) + 1);
    }
}
/* Warning: struct PL_WORK2 is not defined (only forward-declared) */

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012656C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801266F0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801267B0);
M2C_UNK func_80051BAC(void *);
extern s32 (*D_80132400[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80126940(void *arg0) {
    D_80132400[M2C_FIELD(arg0, u8 *, 8)]();
    func_80051BAC(arg0);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80126990);
s32 func_80037694(void *, s32);
s32 func_80126F10(void *);
s32 func_80127054(void *, s32);

/* Move the shot until it hits something or its lifetime runs out. */
void func_80126D98(u8 *work) {
    u8 life;

    if (func_80037694(work, 0) || M2C_FIELD(work, s16 *, 0x7C) != 0) {
        if (work[3] & 0x40) {
            func_800318D8((void *)work);
        } else {
            func_80031930((void *)work);
        }
        func_80127054(work, 1);
        return;
    }
    M2C_FIELD(work, ActorFixed *, 0x34) = M2C_FIELD(work, ActorFixed *, 0x1C);
    M2C_FIELD(work, ActorVector *, 0x2C) = M2C_FIELD(work, ActorVector *, 0x14);
    life = work[0xB];
    work[0xB] = life + 0xFF;
    if (life != 0) {
        M2C_FIELD(work, s32 *, 0x1C) += M2C_FIELD(work, s16 *, 0x44) << 8;
        M2C_FIELD(work, s32 *, 0x20) += M2C_FIELD(work, s16 *, 0x46) << 8;
        M2C_FIELD(work, s32 *, 0x24) += M2C_FIELD(work, s16 *, 0x48) << 8;
        M2C_FIELD(work, u16 *, 0xAC) = M2C_FIELD(work, u16 *, 0x14) = M2C_FIELD(work, u16 *, 0x1E);
        M2C_FIELD(work, u16 *, 0xAE) = M2C_FIELD(work, u16 *, 0x16) = M2C_FIELD(work, u16 *, 0x22);
        M2C_FIELD(work, u16 *, 0xB0) = M2C_FIELD(work, u16 *, 0x18) = M2C_FIELD(work, u16 *, 0x26);
    } else {
        if (work[3] & 0x40) {
            func_800318D8((void *)work);
        } else {
            func_80031930((void *)work);
        }
        return;
    }
    func_80126F10(work);
}

extern s8 D_800B5321;
s32 func_800375D4(void *, s32);
void func_8003430C(void *, s32, void *, s32, s32, s32, s32, void *, s32, s32, s32);
typedef struct { s16 x, y, z, pad; } Vec_80126F10;

/* Registers the actor's hit sphere, mirrored around its anchor point. */
s32 func_80126F10(void *arg) {
    Vec_80126F10 mirrored;
    s32 mode = func_800375D4(&Player_work, 2);

    mirrored.x = *(s16 *)(((u8 *)arg) + 0x14) * 2 - *(u16 *)(((u8 *)arg) + 0x2C);
    mirrored.y = *(s16 *)(((u8 *)arg) + 0x16) * 2 - *(u16 *)(((u8 *)arg) + 0x2E);
    mirrored.z = *(s16 *)(((u8 *)arg) + 0x18) * 2 - *(u16 *)(((u8 *)arg) + 0x30);
    if (D_800B5321 == 0) {
        mode = 0x1000;
    }
    if (((u8 *)arg)[3] & 0x40) {
        mode = 0x8000005;
        func_8003430C(&mirrored, 0x20, ((u8 *)arg) + 0x14, 0x20, 0x200, 0xA000, ((u8 *)arg)[1], ((u8 *)arg) + 0xC4, mode, 0, 0x80);
    } else if (*(s8 *)(((u8 *)arg) + 0xC) != 0) {
        func_8003430C(&mirrored, 0x20, ((u8 *)arg) + 0x14, 0x20, 0x200, 0x6000, ((u8 *)arg)[1], ((u8 *)arg) + 0xC4, mode | 0x8000000, 0, 0x80);
    } else {
        func_8003430C(&mirrored, 0x20, ((u8 *)arg) + 0x14, 0x20, 0x200, 0x4000, ((u8 *)arg)[1], ((u8 *)arg) + 0xC4, mode | 0x8000000, 0, 0x80);
    }
}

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

void RotMatrixY(s32, void *);
s32 *func_8002D22C(s32, s32);
#define PRIM M2C_FIELD(actor, s32 **, 0x44)
/* Allocate the glow sprite and pick its corner colours by variant. */
void func_801272EC(u8 *actor) {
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
void func_801275A4(void *arg0) {
    s32 temp_s0;

    temp_s0 = func_80048C60(arg0 + 0x38);
    if ((temp_s0 == func_80048C60(&D_800B51C4)) && (Sce_flag_test(0x7B1) != 0)) {
        M2C_FIELD(arg0, s8 *, 0xB) = 0x18;
        M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
    }
}

extern u8 D_80137634[4][4];

/* Shrink the part along its depth and scroll its four texture quads. */
void func_80127610(u8 *work) {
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
            prim[1] += D_80137634[i][0];
            prim[3] += D_80137634[i][1];
            prim[5] += D_80137634[i][2];
            prim[7] += D_80137634[i][3];
        }
    } else {
        work[8]++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80127738);
#include "stage_sink_effect.h"

extern u8 D_80137634[][4];

/* Grows the height matrix for 24 frames and scrolls the four primitives. */
void func_801277A4(SinkEffect *fx) {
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

            p->u0 -= D_80137634[i][0];
            p->v0 -= D_80137634[i][1];
            p->u1 -= D_80137634[i][2];
            p->v1 -= D_80137634[i][3];
        }
    } else {
        fx->mode = 1;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801278C8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801278D0);

void func_801278D8(u8 *work) {
    D_80137644[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80127914);
/* Move the actor forward at a fixed speed. */
void func_801279A8(void *work) {
    func_80051B68(work, 0x7, 0, 0);
}

void func_801279D0(u8 *work) {
    D_8013764C[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80127A0C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80127AD0);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80127C28(void *arg0) {
    func_80031A4C(arg0);
}

/* Runs the routine, then sends a copy of the vector at prevFixed.y (minus 80) to the effect helper. */
extern s32 (*D_80137658[])();

void func_80127C48(UpdateActor *arg0) {
    ActorVector tmp;

    func_80051B68(arg0, 7, 0, 0);
    D_80137658[arg0->routine](arg0);
    tmp = *(ActorVector *)&arg0->prevFixed.y;
    tmp.y -= 0x50;
    func_800341BC(&tmp, 0x64, 0, 0x8000, arg0->x1, arg0->pad48, 0x04000000, 0, 0x80);
    *(s32 *)arg0->pad48 = 0;
}

extern u16 D_800C1B60;
extern u8 D_80137674[];
/* Set up the object and apply the saved state of its story flags. */
void func_80127D08(u8 *actor) {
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
    *(u8 **) (actor + 0x10) = D_80137674;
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

s32 func_8012897C(void *);

/* Advance the state when the player is near, or when hit. */
void func_80127E64(u8 *work) {
    if (func_80128930(work, &Player_work) & 0xFF) {
        if (func_8012897C(work) != 0) {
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

void func_80127F1C(u8 *work) {
    D_80137664[work[0x9]](work);
}

extern s8 D_800B51BA;
extern s32 D_8008CACC[];
void MojiTaskExec(s32, s32, s32);
void MojiTaskKill(void);

/* Shows a message and releases the player when it closes or the player is hit. */
void func_80127F58(u8 *actor) {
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

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801280A8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_801283B0);
s32 func_80031EF0(void *, s32, M2C_UNK, void *, s32, s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_80128930(void *arg0, void *arg1) {
    return func_80031EF0(arg0 + 0x38, ((M2C_FIELD(arg0, u8 *, 3) << 0xA) - 0x400) & 0xC00, 0x1FF, arg1 + 0x14, (s32) M2C_FIELD(arg1, s16 *, 0x56), 0x1FF) & 0xFF;
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012897C);
void func_8001E390(s32);
/* Keep the pair of story flags in step. */
void func_801289E4(void) {
    if (Sce_flag_test(0x220) != 0 && Sce_flag_test(0x221) != 0) {
        Sce_flag_off(0x220);
        Sce_flag_off(0x221);
        func_8001E390(0x2E0);
    } else if (Sce_flag_test(0x220) == 0 && Sce_flag_test(0x221) != 0) {
        Sce_flag_on(0x220);
    } else if (Sce_flag_test(0x220) != 0 && Sce_flag_test(0x221) == 0) {
        Sce_flag_off(0x220);
        Sce_flag_on(0x221);
    } else {
        Sce_flag_on(0x220);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80128A90);

void func_80128AD0(u8 *work) {
    D_80137690[work[0x8]](work);
}

extern u8 D_801376B4[];
/* Set up the model matrix, colour and data table. */
void func_80128B0C(u8 *actor) {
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
    M2C_FIELD(actor, u8 **, 0x10) = D_801376B4;
    M2C_FIELD(actor, s32 *, 0x48) = 0;
    M2C_FIELD(actor, s32 *, 0x4C) = 0;
    actor[8]++;
}

extern s32 (*D_8013769C[])();

/* Run the handler for this kind, then draw it a little above its position. */
void func_80128BBC(u8 *work) {
    ActorVector pos;

    D_8013769C[work[3]]();
    if (work[3] != 2) {
        func_80051B68((void *)work, 7, 0, 0);
        pos = M2C_FIELD(work, ActorVector *, 0x38);
        pos.y -= 0x2D;
        func_800341BC(&pos, 0x28, 0, 0x8000, work[1], work + 0x48, 0x04000000, 0, 0x80);
        M2C_FIELD(work, s32 *, 0x48) = 0;
    }
}

void func_80031A4C(void *);

/* Spawns an effect just above the actor, then removes the actor. */
void func_80128C8C(u8 *actor) {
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

void func_80128D08(u8 *work) {
    D_801376A8[work[0x9]](work);
}

void func_8012916C(void *arg0);
s32 func_801294C8(void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80128D44(void *arg0) {
    s32 temp_v1;

    if (D_800B5334 == arg0) {
        M2C_FIELD(arg0, s8 *, 9) = 1;
        M2C_FIELD(arg0, s8 *, 0xA) = 0;
        return;
    }
    temp_v1 = M2C_FIELD(arg0, s32 *, 0x48);
    if (temp_v1 & 0x20000000) {
        if (func_801294C8(arg0) & 0xFF) {
            M2C_FIELD(arg0, s8 *, 9) = 2;
            return;
        }
        func_8012916C(arg0);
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
void func_80128DE8(u8 *event) {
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
        if ((u8)func_801294C8(event)) {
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

extern s16 D_801376C0[];
void func_8007BE08(s32, void *);

// A part that swings round by sixteen steps, with a sound at the start and a voice at the end.
void func_80128FC8(FallingPart *part) {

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
            func_8007BE08((s16)((u16 *)D_801376C0)[part->count & 7] >> 2, part->matrix);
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
void func_8012916C(void *arg0) {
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

/* Tells whether the event's object may appear: its flag is set and it has not been taken. */
s32 func_801294C8(void *arg0) {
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

/* Drops three pieces around the broken object. */
void func_80129550(FallingPart *arg0) {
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
extern s32 (*D_801376D0[])();

void func_80129618(UpdateActor *arg0) {
    ActorVector tmp;

    func_80051B68(arg0, 7, 0, 0);
    D_801376D0[arg0->routine](arg0);
    tmp = *(ActorVector *)&arg0->prevFixed.y;
    tmp.y -= 0x2D;
    func_800341BC(&tmp, 0x32, 0, 0x8000, arg0->x1, arg0->pad48, 0x04000000, 0, 0x80);
    *(s32 *)arg0->pad48 = 0;
}

extern u8 D_801376E0[];
/* Set up the model matrix, colour and data table. */
void func_801296D8(u8 *actor) {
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
    M2C_FIELD(actor, u8 **, 0x10) = D_801376E0;
    M2C_FIELD(actor, s32 *, 0x48) = 0;
    M2C_FIELD(actor, s32 *, 0x4C) = 0;
    actor[8]++;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8012977C(void *arg0) {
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

/* Spawns an effect just above the actor, then removes the actor. */
void func_801299A8(u8 *actor) {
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
s32 func_80129A24(TreasureEvent *event) {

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

void func_80129A90(u8 *work) {
    D_80137744[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80129ACC);
M2C_UNK func_80129DD4();
M2C_UNK func_80129E84(s32);
M2C_UNK func_8012A778(s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80129CE4(s32 arg0) {
    func_80129DD4();
    func_80129E84(arg0);
    func_8012A778(arg0);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80129D1C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80129DCC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80129DD4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_80129E84);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012A16C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012A3A8);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012A5E0);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012A778);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012A83C);
extern s32 (*D_80137754[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8012A920(void *arg0) {
    D_80137754[M2C_FIELD(arg0, u8 *, 8)]();
    M2C_FIELD(arg0, s32 *, 0x48) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012A96C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012AA30);
RODATA_FILE(10);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012AB24);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012AFA0);

void func_8012B078(u8 *work) {
    D_801378A0[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012B0B4);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012B15C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8012B298(void *arg0) {
    if (D_800B5334 == arg0) {
        M2C_FIELD(arg0, s8 *, 9) = 0;
        M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
    }
    func_800341BC(arg0 + 0x38, 0x28, 0, 0x8000, (s32) M2C_FIELD(arg0, u8 *, 1), arg0 + 0x48, 0x04000000, 0, 0x80);
    M2C_FIELD(arg0, s32 *, 0x48) = 0;
}

RODATA_FILE(11);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012B314);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012B44C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012B484);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012B544);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012B680);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012B788);
M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8012B8FC(void *arg0) {
    Sound_call(0x1D, 1, 0);
    M2C_FIELD(arg0, s8 *, 9) = 0;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    M2C_FIELD(arg0, s8 *, 0xB) = 0;
    M2C_FIELD(arg0, s8 *, 0xE) = (s8) (M2C_FIELD(arg0, u8 *, 0xF) + 1);
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012B948);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012BA14);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012BB3C);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012BBF8);
RODATA_FILE(12);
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

M2C_UNK func_8005C230(s32);
extern s32 (*D_80137A98[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8012C9EC(void *arg0) {
    D_80137A98[M2C_FIELD(arg0, u8 *, 9)]();
    func_8005C230(M2C_FIELD(arg0, s32 *, 0x48));
}

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012CA40);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012CBA8);
extern void (*D_80137AC0[])();
extern void (*D_80137AB0[])();

/* Run the handler for the actor's state, or its start-up handler by kind. */
void func_8012CC18(u8 *work) {
    void (*handler)();

    if (M2C_FIELD(work, s8 *, 0xD) == 0) {
        handler = D_80137AB0[work[3]];
    } else {
        handler = D_80137AC0[work[3]];
    }
    handler();
}

/* Emit a puff every few frames, then close. */
void func_8012CC84(u8 *actor) {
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
void func_8012CD7C(u8 *work) {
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
void func_8012CEB8(u8 *emitter) {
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

INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012CFDC);
INCLUDE_ASM("config/overlay/splat.us.ST05/../../../asm/ST05/ovl0__PROGBIN_R3_ST05.BIN/nonmatchings/Code8010088C", func_8012D11C);
/* Drift and fade the puff until its timer runs out. */
void func_8012D244(u8 *actor) {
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
void func_8012D2F4(u8 *work) {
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
void func_8012D420(FadingSpark *spark) {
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

void func_8012D4DC(u8 *work) {
    D_80137D98[work[0x8]](work);
}

extern u16 D_800AD168[];
extern PaletteStep *D_80137C88[];

/* Starts the palette animation chosen by the actor kind. */
void func_8012D518(PaletteAnim *anim) {
    PaletteStep *step;

    anim->steps = anim->step = D_80137C88[anim->kind];
    anim->duration = anim->step->duration;
    step = anim->steps;
    anim->timer = 0;
    anim->to = &D_800AD168[step->paletteLow + (step->paletteHigh << 8)];
    if (func_8012D810(anim) != 0) {
        Close_EVE_WORK(anim);
    }
    anim->pad4[4] = 1;
}

s32 func_8012D810(PaletteAnim *anim);
void func_8012D61C(PaletteAnim *anim);
void Close_EVE_WORK(void *work);

/* Advances the timer. When the delay has passed and func_8012D810 reports the
 * end, closes the work. The per-frame update runs either way. */
void func_8012D5B4(SequenceWork *work) {
    work->timer++;
    if (work->timer > work->delay && func_8012D810(work)) {
        Close_EVE_WORK(work);
    }
    func_8012D61C((PaletteAnim *)work);
}

extern PaletteTarget D_80137CF4[];

void func_8012D61C(PaletteAnim *anim) {
    s32 first = D_80137CF4[anim->kind].first;
    u16 blend = D_80137CF4[anim->kind].blend;
    s32 count = D_80137CF4[anim->kind].count;

    writePalette(anim, first, blend, count);
}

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


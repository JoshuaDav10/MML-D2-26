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
#include "auto_draft.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_801231D4[])(u8 *);
extern void (*D_80123490[])(u8 *);
extern void (*D_801239E8[])(u8 *);
extern void (*D_801245F0[])(u8 *);
extern void (*D_80124EF8[])(u8 *);
extern void (*D_80124F28[])(u8 *);
extern void (*D_80124F78[])(u8 *);
extern void (*D_80125014[])(u8 *);
extern void (*D_80125070[])(u8 *);
extern void (*D_801250DC[])(u8 *);
extern void (*D_801250EC[])(u8 *);
extern void (*D_801250F8[])(u8 *);
extern void (*D_80125110[])(u8 *);
extern void (*D_80125124[])(u8 *);
extern void (*D_80125130[])(u8 *);
extern void (*D_8012513C[])(u8 *);
extern void (*D_80125164[])(u8 *);

extern u8 D_80121BD8[];
extern u8 D_80121D14[];
extern u8 D_80121D4C[];
extern u8 D_80121E0C[];
extern u8 D_80121E40[];
extern u8 D_80121E64[];

/* Points the scene system's scratchpad slots at this stage's tables. */
void func_801004B4(void) {
    *(u8 **)0x1F800058 = D_80121BD8;
    *(u8 **)0x1F80005C = D_80121D14;
    *(u8 **)0x1F800060 = D_80121D4C;
    *(u8 **)0x1F800064 = D_80121E0C;
    *(u8 **)0x1F800068 = D_80121E40;
    *(u8 **)0x1F80006C = D_80121E64;
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010051C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801006B8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80100764);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80100804);
M2C_UNK Sce_flag_on(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);
M2C_UNK func_8001DDE4(M2C_UNK);
M2C_UNK func_801010E4(M2C_UNK *);
extern M2C_UNK D_8012271C;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100928(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        if (Sce_flag_test(0x2C) == 0) {
            if (Sce_flag_test(2) != 0) {
                func_801010E4(&D_8012271C);
            } else {
                Sce_flag_on(2);
                func_8001DDE4(0xB);
            }
        }
        M2C_FIELD(arg0, u8 *, 4) = 0xFFU;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801009AC);
M2C_UNK Sce_flag_on(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);
M2C_UNK func_8001DDE4(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100ADC(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        if (Sce_flag_test(0x630) == 0) {
            Sce_flag_on(0x630);
            func_8001DDE4(0x12);
        }
        M2C_FIELD(arg0, u8 *, 4) = 0xFFU;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80100B38);
M2C_UNK Sce_flag_on(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);
M2C_UNK func_8001DDE4(M2C_UNK);
M2C_UNK func_801010E4(M2C_UNK *);
extern M2C_UNK D_80123F4C;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100BA0(void *arg0) {
    M2C_UNK *var_a0;

    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        if (Sce_flag_test(0x13) == 0) {
            if (Sce_flag_test(0x10) != 0) {
                Sce_flag_on(0x13);
                func_8001DDE4(0x1A);
            } else {
                if (Sce_flag_test(0x2C) != 0) {
                    var_a0 = &D_80123F4C;
                } else {
                    goto block_6;
                }
                goto block_7;
            }
        } else {
block_6:
            var_a0 = &D_8012271C;
block_7:
            func_801010E4(var_a0);
        }
        M2C_FIELD(arg0, u8 *, 4) = 0xFFU;
    }
}

M2C_UNK Sce_flag_on(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);
M2C_UNK func_8001DDE4(M2C_UNK);
M2C_UNK func_801010E4(M2C_UNK *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100C44(void *arg0) {
    M2C_UNK *var_a0;

    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        if (Sce_flag_test(0x13) == 0) {
            if (Sce_flag_test(0x10) != 0) {
                Sce_flag_on(0x13);
                func_8001DDE4(0x1A);
            } else {
                if (Sce_flag_test(0x2C) != 0) {
                    var_a0 = &D_80123F4C;
                } else {
                    goto block_6;
                }
                goto block_7;
            }
        } else {
block_6:
            var_a0 = &D_8012271C;
block_7:
            func_801010E4(var_a0);
        }
        M2C_FIELD(arg0, u8 *, 4) = 0xFFU;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80100CE8);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100D78(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        M2C_FIELD(arg0, u8 *, 4) = 0xFFU;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80100D94);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80100E24);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80100EB4);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80100F44);
M2C_UNK Sce_flag_on(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);
M2C_UNK func_8001DDE4(M2C_UNK);
extern s8 D_800C1B62;

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_80100FD4(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        if (Sce_flag_test(0x236) != 0) {
            Sce_flag_on(0x7E1);
            Sce_flag_on(0x7E3);
            Sce_flag_on(0x7E4);
            Sce_flag_on(0x7E5);
        }
        if (((Sce_flag_test(0x245) != 0) || (Sce_flag_test(0x243) != 0) || (Sce_flag_test(0x244) != 0)) && (D_800C1B62 < 0xB)) {
            func_8001DDE4(0x59);
        }
    }
    Sce_flag_on(0x1FF);
    return 0;
}

M2C_UNK Sce_flag_on(M2C_UNK);
M2C_UNK func_801011D8(M2C_UNK *);
extern M2C_UNK D_80122688;

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_80101084(void) {
    if (D_800C1B62 >= 2) {
        func_801011D8(&D_80122688);
    }
    Sce_flag_on(0x1FF);
    return 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801010C4);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801010E4);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801011D8);
extern void *D_8012BEC8;
extern void *D_8012BECC;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101294(void) {
    func_80031824(D_8012BEC8);
    func_80031824(D_8012BECC);
}

void func_8010130C(u8 *work);
void func_80101470(u8 *work);

/* Runs the setup step first and the update step afterwards. */
void func_801012CC(u8 *work) {
    if (work[0x4] == 0) {
        func_8010130C(work);
    } else {
        func_80101470(work);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010130C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80101470);
M2C_UNK func_8001EC0C();
M2C_UNK func_8001F070();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101A38(void) {
    func_8001EC0C();
    func_8001F070();
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80101A60);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80101AF4);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80101DAC);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80101F1C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010205C);
M2C_UNK func_8001EC0C();
M2C_UNK func_8001F070();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102124(void) {
    func_8001EC0C();
    func_8001F070();
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010214C);
M2C_UNK func_80102288(s8);
extern s32 D_801228A4;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102238(void) {
    s8 var_s0;

    var_s0 = 0;
    if (D_801228A4 != 0) {
        do {
            func_80102288(var_s0);
            var_s0 += 1;
        } while (D_801228A4 != 0);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80102288);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80102388);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801023D0);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801023F4);

void func_80102430(u8 *work) {
    D_801231D4[work[0x4]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010246C);
s32 func_8001DE84();
M2C_UNK func_8001F070();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010263C(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 8) != 0xFF) {
        if (func_8001DE84() != 0) {
            M2C_FIELD(arg0, s8 *, 0xA) = 1;
            M2C_FIELD(arg0, s8 *, 5) = 0;
            M2C_FIELD(arg0, u8 *, 4) = (u8) (M2C_FIELD(arg0, u8 *, 4) + 1);
        }
        M2C_FIELD(M2C_FIELD(arg0, void **, 0xA4), M2C_UNK (**)(void *), 4)(arg0);
    } else {
        M2C_FIELD(arg0, s8 *, 5) = 1;
        M2C_FIELD(arg0, u8 *, 4) = (u8) (M2C_FIELD(arg0, u8 *, 4) + 1);
    }
    func_8001F070();
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801026CC);
M2C_UNK func_8001EC0C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102878(void) {
    func_8001EC0C();
}

M2C_UNK func_8001EC0C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102898(void) {
    func_8001EC0C();
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801028B8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80102908);

void func_80102A34(u8 *work) {
    D_80123490[work[0x4]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80102A70);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80102B3C);
s32 func_8001DE84();
M2C_UNK func_8001EC0C();
M2C_UNK func_8001F070();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102C5C(void *arg0) {
    u8 temp_v1;

    if (func_8001DE84() != 0) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) | 1);
    }
    if ((M2C_FIELD(arg0, u8 *, 8) == 0xFF) || ((temp_v1 = M2C_FIELD(arg0, u8 *, 0xA), ((temp_v1 & 1) != 0)) && !(temp_v1 & 0x80))) {
        M2C_FIELD(arg0, s8 *, 5) = 0;
        M2C_FIELD(arg0, u8 *, 4) = (u8) (M2C_FIELD(arg0, u8 *, 4) + 1);
    }
    func_8001EC0C();
    func_8001F070();
}

M2C_UNK Sce_flag_off(M2C_UNK);
M2C_UNK func_8001D494(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK func_8003697C();
M2C_UNK func_80039820();
M2C_UNK func_80042314(struct PL_WORK2 *);
extern s8 D_800A395C;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102CE8(s8 *arg0) {
    func_8001D494(0, 1, 0);
    func_8003697C();
    func_80042314(&Player_work);
    D_800A395C = 1;
    func_80039820();
    Sce_flag_off(0x621);
    *arg0 = 0;
}
/* Warning: struct PL_WORK2 is not defined (only forward-declared) */

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80102D54);
s32 func_8001DE84();
M2C_UNK func_8001EC0C();
M2C_UNK func_8001F070();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102EB8(void *arg0) {
    u8 temp_v1;

    if (func_8001DE84() != 0) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) | 1);
    }
    if ((M2C_FIELD(arg0, u8 *, 8) == 0xFF) || ((M2C_FIELD(M2C_FIELD(arg0, void **, 0xA4), M2C_UNK (**)(void *), 4)(arg0), temp_v1 = M2C_FIELD(arg0, u8 *, 0xA), ((temp_v1 & 1) != 0)) && !(temp_v1 & 0x80))) {
        M2C_FIELD(arg0, s8 *, 5) = 0;
        M2C_FIELD(arg0, u8 *, 4) = (u8) (M2C_FIELD(arg0, u8 *, 4) + 1);
    }
    func_8001EC0C();
    func_8001F070();
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80102F5C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010305C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010313C(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 2) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) & 0x7F);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80103164);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801031C4);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80103238);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103240(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 8) = 2;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x59) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 8) = 1;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103280(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0xF) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x2C), s8 *, 8) = 2;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x1E) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 8) = 5;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x37) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 8) = 3;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x3B) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x2C), s8 *, 8) = 1;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 8) = 4;
    }
}

M2C_UNK func_80017C30(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103304(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 8) = 4;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 8) = 2;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x3B) {
        func_80017C30(0xA);
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x59) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 8) = 1;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80103384);
M2C_UNK Obj_work_flag_change(M2C_UNK, M2C_UNK);
M2C_UNK func_8001E6C0(M2C_UNK, M2C_UNK, M2C_UNK);
extern M2C_UNK *D_800BC7F0;
extern M2C_UNK D_80123944;
extern M2C_UNK D_801239C0;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010338C(void *arg0) {
    func_8001E6C0(0, 0, 0);
    D_800BC7F0 = &D_80123944;
    M2C_FIELD(arg0, M2C_UNK **, 0xA4) = &D_801239C0;
    M2C_FIELD(arg0, s8 *, 0xB) = 0;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    Obj_work_flag_change(0x56, 0x80);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801033F8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80103438);

void func_80103710(u8 *work) {
    D_801239E8[work[0x4]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010374C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80103904);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80103998);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80103A84);
M2C_UNK func_8001EAE8(M2C_UNK *);
extern s8 D_800BBA90;
extern M2C_UNK D_80123A08;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103A8C(void *arg0) {
    void *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        D_800BBA90 = 0;
        func_80031824(M2C_FIELD(arg0, void **, 0x24));
        func_8001EAE8(&D_80123A08);
        func_80103ED0(3U);
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 1) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_v1, s8 *, 9) = 1;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80103B0C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80103B98);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80103BDC);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80103BE4);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80103C34);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80103CD8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80103DC0);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103DC8(void *arg0) {
    void *temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v0 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_v0, s8 *, 9) = 0xC;
        M2C_FIELD(temp_v0, s8 *, 0xA) = 0;
        M2C_FIELD(temp_v0, s8 *, 0xD) = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103DF4(void *arg0) {
    void *temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v0 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_v0, s8 *, 9) = 0xd;
        M2C_FIELD(temp_v0, s8 *, 0xA) = 0;
        M2C_FIELD(temp_v0, s8 *, 0xD) = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80103E20);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103EA4(void *arg0) {
    void *temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x50) {
        temp_v0 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_v0, s8 *, 9) = 0x12;
        M2C_FIELD(temp_v0, s8 *, 0xA) = 0;
        M2C_FIELD(temp_v0, s8 *, 0xD) = 0;
    }
}

extern s16 D_800C3560;
extern s16 D_800C3562;
extern s16 D_800C3564;
extern s16 D_800C356A;
extern s8 D_800C356C;
extern u8 D_800C356D;
extern u8 D_800C356E;
extern u8 D_800C356F;
extern u8 D_800C3570;
extern u8 D_800C3571;

/* Requests sound sequence `index` of bank 6 and resets the playback state. */
void func_80103ED0(u8 index) {
    D_800C356C = -1;
    D_800C356E = 6;
    D_800C356F = index;
    D_800C3560 = 0;
    D_800C3562 = 0;
    D_800C3564 = 0;
    D_800C356A = 0;
    D_800C356D = 0;
    D_800C3571 = 0xFF;
    D_800C3570 = 0xFF;
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80103F34);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80103F3C);
extern s8 D_800B55F8;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103F98(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x1F) {
        MojiTaskExec2(0, 5);
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x29) {
        D_800B55F8 = 0x2D;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) >= 0x34) {
        func_8001F158();
    }
}

M2C_UNK func_8001EAE8(M2C_UNK *);
M2C_UNK func_8001F158();
extern M2C_UNK D_80123EFC;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010400C(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x1E) {
        func_8001EAE8(&D_80123EFC);
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 3) = 0;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xE) = 0;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xD) = 1;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s16 *, 0x56) = 0x800;
        func_8001F158();
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80104084);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801041FC);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80104344);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801043F4);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801043FC);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801045AC);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801045B4);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80104654);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801046DC);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010478C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010483C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801048C4);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010494C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80104AAC);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80104B74);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80104BFC);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80104C98);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80104D20);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80104D28);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80104D84(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x1F) {
        MojiTaskExec2(0, 7);
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x29) {
        D_800B55F8 = 0x2D;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) >= 0x34) {
        func_8001F158();
    }
}

M2C_UNK func_8001EAE8(M2C_UNK *);
M2C_UNK func_8001F158();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80104DF8(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x1E) {
        func_8001EAE8(&D_80123EFC);
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 3) = 0;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xE) = 0;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xD) = 1;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s16 *, 0x56) = 0x800;
        func_8001F158();
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80104E70);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80104FE8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80105070);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801050EC);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80105234);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801052E8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801052F0);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801054A0);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801054A8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80105548);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801055D0);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80105680);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80105730);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801057B8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80105840);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801059A0);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80105A68);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80105AF0);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80105B8C);
M2C_UNK func_8001F158();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80105C14(void) {
    func_8001F158();
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80105C34);
M2C_UNK Sce_flag_on(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);
M2C_UNK func_8001E390(M2C_UNK);
M2C_UNK func_8001E6C0(M2C_UNK, M2C_UNK, M2C_UNK);
extern M2C_UNK D_80123F74;
extern M2C_UNK D_8012411C;
extern M2C_UNK D_801242C4;
extern M2C_UNK D_80124374;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80105C3C(void *arg0) {
    func_8001E6C0(0, 0, 0);
    if (Sce_flag_test(0x629) != 0) {
        D_800BC7F0 = &D_8012411C;
        M2C_FIELD(arg0, M2C_UNK **, 0xA4) = &D_80124374;
        func_8001E390(0x2E1);
    } else {
        D_800BC7F0 = &D_80123F74;
        M2C_FIELD(arg0, M2C_UNK **, 0xA4) = &D_801242C4;
    }
    M2C_FIELD(arg0, s8 *, 0xB) = 0;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s8 *, 0xB) = 0;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    Sce_flag_on(0x52C);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80105CE0);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80105D20);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80106618);
M2C_UNK func_80030150(void *, void *);
extern s32 (*D_801245AC[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80106720(void *arg0) {
    D_801245AC[M2C_FIELD(arg0, s8 *, 0xC)]();
    func_80030150(arg0 + 0x428, arg0 + 0x438);
    func_80030150(arg0 + 0x1C, arg0 + 0x14);
}

extern s32 D_800B55D8;
extern s32 D_800B55DC;
extern s32 D_800B55E0;
extern s16 D_800B55F2;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80106780(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        D_800B55E0 = 0xFE3E0000;
        D_800B55D8 = 0;
        D_800B55DC = 0;
        D_800B55F2 = 0x800;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801067BC);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801067C4);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801067CC);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010687C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801068BC);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80106A44(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    D_800C356C = 1;
    D_800C356E = 6;
    D_800C3571 = 0xA;
    D_800C356F = 0;
    D_800C3560 = arg0;
    D_800C3562 = arg1;
    D_800C3564 = arg2;
    D_800C356A = arg3;
    D_800C356D = 0;
    D_800C3570 = 2;
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80106AAC);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80106B98);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80107418);

void func_801074F0(u8 *work) {
    D_801245F0[work[0x4]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010752C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801075A0);
M2C_UNK func_8001F158();
extern s16 D_80098A72;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010772C(void *arg0) {
    if (D_80098A72 == 0) {
        M2C_FIELD(arg0, s8 *, 0xA) = 1;
        func_8001F158();
    }
}

M2C_UNK func_8001F158();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010775C(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 1) {
        MojiTaskExec2(0, 0x4A);
        M2C_FIELD(M2C_FIELD(((M2C_FIELD(arg0, u8 *, 6) * 4) + arg0), void **, 0x24), s8 *, 0xE) = 8;
        M2C_FIELD(M2C_FIELD(((M2C_FIELD(arg0, u8 *, 6) * 4) + arg0), void **, 0x24), s8 *, 0xD) = 1;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x3D) {
        func_8001F158();
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801077EC);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80107834);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80107908);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80107AE8);
M2C_UNK Obj_work_flag_change(M2C_UNK, M2C_UNK);
s8 func_80107DB0();
M2C_UNK func_80107E08(void *);
extern M2C_UNK D_801247E4;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80107AF0(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0xA4) = &D_801247E4;
    M2C_FIELD(arg0, s8 *, 0xB) = 0;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s8 *, 7) = 0;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    Obj_work_flag_change(0x56, 5);
    M2C_FIELD(arg0, s8 *, 6) = func_80107DB0();
    func_80107E08(arg0);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80107B54);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80107B94);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80107DB0);

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_80107E08(void *arg0) {
    s32 var_v0;

    if (Sce_flag_test(0x243) != 0) {
        M2C_FIELD(arg0, u8 *, 5) = (u8) (M2C_FIELD(arg0, u8 *, 5) | 1);
    }
    if (Sce_flag_test(0x244) != 0) {
        M2C_FIELD(arg0, u8 *, 5) = (u8) (M2C_FIELD(arg0, u8 *, 5) | 2);
    }
    var_v0 = Sce_flag_test(0x245);
    if (var_v0 != 0) {
        var_v0 = M2C_FIELD(arg0, u8 *, 5) | 4;
        M2C_FIELD(arg0, u8 *, 5) = (u8) var_v0;
    }
    return var_v0;
}

M2C_UNK func_8001E3F0(s16);
extern s16 D_8012462C;
extern s16 D_8012462E;
extern s16 D_80124630;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80107E8C(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 5) & 1) {
        func_8001E3F0(D_8012462C);
    }
    if (M2C_FIELD(arg0, u8 *, 5) & 2) {
        func_8001E3F0(D_8012462E);
    }
    if (M2C_FIELD(arg0, u8 *, 5) & 4) {
        func_8001E3F0(D_80124630);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80107F1C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80107F24);
M2C_UNK func_80030150(void *, void *);
extern s32 (*D_80124954[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80108074(void *arg0) {
    D_80124954[M2C_FIELD(arg0, s8 *, 0xC)]();
    func_80030150(arg0 + 0x428, arg0 + 0x438);
    func_80030150(arg0 + 0x1C, arg0 + 0x14);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801080D4);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80108170);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801081B0);
extern s32 (*D_80124958[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80108348(void *arg0) {
    D_80124958[M2C_FIELD(arg0, u8 *, 8)]();
    M2C_FIELD(arg0, s32 *, 0x35c) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80108394);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80108520);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801087A4);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801087C4);

void func_8002FEA4(void *, s32, s32, s32);
s32 func_8004B414(void *);

/* Make an actor hop: crouch, rise and fall along an arc, then land and recover. */
void func_80108830(HopActor *actor) {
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

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80108A00);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80108BF8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80108F6C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801090F0);

void func_80109348(u8 *work) {
    D_80124EF8[work[0x8]](work);
}

extern u8 D_80124EEC[];
void func_8002F9C4(s32, s32);
void func_80109544(UpdateActor *);

/* Sets up a new townsperson: settings for its kind, home position and angle,
 * activity range and first routine, then runs one update. */
void func_80109384(SpawnActor *actor) {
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
    actor->table = D_80124EEC;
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
    func_80109544((UpdateActor *)actor);
}

extern ActorParams D_8012499C[];
s32 func_8010BCB0(struct ACTOR_WORK *, s16, s32);
void func_8010BB08(UpdateActor *);
extern void (*D_80124F04[])(UpdateActor *);

void func_80109544(UpdateActor *actor) {
    ActorParams *params = &D_8012499C[actor->kind];
    UpdateState *state = &actor->state;

    if (!(func_8010BCB0((struct ACTOR_WORK *)actor, 0, state->range) & 0xFF)) {
        return;
    }
    saveActorPose(actor);
    if (state->flags & 2) {
        func_8010BB08(actor);
    }
    D_80124F04[actor->step](actor);

    finishActorUpdate(actor, state, params);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80109700);

void func_80109720(u8 *work) {
    D_80124F28[work[0xa]](work);
}

extern u8 D_80124F38[][16];

s32 func_8010BC10(u8 kind);

/* Starts the idle action and picks a random wait from the actor's table row. */
void func_8010975C(StageNpc *npc) {
    u8 *waits = D_80124F38[npc->param0 & 3];

    npc->action = func_8010BC10(npc->kind);
    npc->timer = waits[rand() & 0xF];
    npc->step++;
}

s32 func_8010BB70(u8 kind);

/* When the wait ends, starts the next action and sets how long it lasts. */
void func_801097CC(StageNpc *npc) {
    if (--npc->timer == 0) {
        if (npc->kind == 0x49) {
            npc->timer = 120;
        } else {
            npc->timer = 1;
        }
        npc->action = func_8010BB70(npc->kind);
        npc->step++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80109840(void *arg0) {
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

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801098A8);

void func_801098C4(u8 *work) {
    D_80124F78[work[0xa]](work);
}

s32 func_8010BC60(void *, s32);

/* Resets the route counters and sets the walking speed. */
void func_80109900(StageNpc *npc) {
    npc->x35C = 0;
    npc->x366 = npc->param0 * 8;
    npc->x35E = npc->x366;
    npc->speedX = func_8010BC60(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->step++;
}

extern u8 D_80124FA4[], D_80124FE4[], D_80125004[];
s32 func_8010BC20(u8 kind);

/* Picks a patrolling actor's next move at random: walk, stand, or turn round.
 * The options select one of four tables of choices. */
void func_80109958(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *delays = D_80124FE4;
    u8 *choices = D_80124FA4 + (actor->options & 0x30);
    u8 choice = choices[rand() & 0xF];

    switch (choice) {
    case 0:
        actor->action = func_8010BC20(actor->kind);
        actor->speed = func_8010BC60(actor, 1);
        break;
    case 1:
        delays += 0x10;
        actor->action = func_8010BC10(actor->kind);
        break;
    default:
        if (state->lane == state->limit) {
            choice = 0xFF;
        } else {
            actor->action = func_8010BC20(actor->kind);
            if (state->returning != 0) {
                actor->targetAngle = state->homeAngle;
            } else {
                actor->targetAngle = (state->homeAngle + 0x800) & 0xFFF;
            }
            delays = D_80125004;
        }
        break;
    }
    state->timer = delays[rand() & 0xF];
    if (choice != 0xFF) {
        actor->phase += choice + 1;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80109ABC);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80109BA0);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80109BC8);

/* Turns towards the target angle, then waits 20 frames in the idle action. */
void func_80109C44(StageNpc *npc) {
    s16 turn = func_80031D5C(npc->targetAngle, npc->angle, 0x40);

    if (turn == 0) {
        npc->timer = 20;
        npc->action = func_8010BC10(npc->kind);
        npc->step++;
    }
    npc->angle = (npc->angle + turn) & 0xFFF;
}

/* When the wait ends, starts the next action with a 70 frame timer. */
void func_80109CC0(StageNpc *npc) {
    if (--npc->timer == 0) {
        npc->action = func_8010BB70(npc->kind);
        npc->timer = 70;
        npc->step++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80109D24(void *arg0) {
    u16 temp_v0;
    u8 temp_a0;
    u8 temp_a0_2;
    void *temp_s1;

    temp_s1 = arg0 + 0x348;
    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        temp_a0 = M2C_FIELD(arg0, u8 *, 2);
        if (temp_a0 != 0x49) {
            M2C_FIELD(arg0, s8 *, 0xAC) = func_8010BC10(temp_a0);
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
            M2C_FIELD(arg0, s8 *, 0xAC) = func_8010BC20(temp_a0_2);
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

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80109E0C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80109EC8(struct ACTOR_WORK *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x350) - 1;
    M2C_FIELD(arg0, u16 *, 0x350) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        if (func_8010BCB0(arg0, 0x40, 0x64) & 0xFF) {
            if (M2C_FIELD(arg0, s16 *, 0x35E) >= (M2C_FIELD(arg0, s16 *, 0x366) - 5)) {
                M2C_FIELD(arg0, u16 *, 0x350) = 0x3CU;
                return;
            }
            M2C_FIELD(arg0, s8 *, 0xAC) = func_8010BC20(M2C_FIELD(arg0, u8 *, 2));
            M2C_FIELD(arg0, s8 *, 0xA) = 4;
            M2C_FIELD(arg0, s16 *, 0x64) = (s16) ((M2C_FIELD(arg0, u16 *, 0x56) + 0x800) & 0xFFF);
            return;
        }
        M2C_FIELD(arg0, s8 *, 0xA) = 1;
    }
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

/* When the animation ends, starts the turning action and moves to step 8. */
void func_80109F6C(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->step = 8;
        npc->action = func_8010BC20(npc->kind);
    }
}

void func_80109FB0(u8 *work) {
    D_80125014[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80109FEC);

extern u8 D_80125030[], D_80125040[];

/* Picks a patrolling actor's next move at random: walk on, stand, or look behind.
 * D_80125040 holds sixteen delays for each. */
void func_8010A020(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *delays = D_80125040;

    switch (D_80125030[rand() & 0xF]) {
    case 0:
        if (state->lane == 0) {
            actor->phase += 1;
        } else {
            actor->phase += 2;
        }
        if (actor->options & 8) {
            actor->speed = func_8010BC60(actor, 2);
            actor->action = 2;
        } else {
            actor->speed = func_8010BC60(actor, 1);
            actor->action = func_8010BC20(actor->kind);
        }
        delays = D_80125040;
        break;
    case 1:
        actor->action = func_8010BC10(actor->kind);
        delays += 0x10;
        actor->phase += 3;
        break;
    case 2:
        actor->action = func_8010BC20(actor->kind);
        delays += 0x20;
        state->laneAngle = (actor->rot.y + 0x800) & 0xFFF;
        actor->phase += 4;
        break;
    }
    state->timer = delays[rand() & 0xF];
}

/* Walks one step of a patrol. The position is reset at either end of the line so
 * that errors do not build up. */
void func_8010A18C(NpcActor *actor) {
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
    } else if ((u8)func_8010BCB0((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
        actor->action = func_8010BC10(actor->kind);
        state->timer = 60;
        actor->phase = 6;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010A360);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010A490);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010A4B8);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010A560(struct ACTOR_WORK *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x350) - 1;
    M2C_FIELD(arg0, u16 *, 0x350) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        if (func_8010BCB0(arg0, 0x40, 0x64) & 0xFF) {
            M2C_FIELD(arg0, s8 *, 0xAC) = func_8010BC20(M2C_FIELD(arg0, u8 *, 2));
            M2C_FIELD(arg0, u16 *, 0x350) = 0x64U;
            M2C_FIELD(arg0, s8 *, 0xA) = 5;
            M2C_FIELD(arg0, s16 *, 0x364) = (s16) ((M2C_FIELD(arg0, u16 *, 0x56) + 0x800) & 0xFFF);
            return;
        }
        M2C_FIELD(arg0, s8 *, 0xA) = 1;
    }
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

void func_8010A5EC(u8 *work) {
    D_80125070[work[0xa]](work);
}

/* Sets the walking speed and reads the route limits from the parameters. */
void func_8010A628(StageNpc *npc) {
    npc->speedX = func_8010BC60(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->x35C = npc->param0 * 16;
    npc->x35E = npc->param1 * 16;
    npc->step++;
}

extern u8 D_8012508C[], D_8012509C[], D_801250AC[], D_801250BC[], D_801250CC[];

/* Picks the next thing a wandering actor does (walk on, stand, run home or turn)
 * from random tables, and how long it lasts. */
void func_8010A684(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;
    u8 *choices;
    u8 *runChances;
    u8 *delays;
    u8 choice;
    u16 x;
    u16 z;

    if (actor->kind == 0x2A) {
        choices = D_8012509C;
        runChances = D_801250BC;
        delays = D_801250CC;
    } else {
        choices = D_8012508C;
        runChances = D_801250AC;
        delays = D_801250CC;
    }
    choice = choices[rand() & 0xF];
    switch (choice) {
    case 0:
        if ((actor->options & 8) || runChances[rand() & 0xF]) {
            actor->action = 2;
            actor->speed = func_8010BC60(actor, 2);
        } else {
            actor->action = func_8010BC20(actor->kind);
            actor->speed = func_8010BC60(actor, 1);
        }
        break;
    case 1:
        actor->action = func_8010BC10(actor->kind);
        break;
    case 2:
        x = actor->pos.x - state->home.x + (state->width >> 1);
        z = actor->pos.z - state->home.z + (state->depth >> 1);
        if (x < state->width && z < state->depth) {
            actor->speed = func_8010BC60(actor, 1);
            actor->action = 2;
        } else {
            choice = 0xFF;
        }
        break;
    default:
        actor->targetAngle = rand() & 0xFFF;
        actor->action = func_8010BC20(actor->kind);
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
void func_8010A8AC(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;

    if ((u8)func_8010BCB0((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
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

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010AA4C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010AA74(struct ACTOR_WORK *arg0) {
    u16 temp_v0_2;
    u8 temp_v0;

    if (func_8010BCB0(arg0, 0x40, 0x64) & 0xFF) {
        temp_v0 = M2C_FIELD(arg0, u8 *, 0xA);
        M2C_FIELD(arg0, u8 *, 0xA) = 6U;
        M2C_FIELD(arg0, s16 *, 0x360) = (s16) temp_v0;
        M2C_FIELD(arg0, s16 *, 0x362) = (s16) M2C_FIELD(arg0, u8 *, 0xAC);
        M2C_FIELD(arg0, u8 *, 0xAC) = func_8010BC10(M2C_FIELD(arg0, u8 *, 2));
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

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010AB1C);

/* Prepares a half turn, after which step 1 follows. */
void func_8010AB80(StageNpc *npc) {
    npc->targetAngle = (npc->angle + 0x800) & 0xFFF;
    npc->action = func_8010BC20(npc->kind);
    npc->x366 = 1;
    npc->step = 5;
}

void func_8010ABD0(u8 *work) {
    D_801250DC[work[0x34b]](work);
}

s32 func_80063BC8(void *, s32, s32, s32);

/* Starts a conversation: remembers the pose to return to and sets the turn rate
 * to an eighth of the angle to the player. */
void func_8010AC0C(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = func_8010BC10(actor->kind);
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010ACF8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010ADCC);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010AE70);

u8 func_8010AE70(NpcActor *actor);

/* Turns back to the angle held before the conversation, then resumes the old
 * action and routine. */
void func_8010AEF4(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = func_80031D5C(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || func_8010AE70(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

void func_8010AFB8(u8 *work) {
    D_801250EC[work[0x34b]](work);
}

/* Starts a conversation: remembers the pose to return to and sets the turn rate
 * to an eighth of the angle to the player. */
void func_8010AFF4(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = func_8010BC10(actor->kind);
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010B0E0);

/* Turns back to the angle held before the conversation, then resumes the old
 * action and routine. */
void func_8010B1B4(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = func_80031D5C(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || func_8010AE70(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

void func_8010B278(u8 *work) {
    D_801250F8[work[0x34b]](work);
}

/* Starts a conversation. If the player is not in front, the actor takes a turning
 * step first and uses its second voice line. */
void func_8010B2B4(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;
    u8 voice;

    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    if ((u8)func_8010BCB0((struct ACTOR_WORK *)actor, 0xFA, 0xC8)) {
        actor->action = func_8010BC10(actor->kind);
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
void func_8010B408(StageNpc *npc) {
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
void func_8010B458(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->action = func_8010BC10(npc->kind);
        npc->action = npc->talk.arrivalAction;
        npc->talk.flags |= 2;
        npc->routine = npc->nextRoutine & 7;
    }
}

void func_8010B4BC(u8 *work) {
    D_80125110[work[0x34b]](work);
}

extern s32 D_800A396C;
s32 func_80031198(ActorVector *, ActorVector *);
void func_80039FAC(ActorFixed *, s32, s32, s32);

/* Starts a conversation with the player held still and the camera aimed at the
 * speaker. */
void func_8010B4F8(NpcActor *actor) {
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
    actor->action = func_8010BC10(actor->kind);
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    state->step++;
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010B658);
extern M2C_UNK D_800B51C4;
extern s8 Game_work;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010B6E0(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(arg0, s16 *, 0x56) + func_80031BEC(arg0 + 0x14, &D_800B51C4, M2C_FIELD(arg0, s16 *, 0x56), M2C_FIELD(arg0, s16 *, 0x34E))) & 0xFFF);
    if (*D_800987B0 == 0) {
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) & 0xFFFB);
        M2C_FIELD(arg0, u8 *, 0x34B) = (u8) (M2C_FIELD(arg0, u8 *, 0x34B) + 2);
        M2C_FIELD(arg0, s8 *, 0xAC) = func_8010BC10(M2C_FIELD(arg0, u8 *, 2));
        func_80039E18();
        return;
    }
    if (Game_work == 6) {
        M2C_FIELD(arg0, u8 *, 0x34B) = (u8) (M2C_FIELD(arg0, u8 *, 0x34B) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010B798);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010B7F0);

void func_8010B8C4(u8 *work) {
    D_80125124[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010B900);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010B9E8);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010BA68(void *arg0) {
    s16 temp_s1;

    temp_s1 = func_80031D5C(M2C_FIELD(arg0, s16 *, 0x34C), M2C_FIELD(arg0, s16 *, 0x56), M2C_FIELD(arg0, s16 *, 0x34E));
    if ((M2C_FIELD(arg0, s8 *, 0xA7) < 0) && ((temp_s1 << 0x10) == 0)) {
        M2C_FIELD(arg0, u8 *, 0xAC) = func_8010BC10(M2C_FIELD(arg0, u8 *, 2));
        M2C_FIELD(arg0, u8 *, 0xAC) = (u8) M2C_FIELD(arg0, u8 *, 0x34A);
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) | 2);
        M2C_FIELD(arg0, s8 *, 9) = (s8) (M2C_FIELD(arg0, u8 *, 0xD) & 7);
    }
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(arg0, s16 *, 0x56) + temp_s1) & 0xFFF);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010BB08);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010BB70);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010BC10);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010BC20);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010BC60);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010BCB0);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010BD58);

void func_8010BDEC(u8 *work) {
    D_80125130[work[0x8]](work);
}

void func_8010BE28(u8 *work) {
    D_8012513C[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010BE64);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010BF78);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010C090);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010C0F4);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010C20C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010C2B4(UpdateActor *arg0) {
    if (*D_800987B0 == 0) {
        func_80039E18();
        func_800322A8(arg0, 1, 0);
        arg0->routine += 1;
        return;
    }
    func_80032488(arg0);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010C318);

void func_8010C3CC(u8 *work) {
    D_80125164[work[0x3]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010C408);

extern void (*D_80125168[])(UpdateActor *);

/* Save the previous pose, run the handler for this kind of actor and draw its shadow. */
void func_8010C4F8(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_80125168[actor->pad3[0]](actor);
    if (actor->flags & 2) {
        func_8002C8CC(actor, 12, 0x200, 0);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010C5C4);
void func_8010C5C4(UpdateActor *);
void func_8010CDB0(UpdateActor *, s32);
void func_8010CD90(UpdateActor *, s32);
u8 func_8010CF7C(FlyingActor *actor, u32 *height);
void func_8010CC40(UpdateActor *, u32);
void func_8010CCC8(UpdateActor *);
void func_8010CF08(UpdateActor *, u32);

void func_8010C698(UpdateActor *actor) {
    updateWanderingFlyer(actor, func_8010C5C4, func_8010CDB0, func_8010CD90,
                         func_8010CF7C, func_8010CC40, func_8010CCC8,
                         func_8010CF08);
}

s32 func_8010CDD8(UpdateActor *);

void func_8010CAD8(UpdateActor *actor) {
    updateTalkingActor(actor, func_8010C5C4, func_8010CDD8, 0x2A);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010CC40);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010CCC8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010CD90);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010CDB0);

extern NpcActor *D_800B5334;
extern s32 D_800A396C;
extern ActorFixed D_8012BA10;

/* If this is the actor the player is talking to, holds the player still, aims the
 * camera at the actor's head and returns 1. */
s32 func_8010CDD8(UpdateActor *update) {
    NpcActor *actor = (NpcActor *)update;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    if (D_800B5334 == actor) {
        actor->targetAngle = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        player->flags &= ~2;
        player->xBD |= 0x40;
        player->x184 = 0;
        D_8012BA10.x = actor->head.x;
        D_8012BA10.y = actor->head.y - 0x20;
        D_8012BA10.z = actor->head.z;
        func_80039FAC(&D_8012BA10, 0x100, func_80031198(&player->pos, &actor->pos) + 0x800, D_800A396C);
        return 1;
    }
    return 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010CF08);

void func_80031824(void *actor);
s32 func_80048DAC(s16 *position);

/* Moves the actor and reports its height through `height`. Returns 1 when the
 * new position is outside the map and the actor was removed. */
u8 func_8010CF7C(FlyingActor *actor, u32 *height) {
    func_8002FEA4(actor, actor->speedX, actor->speedY, 0);
    if (func_80048DAC(&actor->x)) {
        func_80031824(actor);
        return 1;
    }
    *height = func_8004B414(actor);
    return 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010CFEC);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010D050);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010D0EC);

/* Removes the actor when it falls too far below the ground. Otherwise applies
 * gravity, moves it and updates its animation unless the move removed it. */
void func_8010D180(FlyingActor *actor) {
    u32 height = (s16)func_80048E6C((u8 *)actor) - 2000;

    if (actor->y < height) {
        func_80031824(actor);
    }
    actor->speedY -= 0x10;
    if (!func_8010CF7C(actor, &height)) {
        func_80032488(actor);
    }
}

extern void (*D_80125184[])(AnimActor *);

/* Saves the previous pose, runs the current routine, then draws the shadow and
 * steps the animation. The first call only counts itself and does not animate. */
void func_8010D1F8(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_80125184[actor->type](actor);
    if (actor->flags & 2) {
        func_8002C8CC((UpdateActor *)actor, 0x30, 0x200, 0);
    }
    if (actor->step != 0) {
        func_80032488((UpdateActor *)actor);
    } else {
        actor->step++;
    }
}


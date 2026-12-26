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
/* Runs the first event handler when flag 0x1FF is clear, else the table handler for the pair of indices. */
extern s32 (*D_80122650[])();
extern s32 *D_80122610[];
extern s32 D_800989F8[];
extern s8 D_800C1B61;
extern s8 D_800C1B62;

void func_80100764(void) {
    s32 *row;

    if (Sce_flag_test(0x1FF) == 0) {
        D_80122650[D_800C1B61]((void *)D_800989F8);
    }
    if (Sce_flag_test(0x1FF) != 0) {
        row = D_80122610[D_800C1B62];
        ((void (*)(void *))row[D_800C1B61])((void *)D_800989F8);
    }
}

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

s32 func_80048E18(void *);
void func_8010214C(s32);
M2C_UNK func_80102288(s8);
extern u8 D_80122668[];
extern u8 D_80122678[];
/* One-time setup of the message state for this stage. */
void func_80100CE8(u8 *actor) {
    if (actor[4] == 0) {
        func_8010214C(3);
        if (func_80048E18(D_80122668) == 0x4B) {
            func_80102288(3);
        } else {
            func_80102288(2);
        }
        if (func_80048E18(D_80122678) != 0x4B) {
            func_80102288(5);
        }
        actor[4] = 0xFF;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100D78(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        M2C_FIELD(arg0, u8 *, 4) = 0xFFU;
    }
}

extern u8 D_80122680[];
/* One-time setup of the message state for this stage. */
void func_80100D94(u8 *actor) {
    if (actor[4] == 0) {
        func_8010214C(4);
        if (func_80048E18(D_80122668) == 0x4B) {
            func_80102288(5);
        } else {
            func_80102288(1);
        }
        if (func_80048E18(D_80122680) != 0x4B) {
            func_80102288(3);
        }
        actor[4] = 0xFF;
    }
}

/* One-time setup of the message state for this stage. */
void func_80100E24(u8 *actor) {
    if (actor[4] == 0) {
        func_8010214C(5);
        if (func_80048E18(D_80122668) == 0x4B) {
            func_80102288(5);
        } else {
            func_80102288(1);
        }
        if (func_80048E18(D_80122680) != 0x4B) {
            func_80102288(3);
        }
        actor[4] = 0xFF;
    }
}

/* One-time setup of the message state for this stage. */
void func_80100EB4(u8 *actor) {
    if (actor[4] == 0) {
        func_8010214C(6);
        if (func_80048E18(D_80122668) == 0x4B) {
            func_80102288(5);
        } else {
            func_80102288(1);
        }
        if (func_80048E18(D_80122680) != 0x4B) {
            func_80102288(3);
        }
        actor[4] = 0xFF;
    }
}

/* One-time setup of the message state for this stage. */
void func_80100F44(u8 *actor) {
    if (actor[4] == 0) {
        func_8010214C(7);
        if (func_80048E18(D_80122668) == 0x4B) {
            func_80102288(5);
        } else {
            func_80102288(1);
        }
        if (func_80048E18(D_80122680) != 0x4B) {
            func_80102288(3);
        }
        actor[4] = 0xFF;
    }
}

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
RODATA_FILE(01);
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
typedef struct { u8 flags; u8 pad1; u8 b2, b3; void *run; u8 pad8[4]; } Slot80102388;
extern s32 D_80123188[];
extern Slot80102388 gSlots80102388[] asm("D_8012B990");
/* Starts task slot arg0 on routine arg1. */
void func_80102388(u8 arg0, u8 arg1) {
    Slot80102388 *slot;

    slot = &gSlots80102388[arg0];
    slot->flags = 1;
    slot->b2 = 0;
    slot->b3 = 0;
    slot->run = *(void **)&D_80123188[arg1];
}

typedef struct { u8 flags; u8 pad[0xB]; } Slot1023D0;
extern Slot1023D0 D_8012B990[];

void func_801023D0(s32 arg0) {
    D_8012B990[arg0 & 0xFF].flags = 0;
}

#ifndef STAGE_TASK_SLOT_H
#define STAGE_TASK_SLOT_H
#include "types.h"
typedef struct StageTaskSlot {
    u8 flags;
    u8 pad01[3];
    void (*run)(struct StageTaskSlot *);
    u8 pad08[4];
} StageTaskSlot;
#endif

/* Clears the task slots and numbers them. */
void func_801023F4(void) {
    s32 i = 0;
    StageTaskSlot *slot = D_8012B990;

    for (; i < 8; i++) {
        slot->flags = 0;
        slot->pad01[0] = i;
        slot->pad01[1] = 0;
        slot->pad01[2] = 0;
        slot++;
    }
    do { slot->flags = 0; } while (0);
}

void func_80102430(u8 *work) {
    D_801231D4[work[0x4]](work);
}

RODATA_FILE(02);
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

/* Places the linked object at its start position. */
void func_80103164(u8 *actor) {
    u8 *target;

    if (*(s32 *)(actor + 0x10) == 0) {
        target = *(u8 **)(actor + 0x24);
        *(s16 *)(target + 0x14) = -0x6E0;
        *(s16 *)(target + 0x16) = -0x640;
        *(s16 *)(target + 0x18) = 0x20D0;
        *(s16 *)(target + 0x56) = 0xF80;
        *(s32 *)(target + 0x1C) = *(s16 *)(target + 0x14) << 16;
        *(s32 *)(target + 0x20) = *(s16 *)(target + 0x16) << 16;
        *(s32 *)(target + 0x24) = *(s16 *)(target + 0x18) << 16;
    }
}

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
RODATA_FILE(03);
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
extern s32 D_800B55D8;
extern s32 D_800B55DC;
extern s32 D_800B55E0;
extern s16 D_800B55E8;
extern s16 D_800B55EA;
extern s16 D_800B55EC;
extern s16 D_800B55F2;

#define W4OBJ (*(u8 **)(work + 0x24))
/* Speaks a line on one frame, then places the camera and object for the next shot. */
void func_801041FC(u8 *work) {
    if (*(s32 *)(work + 0x10) == 0x1F) {
        W4OBJ[0xE] = 8;
        W4OBJ[0xD] = 1;
        MojiTaskExec2(0, 6);
    }
    if (*(s32 *)(work + 0x10) > 0x32 && !(*(s32 *)Moji_flag & 0x08000000)) {
        D_800B55E8 = 0x269;
        D_800B55EA = -0x301;
        D_800B55EC = 0x382;
        D_800B55D8 = 0x2690000;
        D_800B55DC = 0xFCFF0000;
        D_800B55E0 = 0x3820000;
        D_800B55F2 = 0x800;
        D_800B55F8 = 0xC;
        *(s16 *)(W4OBJ + 0x14) = 0x1A1;
        *(s16 *)(W4OBJ + 0x16) = -0x301;
        *(s16 *)(W4OBJ + 0x18) = 0x385;
        *(s32 *)(W4OBJ + 0x1C) = 0x1A10000;
        *(s32 *)(W4OBJ + 0x20) = 0xFCFF0000;
        *(s32 *)(W4OBJ + 0x24) = 0x3850000;
        *(s16 *)(W4OBJ + 0x56) = 0x800;
        W4OBJ[0xE] = 1;
        W4OBJ[0xD] = 1;
        func_8001F158();
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80104344);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801043F4);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801043FC);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801045AC);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801045B4);
/* Open the message at frame 0x1F and end the event once it has closed. */
void func_80104654(u8 *work) {
    if (M2C_FIELD(work, s32 *, 0x10) == 0x1F) {
        M2C_FIELD(work, u8 **, 0x28)[0xE] = 8;
        M2C_FIELD(work, u8 **, 0x28)[0xD] = 1;
        MojiTaskExec2(0, 0x37);
    }
    if (M2C_FIELD(work, s32 *, 0x10) >= 0x33 && !(*(s32 *)Moji_flag & 0x08000000)) {
        func_8001F158();
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801046DC);
#include "stage_w5_flagbyte.h"

/* Plays the timed steps of a message event. */
void func_8010478C(u8 *work) {
    if (*(s32 *)(work + 0x10) == 1) {
        ((W5FlagByte *)&Player_work)->flags |= 2;
    }
    if (*(s32 *)(work + 0x10) == 0x10) {
        (*(u8 **)(work + 0x2C))[0xE] = 8;
        (*(u8 **)(work + 0x2C))[0xD] = 1;
        MojiTaskExec2(0, 0x39);
    }
    if (*(s32 *)(work + 0x10) >= 0x20 && !(*(s32 *)Moji_flag & 0x08000000)) {
        func_8001F158();
    }
}

/* Open the message at frame 0x10 and end the event once it has closed. */
void func_8010483C(u8 *work) {
    if (M2C_FIELD(work, s32 *, 0x10) == 0x10) {
        M2C_FIELD(work, u8 **, 0x28)[0xE] = 8;
        M2C_FIELD(work, u8 **, 0x28)[0xD] = 1;
        MojiTaskExec2(0, 0x3a);
    }
    if (M2C_FIELD(work, s32 *, 0x10) >= 0x20 && !(*(s32 *)Moji_flag & 0x08000000)) {
        func_8001F158();
    }
}

/* Open the message at frame 0x10 and end the event once it has closed. */
void func_801048C4(u8 *work) {
    if (M2C_FIELD(work, s32 *, 0x10) == 0x10) {
        M2C_FIELD(work, u8 **, 0x2c)[0xE] = 8;
        M2C_FIELD(work, u8 **, 0x2c)[0xD] = 1;
        MojiTaskExec2(0, 0x3b);
    }
    if (M2C_FIELD(work, s32 *, 0x10) >= 0x20 && !(*(s32 *)Moji_flag & 0x08000000)) {
        func_8001F158();
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010494C);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80104AAC);
/* Open the message at frame 0x10 and end the event once it has closed. */
void func_80104B74(u8 *work) {
    if (M2C_FIELD(work, s32 *, 0x10) == 0x10) {
        M2C_FIELD(work, u8 **, 0x2c)[0xE] = 8;
        M2C_FIELD(work, u8 **, 0x2c)[0xD] = 1;
        MojiTaskExec2(0, 0x3e);
    }
    if (M2C_FIELD(work, s32 *, 0x10) >= 0x20 && !(*(s32 *)Moji_flag & 0x08000000)) {
        func_8001F158();
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80104BFC);
/* Open the message at frame 0x10 and end the event once it has closed. */
void func_80104C98(u8 *work) {
    if (M2C_FIELD(work, s32 *, 0x10) == 0x10) {
        M2C_FIELD(work, u8 **, 0x2c)[0xE] = 8;
        M2C_FIELD(work, u8 **, 0x2c)[0xD] = 1;
        MojiTaskExec2(0, 0x40);
    }
    if (M2C_FIELD(work, s32 *, 0x10) >= 0x20 && !(*(s32 *)Moji_flag & 0x08000000)) {
        func_8001F158();
    }
}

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
/* Open the message at frame 0x1F and end the event once it has closed. */
void func_80104FE8(u8 *work) {
    if (M2C_FIELD(work, s32 *, 0x10) == 0x1F) {
        M2C_FIELD(work, u8 **, 0x24)[0xE] = 8;
        M2C_FIELD(work, u8 **, 0x24)[0xD] = 1;
        MojiTaskExec2(0, 0x8);
    }
    if (M2C_FIELD(work, s32 *, 0x10) >= 0x33 && !(*(s32 *)Moji_flag & 0x08000000)) {
        func_8001F158();
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80105070);

#define W4OBJ (*(u8 **)(work + 0x24))
/* Speaks a line on one frame, then places the camera and object for the next shot. */
void func_801050EC(u8 *work) {
    if (*(s32 *)(work + 0x10) == 0x1F) {
        W4OBJ[0xE] = 18;
        W4OBJ[0xD] = 1;
        MojiTaskExec2(0, 10);
    }
    if (*(s32 *)(work + 0x10) > 0x32 && !(*(s32 *)Moji_flag & 0x08000000)) {
        D_800B55E8 = 0x269;
        D_800B55EA = -0x301;
        D_800B55EC = 0x382;
        D_800B55D8 = 0x2690000;
        D_800B55DC = 0xFCFF0000;
        D_800B55E0 = 0x3820000;
        D_800B55F2 = 0x800;
        D_800B55F8 = 0xC;
        *(s16 *)(W4OBJ + 0x14) = 0x1A1;
        *(s16 *)(W4OBJ + 0x16) = -0x301;
        *(s16 *)(W4OBJ + 0x18) = 0x385;
        *(s32 *)(W4OBJ + 0x1C) = 0x1A10000;
        *(s32 *)(W4OBJ + 0x20) = 0xFCFF0000;
        *(s32 *)(W4OBJ + 0x24) = 0x3850000;
        *(s16 *)(W4OBJ + 0x56) = 0x800;
        W4OBJ[0xE] = 1;
        W4OBJ[0xD] = 1;
        func_8001F158();
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80105234);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801052E8);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801052F0);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801054A0);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801054A8);
/* Open the message at frame 0x1F and end the event once it has closed. */
void func_80105548(u8 *work) {
    if (M2C_FIELD(work, s32 *, 0x10) == 0x1F) {
        M2C_FIELD(work, u8 **, 0x28)[0xE] = 8;
        M2C_FIELD(work, u8 **, 0x28)[0xD] = 1;
        MojiTaskExec2(0, 0x37);
    }
    if (M2C_FIELD(work, s32 *, 0x10) >= 0x33 && !(*(s32 *)Moji_flag & 0x08000000)) {
        func_8001F158();
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801055D0);

/* Plays the timed steps of a message event. */
void func_80105680(u8 *work) {
    if (*(s32 *)(work + 0x10) == 1) {
        ((W5FlagByte *)&Player_work)->flags |= 2;
    }
    if (*(s32 *)(work + 0x10) == 0x10) {
        (*(u8 **)(work + 0x2C))[0xE] = 8;
        (*(u8 **)(work + 0x2C))[0xD] = 1;
        MojiTaskExec2(0, 0x41);
    }
    if (*(s32 *)(work + 0x10) >= 0x20 && !(*(s32 *)Moji_flag & 0x08000000)) {
        func_8001F158();
    }
}

/* Open the message at frame 0x10 and end the event once it has closed. */
void func_80105730(u8 *work) {
    if (M2C_FIELD(work, s32 *, 0x10) == 0x10) {
        M2C_FIELD(work, u8 **, 0x28)[0xE] = 8;
        M2C_FIELD(work, u8 **, 0x28)[0xD] = 1;
        MojiTaskExec2(0, 0x42);
    }
    if (M2C_FIELD(work, s32 *, 0x10) >= 0x20 && !(*(s32 *)Moji_flag & 0x08000000)) {
        func_8001F158();
    }
}

/* Open the message at frame 0x10 and end the event once it has closed. */
void func_801057B8(u8 *work) {
    if (M2C_FIELD(work, s32 *, 0x10) == 0x10) {
        M2C_FIELD(work, u8 **, 0x2c)[0xE] = 8;
        M2C_FIELD(work, u8 **, 0x2c)[0xD] = 1;
        MojiTaskExec2(0, 0x43);
    }
    if (M2C_FIELD(work, s32 *, 0x10) >= 0x20 && !(*(s32 *)Moji_flag & 0x08000000)) {
        func_8001F158();
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80105840);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801059A0);
/* Open the message at frame 0x10 and end the event once it has closed. */
void func_80105A68(u8 *work) {
    if (M2C_FIELD(work, s32 *, 0x10) == 0x10) {
        M2C_FIELD(work, u8 **, 0x2c)[0xE] = 8;
        M2C_FIELD(work, u8 **, 0x2c)[0xD] = 1;
        MojiTaskExec2(0, 0x3e);
    }
    if (M2C_FIELD(work, s32 *, 0x10) >= 0x20 && !(*(s32 *)Moji_flag & 0x08000000)) {
        func_8001F158();
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80105AF0);
/* Open the message at frame 0x10 and end the event once it has closed. */
void func_80105B8C(u8 *work) {
    if (M2C_FIELD(work, s32 *, 0x10) == 0x10) {
        M2C_FIELD(work, u8 **, 0x2c)[0xE] = 8;
        M2C_FIELD(work, u8 **, 0x2c)[0xD] = 1;
        MojiTaskExec2(0, 0x40);
    }
    if (M2C_FIELD(work, s32 *, 0x10) >= 0x20 && !(*(s32 *)Moji_flag & 0x08000000)) {
        func_8001F158();
    }
}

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
RODATA_FILE(04);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80105D20);
RODATA_FILE(05);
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
RODATA_FILE(06);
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
s32 func_80042238(struct PL_WORK2 *);
M2C_UNK func_80053AA4(M2C_UNK);
M2C_UNK func_801080D4(void *);
M2C_UNK func_80108170(void *);
extern s8 D_800989FC;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801081B0(void *arg0) {
    u8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 4);
    switch (temp_v1) {
    case 0:
        if (func_80042238(&Player_work) != 0) {
            func_801080D4(arg0);
            func_8001EC0C();
            M2C_FIELD(arg0, u8 *, 4) = (u8) (M2C_FIELD(arg0, u8 *, 4) + 1);
            return;
        }
    default:
        return;
    case 1:
        if (*M2C_FIELD(arg0, u8 **, 0xA4) == 0xFF) {
            M2C_FIELD(arg0, u8 *, 4) = (u8) (M2C_FIELD(arg0, u8 *, 4) + 1);
        }
        if (func_8001DE84() != 0) {
            M2C_FIELD(arg0, u8 *, 4) = 0xAU;
        }
        /* fallthrough */
    case 2:
        func_80108170(arg0);
        func_80108074(&Player_work);
        func_8001EC0C();
        func_8001F070();
        if (M2C_FIELD(arg0, u8 *, 4) == 2) {
            M2C_FIELD(arg0, u8 *, 4) = 0xBU;
            return;
        }
        break;
    case 10:
        func_80053AA4(0);
        func_8001D494(0, 1, 0);
        func_8003697C();
        M2C_FIELD(arg0, u8 *, 4) = (u8) (M2C_FIELD(arg0, u8 *, 4) + 1);
        func_80031824(M2C_FIELD(arg0, void **, 0x24));
        func_80031824(M2C_FIELD(arg0, void **, 0x28));
        return;
    case 11:
        func_80031824(M2C_FIELD(arg0, void **, 0x2C));
        func_80031824(M2C_FIELD(arg0, void **, 0x30));
        func_80042314(&Player_work);
        D_800A395C = 1;
        func_80039820();
        M2C_FIELD(arg0, s8 *, 0) = 0;
        D_800989FC = 0;
        break;
    }
}
/* Warning: struct PL_WORK2 is not defined (only forward-declared) */

extern s32 (*D_80124958[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80108348(void *arg0) {
    D_80124958[M2C_FIELD(arg0, u8 *, 8)]();
    M2C_FIELD(arg0, s32 *, 0x35c) = 0;
}

extern u8 **D_80098844;
extern u8 D_80124978[];
s32 func_80036478(void *, s32, s32);
s32 func_80108520(void *);

/* Set up the actor: clear its motion, load its health, pick a first state. */
void func_80108394(u8 *work) {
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
    M2C_FIELD(work, u8 **, 0x78) = D_80124978;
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
    func_80108520(work);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_80108520);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_801087A4);
#include "stage_bits_state.h"
/* Latch the request bit while the counter is non-zero. */
void func_801087C4(u8 *actor) {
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
s32 func_80031F84(void *, void *, s16, s32);
extern u8 D_80124984[];
extern u8 D_80124988[][4];
void func_80047228(void *, void *, s32);

typedef struct { s16 x, y, z, pad; } Vec16_8010B0C4;

typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 tick;
    u8 pad6[2];
    s16 x8;
    u8 padA[0x14 - 0xA];
    s32 hit;
    u8 pad18[4];
    u8 from[0x18];
    s16 dropped;
} State_8010B0C4;

typedef struct {
    u8 pad0[0xA];
    u8 stage, sub;
    u8 padC[8];
    Vec16_8010B0C4 pos;
    u8 pad1C[0x44 - 0x1C];
    s16 speed, rise;
    u8 pad48[6];
    s16 fall;
    u8 pad50[6];
    s16 angle;
    u8 pad58[0xA4 - 0x58];
    u8 xA4;
    u8 padA5[7];
    u8 action;
    u8 padAD[0x110 - 0xAD];
    u8 x110;
    u8 pad111[0x15E - 0x111];
    s16 x15E;
    u8 pad160[0x180 - 0x160];
    Vec16_8010B0C4 parts[57];
    State_8010B0C4 state;
} Actor_8010B0C4;

/* One of the routines of a large enemy: it drops things from four of its
   parts (stage 4), then hops away (stages 0 to 2) and waits for the animation
   to end (stage 3).
   Stage 4: every 64 ticks, at the tick listed for the current set, an effect
   is started at each of the set's four parts, each 12 lower than the one
   before. A hit with bit 0x20000000 turns it to face away from where the hit
   came from and starts the hop.
   Stage 0 writes the speed twice, as the original does: the first two stores
   are dead and the old compiler leaves them in. */
void func_80108BF8(Actor_8010B0C4 *actor) {
    State_8010B0C4 *state = &actor->state;
    s32 i;
    u8 *effect;
    s32 hit;

    switch (actor->stage) {
    case 4:
        if (!(state->hit & 0x20000000)) {
            if (state->tick == D_80124984[actor->sub] && state->dropped < 3) {
                for (i = 0; i < 4; i++) {
                    effect = func_80031618();
                    if (effect == NULL) {
                        break;
                    }
                    effect[0] = 3;
                    effect[2] = 0x83;
                    effect[3] = 0;
                    *(s16 *)(effect + 0x1C) = actor->parts[D_80124988[actor->sub][i]].x;
                    *(s16 *)(effect + 0x1E) = actor->parts[D_80124988[actor->sub][i]].y - i * 0xC;
                    *(s16 *)(effect + 0x20) = actor->parts[D_80124988[actor->sub][i]].z;
                }
                actor->sub = (actor->sub + 1) & 3;
            }
            state->tick = (state->tick + 1) & 0x3F;
            break;
        }
        hit = func_80031F84(&actor->pos, state->from, actor->angle, 0);
        if (hit & 0xFFFF0000) {
            actor->angle = (hit + 0x800) & 0xFFF;
        } else {
            actor->angle = hit;
        }
        *(s16 *)&actor->stage = 0;
    case 0:
        actor->action = 4;
        actor->speed = -0x100;
        actor->rise = 0x300;
        actor->sub = 0;
        actor->x110 = 7;
        actor->stage++;
        state->x8 = 0;
        state->tick = 0;
        state->flags = (state->flags | 0x20) & 0xFFB3;
        actor->speed = 0x100;
        actor->rise = -0x300;
        actor->fall = 0x80;
        Sound_call2(0xA2, (s16 *)&actor->pos);
    case 1:
    case 2:
        func_8002FEA4(actor, actor->speed, actor->rise, 0);
        actor->rise += actor->fall;
        hit = func_8004B414(actor);
        if (hit != 0) {
            if (hit & 0xF00) {
                actor->angle = (actor->angle + 0x800) & 0xFFF;
            }
            if (hit & 0x1000) {
                if (!(state->flags & 0x40)) {
                    state->flags |= 0x40;
                    if ((state->flags & 0x80) && state->dropped < 3) {
                        state->dropped++;
                        func_80047228(actor, &actor->pos, 1);
                    }
                    state->flags |= 0x80;
                }
                Sound_call2(0xDA, (s16 *)&actor->pos);
                actor->speed = 0x60;
                actor->rise = -0x200;
                actor->stage++;
            }
        }
        break;
    case 3:
        if (actor->xA4 == 0) {
            actor->sub = 0;
            actor->action = 5;
            actor->stage++;
        }
        break;
    }
    actor->x15E = 0x190C;
}

typedef struct { u8 b[8]; } Bytes8_8010B438;
typedef struct { s32 w[4]; } Words4_8010B438;

/* Walks toward the player, turning back at walls and ledges, until the timer lapses. */
void func_80108F6C(u8 *actor) {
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

extern u8 D_80124998[];
s32 func_80031F84(void *, void *, s16, s32);

/* Apply damage: lose health, scatter four pieces on death, else stagger. */
s32 func_801090F0(u8 *work) {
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
                    joint1 = work + D_80124998[i] * 8;
                    M2C_FIELD(part, u16 *, 0x1C) = M2C_FIELD(joint1, u16 *, 0x180);
                    joint2 = work + D_80124998[i] * 8;
                    M2C_FIELD(part, u16 *, 0x1E) = M2C_FIELD(joint2, u16 *, 0x182) - i * 12;
                    joint3 = work + D_80124998[i] * 8;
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

/* Patrol update: count down, turn around or pick the next action. */
void func_80109ABC(NpcActor *actor) {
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
    } else if (func_8010BCB0((void *) actor, 0x40, 0x64) & 0xFF) {
        actor->action = func_8010BC10(actor->kind);
        actor->state.patrol.timer = 0x3C;
        actor->phase = 9;
    }
}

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

/* Turn toward the target angle and walk, or flip direction when aligned. */
void func_8010A360(u8 *work) {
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
        if ((u8)func_8010BCB0((void *)work, 0x40, 0x64)) {
            work[0xAC] = func_8010BC10(work[2]);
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

extern s8 D_800987B0[];
extern u8 Moji_flag[8];
/* Turns the actor toward the player and switches motion once the message flag allows. */
void func_8010ACF8(u8 *actor) {
    u8 *st = actor + 0x348;
    u8 *pl = (u8 *)&Player_work;

    if (!(actor[0xD] & 0x40)) {
        ((struct { s16 v; } *)(actor + 0x56))->v = (*(u16 *)(actor + 0x56) + func_80031BEC(actor + 0x14, pl + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x34E))) & 0xFFF;
        if (*(s32 *)Moji_flag & 0x200000) {
            actor[0xAC] = func_8010BB70(actor[2]);
            st[3] = st[3] + 1;
        }
    }
    if (D_800987B0[0] == 0) {
        st[3] = 3;
        *(u16 *)st &= 0xFFFB;
        actor[0xAC] = func_8010BC10(actor[2]);
    }
}

extern M2C_UNK D_800B51C4;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010ADCC(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(arg0, s16 *, 0x56) + func_80031BEC(arg0 + 0x14, &D_800B51C4, M2C_FIELD(arg0, s16 *, 0x56), M2C_FIELD(arg0, s16 *, 0x34E))) & 0xFFF);
    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        M2C_FIELD(arg0, s8 *, 0xAC) = func_8010BC10(M2C_FIELD(arg0, u8 *, 2));
        M2C_FIELD(arg0, u8 *, 0x34B) = (u8) (M2C_FIELD(arg0, u8 *, 0x34B) - 1);
    }
    if (*D_800987B0 == 0) {
        M2C_FIELD(arg0, u8 *, 0x34B) = 3U;
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) & 0xFFFB);
        M2C_FIELD(arg0, s8 *, 0xAC) = func_8010BC10(M2C_FIELD(arg0, u8 *, 2));
    }
}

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

/* Turns the actor toward the player and switches motion once the message flag allows. */
void func_8010B0E0(u8 *actor) {
    u8 *st = actor + 0x348;
    u8 *pl = (u8 *)&Player_work;

    if (!(actor[0xD] & 0x40)) {
        ((struct { s16 v; } *)(actor + 0x56))->v = (*(u16 *)(actor + 0x56) + func_80031BEC(actor + 0x14, pl + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x34E))) & 0xFFF;
        if (*(s32 *)Moji_flag & 0x200000) {
            actor[0xAC] = func_8010BB70(actor[2]);
            st[3] = st[3] + 1;
        }
    }
    if (D_800987B0[0] == 0) {
        st[3] = 3;
        *(u16 *)st &= 0xFFFB;
        actor[0xAC] = func_8010BC10(actor[2]);
    }
}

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

/* Start turning toward the player. */
void func_8010B900(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    u8 old = actor->action;

    actor->action = 8;
    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = old;
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &D_800B51C4, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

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

extern NpcActor *D_800B5334;

/* If this actor is the current talk partner, pick its reply state by kind. */
void func_8010BB08(UpdateActor *actor) {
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
s32 func_8010BB70(u8 kind) {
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

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010BC10);
INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010BC20);
extern u8 D_80124E7C[];
/* Pick a height or size value for this actor kind. */
s32 func_8010BC60(void *arg, s32 mode) {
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
    return D_80124E7C[actor->kind];
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010BCB0);
extern void (*D_80125150[])(UpdateActor *);
void func_8010BD58(UpdateActor *arg0) {
    arg0->x15E = 0x4210;
    if (arg0->flags & 2) {
        func_8002C8CC(arg0, 0x30, 0x200, 0);
    }
    D_80125150[arg0->pad3[0]](arg0);
    if (arg0->step != 0) {
        func_80051B68(arg0, 3, -1, 0);
    } else {
        func_80051B68(arg0, 1, -1, 0);
    }
}

void func_8010BDEC(u8 *work) {
    D_80125130[work[0x8]](work);
}

void func_8010BE28(u8 *work) {
    D_8012513C[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST06/../../../asm/ST06/ovl0__progbin_r3_st06.bin/nonmatchings/Code801004B4", func_8010BE64);
extern u8 D_800B526D;
extern s16 D_8012BA08;

/* When this actor is the talk partner, frame the player and start talking. */
void func_8010BF78(UpdateActor *actor) {
    u8 *player = (u8 *)&Player_work;
    ActorFixed target;

    if ((u8 *)D_800B5334 == (u8 *)actor) {
        D_800B5334 = 0;
        player[0] &= 0xFD;
        D_800B526D |= 0x80;
        target.x = M2C_FIELD(actor, s16 *, 0x180);
        target.y = M2C_FIELD(actor, s16 *, 0x182) - 0x20;
        target.z = M2C_FIELD(actor, s16 *, 0x184);
        func_80039FAC(&target, 0x100, func_80031198((ActorVector *)(player + 0x14), &actor->pos) + 0x800, D_800A396C);
        func_800322A8(actor, 1, 0);
        D_8012BA08 = func_80031198(&actor->pos, (ActorVector *)(player + 0x14));
        actor->routine = 2;
    } else if ((s8)actor->options == 0) {
        func_80032488(actor);
    } else {
        func_800322A8(actor, (s8)actor->padE[0], 0);
        actor->options = 0;
    }
}

/* Move, then end the actor or start the queued animation. */
void func_8010C090(UpdateActor *actor) {
    func_8002FEA4(actor, actor->forward, 0, 0);
    if (M2C_FIELD(actor, s8 *, 0xD) == 0) {
        func_80032488(actor);
        return;
    }
    func_800322A8(actor, M2C_FIELD(actor, s8 *, 0xE), 0);
    M2C_FIELD(actor, s8 *, 0xD) = 0;
}

extern u8 D_80125158[];
typedef struct {
    u8 flags;
    u8 pad1[7];
    u8 routine;
    u8 pad9[4];
    s8 done, kind;
    u8 padF;
    void *table;
    s16 x, y, z, pad1A;
    s32 fx, fy, fz, pad28;
    s16 homeX, homeY, homeZ, pad32;
    s32 homeFx, homeFy, homeFz, pad40;
    s16 speed, sink, x48, pad4A;
    s16 x4C, x4E, x50, pad52;
    u16 rx, ry, rz, pad5A;
    u16 homeRx, homeRy, homeRz, pad62;
    s16 radius;
    u8 pad66[0x78 - 0x66];
    s32 x78;
    u8 pad7C[0x158 - 0x7C];
    s32 scaleXY, scaleZ_pad;
} Spawned_8010C0F4;

/* Saves the spawn pose as the home pose and starts the idle motion. */
void func_8010C0F4(u8 *arg) {
    Spawned_8010C0F4 *obj = (Spawned_8010C0F4 *)arg;

    obj->flags |= 2;
    func_8002F9C4((s32)obj, 0);
    obj->table = D_80125158;
    *(s32 *)(arg + 0x158) = 0x02000200;
    *(s32 *)(arg + 0x15C) = 0x200;
    obj->rx = 0;
    obj->rz = 0;
    obj->x78 = 0;
    obj->speed = 0;
    obj->sink = 0;
    obj->fx = obj->x << 16;
    obj->fy = obj->y << 16;
    obj->fz = obj->z << 16;
    *(s16 *)(arg + 0x15E) = 0x4210;
    obj->homeFz = obj->fz;
    obj->homeX = obj->x;
    obj->homeY = obj->y;
    obj->homeZ = obj->z;
    obj->homeRx = obj->rx;
    obj->homeRy = obj->ry;
    obj->homeRz = obj->rz;
    obj->homeFx = obj->fx;
    obj->homeFy = obj->fy;
    obj->x48 = 0;
    obj->x4C = 0;
    obj->x4E = 0;
    obj->x50 = 0;
    obj->radius = 0x80;
    func_800322A8(obj, obj->kind, 0);
    obj->done = 0;
    obj->routine++;
}

/* Turn to face the target; once aligned and idle, start the next action. */
void func_8010C20C(UpdateActor *actor) {
    s16 turn = func_80031D5C(D_8012BA08, actor->rot.y, actor->turnRate);

    actor->rot.y = ((u16)actor->rot.y + turn) & 0xFFF;
    if (turn == 0 && func_8003A13C() == 0) {
        func_80063BC8(&actor->pos, 3, 0, (s8)actor->padA[2]);
        func_800322A8(actor, 8, 0);
        actor->step = 1;
        actor->routine++;
    } else {
        func_80032488(actor);
    }
}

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

/* Turns toward the saved heading, then hands control back to the player. */
void func_8010C318(UpdateActor *actor) {
    u8 *player = (u8 *)&Player_work;
    s16 turn = func_80031D5C(actor->prevRot.y, actor->rot.y, actor->turnRate);

    actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    if (turn == 0 && func_8003A13C() == 0) {
        func_800322A8(actor, 0, 0);
        actor->step = 0;
        D_800B526D &= 0x7F;
        player[0] |= 2;
        actor->routine = 1;
    } else {
        func_80032488(actor);
    }
}

void func_8010C3CC(u8 *work) {
    D_80125164[work[0x3]](work);
}

void func_8002F9EC(UpdateActor *, s32);

/* Sets the actor's colours once, then keeps its previous transform current. */
void func_8010C408(UpdateActor *actor) {
    if (actor->routine == 0) {
        actor->flags |= 2;
        func_8002F9EC(actor, 0);
        *(s32 *)((u8 *)actor + 0x158) = 0x02000200;
        *(s32 *)((u8 *)actor + 0x15C) = 0x200;
        *(u16 *)((u8 *)actor + 0x15E) = 0x4210;
        func_800322A8(actor, 0, 0);
        actor->routine++;
    } else {
        actor->prevPos = actor->pos;
        actor->prevFixed = actor->fixed;
        actor->prevRot = actor->rot;
        func_80032488(actor);
    }
}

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

extern u8 D_80125178[];
/* Set up the actor: flags, drawing values and starting height. */
void func_8010C5C4(UpdateActor *actor) {
    s16 height;

    actor->rot.x = 0;
    actor->rot.z = 0;
    actor->turnRate = 0x40;
    actor->flags |= 2;
    func_8002F9C4((s32) actor, 0);
    M2C_FIELD(actor, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(actor, s32 *, 0x15C) = 0x200;
    actor->x15E = 0x4210;
    M2C_FIELD(actor, u8 **, 0x78) = D_80125178;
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

void func_8010C5C4(UpdateActor *);
void func_8010CDB0(UpdateActor *, s32);
void func_8010CD90(UpdateActor *, s32);
u8 func_8010CF7C(FlyingActor *actor, u32 *height);
void func_8010CC40(UpdateActor *, u32);
void func_8010CCC8(UpdateActor *);
void func_8010CF08(UpdateActor *, u32);

RODATA_FILE(07);
void func_8010C698(UpdateActor *actor) {
    updateWanderingFlyer(actor, func_8010C5C4, func_8010CDB0, func_8010CD90,
                         func_8010CF7C, func_8010CC40, func_8010CCC8,
                         func_8010CF08);
}

s32 func_8010CDD8(UpdateActor *);

void func_8010CAD8(UpdateActor *actor) {
    updateTalkingActor(actor, func_8010C5C4, func_8010CDD8, 0x2A);
}

/* Pick the actor's yaw rate: random when no flags are set, else by flag. */
void func_8010CC40(UpdateActor *actor, u32 mask) {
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
void func_8010CCC8(UpdateActor *actor) {
    u32 dist = func_80030254(&Player_work, actor);

    if (dist < 0x258) {
        if (dist < 0x190) {
            if (actor->routine != 4) {
                actor->routine = 4;
            }
        } else if (actor->routine != 3) {
            actor->routine = 3;
            func_800322A8(actor, 2, 0);
            func_8010CDB0(actor, 0);
            func_8010CD90(actor, 1);
        }
    } else if ((u32)(actor->routine - 1) >= 2) {
        actor->routine = 1;
        func_800322A8(actor, 1, 0);
        func_8010CDB0(actor, 0);
        func_8010CD90(actor, 1);
    }
}

/* Sets the flag byte at 0x107: 0 when flag is nonzero, otherwise -1. */
void func_8010CD90(UpdateActor *actor, s32 flag) {
    s8 value;

    if (flag & 0xFF) {
        *(s8 *)((u8 *)actor + 0x107) = 0;
        return;
    }
    value = -1;
    *(s8 *)((u8 *)actor + 0x107) = value;
}

/* Set or clear the two status bytes. */
void func_8010CDB0(UpdateActor *actor, s32 flag) {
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
/* Save the pose (position, fixed point, rotation), then run the routine at offset 8. */
typedef struct { s16 x, y, z, pad; } ActorVec16;
typedef struct { s32 x, y, z, pad; } ActorVec32;
extern void (*D_80125170[])();

void func_8010D050(u8 *actor) {
    *(ActorVec16 *)(actor + 0x2C) = *(ActorVec16 *)(actor + 0x14);
    *(ActorVec32 *)(actor + 0x34) = *(ActorVec32 *)(actor + 0x1C);
    *(ActorVec16 *)(actor + 0x5C) = *(ActorVec16 *)(actor + 0x54);
    D_80125170[actor[8]](actor);
}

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


#include "common.h"
#include "stage_script_state.h"
#include "stage_face_cue.h"
#include "stage_face_track.h"
#include "stage_small_face_anim.h"
#include "stage_sequence_work.h"
#include "stage_palette_anim.h"
#include "auto_draft.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_80105B80[])(u8 *);
extern void (*D_801066C4[])(u8 *);
extern void (*D_801066D0[])(u8 *);
extern void (*D_801066D8[])(u8 *);
extern void (*D_801066E8[])(u8 *);
extern void (*D_80106908[])(u8 *);
extern void (*D_80106BFC[])(u8 *);
extern void (*D_80106F04[])(u8 *);

extern u8 D_801054D4[];
extern u8 D_80105584[];
extern u8 D_801055B4[];
extern u8 D_801055B8[];
extern u8 D_801055F0[];
extern u8 D_80105604[];

/* Points the scene system's scratchpad slots at this stage's tables. */
void func_80100048(void) {
    *(u8 **)0x1F800058 = D_801054D4;
    *(u8 **)0x1F80005C = D_80105584;
    *(u8 **)0x1F800060 = D_801055B4;
    *(u8 **)0x1F800064 = D_801055B8;
    *(u8 **)0x1F800068 = D_801055F0;
    *(u8 **)0x1F80006C = D_80105604;
}

INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_801000B0);
extern s32 D_800989FC;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010020C(void) {
    D_800989FC = 0;
}

extern s8 D_800C1B62;
extern s8 D_800C1B61;
extern u8 D_800989F8[];
extern void (**D_80105B40[])(void *);
/* Run the current script step. */
void func_8010021C(void) {
    D_80105B40[D_800C1B62][D_800C1B61](&D_800989F8);
}

M2C_UNK func_8001DDE4(M2C_UNK);
extern s8 D_800C1B92;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100270(void *arg0) {
    if ((D_800C1B92 & 0x80) && (M2C_FIELD(arg0, u8 *, 4) == 0)) {
        func_8001DDE4(0xA);
        M2C_FIELD(arg0, u8 *, 4) = (u8) (M2C_FIELD(arg0, u8 *, 4) + 1);
    }
}

M2C_UNK func_8001DDE4(M2C_UNK);
extern s8 D_800C1B62;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801002CC(void *arg0) {
    M2C_UNK var_a0;

    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        var_a0 = 0x16;
        if (D_800C1B62 == 6) {
            var_a0 = 0x24;
        }
        func_8001DDE4(var_a0);
        M2C_FIELD(arg0, u8 *, 4) = (u8) (M2C_FIELD(arg0, u8 *, 4) + 1);
    }
}

void func_80100330(u8 *work) {
    D_80105B80[work[0x4]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_8010036C);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80100598);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_801006D8);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_801007E0);
extern s8 D_800BBA90;
extern s8 D_800BBAC8;
extern s8 D_800BBB38;
extern s8 D_800BBC18;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100834(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        D_800BBA90 = 0;
        D_800BBAC8 = 3;
        D_800BBB38 = 3;
        D_800BBC18 = 3;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_8010086C);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80100944);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_801009B8);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80100B14);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80100B98);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80100C4C);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80100CCC);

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

/* Requests sound sequence `index` of bank 7 and resets the playback state. */
void func_80100CD4(u8 index) {
    D_800C356C = -1;
    D_800C356E = 7;
    D_800C356F = index;
    D_800C3560 = 0;
    D_800C3562 = 0;
    D_800C3564 = 0;
    D_800C356A = 0;
    D_800C356D = 0;
    D_800C3571 = 0xFF;
    D_800C3570 = 0xFF;
}

extern s16 D_800C3564;
extern s16 D_800C3562;
extern s16 D_800C3560;
extern s16 D_800C356A;
extern s8 D_800C356C;
extern u8 D_800C356D;
extern u8 D_800C356E;
extern u8 D_800C356F;
extern u8 D_800C3570;
extern u8 D_800C3571;

/* Requests sound sequence `index` of bank 7 and resets the playback state. */
void func_80100D38(u8 index) {
    D_800C356C = -1;
    D_800C356E = 7;
    D_800C356F = index;
    D_800C3564 = 0;
    D_800C3562 = 0;
    D_800C3560 = 0;
    D_800C356A = 0;
    D_800C356D = 0;
    D_800C3571 = 0xFF;
    D_800C3570 = 0xFF;
}

INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80100D9C);
extern s8 D_800BBB00;
extern s8 D_800BBB70;
extern s8 D_800BBBA8;
extern s8 D_800BBBE0;
typedef struct { s8 bits; } FlagByte80100ED0;

/* When the actor is idle, plays cue 5 and clears the two low flag bits. */
void func_80100ED0(u8 *work) {
    if (*(s32 *)(work + 0x10) == 0) {
        func_80100D38(5);
        **(u8 **)(work + 0x24) &= 0xFD;
        ((FlagByte80100ED0 *)&D_800BBA90)->bits &= ~3;
        D_800BBB00 &= ~3;
        D_800BBB70 &= ~3;
        D_800BBBA8 &= ~3;
        D_800BBBE0 &= ~3;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80100F8C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010117C(void *arg0) {
    void *temp_v1;
    void *temp_v1_2;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_v1, s8 *, 9) = 2;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x96) {
        temp_v1_2 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_v1_2, s8 *, 9) = 3;
        M2C_FIELD(temp_v1_2, s8 *, 0xA) = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_801011C4);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101258(void *arg0) {
    void *temp_v1;
    void *temp_v1_2;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_v1, s8 *, 9) = 4;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x3c) {
        temp_v1_2 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_v1_2, s8 *, 9) = 5;
        M2C_FIELD(temp_v1_2, s8 *, 0xA) = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801012A0(void *arg0) {
    void *temp_v1;
    void *temp_v1_2;
    void *temp_v1_3;
    void *temp_v1_4;
    void *temp_v1_5;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x3C), s8 *, 0x110) = 0xA;
        temp_v1 = M2C_FIELD(arg0, void **, 0x44);
        M2C_FIELD(temp_v1, s8 *, 0xC) = 1;
        M2C_FIELD(temp_v1, s8 *, 9) = 6;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
        temp_v1_2 = M2C_FIELD(arg0, void **, 0x48);
        M2C_FIELD(temp_v1_2, s16 *, 0x38) = 0x180;
        M2C_FIELD(temp_v1_2, s16 *, 0x3A) = -0xC8;
        M2C_FIELD(temp_v1_2, s16 *, 0x3C) = 0;
        M2C_FIELD(temp_v1_2, s8 *, 9) = 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x1E) {
        temp_v1_3 = M2C_FIELD(arg0, void **, 0x48);
        M2C_FIELD(temp_v1_3, s16 *, 0x38) = -0x80;
        M2C_FIELD(temp_v1_3, s16 *, 0x3A) = -0xC8;
        M2C_FIELD(temp_v1_3, s16 *, 0x3C) = 0;
        M2C_FIELD(temp_v1_3, s8 *, 9) = 1;
        M2C_FIELD(temp_v1_3, s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x28) {
        temp_v1_4 = M2C_FIELD(arg0, void **, 0x44);
        M2C_FIELD(temp_v1_4, s8 *, 0x110) = 9;
        M2C_FIELD(temp_v1_4, s8 *, 0xC) = 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x3C) {
        temp_v1_5 = M2C_FIELD(arg0, void **, 0x38);
        M2C_FIELD(temp_v1_5, s8 *, 9) = 2;
        M2C_FIELD(temp_v1_5, s8 *, 0xA) = 0;
    }
}

void func_8001E6C0(s32, s32, s32);
void func_8001EAE8(void *);
extern u8 *D_800BC7F0;
extern u8 D_80106164[];
extern u8 D_8010622C[];
extern u8 D_80106354[];
/* Load the stage's tables and register its ten sound entries. */
void func_8010136C(u8 *actor) {
    s32 i;

    func_8001E6C0(0, 0, 0);
    D_800BC7F0 = D_8010622C;
    *(u8 **) (actor + 0xA4) = D_80106354;
    for (i = 0; i < 10; i++) {
        func_8001EAE8(&D_80106164[i * 0x14]);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_801013F0);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80101430);

extern s16 D_800C3564;
extern s16 D_800C3562;
extern s16 D_800C3560;
extern s16 D_800C356A;
extern s8 D_800C356C;
extern u8 D_800C356D;
extern u8 D_800C356E;
extern u8 D_800C356F;
extern u8 D_800C3570;
extern u8 D_800C3571;

/* Requests sound sequence `index` of bank 7 and resets the playback state. */
void func_80101678(u8 index) {
    D_800C356C = -1;
    D_800C356E = 7;
    D_800C356F = index;
    D_800C3564 = 0;
    D_800C3562 = 0;
    D_800C3560 = 0;
    D_800C356A = 0;
    D_800C356D = 0;
    D_800C3571 = 0xFF;
    D_800C3570 = 0xFF;
}

INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_801016DC);

/* When the actor is idle, plays cue 5 and clears the two low flag bits. */
void func_80101810(u8 *work) {
    if (*(s32 *)(work + 0x10) == 0) {
        func_80101678(5);
        **(u8 **)(work + 0x24) &= 0xFD;
        ((struct { s8 bits; } *)&D_800BBA90)->bits &= ~3;
        D_800BBB00 &= ~3;
        D_800BBB70 &= ~3;
        D_800BBBA8 &= ~3;
        D_800BBBE0 &= ~3;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_801018CC);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80101A54);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80101A98);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80101AFC);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101BB8(void *arg0) {
    void *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x2C);
        M2C_FIELD(temp_v1, s8 *, 9) = 6;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101BE0(void *arg0) {
    void *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_v1, s8 *, 9) = 9;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101C08(void *arg0) {
    void *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_v1, s8 *, 9) = 10;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80101C30);
extern u8 D_80106394[];
extern u8 D_80106448[];
extern u8 D_801065E4[];
/* Load the stage's tables and register its ten sound entries. */
void func_80101D5C(u8 *actor) {
    s32 i;

    func_8001E6C0(0, 0, 0);
    D_800BC7F0 = D_80106448;
    *(u8 **) (actor + 0xA4) = D_801065E4;
    for (i = 0; i < 10; i++) {
        func_8001EAE8(&D_80106394[i * 0x14]);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80101DE0);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80101E20);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_8010205C);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_8010212C);
M2C_UNK func_80032488(void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801021DC(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 9) == 0) {
        func_800322A8(arg0, (s32) M2C_FIELD(arg0, s8 *, 0xD), 0);
        M2C_FIELD(arg0, u8 *, 9) = (u8) (M2C_FIELD(arg0, u8 *, 9) + 1);
        return;
    }
    func_80032488(arg0);
}

M2C_UNK func_8002C8CC(void *, M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK func_80032488(void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102238(void *arg0) {
    M2C_UNK var_a1;

    if (M2C_FIELD(arg0, u8 *, 9) == 0) {
        func_800322A8(arg0, (s32) M2C_FIELD(arg0, s8 *, 0xD), 0);
        M2C_FIELD(arg0, u8 *, 9) = (u8) (M2C_FIELD(arg0, u8 *, 9) + 1);
    } else {
        func_80032488(arg0);
    }
    var_a1 = 0x28;
    if (M2C_FIELD(arg0, s16 *, 0x158) == 0x400) {
        var_a1 = 0x50;
    }
    func_8002C8CC(arg0, var_a1, 0x200, 0);
}

M2C_UNK func_8002C8CC(void *, M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK func_80032488(void *);
extern s32 D_800C4C58;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801022B8(void *arg0) {
    if (D_800C4C58 < 0x14) {
        M2C_FIELD(arg0, u16 *, 0x18) = (u16) (M2C_FIELD(arg0, u16 *, 0x18) - 3);
        M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 0xFFFC6A7F);
    } else if (D_800C4C58 < 0x28) {
        M2C_FIELD(arg0, u16 *, 0x14) = (u16) (M2C_FIELD(arg0, u16 *, 0x14) + 1);
        M2C_FIELD(arg0, u16 *, 0x18) = (u16) (M2C_FIELD(arg0, u16 *, 0x18) - 1);
        M2C_FIELD(arg0, s32 *, 0x1C) = (s32) (M2C_FIELD(arg0, s32 *, 0x1C) + 0x19581);
        M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) - 0x19581);
    }
    if (M2C_FIELD(arg0, u8 *, 9) == 0) {
        func_800322A8(arg0, (s32) M2C_FIELD(arg0, s8 *, 0xD), 0);
        M2C_FIELD(arg0, u8 *, 9) = (u8) (M2C_FIELD(arg0, u8 *, 9) + 1);
    } else {
        func_80032488(arg0);
    }
    func_8002C8CC(arg0, 0x28, 0x200, 0);
}

void func_8002FEA4(void *, s32, s32, s32);
void func_800322A8(void *, s32, s32);

/* Moves the actor and starts or advances its animation. */
void func_8010239C(u8 *actor) {
    func_8002FEA4(actor, 0x80, 0, 0);
    if (actor[9] == 0) {
        func_800322A8(actor, *(s8 *)(actor + 0xD), 0);
        actor[9]++;
    } else {
        func_80032488(actor);
    }
    func_8002C8CC(actor, 0x28, 0x200, 0);
}

M2C_UNK func_8002C8CC(void *, M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK func_80032488(void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010241C(void *arg0) {
    if (D_800C4C58 < 0x14) {
        M2C_FIELD(arg0, u16 *, 0x18) = (u16) (M2C_FIELD(arg0, u16 *, 0x18) - 3);
        M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 0xFFFC6A7F);
        M2C_FIELD(arg0, u16 *, 0x14) = (u16) (M2C_FIELD(arg0, u16 *, 0x14) - 3);
        M2C_FIELD(arg0, s32 *, 0x1C) = (s32) (M2C_FIELD(arg0, s32 *, 0x1C) + 0xFFFC6A7F);
    } else if (D_800C4C58 < 0x28) {
        M2C_FIELD(arg0, u16 *, 0x18) = (u16) (M2C_FIELD(arg0, u16 *, 0x18) - 1);
        M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 0xFFFE6A7F);
    }
    if (M2C_FIELD(arg0, u8 *, 9) == 0) {
        func_800322A8(arg0, (s32) M2C_FIELD(arg0, s8 *, 0xD), 0);
        M2C_FIELD(arg0, u8 *, 9) = (u8) (M2C_FIELD(arg0, u8 *, 9) + 1);
    } else {
        func_80032488(arg0);
    }
    func_8002C8CC(arg0, 0x50, 0x200, 0);
}

INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80102500);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80102590);

/* Moves the actor and starts or advances its animation. */
void func_80102678(u8 *actor) {
    func_8002FEA4(actor, 0x40, 0, 0);
    if (actor[9] == 0) {
        func_800322A8(actor, *(s8 *)(actor + 0xD), 0);
        actor[9]++;
    } else {
        func_80032488(actor);
    }
    func_8002C8CC(actor, 0x28, 0x200, 0);
}

/* Resets the actor's model and colour words, then advances its state. */
void func_801026F8(void *arg0) {
    u8 *work = arg0;

    func_8002F9C4(work, 0);
    func_800322A8(work, 0, 0);
    *(s32 *)(work + 0x158) = 0x02000200;
    *(s32 *)(work + 0x15C) = 0x42100200;
    work[8]++;
    func_80102A24(work);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102760(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        func_800322A8(arg0, 0, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

void func_800322A8(void *, s32, s32);

/* On the first step, starts animation 1 and advances. */
void func_801027AC(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 1, 0);
        actor[0xA]++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801027F8(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        M2C_FIELD(arg0, s8 *, 0x110) = 9;
        M2C_FIELD(arg0, s8 *, 0x100) = 0xC;
        func_800322A8(arg0, 2, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102854(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        M2C_FIELD(arg0, s8 *, 0x110) = 9;
        func_800322A8(arg0, 3, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* On the first step, starts animation 4 and advances. */
void func_801028A8(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 4, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 5 and advances. */
void func_801028F4(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 5, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 6 and advances. */
void func_80102940(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 6, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 7 and advances. */
void func_8010298C(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 7, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 8 and advances. */
void func_801029D8(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 8, 0);
        actor[0xA]++;
    }
}

M2C_UNK func_80030150(void *, void *);
M2C_UNK func_80032488(void *);
extern s32 (*D_801066A0[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102A24(void *arg0) {
    D_801066A0[M2C_FIELD(arg0, u8 *, 9)]();
    func_80030150(arg0 + 0x1C, arg0 + 0x14);
    if (M2C_FIELD(arg0, s8 *, 0xC) == 0) {
        func_80032488(arg0);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80102A90);

void func_80102AB0(u8 *work) {
    D_801066C4[work[0x8]](work);
}

void func_80102AEC(u8 *work) {
    D_801066D0[work[0x3]](work);
}

#include "stage_kept_transform.h"

void func_8002F9C4(void *, s32);

/* Sets the actor's colours once, then keeps its previous transform current. */
void func_80102B28(u8 *actor) {
    if (actor[8] == 0) {
        actor[0] |= 2;
        func_8002F9C4(actor, 0);
        *(s32 *)(actor + 0x158) = 0x02000200;
        *(s32 *)(actor + 0x15C) = 0x200;
        *(u16 *)(actor + 0x15E) = 0x4210;
        func_800322A8(actor, 0, 0);
        actor[8]++;
    } else {
        *(KeptPos *)(actor + 0x2C) = *(KeptPos *)(actor + 0x14);
        *(KeptFixed *)(actor + 0x34) = *(KeptFixed *)(actor + 0x1C);
        *(KeptPos *)(actor + 0x5C) = *(KeptPos *)(actor + 0x54);
        func_80032488(actor);
    }
}

/* Resets the actor's model and colour words, then advances its state. */
void func_80102C18(void *arg0) {
    u8 *work = arg0;

    func_8002F9C4(work, 0);
    func_800322A8(work, 0, 0);
    *(s32 *)(work + 0x158) = 0x02000200;
    *(s32 *)(work + 0x15C) = 0x42100200;
    work[8]++;
    func_80102CCC(work);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102C80(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        func_800322A8(arg0, 0, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

extern s32 (*D_801066D4[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102CCC(void *arg0) {
    D_801066D4[M2C_FIELD(arg0, u8 *, 9)]();
    func_80030150(arg0 + 0x1C, arg0 + 0x14);
    func_80032488(arg0);
}

M2C_UNK func_8003187C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102D28(void) {
    func_8003187C();
}

void func_80102D48(u8 *work) {
    D_801066D8[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80102D84);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80102EA8);
/* Resets the actor's model and colour words, then advances its state. */
void func_80102FCC(void *arg0) {
    u8 *work = arg0;

    func_8002F9C4(work, 0);
    func_800322A8(work, 0, 0);
    *(s32 *)(work + 0x158) = 0x02000200;
    *(s32 *)(work + 0x15C) = 0x42100200;
    work[8]++;
    func_80103080(work);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103034(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        func_800322A8(arg0, 0, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

extern s32 (*D_801066E4[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103080(void *arg0) {
    D_801066E4[M2C_FIELD(arg0, u8 *, 9)]();
    func_80030150(arg0 + 0x1C, arg0 + 0x14);
    func_80032488(arg0);
}

M2C_UNK func_8003187C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801030DC(void) {
    func_8003187C();
}

void func_801030FC(u8 *work) {
    D_801066E8[work[0x8]](work);
}

extern ScriptState D_80108C10;

s32 func_8002D404(s32, s32, s32, s32);
void func_8002D320(void *, s32, s32);

/* Restarts the current animation script and applies its first entry. */
void func_80103138(u8 *actor) {
    s32 value;

    D_80108C10.frame = 0;
    value = func_8002D404(*D_80108C10.entry, 0x33, 0x37, 5);
    func_8002D320(*(void **)(actor + 0x88), 0x10000F, value);
}

extern ScriptState D_80108C18;

/* Restarts the current animation script and applies its first entry. */
void func_80103194(u8 *actor) {
    s32 value;

    D_80108C18.frame = 0;
    value = func_8002D404(*D_80108C18.entry, 0x33, 0x37, 5);
    func_8002D320(*(void **)(actor + 0x88), 0x120011, value);
}

INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_801031F0);

struct SCENE_WORK;
extern struct SCENE_WORK Scene_work;
extern FaceCue *D_80108C20, *D_80108C24;
extern u8 *D_80106720[], *D_801067F4[];
extern ScriptState D_80108C10, D_80108C18;
void func_801031F0(void *);

/* Start the next frame list of either track when its cue comes up, then update the face. */
void func_80103318(void *actor) {
    CueScene *scene = (CueScene *)&Scene_work;

    if (*(u8 *)&D_80108C20->scene != 0xFF && D_80108C20->scene == scene->scene &&
        D_80108C20->time == scene->time) {
        D_80108C10.entry = D_80106720[D_80108C20->frames];
        func_80103138(actor);
        D_80108C20++;
    }
    if (*(u8 *)&D_80108C24->scene != 0xFF && D_80108C24->scene == scene->scene &&
        D_80108C24->time == scene->time) {
        D_80108C18.entry = D_801067F4[D_80108C24->frames];
        func_80103194(actor);
        D_80108C24++;
    }
    func_801031F0(actor);
}

INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80103460);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010351C(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        func_800322A8(arg0, 0, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* On the first step, starts animation 1 and advances. */
void func_80103568(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 1, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 1 and advances. */
void func_801035B4(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 1, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 2 and advances. */
void func_80103600(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 2, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 3 and advances. */
void func_8010364C(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 3, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 4 and advances. */
void func_80103698(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 4, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 5 and advances. */
void func_801036E4(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 5, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 6 and advances. */
void func_80103730(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 6, 0);
        actor[0xA]++;
    }
}

M2C_UNK func_80030150(void *, void *);
M2C_UNK func_80032488(void *);
extern s32 (*D_801068E8[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010377C(void *arg0) {
    D_801068E8[M2C_FIELD(arg0, u8 *, 9)]();
    func_80030150(arg0 + 0x1C, arg0 + 0x14);
    if (M2C_FIELD(arg0, s8 *, 0xC) == 0) {
        func_80032488(arg0);
    }
    func_80103318(arg0);
}

M2C_UNK func_8003187C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801037F0(void) {
    func_8003187C();
}

void func_80103810(u8 *work) {
    D_80106908[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_8010384C);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80103A24);

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_80103A6C(u8 *actor, SmallFaceAnim *face) {
    s8 next;

    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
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
    if (next != 0x7E) {
        if (next == 0x7F) {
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

extern ScriptState D_80108C28;

/* Restarts the current animation script and applies its first entry. */
void func_80103BB4(u8 *actor) {
    s32 value;

    D_80108C28.frame = 0;
    value = func_8002D404(*D_80108C28.entry, 0x2A, 0x40, 6);
    func_8002D320(*(void **)(actor + 0x88), 0x110010, value);
}

extern ScriptState D_80108C30;

/* Restarts the current animation script and applies its first entry. */
void func_80103C10(u8 *actor) {
    s32 value;

    D_80108C30.frame = 0;
    value = func_8002D404(*D_80108C30.entry, 0x2A, 0x40, 6);
    func_8002D320(*(void **)(actor + 0x88), 0x130012, value);
}

INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80103C6C);

struct SCENE_WORK;
extern struct SCENE_WORK Scene_work;
extern FaceCue *D_80108C38, *D_80108C3C;
extern u8 *D_80106A38[], *D_80106AC8[];
extern ScriptState D_80108C28, D_80108C30;
void func_80103C6C(void *);

/* Start the next frame list of either track when its cue comes up, then update the face. */
void func_80103D94(void *actor) {
    CueScene *scene = (CueScene *)&Scene_work;

    if (*(u8 *)&D_80108C38->scene != 0xFF && D_80108C38->scene == scene->scene &&
        D_80108C38->time == scene->time) {
        D_80108C28.entry = D_80106A38[D_80108C38->frames];
        func_80103BB4(actor);
        D_80108C38++;
    }
    if (*(u8 *)&D_80108C3C->scene != 0xFF && D_80108C3C->scene == scene->scene &&
        D_80108C3C->time == scene->time) {
        D_80108C30.entry = D_80106AC8[D_80108C3C->frames];
        func_80103C10(actor);
        D_80108C3C++;
    }
    func_80103C6C(actor);
}

INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80103EDC);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103F90(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        func_800322A8(arg0, 0, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

/* On the first step, starts animation 1 and advances. */
void func_80103FDC(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 1, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 2 and advances. */
void func_80104028(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 2, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 3 and advances. */
void func_80104074(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 3, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 4 and advances. */
void func_801040C0(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 4, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 5 and advances. */
void func_8010410C(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 5, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 1 and advances. */
void func_80104158(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 1, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 2 and advances. */
void func_801041A4(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 2, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 3 and advances. */
void func_801041F0(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 3, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 4 and advances. */
void func_8010423C(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 4, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 5 and advances. */
void func_80104288(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 5, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 6 and advances. */
void func_801042D4(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 6, 0);
        actor[0xA]++;
    }
}

M2C_UNK func_80030150(void *, void *);
M2C_UNK func_80032488(void *);
extern s32 (*D_80106BCC[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80104320(void *arg0) {
    D_80106BCC[M2C_FIELD(arg0, u8 *, 9)]();
    func_80030150(arg0 + 0x1C, arg0 + 0x14);
    if (M2C_FIELD(arg0, s8 *, 0xC) == 0) {
        func_80032488(arg0);
    }
    func_80103D94(arg0);
}

M2C_UNK func_8003187C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80104394(void) {
    func_8003187C();
}

void func_801043B4(u8 *work) {
    D_80106BFC[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_801043F0);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_801043F8);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80104520(void *arg0) {
    M2C_FIELD(arg0, u16 *, 0xC) = (u16) (M2C_FIELD(arg0, u16 *, 0xC) + 0x18);
    M2C_FIELD(arg0, u16 *, 0xE) = (u16) (M2C_FIELD(arg0, u16 *, 0xE) + 0x14);
}

INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_8010453C);
extern void (*D_80106C1C[])();
extern void (*D_80106C14[])();

/* Run the handler for the actor's state, or its start-up handler by kind. */
void func_801046A0(u8 *work) {
    void (*handler)();

    if (M2C_FIELD(work, s8 *, 0xD) == 0) {
        handler = D_80106C14[work[3]];
    } else {
        handler = D_80106C1C[work[3]];
    }
    handler();
}

INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_8010470C);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_801047E0);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80104904);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_801049F4);
M2C_UNK func_80104B34(void *);
s32 rand();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80104AB4(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xD) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0x3D48002E;
    M2C_FIELD(arg0, u8 *, 0) = (u8) (M2C_FIELD(arg0, u8 *, 0) | 0x22);
    M2C_FIELD(arg0, s8 *, 0x22) = (s8) (((rand() & 3) << 5) + 0x20);
    M2C_FIELD(arg0, s8 *, 0x23) = 0;
    M2C_FIELD(arg0, s16 *, 0x26) = 0;
    M2C_FIELD(arg0, s32 *, 0x38) = 0x80000;
    M2C_FIELD(arg0, s16 *, 0x3E) = 0;
    M2C_FIELD(arg0, s16 *, 0x3C) = 0;
    M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
    func_80104B34(arg0);
}

INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80104B34);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80104CD4);
s32 rand();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80104CF4(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xD) = (s8) ((rand() & 7) + 0x1E);
    M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
}

INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80104D34);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80104DF0);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80104E10);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80104E7C);

void func_80104EF4(u8 *work) {
    D_80106F04[work[0x8]](work);
}

extern u16 D_800AD168[];
extern PaletteStep *D_80106DF4[];

/* Starts the palette animation chosen by the actor kind. */
void func_80104F30(PaletteAnim *anim) {
    PaletteStep *step;

    anim->steps = anim->step = D_80106DF4[anim->kind];
    anim->duration = anim->step->duration;
    step = anim->steps;
    anim->timer = 0;
    anim->to = &D_800AD168[step->paletteLow + (step->paletteHigh << 8)];
    if (func_80105228(anim) != 0) {
        Close_EVE_WORK(anim);
    }
    anim->pad4[4] = 1;
}

s32 func_80105228(PaletteAnim *anim);
void func_80105034(PaletteAnim *anim);
void Close_EVE_WORK(void *work);

/* Advances the timer. When the delay has passed and func_80105228 reports the
 * end, closes the work. The per-frame update runs either way. */
void func_80104FCC(SequenceWork *work) {
    work->timer++;
    if (work->timer > work->delay && func_80105228(work)) {
        Close_EVE_WORK(work);
    }
    func_80105034((PaletteAnim *)work);
}

extern PaletteTarget D_80106E60[];

void func_80105034(PaletteAnim *anim) {
    s32 first = D_80106E60[anim->kind].first;
    u16 blend = D_80106E60[anim->kind].blend;
    s32 count = D_80106E60[anim->kind].count;

    writePalette(anim, first, blend, count);
}

extern u16 D_800AD168[];

/* Advance a palette animation to its next step. Returns -1 once it has ended. */
s32 func_80105228(PaletteAnim *anim) {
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


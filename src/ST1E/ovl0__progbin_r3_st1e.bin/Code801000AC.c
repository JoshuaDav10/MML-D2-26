#include "common.h"
#include "stage_script_state.h"
#include "stage_face_cue.h"
#include "stage_sequence_work.h"
#include "stage_palette_anim.h"
#include "auto_draft.h"

typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  x4;       /* 0x04 - event step */
} EVE_WORK;

void func_8001DDE4(s32);

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_801058DC[])(u8 *);
extern void (*D_80105BB0[])(u8 *);

extern u8 D_80103DC8[];
extern u8 D_80103F3C[];
extern u8 D_80103F58[];
extern u8 D_8010403C[];
extern u8 D_801040C8[];
extern u8 D_801040E4[];
extern u8 D_800B5320;

/* Points the scene system's scratchpad slots at this stage's tables. */
void func_801000AC(void) {
    *(u8 **)0x1F800058 = D_80103DC8;
    *(u8 **)0x1F80005C = D_80103F3C;
    *(u8 **)0x1F800060 = D_80103F58;
    *(u8 **)0x1F800064 = D_8010403C;
    *(u8 **)0x1F800068 = D_801040C8;
    *(u8 **)0x1F80006C = D_801040E4;
    D_800B5320 = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_8010011C);
extern s32 D_800989FC;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010028C(void) {
    D_800989FC = 0;
}

extern s8 D_800C1B62;
extern s8 D_800C1B61;
extern u8 D_800989F8[];
extern void (**D_8010440C[])(void *);
/* Run the current script step. */
void func_8010029C(void) {
    D_8010440C[D_800C1B62][D_800C1B61](&D_800989F8);
}

void func_801002F0(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DDE4(76);
        evp->x4++;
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

/* Requests sound sequence `index` of bank 30 and resets the playback state. */
void func_8010033C(u8 index) {
    D_800C356C = -1;
    D_800C356E = 30;
    D_800C356F = index;
    D_800C3560 = 0;
    D_800C3562 = 0;
    D_800C3564 = 0;
    D_800C356A = 0;
    D_800C356D = 0;
    D_800C3571 = 0xFF;
    D_800C3570 = 0xFF;
}

INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_801003A0);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_8010043C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801004F8(void *arg0) {
    void *temp_v1;
    void *temp_v1_2;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x2c);
        M2C_FIELD(temp_v1, s8 *, 9) = 1;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
        temp_v1_2 = M2C_FIELD(arg0, void **, 0x30);
        M2C_FIELD(temp_v1_2, s8 *, 9) = 2;
        M2C_FIELD(temp_v1_2, s8 *, 0xA) = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100530(void *arg0) {
    void *temp_v0;
    void *temp_v0_2;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v0 = M2C_FIELD(arg0, void **, 0x2C);
        M2C_FIELD(temp_v0, s8 *, 9) = 2;
        M2C_FIELD(temp_v0, s8 *, 0xA) = 0;
        temp_v0_2 = M2C_FIELD(arg0, void **, 0x30);
        M2C_FIELD(temp_v0_2, s8 *, 9) = 0;
        M2C_FIELD(temp_v0_2, s8 *, 0xA) = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100568(void *arg0) {
    u8 *temp_v1;
    void *temp_v1_2;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, u8 **, 0x2C);
        *temp_v1 &= 0xFD;
        temp_v1_2 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_v1_2, u8 *, 0xA) = (u8) (M2C_FIELD(temp_v1_2, u8 *, 0xA) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_801005B0);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010061C(void *arg0) {
    u8 *temp_v1_2;
    void *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_v1, u8 *, 0xA) = (u8) (M2C_FIELD(temp_v1, u8 *, 0xA) + 1);
        temp_v1_2 = M2C_FIELD(arg0, u8 **, 0x2C);
        *temp_v1_2 &= 0xFD;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80100664);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801006E0(void *arg0) {
    void *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_v1, s8 *, 9) = 2;
        M2C_FIELD(temp_v1, s32 *, 0x1C) = 0xFF8D0000;
        M2C_FIELD(temp_v1, s32 *, 0x24) = 0xFEE50000;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
        M2C_FIELD(temp_v1, s16 *, 0x56) = 0xCE4;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100720(void *arg0) {
    void *temp_v1;
    void *temp_v1_2;
    void *temp_v1_3;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x2C);
        M2C_FIELD(temp_v1, s8 *, 9) = 1;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
        temp_v1_2 = M2C_FIELD(arg0, void **, 0x30);
        M2C_FIELD(temp_v1_2, s8 *, 9) = 2;
        M2C_FIELD(temp_v1_2, s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x23) {
        temp_v1_3 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_v1_3, u8 *, 0xA) = (u8) (M2C_FIELD(temp_v1_3, u8 *, 0xA) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100780(void *arg0) {
    void *temp_v1;
    void *temp_v1_2;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x2c);
        M2C_FIELD(temp_v1, s8 *, 9) = 3;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
        temp_v1_2 = M2C_FIELD(arg0, void **, 0x30);
        M2C_FIELD(temp_v1_2, s8 *, 9) = 1;
        M2C_FIELD(temp_v1_2, s8 *, 0xA) = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_801007B8);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801008F0(void *arg0) {
    u8 *temp_v1;
    u8 *temp_v1_2;
    u8 *temp_v1_3;
    u8 *temp_v1_4;
    u8 *temp_v1_5;
    u8 *temp_v1_6;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, u8 **, 0x34);
        *temp_v1 |= 2;
        temp_v1_2 = M2C_FIELD(arg0, u8 **, 0x38);
        *temp_v1_2 |= 2;
        temp_v1_3 = M2C_FIELD(arg0, u8 **, 0x3C);
        *temp_v1_3 |= 2;
        temp_v1_4 = M2C_FIELD(arg0, u8 **, 0x40);
        *temp_v1_4 |= 2;
        temp_v1_5 = M2C_FIELD(arg0, u8 **, 0x48);
        *temp_v1_5 |= 2;
        temp_v1_6 = M2C_FIELD(arg0, u8 **, 0x4C);
        *temp_v1_6 |= 2;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80100998);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80100A14);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80100A90);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100C2C(void *arg0) {
    void *temp_v1;
    void *temp_v1_2;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x2c);
        M2C_FIELD(temp_v1, s8 *, 9) = 4;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
        temp_v1_2 = M2C_FIELD(arg0, void **, 0x30);
        M2C_FIELD(temp_v1_2, s8 *, 9) = 2;
        M2C_FIELD(temp_v1_2, s8 *, 0xA) = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100C64(void *arg0) {
    void *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_v1, s8 *, 9) = 4;
        M2C_FIELD(temp_v1, s32 *, 0x1C) = 0xffb90000;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
        M2C_FIELD(temp_v1, s32 *, 0x20) = 0xff9f0000;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80100C9C);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80100D84);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100E60(void *arg0) {
    void *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_8010033C(3U);
        temp_v1 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v1, s8 *, 9) = 2;
        M2C_FIELD(temp_v1, s16 *, 0x15C) = 0x200;
        M2C_FIELD(temp_v1, s16 *, 0x15A) = 0x200;
        M2C_FIELD(temp_v1, s16 *, 0x158) = 0x200;
        M2C_FIELD(temp_v1, s32 *, 0x20) = 0xFEA20000;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
        M2C_FIELD(temp_v1, s32 *, 0x1C) = 0;
        M2C_FIELD(temp_v1, s32 *, 0x24) = 0x0FA00000;
        M2C_FIELD(temp_v1, s16 *, 0x56) = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80100ED4);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80101078);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80101118);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80101158);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80101350);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_801013FC);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_801014A8);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80101554);
/* Sets the sprite up, plays its animation once and keeps it drawn. */
void func_80101600(u8 *work) {
    void func_8002F9C4(s32, s32);
    M2C_UNK func_80030150(u8 *, u8 *);
    void func_800322A8(void *, s32, s32);
    M2C_UNK func_80032488(u8 *);
    void func_8002C8CC(u8 *, s32, s32, s32);

    if (work[8] == 0) {
        func_8002F9C4((s32)work, 0);
        *(s32 *)(work + 0x158) = 0x2000200;
        *(s32 *)(work + 0x15C) = 0x42100200;
        work[8]++;
    }
    if (work[9] == 0) {
        if (work[0xA] == 0) {
            func_800322A8(work, 0, 0);
            work[0xA]++;
        }
    } else {
        if (work[0xA] == 0) {
            func_800322A8(work, 1, 0);
            work[0xA]++;
        }
    }
    func_80030150(work + 0x1C, work + 0x14);
    func_80032488(work);
    if (work[0] & 2) {
        func_8002C8CC(work, 0x32, 0x2AB, 0);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_801016EC);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80101798);
/* Sets the sprite up, plays its animation once and keeps it drawn. */
void func_80101844(u8 *work) {
    void func_8002F9C4(s32, s32);
    M2C_UNK func_80030150(u8 *, u8 *);
    void func_800322A8(void *, s32, s32);
    M2C_UNK func_80032488(u8 *);
    void func_8002C8CC(u8 *, s32, s32, s32);

    if (work[8] == 0) {
        func_8002F9C4((s32)work, 0);
        *(s32 *)(work + 0x158) = 0x2000200;
        *(s32 *)(work + 0x15C) = 0x42100200;
        work[8]++;
    }
    if (work[9] == 0) {
        if (work[0xA] == 0) {
            func_800322A8(work, 0, 0);
            work[0xA]++;
        }
    } else {
        if (work[0xA] == 0) {
            func_800322A8(work, 1, 0);
            work[0xA]++;
        }
    }
    func_80030150(work + 0x1C, work + 0x14);
    func_80032488(work);
    if (work[0] & 2) {
        func_8002C8CC(work, 0x32, 0x2AB, 0);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80101930);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_801019C0);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80101AF0);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80101B54);
/* Move the actor forward at a fixed speed. */
void func_80101B5C(void *work) {
    func_8002FEA4(work, 0x80, 0, 0);
}

/* Move the actor forward at a fixed speed. */
void func_80101B84(void *work) {
    func_8002FEA4(work, 0x100, 0, 0);
}

INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80101BAC);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101BF4(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 0xfff36886);
}

M2C_UNK func_80030150(u8 *, u8 *);
M2C_UNK func_80032488(u8 *);
extern s32 (*D_80104A24[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101C0C(u8 *work) {
    D_80104A24[M2C_FIELD(work, u8 *, 9)]();
    if (M2C_FIELD(work, s8 *, 0xD) == 0) {
        func_80030150(work + 0x1C, work + 0x14);
        func_80032488(work);
    }
}

void func_80101AF0(u8 *work);
void func_80101C0C(u8 *work);

/* Runs the setup on the first frame and the update on every frame. */
void func_80101C74(u8 *work) {
    if (work[0x8] == 0) {
        func_80101AF0(work);
    }
    func_80101C0C(work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80101CB8);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101CF8(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        func_800322A8(arg0, 2, 0x3B);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

void func_800322A8(void *, s32, s32);

/* On the first step, starts animation 1 and advances. */
void func_80101D44(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 1, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 2 and advances. */
void func_80101D90(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 2, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 3 and advances. */
void func_80101DDC(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 3, 0);
        actor[0xA]++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101E28(void *arg0) {
    M2C_FIELD(arg0, u16 *, 0x58) = (u16) (M2C_FIELD(arg0, u16 *, 0x58) + 0x11C);
}

INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80101E3C);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80101EA4);
M2C_UNK func_80032538(u8 *);
M2C_UNK func_800334C4(u8 *);
extern s32 (*D_80104A4C[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101EC4(u8 *arg0) {
    D_80104A4C[M2C_FIELD(arg0, u8 *, 8)]();
    if (M2C_FIELD(arg0, s8 *, 0xD) == 0) {
        func_80030150(arg0 + 0x1C, arg0 + 0x14);
        if (M2C_FIELD(arg0, u8 *, 9) == 4) {
            func_80032538(arg0);
            func_800334C4(arg0);
            return;
        }
        func_80032488(arg0);
    }
}

extern ScriptState D_801098E8;

s32 func_8002D404(u8, s32, s32, s32);
void func_8002D320(void *, s32, s32);

/* Restarts the current animation script and applies its first entry. */
void func_80101F54(u8 *actor) {
    s32 value;

    D_801098E8.frame = 0;
    value = func_8002D404(*D_801098E8.entry, 0x2A, 0x33, 6);
    func_8002D320(*(void **)(actor + 0x88), 0x110010, value);
}

extern ScriptState D_801098F0;

/* Restarts the current animation script and applies its first entry. */
void func_80101FB0(u8 *actor) {
    s32 value;

    D_801098F0.frame = 0;
    value = func_8002D404(*D_801098F0.entry, 0x2A, 0x33, 6);
    func_8002D320(*(void **)(actor + 0x88), 0x130012, value);
}

typedef struct { s16 value, frames; } Entry_801031F0;

#define FRAMES_801031F0(track) (((Entry_801031F0 *)(track).entry)->frames)

/* Steps two animation tracks. A negative frame count jumps back in the list,
   zero stops the track, and otherwise the entry is held for that many frames. */
void func_8010200C(void *actor) {
    if (FRAMES_801031F0(D_801098E8) != 0) {
        if (FRAMES_801031F0(D_801098E8) < 0) {
            D_801098E8.entry += FRAMES_801031F0(D_801098E8) * 4;
            ((void (*)(void *))func_80101F54)(actor);
        } else if (++D_801098E8.frame == FRAMES_801031F0(D_801098E8)) {
            D_801098E8.entry += 4;
            ((void (*)(void *))func_80101F54)(actor);
        }
    }
    if (FRAMES_801031F0(D_801098F0) != 0) {
        if (FRAMES_801031F0(D_801098F0) < 0) {
            D_801098F0.entry += FRAMES_801031F0(D_801098F0) * 4;
            ((void (*)(void *))func_80101FB0)(actor);
        } else if (++D_801098F0.frame == FRAMES_801031F0(D_801098F0)) {
            D_801098F0.entry += 4;
            ((void (*)(void *))func_80101FB0)(actor);
        }
    }
}
#undef FRAMES_801031F0

struct SCENE_WORK;
extern struct SCENE_WORK Scene_work;
extern FaceCue *D_801098F8, *D_801098FC;
extern u8 *D_80104C54[], *D_80104CA8[];
extern ScriptState D_801098E8, D_801098F0;
void func_8010200C(void *);

/* Start the next frame list of either track when its cue comes up, then update the face. */
void func_80102134(void *actor) {
    CueScene *scene = (CueScene *)&Scene_work;

    if (*(u8 *)&D_801098F8->scene != 0xFF && D_801098F8->scene == scene->scene &&
        D_801098F8->time == scene->time) {
        D_801098E8.entry = D_80104C54[D_801098F8->frames];
        func_80101F54(actor);
        D_801098F8++;
    }
    if (*(u8 *)&D_801098FC->scene != 0xFF && D_801098FC->scene == scene->scene &&
        D_801098FC->time == scene->time) {
        D_801098F0.entry = D_80104CA8[D_801098FC->frames];
        func_80101FB0(actor);
        D_801098FC++;
    }
    func_8010200C(actor);
}

void func_8002F9C4(s32, s32);
extern FaceCue D_80104CFC;
extern FaceCue D_80104D8C;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010227C(u8 *work) {
    func_8002F9C4((s32)work, 0);
    M2C_FIELD(work, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(work, s32 *, 0x15C) = 0x42100200;
    D_801098F8 = &D_80104CFC;
    D_801098FC = &D_80104D8C;
    M2C_FIELD(work, u8 *, 8) = (u8) (M2C_FIELD(work, u8 *, 8) + 1);
}

typedef struct {
    u8 pad0[0xA];
    u8 step;
    u8 padB[2];
    u8 active;
    u8 padE[0x98 - 0xE];
    u8 *command;
} StageSequenceStep;

/* Start a sequence, then wait for command 9 before advancing again. */
void func_801022F0(StageSequenceStep *work) {
    switch (work->step) {
    case 0:
        func_800322A8(work, 0x10, 0);
        work->active = 1;
        work->step++;
        break;
    case 2:
        work->active = 0;
        if (*work->command == 9) {
            work->active = 1;
            work->step++;
        }
        break;
    case 1:
    case 3:
        break;
    case 4:
        work->active = 0;
        break;
    }
}

// Plays an animation and follows its commands, moving forward during the last part.
void func_8010238C(u8 *work) {
    switch (work[0xA]) {
    case 0:
        func_800322A8(work, 0x11, 0);
        work[0xD] = 0;
        work[0xA]++;
        break;
    case 1:
        if (*M2C_FIELD(work, u8 **, 0x98) == 9) {
            work[0xD] = 1;
            work[0xA]++;
        }
        break;
    case 3:
        work[0xD] = 0;
        if (*M2C_FIELD(work, u8 **, 0x98) == 0x14) {
            work[0xA]++;
        }
        break;
    case 4:
        M2C_FIELD(work, s32 *, 0x1C) += 0x28000;
        if (*M2C_FIELD(work, u8 **, 0x98) == 0x3D) {
            work[0xA]++;
        }
        break;
    case 2:
    case 5:
        break;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80102468);
// Plays three animations in turn. The second and third wait for the animation command to reach a value.
void func_8010258C(u8 *work) {
    switch (work[0xA]) {
    case 0:
        func_800322A8(work, 0x13, 0);
        work[0xD] = 0;
        work[0xA]++;
        break;
    case 1:
        if (*M2C_FIELD(work, u8 **, 0x98) == 0x18) {
            func_800322A8(work, 0x14, 0);
            work[0xA]++;
        }
        break;
    case 3:
        if (*M2C_FIELD(work, u8 **, 0x98) == 0xB) {
            func_800322A8(work, 0x15, 0);
            work[0xA]++;
        }
        break;
    case 2:
    case 4:
        break;
    }
}

/* On the first step, starts animation 22 and advances. */
void func_8010264C(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 22, 0);
        actor[0xA]++;
    }
}

extern s32 (*D_80104E1C[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102698(u8 *work) {
    D_80104E1C[M2C_FIELD(work, u8 *, 9)]();
    if (M2C_FIELD(work, s8 *, 0xD) == 0) {
        func_80030150(work + 0x1C, work + 0x14);
        func_80032488(work);
    }
    func_80102134(work);
}

extern void func_8002C8CC(u8 *, s32, s32, s32);

// Run the state-entry hook on the first tick, draw and animate.
void func_80102708(u8 *actor) {
    if (actor[8] == 0) {
        func_8010227C(actor);
    }
    func_80102698(actor);
    func_8002C8CC(actor, 0x32, 0x2AB, 0);
}

extern ScriptState D_80109900;

/* Restarts the current animation script and applies its first entry. */
void func_80102760(u8 *actor) {
    s32 value;

    D_80109900.frame = 0;
    value = func_8002D404(*D_80109900.entry, 0x33, 0x37, 5);
    func_8002D320(*(void **)(actor + 0x88), 0x110010, value);
}

extern ScriptState D_80109908;

/* Restarts the current animation script and applies its first entry. */
void func_801027BC(u8 *actor) {
    s32 value;

    D_80109908.frame = 0;
    value = func_8002D404(*D_80109908.entry, 0x33, 0x37, 5);
    func_8002D320(*(void **)(actor + 0x88), 0x130012, value);
}

typedef struct { s16 value, frames; } Entry_80103C6C;

#define FRAMES_80103C6C(track) (((Entry_80103C6C *)(track).entry)->frames)

/* Steps two animation tracks. A negative frame count jumps back in the list,
   zero stops the track, and otherwise the entry is held for that many frames. */
void func_80102818(void *actor) {
    if (FRAMES_80103C6C(D_80109900) != 0) {
        if (FRAMES_80103C6C(D_80109900) < 0) {
            D_80109900.entry += FRAMES_80103C6C(D_80109900) * 4;
            ((void (*)(void *))func_80102760)(actor);
        } else if (++D_80109900.frame == FRAMES_80103C6C(D_80109900)) {
            D_80109900.entry += 4;
            ((void (*)(void *))func_80102760)(actor);
        }
    }
    if (FRAMES_80103C6C(D_80109908) != 0) {
        if (FRAMES_80103C6C(D_80109908) < 0) {
            D_80109908.entry += FRAMES_80103C6C(D_80109908) * 4;
            ((void (*)(void *))func_801027BC)(actor);
        } else if (++D_80109908.frame == FRAMES_80103C6C(D_80109908)) {
            D_80109908.entry += 4;
            ((void (*)(void *))func_801027BC)(actor);
        }
    }
}
#undef FRAMES_80103C6C

struct SCENE_WORK;
extern struct SCENE_WORK Scene_work;
extern FaceCue *D_80109910, *D_80109914;
extern u8 *D_80105098[], *D_801050EC[];
extern ScriptState D_80109900, D_80109908;
void func_80102818(void *);

/* Start the next frame list of either track when its cue comes up, then update the face. */
void func_80102940(void *actor) {
    CueScene *scene = (CueScene *)&Scene_work;

    if (*(u8 *)&D_80109910->scene != 0xFF && D_80109910->scene == scene->scene &&
        D_80109910->time == scene->time) {
        D_80109900.entry = D_80105098[D_80109910->frames];
        func_80102760(actor);
        D_80109910++;
    }
    if (*(u8 *)&D_80109914->scene != 0xFF && D_80109914->scene == scene->scene &&
        D_80109914->time == scene->time) {
        D_80109908.entry = D_801050EC[D_80109914->frames];
        func_801027BC(actor);
        D_80109914++;
    }
    func_80102818(actor);
}

extern FaceCue D_80105164;
extern FaceCue D_801051E8;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102A88(u8 *work) {
    func_8002F9C4((s32)work, 0);
    M2C_FIELD(work, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(work, s32 *, 0x15C) = 0x42100200;
    D_80109910 = &D_80105164;
    D_80109914 = &D_801051E8;
    M2C_FIELD(work, u8 *, 8) = (u8) (M2C_FIELD(work, u8 *, 8) + 1);
}

RODATA_FILE(01);
// Plays three animations in turn. The second and third wait for the animation command to reach a value.
void func_80102AFC(u8 *work) {
    switch (work[0xA]) {
    case 0:
        func_800322A8(work, 1, 0);
        work[0xA]++;
        break;
    case 2:
        if (*M2C_FIELD(work, u8 **, 0x98) == 0) {
            func_800322A8(work, 2, 0);
            work[0xA]++;
        }
        break;
    case 3:
        if (*M2C_FIELD(work, u8 **, 0x98) == 0x22) {
            func_800322A8(work, 3, 0x23);
            work[0xA]++;
        }
        break;
    case 1:
    case 4:
        break;
    }
}

/* On the first step, starts animation 1 and advances. */
void func_80102BB8(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 1, 0);
        actor[0xA]++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80102C04);

/* On the first step, starts animation 5 and advances. */
void func_80102C8C(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 5, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 6 and advances. */
void func_80102CD8(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 6, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 7 and advances. */
void func_80102D24(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 7, 0);
        actor[0xA]++;
    }
}

extern s32 (*D_801052D4[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102D70(u8 *work) {
    D_801052D4[M2C_FIELD(work, u8 *, 9)]();
    if (M2C_FIELD(work, s8 *, 0xD) == 0) {
        func_80030150(work + 0x1C, work + 0x14);
        func_80032488(work);
    }
    func_80102940(work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80102DE0);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80102E4C);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80102ED8);

void func_80102F68(u8 *work) {
    D_801058DC[work[0x8]](work);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102FA4(void *arg0) {
    M2C_FIELD(arg0, s8 *, 8) = 1;
    M2C_FIELD(arg0, s8 *, 9) = 0;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    M2C_FIELD(arg0, s8 *, 0xB) = 0;
    M2C_FIELD(arg0, s8 *, 0xC) = 0;
    M2C_FIELD(arg0, s8 *, 0xD) = 0;
    M2C_FIELD(arg0, s8 *, 0xE) = 0;
    M2C_FIELD(arg0, s8 *, 0xF) = 0;
    M2C_FIELD(arg0, s32 *, 0x28) = 0;
    M2C_FIELD(arg0, s16 *, 0x2C) = 0;
    M2C_FIELD(arg0, s16 *, 0x2E) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80102FD8);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_801031D8);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_8010320C);

void func_80103378(u8 *work) {
    D_80105BB0[work[0x8]](work);
}

extern u16 D_800AD168[];
extern PaletteStep *D_80105AA0[];

/* Starts the palette animation chosen by the actor kind. */
void func_801033B4(PaletteAnim *anim) {
    PaletteStep *step;

    anim->steps = anim->step = D_80105AA0[anim->kind];
    anim->duration = anim->step->duration;
    step = anim->steps;
    anim->timer = 0;
    anim->to = &D_800AD168[step->paletteLow + (step->paletteHigh << 8)];
    if (func_801036AC(anim) != 0) {
        Close_EVE_WORK(anim);
    }
    anim->pad4[4] = 1;
}

s32 func_801036AC(PaletteAnim *anim);
void func_801034B8(PaletteAnim *anim);
void Close_EVE_WORK(void *work);

/* Advances the timer. When the delay has passed and func_801036AC reports the
 * end, closes the work. The per-frame update runs either way. */
void func_80103450(SequenceWork *work) {
    work->timer++;
    if (work->timer > work->delay && func_801036AC(work)) {
        Close_EVE_WORK(work);
    }
    func_801034B8((PaletteAnim *)work);
}

extern PaletteTarget D_80105B0C[];

void func_801034B8(PaletteAnim *anim) {
    s32 first = D_80105B0C[anim->kind].first;
    u16 blend = D_80105B0C[anim->kind].blend;
    s32 count = D_80105B0C[anim->kind].count;

    writePalette(anim, first, blend, count);
}

extern u16 D_800AD168[];

/* Advance a palette animation to its next step. Returns -1 once it has ended. */
s32 func_801036AC(PaletteAnim *anim) {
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

extern s8 D_800C1B60;
extern s32 D_80105BB8[];
void *func_800316BC(void);
s32 func_8003AC24(s32 id);

/* Starts five overlay pieces and then closes this event. Each piece gets
 * its picture from a table of five; a second set of five is used on every
 * stage variant except number 2. Pieces inherit this event's hidden flag. */
/* Old-style definition: the caller in this file passes its own argument
 * straight through and is recorded as calling this with none. */
M2C_UNK func_80103760(work)
    u8 *work;
{
    u8 *piece;
    s32 i;
    s32 first;

    first = (D_800C1B60 != 2) ? 5 : 0;
    for (i = 0; i < 5; i++) {
        piece = func_800316BC();
        if (piece != NULL) {
            piece[0] = 1;
            piece[2] = 6;
            piece[3] = i;
            piece[0xD] = 0;
            piece[0xC] = 0;
            piece[0xF] = 1;
            *(s32 *)(piece + 0x1C) = func_8003AC24(D_80105BB8[i + first]);
            if (work[6] & 0x20) {
                piece[6] |= 0x20;
            }
        }
    }
    Close_EVE_WORK(work);
}

void func_8002DC84(s32 *out, s32 id, s32 arg2, s32 count);
void func_8002DD1C(u8 *out, s32 table, s32 index);
void func_8002DE04(s32 table, s32 index, s32 *src);

/* Animates the texture coordinates of the model. */
void func_80103858(u8 *actor) {
    u8 corner[8];
    s32 model[4];
    s32 offset;

    func_8002DC84(model, *(s32 *)(actor + 0x1C), 0, 4);
    func_8002DD1C(corner, model[2], 0);
    offset = (++actor[0xC] & 0x18) << 3;
    corner[0] = offset + 6;
    corner[2] = offset + 1;
    corner[4] = offset + 0x3D;
    corner[6] = offset + 0x3F;
    func_8002DE04(model[2], 0, (s32 *)corner);
}

typedef struct {
    u8 frame; /* which 48-wide cell of the texture strip to show */
    u8 hold;  /* frames to stay on it */
} StripStep;

extern StripStep D_80105BE0[];

void func_8002DC84(s32 *out, s32 id, s32 arg2, s32 count);
void func_8002DD1C(u8 *out, s32 table, s32 index);
void func_8002DE04(s32 table, s32 index, s32 *src);

/* Animates a 14-step texture strip. Counts frames on the current step, moves
 * to the next when its hold runs out, and rewrites the left and right
 * texture edges of the first quad for the cell now showing. */
void func_801038E4(s8 *work) {
    u8 uv[8];
    s32 info[4];
    s32 left;

    func_8002DC84(info, *(s32 *)(work + 0x1C), 0, 4);
    func_8002DD1C(uv, info[2], 0);
    work[0xC]++;
    if (work[0xC] == D_80105BE0[work[0xD]].hold) {
        work[0xD]++;
        work[0xC] = 0;
        if (work[0xD] == 0xE) {
            work[0xD] = 0;
        }
    }
    left = D_80105BE0[work[0xD]].frame * 0x30;
    uv[0] = left + 1;
    uv[2] = left + 0x2E;
    uv[4] = left + 1;
    uv[6] = left + 0x2E;
    func_8002DE04(info[2], 0, (s32 *)uv);
}

/* Hold times of the 5-step strip: the second byte of each two-byte step,
 * stored straight after the 14 steps of the first strip. */
extern u8 D_80105BFD[];

/* Animates the second, 5-step texture strip. Counts frames on the current
 * step, moves on when its hold runs out, and rewrites the texture edges of
 * the first quad (mirrored) for the cell now showing. */
void func_801039C4(s8 *work) {
    u8 uv[8];
    s32 info[4];
    s32 left;

    func_8002DC84(info, *(s32 *)(work + 0x1C), 0, 5);
    func_8002DD1C(uv, info[2], 0);
    work[0xC]++;
    if (work[0xC] == D_80105BFD[work[0xD] * 2]) {
        work[0xD]++;
        work[0xC] = 0;
        if (work[0xD] == 5) {
            work[0xD] = 0;
        }
    }
    left = D_80105BE0[work[0xD]].frame * 0x30;
    uv[0] = left + 0x2E;
    uv[2] = left + 0x2E;
    uv[4] = left + 1;
    uv[6] = left + 1;
    func_8002DE04(info[2], 0, (s32 *)uv);
}

/* Advances the strip animation and draws the current 48-pixel frame. */
void func_80103AA4(s8 *work) {
    extern u8 D_80105C09[];
    u8 uv[8];
    s32 info[4];
    s16 left;
    s16 right;

    func_8002DC84(info, *(s32 *)(work + 0x1C), 0, 6);
    func_8002DD1C(uv, info[2], 0);
    work[0xC]++;
    if (work[0xC] == D_80105C09[work[0xD] * 2]) {
        work[0xD]++;
        work[0xC] = 0;
        if (work[0xD] == 9) {
            work[0xD] = 0;
        }
    }
    uv[0] = left = D_80105BE0[work[0xD]].frame * 0x30;
 uv[2] = right = left + 0x2F;
 uv[4] = left;
 uv[6] = right;
    func_8002DE04(info[2], 0, (s32 *)uv);
}

extern u8 D_80105C1C[];
extern u8 D_80105C1D[];

/* Advances the palette-like animation frame and rewrites the two quads' texture coordinates. */
void func_80103B84(u8 *work) {
    s32 out[4];
    u8 uv[8];
    u8 cell;
    u8 col;
    u8 row;
    s32 x;
    s32 y;

    if ((s8)++work[0xC] == D_80105C1D[*(s8 *)&work[0xD] * 2]) {
        work[0xD] = *(s8 *)&work[0xD] + 1;
        work[0xC] = 0;
        if (*(s8 *)&work[0xD] == 0xC) {
            work[0xD] = 0;
        }
    }
    cell = D_80105C1C[*(s8 *)&work[0xD] * 2];
    col = cell % 6;
    row = cell / 6;
    x = col * 40;
    y = row * 40;
    func_8002DC84(out, *(s32 *)(work + 0x1C), 0, 7);
    func_8002DD1C(uv, out[2], 0);
    uv[0] = x + 0x23;
    uv[2] = x + 0x26;
    uv[4] = x + 4;
    uv[6] = x + 1;
    uv[1] = y + 0x54;
    uv[3] = y + 0x67;
    uv[5] = y + 0x54;
    uv[7] = y + 0x67;
    func_8002DE04(out[2], 0, (s32 *)uv);
    func_8002DD1C(uv, out[2], 1);
    uv[0] = x + 0x20;
    uv[2] = x + 0x23;
    uv[4] = x + 7;
    uv[6] = x + 4;
    uv[1] = y + 0x41;
    uv[3] = y + 0x54;
    uv[5] = y + 0x41;
    uv[7] = y + 0x54;
    func_8002DE04(out[2], 1, (s32 *)uv);
}

INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80103D34);
M2C_UNK func_80103760();
extern s32 (*D_80105C34[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103D3C(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xF) == 0) {
        func_80103760();
        return;
    }
    D_80105C34[M2C_FIELD(arg0, u8 *, 3)]();
}


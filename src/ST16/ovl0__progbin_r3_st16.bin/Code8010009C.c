#include "common.h"
#include "stage_face_track.h"
#include "stage_face_anim.h"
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
extern void (*D_80103BAC[])(u8 *);
extern void (*D_80103C5C[])(u8 *);
extern void (*D_80103F88[])(u8 *);

extern u8 D_801033D0[];
extern u8 D_80103470[];
extern u8 D_8010348C[];
extern u8 D_80103490[];
extern u8 D_801034AC[];
extern u8 D_801034C0[];
extern u8 D_800B5320;

/* Points the scene system's scratchpad slots at this stage's tables. */
void func_8010009C(void) {
    *(u8 **)0x1F800058 = D_801033D0;
    *(u8 **)0x1F80005C = D_80103470;
    *(u8 **)0x1F800060 = D_8010348C;
    *(u8 **)0x1F800064 = D_80103490;
    *(u8 **)0x1F800068 = D_801034AC;
    *(u8 **)0x1F80006C = D_801034C0;
    D_800B5320 = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_8010010C);
extern s32 D_800989FC;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100270(void) {
    D_800989FC = 0;
}

extern s8 D_800C1B62;
extern s8 D_800C1B61;
extern u8 D_800989F8[];
extern void (**D_801036BC[])(void *);
/* Run the current script step. */
void func_80100280(void) {
    D_801036BC[D_800C1B62][D_800C1B61](&D_800989F8);
}

void func_801002D4(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DDE4(49);
        evp->x4++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80100320);

void func_80100328(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DDE4(50);
        evp->x4++;
    }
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

/* Requests sound sequence `index` of bank 16 and resets the playback state. */
void func_80100374(u8 index) {
    D_800C356C = -1;
    D_800C356E = 16;
    D_800C356F = index;
    D_800C3564 = 0;
    D_800C3562 = 0;
    D_800C3560 = 0;
    D_800C356A = 0;
    D_800C356D = 0;
    D_800C3571 = 0xFF;
    D_800C3570 = 0xFF;
}

INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801003D8);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100424(void *arg0) {
    u8 *temp_v1;
    void *temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_80100374(1U);
        temp_v1 = M2C_FIELD(arg0, u8 **, 0x24);
        *temp_v1 &= 0xFC;
        temp_v0 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_v0, s8 *, 9) = 1;
        M2C_FIELD(temp_v0, s8 *, 0xA) = 1;
        M2C_FIELD(temp_v0, u8 *, 0) = (u8) (M2C_FIELD(temp_v0, u8 *, 0) | 2);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100498(void *arg0) {
    void *temp_a0;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 8) {
        temp_a0 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_a0, s8 *, 9) = 2;
        M2C_FIELD(temp_a0, s8 *, 0xA) = 1;
        M2C_FIELD(temp_a0, u8 *, 0) = (u8) (M2C_FIELD(temp_a0, u8 *, 0) | 2);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801004D0);
M2C_UNK func_80017C30(M2C_UNK);
extern s16 D_80098A72;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100560(void *arg0) {
    void *temp_v1;

    if ((M2C_FIELD(arg0, u8 *, 5) == 0) && (D_80098A72 == 0)) {
        func_80017C30(3);
        func_80100374(2U);
        temp_v1 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v1, s8 *, 8) = 2;
        M2C_FIELD(temp_v1, s8 *, 9) = 1;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 5;
        M2C_FIELD(arg0, u8 *, 5) = (u8) (M2C_FIELD(arg0, u8 *, 5) + 1);
    }
}

void func_8001E6C0(s32, s32, s32);
void func_8001EAE8(void *);
extern u8 *D_800BC7F0;
extern u8 D_801036FC[];
extern u8 D_80103738[];
extern u8 D_801038C8[];
/* Load the stage's tables and register its ten sound entries. */
void func_801005E4(u8 *actor) {
    s32 i;

    func_8001E6C0(0, 0, 0);
    D_800BC7F0 = D_80103738;
    *(u8 **) (actor + 0xA4) = D_801038C8;
    for (i = 0; i < 3; i++) {
        func_8001EAE8(&D_801036FC[i * 0x14]);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80100668);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801006A8);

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

/* Requests sound sequence `index` of bank 10 and resets the playback state. */
void func_80100970(u8 index) {
    D_800C356C = -1;
    D_800C356E = 10;
    D_800C356F = index;
    D_800C3564 = 0;
    D_800C3562 = 0;
    D_800C3560 = 0;
    D_800C356A = 0;
    D_800C356D = 0;
    D_800C3571 = 0xFF;
    D_800C3570 = 0xFF;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801009D4(void *arg0) {
    void *temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v0 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v0, s8 *, 9) = 1;
        M2C_FIELD(temp_v0, s8 *, 0xA) = 0;
        M2C_FIELD(temp_v0, u8 *, 0) = (u8) (M2C_FIELD(temp_v0, u8 *, 0) | 3);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100A08(void *arg0) {
    u8 *temp_v1;
    u8 *temp_v1_2;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_80100970(1U);
        temp_v1 = M2C_FIELD(arg0, u8 **, 0x24);
        *temp_v1 &= 0xFC;
        temp_v1_2 = M2C_FIELD(arg0, u8 **, 0x28);
        *temp_v1_2 |= 2;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80100A74);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80100A7C);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80100B24);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80100BDC);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80100C44);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80100C84);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80100F60);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80100F68);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801010CC);
M2C_UNK func_8002F9C4(void *, M2C_UNK);
M2C_UNK func_800322A8(void *, M2C_UNK, M2C_UNK);
extern s32 (*D_80103B04[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801010D4(void *arg0) {
    u8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 8);
    switch (temp_v1) {                              /* irregular */
    case 0:
        M2C_FIELD(arg0, u8 *, 0) = (u8) (M2C_FIELD(arg0, u8 *, 0) | 2);
        func_8002F9C4(arg0, 0);
        M2C_FIELD(arg0, s32 *, 0x158) = 0x02000200;
        M2C_FIELD(arg0, s32 *, 0x15C) = 0x200;
        M2C_FIELD(arg0, s32 *, 0x78) = 0;
        M2C_FIELD(arg0, s32 *, 0x10) = 0;
        M2C_FIELD(arg0, s16 *, 0x15E) = 0x4210;
        M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
    case 1:
        break;
    case 2:
        M2C_FIELD(arg0, u16 *, 0x16) = (u16) M2C_FIELD(arg0, u16 *, 0xE);
        D_80103B04[M2C_FIELD(arg0, u8 *, 9)](arg0);
        break;
    }
    func_800322A8(arg0, 0, 0);
}

INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801011B4);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80101210);

void func_80101264(u8 *work) {
    D_80103BAC[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801012A0);

extern s32 D_80103B8C[];

void func_801014A4(s32 unused, s8 *entry, s32 index) {
    entry[0xE] = 0;
    entry[0xC] = 0;
    entry[0xD] = -1;
    *(s32 *)(entry + 4) = D_80103B8C[index];
}

extern s32 D_80103B9C[];

void func_801014CC(s32 unused, s8 *entry, s32 index) {
    entry[0x11] = 0;
    entry[0xF] = 0;
    entry[0x10] = -1;
    *(s32 *)(entry + 8) = D_80103B9C[index];
}

s32 func_8002D404(s32, s32, s32, s32);
void func_8002D320(void *, s32, s32);

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_801014F4(u8 *actor, FaceAnim *face) {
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
                      func_8002D404(face->track[0].frame, 0x33, 0x37, 5));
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
                      func_8002D404(face->track[1].frame, 0x33, 0x37, 5));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_8010163C);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801016B0);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80101770);
M2C_UNK func_80032538(void *);
M2C_UNK func_800334C4(void *);
extern s32 (*D_80103BB8[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101790(void *arg0) {
    D_80103BB8[M2C_FIELD(arg0, u8 *, 8)]();
    func_80030150(arg0 + 0x1C, arg0 + 0x14);
    func_80032538(arg0);
    func_800334C4(arg0);
}

INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801017F4);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801017FC);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80101804);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80101B20);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80101B88);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80101C4C);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80101CE0);

void func_80101CE8(u8 *work) {
    D_80103C5C[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80101D24);

extern s32 D_80103C3C[];

void func_80101F34(s32 unused, s8 *entry, s32 index) {
    entry[0xE] = 0;
    entry[0xC] = 0;
    entry[0xD] = -1;
    *(s32 *)(entry + 4) = D_80103C3C[index];
}

extern s32 D_80103C4C[];

void func_80101F5C(s32 unused, s8 *entry, s32 index) {
    entry[0x11] = 0;
    entry[0xF] = 0;
    entry[0x10] = -1;
    *(s32 *)(entry + 8) = D_80103C4C[index];
}

extern s32 D_80103C44[];

void func_80101F84(s32 unused, s8 *entry, s32 index) {
    entry[0xE] = 0;
    entry[0xC] = 0;
    entry[0xD] = -1;
    *(s32 *)(entry + 4) = D_80103C44[index];
}

extern s32 D_80103C54[];

void func_80101FAC(s32 unused, s8 *entry, s32 index) {
    entry[0x11] = 0;
    entry[0xF] = 0;
    entry[0x10] = -1;
    *(s32 *)(entry + 8) = D_80103C54[index];
}

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_80101FD4(u8 *actor, FaceAnim *face) {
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
                      func_8002D404(face->track[0].frame, 0x33, 0x37, 5));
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
                      func_8002D404(face->track[1].frame, 0x33, 0x37, 5));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_8010211C);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80102190);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_8010223C);
M2C_UNK func_80032538(void *);
M2C_UNK func_800334C4(void *);
extern s32 (*D_80103C64[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010225C(void *arg0) {
    D_80103C64[M2C_FIELD(arg0, u8 *, 8)]();
    func_80030150(arg0 + 0x1C, arg0 + 0x14);
    func_80032538(arg0);
    func_800334C4(arg0);
}

INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801022C0);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80102404);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_8010244C);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801024B8);
M2C_UNK func_80102404(void *);
M2C_UNK func_8010244C();
M2C_UNK func_801024B8(void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801026CC(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xD) == 0) {
        if (M2C_FIELD(arg0, u8 *, 8) == 0) {
            func_8010244C();
        }
        func_801024B8(arg0);
        return;
    }
    func_80102404(arg0);
}

INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80102730);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80102788);
M2C_UNK func_80102730();
M2C_UNK func_80102788(void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801028C8(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xD) == 0) {
        if (M2C_FIELD(arg0, u8 *, 8) == 0) {
            func_80102730();
        }
        func_80102788(arg0);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_8010291C);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_8010299C);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801029E4);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801029F8);
M2C_UNK func_8010299C(void *);
M2C_UNK func_801029E4();
M2C_UNK func_801029F8(void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102BEC(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xD) == 0) {
        if (M2C_FIELD(arg0, u8 *, 8) == 0) {
            func_801029E4();
        }
        func_801029F8(arg0);
        return;
    }
    func_8010299C(arg0);
}

INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80102C50);
M2C_UNK func_80102C50();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102C58(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xD) == 0) {
        func_80102C50();
        return;
    }
    func_8010299C(arg0);
}

extern s32 (*D_80103CB0[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102C98(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 8) == 2) {
        func_80031988(arg0);
        return;
    }
    D_80103CB0[M2C_FIELD(arg0, u8 *, 3)]();
}

INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80102CF4);

void func_80102D80(u8 *work) {
    D_80103F88[work[0x8]](work);
}

extern u16 D_800AD168[];
extern PaletteStep *D_80103E78[];

/* Starts the palette animation chosen by the actor kind. */
void func_80102DBC(PaletteAnim *anim) {
    PaletteStep *step;

    anim->steps = anim->step = D_80103E78[anim->kind];
    anim->duration = anim->step->duration;
    step = anim->steps;
    anim->timer = 0;
    anim->to = &D_800AD168[step->paletteLow + (step->paletteHigh << 8)];
    if (func_801030B4(anim) != 0) {
        Close_EVE_WORK(anim);
    }
    anim->pad4[4] = 1;
}

s32 func_801030B4(PaletteAnim *anim);
void func_80102EC0(PaletteAnim *anim);
void Close_EVE_WORK(void *work);

/* Advances the timer. When the delay has passed and func_801030B4 reports the
 * end, closes the work. The per-frame update runs either way. */
void func_80102E58(SequenceWork *work) {
    work->timer++;
    if (work->timer > work->delay && func_801030B4(work)) {
        Close_EVE_WORK(work);
    }
    func_80102EC0((PaletteAnim *)work);
}

extern PaletteTarget D_80103EE4[];

void func_80102EC0(PaletteAnim *anim) {
    s32 first = D_80103EE4[anim->kind].first;
    u16 blend = D_80103EE4[anim->kind].blend;
    s32 count = D_80103EE4[anim->kind].count;

    writePalette(anim, first, blend, count);
}

extern u16 D_800AD168[];

/* Advance a palette animation to its next step. Returns -1 once it has ended. */
s32 func_801030B4(PaletteAnim *anim) {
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


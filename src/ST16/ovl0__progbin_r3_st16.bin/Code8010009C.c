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

#include "stage_screen_setup.h"

extern s8 D_800C1B61;
extern u8 D_800C356D;
extern u8 D_800B55FE[];
extern s32 D_801034C4[];
extern void *D_80103570[];
extern void *D_80103594[];
extern StageScreenEntry D_801035A0[];
extern StageScreenPart D_80103618[];
extern s32 D_80103698[];
extern StageTexRect D_80164004[];
void func_80022FD4(s32);
void func_8002EA50(void *, s32);
void func_800371A0(void *, void *);
void func_8005DC10(s32);
void func_80100270(void);

/* Loads the current room's texture window and screen tables. */
void func_8010010C(void) {
    s8 *room = &D_800C1B61;
    s32 i;
    void *tex;
    void *data;

    func_80022FD4(D_801034C4[*room]);
    i = *room;
    STAGE_TEX_SLOT->w = D_80164004[i].w;
    STAGE_TEX_SLOT->h = D_80164004[i].h;
    STAGE_TEX_SLOT->x = D_80164004[i].x;
    STAGE_TEX_SLOT->y = D_80164004[i].y;
    STAGE_TEX_SLOT->right = STAGE_TEX_SLOT->w + STAGE_TEX_SLOT->x;
    STAGE_TEX_SLOT->bottom = STAGE_TEX_SLOT->h + STAGE_TEX_SLOT->y;
    data = D_80164004[i].data;
    D_800B55FE[0] = 0;
    tex = D_80103570[i];
    STAGE_TEX_SLOT->buffer = 0x8015C000;
    STAGE_TEX_SLOT->data = data;
    STAGE_TEX_SLOT->table = D_80103594[i];
    func_8002EA50(tex, *(s8 *)&D_800C356D);
    func_800371A0(&D_80103618[D_80103698[*room]], &D_801035A0[*room]);
    func_8005DC10(0);
    func_80100270();
}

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
RODATA_FILE(01);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80100C84);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80100F60);
RODATA_FILE(02);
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
M2C_UNK func_80032488(void *);

// Start the animation on the first frame, then keep stepping it.
void func_80101210(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        func_800322A8(arg0, 1, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
    func_80032488(arg0);
}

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

void func_801016B0(void *);

/* Starts the actor off and gives it its lifetime. */
void func_8010163C(u8 *work) {
    work[0] |= 3;
    work[8]++;
    *(s32 *)(work + 0x158) = 0x02000200;
    *(s32 *)(work + 0x15C) = 0x200;
    *(s16 *)(work + 0x15E) = 0x4210;
    *(s16 *)(work + 0x58) = 0;
    *(s16 *)(work + 0x54) = 0;
    *(s16 *)(work + 0x56) = 0;
    *(s32 *)(work + 0x78) = 0;
    func_801016B0(work);
    *(s16 *)(work + 0x58) = 0xB4;
}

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

void func_80102190(void *);

/* Starts the actor off and gives it its lifetime. */
void func_8010211C(u8 *work) {
    work[0] |= 3;
    work[8]++;
    *(s32 *)(work + 0x158) = 0x02000200;
    *(s32 *)(work + 0x15C) = 0x200;
    *(s16 *)(work + 0x15E) = 0x4210;
    *(s16 *)(work + 0x58) = 0;
    *(s16 *)(work + 0x54) = 0;
    *(s16 *)(work + 0x56) = 0;
    *(s32 *)(work + 0x78) = 0;
    func_80102190(work);
    *(s16 *)(work + 0x58) = 0xB4;
}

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

#include "stage_effect_vec.h"
void func_80031988(void *work);
s32 rcos(s32);
s32 rsin(s32);
M2C_UNK RotMatrixY(s16, void *);
void ApplyMatrixSV(void *matrix, EffectVecS *in, EffectVecS *out);

/* A piece thrown out from its parent. Each frame its distance shrinks by a
 * falling speed and its angle advances; it removes itself once the distance
 * goes below zero. Otherwise the offset is turned to the parent's heading
 * and added to the parent's position. */
void func_801022C0(u8 *work) {
    s32 matrix[8];
    EffectVecS offset;
    EffectVecS turned;
    s32 angle;
    s32 turn;
    s32 heading;

    *(s32 *)(work + 0x34) += 0x8000;
    *(s32 *)(work + 0x38) -= 0x147A;
    *(s16 *)(work + 0x2E) += *(s32 *)(work + 0x38) >> 16;
    turn = *(s16 *)(work + 0x36);
    angle = (*(u16 *)(work + 0x2C) + turn) & 0xFFF;
    *(s16 *)(work + 0x2C) = angle;
    if (*(s16 *)(work + 0x2E) < 0) {
        func_80031988(work);
        return;
    }
    offset.x = (rcos(angle) * *(s16 *)(work + 0x2E)) >> 12;
    offset.y = (rsin(*(s16 *)(work + 0x2C)) * *(s16 *)(work + 0x2E)) >> 12;
    offset.z = 0;
    matrix[1] = 0;
    matrix[3] = 0;
    matrix[5] = 0;
    matrix[6] = 0;
    matrix[7] = 0;
    matrix[2] = 0x1000;
    matrix[4] = 0x1000;
    heading = *(s16 *)(work + 0x30);
    matrix[0] = 0x1000;
    RotMatrixY(heading, matrix);
    ApplyMatrixSV(matrix, &offset, &turned);
    *(s16 *)(work + 0x1C) = *(s16 *)(*(u8 **)(work + 0x28) + 0x1C) + turned.x;
    *(s16 *)(work + 0x1E) = *(s16 *)(*(u8 **)(work + 0x28) + 0x1E) + turned.y;
    *(s16 *)(work + 0x20) = *(s16 *)(*(u8 **)(work + 0x28) + 0x20) + turned.z;
}

INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_80102404);
extern s8 D_800C1B60;

/* Screen overlay, first step: shows it, picks the texture page for this
 * stage, sets grey colour and the start size, then moves to the next step. */
/* Old-style definition: the caller in this file passes its own argument
 * straight through and is recorded as calling this with none. */
M2C_UNK func_8010244C(work)
    u8 *work;
{
    work[0xE] = 0;
    work[0] |= 2;
    if (D_800C1B60 == 0x16) {
        *(s32 *)(work + 0x14) = 0x3CC80027;
    } else {
        *(s32 *)(work + 0x14) = 0x3C880026;
    }
    *(s32 *)(work + 0x18) = 0x2E808080;
    *(s32 *)(work + 0x38) = 0xA0000;
    *(s16 *)(work + 0x26) = 0;
    *(s32 *)(work + 0x34) = 0;
    *(s32 *)(work + 0x3C) = 0xFFFF0000;
    work[8]++;
}

#include "stage_spin_frame.h"
extern SpinFrame D_80103C70[];
void *func_80031618();
s32 rand(void);

/* The thing that throws the pieces. It sits at a fixed offset from its
 * parent, turned to the parent's heading, and speeds up until it reaches
 * full speed. Its picture cycles through four frames, and every fourth
 * frame it throws one new piece at a random angle and distance. */
#define work ((u8 *)arg)
M2C_UNK func_801024B8(void *arg) {
    s32 matrix[8];
    EffectVecS offset;
    EffectVecS turned;
    u8 *parent;
    u8 *piece;
    s16 heading;
    s16 angle;
    s16 radius;
    s32 spin;

    parent = *(u8 **)(work + 0x28);
    heading = *(s16 *)(parent + 0x56);
    offset.x = *(s16 *)(work + 0x2C);
    offset.y = *(s16 *)(work + 0x2E);
    matrix[0] = 0x1000;
    offset.z = *(s16 *)(work + 0x30);
    matrix[1] = 0;
    matrix[2] = 0x1000;
    matrix[3] = 0;
    matrix[4] = 0x1000;
    matrix[5] = 0;
    matrix[6] = 0;
    matrix[7] = 0;
    RotMatrixY(heading, matrix);
    ApplyMatrixSV(matrix, (void *)&offset, (void *)&turned);
    *(s16 *)(work + 0x1C) = turned.x + (*(s32 *)(parent + 0x1C) >> 16);
    *(s16 *)(work + 0x1E) = turned.y + (*(s32 *)(parent + 0x20) >> 16);
    *(s16 *)(work + 0x20) = turned.z + (*(s32 *)(parent + 0x24) >> 16);
    if (*(s32 *)(work + 0x34) < 0x900000) {
        *(s32 *)(work + 0x34) += 0x170A3;
        *(s32 *)(work + 0x38) += 0x8000;
        *(s32 *)(work + 0x3C) -= 0x147A;
    }
    *(u16 *)(work + 0x26) = (*(u16 *)(work + 0x26) + 1) & 3;
    spin = *(s16 *)(work + 0x36);
    *(s16 *)(work + 0x24) = spin;
    work[0x22] = D_80103C70[*(u16 *)(work + 0x26)].u;
    work[0x23] = D_80103C70[*(u16 *)(work + 0x26)].v;
    work[0xE]++;
    if ((s8)work[0xE] == 4) {
        piece = func_80031618();
        if (piece != NULL) {
            piece[0] = 1;
            piece[2] = 6;
            piece[3] = 0;
            piece[0xC] = 6;
            piece[0xD] = 1;
            angle = rand() & 0xFFF;
            radius = (rand() & 0x1F) + 0x64;
            *(s32 *)(piece + 0x14) = 0x3C48002E;
            *(s16 *)(piece + 0x24) = 0x12;
            piece[0x22] = 0x80;
            *(s32 *)(piece + 0x18) = 0x2E202020;
            piece[0x23] = 0xA0;
            *(u8 **)(piece + 0x28) = work;
            *(s16 *)(piece + 0x2C) = angle;
            *(s16 *)(piece + 0x2E) = radius;
            *(s16 *)(piece + 0x30) = heading;
            *(s32 *)(piece + 0x34) = *(s32 *)(work + 0x38);
            *(s32 *)(piece + 0x38) = *(s32 *)(work + 0x3C);
        }
        work[0xE] = 0;
    }
}
#undef work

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

/* Second overlay, first step: shows it, picks the texture page for this
 * stage, sets grey colour and moves to the next step. */
/* Old-style definition: the caller in this file passes its own argument
 * straight through and is recorded as calling this with none. */
M2C_UNK func_80102730(work)
    u8 *work;
{
    work[0] |= 2;
    if (D_800C1B60 == 0x16) {
        *(s32 *)(work + 0x14) = 0x3CC80027;
    } else {
        *(s32 *)(work + 0x14) = 0x3C880026;
    }
    *(s32 *)(work + 0x18) = 0x2E808080;
    *(s16 *)(work + 0x26) = 0;
    work[8]++;
}

#include "stage_glow_frame.h"
extern GlowFrame D_80103C80[];

/* A glow that rides on its parent. It sits at a fixed offset turned to the
 * parent's heading, and its picture steps through four frames, taking its
 * texture corner and size from a table. */
void func_80102788(u8 *work) {
    s32 matrix[8];
    EffectVecS offset;
    EffectVecS turned;
    u8 *parent;
    s16 heading;

    parent = *(u8 **)(work + 0x28);
    heading = *(s16 *)(parent + 0x56);
    offset.x = *(s16 *)(work + 0x2C);
    offset.y = *(s16 *)(work + 0x2E);
    matrix[0] = 0x1000;
    offset.z = *(s16 *)(work + 0x30);
    matrix[1] = 0;
    matrix[2] = 0x1000;
    matrix[3] = 0;
    matrix[4] = 0x1000;
    matrix[5] = 0;
    matrix[6] = 0;
    matrix[7] = 0;
    RotMatrixY(heading, matrix);
    ApplyMatrixSV(matrix, (void *)&offset, (void *)&turned);
    *(s16 *)(work + 0x1C) = turned.x + (*(s32 *)(parent + 0x1C) >> 16);
    *(s16 *)(work + 0x1E) = turned.y + (*(s32 *)(parent + 0x20) >> 16);
    *(s16 *)(work + 0x20) = turned.z + (*(s32 *)(parent + 0x24) >> 16);
    (*(u16 *)(work + 0x26))++;
    if (*(u16 *)(work + 0x26) == 4) {
        *(u16 *)(work + 0x26) = 0;
    }
    work[0x22] = D_80103C80[*(u16 *)(work + 0x26)].u;
    work[0x23] = D_80103C80[*(u16 *)(work + 0x26)].v;
    *(s16 *)(work + 0x24) = D_80103C80[*(u16 *)(work + 0x26)].size;
}

M2C_UNK func_80102730();
void func_80102788(u8 *work);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801028C8(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xD) == 0) {
        if (M2C_FIELD(arg0, u8 *, 8) == 0) {
            func_80102730();
        }
        func_80102788(arg0);
    }
}

extern s32 D_80103C90[];

/* Overlay opening. Each frame takes the next colour from the table and
 * widens by 16, up to 288. On the eighth frame it is released. */
void func_8010291C(s8 *work) {
    work[0xF]++;
    if (work[0xF] == 8) {
        func_80031988(work);
    } else {
        *(s32 *)(work + 0x18) = D_80103C90[work[0xF]];
        *(u16 *)(work + 0x24) += 0x10;
        if (*(u16 *)(work + 0x24) > 0x120) {
            *(u16 *)(work + 0x24) = 0x120;
        }
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_8010299C);
INCLUDE_ASM("config/overlay/splat.us.ST16/../../../asm/ST16/ovl0__progbin_r3_st16.bin/nonmatchings/Code8010009C", func_801029E4);

/* Puts two overlay pieces at a fixed offset from the parent, turned to the
 * parent's heading. Both get the stage's texture page and grey colour; they
 * differ in their kind (0 and 1) and size. */
void func_801029F8(u8 *work) {
    s32 matrix[8];
    EffectVecS offset;
    EffectVecS turned;
    u8 *parent;
    u8 *piece;
    s16 heading;

    parent = *(u8 **)(work + 0x28);
    heading = *(s16 *)(parent + 0x56);
    offset.x = *(s16 *)(work + 0x2C);
    offset.y = *(s16 *)(work + 0x2E);
    matrix[0] = 0x1000;
    offset.z = *(s16 *)(work + 0x30);
    matrix[1] = 0;
    matrix[2] = 0x1000;
    matrix[3] = 0;
    matrix[4] = 0x1000;
    matrix[5] = 0;
    matrix[6] = 0;
    matrix[7] = 0;
    RotMatrixY(heading, matrix);
    ApplyMatrixSV(matrix, (void *)&offset, (void *)&turned);
    piece = func_80031618();
    if (piece != NULL) {
        piece[0] = 1;
        piece[2] = 6;
        piece[3] = 2;
        piece[0xC] = 6;
        piece[0xD] = 1;
        piece[0xE] = 0;
        piece[0xF] = 0;
        if (D_800C1B60 == 0x16) {
            *(s32 *)(piece + 0x14) = 0x3CC80027;
        } else {
            *(s32 *)(piece + 0x14) = 0x3C880026;
        }
        *(s16 *)(piece + 0x24) = 0x90;
        piece[0x22] = 0xA0;
        piece[0x23] = 0x20;
        *(s16 *)(piece + 0x1C) = turned.x + (*(s32 *)(parent + 0x1C) >> 16);
        *(s16 *)(piece + 0x1E) = turned.y + (*(s32 *)(parent + 0x20) >> 16);
        *(s16 *)(piece + 0x20) = turned.z + (*(s32 *)(parent + 0x24) >> 16);
        *(s32 *)(piece + 0x18) = 0x2E808080;
    }
    piece = func_80031618();
    if (piece != NULL) {
        piece[0] = 1;
        piece[2] = 6;
        piece[3] = 2;
        piece[0xC] = 6;
        piece[0xD] = 1;
        piece[0xE] = 1;
        piece[0xF] = 0;
        if (D_800C1B60 == 0x16) {
            *(s32 *)(piece + 0x14) = 0x3CC80027;
        } else {
            *(s32 *)(piece + 0x14) = 0x3C880026;
        }
        *(s16 *)(piece + 0x24) = 0x24;
        piece[0x22] = 0xA0;
        piece[0x23] = 0x20;
        *(s16 *)(piece + 0x1C) = turned.x + (*(s32 *)(parent + 0x1C) >> 16);
        *(s16 *)(piece + 0x1E) = turned.y + (*(s32 *)(parent + 0x20) >> 16);
        *(s16 *)(piece + 0x20) = turned.z + (*(s32 *)(parent + 0x24) >> 16);
        *(s32 *)(piece + 0x18) = 0x2E808080;
    }
}

M2C_UNK func_8010299C(void *);
M2C_UNK func_801029E4();
void func_801029F8(u8 *work);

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

/* Starts effect type 6 of the given kind, tied to `owner` at an offset.
 * Returns the effect, or NULL when none is free. */
void *func_80102CF4(s32 owner, s16 x, s16 y, s16 z, u8 kind) {
    u8 *effect = func_80031618();
    if (effect != NULL) {
    effect[0] = 1;
    effect[2] = 6;
    effect[3] = kind;
    effect[0xD] = 0;
    *(s32 *)(effect + 0x28) = owner;
    *(s16 *)(effect + 0x2C) = x;
    *(s16 *)(effect + 0x2E) = y;
    *(s16 *)(effect + 0x30) = z;
        return effect;
    }
    return NULL;
}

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


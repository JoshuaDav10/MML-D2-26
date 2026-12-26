#include "common.h"
#include "stage_channel_pair.h"
#include "stage_wide_face_anim.h"
#include "stage_actor_update.h"
#include "auto_draft.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_8010FF44[])(u8 *);
extern void (*D_8011035C[])(u8 *);
extern void (*D_80110398[])(u8 *);
extern void (*D_801103FC[])(u8 *);
extern void (*D_801104D4[])(u8 *);
extern void (*D_80110508[])(u8 *);
extern void (*D_80110538[])(u8 *);
extern void (*D_801105D4[])(u8 *);
extern void (*D_80110604[])(u8 *);
extern void (*D_80110624[])(u8 *);
extern void (*D_80110648[])(u8 *);
extern void (*D_80110654[])(u8 *);
extern void (*D_80110668[])(u8 *);
extern void (*D_801106A0[])(u8 *);
extern void (*D_801106B0[])(u8 *);
extern void (*D_801106C4[])(u8 *);
extern void (*D_80110C10[])(u8 *);
extern void (*D_80110C58[])(u8 *);
extern void (*D_80110C60[])(u8 *);
extern void (*D_80110C6C[])(u8 *);

extern u8 D_8010F508[];
extern u8 D_8010F608[];
extern u8 D_8010F624[];
extern u8 D_8010F6E4[];
extern u8 D_8010F748[];
extern u8 D_8010F7D0[];

/* Points the scene system's scratchpad slots at this stage's tables. */
void func_8010010C(void) {
    *(u8 **)0x1F800058 = D_8010F508;
    *(u8 **)0x1F80005C = D_8010F608;
    *(u8 **)0x1F800060 = D_8010F624;
    *(u8 **)0x1F800064 = D_8010F6E4;
    *(u8 **)0x1F800068 = D_8010F748;
    *(u8 **)0x1F80006C = D_8010F7D0;
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80100174);
extern s32 D_800989FC;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010030C(void) {
    D_800989FC = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010031C);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80100370);
s32 Sce_flag_test(M2C_UNK);
M2C_UNK func_8001DDE4(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100474(void) {
    if (Sce_flag_test(0x7B0) != 0) {
        func_8001DDE4(0);
    }
}

s32 Sce_flag_test(M2C_UNK);
M2C_UNK func_8001DDE4(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801004A4(void) {
    if (Sce_flag_test(0x7B0) != 0) {
        func_8001DDE4(0);
    }
}

s32 Sce_flag_test(M2C_UNK);
M2C_UNK func_8001DDE4(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801004D4(void) {
    if (Sce_flag_test(0x7B0) != 0) {
        func_8001DDE4(0);
    }
}

s32 Sce_flag_test(M2C_UNK);
M2C_UNK func_8001DDE4(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100504(void) {
    if (Sce_flag_test(0x7B0) != 0) {
        func_8001DDE4(0);
    }
}

s32 Sce_flag_test(M2C_UNK);
M2C_UNK func_8001DDE4(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100534(void) {
    if (Sce_flag_test(0x7B0) != 0) {
        func_8001DDE4(0);
    }
}

void func_80100564(u8 *work) {
    D_8010FF44[work[0x4]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801005A0);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801007A8);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80100870);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801009AC);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80100AB8);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100AC0(void *arg0) {
    void *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x1E) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v1, s8 *, 9) = 4;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80100AE8);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80100B38);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80100BAC);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80100CA8);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80100D88);
extern s32 D_800C4C58;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100E00(void *arg0) {
    ChannelPair *temp_s1;

    temp_s1 = arg0 + 0x500;
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        func_800322A8(arg0, 0x11, 0);
        M2C_FIELD(arg0, s8 *, 0x10B) = -1;
        M2C_FIELD(arg0, s8 *, 0x117) = -1;
        M2C_FIELD(arg0, s8 *, 0x143) = 0;
        M2C_FIELD(arg0, s8 *, 0x147) = 0;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
    switch (D_800C4C58) {                           /* irregular */
    case 0xBF:
        func_80101090((s32) arg0, temp_s1, 2);
        return;
    case 0xC9:
        func_80101090((s32) arg0, temp_s1, 3);
        return;
    case 0xCD:
        func_80101090((s32) arg0, temp_s1, 4);
        M2C_FIELD(arg0, s8 *, 0x14B) = 0;
        M2C_FIELD(arg0, s8 *, 0x14F) = 0;
        return;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80100EE8);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80100F50);

extern s32 D_8011024C[];
extern s32 D_80110270[];

/* Resets both channels and selects their scripts by index. */
void func_80101090(s32 unused, ChannelPair *channels, s32 index) {
    channels->first.timer = 0;
    channels->first.step = 0;
    channels->second.timer = 0;
    channels->second.step = 0;
    channels->second.current = -1;
    channels->first.current = -1;
    channels->firstScript = D_8011024C[index];
    channels->secondScript = D_80110270[index];
}

s32 func_8002D404(s32, s32, s32, s32);
void func_8002D320(void *, s32, s32);

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_801010D8(u8 *actor, WideFaceAnim *face) {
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
                      func_8002D404(face->track[0].frame, 0x2A, 0x33, 6));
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
                      func_8002D404(face->track[1].frame, 0x2A, 0x33, 6));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

extern void (*D_80110294[])(UpdateActor *);

/* Save the previous pose, run the handler for this kind of actor and draw its shadow. */
void func_80101224(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_80110294[actor->pad3[0]](actor);
    if (actor->flags & 2) {
        func_8002C8CC(actor, 12, 0x200, 0);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801012F0);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010148C);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801018C4);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801019DC);
M2C_UNK func_80101E04();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101B3C(void *arg0) {
    s32 temp_v1;
    u8 temp_v0;
    u8 temp_v0_2;

    temp_v0 = M2C_FIELD(arg0, u8 *, 9);
    temp_v1 = temp_v0 & 0xFF;
    switch (temp_v1) {                              /* irregular */
    case 0:
        M2C_FIELD(arg0, u8 *, 9) = (u8) (temp_v0 + 1);
        /* fallthrough */
    case 1:
        temp_v0_2 = M2C_FIELD(arg0, u8 *, 0xA) - 1;
        M2C_FIELD(arg0, u8 *, 0xA) = temp_v0_2;
        if (!(temp_v0_2 & 0xFF)) {
            M2C_FIELD(arg0, s8 *, 8) = 3;
            M2C_FIELD(arg0, u8 *, 9) = 0U;
        }
        break;
    }
    func_80101E04();
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80101BAC);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80101C88);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80101D00);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80101D20);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80101D6C);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80101E04);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80101E6C);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80101F4C);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80102064);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80102104);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801021D4);
M2C_UNK func_80031824();
extern s32 D_800B5334;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102518(s32 arg0) {
    if (D_800B5334 == arg0) {
        D_800B5334 = 0;
    }
    func_80031824();
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010254C);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80102724);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801028BC);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801031D0);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801031F0);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801032AC);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80103398);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103500(void *arg0) {
    s16 temp_v1;
    s16 temp_v1_2;
    s16 var_v0;

    if (M2C_FIELD(arg0, s8 *, 0xE) == 0) {
        temp_v1 = M2C_FIELD(arg0, s16 *, 0x56);
        if (temp_v1 != ((M2C_FIELD(arg0, s16 *, 0x380) - 0x400) & 0xFFF)) {
            var_v0 = temp_v1 - 0x40;
            goto block_6;
        }
        goto block_4;
    }
    temp_v1_2 = M2C_FIELD(arg0, s16 *, 0x56);
    if (temp_v1_2 == ((M2C_FIELD(arg0, s16 *, 0x380) + 0x400) & 0xFFF)) {
block_4:
        M2C_FIELD(arg0, s8 *, 0xA) = 2;
        M2C_FIELD(arg0, s8 *, 0x385) = 5;
    } else {
        var_v0 = temp_v1_2 + 0x40;
block_6:
        M2C_FIELD(arg0, s16 *, 0x56) = var_v0;
    }
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) ((u16) M2C_FIELD(arg0, s16 *, 0x56) & 0xFFF);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103588(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0x385) - 1;
    M2C_FIELD(arg0, u8 *, 0x385) = temp_v0;
    if ((temp_v0 << 0x18) == 0) {
        M2C_FIELD(arg0, s16 *, 0x44) = 0x50;
        M2C_FIELD(arg0, u8 *, 0x385) = 0x78U;
        M2C_FIELD(arg0, s8 *, 0xA) = 0;
        M2C_FIELD(arg0, s8 *, 0xAC) = 1;
        M2C_FIELD(arg0, u8 *, 0xCA) = (u8) (M2C_FIELD(arg0, u8 *, 0xCA) & 0xFE);
        func_800322A8(arg0, 1, 0);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801035EC);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103644(void *arg0) {
    s8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, s8 *, 0x385);
    if (temp_v0 == 0) {
        M2C_FIELD(arg0, s8 *, 0xA) = 1;
        return;
    }
    M2C_FIELD(arg0, s8 *, 0x385) = (s8) (temp_v0 - 1);
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80103674);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80103710);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010381C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010392C(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xAC) = 0;
    func_800322A8(arg0, 0, 0);
    M2C_FIELD(arg0, s8 *, 0x385) = 0xA;
    M2C_FIELD(arg0, s8 *, 0x1DE) = 0x5A;
    M2C_FIELD(arg0, s8 *, 0xA) = 1;
    M2C_FIELD(arg0, s8 *, 0x387) = 1;
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010397C);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80103A44);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80103BB4);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103CA8(void *arg0) {
    s8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, s8 *, 0x385);
    if (temp_v0 != 0) {
        M2C_FIELD(arg0, s8 *, 0x385) = (s8) (temp_v0 - 1);
        return;
    }
    M2C_FIELD(arg0, s8 *, 9) = 0;
    M2C_FIELD(arg0, s16 *, 0x44) = 0x50;
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80103CDC);

void func_80103E30(u8 *work) {
    D_8011035C[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80103E6C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103F14(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA6) == 2) {
        M2C_FIELD(arg0, s8 *, 0xA) = 2;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103F30(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0x395) = (u8) (M2C_FIELD(arg0, u8 *, 0x395) + 8);
    if (M2C_FIELD(arg0, s8 *, 0xA6) == 1) {
        M2C_FIELD(arg0, s8 *, 0xA) = 3;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103F58(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0x395) - 8;
    M2C_FIELD(arg0, u8 *, 0x395) = temp_v0;
    if ((u32) (temp_v0 & 0xFF) < 0x21U) {
        M2C_FIELD(arg0, s8 *, 0xA) = 4;
        M2C_FIELD(arg0, u8 *, 0xCA) = (u8) (M2C_FIELD(arg0, u8 *, 0xCA) & 0xFD);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80103F90);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010402C);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801040F4);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801041E0);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801042EC);
M2C_UNK Sound_call2(M2C_UNK, void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801044D0(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA6) == 1) {
        M2C_FIELD(arg0, s16 *, 0x46) = -0x200;
        M2C_FIELD(arg0, s8 *, 0xA) = 1;
        M2C_FIELD(arg0, s8 *, 0x74) = 1;
        Sound_call2(0x15F, arg0 + 0x14);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80104518);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801045B4(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA7) == -1) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 1;
        func_800322A8(arg0, 1, 0);
        M2C_FIELD(arg0, s16 *, 0x44) = 0x50;
        M2C_FIELD(arg0, s8 *, 9) = 0;
        M2C_FIELD(arg0, s8 *, 0xA) = 0;
        M2C_FIELD(arg0, s8 *, 0xF) = 0;
        M2C_FIELD(arg0, s8 *, 0x385) = 0x78;
        M2C_FIELD(arg0, s8 *, 0x384) = 0;
        M2C_FIELD(arg0, u8 *, 0xCA) = (u8) (M2C_FIELD(arg0, u8 *, 0xCA) & 0xFC);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80104624);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801048F8);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80104980);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80104A80);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80104B34(void *arg0) {
    func_80103500(arg0);
    M2C_FIELD(arg0, s8 *, 0x387) = 1;
    M2C_FIELD(arg0, s8 *, 0x64) = 0x10;
    M2C_FIELD(arg0, s8 *, 0x65) = 0x10;
    M2C_FIELD(arg0, s8 *, 0x66) = 0x10;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80104B74(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xAC) = 2;
    func_800322A8(arg0, 2, 0);
    M2C_FIELD(arg0, s8 *, 0xA) = 3;
    M2C_FIELD(arg0, s16 *, 0x44) = 0x1E0;
    M2C_FIELD(arg0, s16 *, 0x382) = 0x10;
    M2C_FIELD(arg0, s8 *, 0x387) = 0xF;
    M2C_FIELD(arg0, s8 *, 0x64) = 0x10;
    M2C_FIELD(arg0, s8 *, 0x65) = 0x10;
    M2C_FIELD(arg0, s8 *, 0x66) = 0x10;
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80104BDC);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80104C94);
s32 func_8004B414(UpdateActor *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80104D34(UpdateActor *arg0) {
    s32 temp_v0;

    func_80032488(arg0);
    M2C_FIELD(arg0, s32 *, 0xC4) = func_8004B414(arg0);
    temp_v0 = func_80048E6C(&arg0->flags);
    if ((temp_v0 - arg0->prevPos.y) >= 0x10) {
        arg0->step = 5;
        arg0->padA[0] = 0;
        arg0->action = 6;
        func_800322A8(arg0, 6, 0);
        return;
    }
    arg0->pos.y = (s16) temp_v0;
    arg0->fixed.y = temp_v0 << 0x10;
}

void func_80104DBC(u8 *work) {
    D_80110398[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80104DF8);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80104F10);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801050A0);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80105148(UpdateActor *arg0) {
    M2C_FIELD(arg0, s32 *, 0x35C) = 0;
    if (func_8004B414(arg0) & 0xF00) {
        M2C_FIELD(arg0, s32 *, 0x35C) = (s32) (M2C_FIELD(arg0, s32 *, 0x35C) | 1);
    }
    if ((s8) arg0->x74 == 0) {
        M2C_FIELD(arg0, s32 *, 0x35C) = (s32) (M2C_FIELD(arg0, s32 *, 0x35C) | 2);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801051B0);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80105228);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801052EC);
M2C_UNK func_80105228();
M2C_UNK func_80105738();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80105344(void *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x376) - 1;
    M2C_FIELD(arg0, u16 *, 0x376) = temp_v0;
    if (!(temp_v0 & 0xFFFF)) {
        func_80105738();
        return;
    }
    M2C_FIELD(arg0, u16 *, 0x56) = (u16) ((M2C_FIELD(arg0, u16 *, 0x56) + 0x20) & 0xFFF);
    if ((u16) M2C_FIELD(arg0, u16 *, 0x376) < 0x41U) {
        func_80105228();
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801053AC);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80105414);
M2C_UNK func_80105228();
M2C_UNK func_801056B8();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80105490(void *arg0) {
    u16 temp_v0;

    if ((M2C_FIELD(arg0, s32 *, 0x35C) & 1) || (temp_v0 = M2C_FIELD(arg0, u16 *, 0x378) - 1, M2C_FIELD(arg0, u16 *, 0x378) = temp_v0, ((temp_v0 & 0xFFFF) == 0))) {
        func_801056B8();
        return;
    }
    func_80105228();
}

M2C_UNK func_8002FEA4(void *, s16, s16, s16);
s32 func_80031BEC(s32, M2C_UNK *, s16, M2C_UNK);
M2C_UNK func_80105414(void *);
M2C_UNK func_80105580(void *);
M2C_UNK func_80105798(void *);
extern M2C_UNK D_800B51C4;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801054F0(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(arg0, s16 *, 0x56) + func_80031BEC(arg0 + 0x14, &D_800B51C4, M2C_FIELD(arg0, s16 *, 0x56), 0x60)) & 0xFFF);
    func_8002FEA4(arg0, M2C_FIELD(arg0, s16 *, 0x44), M2C_FIELD(arg0, s16 *, 0x46), M2C_FIELD(arg0, s16 *, 0x48));
    func_80105798(arg0);
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        func_80105414(arg0);
        return;
    }
    func_80105580(arg0);
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80105580);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801055F8);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801056B8);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010571C(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x376) = 0x80;
    M2C_FIELD(arg0, s8 *, 0xAC) = 0;
    M2C_FIELD(arg0, s8 *, 9) = 1;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80105738);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010576C(void *arg0) {
    if (M2C_FIELD(arg0, s16 *, 0x16) < -0x32C) {
        M2C_FIELD(arg0, s16 *, 0x16) = -0x32C;
        M2C_FIELD(arg0, s32 *, 0x20) = 0xFCD40000;
        M2C_FIELD(arg0, s16 *, 0x46) = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80105798);
M2C_UNK func_80031824();
extern u16 D_80110504;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801057C4(void) {
    D_80110504 -= 1;
    func_80031824();
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801057F8);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801059A8);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80105AB0);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80105B40);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80105B60);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80105D6C(u8 *arg0) {
    *arg0 &= 0xFD;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80105D80(u8 *arg0) {
    *arg0 |= 2;
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80105D94);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80105EF0);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80105FA0(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        func_800318D8(arg0);
        Sce_flag_on(0x611);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

void func_80105FF4(u8 *work) {
    D_801103FC[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80106030);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801060DC);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80106288);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80106338(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0xE8) != 0) {
        M2C_FIELD(arg0, s16 *, 0x54) = 0x40;
        M2C_FIELD(arg0, s16 *, 0x44) = 0xC8;
        M2C_FIELD(arg0, s16 *, 0x10A) = 0x20;
        M2C_FIELD(arg0, s16 *, 0xD2) = 0x5A;
        M2C_FIELD(arg0, s16 *, 0x46) = 0;
        M2C_FIELD(arg0, s16 *, 0x4E) = 0;
        M2C_FIELD(arg0, s8 *, 9) = 4;
        M2C_FIELD(arg0, s8 *, 0xA) = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80106380);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010645C);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80106568);

void func_80106630(u8 *work);
void func_8010666C(u8 *work);

/* Runs the setup step first and the update step afterwards. */
void func_801065F0(u8 *work) {
    if (work[0xA] == 0) {
        func_80106630(work);
    } else {
        func_8010666C(work);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80106630(u8 *work) {
    s16 temp_v1;

    temp_v1 = M2C_FIELD(work, s16 *, 0x54);
    if (temp_v1 == 0xC0) {
        M2C_FIELD(work, u8 *, 0xA) = (u8) (M2C_FIELD(work, u8 *, 0xA) + 1);
        return;
    }
    M2C_FIELD(work, s16 *, 0x54) = (s16) (temp_v1 + 0x20);
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010666C);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80106738);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80106788);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801067E8);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80106898);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80106940);

void func_80106A08(u8 *work);
void func_80106A7C(u8 *work);

/* Runs the setup step first and the update step afterwards. */
void func_801069C8(u8 *work) {
    if (work[0xA] == 0) {
        func_80106A08(work);
    } else {
        func_80106A7C(work);
    }
}

extern s32 D_800B51C4;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80106A08(u8 *work) {
    s16 temp_v0;

    temp_v0 = func_80031BEC(work + 0x14, &D_800B51C4, M2C_FIELD(work, s16 *, 0x56), 0x80);
    if ((temp_v0 << 0x10) != 0) {
        M2C_FIELD(work, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(work, s16 *, 0x56) + temp_v0) & 0xFFF);
        return;
    }
    M2C_FIELD(work, u8 *, 0xA) = (u8) (M2C_FIELD(work, u8 *, 0xA) + 1);
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80106A7C);

void func_80106BE4(u8 *work);
void func_80106CAC(u8 *work);

/* Runs the setup step first and the update step afterwards. */
void func_80106BA4(u8 *work) {
    if (work[0xA] == 0) {
        func_80106BE4(work);
    } else {
        func_80106CAC(work);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80106BE4);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80106CAC(u8 *work) {
    if (M2C_FIELD(work, s32 *, 0xEC) & 1) {
        M2C_FIELD(work, s16 *, 0x44) = 0;
    }
    if (M2C_FIELD(work, s8 *, 0x74) == 0) {
        M2C_FIELD(work, s16 *, 0xD0) = 0x1E;
        M2C_FIELD(work, s8 *, 9) = 3;
        M2C_FIELD(work, s8 *, 0xA) = 0;
        return;
    }
    func_8002FEA4(work, (s32) M2C_FIELD(work, s16 *, 0x44), (s32) M2C_FIELD(work, s16 *, 0x46), (s32) M2C_FIELD(work, s16 *, 0x48));
    M2C_FIELD(work, s16 *, 0x46) = (s16) ((u16) M2C_FIELD(work, s16 *, 0x46) + M2C_FIELD(work, u16 *, 0x4E));
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80106D34);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80106E34);
s32 func_8003648C(s32, s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_80106E54(s32 arg0) {
    return func_8003648C(arg0 + 0xCC, arg0) != 0;
}

s32 func_8003648C(s32, s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_80106E78(s32 arg0) {
    return func_8003648C(arg0 + 0xCC, arg0) == 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80106E9C);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80106F9C);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010714C);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80107450);
s16 func_8001E83C(M2C_UNK, M2C_UNK, s16, s16);
M2C_UNK func_800341BC(void *, M2C_UNK, M2C_UNK, M2C_UNK, s32, void *, s32, s32, s32);
extern s32 (*D_8011048C[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010753C(void *arg0) {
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
    D_8011048C[M2C_FIELD(arg0, u8 *, 9)](arg0);
    func_800341BC(arg0 + 0x14, 0x20, 0, 0x8000, (s32) M2C_FIELD(arg0, u8 *, 1), temp_s1 + 0x1C, 0x04080000, 0x800000, 0);
    M2C_FIELD(temp_s1, s32 *, 0x1C) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010764C);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010766C);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801077E8);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801078A8);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801079BC);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80107B94);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80107BB4);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80107C40);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80107C48);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80107C50);

void func_80107C58(u8 *work) {
    D_801104D4[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80107C94);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80107DE0);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80108084);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801080A4);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801080AC);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801081AC);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801082D8);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010834C);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801083EC);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80108448);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80108540);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80108574);
M2C_UNK func_80031A4C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010857C(void) {
    func_80031A4C();
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010859C);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801085A4);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801085AC);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801085B4(u8 *arg0) {
    func_80107C58(arg0);
}

void func_801085D4(u8 *work) {
    D_80110508[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80108610);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80108694);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80108820);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80108980);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80108A44);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80108AE4);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80108C94);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80108CB4);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80108D30);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80108E00);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80109038);

void func_80109058(u8 *work) {
    D_80110538[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80109094);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010918C);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010964C);

void func_80109AE8(u8 *work) {
    D_801105D4[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80109B24);
M2C_UNK RotMatrixY(s32, s32);
M2C_UNK ScaleMatrix(s32, M2C_UNK *);
extern M2C_UNK D_801105C4;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80109C8C(void *arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x18;
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    M2C_FIELD(arg0, s32 *, 0x24) = 0;
    M2C_FIELD(arg0, s32 *, 0x2C) = 0;
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
    M2C_FIELD(arg0, s32 *, 0x34) = 0;
    M2C_FIELD(arg0, s32 *, 0x4C) = (s32) (M2C_FIELD(arg0, s32 *, 0x4C) + 0x20);
    M2C_FIELD(arg0, s32 *, 0x18) = 0x1000;
    M2C_FIELD(arg0, s32 *, 0x20) = 0x1000;
    M2C_FIELD(arg0, s32 *, 0x28) = 0x1000;
    RotMatrixY(M2C_FIELD(arg0, s32 *, 0x4C), temp_s0);
    ScaleMatrix(temp_s0, &D_801105C4);
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80109D00);

void func_80109D74(u8 *work) {
    D_80110604[work[0x3]](work);
}

void func_80109DB0(u8 *work) {
    D_80110624[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80109DEC);
extern s32 (*D_80110630[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010A228(UpdateActor *arg0) {
    D_80110630[arg0->step]();
    func_80051B68(arg0, 5, -1, 0);
}

M2C_UNK func_80031A4C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010A284(void) {
    func_80031A4C();
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010A2A4);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010A5D8);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010A798);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010AA3C);
M2C_UNK func_80042314(M2C_UNK *);
extern s16 D_80098A72;
extern s8 D_800C356C;
extern M2C_UNK Player_work;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010ABC4(void) {
    if ((D_800C356C == 2) && (D_80098A72 == 0)) {
        D_800C356C += 1;
        func_80042314(&Player_work);
    }
}

M2C_UNK MojiTaskExec2(M2C_UNK, M2C_UNK);
extern s32 Moji_flag;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010AC1C(void *arg0) {
    if (!(Moji_flag & 0x08000000)) {
        M2C_FIELD(arg0, s8 *, 0xE) = 4;
        M2C_FIELD(arg0, s8 *, 9) = 2;
        Sound_call2(0x176, arg0 + 0x38);
        MojiTaskExec2(0, 0x1B);
    }
}

void func_8010AC74(u8 *work) {
    D_80110648[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010ACB0);

void func_8010AD48(u8 *work) {
    D_80110654[work[0x9]](work);
}

M2C_UNK func_80031A4C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010AD84(void) {
    func_80031A4C();
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010ADA4);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010AE2C);

void func_8010B164(u8 *work) {
    D_80110648[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010B1A0);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010B1A8);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010B21C);

void func_8010B2FC(u8 *work) {
    D_80110668[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010B338);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010B468);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010B49C);
M2C_UNK func_80031A4C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010B4A4(void) {
    func_80031A4C();
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010B4C4);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010B4CC);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010B554);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010B5D8);
M2C_UNK func_80031A4C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010B6A8(void) {
    func_80031A4C();
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010B6C8);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010B6D0);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010B7A0);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010B810);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010B89C);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010B9D0);
M2C_UNK func_80031A4C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010BC44(void) {
    func_80031A4C();
}

void func_8010BC64(u8 *work) {
    D_801106A0[work[0x3]](work);
}

void func_8010BCA0(u8 *work) {
    D_801106B0[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010BCDC);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010BD90);
M2C_UNK func_80031A4C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010BE04(void) {
    func_80031A4C();
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010BE24);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010BF34(void *arg0) {
    if (Sce_flag_test((s32) M2C_FIELD(arg0, u16 *, 0x34)) == 0) {
        M2C_FIELD(arg0, s8 *, 9) = 0;
        M2C_FIELD(arg0, s8 *, 0xA) = 0;
        M2C_FIELD(arg0, s8 *, 0xB) = 0;
    }
}

void func_8010BF78(u8 *work) {
    D_801106C4[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010BFB4);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010C1C0);
M2C_UNK func_80031A4C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010C694(void) {
    func_80031A4C();
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010C6B4);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010C968);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010CC24);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010CE08);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010D0FC);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010D118);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010D18C);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010D250);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010D37C);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010D41C);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010D448);
void *func_8002D464();
extern s32 (*D_80110BF0[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D7EC(void *arg0) {
    u32 temp_v1;
    void *temp_v0;

    D_80110BF0[M2C_FIELD(arg0, u8 *, 8)]();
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
void func_8010D8AC(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 3) == 0) {
        M2C_FIELD(arg0, u8 *, 0) = (u8) (M2C_FIELD(arg0, u8 *, 0) | 2);
    }
    M2C_FIELD(arg0, s16 *, 0x30) = 0x10;
    M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D8E4(void *arg0) {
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

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010D944);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010D9D8);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010D9F8);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010DC00);

void func_8010DE08(u8 *work) {
    D_80110C10[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010DE44);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010DF54);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010E2B4);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010E2D4);

void func_8010E3CC(u8 *work) {
    D_80110C58[work[0x8]](work);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E408(void *arg0) {
    M2C_FIELD(arg0, s8 *, 9) = 0;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    M2C_FIELD(arg0, s8 *, 0xB) = 0;
    M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010E424);

void func_8010E7BC(u8 *work) {
    D_80110C60[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010E7F8);

void func_8010E844(u8 *work) {
    D_80110C6C[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010E880);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010E8A0);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010EA14);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010EB78);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010ECB0);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010ED14);

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_8010ED60(void) {
    return 1;
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010ED68);

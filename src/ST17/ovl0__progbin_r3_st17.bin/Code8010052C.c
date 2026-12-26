#include "common.h"
#include "stage_face_track.h"
#include "stage_face_anim.h"
#include "stage_channel_pair.h"
#include "stage_wide_face_anim.h"
#include "stage_hazard.h"
#include "stage_actor_update.h"
#include "stage_sequence_work.h"
#include "stage_palette_anim.h"
#include "auto_draft.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_8011AEE4[])(u8 *);
extern void (*D_8011B028[])(u8 *);
extern void (*D_8011B0AC[])(u8 *);
extern void (*D_8011BCD4[])(u8 *);
extern void (*D_8011BD08[])(u8 *);
extern void (*D_8011BD1C[])(u8 *);
extern void (*D_8011C0E0[])(u8 *);
extern void (*D_8011C128[])(u8 *);
extern void (*D_8011C250[])(u8 *);
extern void (*D_8011C288[])(u8 *);
extern void (*D_8011C290[])(u8 *);
extern void (*D_8011C2B0[])(u8 *);
extern void (*D_8011C588[])(u8 *);
extern void (*D_8011C620[])(u8 *);
extern void (*D_8011C63C[])(u8 *);
extern void (*D_8011C648[])(u8 *);
extern void (*D_80121230[])(u8 *);
extern void (*D_80121A38[])(u8 *);
extern void (*D_80121FDC[])(u8 *);
extern void (*D_80122A7C[])(u8 *);

extern u8 D_8011A82C[];
extern u8 D_8011A9CC[];
extern u8 D_8011AA18[];
extern u8 D_8011AAD8[];
extern u8 D_8011AB44[];
extern u8 D_8011ABB4[];
extern u8 D_800B5320;

/* Points the scene system's scratchpad slots at this stage's tables. */
void func_8010052C(void) {
    *(u8 **)0x1F800058 = D_8011A82C;
    *(u8 **)0x1F80005C = D_8011A9CC;
    *(u8 **)0x1F800060 = D_8011AA18;
    *(u8 **)0x1F800064 = D_8011AAD8;
    *(u8 **)0x1F800068 = D_8011AB44;
    *(u8 **)0x1F80006C = D_8011ABB4;
    D_800B5320 = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010059C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80100704);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010070C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80100760);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80100768);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80100770);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80100778);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80100828);

void func_8010093C(u8 *work) {
    D_8011AEE4[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80100978);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80100ACC);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80100BD0);
M2C_UNK func_80100D2C();
M2C_UNK func_80100E5C(s32, M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100CEC(s32 arg0, M2C_UNK arg1) {
    func_80100D2C();
    func_80100E5C(arg0, arg1);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80100D2C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80100E5C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80100F10);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80101130);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010130C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010147C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80101534);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80101630);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801016B4);
extern s32 D_800C4C58;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801017A0(void *arg0) {
    if (D_800C4C58 < 0x18) {
        M2C_FIELD(arg0, u16 *, 0x58) = (u16) (M2C_FIELD(arg0, u16 *, 0x58) - 4);
        return;
    }
    if (D_800C4C58 < 0x38) {
        M2C_FIELD(arg0, u16 *, 0x58) = (u16) (M2C_FIELD(arg0, u16 *, 0x58) + 6);
        M2C_FIELD(arg0, u16 *, 0x14) = (u16) (M2C_FIELD(arg0, u16 *, 0x14) + 0xA);
        return;
    }
    M2C_FIELD(arg0, u16 *, 0x14) = (u16) (M2C_FIELD(arg0, u16 *, 0x14) + 0x14);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101808(void *arg0) {
    if (D_800C4C58 < 0x64) {
        M2C_FIELD(arg0, u16 *, 0x14) = (u16) (M2C_FIELD(arg0, u16 *, 0x14) + 0x10);
        return;
    }
    if (D_800C4C58 < 0x7C) {
        M2C_FIELD(arg0, u16 *, 0x58) = (u16) (M2C_FIELD(arg0, u16 *, 0x58) - 4);
        M2C_FIELD(arg0, u16 *, 0x14) = (u16) (M2C_FIELD(arg0, u16 *, 0x14) + 8);
        return;
    }
    M2C_FIELD(arg0, u16 *, 0x18) = (u16) (M2C_FIELD(arg0, u16 *, 0x18) - 0x30);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80101870);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801018BC);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80101990);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80101A14);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80101B58);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101D04(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s8 *, 0x89) = (s8) (arg1 & 0x3F);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80101D10);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80101D4C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80101E74);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80102038);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801021F4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801022BC);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80102368);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80102470);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80102598);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801026C0);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801027B0);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801028D0);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80102974);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80102A44);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80102B28);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80102D3C);

void func_80102FD8(u8 *work) {
    D_8011B028[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80103014);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80103084);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80103108);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801033E4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80103520);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801036B4);
M2C_UNK func_8003648C(s32, void *);
M2C_UNK func_80104900(void *, void *);
extern s32 (*D_8011B044[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801036EC(void *arg0, void *arg1) {
    func_8003648C(arg1 + 0x30, arg0);
    D_8011B044[M2C_FIELD(arg0, u8 *, 0xA)](arg0, arg1);
    if (M2C_FIELD(arg0, u8 *, 0xAC) == 1) {
        M2C_FIELD(arg1, u16 *, 4) = (u16) (M2C_FIELD(arg1, u16 *, 4) & 0xFFF7);
    }
    if (M2C_FIELD(arg1, u16 *, 4) & 8) {
        if (!(M2C_FIELD(arg1, u16 *, 0xA) & 3)) {
            func_80104900(arg0, arg1);
        }
        M2C_FIELD(arg1, u16 *, 0xA) = (u16) (M2C_FIELD(arg1, u16 *, 0xA) + 1);
        return;
    }
    M2C_FIELD(arg1, u16 *, 0xA) = 0U;
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801037B4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801039E0);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80103E6C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010421C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80104498);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010483C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80104900);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80104B34);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80104BBC);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80104D78);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80104F38);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80104F98);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801050C8);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010526C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801052F8);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010532C);

void func_8010534C(u8 *work) {
    D_8011B0AC[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80105388);

void func_80031988(void *work);
void func_80105388(u8 *work);

/* Kind 1 has its own update. Other kinds update until step 2 closes them. */
void func_801054D0(u8 *work) {
    if (work[0x3] == 1) {
        func_8010534C(work);
    } else if (work[0x8] != 2) {
        func_80105388(work);
    } else {
        func_80031988(work);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80105530);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80105638);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80105830);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80105A0C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80105CF8(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s16 *, 0x94) = (s16) (arg1 & 0x3FF);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80105D04);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80105D40);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80105EC8);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80105F90);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80106058);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80106120);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801061CC);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801062CC);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801063D8);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801064E4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80106618);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80106760);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80106848);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801068EC);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801069BC);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80106AA0);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80106B70);

extern s32 D_8011B5A4[];

void func_80106E94(s32 unused, s8 *entry, s32 index) {
    entry[0xE] = 0;
    entry[0xC] = 0;
    entry[0xD] = -1;
    *(s32 *)(entry + 4) = D_8011B5A4[index];
}

extern s32 D_8011B5B4[];

void func_80106EBC(s32 unused, s8 *entry, s32 index) {
    entry[0x11] = 0;
    entry[0xF] = 0;
    entry[0x10] = -1;
    *(s32 *)(entry + 8) = D_8011B5B4[index];
}

s32 func_8002D404(s32, s32, s32, s32);
void func_8002D320(void *, s32, s32);

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_80106EE4(u8 *actor, FaceAnim *face) {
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

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010702C);

extern s32 D_8011B5F8[];

void func_801072E0(s32 unused, s8 *entry, s32 index) {
    entry[0xE] = 0;
    entry[0xC] = 0;
    entry[0xD] = -1;
    *(s32 *)(entry + 4) = D_8011B5F8[index];
}

extern s32 D_8011B600[];

void func_80107308(s32 unused, s8 *entry, s32 index) {
    entry[0x11] = 0;
    entry[0xF] = 0;
    entry[0x10] = -1;
    *(s32 *)(entry + 8) = D_8011B600[index];
}

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_80107330(u8 *actor, FaceAnim *face) {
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

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80107478);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80107498);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801074B8);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010761C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010787C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801078F0);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80107970);

extern s32 D_8011B700[];
extern s32 D_8011B71C[];

/* Resets both channels and selects their scripts by index. */
void func_80107AA4(s32 unused, ChannelPair *channels, s32 index) {
    channels->first.timer = 0;
    channels->first.step = 0;
    channels->second.timer = 0;
    channels->second.step = 0;
    channels->second.current = -1;
    channels->first.current = -1;
    channels->firstScript = D_8011B700[index];
    channels->secondScript = D_8011B71C[index];
}

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_80107AEC(u8 *actor, WideFaceAnim *face) {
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
        func_8002D320(*(void **)(actor + 0x88), 0x130012,
                      func_8002D404(face->track[1].frame, 0x33, 0x37, 5));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80107C38);

extern s32 D_8011B774[];

void func_80107EA8(s32 unused, s8 *entry, s32 index) {
    entry[0xE] = 0;
    entry[0xC] = 0;
    entry[0xD] = -1;
    *(s32 *)(entry + 4) = D_8011B774[index];
}

extern s32 D_8011B780[];

void func_80107ED0(s32 unused, s8 *entry, s32 index) {
    entry[0x11] = 0;
    entry[0xF] = 0;
    entry[0x10] = -1;
    *(s32 *)(entry + 8) = D_8011B780[index];
}

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_80107EF8(u8 *actor, FaceAnim *face) {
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
        func_8002D320(*(void **)(actor + 0x88), 0x10000F,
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
        func_8002D320(*(void **)(actor + 0x88), 0x120011,
                      func_8002D404(face->track[1].frame, 0x33, 0x37, 5));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80108040);

extern s32 D_8011B7F4[];

void func_8010832C(s32 unused, s8 *entry, s32 index) {
    entry[0xE] = 0;
    entry[0xC] = 0;
    entry[0xD] = -1;
    *(s32 *)(entry + 4) = D_8011B7F4[index];
}

extern s32 D_8011B804[];

void func_80108354(s32 unused, s8 *entry, s32 index) {
    entry[0x11] = 0;
    entry[0xF] = 0;
    entry[0x10] = -1;
    *(s32 *)(entry + 8) = D_8011B804[index];
}

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_8010837C(u8 *actor, FaceAnim *face) {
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
        func_8002D320(*(void **)(actor + 0x88), 0x10000F,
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
        func_8002D320(*(void **)(actor + 0x88), 0x120011,
                      func_8002D404(face->track[1].frame, 0x33, 0x37, 5));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801084C4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801084E4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80108504);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80108668);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80108864);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80108998);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80108A28);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80108B28);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80108BD4);

extern s32 D_8011B954[];

void func_8010919C(s32 unused, s8 *entry, s32 index) {
    entry[0xE] = 0;
    entry[0xC] = 0;
    entry[0xD] = -1;
    *(s32 *)(entry + 4) = D_8011B954[index];
}

extern s32 D_8011B978[];

void func_801091C4(s32 unused, s8 *entry, s32 index) {
    entry[0x11] = 0;
    entry[0xF] = 0;
    entry[0x10] = -1;
    *(s32 *)(entry + 8) = D_8011B978[index];
}

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_801091EC(u8 *actor, FaceAnim *face) {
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

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80109334);

extern s32 D_8011BA68[];

void func_8010971C(s32 unused, s8 *entry, s32 index) {
    entry[0xE] = 0;
    entry[0xC] = 0;
    entry[0xD] = -1;
    *(s32 *)(entry + 4) = D_8011BA68[index];
}

extern s32 D_8011BA90[];

void func_80109744(s32 unused, s8 *entry, s32 index) {
    entry[0x11] = 0;
    entry[0xF] = 0;
    entry[0x10] = -1;
    *(s32 *)(entry + 8) = D_8011BA90[index];
}

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_8010976C(u8 *actor, FaceAnim *face) {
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

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801098B4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801098D4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801098F4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80109A58);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80109CA4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80109D18);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80109E5C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80109F28);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80109FD4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010A04C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010A168);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010A1B4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010A364);

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_8010A3A8(u8 *actor, WideFaceAnim *face) {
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

void func_8010A4F4(u8 *work) {
    D_8011BCD4[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010A530);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010A6D0);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010A7E4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010A884);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010A9CC);

void func_8010AB3C(u8 *work) {
    D_8011BD08[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010AB78);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010AC6C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010AE0C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010AF08);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010B094);

void func_8010B0F4(u8 *work) {
    D_8011BD1C[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010B130);
M2C_UNK func_8002FEA4(void *, s16, s16, s16);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010B190(void *arg0) {
    if (M2C_FIELD(arg0, s16 *, 0x4E2) == 0) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 7;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
        return;
    }
    func_8002FEA4(arg0, M2C_FIELD(arg0, s16 *, 0x44), M2C_FIELD(arg0, s16 *, 0x46), M2C_FIELD(arg0, s16 *, 0x48));
    if (M2C_FIELD(arg0, s16 *, 0x4E2) >= 3) {
        M2C_FIELD(arg0, u16 *, 0x56) = (u16) ((M2C_FIELD(arg0, u16 *, 0x56) - 0x20) & 0xFFF);
    }
    M2C_FIELD(arg0, s16 *, 0x4E2) = (s16) ((u16) M2C_FIELD(arg0, s16 *, 0x4E2) - 1);
}

M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010B224(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA7) != 0) {
        M2C_FIELD(arg0, s16 *, 0x44) = 0x400;
        M2C_FIELD(arg0, s16 *, 0x46) = 0x900;
        M2C_FIELD(arg0, s16 *, 0x48) = 0;
        M2C_FIELD(arg0, s16 *, 0x4E2) = 0x20;
        Sound_call(0x1A7, 0, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

M2C_UNK func_8002FEA4(void *, s16, s16, s16);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010B290(void *arg0) {
    if (M2C_FIELD(arg0, s16 *, 0x4E2) == 0) {
        M2C_FIELD(arg0, s16 *, 0x4E2) = 0x5A;
        M2C_FIELD(arg0, s16 *, 0x4E4) = 0;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
        return;
    }
    func_8002FEA4(arg0, M2C_FIELD(arg0, s16 *, 0x44), M2C_FIELD(arg0, s16 *, 0x46), M2C_FIELD(arg0, s16 *, 0x48));
    M2C_FIELD(arg0, s16 *, 0x4E2) = (s16) ((u16) M2C_FIELD(arg0, s16 *, 0x4E2) - 1);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010B300);
M2C_UNK func_8002FEA4(void *, s16, s16, s16);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010B3B4(void *arg0) {
    if (M2C_FIELD(arg0, s16 *, 0x4E2) == 0) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 8;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
        return;
    }
    func_8002FEA4(arg0, M2C_FIELD(arg0, s16 *, 0x44), M2C_FIELD(arg0, s16 *, 0x46), M2C_FIELD(arg0, s16 *, 0x48));
    M2C_FIELD(arg0, s16 *, 0x4E2) = (s16) ((u16) M2C_FIELD(arg0, s16 *, 0x4E2) - 1);
}

M2C_UNK func_8010B520();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010B420(void *arg0) {
    M2C_FIELD(arg0, u16 *, 0x56) = (u16) ((M2C_FIELD(arg0, u16 *, 0x56) - 0x20) & 0xFFF);
    if (M2C_FIELD(arg0, s8 *, 0xA7) != 0) {
        func_8010B520();
    }
}

M2C_UNK func_8001D854(M2C_UNK);
M2C_UNK func_8005D4E8();
M2C_UNK func_8010B7A4();
extern u8 D_80098788;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010B458(void *arg0) {
    s16 temp_v0;
    void *temp_s1;

    func_8010B7A4();
    temp_s1 = arg0 + 0x4E0;
    if ((M2C_FIELD(arg0, u8 *, 0xA) == 0) && (D_80098788 == 0)) {
        func_8001D854(0x10);
        func_8005D4E8();
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
    temp_v0 = M2C_FIELD(temp_s1, s16 *, 2);
    if (temp_v0 == 0) {
        if ((M2C_FIELD(arg0, u8 *, 0xA) != 0) && (D_80098788 == 0)) {
            M2C_FIELD(arg0, s8 *, 0xC) = 1;
            M2C_FIELD(arg0, s8 *, 8) = 2;
            M2C_FIELD(arg0, s8 *, 9) = 0;
            M2C_FIELD(arg0, u8 *, 0xA) = 0U;
        }
    } else {
        M2C_FIELD(temp_s1, s16 *, 2) = (s16) (temp_v0 - 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010B520);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010B58C);
M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);
s32 rcos(s16);
s32 rsin(s16);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010B5DC(void *arg0) {
    s16 temp_a0;
    s16 temp_v0;

    temp_v0 = (M2C_FIELD(arg0, u16 *, 0x56) + 0x800) & 0xFFF;
    temp_a0 = (temp_v0 - 0x400) & 0xFFF;
    M2C_FIELD(arg0, s16 *, 0x4F8) = temp_v0;
    M2C_FIELD(arg0, s16 *, 0x4E0) = temp_a0;
    M2C_FIELD(arg0, s16 *, 0x4F0) = (s16) ((u32) (rsin(temp_a0) * 7) >> 3);
    M2C_FIELD(arg0, s16 *, 0x4F2) = (s16) (M2C_FIELD(arg0, u16 *, 0x4EA) - 0x800);
    M2C_FIELD(arg0, s16 *, 0x4F4) = (s16) ((u32) (rcos(M2C_FIELD(arg0, s16 *, 0x4E0)) * 7) >> 3);
    M2C_FIELD(arg0, s8 *, 0xAC) = 5;
    Sound_call(0x1A6, 0, 0);
    M2C_FIELD(arg0, s16 *, 0x46) = -0x600;
    M2C_FIELD(arg0, s16 *, 0x44) = 0;
    M2C_FIELD(arg0, s16 *, 0x48) = 0;
    M2C_FIELD(arg0, s8 *, 9) = 2;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010B68C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010B7A4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010B968);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010BA40);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010BC00);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010BC84);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010BE04);
M2C_UNK func_8010B7A4();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010BEF0(void *arg0) {
    func_8010B7A4();
    func_80032488(arg0);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010BF20);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010C014);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010C0C0);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010C1C4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010C30C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010C36C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010C6A0);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010C6DC);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010C880);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010C994);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010CC54);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010CE88);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010D04C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010D2CC);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010D534);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010D6EC);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010D908);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010DA94);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010DD10);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010E164);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010E514);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010E660);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E7F8(void *arg0, void *arg1) {
    s16 temp_v1;
    s16 var_a2;
    s16 var_a2_2;

    temp_v1 = M2C_FIELD(arg1, s16 *, 0x18);
    if (temp_v1 < 0x1BC) {
        switch (temp_v1) {                          /* irregular */
        case 0x0:
            M2C_FIELD(arg0, s16 *, 0x50) = 1;
            break;
        case 0xAC:
            var_a2 = -1;
            if (M2C_FIELD(arg0, u8 *, 9) == 2) {
                var_a2 = 1;
            }
            M2C_FIELD(arg0, s16 *, 0x4C) = var_a2;
            break;
        case 0xBC:
            M2C_FIELD(arg0, s16 *, 0x4C) = 0;
            break;
        case 0x120:
            M2C_FIELD(arg0, s16 *, 0x4E) = -1;
            M2C_FIELD(arg0, s16 *, 0x50) = -1;
            break;
        case 0x130:
            M2C_FIELD(arg0, s16 *, 0x4E) = 0;
            /* fallthrough */
        case 0x10:
            M2C_FIELD(arg0, s16 *, 0x50) = 0;
            break;
        case 0x1AC:
            var_a2_2 = 1;
            if (M2C_FIELD(arg0, u8 *, 9) == 2) {
                var_a2_2 = -1;
            }
            M2C_FIELD(arg0, s16 *, 0x4C) = var_a2_2;
            M2C_FIELD(arg0, s16 *, 0x4E) = 1;
            break;
        }
        M2C_FIELD(arg1, s16 *, 0x18) = (s16) ((u16) M2C_FIELD(arg1, s16 *, 0x18) + 1);
        return;
    }
    M2C_FIELD(arg1, s16 *, 0x18) = 0;
    M2C_FIELD(arg1, u16 *, 0x14) = (u16) (M2C_FIELD(arg1, u16 *, 0x14) | 5);
    M2C_FIELD(arg0, s16 *, 0x4C) = 0;
    M2C_FIELD(arg0, s16 *, 0x4E) = 0;
    M2C_FIELD(arg0, s16 *, 0x50) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010E924);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010EA58);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010EBC0);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010ECD4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010EE0C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010EFC8);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010F0D8);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010F23C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010F35C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010F41C);
extern u8 D_800C4C51;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F4D4(UpdateActor *arg0) {
    func_80032488(arg0);
    if (D_800C4C51 == 1) {
        arg0->routine += 1;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010F520);
M2C_UNK func_80032538();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F5D0(void *arg0) {
    func_80032538();
    func_800334C4(arg0);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010F600);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010F724);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010F7DC);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010F944);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F9C8(void *arg0) {
    if (D_800C4C58 < 0x30) {
        M2C_FIELD(arg0, u16 *, 0x58) = (u16) (M2C_FIELD(arg0, u16 *, 0x58) + 2);
        M2C_FIELD(arg0, u16 *, 0x14) = (u16) (M2C_FIELD(arg0, u16 *, 0x14) + 5);
        return;
    }
    M2C_FIELD(arg0, u16 *, 0x14) = (u16) (M2C_FIELD(arg0, u16 *, 0x14) + 0x18);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010FA14);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010FAA0(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        M2C_FIELD(arg0, s16 *, 0x58) = 0;
        M2C_FIELD(arg0, s16 *, 0x14) = 0;
        M2C_FIELD(arg0, s16 *, 0x16) = -0xBB8;
        M2C_FIELD(arg0, u16 *, 0x18) = 0U;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
    M2C_FIELD(arg0, u16 *, 0x18) = (u16) (M2C_FIELD(arg0, u16 *, 0x18) - 0x30);
}

void func_8010FAE0(u8 *work) {
    D_8011C0E0[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010FB1C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010FEC4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8011033C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80110344(s32 arg0) {
    Sound_call2(0x144, arg0 + 0x14);
}

M2C_UNK Sound_call2(M2C_UNK, void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80110368(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xC) = 0xA;
    Sound_call2(0x141, arg0 + 0x14);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80110398);
M2C_UNK Sound_call2(M2C_UNK, void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801103A0(void *arg0) {
    s8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s8 *, 0xC);
    if (temp_v1 != 0) {
        if (temp_v1 == 1) {
            Sound_call2(0x142, arg0 + 0x14);
        }
        M2C_FIELD(arg0, s8 *, 0xC) = (s8) ((u8) M2C_FIELD(arg0, s8 *, 0xC) - 1);
    }
}

M2C_UNK func_8011058C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801103F4(void) {
    func_8011058C();
}

M2C_UNK func_8011058C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80110414(void) {
    func_8011058C();
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80110434);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801104DC);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8011058C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801105F8);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801106D8);

extern u8 D_8011C0EC[], D_8011C0F8[];
s32 func_80049C24(void *);
void func_800341BC(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);

/* Choose the look, size, strength and lifetime of a hazard from its options. */
void func_80110774(Hazard *hazard) {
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
            hazard->u = D_8011C0EC[0];
            hazard->v = D_8011C0EC[1];
        } else {
            hazard->u = D_8011C0F8[0];
            hazard->v = D_8011C0F8[1];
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

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80110938);

u8 *func_80031618(void);
void func_800318D8(void *work);
void func_80110C0C(u8 *work, u8 *spawned);
void func_80110C4C(u8 *work, u8 *spawned);

/* Spawns one object, set up by the kind in the low bit of 0x0F, then closes. */
void func_80110BA0(u8 *work) {
    u8 *spawned = func_80031618();

    if (spawned != 0) {
        if (work[0xF] & 1) {
            func_80110C0C(work, spawned);
        } else {
            func_80110C4C(work, spawned);
        }
    }
    work[0] = 0;
    func_800318D8(work);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80110C0C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80110C4C);

void func_80110C7C(u8 *work) {
    D_8011C128[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80110CB8);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80110DAC);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80110E58);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80111298);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8011134C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8011142C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801114E4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80111780);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80111A7C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80111AB8);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80111D54);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80111E80);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80111F2C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80111FCC);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801121CC);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80112748);
M2C_UNK func_80051BAC(void *);
extern s32 (*D_8011C248[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80112874(void *arg0) {
    D_8011C248[M2C_FIELD(arg0, u8 *, 8)]();
    func_80051BAC(arg0);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801128C4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80112CCC);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80112E44);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80112F88);

void func_80113088(u8 *work) {
    D_8011C250[work[0x3]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801130C4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80113234);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8011338C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80113528);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801136C4);

void func_8011381C(u8 *work) {
    D_8011C288[work[0x3]](work);
}

void func_80113858(u8 *work) {
    D_8011C290[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80113894);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80113A70(void *arg0) {
    s32 temp_v0;

    temp_v0 = M2C_FIELD(arg0, s32 *, 0x28) - 1;
    M2C_FIELD(arg0, s32 *, 0x28) = temp_v0;
    if (temp_v0 == 0) {
        M2C_FIELD(arg0, s8 *, 8) = 2;
        M2C_FIELD(arg0, s32 *, 0x28) = 4;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80113A9C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80113AF4);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80113BA4(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0xE) - 1;
    M2C_FIELD(arg0, u8 *, 0xE) = temp_v0;
    if ((temp_v0 << 0x18) == 0) {
        func_80031988(arg0);
    }
}

void func_80113BE0(u8 *work) {
    D_8011C2B0[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80113C1C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80113C84);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80113EC8);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80113FBC);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80114060);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80114250);

void func_80114374(u8 *work) {
    D_8011C588[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801143B0);

s32 func_801146A8(PaletteAnim *anim);
void func_801144B4(SequenceWork *work);
void Close_EVE_WORK(void *work);

/* Advances the timer. When the delay has passed and func_801146A8 reports the
 * end, closes the work. The per-frame update runs either way. */
void func_8011444C(SequenceWork *work) {
    work->timer++;
    if (work->timer > work->delay && func_801146A8(work)) {
        Close_EVE_WORK(work);
    }
    func_801144B4(work);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801144B4);

extern u16 D_800AD168[];

/* Advance a palette animation to its next step. Returns -1 once it has ended. */
s32 func_801146A8(PaletteAnim *anim) {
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

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8011475C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80114854);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801148E0);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801149C0);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80114AA0);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80114B80);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80114D30);
M2C_UNK func_8011475C();
extern s32 (*D_8011C60C[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80114D38(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xF) == 0) {
        func_8011475C();
        return;
    }
    D_8011C60C[M2C_FIELD(arg0, u8 *, 3)]();
}

void func_80114D94(u8 *work) {
    D_8011C620[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80114DD0);

void func_80114EC4(u8 *work) {
    D_8011C63C[work[0x3]](work);
}

M2C_UNK MojiTaskExec2(M2C_UNK, M2C_UNK);
M2C_UNK Pl00_shot_enable_off(M2C_UNK *);
M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK func_8001B2F0(M2C_UNK);
M2C_UNK func_8001D494(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK func_8001D854(M2C_UNK);
M2C_UNK func_80053AA4(M2C_UNK);
extern s8 D_800B5325;
extern s8 D_800B55F9;
extern s8 D_800C1B11;
extern s8 Game_work;
extern s32 Moji_flag;
extern M2C_UNK Player_work;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80114F00(void *arg0) {
    u8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 9);
    switch (temp_v1) {                              /* irregular */
    case 0:
        Pl00_shot_enable_off(&Player_work);
        D_800B55F9 = 1;
        D_800B5325 = 0;
        func_8001D854(0x10);
        if (Moji_flag & 0x08000000) {
            func_80053AA4(0);
            func_8001D494(0, 1, 0);
        }
        MojiTaskExec2(0, 0x10);
        M2C_FIELD(arg0, u8 *, 9) = (u8) (M2C_FIELD(arg0, u8 *, 9) + 1);
        return;
    case 1:
        if (!(Moji_flag & 0x08000000)) {
            Sound_call(0x182, 0, 0);
            func_8001B2F0(0x10);
            Game_work = 0xA;
            D_800C1B11 = 0;
            M2C_FIELD(arg0, s8 *, 8) = 3;
            M2C_FIELD(arg0, u8 *, 9) = 0U;
            M2C_FIELD(arg0, s8 *, 0xA) = 0;
            M2C_FIELD(arg0, s8 *, 0xB) = 0;
        }
        return;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80115014);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80115034);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80115274);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801153D0);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8011552C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80115780);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80115A24);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80115C24);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8011606C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801161C8);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80116510);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801166C8);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80116900);

void func_80116930(u8 *work) {
    D_8011C648[work[0x3]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8011696C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80116A64);

void func_80116AC8(u8 *work) {
    D_80121230[work[0x4]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80116B04);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80116D94);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80116E28);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80117058);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801170D4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80117264);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801172C0(void *arg0) {
    void *temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v0 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_v0, s8 *, 9) = 2;
        M2C_FIELD(temp_v0, s8 *, 0xA) = 0;
        M2C_FIELD(temp_v0, u8 *, 0xD) = (u8) (M2C_FIELD(temp_v0, u8 *, 0xD) + 1);
    }
}

M2C_UNK func_8001EAE8(M2C_UNK *);
M2C_UNK func_8003187C(s32);
M2C_UNK func_80117A40(M2C_UNK, M2C_UNK);
M2C_UNK func_80117BEC(M2C_UNK, M2C_UNK);
extern s8 D_800BBAC8;
extern s8 D_800BBAF7;
extern M2C_UNK D_801212DC;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801172F4(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_80117BEC(1, 1);
        D_800BBAC8 = 3;
        D_800BBAF7 = 6;
        func_8003187C(M2C_FIELD(arg0, s32 *, 0x24));
        func_8001EAE8(&D_801212DC);
        func_80117A40(0, 3);
    }
}

M2C_UNK func_8001EAE8(M2C_UNK *);
M2C_UNK func_80117A40(M2C_UNK, M2C_UNK);
extern M2C_UNK D_80121278;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80117370(void *arg0) {
    u8 *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, u8 **, 0x28);
        *temp_v1 &= 0xFD;
        func_8001EAE8(&D_80121278);
        func_80117A40(0, 2);
    }
}

M2C_UNK func_8003187C(s32);
M2C_UNK func_80117A40(M2C_UNK, M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801173C4(void *arg0) {
    u8 *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_8003187C(M2C_FIELD(arg0, s32 *, 0x24));
        temp_v1 = M2C_FIELD(arg0, u8 **, 0x28);
        *temp_v1 |= 2;
        func_80117A40(0, 3);
    }
}

M2C_UNK func_8001EAE8(M2C_UNK *);
M2C_UNK func_80031824(s32);
M2C_UNK func_80117BEC(M2C_UNK, M2C_UNK);
extern s8 D_800BBA90;
extern M2C_UNK D_8012123C;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80117420(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        D_800BBA90 = 0;
        func_80117BEC(2, 1);
        D_800BBAC8 = 3;
        func_80031824(M2C_FIELD(arg0, s32 *, 0x28));
        func_8001EAE8(&D_8012123C);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8011748C);
M2C_UNK func_8001EAE8(M2C_UNK *);
M2C_UNK func_80031824(s32);
M2C_UNK func_8003187C(s32);
M2C_UNK func_80117A40(M2C_UNK, M2C_UNK);
M2C_UNK func_80117BEC(M2C_UNK, M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801175B4(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_80117BEC(0xC, 0);
        func_80117BEC(6, 1);
        D_800BBAC8 = 3;
        D_800BBAF7 = 2;
        func_8003187C(M2C_FIELD(arg0, s32 *, 0x24));
        func_80031824(M2C_FIELD(arg0, s32 *, 0x28));
        func_8001EAE8(&D_8012123C);
        func_80117A40(0, 3);
    }
}

M2C_UNK func_8001EAE8(M2C_UNK *);
M2C_UNK func_80031824(s32);
M2C_UNK func_80117A40(M2C_UNK, M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80117648(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        D_800BBA90 = 0;
        D_800BBAC8 = 0;
        func_80031824(M2C_FIELD(arg0, s32 *, 0x24));
        func_8001EAE8(&D_80121278);
        func_80117A40(0, 2);
    }
}

M2C_UNK func_8001EAE8(M2C_UNK *);
M2C_UNK func_8003187C(s32);
M2C_UNK func_80117A40(M2C_UNK, M2C_UNK);
M2C_UNK func_80117BEC(M2C_UNK, M2C_UNK);
extern M2C_UNK D_80121250;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801176A8(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_80117BEC(0xD, 0);
        D_800BBA90 = 3;
        func_80117BEC(7, 1);
        D_800BBAC8 = 3;
        D_800BBAF7 = 2;
        func_8003187C(M2C_FIELD(arg0, s32 *, 0x24));
        func_8001EAE8(&D_80121250);
        func_80117A40(0, 3);
    }
}

M2C_UNK func_8001EAE8(M2C_UNK *);
M2C_UNK func_8003187C(s32);
M2C_UNK func_80117BEC(M2C_UNK, M2C_UNK);
extern s8 D_800BBABF;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80117740(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_80117BEC(8, 0);
        D_800BBA90 = 3;
        D_800BBABF = 2;
        func_80117BEC(9, 1);
        D_800BBAC8 = 3;
        D_800BBAF7 = 6;
        func_8003187C(M2C_FIELD(arg0, s32 *, 0x28));
        func_8001EAE8(&D_8012123C);
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x7C) {
        D_800BBABF = 6;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801177F0(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        D_800BBA90 = 0;
        D_800BBAC8 = 0;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 9) = 5;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xA) = 0;
    }
}

M2C_UNK func_8001EAE8(M2C_UNK *);
M2C_UNK func_80117BEC(M2C_UNK, M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80117830(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_80117BEC(0xB, 0);
        D_800BBA90 = 3;
        D_800BBABF = 2;
        func_80117BEC(0xA, 1);
        D_800BBAC8 = 3;
        D_800BBAF7 = 6;
        func_8001EAE8(&D_80121250);
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 9) = 6;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x7A) {
        D_800BBABF = 6;
    }
}

M2C_UNK func_80031824(s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801178EC(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        D_800BBA90 = 0;
        D_800BBAC8 = 0;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 9) = 4;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 0xA) = 0;
        func_80031824(M2C_FIELD(arg0, s32 *, 0x24));
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80117948);
M2C_UNK func_80031824(s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801179C0(void *arg0) {
    void *temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_80031824(M2C_FIELD(arg0, s32 *, 0x28));
        func_80031824(M2C_FIELD(arg0, s32 *, 0x2C));
        func_80031824(M2C_FIELD(arg0, s32 *, 0x30));
        func_80031824(M2C_FIELD(arg0, s32 *, 0x34));
        temp_v0 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v0, s8 *, 9) = 6;
        M2C_FIELD(temp_v0, u8 *, 0xD) = (u8) (M2C_FIELD(temp_v0, u8 *, 0xD) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80117A40);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80117AA4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80117B08);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80117BEC);

void func_80117CB0(u8 *work) {
    D_80121A38[work[0x4]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80117CEC);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80117EFC);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801180B4);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80118310(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 1) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 9) = 1;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 8) = 2;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80118340);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801184CC);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80118578);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8011864C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80118654);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8011865C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80118818);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801188B0);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801188B8);
M2C_UNK func_8001EAE8(M2C_UNK *);
extern M2C_UNK D_80121AA8;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801188C0(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_8001EAE8(&D_80121AA8);
    }
}

M2C_UNK func_8003187C(s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801188F8(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_8003187C(M2C_FIELD(arg0, s32 *, 0x38));
    }
}

M2C_UNK func_80017C30(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8011892C(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x154) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) | 0x80);
        func_80017C30(0xA);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8011896C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801189F0);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80118B44);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80118B7C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80118BB4);

void func_80118C94(u8 *work) {
    D_80121FDC[work[0x4]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80118CD0);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80118EC0);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80119068);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801192B4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801192BC);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801192C4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80119398);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80119444(void *arg0) {
    void *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v1, u8 *, 0x8) = (u8) (M2C_FIELD(temp_v1, u8 *, 0x8) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80119474);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8011961C);
M2C_UNK func_8001EAE8(M2C_UNK *);
M2C_UNK func_80119838(M2C_UNK *, M2C_UNK);
extern M2C_UNK D_800C3558;
extern M2C_UNK D_8012204C;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801196A8(void *arg0) {
    u8 *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, u8 **, 0x28);
        *temp_v1 &= 0xFD;
        func_8001EAE8(&D_8012204C);
        func_80119838(&D_800C3558, 0);
    }
}

M2C_UNK func_8001EAE8(M2C_UNK *);
extern M2C_UNK D_80122074;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80119700(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_8001EAE8(&D_80122074);
    }
}

M2C_UNK func_8001EAE8(M2C_UNK *);
extern M2C_UNK D_80122060;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80119738(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_8001EAE8(&D_80122060);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80119770);
M2C_UNK func_80017C30(M2C_UNK);
M2C_UNK func_8003187C(s32);
M2C_UNK func_80119838(M2C_UNK *, M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80119778(void *arg0) {
    void *temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_8003187C(M2C_FIELD(arg0, s32 *, 0x2C));
        M2C_FIELD(arg0, s32 *, 0x2C) = 0;
        func_8003187C(M2C_FIELD(arg0, s32 *, 0x30));
        M2C_FIELD(arg0, s32 *, 0x30) = 0;
        func_8003187C(M2C_FIELD(arg0, s32 *, 0x34));
        temp_v0 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(arg0, s32 *, 0x34) = 0;
        M2C_FIELD(temp_v0, s16 *, 0x16) = -0x100;
        M2C_FIELD(temp_v0, s16 *, 0x14) = 0;
        M2C_FIELD(temp_v0, s16 *, 0x18) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x1C) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x20) = 0xFF000000;
        M2C_FIELD(temp_v0, s32 *, 0x24) = 0;
        M2C_FIELD(temp_v0, u8 *, 0) = (u8) (M2C_FIELD(temp_v0, u8 *, 0) | 2);
        func_80119838(&D_800C3558, 3);
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0xC8) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) | 0x80);
        func_80017C30(0xA);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80119838);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801198BC);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801198F4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8011992C);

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

/* Requests sound sequence `index` of bank 23 and resets the playback state. */
void func_80119A14(u8 index) {
    D_800C356C = -1;
    D_800C356E = 23;
    D_800C356F = index;
    D_800C3560 = 0;
    D_800C3562 = 0;
    D_800C3564 = 0;
    D_800C356A = 0;
    D_800C356D = 0;
    D_800C3571 = 0xFF;
    D_800C3570 = 0xFF;
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80119A78);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80119BD4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80119BDC);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80119D28);
M2C_UNK Obj_work_flag_change(M2C_UNK, M2C_UNK);
M2C_UNK func_8001EAE8(M2C_UNK *);
M2C_UNK func_8003187C(s32);
M2C_UNK func_80105530(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK, s32, s32);
M2C_UNK func_80119A78();
extern M2C_UNK D_80122718;
extern M2C_UNK D_80122A2C;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80119DE8(void *arg0) {
    s32 temp_v1;
    void *temp_v1_2;

    temp_v1 = M2C_FIELD(arg0, s32 *, 0x10);
    switch (temp_v1) {                              /* irregular */
    case 0:
        func_8003187C(M2C_FIELD(arg0, s32 *, 0x2C));
        func_8001EAE8(&D_80122718);
        Obj_work_flag_change(0x60, 0x80);
        break;
    case 1:
        func_80105530(&D_80122A2C, 0xA, 3, 0x14, -5, 0);
        break;
    case 20:
        temp_v1_2 = M2C_FIELD(arg0, void **, 0x30);
        M2C_FIELD(temp_v1_2, u8 *, 8) = (u8) (M2C_FIELD(temp_v1_2, u8 *, 8) + 1);
        break;
    }
    func_80119A78();
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80119EB8);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8011A030);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8011A210);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8011A2F4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8011A2FC);
s32 func_8001D878();
s32 func_8001DE84();
M2C_UNK func_8001EC0C();
M2C_UNK func_8001F070();
M2C_UNK func_8001F1DC();
extern M2C_UNK *D_800BC7F0;
extern M2C_UNK D_801227D4;
extern M2C_UNK D_80122A34;
extern s32 D_80122B98;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8011A44C(void *arg0) {
    u8 temp_s1;

    temp_s1 = M2C_FIELD(arg0, u8 *, 5);
    switch (temp_s1) {                              /* irregular */
    case 0:
        func_8001EC0C();
        if (func_8001D878() != 0) {
            func_8001F1DC();
            D_800BC7F0 = &D_801227D4;
            M2C_FIELD(arg0, M2C_UNK **, 0xA4) = &D_80122A34;
            M2C_FIELD(arg0, u8 *, 5) = (u8) (M2C_FIELD(arg0, u8 *, 5) + 1);
        }
        break;
    case 1:
        if (M2C_FIELD(arg0, u8 *, 8) != 0xFF) {
            if ((func_8001DE84() != 0) && !(D_80122B98 & 0x80)) {
                D_80122B98 = (s32) temp_s1;
                M2C_FIELD(arg0, u8 *, 5) = 0U;
                M2C_FIELD(arg0, u8 *, 4) = (u8) (M2C_FIELD(arg0, u8 *, 4) + 1);
            }
            M2C_FIELD(M2C_FIELD(arg0, M2C_UNK **, 0xA4), M2C_UNK (**)(void *), 4)(arg0);
        } else {
            M2C_FIELD(arg0, u8 *, 5) = 0U;
            M2C_FIELD(arg0, u8 *, 4) = (u8) (M2C_FIELD(arg0, u8 *, 4) + 1);
        }
        func_8001EC0C();
        break;
    }
    func_8001F070();
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8011A574);

void func_8011A710(u8 *work) {
    D_80122A7C[work[0x4]](work);
}

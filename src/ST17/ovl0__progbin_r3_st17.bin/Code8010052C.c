#include "common.h"
#include "stage_face_track.h"
#include "stage_face_anim.h"
#include "stage_channel_pair.h"
#include "stage_wide_face_anim.h"
#include "stage_hazard.h"
#include "stage_actor_update.h"
#include "stage_sequence_work.h"
#include "stage_palette_anim.h"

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
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80100CEC);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80100D2C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80100E5C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80100F10);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80101130);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010130C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010147C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80101534);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80101630);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801016B4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801017A0);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80101808);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80101870);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801018BC);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80101990);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80101A14);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80101B58);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80101D04);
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
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801036EC);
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
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80105CF8);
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
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010B190);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010B224);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010B290);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010B300);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010B3B4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010B420);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010B458);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010B520);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010B58C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010B5DC);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010B68C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010B7A4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010B968);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010BA40);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010BC00);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010BC84);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010BE04);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010BEF0);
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
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010E7F8);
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
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010F4D4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010F520);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010F5D0);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010F600);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010F724);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010F7DC);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010F944);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010F9C8);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010FA14);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010FAA0);

void func_8010FAE0(u8 *work) {
    D_8011C0E0[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010FB1C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010FEC4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8011033C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80110344);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80110368);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80110398);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801103A0);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801103F4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80110414);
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
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80112874);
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
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80113A70);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80113A9C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80113AF4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80113BA4);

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
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80114D38);

void func_80114D94(u8 *work) {
    D_8011C620[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80114DD0);

void func_80114EC4(u8 *work) {
    D_8011C63C[work[0x3]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80114F00);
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
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801172C0);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801172F4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80117370);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801173C4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80117420);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8011748C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801175B4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80117648);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801176A8);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80117740);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801177F0);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80117830);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801178EC);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80117948);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801179C0);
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
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80118310);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80118340);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801184CC);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80118578);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8011864C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80118654);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8011865C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80118818);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801188B0);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801188B8);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801188C0);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801188F8);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8011892C);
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
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80119444);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80119474);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8011961C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801196A8);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80119700);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80119738);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80119770);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80119778);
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
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80119DE8);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80119EB8);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8011A030);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8011A210);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8011A2F4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8011A2FC);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8011A44C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8011A574);

void func_8011A710(u8 *work) {
    D_80122A7C[work[0x4]](work);
}

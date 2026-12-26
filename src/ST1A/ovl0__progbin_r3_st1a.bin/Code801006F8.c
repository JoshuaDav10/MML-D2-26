#include "common.h"
#include "stage_effect_init.h"
#include "stage_actor_update.h"
#include "stage_spawn_actor.h"
#include "stage_npc.h"
#include "stage_npc_actor.h"
#include "stage_talk_update.h"
#include "stage_face_track.h"
#include "stage_face_anim.h"
#include "stage_hazard.h"
#include "stage_projectile.h"
#include "stage_sequence_work.h"
#include "stage_palette_anim.h"
#include "auto_draft.h"

/* The dispatcher reads a byte index and passes the original work pointer
 * to the selected handler. Work layouts vary between tables. */
extern void (*D_8012E94C[])(u8 *);
extern void (*D_8012FED8[])(u8 *);
extern void (*D_80130508[])(u8 *);
extern void (*D_80130514[])(u8 *);
extern void (*D_80131B90[])(u8 *);
extern void (*D_80131BC0[])(u8 *);
extern void (*D_80131C10[])(u8 *);
extern void (*D_80131CAC[])(u8 *);
extern void (*D_80131D08[])(u8 *);
extern void (*D_80131D74[])(u8 *);
extern void (*D_80131D84[])(u8 *);
extern void (*D_80131D90[])(u8 *);
extern void (*D_80131DA8[])(u8 *);
extern void (*D_80131DBC[])(u8 *);
extern void (*D_80131E44[])(u8 *);
extern void (*D_80131E80[])(u8 *);
extern void (*D_80131EDC[])(u8 *);
extern void (*D_80132208[])(u8 *);
extern void (*D_80132AD4[])(u8 *);
extern void (*D_80132B08[])(u8 *);
extern void (*D_80133084[])(u8 *);
extern void (*D_80133090[])(u8 *);
extern void (*D_801330DC[])(u8 *);
extern void (*D_8013310C[])(u8 *);
extern void (*D_80133134[])(u8 *);
extern void (*D_801331A8[])(u8 *);
extern void (*D_8013323C[])(u8 *);
extern void (*D_801335C8[])(u8 *);
extern void (*D_801335DC[])(u8 *);
extern void (*D_801335FC[])(u8 *);
extern void (*D_80133678[])(u8 *);
extern void (*D_80133690[])(u8 *);
extern void (*D_80138CC8[])(u8 *);
extern void (*D_80138CF8[])(u8 *);
extern void (*D_80138CFC[])(u8 *);
extern void (*D_80138D18[])(u8 *);
extern void (*D_80138D74[])(u8 *);
extern void (*D_80138D88[])(u8 *);
extern void (*D_80138D94[])(u8 *);
extern void (*D_80138DA4[])(u8 *);
extern void (*D_80138DB0[])(u8 *);
extern void (*D_80138DBC[])(u8 *);
extern void (*D_80138EE8[])(u8 *);
extern void (*D_80138F3C[])(u8 *);
extern void (*D_801396BC[])(u8 *);

/* Preserve the original order and boundaries while replacing these stubs. */

extern u8 D_8012D648[];
extern u8 D_8012D7C0[];
extern u8 D_8012D81C[];
extern u8 D_8012D8FC[];
extern u8 D_8012D984[];
extern u8 D_8012DA0C[];
extern u8 D_800B5320;

/* Points the scene system's scratchpad slots at this stage's tables. */
void func_801006F8(void) {
    *(u8 **)0x1F800058 = D_8012D648;
    *(u8 **)0x1F80005C = D_8012D7C0;
    *(u8 **)0x1F800060 = D_8012D81C;
    *(u8 **)0x1F800064 = D_8012D8FC;
    *(u8 **)0x1F800068 = D_8012D984;
    *(u8 **)0x1F80006C = D_8012DA0C;
    D_800B5320 = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80100768);
extern s32 D_800989FC;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010097C(void) {
    D_800989FC = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010098C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801009E0);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80100A80);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80100B70);
s32 Sce_flag_test(M2C_UNK);
M2C_UNK func_8001DDE4(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100C24(void) {
    if (Sce_flag_test(0x7B0) != 0) {
        func_8001DDE4(0);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80100C54);
s32 Sce_flag_test(M2C_UNK);
M2C_UNK func_8001DDE4(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100C5C(void) {
    if (Sce_flag_test(0x7B0) != 0) {
        func_8001DDE4(0);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80100C8C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80100C94);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80100C9C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80100CA4);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80100CAC);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80100CB4);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80100CBC);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80100CC4);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80100CCC);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80100CD4);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80100DB8);
void func_80100DC0(u8 *work) {
    D_8012E94C[work[0x4]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80100DFC);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80100FC4);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801010E8);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80101304);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801013D4);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801013DC);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80101464);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80101494);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010149C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801014A4);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010158C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801015E4);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801015EC);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801015F4);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801015FC);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80101604);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010160C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801017F4);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801017FC);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80101804);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010180C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80101814);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010181C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80101824);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010182C(void *arg0) {
    void *temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v0 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v0, s16 *, 0x16) = -1;
        M2C_FIELD(temp_v0, s16 *, 0x18) = -0x200;
        M2C_FIELD(temp_v0, s32 *, 0x20) = 0xFFFF0000;
        M2C_FIELD(temp_v0, s32 *, 0x24) = 0xFE000000;
        M2C_FIELD(temp_v0, s16 *, 0x14) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x1C) = 0;
        M2C_FIELD(temp_v0, s16 *, 0x58) = 0;
        M2C_FIELD(temp_v0, s16 *, 0x54) = 0;
        M2C_FIELD(temp_v0, s16 *, 0x56) = 0x800;
        M2C_FIELD(arg0, s8 *, 6) = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80101884);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010188C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80101894);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010189C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010194C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80101954);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80101A8C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80101AC0);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80101B38);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80101B58);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80101B78);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101BF0(void *arg0) {
    u16 temp_v0;
    void *temp_v1;

    temp_v1 = M2C_FIELD(arg0, void **, 0x50);
    temp_v0 = M2C_FIELD(temp_v1, u16 *, 0x18) + 3;
    M2C_FIELD(temp_v1, u16 *, 0x18) = temp_v0;
    M2C_FIELD(temp_v1, s32 *, 0x24) = (s32) (temp_v0 << 0x10);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80101C14);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80101D40);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80101DB8);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80101DC0);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80101E54);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80101FFC);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80102030);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801020C4);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80102198);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801021A0);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801021A8(void *arg0) {
    void *temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v0 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v0, s16 *, 0x16) = -1;
        M2C_FIELD(temp_v0, s16 *, 0x18) = 0x200;
        M2C_FIELD(temp_v0, s32 *, 0x20) = 0xFFFF0000;
        M2C_FIELD(temp_v0, s32 *, 0x24) = 0x02000000;
        M2C_FIELD(temp_v0, s16 *, 0x14) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x1C) = 0;
        M2C_FIELD(temp_v0, s16 *, 0x58) = 0;
        M2C_FIELD(temp_v0, s16 *, 0x54) = 0;
        M2C_FIELD(temp_v0, s16 *, 0x56) = 0x800;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801021FC);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80102288);
M2C_UNK func_80017C30(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102290(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0xDC) {
        func_80017C30(0xA);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) | 0x80);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801022DC);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80102438);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80102470);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801024A8);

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

/* Requests sound sequence `index` of bank 26 and resets the playback state. */
void func_80102590(u8 index) {
    D_800C356C = -1;
    D_800C356E = 26;
    D_800C356F = index;
    D_800C3560 = 0;
    D_800C3562 = 0;
    D_800C3564 = 0;
    D_800C356A = 0;
    D_800C356D = 0;
    D_800C3571 = 0xFF;
    D_800C3570 = 0xFF;
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801025F4);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010282C(void *arg0, s8 arg1) {
    void *temp_v0;

    temp_v0 = func_80031618();
    if (temp_v0 != NULL) {
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 2) = 0x20;
        M2C_FIELD(temp_v0, s8 *, 3) = arg1;
        M2C_FIELD(temp_v0, u8 *, 6) = (u8) (M2C_FIELD(temp_v0, u8 *, 6) | 0x20);
        M2C_FIELD(arg0, void **, 0xA0) = temp_v0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010288C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801029E8(void *arg0) {
    s32 temp_v1;
    void *temp_v1_2;

    temp_v1 = M2C_FIELD(arg0, s32 *, 0x10);
    switch (temp_v1) {                              /* irregular */
    case 0:
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), u8 *, 9) = 0U;
        return;
    case 30:
    case 40:
        temp_v1_2 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v1_2, u8 *, 9) = (u8) (M2C_FIELD(temp_v1_2, u8 *, 9) + 1);
        return;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102A50(void *arg0) {
    s32 temp_v1;
    void *temp_v1_2;

    temp_v1 = M2C_FIELD(arg0, s32 *, 0x10);
    switch (temp_v1) {                              /* irregular */
    case 0x0:
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), u8 *, 9) = 0U;
        return;
    case 0x78:
        temp_v1_2 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v1_2, u8 *, 9) = (u8) (M2C_FIELD(temp_v1_2, u8 *, 9) + 1);
        return;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80102A9C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80102C14);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102CA4(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 9) = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80102CC8);
M2C_UNK func_801025F4(M2C_UNK, M2C_UNK, M2C_UNK, s16);
extern s8 D_800BBA90;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102DD8(void *arg0) {
    s16 var_a3;
    s32 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s32 *, 0x10);
    if (temp_v1 == 0) {
        func_80031988(M2C_FIELD(arg0, void **, 0xA0));
        func_8010282C(arg0, 1);
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s16 *, 0x56) = 0x80;
        D_800BBA90 = 0;
        var_a3 = 0;
    } else {
        var_a3 = temp_v1 * 8;
        if (temp_v1 >= 0x20) {
            var_a3 = 0xFF;
            if (temp_v1 >= 0x40) {
                if (temp_v1 < 0x60) {
                    var_a3 = 0xFF - ((temp_v1 - 0x40) * 8);
                } else {
                    var_a3 = 0;
                }
            }
        }
    }
    func_801025F4(0xAA, 0x6C, 0x1E, var_a3);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80102E8C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80102F20);
extern s8 D_800BBAC8;
extern s8 D_800BBB00;
extern s32 D_800BBB04;
extern s32 D_800BBB08;
extern s16 D_800BBB0C;
extern s16 D_800BBB0E;
extern s32 D_8012F7F4;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102FEC(void *arg0) {
    void *temp_v0;
    void *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_80031A4C(M2C_FIELD(arg0, void **, 0x28));
        func_80031988(M2C_FIELD(arg0, void **, 0xA0));
        temp_v0 = func_8001EAE8(&D_8012F7F4);
        M2C_FIELD(temp_v0, s8 *, 9) = 2;
        M2C_FIELD(temp_v0, s32 *, 0x48) = 0;
        D_800BBAC8 = 0;
        D_800BBB00 = 3;
        D_800BBB0C = 0;
        D_800BBB0E = 0;
        D_800BBB04 = 0;
        D_800BBB08 = 0;
        return;
    }
    temp_v1 = M2C_FIELD(arg0, void **, 0x28);
    M2C_FIELD(temp_v1, s32 *, 0x48) = (s32) (M2C_FIELD(temp_v1, s32 *, 0x48) + 8);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801030A8(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_80031A4C(M2C_FIELD(arg0, s32 *, 0x28));
        D_800BBB00 = 0;
        func_80102590(0xAU);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801030EC);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010317C);
M2C_UNK func_80017C30(M2C_UNK);
M2C_UNK func_80031824(s32);
extern s8 D_800B51B8;
extern s8 D_800B51B9;
extern u8 D_800B526D;
extern s32 D_800B55D8;
extern s32 D_800B55DC;
extern s32 D_800B55E0;
extern s16 D_800B55E8;
extern s16 D_800B55EA;
extern s16 D_800B55EC;
extern s16 D_800B55F0;
extern s16 D_800B55F2;
extern s16 D_800B55F4;
extern s8 D_800B55F8;
extern s8 D_800BBB38;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801031C8(void *arg0) {
    s32 temp_v1;
    void *temp_v1_2;

    temp_v1 = M2C_FIELD(arg0, s32 *, 0x10);
    switch (temp_v1) {                              /* irregular */
    case 0:
        D_800BBB38 = 0;
        func_80031824(M2C_FIELD(arg0, s32 *, 0x28));
        func_80031824(M2C_FIELD(arg0, s32 *, 0x2C));
        func_80031824(M2C_FIELD(arg0, s32 *, 0x30));
        func_80031824(M2C_FIELD(arg0, s32 *, 0x34));
        func_80031824(M2C_FIELD(arg0, s32 *, 0x38));
        func_80031824(M2C_FIELD(arg0, s32 *, 0x3C));
        func_80102590(0xFU);
        temp_v1_2 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v1_2, u8 *, 0) = (u8) (M2C_FIELD(temp_v1_2, u8 *, 0) | 2);
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 9) = 0;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s16 *, 0x16) = -0x15;
        func_80017C30(2);
        return;
    case 1:
        D_800B51B8 = 3;
        D_800B51B9 = 1;
        D_800B55EA = -1;
        D_800B55EC = 0x898;
        D_800B55DC = 0xFFFF0000;
        D_800B55E0 = 0x08980000;
        D_800B55F2 = 0x800;
        D_800B55E8 = 0;
        D_800B55D8 = 0;
        D_800B55F0 = 0;
        D_800B55F4 = 0;
        D_800B55F8 = 0x30;
        D_800B526D |= 0x10;
        return;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80103330);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801033FC(void *arg0) {
    s32 temp_v1;
    void *temp_v1_2;

    temp_v1 = M2C_FIELD(arg0, s32 *, 0x10);
    switch (temp_v1) {                              /* irregular */
    case 0x0:
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), u8 *, 9) = 0U;
        return;
    case 0x1e:
        temp_v1_2 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v1_2, u8 *, 9) = (u8) (M2C_FIELD(temp_v1_2, u8 *, 9) + 1);
        return;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80103448);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010358C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801036F4);
void func_801039A0(u8 *work) {
    D_8012FED8[work[0x4]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801039DC);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80103A14);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80103A4C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103B34(u8 arg0, s16 arg1, s16 arg2, s16 arg3, u16 arg4) {
    D_800C356C = -1;
    D_800C356E = 0x1A;
    D_800C356F = arg0;
    D_800C3560 = arg1;
    D_800C3562 = arg2;
    D_800C3564 = arg3;
    D_800C356D = 0;
    D_800C3571 = 0xFF;
    D_800C3570 = 0xFF;
    D_800C356A = (s16) arg4;
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80103B9C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80103CB8);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80103ECC);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80104238);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801042B0);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80104370);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80104378);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010441C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80104630);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80104740(void *arg0) {
    s32 temp_v1;
    void *temp_a0;

    temp_v1 = M2C_FIELD(arg0, s32 *, 0x10);
    temp_a0 = M2C_FIELD(arg0, void **, 0x24);
    switch (temp_v1) {                              /* irregular */
    case 0:
        M2C_FIELD(temp_a0, s16 *, 0x16) = -0x190;
        M2C_FIELD(temp_a0, s16 *, 0x18) = -0x50;
        M2C_FIELD(temp_a0, s8 *, 0xFB) = -1;
        M2C_FIELD(temp_a0, s8 *, 0x103) = -1;
        M2C_FIELD(temp_a0, s8 *, 0x107) = -1;
        M2C_FIELD(temp_a0, s16 *, 0x46) = 4;
        M2C_FIELD(temp_a0, s16 *, 0x14) = 0;
        M2C_FIELD(temp_a0, s16 *, 0x44) = 0;
        M2C_FIELD(temp_a0, u8 *, 0) = (u8) (M2C_FIELD(temp_a0, u8 *, 0) | 2);
        M2C_FIELD(temp_a0, s32 *, 0x1C) = (s32) (M2C_FIELD(temp_a0, s16 *, 0x14) << 0x10);
        M2C_FIELD(temp_a0, s32 *, 0x20) = (s32) (M2C_FIELD(temp_a0, s16 *, 0x16) << 0x10);
        M2C_FIELD(temp_a0, s32 *, 0x24) = (s32) (M2C_FIELD(temp_a0, s16 *, 0x18) << 0x10);
        return;
    case 30:
        M2C_FIELD(temp_a0, s16 *, 0x46) = 0;
        return;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801047D0);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801048F8(void *arg0) {
    s32 temp_a1;
    void *temp_v1;

    temp_a1 = M2C_FIELD(arg0, s32 *, 0x10);
    temp_v1 = M2C_FIELD(arg0, void **, 0x24);
    switch (temp_a1) {                              /* irregular */
    case 0x0:
        M2C_FIELD(arg0, s8 *, 6) = 0;
        return;
    case 0x96:
        M2C_FIELD(temp_v1, s16 *, 0x44) = 0x50;
        M2C_FIELD(temp_v1, s8 *, 0xC) = 1;
        M2C_FIELD(temp_v1, s8 *, 0xD) = 0x15;
        return;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010493C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80104A80);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80104BAC);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80104CE8);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80104EC8);
void func_80105200(u8 *work) {
    D_80130508[work[0x4]](work);
}

void func_8010523C(u8 *work) {
    D_80130514[work[0x4]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80105278);
M2C_UNK func_80017C30(M2C_UNK);
s32 func_8001DE84();
M2C_UNK func_8001EC0C();
M2C_UNK func_8001F070();
M2C_UNK func_8010702C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80105488(void *arg0) {
    u8 temp_v1;
    u8 temp_v1_2;

    temp_v1 = M2C_FIELD(arg0, u8 *, 5);
    switch (temp_v1) {                              /* irregular */
    case 1:
        M2C_FIELD(M2C_FIELD(arg0, void **, 0xA4), M2C_UNK (**)(void *), 4)(arg0);
        break;
    case 2:
        if (M2C_FIELD(arg0, u8 *, 8) != 0xFF) {
        case 0:
            M2C_FIELD(M2C_FIELD(arg0, void **, 0xA4), M2C_UNK (**)(void *), 4)(arg0);
            temp_v1_2 = M2C_FIELD(arg0, u8 *, 0xA);
            if (!(temp_v1_2 & 0x80) && (temp_v1_2 & 1)) {
                func_80017C30(8);
                goto block_11;
            }
        } else {
block_11:
            M2C_FIELD(arg0, s8 *, 4) = 2;
            M2C_FIELD(arg0, u8 *, 5) = 0U;
        }
        break;
    }
    if (func_8001DE84() != 0) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) | 1);
    }
    func_8010702C();
    func_8001EC0C();
    func_8001F070();
}

M2C_UNK Obj_work_flag_change(M2C_UNK, M2C_UNK);
M2C_UNK func_8001D494(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK func_8001D974();
M2C_UNK func_8003697C();
M2C_UNK func_80039820();
M2C_UNK func_80042314(struct PL_WORK2 *);
extern s16 D_80098A72;
extern s8 D_800A395C;
extern s16 D_800AD144;
extern s8 D_800B525C;
extern s8 D_800B5318;
extern s8 D_800B5319;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80105598(void *arg0) {
    u8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 5);
    switch (temp_v1) {                              /* irregular */
    case 0:
        if (D_80098A72 == 0) {
            Obj_work_flag_change(0x156, 0x80);
            func_80042314(&Player_work);
            D_800B525C = 0;
            D_800B5318 = 0;
            D_800B5319 = 0;
            func_8003697C();
            D_800A395C = 1;
            func_80039820();
            func_8001D494(0, 1, 0);
            D_800AD144 = 0x7F;
            M2C_FIELD(arg0, u8 *, 5) = (u8) (M2C_FIELD(arg0, u8 *, 5) + 1);
            return;
        }
        return;
    case 1:
        D_800C356C = 2;
        D_800C356E = 0x1B;
        D_800C356F = 1;
        D_800C3560 = 0;
        D_800C3562 = 0;
        D_800C3564 = 0;
        D_800C356A = 0;
        D_800C356D = 0;
        D_800C3571 = 0xFF;
        D_800C3570 = 0xFF;
        func_8001D974();
        M2C_FIELD(arg0, s8 *, 0) = 0;
        break;
    }
}
/* Warning: struct PL_WORK2 is not defined (only forward-declared) */

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801056D4);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010578C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80105794);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010579C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80105818);
M2C_UNK func_80107110(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801058F8(void) {
    func_80107110(1);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80105918);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010599C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80105A10);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80105BA8);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80105BB0);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80105BE0);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80105C10);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80105D30);
M2C_UNK func_8001EAE8(M2C_UNK *);
extern M2C_UNK D_80130610;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80105DA0(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_8001EAE8(&D_80130610);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80105DD8);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80105E70);
s32 func_80107110(M2C_UNK);
extern s8 D_80139734;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80105F18(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        D_80139734 = 0;
        M2C_FIELD(arg0, u8 *, 6) = 0U;
    }
    if ((M2C_FIELD(arg0, u8 *, 6) == 0) && (func_80107110(2) != 0)) {
        M2C_FIELD(arg0, u8 *, 6) = (u8) (M2C_FIELD(arg0, u8 *, 6) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80105F88);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80106010);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80106018);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80106278);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80106400);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801064A8);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801064D8);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010658C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80106620);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80106628);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801066A0);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010693C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801069CC);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80106AFC);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80106B50);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80106BC8);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80106E1C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80106F38(u8 arg0) {
    D_800C356F = arg0;
    D_800C356C = -1;
    D_800C356E = 0x17;
    D_800C356D = 0;
    D_800C3571 = 0xFF;
    D_800C3570 = 0xFF;
    D_800C3560 = (s16) (u16) D_800B55E8;
    D_800C3562 = (s16) (u16) D_800B55EA;
    D_800C3564 = (s16) (u16) D_800B55EC;
    D_800C356A = (s16) (u16) D_800B55F2;
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80106FBC);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80106FF4);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010702C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80107110);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80107338);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801074DC);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801076CC);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80107930);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80107950);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80107A80);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80107BAC);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80107D68);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010808C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80108318);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80108620);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80108720);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80108958);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80108C24);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80108EC8);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80109078);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80109144);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010927C);
void func_80109540(u8 *work) {
    D_80131B90[work[0x8]](work);
}

extern u8 D_80131B84[];
void func_8002F9C4(s32, s32);
void func_8010973C(UpdateActor *);

/* Sets up a new townsperson: settings for its kind, home position and angle,
 * activity range and first routine, then runs one update. */
void func_8010957C(SpawnActor *actor) {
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
    actor->table = D_80131B84;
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
    func_8010973C((UpdateActor *)actor);
}

extern ActorParams D_80131634[];
s32 func_8010BEA8(struct ACTOR_WORK *, s16, s32);
void func_8010BD00(UpdateActor *);
extern void (*D_80131B9C[])(UpdateActor *);

void func_8010973C(UpdateActor *actor) {
    ActorParams *params = &D_80131634[actor->kind];
    UpdateState *state = &actor->state;

    if (!(func_8010BEA8((struct ACTOR_WORK *)actor, 0, state->range) & 0xFF)) {
        return;
    }
    saveActorPose(actor);
    if (state->flags & 2) {
        func_8010BD00(actor);
    }
    D_80131B9C[actor->step](actor);

    finishActorUpdate(actor, state, params);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801098F8);
void func_80109918(u8 *work) {
    D_80131BC0[work[0xa]](work);
}

extern u8 D_80131BD0[][16];

s32 func_8010BE08(u8 kind);
s32 rand(void);

/* Starts the idle action and picks a random wait from the actor's table row. */
void func_80109954(StageNpc *npc) {
    u8 *waits = D_80131BD0[npc->param0 & 3];

    npc->action = func_8010BE08(npc->kind);
    npc->timer = waits[rand() & 0xF];
    npc->step++;
}

s32 func_8010BD68(u8 kind);

/* When the wait ends, starts the next action and sets how long it lasts. */
void func_801099C4(StageNpc *npc) {
    if (--npc->timer == 0) {
        if (npc->kind == 0x49) {
            npc->timer = 120;
        } else {
            npc->timer = 1;
        }
        npc->action = func_8010BD68(npc->kind);
        npc->step++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80109A38(void *arg0) {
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

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80109AA0);
void func_80109ABC(u8 *work) {
    D_80131C10[work[0xa]](work);
}

s32 func_8010BE58(void *, s32);

/* Resets the route counters and sets the walking speed. */
void func_80109AF8(StageNpc *npc) {
    npc->x35C = 0;
    npc->x366 = npc->param0 * 8;
    npc->x35E = npc->x366;
    npc->speedX = func_8010BE58(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->step++;
}

extern u8 D_80131C3C[], D_80131C7C[], D_80131C9C[];
s32 func_8010BE18(u8 kind);

/* Picks a patrolling actor's next move at random: walk, stand, or turn round.
 * The options select one of four tables of choices. */
void func_80109B50(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *delays = D_80131C7C;
    u8 *choices = D_80131C3C + (actor->options & 0x30);
    u8 choice = choices[rand() & 0xF];

    switch (choice) {
    case 0:
        actor->action = func_8010BE18(actor->kind);
        actor->speed = func_8010BE58(actor, 1);
        break;
    case 1:
        delays += 0x10;
        actor->action = func_8010BE08(actor->kind);
        break;
    default:
        if (state->lane == state->limit) {
            choice = 0xFF;
        } else {
            actor->action = func_8010BE18(actor->kind);
            if (state->returning != 0) {
                actor->targetAngle = state->homeAngle;
            } else {
                actor->targetAngle = (state->homeAngle + 0x800) & 0xFFF;
            }
            delays = D_80131C9C;
        }
        break;
    }
    state->timer = delays[rand() & 0xF];
    if (choice != 0xFF) {
        actor->phase += choice + 1;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80109CB4);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80109D98);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80109DC0);

s16 func_80031D5C(s16 target, s16 current, s16 step);

/* Turns towards the target angle, then waits 20 frames in the idle action. */
void func_80109E3C(StageNpc *npc) {
    s16 turn = func_80031D5C(npc->targetAngle, npc->angle, 0x40);

    if (turn == 0) {
        npc->timer = 20;
        npc->action = func_8010BE08(npc->kind);
        npc->step++;
    }
    npc->angle = (npc->angle + turn) & 0xFFF;
}

/* When the wait ends, starts the next action with a 70 frame timer. */
void func_80109EB8(StageNpc *npc) {
    if (--npc->timer == 0) {
        npc->action = func_8010BD68(npc->kind);
        npc->timer = 70;
        npc->step++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80109F1C(void *arg0) {
    u16 temp_v0;
    u8 temp_a0;
    u8 temp_a0_2;
    void *temp_s1;

    temp_s1 = arg0 + 0x348;
    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        temp_a0 = M2C_FIELD(arg0, u8 *, 2);
        if (temp_a0 != 0x49) {
            M2C_FIELD(arg0, s8 *, 0xAC) = func_8010BE08(temp_a0);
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
            M2C_FIELD(arg0, s8 *, 0xAC) = func_8010BE18(temp_a0_2);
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

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010A004);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010A0C0(struct ACTOR_WORK *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x350) - 1;
    M2C_FIELD(arg0, u16 *, 0x350) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        if (func_8010BEA8(arg0, 0x40, 0x64) & 0xFF) {
            if (M2C_FIELD(arg0, s16 *, 0x35E) >= (M2C_FIELD(arg0, s16 *, 0x366) - 5)) {
                M2C_FIELD(arg0, u16 *, 0x350) = 0x3CU;
                return;
            }
            M2C_FIELD(arg0, s8 *, 0xAC) = func_8010BE18(M2C_FIELD(arg0, u8 *, 2));
            M2C_FIELD(arg0, s8 *, 0xA) = 4;
            M2C_FIELD(arg0, s16 *, 0x64) = (s16) ((M2C_FIELD(arg0, u16 *, 0x56) + 0x800) & 0xFFF);
            return;
        }
        M2C_FIELD(arg0, s8 *, 0xA) = 1;
    }
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

/* When the animation ends, starts the turning action and moves to step 8. */
void func_8010A164(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->step = 8;
        npc->action = func_8010BE18(npc->kind);
    }
}

void func_8010A1A8(u8 *work) {
    D_80131CAC[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010A1E4);

extern u8 D_80131CC8[], D_80131CD8[];

/* Picks a patrolling actor's next move at random: walk on, stand, or look behind.
 * D_80131CD8 holds sixteen delays for each. */
void func_8010A218(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *delays = D_80131CD8;

    switch (D_80131CC8[rand() & 0xF]) {
    case 0:
        if (state->lane == 0) {
            actor->phase += 1;
        } else {
            actor->phase += 2;
        }
        if (actor->options & 8) {
            actor->speed = func_8010BE58(actor, 2);
            actor->action = 2;
        } else {
            actor->speed = func_8010BE58(actor, 1);
            actor->action = func_8010BE18(actor->kind);
        }
        delays = D_80131CD8;
        break;
    case 1:
        actor->action = func_8010BE08(actor->kind);
        delays += 0x10;
        actor->phase += 3;
        break;
    case 2:
        actor->action = func_8010BE18(actor->kind);
        delays += 0x20;
        state->laneAngle = (actor->rot.y + 0x800) & 0xFFF;
        actor->phase += 4;
        break;
    }
    state->timer = delays[rand() & 0xF];
}

void func_8002FEA4(void *, s32, s32, s32);

/* Walks one step of a patrol. The position is reset at either end of the line so
 * that errors do not build up. */
void func_8010A384(NpcActor *actor) {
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
    } else if ((u8)func_8010BEA8((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
        actor->action = func_8010BE08(actor->kind);
        state->timer = 60;
        actor->phase = 6;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010A558);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010A688);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010A6B0);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010A758(struct ACTOR_WORK *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x350) - 1;
    M2C_FIELD(arg0, u16 *, 0x350) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        if (func_8010BEA8(arg0, 0x40, 0x64) & 0xFF) {
            M2C_FIELD(arg0, s8 *, 0xAC) = func_8010BE18(M2C_FIELD(arg0, u8 *, 2));
            M2C_FIELD(arg0, u16 *, 0x350) = 0x64U;
            M2C_FIELD(arg0, s8 *, 0xA) = 5;
            M2C_FIELD(arg0, s16 *, 0x364) = (s16) ((M2C_FIELD(arg0, u16 *, 0x56) + 0x800) & 0xFFF);
            return;
        }
        M2C_FIELD(arg0, s8 *, 0xA) = 1;
    }
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

void func_8010A7E4(u8 *work) {
    D_80131D08[work[0xa]](work);
}

/* Sets the walking speed and reads the route limits from the parameters. */
void func_8010A820(StageNpc *npc) {
    npc->speedX = func_8010BE58(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->x35C = npc->param0 * 16;
    npc->x35E = npc->param1 * 16;
    npc->step++;
}

extern u8 D_80131D24[], D_80131D34[], D_80131D44[], D_80131D54[], D_80131D64[];

/* Picks the next thing a wandering actor does (walk on, stand, run home or turn)
 * from random tables, and how long it lasts. */
void func_8010A87C(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;
    u8 *choices;
    u8 *runChances;
    u8 *delays;
    u8 choice;
    u16 x;
    u16 z;

    if (actor->kind == 0x2A) {
        choices = D_80131D34;
        runChances = D_80131D54;
        delays = D_80131D64;
    } else {
        choices = D_80131D24;
        runChances = D_80131D44;
        delays = D_80131D64;
    }
    choice = choices[rand() & 0xF];
    switch (choice) {
    case 0:
        if ((actor->options & 8) || runChances[rand() & 0xF]) {
            actor->action = 2;
            actor->speed = func_8010BE58(actor, 2);
        } else {
            actor->action = func_8010BE18(actor->kind);
            actor->speed = func_8010BE58(actor, 1);
        }
        break;
    case 1:
        actor->action = func_8010BE08(actor->kind);
        break;
    case 2:
        x = actor->pos.x - state->home.x + (state->width >> 1);
        z = actor->pos.z - state->home.z + (state->depth >> 1);
        if (x < state->width && z < state->depth) {
            actor->speed = func_8010BE58(actor, 1);
            actor->action = 2;
        } else {
            choice = 0xFF;
        }
        break;
    default:
        actor->targetAngle = rand() & 0xFFF;
        actor->action = func_8010BE18(actor->kind);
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
void func_8010AAA4(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;

    if ((u8)func_8010BEA8((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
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

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010AC44);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010AC6C(struct ACTOR_WORK *arg0) {
    u16 temp_v0_2;
    u8 temp_v0;

    if (func_8010BEA8(arg0, 0x40, 0x64) & 0xFF) {
        temp_v0 = M2C_FIELD(arg0, u8 *, 0xA);
        M2C_FIELD(arg0, u8 *, 0xA) = 6U;
        M2C_FIELD(arg0, s16 *, 0x360) = (s16) temp_v0;
        M2C_FIELD(arg0, s16 *, 0x362) = (s16) M2C_FIELD(arg0, u8 *, 0xAC);
        M2C_FIELD(arg0, u8 *, 0xAC) = func_8010BE08(M2C_FIELD(arg0, u8 *, 2));
        return;
    }
    temp_v0_2 = M2C_FIELD(arg0, u16 *, 0x350) - 1;
    M2C_FIELD(arg0, u16 *, 0x350) = temp_v0_2;
    if ((temp_v0_2 << 0x10) == 0) {
        M2C_FIELD(arg0, u8 *, 0xA) = 1U;
    }
    func_8002FEA4((NpcActor *) arg0, M2C_FIELD(arg0, s16 *, 0x44), 0, 0);
    M2C_FIELD(arg0, u16 *, 0x56) = (u16) ((M2C_FIELD(arg0, u16 *, 0x56) + 0x80) & 0xFFF);
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010AD14);

/* Prepares a half turn, after which step 1 follows. */
void func_8010AD78(StageNpc *npc) {
    npc->targetAngle = (npc->angle + 0x800) & 0xFFF;
    npc->action = func_8010BE18(npc->kind);
    npc->x366 = 1;
    npc->step = 5;
}

void func_8010ADC8(u8 *work) {
    D_80131D74[work[0x34b]](work);
}

s32 func_80063BC8(void *, s32, s32, s32);

/* Starts a conversation: remembers the pose to return to and sets the turn rate
 * to an eighth of the angle to the player. */
void func_8010AE04(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = func_8010BE08(actor->kind);
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010AEF0);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010AFC4);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010B068);

u8 func_8010B068(NpcActor *actor);

/* Turns back to the angle held before the conversation, then resumes the old
 * action and routine. */
void func_8010B0EC(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = func_80031D5C(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || func_8010B068(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

void func_8010B1B0(u8 *work) {
    D_80131D84[work[0x34b]](work);
}

/* Starts a conversation: remembers the pose to return to and sets the turn rate
 * to an eighth of the angle to the player. */
void func_8010B1EC(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = func_8010BE08(actor->kind);
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010B2D8);

/* Turns back to the angle held before the conversation, then resumes the old
 * action and routine. */
void func_8010B3AC(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = func_80031D5C(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || func_8010B068(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

void func_8010B470(u8 *work) {
    D_80131D90[work[0x34b]](work);
}

/* Starts a conversation. If the player is not in front, the actor takes a turning
 * step first and uses its second voice line. */
void func_8010B4AC(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;
    u8 voice;

    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    if ((u8)func_8010BEA8((struct ACTOR_WORK *)actor, 0xFA, 0xC8)) {
        actor->action = func_8010BE08(actor->kind);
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
void func_8010B600(StageNpc *npc) {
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
void func_8010B650(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->action = func_8010BE08(npc->kind);
        npc->action = npc->talk.arrivalAction;
        npc->talk.flags |= 2;
        npc->routine = npc->nextRoutine & 7;
    }
}

void func_8010B6B4(u8 *work) {
    D_80131DA8[work[0x34b]](work);
}

extern s32 D_800A396C;
s32 func_80031198(ActorVector *, ActorVector *);
void func_80039FAC(ActorFixed *, s32, s32, s32);

/* Starts a conversation with the player held still and the camera aimed at the
 * speaker. */
void func_8010B6F0(NpcActor *actor) {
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
    actor->action = func_8010BE08(actor->kind);
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    state->step++;
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010B850);
extern M2C_UNK D_800B51C4;
extern s8 Game_work;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010B8D8(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(arg0, s16 *, 0x56) + func_80031BEC(arg0 + 0x14, &D_800B51C4, M2C_FIELD(arg0, s16 *, 0x56), M2C_FIELD(arg0, s16 *, 0x34E))) & 0xFFF);
    if (*D_800987B0 == 0) {
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) & 0xFFFB);
        M2C_FIELD(arg0, u8 *, 0x34B) = (u8) (M2C_FIELD(arg0, u8 *, 0x34B) + 2);
        M2C_FIELD(arg0, s8 *, 0xAC) = func_8010BE08(M2C_FIELD(arg0, u8 *, 2));
        func_80039E18();
        return;
    }
    if (Game_work == 6) {
        M2C_FIELD(arg0, u8 *, 0x34B) = (u8) (M2C_FIELD(arg0, u8 *, 0x34B) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010B990);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010B9E8);
void func_8010BABC(u8 *work) {
    D_80131DBC[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010BAF8);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010BBE0);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010BC60(void *arg0) {
    s16 temp_s1;

    temp_s1 = func_80031D5C(M2C_FIELD(arg0, s16 *, 0x34C), M2C_FIELD(arg0, s16 *, 0x56), M2C_FIELD(arg0, s16 *, 0x34E));
    if ((M2C_FIELD(arg0, s8 *, 0xA7) < 0) && ((temp_s1 << 0x10) == 0)) {
        M2C_FIELD(arg0, u8 *, 0xAC) = func_8010BE08(M2C_FIELD(arg0, u8 *, 2));
        M2C_FIELD(arg0, u8 *, 0xAC) = (u8) M2C_FIELD(arg0, u8 *, 0x34A);
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) | 2);
        M2C_FIELD(arg0, s8 *, 9) = (s8) (M2C_FIELD(arg0, u8 *, 0xD) & 7);
    }
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(arg0, s16 *, 0x56) + temp_s1) & 0xFFF);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010BD00);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010BD68);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010BE08);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010BE18);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010BE58);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010BEA8);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010BF50);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010C1C8);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010C254(void *arg0, void *arg1) {
    u8 var_a1;

    if (M2C_FIELD(arg1, s16 *, 2) == 0) {
        M2C_FIELD(arg0, u8 *, 0x114) = 7U;
        return;
    }
    if (!(M2C_FIELD(arg0, u8 *, 0xE) & 3)) {
        var_a1 = 7;
        if (M2C_FIELD(arg0, u8 *, 0x114) == 7) {
            var_a1 = 8;
        }
        M2C_FIELD(arg0, u8 *, 0x114) = var_a1;
    }
    M2C_FIELD(arg0, u8 *, 0xE) = (u8) (M2C_FIELD(arg0, u8 *, 0xE) + 1);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010C2B0);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010C3CC);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010C484);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010C530);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010C688);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010C784);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010C8A0(void *arg0) {
    s8 temp_v0;
    s8 temp_v0_2;
    u8 var_a0;

    temp_v0 = M2C_FIELD(arg0, s8 *, 0xD);
    if (temp_v0 > 0) {
        temp_v0_2 = temp_v0 - 1;
        M2C_FIELD(arg0, s8 *, 0xD) = temp_v0_2;
        if ((temp_v0_2 << 0x18) == 0) {
            M2C_FIELD(arg0, s8 *, 0xE) = (s8) ((rand() & 0x1F) + 0x1E);
        }
    } else {
        if (M2C_FIELD(arg0, s8 *, 0xE) > 0) {
            if (!(M2C_FIELD(arg0, u8 *, 0xF) & 3)) {
                var_a0 = 0xB;
                if (M2C_FIELD(arg0, u8 *, 0xFC) == 0xB) {
                    var_a0 = 1;
                }
                M2C_FIELD(arg0, u8 *, 0xFC) = var_a0;
            }
            M2C_FIELD(arg0, s8 *, 0xE) = (s8) ((u8) M2C_FIELD(arg0, s8 *, 0xE) - 1);
            M2C_FIELD(arg0, u8 *, 0xF) = (u8) (M2C_FIELD(arg0, u8 *, 0xF) + 1);
            return;
        }
        M2C_FIELD(arg0, s8 *, 0xD) = (s8) ((rand() & 0xF) + 0xF);
    }
}

extern void (*D_80131E10[])(UpdateActor *);

/* Save the previous pose, run the handler for this kind of actor and draw its shadow. */
void func_8010C96C(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_80131E10[actor->pad3[0]](actor);
    if (actor->flags & 2) {
        func_8002C8CC(actor, 12, 0x200, 0);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010CA38);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010CBD4);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010D00C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010D124);
M2C_UNK func_8010D54C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D284(void *arg0) {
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
    func_8010D54C();
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010D2F4);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010D3D0);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010D448);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010D468);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010D4B4);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010D54C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010D5B4);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010D694);
void func_8010D7AC(u8 *work) {
    D_80131E44[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010D7E8);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010D914);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010DA60);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010DC90);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010DD24);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010DDAC);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010DEA4);
M2C_UNK func_8010DEA4();
M2C_UNK func_8010E5F8();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010DEDC(void *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x37C) - 1;
    M2C_FIELD(arg0, u16 *, 0x37C) = temp_v0;
    if (!(temp_v0 & 0xFFFF)) {
        func_8010E5F8();
        return;
    }
    func_8010DEA4();
}

M2C_UNK func_8010DEA4(void *);
M2C_UNK func_8010E5E0(void *);
M2C_UNK func_8010E624();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010DF28(void *arg0) {
    u16 temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x35C) & 5) {
        func_8010E624();
        return;
    }
    temp_v0 = M2C_FIELD(arg0, u16 *, 0x37E) - 1;
    M2C_FIELD(arg0, u16 *, 0x37E) = temp_v0;
    if (!(temp_v0 & 0xFFFF)) {
        func_8010E5E0(arg0);
        return;
    }
    func_8002FEA4(arg0, (s32) M2C_FIELD(arg0, s16 *, 0x44), (s32) M2C_FIELD(arg0, s16 *, 0x46), (s32) M2C_FIELD(arg0, s16 *, 0x48));
    func_8010DEA4(arg0);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010DFB8);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010E01C);
void func_8010E100(u8 *work) {
    D_80131E80[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010E13C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010E21C);
M2C_UNK func_8010E658();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E354(void *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x380) - 1;
    M2C_FIELD(arg0, u16 *, 0x380) = temp_v0;
    if (!(temp_v0 & 0xFFFF)) {
        func_8010E658();
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010E390);

void func_8010E470(u8 *work);
void func_8010E4F0(u8 *work);

/* Runs the setup step first and the update step afterwards. */
void func_8010E430(u8 *work) {
    if (work[0xA] == 0) {
        func_8010E470(work);
    } else {
        func_8010E4F0(work);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010E470);
M2C_UNK func_8010E564();
M2C_UNK func_8010E588(u8 *);
M2C_UNK func_8010E624(u8 *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E4F0(u8 *work) {
    func_8010E564();
    if (M2C_FIELD(work, s8 *, 0x74) == 0) {
        if (M2C_FIELD(work, u8 *, 9) == 6) {
            M2C_FIELD(work, s8 *, 0xAC) = 4;
            M2C_FIELD(work, u8 *, 9) = 7U;
            M2C_FIELD(work, s8 *, 0xA) = 0;
            return;
        }
        func_8010E624(work);
        return;
    }
    func_8010E588(work);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_8010E564(void *arg0) {
    s32 temp_v0;

    temp_v0 = M2C_FIELD(arg0, s32 *, 0x35C) & 1;
    if (temp_v0 != 0) {
        M2C_FIELD(arg0, s16 *, 0x44) = 0;
        M2C_FIELD(arg0, s16 *, 0x48) = 0;
    }
    return temp_v0;
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010E588);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010E5D8);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010E5E0);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010E5F8);

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_8010E624(u8 *arg0) {
    s16 temp_v0;

    if (M2C_FIELD(arg0, u8 *, 0xAC) != 1) {
        M2C_FIELD(arg0, u8 *, 0xAC) = 1U;
    }
    M2C_FIELD(arg0, s8 *, 9) = 2;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    temp_v0 = (M2C_FIELD(arg0, u16 *, 0x56) + 0x800) & 0xFFF;
    M2C_FIELD(arg0, s16 *, 0x384) = temp_v0;
    return (s32) temp_v0;
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010E658);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010E688);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010E6A8);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010E9E4);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010EB74);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010EC5C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010ECF0);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010ED2C(void *arg0) {
    s16 temp_v0;

    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        temp_v0 = func_80031BEC(arg0 + 0x14, &D_800B51C4, M2C_FIELD(arg0, s16 *, 0x56), 0x400);
        if (temp_v0 >= 0) {
            if (temp_v0 < 0x69) {

            } else {
                goto block_5;
            }
        } else if (-temp_v0 >= 0x69) {
block_5:
            M2C_FIELD(arg0, s8 *, 0xAC) = 0x10;
        }
        M2C_FIELD(arg0, u8 *, 9) = (u8) (M2C_FIELD(arg0, u8 *, 9) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010EDBC);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010EE8C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010EF90(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 2;
        M2C_FIELD(arg0, u8 *, 9) = (u8) (M2C_FIELD(arg0, u8 *, 9) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010EFB8);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010EFFC);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010F0A4);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F0D8(void *arg0) {
    u16 temp_v0;

    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        temp_v0 = M2C_FIELD(arg0, u16 *, 0x34C) - 1;
        M2C_FIELD(arg0, u16 *, 0x34C) = temp_v0;
        if ((temp_v0 << 0x10) == 0) {
            M2C_FIELD(arg0, s8 *, 0xAC) = 0;
            M2C_FIELD(arg0, u8 *, 9) = (u8) (M2C_FIELD(arg0, u8 *, 9) + 1);
        }
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F11C(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        M2C_FIELD(arg0, s8 *, 8) = 1;
        M2C_FIELD(arg0, s8 *, 9) = 0;
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) & 0xFFFD);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010F148);
void func_8010F248(u8 *work) {
    D_80131EDC[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010F284);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010F2CC);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010F3E0);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010F4FC);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010F5C8);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010F6CC);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010F744);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010F9A8);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010FAB0(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        M2C_FIELD(arg0, s8 *, 8) = 2;
        M2C_FIELD(arg0, s8 *, 9) = 0;
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) & 0xFFFD);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010FADC);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010FB10);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010FC90);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010FDE0);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8010FFD8);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80110090);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801101F4);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8011057C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8011059C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8011072C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80110778);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80110C64);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80110CF4);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80110D8C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80110E20(void *arg0) {
    s16 temp_v0;

    temp_v0 = func_80031BEC(arg0 + 0x14, &D_800B51C4, M2C_FIELD(arg0, u16 *, 0x56) & 0xFFF, 0x20);
    M2C_FIELD(arg0, u16 *, 0x56) = (u16) ((M2C_FIELD(arg0, u16 *, 0x56) + temp_v0) & 0xFFF);
    if (M2C_FIELD(arg0, u8 *, 0x3B4) & 0x10) {
        M2C_FIELD(arg0, s8 *, 9) = 2;
        M2C_FIELD(arg0, s8 *, 0xB) = 0;
        M2C_FIELD(arg0, s16 *, 0x1D8) = 0;
        M2C_FIELD(arg0, u8 *, 0x3B4) = (u8) (M2C_FIELD(arg0, u8 *, 0x3B4) | 0x20);
        return;
    }
    if ((temp_v0 << 0x10) == 0) {
        M2C_FIELD(arg0, s8 *, 9) = 0;
        M2C_FIELD(arg0, s8 *, 0xA) = 0;
        M2C_FIELD(arg0, s16 *, 0x1D8) = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80110EB8(void *arg0) {
    if ((M2C_FIELD(arg0, s8 *, 0xA7) == -1) || (M2C_FIELD(arg0, u8 *, 0xA) == 1)) {
        M2C_FIELD(arg0, u8 *, 0xA) = 1U;
        M2C_FIELD(arg0, u8 *, 0x3B4) = (u8) (M2C_FIELD(arg0, u8 *, 0x3B4) & 0xFB);
        if (M2C_FIELD(arg0, u8 *, 0xAD) != 1) {
            M2C_FIELD(arg0, u8 *, 0xAC) = 1U;
            M2C_FIELD(arg0, u8 *, 0xAD) = 1U;
            func_800322A8(arg0, (s32) M2C_FIELD(arg0, u8 *, 0xAC), 0);
        }
        M2C_FIELD(arg0, s8 *, 9) = 2;
        M2C_FIELD(arg0, s8 *, 0xB) = 0;
        M2C_FIELD(arg0, s16 *, 0x1D8) = 0;
        M2C_FIELD(arg0, u8 *, 0x3B4) = (u8) (M2C_FIELD(arg0, u8 *, 0x3B4) | 0x20);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80110F54);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801110B4);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8011146C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801115A0);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80111658);

extern s32 D_801320F0[];

void func_80111BF0(s32 unused, s8 *entry, s32 index) {
    entry[0xE] = 0;
    entry[0xC] = 0;
    entry[0xD] = -1;
    *(s32 *)(entry + 4) = D_801320F0[index];
}

extern s32 D_80132100[];

void func_80111C18(s32 unused, s8 *entry, s32 index) {
    entry[0x11] = 0;
    entry[0xF] = 0;
    entry[0x10] = -1;
    *(s32 *)(entry + 8) = D_80132100[index];
}

s32 func_8002D404(s32, s32, s32, s32);
void func_8002D320(void *, s32, s32);

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_80111C40(u8 *actor, FaceAnim *face) {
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
        func_8002D320(*(void **)(actor + 0x88), 0x50004,
                      func_8002D404(face->track[0].frame, 0x3E, 0x3A, 4));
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
        func_8002D320(*(void **)(actor + 0x88), 0x70006,
                      func_8002D404(face->track[1].frame, 0x3E, 0x3A, 4));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80111D88);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80111E44);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80111F40);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80111F60);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80111F80);
s32 rsin(s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801120E4(void *arg0) {
    s32 temp_v1;

    temp_v1 = 0xFED50000 - (rsin((*(u16 *)0x1F800002 & 0x7C) << 6) << 6);
    M2C_FIELD(arg0, s32 *, 0x20) = temp_v1;
    M2C_FIELD(arg0, s16 *, 0x16) = (s16) (temp_v1 >> 0x10);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80112134);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801121AC);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80112284);
M2C_UNK func_80111F40(M2C_UNK, M2C_UNK);
M2C_UNK func_80111F60(M2C_UNK, M2C_UNK);
extern s32 D_800C4C58;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801123AC(UpdateActor *arg0, M2C_UNK arg1) {
    if (D_800C4C58 == 1) {
        func_80111F60(arg1, 5);
        func_80111F40(arg1, 1);
    }
    func_8002FEA4(arg0, 0, (s32) arg0->rise, 0);
    func_80032488(arg0);
}

M2C_UNK func_80111F40(M2C_UNK, M2C_UNK);
M2C_UNK func_80111F60(M2C_UNK, M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80112420(UpdateActor *arg0, M2C_UNK arg1) {
    if (D_800C4C58 == 1) {
        func_80111F60(arg1, 1);
        func_80111F40(arg1, 1);
    }
    func_8002FEA4(arg0, (s32) arg0->forward, (s32) arg0->rise, 0);
    func_80032488(arg0);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80112494(UpdateActor *arg0) {
    func_8002FEA4(arg0, (s32) arg0->forward, (s32) arg0->rise, 0);
    func_80032488(arg0);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801124D0);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8011259C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801125F8);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8011277C);
void func_80112818(u8 *work) {
    D_80132208[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80112854);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80112954);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80112AA0);
M2C_UNK func_801130A8(void *, M2C_UNK, M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80112C98(void *arg0, void *arg1, M2C_UNK arg2) {
    u8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 0xA);
    switch (temp_v1) {                              /* irregular */
    case 0:
        if (M2C_FIELD(arg0, s8 *, 0xA7) == -1) {
            func_801130A8(arg0, arg2, 4);
            M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
            return;
        }
        return;
    case 1:
        if (M2C_FIELD(arg1, u8 *, 9) == 0x1A) {
            if (M2C_FIELD(arg1, s32 *, 0x10) == 0x1E) {
                func_801130A8(arg0, arg2, 0xD);
                return;
            }
            goto block_9;
        }
block_9:
        if ((M2C_FIELD(arg1, u8 *, 9) == 0x1F) && (M2C_FIELD(arg1, s32 *, 0x10) == 1)) {
            func_801130A8(arg0, arg2, 2);
            M2C_FIELD(arg0, s8 *, 9) = 4;
            M2C_FIELD(arg0, u8 *, 0xA) = 0U;
        }
        break;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80112D7C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80112DF0);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80112F48);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801130A0);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801130A8);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801130D0);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8011318C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801131DC);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80113460);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80113E04);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80113EE8);

extern s32 D_8013258C[];

void func_80114478(s32 unused, s8 *entry, s32 index) {
    entry[0xE] = 0;
    entry[0xC] = 0;
    entry[0xD] = -1;
    *(s32 *)(entry + 4) = D_8013258C[index];
}

extern s32 D_801325DC[];

void func_801144A0(s32 unused, s8 *entry, s32 index) {
    entry[0x11] = 0;
    entry[0xF] = 0;
    entry[0x10] = -1;
    *(s32 *)(entry + 8) = D_801325DC[index];
}

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_801144C8(u8 *actor, FaceAnim *face) {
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
                      func_8002D404(face->track[0].frame, 0x2A, 0x33, 6));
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
                      func_8002D404(face->track[1].frame, 0x2A, 0x33, 6));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80114610);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801146D8);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80114A7C);

extern s32 D_801326B4[];

void func_80114B20(s32 unused, s8 *entry, s32 index) {
    entry[0xE] = 0;
    entry[0xC] = 0;
    entry[0xD] = -1;
    *(s32 *)(entry + 4) = D_801326B4[index];
}

extern s32 D_801326C8[];

void func_80114B48(s32 unused, s8 *entry, s32 index) {
    entry[0x11] = 0;
    entry[0xF] = 0;
    entry[0x10] = -1;
    *(s32 *)(entry + 8) = D_801326C8[index];
}

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_80114B70(u8 *actor, FaceAnim *face) {
    s8 next;

    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x3F) {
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
    if (next != 0x3F) {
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

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80114CB8);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80114DD8);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80114E90);

extern s32 D_801327F8[];

void func_801157D8(s32 unused, s8 *entry, s32 index) {
    entry[0xE] = 0;
    entry[0xC] = 0;
    entry[0xD] = -1;
    *(s32 *)(entry + 4) = D_801327F8[index];
}

extern s32 D_8013282C[];

void func_80115800(s32 unused, s8 *entry, s32 index) {
    entry[0x11] = 0;
    entry[0xF] = 0;
    entry[0x10] = -1;
    *(s32 *)(entry + 8) = D_8013282C[index];
}

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_80115828(u8 *actor, FaceAnim *face) {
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

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80115970);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80115A90);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80115B48);

extern s32 D_80132A58[];

void func_801165AC(s32 unused, s8 *entry, s32 index) {
    entry[0xE] = 0;
    entry[0xC] = 0;
    entry[0xD] = -1;
    *(s32 *)(entry + 4) = D_80132A58[index];
}

extern s32 D_80132A98[];

void func_801165D4(s32 unused, s8 *entry, s32 index) {
    entry[0x11] = 0;
    entry[0xF] = 0;
    entry[0x10] = -1;
    *(s32 *)(entry + 8) = D_80132A98[index];
}

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_801165FC(u8 *actor, FaceAnim *face) {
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

void func_80116744(u8 *work) {
    D_80132AD4[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80116780);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80116874);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801169B0);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80116B78);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80116C10);

void func_80116D48(u8 *work);
void func_80116DD0(u8 *work);

/* Runs the setup step first and the update step afterwards. */
void func_80116D08(u8 *work) {
    if (work[0xA] == 0) {
        func_80116D48(work);
    } else {
        func_80116DD0(work);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80116D48(u8 *work) {
    s32 var_a0;

    var_a0 = 0;
    if (M2C_FIELD(work, s8 *, 0xD) != 0) {
        var_a0 = M2C_FIELD(work, s32 *, 0x4F0) != 0;
    }
    if (M2C_FIELD(work, s16 *, 0x6E) != M2C_FIELD(work, s16 *, 0xB0)) {
        var_a0 = 1;
    }
    if (var_a0 != 0) {
        func_800322A8(work, 4, 0);
        M2C_FIELD(work, u8 *, 0xA) = (u8) (M2C_FIELD(work, u8 *, 0xA) + 1);
        return;
    }
    func_80032488((UpdateActor *) work);
}

M2C_UNK func_801177AC();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80116DD0(u8 *work) {
    if (M2C_FIELD(work, s8 *, 0xA7) != 0) {
        func_801177AC();
        return;
    }
    func_80032488((UpdateActor *) work);
}

void func_80116E50(u8 *work);
void func_80116EBC(u8 *work);

/* Runs the setup step first and the update step afterwards. */
void func_80116E10(u8 *work) {
    if (work[0xA] == 0) {
        func_80116E50(work);
    } else {
        func_80116EBC(work);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80116E50(u8 *work) {
    if (M2C_FIELD(work, s8 *, 0xA7) != 0) {
        func_800322A8(work, 2, 0);
        M2C_FIELD(work, u8 *, 0xA) = (u8) (M2C_FIELD(work, u8 *, 0xA) + 1);
        return;
    }
    func_80032488((UpdateActor *) work);
    func_8002FEA4(work, (s32) M2C_FIELD(work, s16 *, 0x44), (s32) M2C_FIELD(work, s16 *, 0x46), (s32) M2C_FIELD(work, s16 *, 0x48));
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80116EBC);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801170E0);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801171E0);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801171E8);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801172D8);
M2C_UNK func_801177AC();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801173B0(u8 *work) {
    if (M2C_FIELD(work, s8 *, 0xA7) != 0) {
        func_801177AC();
        return;
    }
    func_80032488((UpdateActor *) work);
}

void func_80117430(u8 *work);
void func_801174B8(u8 *work);

/* Runs the setup step first and the update step afterwards. */
void func_801173F0(u8 *work) {
    if (work[0xA] == 0) {
        func_80117430(work);
    } else {
        func_801174B8(work);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80117430);
M2C_UNK func_80117758();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801174B8(u8 *work) {
    if (M2C_FIELD(work, s8 *, 0xA7) != 0) {
        func_80117758();
        return;
    }
    M2C_FIELD(work, u16 *, 0x56) = (u16) ((M2C_FIELD(work, u16 *, 0x56) + M2C_FIELD(work, u16 *, 0x51A)) & 0xFFF);
    func_80032488((UpdateActor *) work);
}

void func_8011750C(u8 *work) {
    D_80132B08[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80117548);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80117658(UpdateActor *arg0) {
    if (arg0->seqCode != 0) {
        func_800322A8(arg0, 0xD, 0);
        arg0->padA[0] += 1;
        return;
    }
    func_80032488(arg0);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801176B0(UpdateActor *arg0) {
    if (arg0->seqCode != 0) {
        arg0->rot.y -= 0x400;
        func_801177AC();
        return;
    }
    func_80032488(arg0);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801176FC(UpdateActor *arg0, s32 arg1) {
    if (arg0->prevAction != arg1) {
        func_800322A8(arg0, arg1, (s32) arg0->seq0);
        arg0->padA[0] += 1;
        return;
    }
    func_80032488(arg0);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80117758);
s32 func_80117758();

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_801177AC(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x516) = 0;
    return func_80117758();
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801177CC);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80117820(void *arg0) {
    func_800322A8(arg0, 6, 0);
    M2C_FIELD(arg0, s16 *, 0x44) = 0;
    M2C_FIELD(arg0, s16 *, 0x46) = 0;
    M2C_FIELD(arg0, s16 *, 0x4E) = 0;
    M2C_FIELD(arg0, s8 *, 9) = 4;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80117868);
M2C_UNK func_8003187C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801178F0(void) {
    func_8003187C();
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80117910);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80117930);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80117950);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80117AB4(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0) = (u8) (M2C_FIELD(arg0, u8 *, 0) | 2);
    func_8002F9C4((s32) arg0, 0);
    M2C_FIELD(arg0, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(arg0, s32 *, 0x15C) = 0x200;
    M2C_FIELD(arg0, s16 *, 0x15E) = 0x4210;
    M2C_FIELD(arg0, s32 *, 0x78) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80117B0C);
M2C_UNK func_80117910(M2C_UNK, M2C_UNK);
M2C_UNK func_80117930(M2C_UNK, M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80117B58(void *arg0, M2C_UNK arg1) {
    if (M2C_FIELD(arg0, u8 *, 9) == 0) {
        func_80117910(arg1, 0);
        func_80117930(arg1, 0);
        func_800322A8(arg0, 0x11, 0);
        M2C_FIELD(arg0, u8 *, 9) = (u8) (M2C_FIELD(arg0, u8 *, 9) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80117BCC);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80117C8C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80117D98);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80117E8C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80117F2C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8011801C(void *arg0) {
    func_80032488(arg0);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8011803C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80118138);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80118234);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80118270);
M2C_UNK func_80117930(M2C_UNK, M2C_UNK);
extern u8 D_800C4C4C;
extern u8 D_800C4C4E;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801182DC(UpdateActor *arg0, M2C_UNK arg1) {
    if (D_800C4C4C == 1) {
        switch (D_800C4C58) {                       /* irregular */
        case 0x73:
        case 0x46:
            func_80117930(arg1, 8);
            break;
        case 0xAF:
        case 0x64:
            func_80117930(arg1, 7);
            break;
        case 0xE6:
            D_800C4C4E += 1;
            break;
        }
    }
    func_80032488(arg0);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801183A4);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80118404);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80118440);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80118560);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80118638);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801190BC);

extern s32 D_80132D38[];

void func_801190C4(s32 unused, s8 *entry, s32 index) {
    entry[0xE] = 0;
    entry[0xC] = 0;
    entry[0xD] = -1;
    *(s32 *)(entry + 4) = D_80132D38[index];
}

extern s32 D_80132D64[];

void func_801190EC(s32 unused, s8 *entry, s32 index) {
    entry[0x11] = 0;
    entry[0xF] = 0;
    entry[0x10] = -1;
    *(s32 *)(entry + 8) = D_80132D64[index];
}

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_80119114(u8 *actor, FaceAnim *face) {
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
        func_8002D320(*(void **)(actor + 0x88), 0xE000D,
                      func_8002D404(face->track[0].frame, 0x3E, 0x3A, 4));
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
        func_8002D320(*(void **)(actor + 0x88), 0x10000F,
                      func_8002D404(face->track[1].frame, 0x3E, 0x3A, 4));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8011925C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80119320);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80119714);
M2C_UNK func_8003187C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80119AF8(void) {
    func_8003187C();
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80119B18);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80119CA0);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8011A080);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8011A488);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8011A8A8);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8011B000);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8011B4B4);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8011BA74);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8011BC80);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8011BD08);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8011BDD8);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8011C080);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8011C260);
extern s32 (*D_80132EE4[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8011C5C4(UpdateActor *arg0) {
    D_80132EE4[arg0->routine]();
    func_8002C8CC(arg0, 0x100, 0x200, 0);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8011C620);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8011C790);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8011C870);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8011CAB4);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8011CB80);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8011CE4C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8011D240);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8011DA38);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8011DCD8);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8011DE9C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8011E9D0(void *arg0) {
    M2C_FIELD(arg0, s8 *, 8) = 2;
    M2C_FIELD(arg0, s8 *, 9) = 0;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    M2C_FIELD(arg0, s8 *, 0xB) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8011E9E8);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8011EA54);

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_8011EAC0(void *arg0) {
    s16 temp_v0;
    s32 temp_v0_2;

    temp_v0 = M2C_FIELD(arg0, s16 *, 0);
    temp_v0_2 = M2C_FIELD(arg0, s16 *, 4) - 0x400;
    return ((temp_v0 * temp_v0) + (temp_v0_2 * temp_v0_2)) <= 0xC5C0F;
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8011EAFC);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8011ED6C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8011F150);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8011F1AC);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8011F208);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8011F27C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8011F3E0);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8011F4DC);

extern u8 D_80133060[], D_8013306C[];
s32 func_80049C24(void *);
void func_800341BC(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);

/* Choose the look, size, strength and lifetime of a hazard from its options. */
void func_8011F578(Hazard *hazard) {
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
            hazard->u = D_80133060[0];
            hazard->v = D_80133060[1];
        } else {
            hazard->u = D_8013306C[0];
            hazard->v = D_8013306C[1];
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

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8011F73C);

void *func_80031618(void);
void func_800318D8(void *work);
void func_8011FA10(u8 *work, u8 *spawned);
void func_8011FA50(u8 *work, u8 *spawned);

/* Spawns one object, set up by the kind in the low bit of 0x0F, then closes. */
void func_8011F9A4(u8 *work) {
    u8 *spawned = func_80031618();

    if (spawned != 0) {
        if (work[0xF] & 1) {
            func_8011FA10(work, spawned);
        } else {
            func_8011FA50(work, spawned);
        }
    }
    work[0] = 0;
    func_800318D8(work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8011FA10);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8011FA50);
void func_8011FA80(u8 *work) {
    D_80133084[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8011FABC);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8011FB90);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8011FC74(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xC) == 0) {
        func_800318D8(arg0);
    }
}

void func_8011FCA4(u8 *work) {
    D_80133090[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8011FCE0);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8011FFAC);

extern u8 D_801330A4[];

/* Move a shot, animate it, leave a trail and check whether it hit something. */
void func_80120208(Projectile *shot) {
    TrailEffect *trail;
    s32 frame;
    u8 next;

    shot->prevFixed = shot->fixed;
    shot->prevPos = shot->pos;
    if (--shot->lifetime == 0) {
        func_800318D8(shot);
    } else {
        frame = shot->frame;
        next = frame == 6 ? 0 : frame + 2;
        shot->frame = next;
        shot->u = D_801330A4[shot->frame];
        shot->v = D_801330A4[shot->frame + 1];
        shot->spin = (shot->spin + 8) & 0x3F;
        func_8002FEA4(shot, shot->speedX, shot->speedY, shot->speedZ);
        if (shot->trailTimer == 0 || --shot->trailTimer == 0) {
            trail = func_80031618();
            if (trail) {
                trail->flags = 1;
                trail->type = 15;
                trail->kind = 4;
                trail->variant = 0;
                trail->x = shot->trailX;
                trail->y = shot->trailY;
                trail->z = shot->trailZ;
                shot->trailTimer = 2;
            }
        }
        shot->trailX = shot->pos.x;
        shot->trailY = shot->pos.y;
        shot->trailZ = shot->pos.z;
    }
    if (func_80049C24(shot) || (shot->hit & 0x2000000)) {
        shot->routine = 4;
        shot->u = 0;
        shot->v = 0x40;
    } else if (shot->flags & 1) {
        func_800341BC(&shot->pos, shot->radius + 0x10, 0, 0xA000, shot->x1, &shot->hit,
                      shot->power | 0x8000000, 0, 0x80);
    }
    shot->hit = 0;
}

extern u8 D_801330A4[];

/* Move a shot, animate it, leave a trail and check whether it hit something. */
void func_80120420(Projectile *shot) {
    TrailEffect *trail;
    s32 frame;
    u8 next;

    shot->prevFixed = shot->fixed;
    shot->prevPos = shot->pos;
    if (--shot->lifetime == 0) {
        func_800318D8(shot);
    } else {
        frame = shot->frame;
        next = frame == 6 ? 0 : frame + 2;
        shot->frame = next;
        shot->u = D_801330A4[shot->frame];
        shot->v = D_801330A4[shot->frame + 1];
        shot->spin = (shot->spin + 8) & 0x3F;
        func_8002FEA4(shot, shot->speedX, shot->speedY, shot->speedZ);
        if (shot->trailTimer == 0 || --shot->trailTimer == 0) {
            trail = func_80031618();
            if (trail) {
                trail->flags = 1;
                trail->type = 15;
                trail->kind = 4;
                trail->variant = 0;
                trail->x = shot->trailX;
                trail->y = shot->trailY;
                trail->z = shot->trailZ;
                shot->trailTimer = 2;
            }
        }
        shot->trailX = shot->pos.x;
        shot->trailY = shot->pos.y;
        shot->trailZ = shot->pos.z;
    }
    if (func_80049C24(shot) || (shot->hit & 0x2000000)) {
        shot->routine = 4;
        shot->u = 0;
        shot->v = 0x40;
    } else if (shot->flags & 1) {
        func_800341BC(&shot->pos, shot->radius + 0x10, 0, 0xA000, shot->x1, &shot->hit,
                      shot->power | 0x8000000, 0, 0x80);
    }
    shot->hit = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80120638);
s32 func_8003648C(s32, s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_80120658(s32 arg0) {
    return func_8003648C(arg0 + 0xCC, arg0) != 0;
}

s32 func_8003648C(s32, s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_8012067C(s32 arg0) {
    return func_8003648C(arg0 + 0xCC, arg0) == 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801206A0);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801207A0);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80120950);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80120C54);
s16 func_8001E83C(M2C_UNK, M2C_UNK, s16, s16);
extern s32 (*D_801330B8[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80120D40(void *arg0) {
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
    D_801330B8[M2C_FIELD(arg0, u8 *, 9)](arg0);
    func_800341BC(arg0 + 0x14, 0x20, 0, 0x8000, (s32) M2C_FIELD(arg0, u8 *, 1), temp_s1 + 0x1C, 0x04080000, 0x800000, 0);
    M2C_FIELD(temp_s1, s32 *, 0x1C) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80120E50);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80120E70);
void func_80120FEC(u8 *work) {
    D_801330DC[work[0x8]](work);
}

M2C_UNK func_80121164();
M2C_UNK func_80121418(void *);
extern M2C_UNK D_801330D0;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80121028(void *arg0) {
    s32 var_v1;
    void *var_v0;

    M2C_FIELD(arg0, s8 *, 8) = 1;
    M2C_FIELD(arg0, s8 *, 9) = 0;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    M2C_FIELD(arg0, s8 *, 0xB) = 0;
    M2C_FIELD(arg0, s8 *, 0xF) = 0;
    M2C_FIELD(arg0, u8 *, 0) = (u8) (M2C_FIELD(arg0, u8 *, 0) | 0x46);
    func_80121164();
    M2C_FIELD(arg0, s32 *, 0xB4) = 0x02202020;
    func_8002F9C4((s32) arg0, 0);
    var_v1 = 0xF;
    var_v0 = arg0 + 0x3C;
    do {
        M2C_FIELD(var_v0, s32 *, 0xCC) = 0;
        var_v1 -= 1;
        var_v0 -= 4;
    } while (var_v1 >= 0);
    M2C_FIELD(arg0, M2C_UNK **, 0x78) = &D_801330D0;
    func_80121418(arg0);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801210B8);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80121164);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80121418);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80121710);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801218D0);
void func_8012192C(u8 *work) {
    D_8013310C[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80121968);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80121C14);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80121ED4);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80122000(void *arg0) {
    func_800341BC(arg0 + 0x14, 0x40, 0, 0xA000, (s32) M2C_FIELD(arg0, u8 *, 1), arg0 + 0xC4, 0x04000040, 0, 0x80);
    M2C_FIELD(arg0, s32 *, 0xC4) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80122064);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801220D0);
void func_8012222C(u8 *work) {
    D_80133134[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80122268);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80122448);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801226A8(void *arg0) {
    M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801226BC(void *arg0) {
    M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801226D0(void *arg0) {
    M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801226E4);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80122A24);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80122BC8);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80122C5C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80122CC8);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80122D44);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80122DA4(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0xB) = (u8) (M2C_FIELD(arg0, u8 *, 0xB) + 8);
    M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 8);
    if ((u8) M2C_FIELD(arg0, u8 *, 0xB) >= 0xF0U) {
        func_800318D8(arg0);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80122DEC);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80122FA0);
extern s32 (*D_80133170[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80123154(void *arg0) {
    D_80133170[M2C_FIELD(arg0, u8 *, 8)]();
    M2C_FIELD(arg0, s32 *, 0xD0) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801231A0);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80123260);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8012367C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8012369C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801236A4);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80123A64);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80123C00);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80123F24);
void func_80124024(u8 *work) {
    D_801331A8[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80124060);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80124158);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80124618);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80124AB4);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80124B18);
void func_80124BA8(u8 *work) {
    D_8013323C[work[0x3]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80124BE4);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80124CBC);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80124D94);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80124E50);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80124F4C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80125048);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80125144);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80125240);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8012533C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80125438);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801254E8);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801255CC(void *arg0) {
    void *temp_v0;

    temp_v0 = func_80031618();
    if (temp_v0 != NULL) {
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 2) = 0x1C;
        M2C_FIELD(temp_v0, s8 *, 3) = 0;
        M2C_FIELD(temp_v0, u8 *, 0xC) = (u8) M2C_FIELD(arg0, u8 *, 1);
        M2C_FIELD(temp_v0, u8 *, 0xD) = (u8) M2C_FIELD(arg0, u8 *, 3);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80125628);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80125840);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80125B34);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80125B50);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80125BC4);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80125C88);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80125DB4);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80125E54);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80125E80);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80126224);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80126288(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0) = (u8) (M2C_FIELD(arg0, u8 *, 0) | 6);
    func_8002F9C4((s32) arg0, 0);
    M2C_FIELD(arg0, s32 *, 0x40) = 0x808080;
    if (M2C_FIELD(arg0, u8 *, 3) == 0) {
        M2C_FIELD(arg0, s16 *, 0x3A) = 0x100;
    }
    M2C_FIELD(arg0, s8 *, 9) = 0;
    M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
}

void func_801262EC(u8 *work) {
    D_801335C8[work[0x3]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80126328);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801263A8);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8012642C);
M2C_UNK func_801273A0(void *);
M2C_UNK func_8012751C(void *);
extern s32 (*D_801335D0[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801264AC(void *arg0) {
    D_801335D0[M2C_FIELD(arg0, u8 *, 8)]();
    func_801273A0(arg0);
    if (M2C_FIELD(arg0, s8 *, 0xF) != 0) {
        func_8012751C(arg0);
    }
}

void func_80126514(u8 *work) {
    D_801335DC[work[0x3]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80126550);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801265F4);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80126698);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8012673C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80126780);
M2C_UNK func_8012742C(void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80126830(void *arg0) {
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x44), u8 *, 3) == 4) {
        M2C_FIELD(arg0, s8 *, 2) = 0x2F;
    }
    func_8012742C(arg0);
    M2C_FIELD(arg0, s8 *, 2) = 0x36;
    M2C_FIELD(arg0, s8 *, 0xC) = 1;
    M2C_FIELD(arg0, s8 *, 0xD) = 1;
    M2C_FIELD(arg0, s8 *, 0xF) = 0;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80126890(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x44) = 0;
    func_8012742C(arg0);
    M2C_FIELD(arg0, s8 *, 0xC) = 2;
    M2C_FIELD(arg0, s8 *, 0xF) = 0;
    M2C_FIELD(arg0, s8 *, 0xD) = (s8) (M2C_FIELD(arg0, u8 *, 3) != 6);
}

void func_801268D8(u8 *work) {
    D_801335FC[work[0x3]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80126914);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80126AF0);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80126CCC);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80126EA8);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801270D4);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801272A4);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801272F8);
M2C_UNK func_80031A4C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80127380(void) {
    func_80031A4C();
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801273A0);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8012742C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8012748C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8012751C);
M2C_UNK func_80127F3C(void *);
extern s32 (*D_8013366C[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801277C4(void *arg0) {
    D_8013366C[M2C_FIELD(arg0, u8 *, 8)]();
    func_80127F3C(arg0);
}

void func_80127814(u8 *work) {
    D_80133678[work[0x3]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80127850);
M2C_UNK func_8012800C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8012788C(void *arg0) {
    func_8012800C();
    M2C_FIELD(arg0, s8 *, 0xC) = 1;
    M2C_FIELD(arg0, s8 *, 0xD) = 1;
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801278C0);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801279E8(void *arg0) {
    M2C_FIELD(arg0, s8 *, 2) = 0x16;
    M2C_FIELD(arg0, s8 *, 3) = 1;
    M2C_FIELD(arg0, u8 *, 0) = (u8) (M2C_FIELD(arg0, u8 *, 0) | 6);
    func_8002F9C4((s32) arg0, (s32) (arg0 + 3));
    M2C_FIELD(arg0, s8 *, 2) = 0x37;
    M2C_FIELD(arg0, s8 *, 3) = 3;
    M2C_FIELD(arg0, s32 *, 0x40) = 0x2C808080;
    M2C_FIELD(arg0, s32 *, 0x48) = 0;
    M2C_FIELD(arg0, s8 *, 8) = 1;
    M2C_FIELD(arg0, s8 *, 9) = 0;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    M2C_FIELD(arg0, s8 *, 0xB) = 0;
}

M2C_UNK func_8012800C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80127A68(void *arg0) {
    func_8012800C();
    M2C_FIELD(arg0, s8 *, 0xC) = 2;
    M2C_FIELD(arg0, s8 *, 0xD) = (s8) (M2C_FIELD(arg0, u8 *, 3) != 4);
}

void func_80127AA8(u8 *work) {
    D_80133690[work[0x3]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80127AE4);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80127EA4(void *arg0) {
    u8 temp_v0;
    u8 var_v0;

    M2C_FIELD(arg0, u8 *, 8) = (u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x44), u8 *, 8);
    temp_v0 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x44), u8 *, 0xE);
    M2C_FIELD(arg0, u8 *, 0xE) = temp_v0;
    if (temp_v0 == 0) {
        var_v0 = M2C_FIELD(arg0, u8 *, 0) & 0xFD;
    } else {
        var_v0 = M2C_FIELD(arg0, u8 *, 0) | 2;
    }
    M2C_FIELD(arg0, u8 *, 0) = var_v0;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80127EE8(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x48) = (s32) ((M2C_FIELD(arg0, s32 *, 0x48) + 8) & 0xFFF);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80127F00(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x48) = (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x44), s32 *, 0x48);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80127F14);
M2C_UNK func_80031A4C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80127F1C(void) {
    func_80031A4C();
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80127F3C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8012800C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8012806C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801280DC);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8012814C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801281F8);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80128310);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8012838C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801283CC(void *arg0) {
    s8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s8 *, 0xF);
    if (temp_v1 == 0x66) {
        M2C_FIELD(arg0, s8 *, 0xE) = 0;
        M2C_FIELD(arg0, s8 *, 0xC) = -1;
    } else if (temp_v1 == 0x76) {
        M2C_FIELD(arg0, s8 *, 0xC) = 0;
        M2C_FIELD(arg0, s8 *, 0xD) = 0;
        M2C_FIELD(arg0, s8 *, 0xA) = 0;
        M2C_FIELD(arg0, u8 *, 9) = (u8) (M2C_FIELD(arg0, u8 *, 9) + 1);
    }
    M2C_FIELD(arg0, s8 *, 0xF) = (s8) ((u8) M2C_FIELD(arg0, s8 *, 0xF) + 1);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80128420);
void func_801284A4(u8 *work) {
    D_80138CC8[work[0x8]](work);
}

void func_801284E0(StageEffect *effect) {
    initStageEffect(effect);
}

void func_80031988(void *work);

/* Fades and grows the effect until its counter runs out, then closes it. */
void func_80128770(StageEffect *effect) {
    if (--effect->xA.bytes.high == 0) {
        func_80031988(effect);
    } else {
        effect->color += 0xFFDFDFE0;
        effect->x24 += 8;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801287D4);

/* Shrinks and fades the effect, and closes it once its size reaches zero. */
void func_801288B8(StageEffect *effect) {
    s16 size = effect->x24;

    if (size <= 0) {
        func_80031988(effect);
    } else {
        effect->x24 = size - 8;
        effect->color -= effect->x26;
    }
}

/* Fades and resizes the effect until its counter runs out, then closes it. */
void func_8012890C(StageEffect *effect) {
    if (effect->x9 == 0) {
        func_80031988(effect);
    } else {
        effect->color += 0xFFF5F5F6;
        effect->x24 += effect->variant;
        effect->x9--;
    }
}

void func_8012897C(u8 *work) {
    D_80138CF8[work[0x3]](work);
}

void func_801289B8(u8 *work) {
    D_80138CFC[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801289F4);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80128B28);
void *func_80036294(s8);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80128D9C(void *arg0) {
    void *temp_v0;

    temp_v0 = func_80036294(M2C_FIELD(arg0, s8 *, 0xC));
    M2C_FIELD(temp_v0, u8 *, 0xC) = (u8) (M2C_FIELD(temp_v0, u8 *, 0xC) - 1);
    func_80031988(arg0);
}

void func_80128DE0(u8 *work) {
    D_80138D18[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80128E1C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80128F2C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8012928C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801292AC);
void func_801293A4(u8 *work) {
    D_80138D74[work[0x3]](work);
}

void func_801293E0(u8 *work) {
    D_80138D88[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8012941C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80129544);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801295A0);
void func_801295C0(u8 *work) {
    D_80138D94[work[0x8]](work);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801295FC(void *arg0) {
    M2C_FIELD(arg0, s8 *, 8) = 1;
    M2C_FIELD(arg0, s16 *, 0x20) = 0x188;
    M2C_FIELD(arg0, s8 *, 9) = 0;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    M2C_FIELD(arg0, s8 *, 0xB) = 0;
    M2C_FIELD(arg0, s8 *, 0xE) = 0;
    M2C_FIELD(arg0, s8 *, 0xF) = 0;
    M2C_FIELD(arg0, s16 *, 0x1C) = 0;
    M2C_FIELD(arg0, s16 *, 0x1E) = -0xD4;
    M2C_FIELD(arg0, s16 *, 0x28) = (s16) ((M2C_FIELD(arg0, s8 *, 0xD) * 0xC) + 0xF);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80129648(void *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x28) - 1;
    M2C_FIELD(arg0, u16 *, 0x28) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        M2C_FIELD(arg0, s8 *, 8) = 2;
    }
}

M2C_UNK func_80129714(void *);
s32 rcos(s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80129670(void *arg0) {
    s16 temp_v0;

    M2C_FIELD(arg0, s16 *, 0x1E) = (s16) (-0xC8 - ((s32) (rcos(M2C_FIELD(arg0, s16 *, 0x28) * 0x10) * 0xC8) >> 0xC));
    func_80129714(arg0);
    temp_v0 = (u16) M2C_FIELD(arg0, s16 *, 0x28) + 1;
    M2C_FIELD(arg0, s16 *, 0x28) = temp_v0;
    if (temp_v0 >= 0x81) {
        M2C_FIELD(arg0, s8 *, 8) = 3;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_801296F4);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80129714);
void func_80129810(u8 *work) {
    D_80138DA4[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8012984C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80129990);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80129A04);
void func_80129A24(u8 *work) {
    D_80138DB0[work[0x8]](work);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80129A60(void *arg0) {
    func_80036294(M2C_FIELD(arg0, s8 *, 0xC));
    M2C_FIELD(arg0, s8 *, 8) = 1;
    M2C_FIELD(arg0, s8 *, 9) = 0;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    M2C_FIELD(arg0, s8 *, 0xB) = 0x10;
    M2C_FIELD(arg0, s8 *, 0xE) = 0;
    M2C_FIELD(arg0, u8 *, 0) = (u8) (M2C_FIELD(arg0, u8 *, 0) | 2);
    M2C_FIELD(arg0, s8 *, 0xF) = (s8) (rand() & 7);
    M2C_FIELD(arg0, s32 *, 0x14) = 0x3DC00029;
    M2C_FIELD(arg0, s16 *, 0x24) = 0x40;
    func_80129BD8(arg0);
}

void *func_80036294(s8);
M2C_UNK func_80129BD8(void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80129AE0(void *arg0) {
    u8 temp_v0;
    void *temp_s1;

    temp_s1 = func_80036294(M2C_FIELD(arg0, s8 *, 0xC));
    func_80129BD8(arg0);
    temp_v0 = M2C_FIELD(arg0, u8 *, 0xF) + 1;
    M2C_FIELD(arg0, u8 *, 0xF) = temp_v0;
    if ((s8) temp_v0 >= 8) {
        M2C_FIELD(arg0, u8 *, 0xF) = 0U;
    }
    if (!(M2C_FIELD(temp_s1, u8 *, 0) & 1)) {
        func_80031988(arg0);
    }
    if (M2C_FIELD(temp_s1, s16 *, 0x3A) != 0) {
        M2C_FIELD(arg0, s8 *, 8) = 2;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80129B7C);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80129BD8);
void func_80129D28(u8 *work) {
    D_80138DBC[work[0x8]](work);
}

M2C_UNK func_80129EC4(void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80129D64(void *arg0) {
    func_80036294(M2C_FIELD(arg0, s8 *, 0xC));
    M2C_FIELD(arg0, s8 *, 8) = 1;
    M2C_FIELD(arg0, s8 *, 9) = 0;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    M2C_FIELD(arg0, s8 *, 0xB) = 0x10;
    M2C_FIELD(arg0, u8 *, 0) = (u8) (M2C_FIELD(arg0, u8 *, 0) | 0x22);
    M2C_FIELD(arg0, s8 *, 0xF) = (s8) (rand() & 1);
    func_80129EC4(arg0);
}

void *func_80036294(s8);
M2C_UNK func_80129EC4(void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80129DCC(void *arg0) {
    u8 temp_v0;
    void *temp_s1;

    temp_s1 = func_80036294(M2C_FIELD(arg0, s8 *, 0xC));
    func_80129EC4(arg0);
    temp_v0 = M2C_FIELD(arg0, u8 *, 0xF) + 1;
    M2C_FIELD(arg0, u8 *, 0xF) = temp_v0;
    if ((s8) temp_v0 >= 3) {
        M2C_FIELD(arg0, u8 *, 0xF) = 0U;
    }
    if (!(M2C_FIELD(temp_s1, u8 *, 0) & 1)) {
        func_80031988(arg0);
    }
    if (M2C_FIELD(temp_s1, s16 *, 0x3A) != 0) {
        M2C_FIELD(arg0, s8 *, 8) = 2;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80129E68);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_80129EC4);
void func_8012A0DC(u8 *work) {
    D_80138EE8[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8012A118);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8012A270);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8012A374);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8012A6C4);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8012A6CC);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8012A6D4);
void func_8012A6F4(u8 *work) {
    D_80138F3C[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8012A730);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8012A824);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8012A964);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8012A984);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8012ABE0);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8012AD08);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8012AE60);
M2C_UNK func_8012ABE0();
M2C_UNK func_8012AD08();
M2C_UNK func_8012AE60();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8012B284(void *arg0) {
    u8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 3);
    switch (temp_v1) {                              /* irregular */
    case 0:
        if (M2C_FIELD(arg0, u8 *, 8) != 2) {
            func_8012AD08();
            return;
        }
        func_80031988(arg0);
        return;
    case 1:
        func_8012ABE0();
        return;
    case 2:
        func_8012AE60();
        return;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8012B320);
INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8012B440);
void func_8012B4FC(u8 *work) {
    D_801396BC[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8012B538);

s32 func_8012B830(PaletteAnim *anim);
void func_8012B63C(SequenceWork *work);
void Close_EVE_WORK(void *work);

/* Advances the timer. When the delay has passed and func_8012B830 reports the
 * end, closes the work. The per-frame update runs either way. */
void func_8012B5D4(SequenceWork *work) {
    work->timer++;
    if (work->timer > work->delay && func_8012B830(work)) {
        Close_EVE_WORK(work);
    }
    func_8012B63C(work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1A/../../../asm/ST1A/ovl0__progbin_r3_st1a.bin/nonmatchings/Code801006F8", func_8012B63C);

extern u16 D_800AD168[];

/* Advance a palette animation to its next step. Returns -1 once it has ended. */
s32 func_8012B830(PaletteAnim *anim) {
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


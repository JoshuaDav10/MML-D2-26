#include "common.h"
#include "stage_actor_update.h"
#include "stage_face_track.h"
#include "stage_face_anim.h"
#include "stage_spawn_actor.h"
#include "stage_npc.h"
#include "stage_npc_actor.h"
#include "stage_talk_update.h"
#include "stage_sequence_work.h"
#include "stage_palette_anim.h"
#include "stage_falling_part.h"
#include "stage_treasure_event.h"
#include "auto_draft.h"

typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  x4;       /* 0x04 - event step */
} EVE_WORK;

typedef struct SCE_TBL {
    u32  num;
    u8  *list;
} SCE_TBL;

void func_8001DF10(SCE_TBL *st);
void func_80100BA4(int);
extern SCE_TBL D_8010C798;
extern SCE_TBL D_8010C7A8;
extern SCE_TBL D_8010C7B8;
extern SCE_TBL D_8010C7C8;

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_8010C840[])(u8 *);
extern void (*D_8010CF54[])(u8 *);
extern void (*D_8010E1E4[])(u8 *);
extern void (*D_8010E214[])(u8 *);
extern void (*D_8010E264[])(u8 *);
extern void (*D_8010E300[])(u8 *);
extern void (*D_8010E35C[])(u8 *);
extern void (*D_8010E3C8[])(u8 *);
extern void (*D_8010E3D8[])(u8 *);
extern void (*D_8010E3E4[])(u8 *);
extern void (*D_8010E3FC[])(u8 *);
extern void (*D_8010E410[])(u8 *);
extern void (*D_8010E4D4[])(u8 *);
extern void (*D_8010E7A4[])(u8 *);
extern void (*D_8011244C[])(u8 *);
extern void (*D_80112464[])(u8 *);
extern void (*D_801124CC[])(u8 *);
extern void (*D_801124D8[])(u8 *);
extern void (*D_801124E4[])(u8 *);

extern u8 D_8010BC98[];
extern u8 D_8010BDF0[];
extern u8 D_8010BE2C[];
extern u8 D_8010BEC4[];
extern u8 D_8010BF1C[];
extern u8 D_8010BF30[];

/* Points the scene system's scratchpad slots at this stage's tables. */
void func_80100184(void) {
    *(u8 **)0x1F800058 = D_8010BC98;
    *(u8 **)0x1F80005C = D_8010BDF0;
    *(u8 **)0x1F800060 = D_8010BE2C;
    *(u8 **)0x1F800064 = D_8010BEC4;
    *(u8 **)0x1F800068 = D_8010BF1C;
    *(u8 **)0x1F80006C = D_8010BF30;
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801001EC);
void func_8001DEE4(void);
void func_8001E4C4(void *, void *);
extern u8 D_8010C7D8[];
extern u8 D_8010C7E0[];
extern s8 D_800C1B62;
extern u8 D_800989FC;
/* Set up the stage's data for the current area. */
void func_80100358(void) {
    func_8001DEE4();
    func_8001E4C4(D_8010C7D8, D_8010C7E0 + D_800C1B62 * 8);
    *(s32 *) &D_800989FC = 0;
}

extern s8 D_800C1B61;
extern u8 D_800989F8[];
extern void (**D_8010C3FC[])(void *);
/* Run the current script step. */
void func_801003A4(void) {
    D_8010C3FC[D_800C1B62][D_800C1B61](&D_800989F8);
}

extern SCE_TBL D_8010C770;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801003F8(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        func_8001DF10(&D_8010C770);
        func_80100BA4(0);
        M2C_FIELD(arg0, u8 *, 4) = (u8) (M2C_FIELD(arg0, u8 *, 4) + 1);
    }
}

s32 Sce_flag_test(M2C_UNK);
extern SCE_TBL D_8010C778;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100454(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 5) == 0) {
        func_8001DF10(&D_8010C778);
        if (Sce_flag_test(0x31) == 0) {
            Sce_flag_on(0x7E1);
        }
        if (Sce_flag_test(0x32) == 0) {
            Sce_flag_on(0x7E3);
        }
        M2C_FIELD(arg0, u8 *, 5) = (u8) (M2C_FIELD(arg0, u8 *, 5) + 1);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801004D8(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        func_8001DF10(&D_8010C770);
        func_80100BA4(0);
        M2C_FIELD(arg0, u8 *, 4) = (u8) (M2C_FIELD(arg0, u8 *, 4) + 1);
    }
}

s32 Sce_flag_test(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100534(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 5) == 0) {
        func_8001DF10(&D_8010C778);
        if (Sce_flag_test(0x31) == 0) {
            Sce_flag_on(0x7E1);
        }
        if (Sce_flag_test(0x32) == 0) {
            Sce_flag_on(0x7E3);
        }
        M2C_FIELD(arg0, u8 *, 5) = (u8) (M2C_FIELD(arg0, u8 *, 5) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801005B8);
s32 Sce_flag_test(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100668(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 5) == 0) {
        func_8001DF10(&D_8010C778);
        if (Sce_flag_test(0x31) == 0) {
            Sce_flag_on(0x7E1);
        }
        if (Sce_flag_test(0x32) == 0) {
            Sce_flag_on(0x7E3);
        }
        M2C_FIELD(arg0, u8 *, 5) = (u8) (M2C_FIELD(arg0, u8 *, 5) + 1);
    }
}

s32 Sce_flag_test(M2C_UNK);
M2C_UNK func_8001DDE4(M2C_UNK);
M2C_UNK func_8001E390(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801006EC(void) {
    if (Sce_flag_test(0x11) == 0) {
        Sce_flag_on(0x11);
        func_8001DDE4(0x20);
        func_8001E390(0x2EA);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010072C);
s32 Sce_flag_test(M2C_UNK);
extern SCE_TBL D_8010C790;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801007B0(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 5) == 0) {
        func_8001DF10(&D_8010C790);
        if (Sce_flag_test(0x31) == 0) {
            Sce_flag_on(0x7E1);
        }
        if (Sce_flag_test(0x32) == 0) {
            Sce_flag_on(0x7E3);
        }
        M2C_FIELD(arg0, u8 *, 5) = (u8) (M2C_FIELD(arg0, u8 *, 5) + 1);
    }
}

void func_80100834(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_8010C798);
        func_80100BA4(3);
        evp->x4++;
    }
}

extern SCE_TBL D_8010C7A0;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100890(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 5) == 0) {
        func_8001DF10(&D_8010C7A0);
        M2C_FIELD(arg0, u8 *, 5) = (u8) (M2C_FIELD(arg0, u8 *, 5) + 1);
    }
}

void func_801008E4(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_8010C798);
        func_80100BA4(3);
        evp->x4++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100940(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 5) == 0) {
        func_8001DF10(&D_8010C7A0);
        M2C_FIELD(arg0, u8 *, 5) = (u8) (M2C_FIELD(arg0, u8 *, 5) + 1);
    }
}

void func_80100994(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_8010C7A8);
        func_80100BA4(3);
        evp->x4++;
    }
}

extern SCE_TBL D_8010C7B0;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801009F0(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 5) == 0) {
        func_8001DF10(&D_8010C7B0);
        M2C_FIELD(arg0, u8 *, 5) = (u8) (M2C_FIELD(arg0, u8 *, 5) + 1);
    }
}

void func_80100A44(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_8010C7B8);
        func_80100BA4(3);
        evp->x4++;
    }
}

extern SCE_TBL D_8010C7C0;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100AA0(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 5) == 0) {
        func_8001DF10(&D_8010C7C0);
        M2C_FIELD(arg0, u8 *, 5) = (u8) (M2C_FIELD(arg0, u8 *, 5) + 1);
    }
}

void func_80100AF4(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_8010C7C8);
        func_80100BA4(3);
        evp->x4++;
    }
}

extern SCE_TBL D_8010C7D0;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100B50(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 5) == 0) {
        func_8001DF10(&D_8010C7D0);
        M2C_FIELD(arg0, u8 *, 5) = (u8) (M2C_FIELD(arg0, u8 *, 5) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80100BA4);
extern s16 D_800C3560;
extern s16 D_800C3562;
extern s16 D_800C3564;
extern s16 D_800C356A;
extern s8 D_800C356C;
extern s8 D_800C356D;
extern s8 D_800C356E;
extern s8 D_800C356F;
extern s8 D_800C3570;
extern s8 D_800C3571;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100D54(s8 arg0, s8 arg1) {
    D_800C356C = 2;
    D_800C356E = arg0;
    D_800C356F = arg1;
    D_800C3560 = 0;
    D_800C3562 = 0;
    D_800C3564 = 0;
    D_800C356A = 0;
    D_800C356D = 0;
    D_800C3571 = 0xA;
    D_800C3570 = 2;
}

void func_80100DB4(u8 *work) {
    D_8010C840[work[0x4]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80100DF0);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80100F00);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80101034);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80101110);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80101118);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801011BC);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801011C4);
M2C_UNK func_8001EAE8(M2C_UNK *);
extern M2C_UNK D_8010C874;
extern M2C_UNK D_8010C89C;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801011CC(void *arg0) {
    void *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v1, s16 *, 0x14) = 0x84;
        M2C_FIELD(temp_v1, s16 *, 0x16) = -0x1DD;
        M2C_FIELD(temp_v1, s16 *, 0x18) = -0x104;
        M2C_FIELD(temp_v1, s32 *, 0x1C) = 0x840000;
        M2C_FIELD(temp_v1, s32 *, 0x20) = 0xFE230000;
        M2C_FIELD(temp_v1, s32 *, 0x24) = 0xFEFC0000;
        M2C_FIELD(temp_v1, s16 *, 0x56) = 0x5C7;
        func_8001EAE8(&D_8010C874);
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x5A) {
        func_8001EAE8(&D_8010C89C);
    }
}

M2C_UNK func_80031824(s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101268(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_80031824(M2C_FIELD(arg0, s32 *, 0x34));
    }
}

M2C_UNK func_80017C30(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010129C(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x1E) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) | 0x80);
        func_80017C30(0xA);
    }
}

M2C_UNK func_80017C30(M2C_UNK);
M2C_UNK func_8001EAE8(M2C_UNK *);
extern s16 D_80098A72;
extern M2C_UNK D_8010C888;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801012DC(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_8001EAE8(&D_8010C888);
        func_80017C30(2);
    }
    if (D_80098A72 == 0) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) & 0x7F);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010134C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010146C(void *arg0) {
    u8 *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, u8 **, 0x28);
        *temp_v1 &= 0xFD;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x2C), s16 *, 0x56) = 0x872;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801014A8(void *arg0) {
    u8 *temp_v1;
    u8 *temp_v1_2;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, u8 **, 0x28);
        *temp_v1 |= 2;
        temp_v1_2 = M2C_FIELD(arg0, u8 **, 0x2C);
        *temp_v1_2 &= 0xFD;
    }
}

M2C_UNK func_80101548(M2C_UNK, M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801014F0(void *arg0) {
    u8 *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, u8 **, 0x28);
        *temp_v1 &= 0xFD;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x3C) {
        func_80101548(2, 0);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80101548);

void func_80101608(u8 *work) {
    D_8010CF54[work[0x4]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80101644);
M2C_UNK func_80017C30(M2C_UNK);
s32 func_8001DE84();
M2C_UNK func_8001EC0C();
M2C_UNK func_8001F070();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801019B4(void *arg0) {
    u8 temp_v1;

    if (func_8001DE84() != 0) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) | 1);
    }
    if (M2C_FIELD(arg0, u8 *, 8) != 0xFF) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0xA4), M2C_UNK (**)(void *), 4)(arg0);
        temp_v1 = M2C_FIELD(arg0, u8 *, 0xA);
        if ((temp_v1 & 1) && !(temp_v1 & 0x80)) {
            func_80017C30(8);
            goto block_6;
        }
    } else {
block_6:
        M2C_FIELD(arg0, s8 *, 5) = 0;
        M2C_FIELD(arg0, u8 *, 4) = (u8) (M2C_FIELD(arg0, u8 *, 4) + 1);
    }
    func_8001EC0C();
    func_8001F070();
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80101A60);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80101BE0);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80101BE8);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80101C64);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80101D3C);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80101E04);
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

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101E74(void) {
    D_800B51B8 = 3;
    D_800B51B9 = 1;
    D_800B55E8 = -0x19F;
    D_800B55EA = -0x81;
    D_800B55EC = -0xED;
    D_800B55D8 = 0xFE610000;
    D_800B55DC = 0xFF7F0000;
    D_800B55E0 = 0xFF130000;
    D_800B55F0 = 0;
    D_800B55F2 = 0x400;
    D_800B55F4 = 0;
    D_800B55F8 = 0;
    D_800B526D |= 0x10;
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80101F14);
extern u8 Scene_work[];
extern void (*D_8010D440[])(UpdateActor *, u8 *, u8 *);
/* Updates an actor: saves its pose, runs its routine, its face and its animation. */
void func_80102068(UpdateActor *actor) {
    u8 *face;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    face = (u8 *)actor + 0x4E0;
    D_8010D440[actor->routine](actor, Scene_work, face);
    func_8010288C((u8 *)actor, (FaceAnim *)face);
    if (actor->action != actor->prevAction) {
        func_800322A8(actor, actor->action, *(s16 *)((u8 *)actor + 0x4E2));
    } else {
        func_80032488(actor);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80102168);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80102210);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80102628);

extern s32 D_8010D570[];

void func_8010283C(s32 unused, s8 *entry, s32 index) {
    entry[0xE] = 0;
    entry[0xC] = 0;
    entry[0xD] = -1;
    *(s32 *)(entry + 4) = D_8010D570[index];
}

extern s32 D_8010D5A8[];

void func_80102864(s32 unused, s8 *entry, s32 index) {
    entry[0x11] = 0;
    entry[0xF] = 0;
    entry[0x10] = -1;
    *(s32 *)(entry + 8) = D_8010D5A8[index];
}

s32 func_8002D404(s32, s32, s32, s32);
void func_8002D320(void *, s32, s32);

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_8010288C(u8 *actor, FaceAnim *face) {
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

extern void (*D_8010D5D8[])(UpdateActor *, u8 *, u8 *);
/* Updates an actor: saves its pose, runs its routine, its face and its animation. */
void func_801029D4(UpdateActor *actor) {
    u8 *face;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    face = (u8 *)actor + 0x4E0;
    D_8010D5D8[((u8 *)actor)[3]](actor, Scene_work, face);
    func_801036E0((u8 *)actor, (FaceAnim *)face);
    if (actor->action != actor->prevAction) {
        func_800322A8(actor, actor->action, *(s16 *)((u8 *)actor + 0x4E2));
    } else {
        func_80032488(actor);
    }
}

extern void (*D_8010D5E0[])(u8 *, u8 *);

void func_80102AD4(u8 *actor) {
    D_8010D5E0[actor[8]](actor, Scene_work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80102B14);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80102C00);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80102F88);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80103474);

extern s32 D_8010D714[];

void func_80103690(s32 unused, s8 *entry, s32 index) {
    entry[0xE] = 0;
    entry[0xC] = 0;
    entry[0xD] = -1;
    *(s32 *)(entry + 4) = D_8010D714[index];
}

extern s32 D_8010D748[];

void func_801036B8(s32 unused, s8 *entry, s32 index) {
    entry[0x11] = 0;
    entry[0xF] = 0;
    entry[0x10] = -1;
    *(s32 *)(entry + 8) = D_8010D748[index];
}

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_801036E0(u8 *actor, FaceAnim *face) {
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

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80103828);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010390C);

extern s32 D_8010D7B8[];

void func_80103C90(s32 unused, s8 *entry, s32 index) {
    entry[0xE] = 0;
    entry[0xC] = 0;
    entry[0xD] = -1;
    *(s32 *)(entry + 4) = D_8010D7B8[index];
}

typedef struct {
    u8 pad0[4];
    s8 *script;
    u8 pad8[4];
    u8 frame;
    s8 shown;
    s8 index;
} FaceScript80103CB8;

/* Steps the face script and reloads the picture when the frame changes. */
void func_80103CB8(u8 *actor, FaceScript80103CB8 *face) {
    s32 next;

    next = face->script[face->index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->index = 0;
        } else {
            face->index++;
        }
    }
    face->frame = face->script[face->index];
    if ((s8)face->frame != face->shown) {
        func_8002D320(*(void **)(actor + 0x88), 0xC000B, func_8002D404((s8)face->frame, 0x1F, 0x21, 8));
    }
    face->shown = face->frame;
}

/* Calls the handler selected by byte 3, passing the actor and its sub-block at 0x88. */
extern s32 (*D_8010DBCC[])();

void func_80103D74(u8 *actor) {
    D_8010DBCC[actor[3]](actor, actor + 0xcc);
}

#include "stage_effect_vec.h"
extern ActorFixed D_801000F0;
extern void (*D_8010DBE0[])(void *, s32);
extern void RotMatrixYXZ(void *, void *);
extern void ScaleMatrix(void *, s32 *);

// Keep the previous pose, run the state handler and rebuild the matrix.
void func_80103DB0(u8 *actor, s32 arg1) {
    ActorFixed scale = D_801000F0;

    *(EffectVecS *) (actor + 0x2C) = *(EffectVecS *) (actor + 0x14);
    *(EffectVecL *) (actor + 0x34) = *(EffectVecL *) (actor + 0x1C);
    *(EffectVecS *) (actor + 0x5C) = *(EffectVecS *) (actor + 0x54);
    D_8010DBE0[actor[8]](actor, arg1);
    RotMatrixYXZ(actor + 0x54, actor + 0x8C);
    ScaleMatrix(actor + 0x8C, (s32 *) &scale);
    *(EffectVecS *) (actor + 0xAC) = *(EffectVecS *) (actor + 0x14);
    func_80051B68((UpdateActor *) actor, 1, -1, 0);
}

/* Sets up the pair of attached parts, or the single one in area 13. */
void func_80103EDC(u8 *work, u8 *record) {
    extern s8 D_800C1B60;
    void func_8002F9EC(u8 *, s32);
    u8 *part;

    work[0] |= 6;
    if (D_800C1B60 == 0xD) {
        func_8002F9EC(work, 0);
    } else {
        func_8002F9C4((s32)work, 0);
    }
    *(s32 *)(work + 0xB4) = 0x808080;
    *(s32 *)(work + 0x10) = 0;
    *(s16 *)record = 0;
    *(u16 *)(record + 2) = *(u16 *)(work + 0x16);
    *(s16 *)(work + 0x44) = 0;
    *(s16 *)(work + 0x46) = 0;
    *(s16 *)(work + 0x48) = 0;
    part = func_80031618();
    if (part != NULL) {
        part[0] = 1;
        part[2] = 0x15;
        part[3] = 0;
        part[0xC] = work[1];
        part[6] |= 0x20;
        part[0xD] = 0;
    }
    part = func_80031618();
    if (part != NULL) {
        part[0] = 1;
        part[2] = 0x15;
        part[3] = 1;
        part[0xC] = work[1];
        part[6] |= 0x20;
    }
    work[8]++;
}

extern s16 D_800BBCF8[];

/* Bobs in place, then rises and turns as the scene timer advances. */
void func_80103FF4(u8 *work, u16 *bob) {
    u8 *scene = Scene_work;

    switch (work[9]) {
    case 0:
        *(s16 *)(work + 0x16) = bob[1] + ((D_800BBCF8[bob[0] & 0x3F] * 5) >> 12);
        bob[0]++;
        *(s32 *)(work + 0x20) = *(s16 *)(work + 0x16) << 16;
        break;
    case 1:
        work[0xC] = 1;
        *(s16 *)(work + 0x16) = bob[1];
        *(s32 *)(work + 0x20) = *(s16 *)(work + 0x16) << 16;
        work[9]++;
    case 2:
        if (*(s16 *)(work + 0x44) < 0x190) {
            *(s16 *)(work + 0x44) += 8;
        }
        if ((u32)(*(s32 *)(scene + 0x10) - 0x14) < 0x64) {
            *(u16 *)(work + 0x56) += 8;
        } else if (*(s32 *)(scene + 0x10) == 0x78) {
            work[9]++;
        }
        break;
    case 3:
        if (*(s16 *)(work + 0x44) < 0x300) {
            *(s16 *)(work + 0x44) += 0x10;
        }
        break;
    }
    func_8002FEA4((NpcActor *)work, *(s16 *)(work + 0x44), 0, 0);
    func_80030150(work + 0x1C, work + 0x14);
}

extern void (*D_8010DBE8[])(void *, void *);
void RotMatrixYXZ(void *, void *);
void ScaleMatrix(void *, s32 *);
void func_8010494C(void *, void *);

/* Saves the pose, runs the routine and builds the scaled rotation matrix. */
void func_80104184(UpdateActor *actor) {
    ActorFixed scale = D_801000F0;
    u8 *work;
    u8 *matrix;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    work = (u8 *)actor + 0xCC;
    D_8010DBE8[actor->routine](actor, work);
    matrix = (u8 *)actor + 0x8C;
    RotMatrixYXZ((u8 *)actor + 0x54, matrix);
    ScaleMatrix(matrix, (s32 *)&scale);
    *(ActorVector *)((u8 *)actor + 0xAC) = actor->pos;
    func_80051B68(actor, 1, -1, 0);
    func_8010494C(actor, work);
    *(s32 *)((u8 *)actor + 0xBC) = 0;
    *(s32 *)((u8 *)actor + 0xC4) = 0;
}

#include "stage_w4_spawn_fx.h"
s32 func_80108468();
void func_80104800(u8 *, u8 *);
extern u8 D_8010D7D0[];
extern u8 D_8010DA34[];

/* Sets up the actor's work area and spawns its two helpers. */
void func_801042D0(u8 *actor, u8 *work) {
    SpawnFx *fx;
    u8 *points[2];

    actor[0] |= 6;
    func_8002F9C4((s32)actor, 0);
    *(s16 *)(actor + 0x44) = 0x100;
    *(s32 *)(actor + 0xB4) = 0x808080;
    *(s32 *)(actor + 0x10) = 0;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x48) = 0;
    *(s32 *)(work + 0x10) = *(s16 *)(actor + 0x44) << 16;
    *(s32 *)(work + 0x14) = *(s16 *)(actor + 0x48) << 16;
    *(s32 *)(work + 0x20) = *(s16 *)(actor + 0x56) << 16;
    if (actor[3] == 1) {
        *(u8 **)(work + 0x2C) = D_8010D7D0;
    } else {
        *(u8 **)(work + 0x2C) = D_8010DA34;
    }
    func_80104800(actor, work);
    *(s32 *)(actor + 0xBC) = 0;
    *(s32 *)(actor + 0xC0) = 0;
    *(s32 *)(actor + 0xC4) = 0;
    *(s32 *)(actor + 0xC8) = 0;
    fx = (SpawnFx *)func_80031618();
    if (fx != 0) {
        fx->active = 1;
        fx->type = 0x15;
        fx->param = 0;
        fx->owner = actor[1];
        fx->flags |= 0x20;
        fx->slot = 0;
    }
    fx = (SpawnFx *)func_80031618();
    if (fx != 0) {
        fx->active = 1;
        fx->type = 0x15;
        fx->param = 1;
        fx->owner = actor[1];
        fx->flags |= 0x20;
    }
    points[0] = points[1] = actor + 0x14;
    *(s32 *)(work + 0x28) = func_80108468(actor, 2, actor + 0x14);
    actor[9] = 0;
    actor[8]++;
}

extern u8 D_800B51CC[];
extern s16 D_800C1B6C;
extern s16 D_800C1B6E;
extern u16 D_800C1C84;
void Swing_Camera2();
void func_8002FEA4(NpcActor *, s16, s16, s16);
void func_80030150();
s32 func_80030374();
extern s16 D_8010DC00[];

typedef struct { s16 x, y, z, pad; } Vec16_80104444;
typedef struct { s32 x, y, z, pad; } Vec32_80104444;

typedef struct {
    s16 jump, x, z, angle;
    u16 time;
    s16 next;
} Step_80104444;

typedef struct {
    Vec32_80104444 fixed;
    Vec16_80104444 prevPos;
    Vec32_80104444 prevFixed;
} Place_80104444;

typedef struct {
    u8 pad0[0xC];
    u8 flags;
} Owner_80104444;

typedef struct {
    u8 pad0[4];
    s16 timer;
    s16 nextX, nextZ, nextAngle, link;
    u8 padE[2];
    s32 speedX, speedZ, accelX, accelZ;
    s32 angle, turn;
    Owner_80104444 *owner;
    Step_80104444 *step;
} Move_80104444;

typedef struct {
    u8 pad0[9];
    u8 routine;
    u8 padA[0xA];
    Vec16_80104444 pos;
    Vec32_80104444 fixed;
    Vec16_80104444 prevPos;
    Vec32_80104444 prevFixed;
    s16 forward, up, side, pad4A;
    u8 pad4C[8];
    Vec16_80104444 rot;
    u8 pad5C[0xBC - 0x5C];
    s32 hitA;
    u8 padC0[4];
    s32 hitB;
} Actor_80104444;

#define actor ((Actor_80104444 *)arg0)
#define move ((Move_80104444 *)arg1)
#define place ((Place_80104444 *)&D_800B51CC)
/* Drives along a list of steps. A step with a jump moves the actor and the
   player together by the same distance. Hits on either side shake the camera
   and take life from the player's side; at half life the owner is told. */
void func_80104444(void *arg0, void *arg1) {
    extern Step_80104444 D_8010DB90[];
    s32 damageA = 0;
    s32 damageB = 0;
    s32 dx;
    s32 dz;
    s16 link;
    Vec32_80104444 *fixed;
    Vec32_80104444 *prevFixed;

    if (--move->timer <= 0) {
        if (move->timer == 0) {
            move->speedX = move->nextX << 16;
            move->speedZ = move->nextZ << 16;
            move->angle = move->nextAngle << 16;
            link = move->link;
            if (link < 0) {
                if (link != -1) {
                    move->step = &D_8010DB90[link & 0x7F];
                }
            } else {
                move->step++;
            }
        }
        if (move->step->jump != 0) {
            dx = (move->step->x - actor->pos.x) << 16;
            dz = (move->step->z - actor->pos.z) << 16;
            actor->fixed.x += dx;
            actor->fixed.z += dz;
            actor->prevFixed.x += dx;
            actor->prevFixed.z += dz;
            ((void (*)(void *, void *))func_80030150)(&actor->fixed, &actor->pos);
            ((void (*)(void *, void *))func_80030150)(&actor->prevFixed, &actor->prevPos);
            fixed = &place->fixed;
            fixed->x += dx;
            fixed->z += dz;
            prevFixed = &place->prevFixed;
            prevFixed->x += dx;
            prevFixed->z += dz;
            ((void (*)(void *, void *))func_80030150)(fixed, (u8 *)fixed - 8);
            ((void (*)(void *, void *))func_80030150)(prevFixed, &place->prevPos);
            move->step++;
        }
        ((void (*)(void *, void *))func_80104800)(actor, move);
    }
    move->speedX += move->accelX;
    actor->forward = move->speedX >> 16;
    move->speedZ += move->accelZ;
    actor->side = move->speedZ >> 16;
    move->angle += move->turn;
    actor->rot.y = move->angle >> 16;
    ((void (*)(void *, s32, s32, s32))func_8002FEA4)(actor, actor->forward, 0, actor->side);
    if (actor->routine == 0 && ((u32 (*)(void *, void *))func_80030374)(&actor->pos, (void *)&D_8010DC00) < 0x40) {
        move->step = D_8010DB90;
        if (move->step->jump != 0) {
            move->timer = D_8010DB90[0].time;
        } else {
            ((void (*)(void *, void *))func_80104800)(actor, move);
        }
        actor->routine++;
    }
    if ((actor->hitA & 0xFFFFFF) && (actor->hitA & 0x1C000000)) {
        damageA = actor->hitA & 0xFFFFFF;
    }
    if ((actor->hitB & 0xFFFFFF) && (actor->hitB & 0x1C000000)) {
        damageB = actor->hitB & 0xFFFFFF;
    }
    if (damageA < damageB) {
        damageA = damageB;
    }
    if (damageA != 0 && *(u16 *)&D_800C1C84 == 0) {
        ((void (*)(s32, s32, s32, void *))Swing_Camera2)(0x1E, 0x400, 0x2800, &actor->pos);
        *(s16 *)&D_800C1B6C -= damageA;
        if (*(s16 *)&D_800C1B6C < 0) {
            *(s16 *)&D_800C1B6C = 0;
        }
        if (*(s16 *)&D_800C1B6C <= *(s16 *)&D_800C1B6E / 2) {
            move->owner->flags |= 1;
        }
    }
}
#undef actor
#undef move
#undef place

/* Work out the per-frame steps toward the next key pose. */
void func_80104800(u8 *actor, u8 *move) {
    s16 *key = *(s16 **)(move + 0x2C);
    s32 turn;

    *(s16 *)(move + 4) = key[4];
    *(s16 *)(move + 6) = key[1];
    *(s16 *)(move + 8) = key[2];
    *(s16 *)(move + 0xA) = key[3];
    *(s16 *)(move + 0xC) = key[5];
    *(s32 *)(move + 0x18) = ((*(s16 *)(move + 6) - *(s16 *)(actor + 0x44)) << 16) / *(s16 *)(move + 4);
    *(s32 *)(move + 0x1C) = ((*(s16 *)(move + 8) - *(s16 *)(actor + 0x48)) << 16) / *(s16 *)(move + 4);
    turn = (*(s16 *)(move + 0xA) - *(s16 *)(actor + 0x56)) & 0xFFF;
    if (turn > 0x800) {
        turn -= 0x1000;
    }
    if (turn < -0x800) {
        turn = 0x1000 - turn;
    }
    *(s32 *)(move + 0x24) = (turn << 16) / *(s16 *)(move + 4);
}

/* Draws the two shadows under the carried object. */
void func_8010494C(void *actor, void *part) {
    typedef struct { s16 x, y, z, pad; } SVec8011250C;
    u8 *work = actor;
    u8 *data = part;

    if (work[0] & 1) {
        *(SVec8011250C *)(data + 0x38) = *(SVec8011250C *)(work + 0x14);
        *(SVec8011250C *)(data + 0x30) = *(SVec8011250C *)(data + 0x38);
        *(u16 *)(data + 0x3A) -= 0x280;
        func_800341BC(data + 0x30, 0x100, 0, 0, work[1], (s32 *)(work + 0xBC), 0x2000000, 0, 0);
        func_800341BC(data + 0x38, 0x60, 0, 0, work[1], (s32 *)(work + 0xC4), 0x2000000, 0, 0);
    }
}

#include "stage_w5_vec.h"
extern void (*D_8010DBF0[])(u8 *, u16 *);

/* Bobs the actor on a sine wave, rebuilds its matrix and draws it. */
void func_80104A48(u8 *actor, u16 *bob) {
    ActorFixed scale = D_801000F0;

    *(W5Vec16 *)(actor + 0x2C) = *(W5Vec16 *)(actor + 0x14);
    *(W5Vec32 *)(actor + 0x34) = *(W5Vec32 *)(actor + 0x1C);
    *(W5Vec16 *)(actor + 0x5C) = *(W5Vec16 *)(actor + 0x54);
    D_8010DBF0[actor[8]](actor, bob);
    *(u16 *)(actor + 0x16) = bob[1] + ((D_800BBCF8[bob[0] & 0x3F] * 5) >> 12);
    bob[0]++;
    *(s32 *)(actor + 0x1C) = *(s16 *)(actor + 0x14) << 16;
    *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
    *(s32 *)(actor + 0x24) = *(s16 *)(actor + 0x18) << 16;
    RotMatrixYXZ(actor + 0x54, actor + 0x8C);
    ScaleMatrix(actor + 0x8C, (s32 *)&scale);
    *(W5Vec16 *)(actor + 0xAC) = *(W5Vec16 *)(actor + 0x14);
    func_80051B68((UpdateActor *)actor, 1, -1, 0);
}

extern s8 D_800C1B60;
void func_8002F9EC(u8 *, s32);
extern u8 D_8010DC08[];

/* Sets up the actor and its float height, choosing the palette by area. */
void func_80104BE0(u8 *actor, u16 *bob) {
    actor[0] |= 6;
    if (D_800C1B60 == 0xD) {
        func_8002F9EC(actor, 0);
    } else {
        func_8002F9C4((s32)actor, 0);
    }
    *(s32 *)(actor + 0xB4) = 0x808080;
    *(u8 **)(actor + 0x10) = D_8010DC08;
    actor[0xC] = 0;
    actor[0xE] = 1;
    bob[0] = 0;
    bob[1] = *(u16 *)(actor + 0x16);
    *(s16 *)(actor + 0x44) = 0;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x48) = 0;
    actor[9] = 0;
    actor[8]++;
}

RODATA_FILE(01);
RODATA_WORDS(D_801000F0, "0x00000200, 0x00000200, 0x00000200, 0x00000000");
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80104C9C);
typedef struct { s16 x, y, z, pad; } SaveVec16;
typedef struct { s32 x, y, z, pad; } SaveVec32;
extern void (*D_8010DBF8[])(u8 *, s32);

/* Saves the previous transform, runs the state and rebuilds the matrix. */
void func_80104F40(u8 *actor, s32 arg1) {
    ActorFixed scale = D_801000F0;

    *(SaveVec16 *)(actor + 0x2C) = *(SaveVec16 *)(actor + 0x14);
    *(SaveVec32 *)(actor + 0x34) = *(SaveVec32 *)(actor + 0x1C);
    *(SaveVec16 *)(actor + 0x5C) = *(SaveVec16 *)(actor + 0x54);
    D_8010DBF8[actor[8]](actor, arg1);
    RotMatrixYXZ(actor + 0x54, actor + 0x8C);
    ScaleMatrix(actor + 0x8C, (s32 *)&scale);
    *(SaveVec16 *)(actor + 0xAC) = *(SaveVec16 *)(actor + 0x14);
}

/* Bobs the actor up and down, or holds it, and updates its fixed position. */
void func_80105058(u8 *actor, u16 *bob) {
    if (*(s8 *)(actor + 0xC) == 0) {
        *(u16 *)(actor + 0x16) = bob[1] + (D_800BBCF8[bob[0] & 0x3F] * 5 >> 12);
        bob[0]++;
    } else {
        *(u16 *)(actor + 0x16) = bob[1];
    }
    *(s32 *)(actor + 0x1C) = *(s16 *)(actor + 0x14) << 16;
    *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
    *(s32 *)(actor + 0x24) = *(s16 *)(actor + 0x18) << 16;
}

#include "stage_orbit_1050e8.h"
extern Scale1050E8 D_80100118;
extern s32 rcos(s32);
extern s32 rsin(s32);

/* Circles the actor around the point where it started. */
void func_801050E8(u8 *actor) {
    Scale1050E8 scale = D_80100118;
    Orbit1050E8 *orbit = (Orbit1050E8 *)(actor + 0xCC);

    if (actor[8] == 0) {
        orbit->angle = 0x800;
        *(s16 *)(actor + 0x54) = 0;
        *(s16 *)(actor + 0x58) = 0;
        actor[0] |= 6;
        orbit->x = *(s16 *)(actor + 0x14);
        orbit->y = *(s16 *)(actor + 0x16);
        orbit->z = *(s16 *)(actor + 0x18);
        orbit->radius = *(s8 *)(actor + 0xD) * 10;
        if (*(s8 *)(actor + 0xF) == 0) {
            *(s16 *)(actor + 0x56) = 0x400;
            orbit->speed = *(s8 *)(actor + 0xE);
        } else {
            *(s16 *)(actor + 0x56) = 0xC00;
            orbit->speed = -*(s8 *)(actor + 0xE);
        }
        *(s16 *)(actor + 0x14) = orbit->x + (orbit->radius * rsin(0x800) >> 12);
        *(s16 *)(actor + 0x18) = orbit->z + (orbit->radius * rcos(0x800) >> 12);
        *(ActorVector *)(actor + 0xAC) = *(ActorVector *)(actor + 0x14);
        if (*(s8 *)(actor + 0xC) == 0) {
            func_8002F9C4((s32)actor, 0);
        } else {
            func_8002F9EC(actor, 0);
        }
        *(s32 *)(actor + 0xB4) = 0x808080;
        actor[8]++;
    } else {
        *(ActorVector *)(actor + 0x2C) = *(ActorVector *)(actor + 0x14);
        *(ActorFixed *)(actor + 0x34) = *(ActorFixed *)(actor + 0x1C);
        *(ActorVector *)(actor + 0x5C) = *(ActorVector *)(actor + 0x54);
        orbit->angle = (orbit->angle + orbit->speed) & 0xFFF;
        *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + orbit->speed) & 0xFFF;
        *(s16 *)(actor + 0x14) = orbit->x + (orbit->radius * rsin((s16)orbit->angle) >> 12);
        *(s16 *)(actor + 0x18) = orbit->z + (orbit->radius * rcos((s16)orbit->angle) >> 12);
    }
    ((ActorFixed *)(actor + 0x1C))->x = *(s16 *)(actor + 0x14) << 16;
    ((ActorFixed *)(actor + 0x1C))->y = *(s16 *)(actor + 0x16) << 16;
    ((ActorFixed *)(actor + 0x1C))->z = *(s16 *)(actor + 0x18) << 16;
    RotMatrixYXZ(actor + 0x54, actor + 0x8C);
    ScaleMatrix(actor + 0x8C, (s32 *)&scale);
    *(ActorVector *)(actor + 0xAC) = *(ActorVector *)(actor + 0x14);
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801053C4);

void func_801053CC(u8 *work) {
    D_8010E1E4[work[0x8]](work);
}

extern u8 D_8010E1D8[];
void func_8002F9C4(s32, s32);
void func_801055C8(UpdateActor *);

/* Sets up a new townsperson: settings for its kind, home position and angle,
 * activity range and first routine, then runs one update. */
void func_80105408(SpawnActor *actor) {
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
    actor->table = D_8010E1D8;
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
    func_801055C8((UpdateActor *)actor);
}

extern ActorParams D_8010DC88[];
s32 func_80107D34(struct ACTOR_WORK *, s16, s32);
void func_80107B8C(UpdateActor *);
extern void (*D_8010E1F0[])(UpdateActor *);

void func_801055C8(UpdateActor *actor) {
    ActorParams *params = &D_8010DC88[actor->kind];
    UpdateState *state = &actor->state;

    if (!(func_80107D34((struct ACTOR_WORK *)actor, 0, state->range) & 0xFF)) {
        return;
    }
    saveActorPose(actor);
    if (state->flags & 2) {
        func_80107B8C(actor);
    }
    D_8010E1F0[actor->step](actor);

    finishActorUpdate(actor, state, params);
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80105784);

void func_801057A4(u8 *work) {
    D_8010E214[work[0xa]](work);
}

extern u8 D_8010E224[][16];

s32 func_80107C94(u8 kind);
s32 rand(void);

/* Starts the idle action and picks a random wait from the actor's table row. */
void func_801057E0(StageNpc *npc) {
    u8 *waits = D_8010E224[npc->param0 & 3];

    npc->action = func_80107C94(npc->kind);
    npc->timer = waits[rand() & 0xF];
    npc->step++;
}

s32 func_80107BF4(u8 kind);

/* When the wait ends, starts the next action and sets how long it lasts. */
void func_80105850(StageNpc *npc) {
    if (--npc->timer == 0) {
        if (npc->kind == 0x49) {
            npc->timer = 120;
        } else {
            npc->timer = 1;
        }
        npc->action = func_80107BF4(npc->kind);
        npc->step++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801058C4(void *arg0) {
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

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010592C);

void func_80105948(u8 *work) {
    D_8010E264[work[0xa]](work);
}

s32 func_80107CE4(void *, s32);

/* Resets the route counters and sets the walking speed. */
void func_80105984(StageNpc *npc) {
    npc->x35C = 0;
    npc->x366 = npc->param0 * 8;
    npc->x35E = npc->x366;
    npc->speedX = func_80107CE4(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->step++;
}

extern u8 D_8010E290[], D_8010E2D0[], D_8010E2F0[];
s32 func_80107CA4(u8 kind);

/* Picks a patrolling actor's next move at random: walk, stand, or turn round.
 * The options select one of four tables of choices. */
void func_801059DC(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *delays = D_8010E2D0;
    u8 *choices = D_8010E290 + (actor->options & 0x30);
    u8 choice = choices[rand() & 0xF];

    switch (choice) {
    case 0:
        actor->action = func_80107CA4(actor->kind);
        actor->speed = func_80107CE4(actor, 1);
        break;
    case 1:
        delays += 0x10;
        actor->action = func_80107C94(actor->kind);
        break;
    default:
        if (state->lane == state->limit) {
            choice = 0xFF;
        } else {
            actor->action = func_80107CA4(actor->kind);
            if (state->returning != 0) {
                actor->targetAngle = state->homeAngle;
            } else {
                actor->targetAngle = (state->homeAngle + 0x800) & 0xFFF;
            }
            delays = D_8010E2F0;
        }
        break;
    }
    state->timer = delays[rand() & 0xF];
    if (choice != 0xFF) {
        actor->phase += choice + 1;
    }
}

/* Patrol update: count down, turn around or pick the next action. */
void func_80105B40(NpcActor *actor) {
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
    } else if (func_80107D34((void *) actor, 0x40, 0x64) & 0xFF) {
        actor->action = func_80107C94(actor->kind);
        actor->state.patrol.timer = 0x3C;
        actor->phase = 9;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80105C24);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80105C4C);

s16 func_80031D5C(s16 target, s16 current, s16 step);

/* Turns towards the target angle, then waits 20 frames in the idle action. */
void func_80105CC8(StageNpc *npc) {
    s16 turn = func_80031D5C(npc->targetAngle, npc->angle, 0x40);

    if (turn == 0) {
        npc->timer = 20;
        npc->action = func_80107C94(npc->kind);
        npc->step++;
    }
    npc->angle = (npc->angle + turn) & 0xFFF;
}

/* When the wait ends, starts the next action with a 70 frame timer. */
void func_80105D44(StageNpc *npc) {
    if (--npc->timer == 0) {
        npc->action = func_80107BF4(npc->kind);
        npc->timer = 70;
        npc->step++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80105DA8(void *arg0) {
    u16 temp_v0;
    u8 temp_a0;
    u8 temp_a0_2;
    void *temp_s1;

    temp_s1 = arg0 + 0x348;
    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        temp_a0 = M2C_FIELD(arg0, u8 *, 2);
        if (temp_a0 != 0x49) {
            M2C_FIELD(arg0, s8 *, 0xAC) = func_80107C94(temp_a0);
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
            M2C_FIELD(arg0, s8 *, 0xAC) = func_80107CA4(temp_a0_2);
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

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80105E90);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80105F4C(struct ACTOR_WORK *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x350) - 1;
    M2C_FIELD(arg0, u16 *, 0x350) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        if (func_80107D34(arg0, 0x40, 0x64) & 0xFF) {
            if (M2C_FIELD(arg0, s16 *, 0x35E) >= (M2C_FIELD(arg0, s16 *, 0x366) - 5)) {
                M2C_FIELD(arg0, u16 *, 0x350) = 0x3CU;
                return;
            }
            M2C_FIELD(arg0, s8 *, 0xAC) = func_80107CA4(M2C_FIELD(arg0, u8 *, 2));
            M2C_FIELD(arg0, s8 *, 0xA) = 4;
            M2C_FIELD(arg0, s16 *, 0x64) = (s16) ((M2C_FIELD(arg0, u16 *, 0x56) + 0x800) & 0xFFF);
            return;
        }
        M2C_FIELD(arg0, s8 *, 0xA) = 1;
    }
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

/* When the animation ends, starts the turning action and moves to step 8. */
void func_80105FF0(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->step = 8;
        npc->action = func_80107CA4(npc->kind);
    }
}

void func_80106034(u8 *work) {
    D_8010E300[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80106070);

extern u8 D_8010E31C[], D_8010E32C[];

/* Picks a patrolling actor's next move at random: walk on, stand, or look behind.
 * D_8010E32C holds sixteen delays for each. */
void func_801060A4(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *delays = D_8010E32C;

    switch (D_8010E31C[rand() & 0xF]) {
    case 0:
        if (state->lane == 0) {
            actor->phase += 1;
        } else {
            actor->phase += 2;
        }
        if (actor->options & 8) {
            actor->speed = func_80107CE4(actor, 2);
            actor->action = 2;
        } else {
            actor->speed = func_80107CE4(actor, 1);
            actor->action = func_80107CA4(actor->kind);
        }
        delays = D_8010E32C;
        break;
    case 1:
        actor->action = func_80107C94(actor->kind);
        delays += 0x10;
        actor->phase += 3;
        break;
    case 2:
        actor->action = func_80107CA4(actor->kind);
        delays += 0x20;
        state->laneAngle = (actor->rot.y + 0x800) & 0xFFF;
        actor->phase += 4;
        break;
    }
    state->timer = delays[rand() & 0xF];
}

void func_8002FEA4(NpcActor *, s16, s16, s16);

/* Walks one step of a patrol. The position is reset at either end of the line so
 * that errors do not build up. */
void func_80106210(NpcActor *actor) {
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
    } else if ((u8)func_80107D34((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
        actor->action = func_80107C94(actor->kind);
        state->timer = 60;
        actor->phase = 6;
    }
}

/* Turn toward the target angle and walk, or flip direction when aligned. */
void func_801063E4(u8 *work) {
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
        if ((u8)func_80107D34((void *)work, 0x40, 0x64)) {
            work[0xAC] = func_80107C94(work[2]);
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

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80106514);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010653C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801065E4(struct ACTOR_WORK *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x350) - 1;
    M2C_FIELD(arg0, u16 *, 0x350) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        if (func_80107D34(arg0, 0x40, 0x64) & 0xFF) {
            M2C_FIELD(arg0, s8 *, 0xAC) = func_80107CA4(M2C_FIELD(arg0, u8 *, 2));
            M2C_FIELD(arg0, u16 *, 0x350) = 0x64U;
            M2C_FIELD(arg0, s8 *, 0xA) = 5;
            M2C_FIELD(arg0, s16 *, 0x364) = (s16) ((M2C_FIELD(arg0, u16 *, 0x56) + 0x800) & 0xFFF);
            return;
        }
        M2C_FIELD(arg0, s8 *, 0xA) = 1;
    }
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

void func_80106670(u8 *work) {
    D_8010E35C[work[0xa]](work);
}

/* Sets the walking speed and reads the route limits from the parameters. */
void func_801066AC(StageNpc *npc) {
    npc->speedX = func_80107CE4(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->x35C = npc->param0 * 16;
    npc->x35E = npc->param1 * 16;
    npc->step++;
}

extern u8 D_8010E378[], D_8010E388[], D_8010E398[], D_8010E3A8[], D_8010E3B8[];

/* Picks the next thing a wandering actor does (walk on, stand, run home or turn)
 * from random tables, and how long it lasts. */
void func_80106708(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;
    u8 *choices;
    u8 *runChances;
    u8 *delays;
    u8 choice;
    u16 x;
    u16 z;

    if (actor->kind == 0x2A) {
        choices = D_8010E388;
        runChances = D_8010E3A8;
        delays = D_8010E3B8;
    } else {
        choices = D_8010E378;
        runChances = D_8010E398;
        delays = D_8010E3B8;
    }
    choice = choices[rand() & 0xF];
    switch (choice) {
    case 0:
        if ((actor->options & 8) || runChances[rand() & 0xF]) {
            actor->action = 2;
            actor->speed = func_80107CE4(actor, 2);
        } else {
            actor->action = func_80107CA4(actor->kind);
            actor->speed = func_80107CE4(actor, 1);
        }
        break;
    case 1:
        actor->action = func_80107C94(actor->kind);
        break;
    case 2:
        x = actor->pos.x - state->home.x + (state->width >> 1);
        z = actor->pos.z - state->home.z + (state->depth >> 1);
        if (x < state->width && z < state->depth) {
            actor->speed = func_80107CE4(actor, 1);
            actor->action = 2;
        } else {
            choice = 0xFF;
        }
        break;
    default:
        actor->targetAngle = rand() & 0xFFF;
        actor->action = func_80107CA4(actor->kind);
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
void func_80106930(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;

    if ((u8)func_80107D34((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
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

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80106AD0);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80106AF8(struct ACTOR_WORK *arg0) {
    u16 temp_v0_2;
    u8 temp_v0;

    if (func_80107D34(arg0, 0x40, 0x64) & 0xFF) {
        temp_v0 = M2C_FIELD(arg0, u8 *, 0xA);
        M2C_FIELD(arg0, u8 *, 0xA) = 6U;
        M2C_FIELD(arg0, s16 *, 0x360) = (s16) temp_v0;
        M2C_FIELD(arg0, s16 *, 0x362) = (s16) M2C_FIELD(arg0, u8 *, 0xAC);
        M2C_FIELD(arg0, u8 *, 0xAC) = func_80107C94(M2C_FIELD(arg0, u8 *, 2));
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

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80106BA0);

/* Prepares a half turn, after which step 1 follows. */
void func_80106C04(StageNpc *npc) {
    npc->targetAngle = (npc->angle + 0x800) & 0xFFF;
    npc->action = func_80107CA4(npc->kind);
    npc->x366 = 1;
    npc->step = 5;
}

void func_80106C54(u8 *work) {
    D_8010E3C8[work[0x34b]](work);
}

s32 func_80063BC8(void *, s32, s32, s32);

/* Starts a conversation: remembers the pose to return to and sets the turn rate
 * to an eighth of the angle to the player. */
void func_80106C90(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = func_80107C94(actor->kind);
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

extern s8 D_800987B0[];
extern u8 Moji_flag[8];
/* Turns the actor toward the player and switches motion once the message flag allows. */
void func_80106D7C(u8 *actor) {
    u8 *st = actor + 0x348;
    u8 *pl = (u8 *)&Player_work;

    if (!(actor[0xD] & 0x40)) {
        ((struct { s16 v; } *)(actor + 0x56))->v = (*(u16 *)(actor + 0x56) + func_80031BEC(actor + 0x14, pl + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x34E))) & 0xFFF;
        if (*(s32 *)Moji_flag & 0x200000) {
            actor[0xAC] = func_80107BF4(actor[2]);
            st[3] = st[3] + 1;
        }
    }
    if (D_800987B0[0] == 0) {
        st[3] = 3;
        *(u16 *)st &= 0xFFFB;
        actor[0xAC] = func_80107C94(actor[2]);
    }
}

extern M2C_UNK D_800B51C4;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80106E50(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(arg0, s16 *, 0x56) + func_80031BEC(arg0 + 0x14, &D_800B51C4, M2C_FIELD(arg0, s16 *, 0x56), M2C_FIELD(arg0, s16 *, 0x34E))) & 0xFFF);
    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        M2C_FIELD(arg0, s8 *, 0xAC) = func_80107C94(M2C_FIELD(arg0, u8 *, 2));
        M2C_FIELD(arg0, u8 *, 0x34B) = (u8) (M2C_FIELD(arg0, u8 *, 0x34B) - 1);
    }
    if (*D_800987B0 == 0) {
        M2C_FIELD(arg0, u8 *, 0x34B) = 3U;
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) & 0xFFFB);
        M2C_FIELD(arg0, s8 *, 0xAC) = func_80107C94(M2C_FIELD(arg0, u8 *, 2));
    }
}

typedef struct {
    u8 pad0[0xA];
    u8 phase;
    u8 padB[0x34A - 0xB];
    u8 savedAction;
} Actor_801096AC;

/* Tells whether the saved action is at a step that counts as busy: steps
   4, 5 and 8 of action 1, or steps 4 and 5 of action 3. */
u8 func_80106EF4(NpcActor *arg) {
    Actor_801096AC *actor = (void *)arg;

    switch (actor->savedAction) {
    case 1:
        switch (actor->phase) {
        case 4:
        case 5:
        case 8:
            return 1;
        }
        break;
    case 3:
        switch (actor->phase) {
        case 4:
        case 5:
            return 1;
        }
        break;
    }
    return 0;
}

u8 func_80106EF4(NpcActor *actor);

/* Turns back to the angle held before the conversation, then resumes the old
 * action and routine. */
void func_80106F78(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = func_80031D5C(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || func_80106EF4(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

void func_8010703C(u8 *work) {
    D_8010E3D8[work[0x34b]](work);
}

/* Starts a conversation: remembers the pose to return to and sets the turn rate
 * to an eighth of the angle to the player. */
void func_80107078(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = func_80107C94(actor->kind);
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

/* Turns the actor toward the player and switches motion once the message flag allows. */
void func_80107164(u8 *actor) {
    u8 *st = actor + 0x348;
    u8 *pl = (u8 *)&Player_work;

    if (!(actor[0xD] & 0x40)) {
        ((struct { s16 v; } *)(actor + 0x56))->v = (*(u16 *)(actor + 0x56) + func_80031BEC(actor + 0x14, pl + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x34E))) & 0xFFF;
        if (*(s32 *)Moji_flag & 0x200000) {
            actor[0xAC] = func_80107BF4(actor[2]);
            st[3] = st[3] + 1;
        }
    }
    if (D_800987B0[0] == 0) {
        st[3] = 3;
        *(u16 *)st &= 0xFFFB;
        actor[0xAC] = func_80107C94(actor[2]);
    }
}

/* Turns back to the angle held before the conversation, then resumes the old
 * action and routine. */
void func_80107238(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = func_80031D5C(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || func_80106EF4(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

void func_801072FC(u8 *work) {
    D_8010E3E4[work[0x34b]](work);
}

/* Starts a conversation. If the player is not in front, the actor takes a turning
 * step first and uses its second voice line. */
void func_80107338(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;
    u8 voice;

    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    if ((u8)func_80107D34((struct ACTOR_WORK *)actor, 0xFA, 0xC8)) {
        actor->action = func_80107C94(actor->kind);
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
void func_8010748C(StageNpc *npc) {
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
void func_801074DC(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->action = func_80107C94(npc->kind);
        npc->action = npc->talk.arrivalAction;
        npc->talk.flags |= 2;
        npc->routine = npc->nextRoutine & 7;
    }
}

void func_80107540(u8 *work) {
    D_8010E3FC[work[0x34b]](work);
}

extern s32 D_800A396C;
s32 func_80031198(ActorVector *, ActorVector *);
void func_80039FAC(ActorFixed *, s32, s32, s32);

/* Starts a conversation with the player held still and the camera aimed at the
 * speaker. */
void func_8010757C(NpcActor *actor) {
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
    actor->action = func_80107C94(actor->kind);
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    state->step++;
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_801076DC);
extern M2C_UNK D_800B51C4;
extern s8 Game_work;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80107764(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(arg0, s16 *, 0x56) + func_80031BEC(arg0 + 0x14, &D_800B51C4, M2C_FIELD(arg0, s16 *, 0x56), M2C_FIELD(arg0, s16 *, 0x34E))) & 0xFFF);
    if (*D_800987B0 == 0) {
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) & 0xFFFB);
        M2C_FIELD(arg0, u8 *, 0x34B) = (u8) (M2C_FIELD(arg0, u8 *, 0x34B) + 2);
        M2C_FIELD(arg0, s8 *, 0xAC) = func_80107C94(M2C_FIELD(arg0, u8 *, 2));
        func_80039E18();
        return;
    }
    if (Game_work == 6) {
        M2C_FIELD(arg0, u8 *, 0x34B) = (u8) (M2C_FIELD(arg0, u8 *, 0x34B) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010781C);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80107874);

void func_80107948(u8 *work) {
    D_8010E410[work[0x34b]](work);
}

/* Start turning toward the player. */
void func_80107984(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    u8 old = actor->action;

    actor->action = 8;
    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = old;
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &D_800B51C4, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80107A6C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80107AEC(void *arg0) {
    s16 temp_s1;

    temp_s1 = func_80031D5C(M2C_FIELD(arg0, s16 *, 0x34C), M2C_FIELD(arg0, s16 *, 0x56), M2C_FIELD(arg0, s16 *, 0x34E));
    if ((M2C_FIELD(arg0, s8 *, 0xA7) < 0) && ((temp_s1 << 0x10) == 0)) {
        M2C_FIELD(arg0, u8 *, 0xAC) = func_80107C94(M2C_FIELD(arg0, u8 *, 2));
        M2C_FIELD(arg0, u8 *, 0xAC) = (u8) M2C_FIELD(arg0, u8 *, 0x34A);
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) | 2);
        M2C_FIELD(arg0, s8 *, 9) = (s8) (M2C_FIELD(arg0, u8 *, 0xD) & 7);
    }
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(arg0, s16 *, 0x56) + temp_s1) & 0xFFF);
}

extern s32 D_800B5334;

/* If this actor is the current talk partner, pick its reply state by kind. */
void func_80107B8C(UpdateActor *actor) {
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
s32 func_80107BF4(u8 kind) {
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

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80107C94);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80107CA4);
extern u8 D_8010E168[];
/* Pick a height or size value for this actor kind. */
s32 func_80107CE4(void *arg, s32 mode) {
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
    return D_8010E168[actor->kind];
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80107D34);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80107DDC);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80107EF8);
RODATA_WORDS(D_80100118, "0x00000200, 0x00000200, 0x00000200, 0x00000000");
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80108040);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80108468);
#include "stage_trail_work.h"
u8 *func_80031418(void);
/* Spawn a trail effect of the given style. */
u8 *func_801085AC(u8 *owner, u8 style, s32 data) {
    u8 *effect;
    TrailWork *trail;
    u8 i;
    u8 j;

    effect = func_80031418();
    if (effect == NULL) {
        return NULL;
    }
    trail = (TrailWork *) (effect + 0x88);
    effect[0] = 1;
    effect[2] = 0x12;
    effect[4] = 0;
    effect[3] = style;
    *(s32 *) (effect + 0xC) = 0;
    switch ((s8) style) {
    case 0:
        effect[0x88] = 0;
        effect[0x8B] = 3;
        effect[0x93] = 1;
        *(s32 *) (effect + 0x98) = 0x2E808080;
        break;
    case 1:
        effect[0x88] = 1;
        effect[0x8B] = 6;
        effect[0x93] = 1;
        *(s32 *) (effect + 0x98) = 0x2E404040;
        break;
    case 3:
        effect[0x88] = 4;
        effect[0x8B] = 6;
        effect[0x93] = 2;
        *(s32 *) (effect + 0x98) = 0x2E404040;
        break;
    default:
        func_80031824(effect);
        return NULL;
    }
    trail->alpha = 0x3F;
    trail->owner = owner[1];
    trail->timer = 0;
    for (i = 0; i < trail->count; i++) {
        trail->length[i] = 7;
        for (j = 0; j < 8; j++) {
            TrailPoint *point = &trail->row[i].point[j];

            point->data = data;
            point->a = 0;
            point->b = 0;
            point->c = 0;
        }
        data += 8;
    }
    return effect;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80108758(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s8 *, 0x89) = (s8) (arg1 & 0x3F);
}

/* Calls the handler selected by byte 3, passing the actor and its sub-block at 0x88. */
extern s32 (*D_8010E490[])();

void func_80108764(u8 *actor) {
    D_8010E490[actor[3]](actor, actor + 0x88);
}

extern s16 D_800C1B6C;
extern s16 D_800C1B6E;
void func_80108D10(u8 *arg0, s32 arg1, s32 arg2);

/* Draw one to three smoke columns, more as health falls, growing each. */
void func_801087A0(void *unused, u8 *smoke) {
    s16 max = D_800C1B6E;
    u8 columns;
    u8 count;
    u8 i;
    u8 j;
    u8 *column;
    u8 *level;

    if (max / 4 >= D_800C1B6C) {
        columns = 3;
    } else if (max / 2 >= D_800C1B6C) {
        columns = 2;
    } else {
        columns = max / 4 * 3 >= D_800C1B6C;
    }
    for (i = 0; i < columns; i++) {
        column = smoke + i;
        count = column[4] >> 3;
        for (j = 0; j < count; j++) {
            func_80108D10(smoke, i, j);
        }
        level = smoke + i;
        if (level[4] < 0x40) {
            level[4]++;
        }
    }
}

void func_80108D10();

typedef struct {
    u8 pad0[4];
    u8 frame, step;
    s16 timer;
    u8 pad8[8];
} Spark_80108794;

typedef struct {
    u8 delay;
    u8 pad1[3];
    u8 heat[6];
    u8 padA[10];
    Spark_80108794 sparks[6][8];
} Jets_80108794;

typedef struct {
    u8 pad0[0xC];
    u8 left, right;
} Switches_80108794;

/* Runs six jets, three on each side. A jet whose switch bit is on grows hotter
   up to 0x40 and draws one spark for every eight steps of heat; when it is
   switched off its heat falls to 7 and its sparks are cleared. */
void func_801088C8(void *arg, void *arg1) {
    Switches_80108794 *switches = arg;
    Jets_80108794 *jets = arg1;
    u8 on = 0;
    u8 i;
    u8 j;
    u8 count;
    Spark_80108794 *spark;

    for (i = 0; i < 6; i++) {
        jets->delay = i < 3 ? 1 : 2;
        switch (i) {
        case 0:
            on = switches->left & 1;
            break;
        case 1:
            on = (switches->left >> 1) & 1;
            break;
        case 2:
            on = (switches->left >> 2) & 1;
            break;
        case 3:
            on = switches->right & 1;
            break;
        case 4:
            on = (switches->right >> 1) & 1;
            break;
        case 5:
            on = (switches->right >> 2) & 1;
            break;
        }
        if (on) {
            count = jets->heat[i] >> 3;
            for (j = 0; j < count; j++) {
                ((void (*)(void *, s32, s32))func_80108D10)(jets, i, j);
            }
            if (jets->heat[i] < 0x40) {
                jets->heat[i]++;
            }
        } else if (jets->heat[i] >= 8) {
            jets->heat[i] = 7;
            for (j = 0; j < 8; j++) {
                spark = &jets->sparks[i][j];
                spark->frame = 0;
                spark->step = 0;
                spark->timer = 0;
            }
        }
    }
}

typedef struct { u8 pad0[4]; u8 a, b; s16 c; u8 pad8[8]; } Slot_80108958;
typedef struct {
    u8 pad0[3];
    u8 count;
    u8 level[0x10];
} Work_80108958;
typedef struct { u8 pad0[0xC]; u8 buttons; } Input_80108958;
#define WORK_80108958 ((Work_80108958 *)arg1)

/* For each row whose bit is set in the input, updates its active slots and
   raises its level; a row whose bit is clear drops back and is wiped. */
void func_80108A8C(void *arg, u8 *arg1) {
    u8 on = 0;
    u8 i;
    u8 j;
    u8 n;
    Slot_80108958 *slot;

    for (i = 0; i < WORK_80108958->count; i++) {
        switch (i) {
        case 0: on = ((Input_80108958 *)arg)->buttons & 1; break;
        case 1: on = (((Input_80108958 *)arg)->buttons >> 1) & 1; break;
        case 2: on = (((Input_80108958 *)arg)->buttons >> 2) & 1; break;
        case 3: on = (((Input_80108958 *)arg)->buttons >> 3) & 1; break;
        case 4: on = (((Input_80108958 *)arg)->buttons >> 4) & 1; break;
        case 5: on = (((Input_80108958 *)arg)->buttons >> 5) & 1; break;
        }
        if (on) {
            n = WORK_80108958->level[i] >> 3;
            for (j = 0; j < n; j++) {
                ((void (*)(void *, s32, s32))func_80108D10)(arg1, i, j);
            }
            if (WORK_80108958->level[i] < 0x40) {
                WORK_80108958->level[i]++;
            }
        } else if (WORK_80108958->level[i] >= 8) {
            WORK_80108958->level[i] = 7;
            for (j = 0; j < 8; j++) {
                slot = (Slot_80108958 *)(arg1 + ((i << 7) + 0x14) + (j << 4));
                slot->a = 0;
                slot->b = 0;
                slot->c = 0;
            }
        }
    }
}
#undef WORK_80108958

typedef struct { u8 pad0[4]; u8 length[8]; s32 ticks; } Trails_80108B14;

/* Draws each of six growing trails and lengthens them. */
void func_80108C48(s32 unused, u8 *trail) {
    u8 i;
    u8 j;
    u32 count;

    for (i = 0; i < 6; i++) {
        j = 0;
        if (((Trails_80108B14 *)trail)->length[i] >> 3) {
            count = ((Trails_80108B14 *)trail)->length[i] >> 3;
            do {
                func_80108D10(trail, i, j);
                j++;
            } while (j < count);
        }
        if (((Trails_80108B14 *)trail)->length[i] < 0x40) {
            ((Trails_80108B14 *)trail)->length[i]++;
        }
    }
    *(s32 *)(trail + 0xC) += 1;
}

/* Two-stage draw: the first handler gets the actor and the slot pointer; the second runs when bit slot of byte 1 is set. */
extern s32 (*D_8010E4A0[])();
extern s32 (*D_8010E4B4[])();

void func_80108D10(u8 *arg0, s32 arg1, s32 arg2) {
    u8 *s2;
    s32 s0;

    s0 = arg1 & 0xFF;
    s2 = arg0 + ((s0 << 7) + 0x14) + ((arg2 & 0xFF) << 4);
    D_8010E4A0[(s8)arg0[0]](arg0, s2);
    if (((s32)arg0[1] >> s0) & 1) {
        D_8010E4B4[(s8)arg0[0xB]](s2, *(s32 *)(arg0 + 0x10));
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80108DBC);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80108EC4);
extern int rand(void);
typedef struct { u16 x, y, z; } Point_80108EB8;
typedef struct {
    Point_80108EB8 *origin;
    u8 state, frame;
    s16 life;
    u16 size, x, y, z;
} Spark_80108EB8;

/* Spawns a spark beside its origin, then drifts it with random jitter. */
void func_80108FEC(s32 unused, Spark_80108EB8 *spark) {
    s16 r = rand();
    u16 life;

    if (spark->state == 0) {
        spark->state++;
        spark->life = 0x40 - (r & 7);
        spark->size = 0xC4 - ((r >> 2) & 7);
        spark->frame = 0;
        spark->x = spark->origin->x + ((r >> 4) & 0x3F);
        spark->y = spark->origin->y;
        spark->z = spark->origin->z - ((r >> 6) & 0x3F);
    } else {
        life = spark->life - 1;
        spark->frame++;
        spark->life = life;
        spark->size += 3;
        spark->x += 0xC;
        spark->x += r & 7;
        spark->y -= 0xC;
        spark->y -= (r >> 2) & 7;
        spark->z += 0x10;
        spark->z += (r >> 4) & 7;
        if (spark->life == 0) {
            spark->state = 0;
        }
    }
}

/* Rising spark. A fresh spark starts near its origin with a random life and
 * size; a live one drifts up, grows, and frees its slot when life runs out. */
void func_80109114(s32 unused, Spark_80108EB8 *spark) {
    s16 r = rand();

    if (spark->state == 0) {
        spark->state++;
        spark->life = 0x40 - (r & 7);
        spark->size = 0x40 - ((r >> 2) & 7);
        spark->frame = 0;
        spark->x = spark->origin->x - ((r >> 4) & 0x1F);
        spark->y = spark->origin->y;
        spark->z = spark->origin->z - ((r >> 6) & 0x1F);
    } else {
        spark->frame += 2;
        spark->life--;
        spark->size += 2;
        spark->y -= 8;
        spark->y -= r & 7;
        if (spark->life == 0) {
            spark->state = 0;
        }
    }
}

void func_80109204(void *arg0, void *arg1) {
    s32 randomValue;
    s32 bits;
    s32 step;
    u8 oldStep;

    randomValue = rand();
    oldStep = M2C_FIELD(arg1, u8 *, 4);
    step = oldStep & 0xFF;
    if (step == 0) {
        M2C_FIELD(arg1, u8 *, 4) = (u8) (oldStep + 1);
        bits = randomValue << 0x10;
        M2C_FIELD(arg1, s16 *, 6) = (u16) (0x40 - (randomValue & 3));
        M2C_FIELD(arg1, s16 *, 8) = (s16) (7 - ((bits >> 0x12) & 1));
        M2C_FIELD(arg1, u8 *, 5) = 0U;
        M2C_FIELD(arg1, s16 *, 0xA) = (s16) (M2C_FIELD(M2C_FIELD(arg1, void **, 0), u16 *, 0) - ((bits >> 0x14) & 3));
        M2C_FIELD(arg1, u16 *, 0xC) = (u16) (M2C_FIELD(M2C_FIELD(arg1, void **, 0), u16 *, 2) - ((bits >> 0x16) & 3));
        M2C_FIELD(arg1, s16 *, 0xE) = (s16) (M2C_FIELD(M2C_FIELD(arg1, void **, 0), u16 *, 4) - ((bits >> 0x18) & 3));
        return;
    } else if (step == 1) {
        M2C_FIELD(arg1, u8 *, 5) = (u8) (M2C_FIELD(arg1, u8 *, 5) + 1);
        M2C_FIELD(arg1, s16 *, 6) = (u16) (M2C_FIELD(arg1, s16 *, 6) - 1);
        M2C_FIELD(arg1, u16 *, 0xC) = (u16) (M2C_FIELD(arg1, u16 *, 0xC) - 1);
        if ((s16) M2C_FIELD(arg1, s16 *, 6) == 0) {
            if (M2C_FIELD(arg0, s32 *, 0xC) >= 0x12D) {
                M2C_FIELD(arg1, u8 *, 4) = 2U;
                return;
            }
            M2C_FIELD(arg1, u8 *, 4) = 0U;
        } else {
            return;
        }
    }
}

s32 *func_8002D464();

/* Queues a primitive record built from the actor's settings. */
void func_80109324(u8 *actor, s32 colour) {
    s32 *record = func_8002D464();

    record[1] = colour - actor[5] * 0x10101;
    record[2] = *(u16 *)(actor + 0xA) | (*(s16 *)(actor + 0xC) << 16);
    record[4] = *(s16 *)(actor + 0xE);
    record[7] = 0x1F40;
    record[3] = 0x3D480040;
    record[5] = 0x4E005F;
    record[9] = 0x1F5F;
    record[6] = *(u16 *)(actor + 8);
    record[8] = 8;
}

extern u8 D_8010E4C0[];
s32 *func_8002D464();
    s32 y;

/* Draw the particle's 32-pixel animation frame, fading with its age. */
void func_801093C8(u8 *part, s32 color) {
    s32 u = D_8010E4C0[(s16)M2C_FIELD(part, u16 *, 6) >> 2];
    s32 *prim = func_8002D464();
    s32 y;

    prim[1] = color - part[5] * 0x10101;
    y = M2C_FIELD(part, s16 *, 0xC) << 16;
    prim[2] = M2C_FIELD(part, u16 *, 0xA) | y;
    prim[4] = M2C_FIELD(part, s16 *, 0xE);
    prim[3] = u | 0x3D480000;
    prim[5] = (u + 0x1F) | 0x4E0000;
    prim[7] = u | 0x1F00;
    prim[9] = (u + 0x1F) | 0x1F00;
    prim[6] = M2C_FIELD(part, u16 *, 8);
    prim[8] = 8;
}

/* Builds the textured primitive for one glyph-like sprite record. */
void func_80109498(u8 *record, s32 color) {
    s32 *prim;
    s32 uv;

    if (record[4] < 2) {
        uv = D_8010E4C0[*(s16 *)(record + 6) >> 2];
        prim = func_8002D464();
        prim[1] = color - record[5] * 0x10101;
        prim[2] = *(u16 *)(record + 0xA) | (*(s16 *)(record + 0xC) << 16);
        prim[4] = *(s16 *)(record + 0xE);
        prim[3] = uv | 0x3D480000;
        prim[5] = (uv + 0x1F) | 0x2E0000;
        prim[7] = uv | 0x1F00;
        prim[9] = (uv + 0x1F) | 0x1F00;
        prim[6] = *(u16 *)(record + 8);
        prim[8] = 8;
    }
}

extern void func_8010964C(UpdateActor *, void *);
extern void func_80109714(UpdateActor *, void *);

/* Saves the previous transform, then initializes or updates the actor. */
void func_8010957C(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    if (actor->routine == 0) {
        func_8010964C(actor, &actor->state);
        func_800322A8(actor, 0, 0);
        actor->routine++;
    } else {
        func_80109714(actor, &actor->state);
        func_80032488(actor);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010964C);

/* Moves the actor along its turning path and bobs its height. */
void func_80109714(UpdateActor *self, void *path) {
    u8 *actor = (u8 *)self;
    s16 *orbit = path;

    func_8002FEA4((NpcActor *)actor, orbit[0], 0, 0);
    *(u16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + (u16)orbit[3]) & 0xFFF;
    if (orbit[2] > 0) {
        *(u16 *)(actor + 0x16) = (u16)orbit[5] + ((orbit[1] * D_800BBCF8[(orbit[4] << 6) / orbit[2]]) >> 12);
        *(s32 *)(actor + 0x20) = *(s16 *)(actor + 0x16) << 16;
        orbit[4]++;
        orbit[4] %= orbit[2];
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80109834);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80109944);
INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_80109A38);

void func_80109BB0(u8 *work) {
    D_8010E4D4[work[0x8]](work);
}

void func_80109BEC(u8 *work) {
    D_8010E7A4[work[0x8]](work);
}

extern u16 D_800AD168[];
extern PaletteStep *D_8010E694[];

/* Starts the palette animation chosen by the actor kind. */
void func_80109C28(PaletteAnim *anim) {
    PaletteStep *step;

    anim->steps = anim->step = D_8010E694[anim->kind];
    anim->duration = anim->step->duration;
    step = anim->steps;
    anim->timer = 0;
    anim->to = &D_800AD168[step->paletteLow + (step->paletteHigh << 8)];
    if (func_80109F20(anim) != 0) {
        Close_EVE_WORK(anim);
    }
    anim->pad4[4] = 1;
}

s32 func_80109F20(PaletteAnim *anim);
void func_80109D2C(PaletteAnim *anim);
void Close_EVE_WORK(void *work);

/* Advances the timer. When the delay has passed and func_80109F20 reports the
 * end, closes the work. The per-frame update runs either way. */
void func_80109CC4(SequenceWork *work) {
    work->timer++;
    if (work->timer > work->delay && func_80109F20(work)) {
        Close_EVE_WORK(work);
    }
    func_80109D2C((PaletteAnim *)work);
}

extern PaletteTarget D_8010E700[];

void func_80109D2C(PaletteAnim *anim) {
    s32 first = D_8010E700[anim->kind].first;
    u16 blend = D_8010E700[anim->kind].blend;
    s32 count = D_8010E700[anim->kind].count;

    writePalette(anim, first, blend, count);
}

extern u16 D_800AD168[];

/* Advance a palette animation to its next step. Returns -1 once it has ended. */
s32 func_80109F20(PaletteAnim *anim) {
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

void func_80109FD4(u8 *work) {
    D_8011244C[work[0x8]](work);
}

extern u8 D_80112470[];
/* Set up the model matrix, colour and data table. */
void func_8010A010(u8 *actor) {
    s32 unused[4];

    actor[0] |= 6;
    if (actor[3] == 0) {
        s32 param = M2C_FIELD(actor, s16 *, 0x3E);

        M2C_FIELD(actor, s16 *, 0x3E) = 0;
        M2C_FIELD(actor, s32 *, 0x44) = param;
    }
    func_8002F9C4((s32) actor, (s32) (actor + 3));
    M2C_FIELD(actor, s32 *, 0x18) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x1C) = 0;
    M2C_FIELD(actor, s32 *, 0x20) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x24) = 0;
    M2C_FIELD(actor, s32 *, 0x28) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x2C) = 0;
    M2C_FIELD(actor, s32 *, 0x30) = 0;
    M2C_FIELD(actor, s32 *, 0x34) = 0;
    RotMatrixY(M2C_FIELD(actor, s8 *, 0xF) << 6, actor + 0x18);
    M2C_FIELD(actor, s32 *, 0x40) = 0x808080;
    M2C_FIELD(actor, u8 **, 0x10) = D_80112470;
    M2C_FIELD(actor, s32 *, 0x48) = 0;
    M2C_FIELD(actor, s32 *, 0x4C) = 0;
    actor[8]++;
}

extern s32 (*D_80112458[])();

/* Run the handler for this kind, then draw it a little above its position. */
void func_8010A0C0(u8 *work) {
    ActorVector pos;

    D_80112458[work[3]]();
    if (work[3] != 2) {
        func_80051B68((void *)work, 7, 0, 0);
        pos = M2C_FIELD(work, ActorVector *, 0x38);
        pos.y -= 0x2D;
        func_800341BC(&pos, 0x28, 0, 0x8000, work[1], work + 0x48, 0x04000000, 0, 0x80);
        M2C_FIELD(work, s32 *, 0x48) = 0;
    }
}

u8 *func_80031618(void);
void func_80031A4C(void *);

/* Spawns an effect just above the actor, then removes the actor. */
void func_8010A190(u8 *actor) {
    u8 *effect = func_80031618();

    if (effect != NULL) {
        effect[0] = 5;
        effect[2] = 0x80;
        effect[3] = 0x41;
        M2C_FIELD(effect, ActorVector *, 0x38) = M2C_FIELD(actor, ActorVector *, 0x38);
        M2C_FIELD(effect, u16 *, 0x3A) = M2C_FIELD(actor, u16 *, 0x3A) - 0x28;
        func_80031A4C(actor);
    }
}

void func_8010A20C(u8 *work) {
    D_80112464[work[0x9]](work);
}

M2C_UNK Sound_call2(M2C_UNK, void *);
void func_8010A670(void *arg0);
s32 func_8010A9CC(void *);
extern s32 D_800B5334;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010A248(void *arg0) {
    s32 temp_v1;

    if (D_800B5334 == arg0) {
        M2C_FIELD(arg0, s8 *, 9) = 1;
        M2C_FIELD(arg0, s8 *, 0xA) = 0;
        return;
    }
    temp_v1 = M2C_FIELD(arg0, s32 *, 0x48);
    if (temp_v1 & 0x20000000) {
        if (func_8010A9CC(arg0) & 0xFF) {
            M2C_FIELD(arg0, s8 *, 9) = 2;
            return;
        }
        func_8010A670(arg0);
        Sound_call2(0x13D, arg0 + 0x38);
        return;
    }
    if (temp_v1 < 0) {
        M2C_FIELD(arg0, s8 *, 9) = 0;
        M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
    }
}

typedef struct {
    u8 flags;
    u8 pad1[7];
    u8 routine, step;
    u8 padA[2];
    s32 xC;
    u8 pad10[0x448 - 0x10];
    u8 x448;
} EventPlayer_801092F8;

/* Chest event: opens, hands out the contents, then releases the player. */
void func_8010A2EC(u8 *event) {
    u8 *player = (u8 *)&Player_work;
    u32 zenny;

    switch (event[0xA]) {
    case 0:
        if (func_80042238(player)) {
            ((EventPlayer_801092F8 *)&Player_work)->routine = 3;
            ((EventPlayer_801092F8 *)&Player_work)->step = 0;
            ((EventPlayer_801092F8 *)&Player_work)->x448 = 0x30;
            ((EventPlayer_801092F8 *)&Player_work)->xC = 0;
            event[0xA]++;
        }
        break;
    case 1:
        if ((u8)func_8010A9CC(event)) {
            if (*(s8 *)(event + 0xD) == 0) {
                func_80063BC8(event + 0x38, 2, 0, *(s8 *)(event + 0xE));
            } else if (*(s8 *)(event + 0xD) != 1) {
                if (*(s8 *)(event + 0xD) & 0x80) {
                    zenny = (((*(s8 *)(event + 0xD) & 0x7F) << 8) | event[0xE]) * 10;
                    func_8005C150(0, 1, zenny / 10, 0);
                    Sce_flag_on(*(s8 *)(event + 0xC) + 0x400);
                } else if (*(s8 *)(event + 0xE) != -1) {
                    func_8005C150(0, 0, (u8)*(s8 *)(event + 0xE), 0);
                    Sce_flag_on(*(s8 *)(event + 0xC) + 0x400);
                } else {
                    func_8005C150(0, 2, 0, 0);
                }
            }
        } else {
            func_8005C150(0, 2, 0, 0);
        }
        event[0xA]++;
        break;
    case 2:
        if (!(*(u32 *)Moji_flag & 0x8000000)) {
            func_80042314(player);
            D_800B5334 = 0;
            player[0] |= 2;
            event[9] = 0;
            event[0xA] = 0;
        }
        break;
    }
}

extern s16 D_8011247C[];
void func_8007BE08(s32, void *);

// A part that swings round by sixteen steps, with a sound at the start and a voice at the end.
void func_8010A4CC(FallingPart *part) {

    switch (part->xA) {
    case 0:
        if (M2C_FIELD(part, s8 *, 0xD) != 1) {
            Sound_call2(0x13C, (u8 *)part + 0x38);
        }
        M2C_FIELD(part, u8 *, 0xF) = (part->count + 0x10) & 0x3F;
        part->xA++;
        /* fall through */
    case 1:
        part->xA++;
        /* fall through */
    case 2:
        if (M2C_FIELD(part, s8 *, 0xF) != part->count) {
            part->matrix[0] = 0x1000;
            part->matrix[1] = 0;
            part->matrix[2] = 0x1000;
            part->matrix[3] = 0;
            part->matrix[4] = 0x1000;
            part->matrix[5] = 0;
            part->matrix[6] = 0;
            part->matrix[7] = 0;
            func_8007BE08((s16)((u16 *)D_8011247C)[part->count & 7] >> 2, part->matrix);
            RotMatrixY(part->count << 6, part->matrix);
            part->count = (part->count + 1) & 0x3F;
        } else if (part->xA == 2) {
            part->xA++;
        }
        break;
    case 3:
        if (M2C_FIELD(part, s8 *, 0xD) == 1 && M2C_FIELD(part, s8 *, 0xE) != -1) {
            func_80063BC8((u8 *)part + 0x38, 2, 0, M2C_FIELD(part, s8 *, 0xE));
        }
        part->xA++;
        break;
    case 4:
        if (!(*(s32 *)Moji_flag & 0x08000000)) {
            part->step = 0;
            part->xA = 0;
            M2C_FIELD(part, s32 *, 0x48) = 0;
        }
        break;
    }
}

u8 *func_80031734(void);

/* Splits off a copy above the actor and re-initialises the actor's own model. */
void func_8010A670(void *arg0) {
    u8 *actor = arg0;
    u8 *copy = func_80031734();

    if (copy != NULL) {
        copy[0] = actor[0];
        copy[3] = 2;
        copy[2] = actor[2];
        M2C_FIELD(copy, ActorVector *, 0x38) = M2C_FIELD(actor, ActorVector *, 0x38);
        M2C_FIELD(copy, u16 *, 0x3A) = M2C_FIELD(actor, u16 *, 0x3A) - 0x50;
        copy[9] = 0;
        copy[0xB] = 0;
        M2C_FIELD(copy, u8 **, 0x44) = actor;
        func_8002F9C4((s32)copy, (s32)(copy + 3));
        actor[3] = 1;
        func_8002F9C4((s32)actor, (s32)(actor + 3));
        M2C_FIELD(actor, s32 *, 0x18) = 0x1000;
        M2C_FIELD(actor, s32 *, 0x1C) = 0;
        M2C_FIELD(actor, s32 *, 0x20) = 0x1000;
        M2C_FIELD(actor, s32 *, 0x24) = 0;
        M2C_FIELD(actor, s32 *, 0x28) = 0x1000;
        M2C_FIELD(actor, s32 *, 0x2C) = 0;
        M2C_FIELD(actor, s32 *, 0x30) = 0;
        M2C_FIELD(actor, s32 *, 0x34) = 0;
        RotMatrixY(((signed char *)actor)[0xF] << 6, actor + 0x18);
        actor[9] = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010A748);

extern s16 D_8011247C[];
void func_80031A4C(void *);
void func_8007BAC8(s32, void *);
void func_8007BE08(s32, void *);
void RotMatrixY(s32, void *);
void func_8010AA54(FallingPart *);

/* Drop a part from above. While it falls it wobbles, and when it lands it
 * hands control back to its owner and goes away. */
void func_8010A7D4(FallingPart *part) {
    FallingPart *owner = part->owner;
    s16 landingY;

    switch (part->step) {
    case 0:
        part->fallSpeed = 0x200000;
        part->step = 1;
        part->height.fixed = part->y << 16;
        /* fallthrough */
    case 1:
        if ((owner->xC & 0xFFFF00) == 0x100100) {
            func_8010AA54(owner);
        }
        part->step++;
        /* fallthrough */
    case 2:
        landingY = owner->y - 0x50;
        part->height.fixed -= part->fallSpeed;
        part->fallSpeed -= 0x40000;
        part->y = part->height.part.high;
        if (landingY < part->y) {
            owner->x3 = 0;
            owner->routine = 1;
            owner->step = 0;
            owner->height.fixed = 0;
            owner->fallSpeed = 0;
            func_8002F9C4(owner, &owner->x3);
            owner->matrix[0] = 0x1000;
            owner->matrix[1] = 0;
            owner->matrix[2] = 0x1000;
            owner->matrix[3] = 0;
            owner->matrix[4] = 0x1000;
            owner->matrix[5] = 0;
            owner->matrix[6] = 0;
            owner->matrix[7] = 0;
            func_8007BAC8(0, owner->matrix);
            RotMatrixY(owner->count << 6, owner->matrix);
            func_8007BE08(0, owner->matrix);
            func_80031A4C(part);
        } else {
            part->matrix[0] = 0x1000;
            part->matrix[1] = 0;
            part->matrix[2] = 0x1000;
            part->matrix[3] = 0;
            part->matrix[4] = 0x1000;
            part->matrix[5] = 0;
            part->matrix[6] = 0;
            part->matrix[7] = 0;
            func_8007BE08(D_8011247C[owner->count & 7], part->matrix);
            RotMatrixY(((s8 *)part)[0xF] << 6, part->matrix);
            owner->count++;
        }
        break;
    }
}

/* Tells whether the event's object may appear: its flag is set and it has not been taken. */
s32 func_8010A9CC(void *arg0) {
    u32 kind = M2C_FIELD(arg0, u32 *, 0xC) & 0xFFFF00;
    s32 flag = M2C_FIELD(arg0, s32 *, 0x44);

    if (kind == 0x100100) {
        goto none;
    }
    if (flag != 0) {
        if (Sce_flag_test(flag) == 0) {
            goto none;
        }
    }
    if (Sce_flag_test(((signed char *)arg0)[0xC] + 0x400) != 0) {
        goto none;
    }
    if (((signed char *)arg0)[0xE] != -1) {
        return 1;
    }
none:
    return 0;
}

/* Drops three pieces around the broken object. */
void func_8010AA54(FallingPart *arg0) {
    u8 *source = (u8 *)arg0;
    u8 *piece;
    u8 i;

    for (i = 0; i < 3; i++) {
        piece = func_80031418();
        if (piece != NULL) {
            piece[0] = 1;
            piece[2] = 0x10;
            piece[4] = 1;
            M2C_FIELD(piece, ActorVector *, 0x14) = M2C_FIELD(source, ActorVector *, 0x38);
            M2C_FIELD(piece, s16 *, 0x56) = i * 0x600;
            M2C_FIELD(piece, s32 *, 0x1C) = M2C_FIELD(piece, s16 *, 0x14) << 16;
            M2C_FIELD(piece, s32 *, 0x20) = M2C_FIELD(piece, s16 *, 0x16) << 16;
            M2C_FIELD(piece, s32 *, 0x24) = M2C_FIELD(piece, s16 *, 0x18) << 16;
        }
    }
}

/* Runs the routine, then sends a copy of the vector at prevFixed.y (minus 45) to the effect helper. */
extern s32 (*D_8011248C[])();
void func_800341BC(void *, s32, s32, s32, s32, void *, s32, s32, s32);

void func_8010AB1C(UpdateActor *arg0) {
    ActorVector tmp;

    func_80051B68(arg0, 7, 0, 0);
    D_8011248C[arg0->routine](arg0);
    tmp = *(ActorVector *)&arg0->prevFixed.y;
    tmp.y -= 0x2D;
    func_800341BC(&tmp, 0x32, 0, 0x8000, arg0->x1, arg0->pad48, 0x04000000, 0, 0x80);
    *(s32 *)arg0->pad48 = 0;
}

extern u8 D_8011249C[];
/* Set up the model matrix, colour and data table. */
void func_8010ABDC(u8 *actor) {
    s32 unused[4];
    u8 flags = actor[0];
    s32 param = M2C_FIELD(actor, s16 *, 0x3E);

    M2C_FIELD(actor, s16 *, 0x3E) = 0;
    actor[0] = flags | 6;
    M2C_FIELD(actor, s32 *, 0x44) = param;
    func_8002F9C4((s32) actor, (s32) (actor + 3));
    M2C_FIELD(actor, s32 *, 0x18) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x1C) = 0;
    M2C_FIELD(actor, s32 *, 0x20) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x24) = 0;
    M2C_FIELD(actor, s32 *, 0x28) = 0x1000;
    M2C_FIELD(actor, s32 *, 0x2C) = 0;
    M2C_FIELD(actor, s32 *, 0x30) = 0;
    M2C_FIELD(actor, s32 *, 0x34) = 0;
    RotMatrixY(M2C_FIELD(actor, s8 *, 0xF) << 10, actor + 0x18);
    M2C_FIELD(actor, s32 *, 0x40) = 0x808080;
    M2C_FIELD(actor, u8 **, 0x10) = D_8011249C;
    M2C_FIELD(actor, s32 *, 0x48) = 0;
    M2C_FIELD(actor, s32 *, 0x4C) = 0;
    actor[8]++;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010AC80(void *arg0) {
    if (D_800B5334 == arg0) {
        M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
    }
    if (M2C_FIELD(arg0, s32 *, 0x48) < 0) {
        M2C_FIELD(arg0, u8 *, 8) = 3U;
    }
}

s32 func_80042238(void *);
void func_80042314(void *);
void func_8005C150(s32, s32, s32, s32);
void Sce_flag_on(s32);
s32 func_8010AF28(TreasureEvent *);

/* Hold the player, hand over what the object contains (or say that it is
 * empty) and release the player when the message closes. */
void func_8010ACC0(TreasureEvent *event) {
    EventPlayer *player = (EventPlayer *)&Player_work;
    s32 zenny;

    switch (event->step) {
    case 0:
        if (func_80042238(player)) {
            player->routine = 3;
            player->step = 0;
            player->x448 = 0x30;
            player->xC = 0;
            event->step++;
        }
        break;
    case 1:
        if ((u8)func_8010AF28(event)) {
            if (event->contents == 0) {
                func_80063BC8(&event->pos, 2, 0, event->amount);
            } else if (event->contents != 1) {
                if (event->contents & 0x80) {
                    /* The original scales the amount by ten and straight back. */
                    zenny = (((event->contents & 0x7F) << 8) | (u8)event->amount) * 10;
                    func_8005C150(1, 1, zenny / 10, 0);
                    Sce_flag_on(event->flag + 0x400);
                } else if (event->amount != -1) {
                    func_8005C150(1, 0, (u8)event->amount, 0);
                    Sce_flag_on(event->flag + 0x400);
                } else {
                    func_8005C150(1, 2, 0, 0);
                }
            }
        } else {
            func_8005C150(1, 2, 0, 0);
        }
        event->step++;
        break;
    case 2:
        if (!(*(u32 *)Moji_flag & 0x8000000)) {
            func_80042314(player);
            player->x184 = 0;
            player->flags |= 2;
            event->routine = 1;
            event->step = 0;
        }
        break;
    }
}

/* Spawns an effect just above the actor, then removes the actor. */
void func_8010AEAC(u8 *actor) {
    u8 *effect = func_80031618();

    if (effect != NULL) {
        effect[0] = 5;
        effect[2] = 0x80;
        effect[3] = 0x41;
        M2C_FIELD(effect, ActorVector *, 0x38) = M2C_FIELD(actor, ActorVector *, 0x38);
        M2C_FIELD(effect, u16 *, 0x3A) = M2C_FIELD(actor, u16 *, 0x3A) - 0x28;
        func_80031A4C(actor);
    }
}

/* Tells whether the treasure event is available: its flag is set and it has not been taken. */
s32 func_8010AF28(TreasureEvent *event) {

    if (M2C_FIELD(event, s32 *, 0x44) != 0) {
        if (Sce_flag_test(M2C_FIELD(event, s32 *, 0x44)) == 0) {
            goto none;
        }
    }
    if (Sce_flag_test(((signed char *)event)[0xC] + 0x400) != 0) {
        goto none;
    }
    if (((signed char *)event)[0xE] != -1) {
        return 1;
    }
none:
    return 0;
}

void *func_80036294(s8);
extern s8 D_800C1B60;
extern s32 (*D_801124C0[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010AF94(void *arg0) {
    void *temp_a0;

    temp_a0 = func_80036294(M2C_FIELD(arg0, s8 *, 0xC));
    if ((D_800C1B60 != 0xD) || (M2C_FIELD(temp_a0, s8 *, 0xC) != 0)) {
        D_801124C0[M2C_FIELD(arg0, u8 *, 3)](arg0);
    }
}

void func_8010B010(u8 *work) {
    D_801124CC[work[0x8]](work);
}

// Resets the state bytes and the sixteen slots.
void func_8010B04C(u8 *actor) {
    u32 i = 0;
    u8 *slot = actor + 0x28;

    actor[8] = 1;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xB] = 0;
    actor[0xF] = 0;
    do {
        slot[0] = 0;
        slot[1] = 0;
        slot += 2;
    } while (++i < 0x10);
}

s32 rcos(s32);
s32 rsin(s32);
typedef struct { u8 flags; s8 frame; } TrailSlot80115570;
void func_8010B29C(void *, s32, s8);
extern s32 D_801124A8[];
extern s32 D_801124B8[];

/* Follows its owner and spawns the trail pieces behind it. */
void func_8010B08C(u8 *actor) {
    TrailSlot80115570 *slots = (TrailSlot80115570 *)(actor + 0x28);
    TrailSlot80115570 *slot;
    u8 *owner = func_80036294(*(s8 *)(actor + 0xC));
    s32 speed;
    u32 i;
    s32 mode;
    s32 state;

    mode = *(s8 *)(actor + 0xD);
    if (mode == 0) {
        state = owner[0] & 1;
    } else if (mode == 1) {
        state = *(s16 *)(owner + 0x44);
    } else {
        goto follow;
    }
    if (state == 0) {
        actor[8]++;
        return;
    }
follow:
    if (*(s8 *)(actor + 0xF) < 0x40) {
        actor[0xF]++;
    }
    *(u16 *)(actor + 0x1C) = *(u16 *)(owner + 0x14);
    *(u16 *)(actor + 0x1E) = *(u16 *)(owner + 0x16);
    *(u16 *)(actor + 0x20) = *(u16 *)(owner + 0x18);
    speed = D_801124A8[*(s8 *)(actor + 0xD)];
    *(u16 *)(actor + 0x1C) += (u32)(rsin((*(s16 *)(owner + 0x56) + 0x800) & 0xFFF) * speed) >> 12;
    *(u16 *)(actor + 0x20) += (u32)(rcos((*(s16 *)(owner + 0x56) + 0x800) & 0xFFF) * speed) >> 12;
    *(u16 *)(actor + 0x1E) -= D_801124B8[*(s8 *)(actor + 0xD)];
    for (i = 0; i < 6; i++) {
            slot = &slots[i];
        if (slot->flags & 1) {
            func_8010B29C(actor, (*(u16 *)(owner + 0x56) + 0x800) & 0xFFF, slot->frame);
            if (++slot->frame >= 0x19) {
                slot->frame = 0;
            }
        } else if (i < (*(s8 *)(actor + 0xF) >> 2)) {
            slot->flags |= 1;
        }
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0D/../../../asm/ST0D/ovl0__progbin_r3_st0d.bin/nonmatchings/Code80100184", func_8010B27C);
extern s32 D_801124B0[];
typedef struct { s16 x; s16 y; s16 z; s16 pad; } Vec80115780;

/* Queue the two textured quads of one ring segment. */
void func_8010B29C(void *actor, s32 heading, s8 index) {
    Vec80115780 pos;
    s16 angle;
    s8 step = index;
    s16 radius;
    s32 turn;
    s32 lift;
    s32 *prim;
    u8 r = 0xF0;
    u8 g = 0xA0;
    u8 b = 0xA0;
    u8 u = 0x80;
    u8 v = 0x40;

    turn = step * 16 + 0x400;
    angle = (heading + turn) & 0xFFF;
    lift = (step << 7) & 0xFFF;
    radius = step * 15;
    pos.x = *(u16 *) ((u8 *) actor + 0x1C) + ((rsin(angle) * radius) >> 12);
    pos.z = *(u16 *) ((u8 *) actor + 0x20) + ((rcos(angle) * radius) >> 12);
    if (step < 0x11) {
        pos.y = *(u16 *) ((u8 *) actor + 0x1E) - ((rsin(lift) * 0x28) >> 12);
    } else {
        pos.y = *(u16 *) ((u8 *) actor + 0x1E);
    }
    prim = func_8002D464();
    {
        s32 high = r << 16;
        s32 low = (g << 8) | 0x2E000000;
        s32 row = v << 8;
        s32 left = u | 0x3D480000;
        s32 right = (u + 0x1F) | 0xE0000;

        prim[1] = b | (high | low);
        prim[3] = row | left;
        prim[5] = row | right;
        prim[7] = ((v + 0x1F) << 8) | u;
        prim[9] = ((v + 0x1F) << 8) | (u + 0x1F);
    }
    prim[2] = *(s32 *) &pos.x;
    prim[4] = *(s32 *) &pos.z;
    prim[6] = D_801124B0[*(s8 *) ((u8 *) actor + 0xD)] - step * 2;
    prim[8] = 0;

    angle -= 0x800;
    angle = (angle - step * 32) & 0xFFF;
    pos.x = *(u16 *) ((u8 *) actor + 0x1C) + ((rsin(angle) * radius) >> 12);
    pos.z = *(u16 *) ((u8 *) actor + 0x20) + ((rcos(angle) * radius) >> 12);
    prim = func_8002D464();
    {
        s32 high = r << 16;
        s32 low = (g << 8) | 0x2E000000;
        s32 row = v << 8;
        s32 left = u | 0x3D480000;
        s32 right = (u + 0x1F) | 0xE0000;

        prim[1] = b | (high | low);
        prim[3] = row | left;
        prim[5] = row | right;
        prim[7] = ((v + 0x1F) << 8) | u;
        prim[9] = ((v + 0x1F) << 8) | (u + 0x1F);
    }
    prim[2] = *(s32 *) &pos.x;
    prim[4] = *(s32 *) &pos.z;
    prim[6] = D_801124B0[*(s8 *) ((u8 *) actor + 0xD)] - step * 2;
    prim[8] = 0;
}

void func_8010B508(u8 *work) {
    D_801124D8[work[0x8]](work);
}

#include "stage_trail_piece.h"

/* Follows the owner and cycles the six trail pieces. */
void func_8010B544(u8 *work) {
    void func_8010B6E8(u8 *, s32, s32);
    TrailPieceState *piece = (TrailPieceState *)(work + 0x28);
    u8 *owner;
    u32 i;
    s8 age;

    owner = func_80036294(*(s8 *)(work + 0xC));
    if (!(owner[0] & 1)) {
        work[8]++;
        return;
    }
    age = *(s8 *)(work + 0xF);
    if (age < 0x40) {
        work[0xF] = age + 1;
    }
    *(u16 *)(work + 0x1C) = *(u16 *)(owner + 0x14);
    *(u16 *)(work + 0x1E) = *(u16 *)(owner + 0x16);
    *(u16 *)(work + 0x20) = *(u16 *)(owner + 0x18);
    *(u16 *)(work + 0x1C) += (rsin(*(u16 *)(owner + 0x56) & 0xFFF) * 500) >> 12;
    *(u16 *)(work + 0x20) += (rcos(*(u16 *)(owner + 0x56) & 0xFFF) * 500) >> 12;
    *(u16 *)(work + 0x1E) -= 0x60;
    for (i = 0; i < 6; i++) {
        if (piece[i].flags & 1) {
            func_8010B6E8(work, *(u16 *)(owner + 0x56) & 0xFFF, piece[i].frame);
            piece[i].frame++;
            if (piece[i].frame >= 0xD) {
                piece[i].frame = 0;
            }
        } else if (i < (u32)(*(s8 *)(work + 0xF) >> 1)) {
            piece[i].flags |= 1;
        }
    }
}

#include "stage_pos_115bcc.h"

/* Draws the two glowing lines at either side of the actor's beam. */
void func_8010B6E8(u8 *actor, s32 angle, s8 radius) {
    Pos115BCC pos;
    s32 *record;
    s16 heading = angle;
    s32 colour0 = 0x2EF0A0A0;
    s32 colour1 = 0x3D484080;
    s32 uv = 0xE409F;

    pos.x = *(u16 *)(actor + 0x1C) + (((rsin(heading) * 15) << 1) * radius >> 12);
    pos.z = *(u16 *)(actor + 0x20) + (((rcos(heading) * 15) << 1) * radius >> 12);
    pos.y = *(u16 *)(actor + 0x1E) + radius * 4;
    angle += 0x400;
    angle &= 0xFFF;
    pos.x += rsin(angle) * 100 >> 12;
    pos.z += rcos(angle) * 100 >> 12;
    record = func_8002D464();
    record[7] = 0x5F80;
    record[1] = colour0;
    record[3] = colour1;
    record[5] = uv;
    record[9] = 0x5F9F;
    record[6] = 0x80 - radius * 4;
    record[8] = 0;
    record[2] = *(s32 *)&pos.x;
    record[4] = *(s32 *)&pos.z;
    pos.x = *(u16 *)(actor + 0x1C) + (((rsin(heading) * 15) << 1) * radius >> 12);
    pos.z = *(u16 *)(actor + 0x20) + (((rcos(heading) * 15) << 1) * radius >> 12);
    angle -= 0x800;
    angle &= 0xFFF;
    pos.x += rsin(angle) * 100 >> 12;
    pos.z += rcos(angle) * 100 >> 12;
    record = func_8002D464();
    record[7] = 0x5F80;
    record[1] = colour0;
    record[3] = colour1;
    record[5] = uv;
    record[9] = 0x5F9F;
    record[6] = 0x80 - radius * 4;
    record[8] = 0;
    record[2] = *(s32 *)&pos.x;
    record[4] = *(s32 *)&pos.z;
}

void func_8010B97C(u8 *work) {
    D_801124E4[work[0x8]](work);
}

#include "stage_trail_slot.h"
void func_8010BB48(void *, s32, s8);

/* Follows a parent actor and keeps up to four trail particles running. */
void func_8010B9B8(u8 *work) {
    TrailSlot *slot = (TrailSlot *)(work + 0x28);
    u8 *parent = func_80036294(*(s8 *)(work + 0xC));
    u32 i;

    if (*(s16 *)(parent + 0x44) == 0) {
        work[8]++;
        return;
    }
    if (*(s8 *)(work + 0xF) < 0x40) {
        work[0xF]++;
    }
    *(u16 *)(work + 0x1C) = *(u16 *)(parent + 0x14);
    *(u16 *)(work + 0x1E) = *(u16 *)(parent + 0x16);
    *(u16 *)(work + 0x20) = *(u16 *)(parent + 0x18);
    *(u16 *)(work + 0x1C) += (rsin(*(u16 *)(parent + 0x56) & 0xFFF) * 0x140) >> 12;
    *(u16 *)(work + 0x20) += (rcos(*(u16 *)(parent + 0x56) & 0xFFF) * 0x140) >> 12;
    *(u16 *)(work + 0x1E) -= 0x10;
    for (i = 0; i < 4; i++) {
        if (slot[i].flags & 1) {
            func_8010BB48(work, *(u16 *)(parent + 0x56) & 0xFFF, slot[i].frame);
            slot[i].frame++;
            if (slot[i].frame >= 9) {
                slot[i].frame = 0;
            }
        } else if (i < (u32)(*(s8 *)(work + 0xF) >> 1)) {
            slot[i].flags |= 1;
        }
    }
}

/* Draws a beam of the given length from the actor towards the given heading. */
void func_8010BB48(void *arg, s32 angle, s8 length) {
    u8 *actor = arg;
    s16 end[4];
    s32 *prim;
    s32 reach;

    reach = rsin((s16)angle) * 30;
    end[0] = *(u16 *)(actor + 0x1C) + ((reach * length) >> 12);
    reach = rcos((s16)angle) * 30;
    end[2] = *(u16 *)(actor + 0x20) + ((reach * length) >> 12);
    end[1] = *(u16 *)(actor + 0x1E) + length * 4;
    prim = func_8002D464();
    prim[1] = 0x2EF0A0A0;
    prim[3] = 0x3D484080;
    prim[5] = 0x000E409F;
    prim[7] = 0x5F80;
    prim[9] = 0x5F9F;
    prim[6] = 0x40 - length * 4;
    prim[8] = 0;
    prim[2] = *(s32 *)&end[0];
    prim[4] = *(s32 *)&end[2];
}


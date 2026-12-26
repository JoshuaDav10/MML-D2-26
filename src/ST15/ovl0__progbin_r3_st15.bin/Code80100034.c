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
extern void (*D_8010318C[])(u8 *);

extern u8 D_80102480[];
extern u8 D_80102604[];
extern u8 D_80102634[];
extern u8 D_80102638[];
extern u8 D_8010263C[];
extern u8 D_80102650[];

/* Points the scene system's scratchpad slots at this stage's tables. */
void func_80100034(void) {
    *(u8 **)0x1F800058 = D_80102480;
    *(u8 **)0x1F80005C = D_80102604;
    *(u8 **)0x1F800060 = D_80102634;
    *(u8 **)0x1F800064 = D_80102638;
    *(u8 **)0x1F800068 = D_8010263C;
    *(u8 **)0x1F80006C = D_80102650;
}

INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_8010009C);
extern s32 D_800989FC;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100200(void) {
    D_800989FC = 0;
}

extern s8 D_800C1B62;
extern s8 D_800C1B61;
extern u8 D_800989F8[];
extern void (**D_80102778[])(void *);
/* Run the current script step. */
void func_80100210(void) {
    D_80102778[D_800C1B62][D_800C1B61](&D_800989F8);
}

void func_80100264(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DDE4(74);
        evp->x4++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_801002B0);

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

/* Requests sound sequence `index` of bank 21 and resets the playback state. */
void func_801002B8(u8 index) {
    D_800C356C = -1;
    D_800C356E = 21;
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
void func_8010031C(void *arg0) {
    u8 *temp_v1;
    u8 *temp_v1_2;
    u8 *temp_v1_3;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_801002B8(1U);
        temp_v1 = M2C_FIELD(arg0, u8 **, 0x34);
        *temp_v1 |= 2;
        temp_v1_2 = M2C_FIELD(arg0, u8 **, 0x2C);
        *temp_v1_2 |= 2;
        temp_v1_3 = M2C_FIELD(arg0, u8 **, 0x38);
        *temp_v1_3 |= 2;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_801003A0);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801004A0(void *arg0) {
    void *temp_v0;
    void *temp_v0_2;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v0 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_v0, s8 *, 9) = 0;
        M2C_FIELD(temp_v0, s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0xD2) {
        temp_v0_2 = M2C_FIELD(arg0, void **, 0x30);
        M2C_FIELD(temp_v0_2, s8 *, 9) = 0;
        M2C_FIELD(temp_v0_2, s8 *, 0xA) = 0;
        M2C_FIELD(temp_v0_2, s8 *, 0x110) = 9;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801004EC(void *arg0) {
    void *temp_v1;
    void *temp_v1_2;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v1, s8 *, 9) = 2;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x29) {
        temp_v1_2 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v1_2, s8 *, 9) = 3;
        M2C_FIELD(temp_v1_2, s8 *, 0xA) = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100534(void *arg0) {
    void *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v1, s8 *, 9) = 4;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_8010055C);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80100610);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80100758);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801007B8(void *arg0) {
    void *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_v1, s8 *, 9) = 2;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_801007E0);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_801008BC);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80100A84);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80100AF4);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80100B34);

extern ScriptState D_801084F4;

s32 func_8002D404(u8, s32, s32, s32);
void func_8002D320(void *, s32, s32);

/* Restarts the current animation script and applies its first entry. */
void func_80100CC8(u8 *actor) {
    s32 value;

    D_801084F4.frame = 0;
    value = func_8002D404(*D_801084F4.entry, 0x33, 0x37, 5);
    func_8002D320(*(void **)(actor + 0x88), 0x10000F, value);
}

extern ScriptState D_801084FC;

/* Restarts the current animation script and applies its first entry. */
void func_80100D24(u8 *actor) {
    s32 value;

    D_801084FC.frame = 0;
    value = func_8002D404(*D_801084FC.entry, 0x33, 0x37, 5);
    func_8002D320(*(void **)(actor + 0x88), 0x120011, value);
}

INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80100D80);

struct SCENE_WORK;
extern struct SCENE_WORK Scene_work;
extern FaceCue *D_80108504, *D_80108508;
extern u8 *D_80102BFC[], *D_80102C20[];
extern ScriptState D_801084F4, D_801084FC;
void func_80100D80(void *);

/* Start the next frame list of either track when its cue comes up, then update the face. */
void func_80100EA8(void *actor) {
    CueScene *scene = (CueScene *)&Scene_work;

    if (*(u8 *)&D_80108504->scene != 0xFF && D_80108504->scene == scene->scene &&
        D_80108504->time == scene->time) {
        D_801084F4.entry = D_80102BFC[D_80108504->frames];
        func_80100CC8(actor);
        D_80108504++;
    }
    if (*(u8 *)&D_80108508->scene != 0xFF && D_80108508->scene == scene->scene &&
        D_80108508->time == scene->time) {
        D_801084FC.entry = D_80102C20[D_80108508->frames];
        func_80100D24(actor);
        D_80108508++;
    }
    func_80100D80(actor);
}

void func_8002F9C4(s32, s32);
extern FaceCue D_80102C54;
extern FaceCue D_80102C8C;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100FF0(u8 *work) {
    func_8002F9C4((s32)work, 0);
    M2C_FIELD(work, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(work, s32 *, 0x15C) = 0x42100200;
    D_80108504 = &D_80102C54;
    D_80108508 = &D_80102C8C;
    M2C_FIELD(work, u8 *, 8) = (u8) (M2C_FIELD(work, u8 *, 8) + 1);
}

void func_800322A8(void *, s32, s32);

/* On the first step, starts animation 1 and advances. */
void func_80101064(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 1, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 2 and advances. */
void func_801010B0(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 2, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 3 and advances. */
void func_801010FC(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 3, 0);
        actor[0xA]++;
    }
}

extern s32 (*D_80102CE8[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101148(u8 *work) {
    D_80102CE8[M2C_FIELD(work, u8 *, 9)]();
    if (M2C_FIELD(work, s8 *, 0xD) == 0) {
        func_80030150(work + 0x1C, work + 0x14);
        func_80032488(work);
    }
    func_80100EA8(work);
}

void func_80100FF0(u8 *work);
void func_80101148(u8 *work);

/* Runs the setup on the first frame and the update on every frame. */
void func_801011B8(u8 *work) {
    if (work[0x8] == 0) {
        func_80100FF0(work);
    }
    func_80101148(work);
}

extern ScriptState D_8010850C;

/* Restarts the current animation script and applies its first entry. */
void func_801011FC(u8 *actor) {
    s32 value;

    D_8010850C.frame = 0;
    value = func_8002D404(*D_8010850C.entry, 0x2A, 0x40, 6);
    func_8002D320(*(void **)(actor + 0x88), 0x110010, value);
}

extern ScriptState D_80108514;

/* Restarts the current animation script and applies its first entry. */
void func_80101258(u8 *actor) {
    s32 value;

    D_80108514.frame = 0;
    value = func_8002D404(*D_80108514.entry, 0x2A, 0x40, 6);
    func_8002D320(*(void **)(actor + 0x88), 0x130012, value);
}

INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_801012B4);

struct SCENE_WORK;
extern struct SCENE_WORK Scene_work;
extern FaceCue *D_8010851C, *D_80108520;
extern u8 *D_80102DD0[], *D_80102DD0[];
extern ScriptState D_8010850C, D_80108514;
void func_801012B4(void *);

/* Start the next frame list of either track when its cue comes up, then update the face. */
void func_801013DC(void *actor) {
    CueScene *scene = (CueScene *)&Scene_work;

    if (*(u8 *)&D_8010851C->scene != 0xFF && D_8010851C->scene == scene->scene &&
        D_8010851C->time == scene->time) {
        D_8010850C.entry = D_80102DD0[D_8010851C->frames];
        func_801011FC(actor);
        D_8010851C++;
    }
    if (*(u8 *)&D_80108520->scene != 0xFF && D_80108520->scene == scene->scene &&
        D_80108520->time == scene->time) {
        D_80108514.entry = D_80102DD0[D_80108520->frames];
        func_80101258(actor);
        D_80108520++;
    }
    func_801012B4(actor);
}

INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80101524);

/* On the first step, starts animation 1 and advances. */
void func_801015A0(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 1, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 2 and advances. */
void func_801015EC(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 2, 0);
        actor[0xA]++;
    }
}

M2C_UNK func_8002FEA4(void *, M2C_UNK, M2C_UNK, M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101638(void *arg0) {
    u8 temp_v0;
    u8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 0xA);
    switch (temp_v1) {                              /* irregular */
    case 0:
        M2C_FIELD(arg0, u8 *, 0xC) = 0U;
        func_800322A8(arg0, 3, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
        return;
    case 1:
        temp_v0 = M2C_FIELD(arg0, u8 *, 0xC) + 1;
        M2C_FIELD(arg0, u8 *, 0xC) = temp_v0;
        if ((s8) temp_v0 == 0x18) {
            M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
        }
        func_8002FEA4(arg0, 0x1A, 0, 0);
        return;
    }
}

/* On the first step, starts animation 4 and advances. */
void func_801016E4(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 4, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 5 and advances. */
void func_80101730(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 5, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 6 and advances. */
void func_8010177C(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 6, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 7 and advances. */
void func_801017C8(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 7, 0);
        actor[0xA]++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80101814);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80101898);
extern s32 (*D_80102E88[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010191C(u8 *work) {
    D_80102E88[M2C_FIELD(work, u8 *, 9)]();
    if (M2C_FIELD(work, s8 *, 0xD) == 0) {
        func_80030150(work + 0x1C, work + 0x14);
        func_80032488(work);
    }
    func_801013DC(work);
}

void func_80101524(u8 *work);
void func_8010191C(u8 *work);

/* Runs the setup on the first frame and the update on every frame. */
void func_8010198C(u8 *work) {
    if (work[0x8] == 0) {
        func_80101524(work);
    }
    func_8010191C(work);
}

INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_801019D0);

/* On the first step, starts animation 16 and advances. */
void func_80101A20(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 16, 0);
        actor[0xA]++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101A6C(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        func_800322A8(arg0, 0, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

M2C_UNK func_80030150(u8 *, u8 *);
M2C_UNK func_80032488(u8 *);
extern s32 (*D_80102EAC[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101AB8(u8 *work) {
    D_80102EAC[M2C_FIELD(work, u8 *, 9)]();
    if (M2C_FIELD(work, s8 *, 0xD) == 0) {
        func_80030150(work + 0x1C, work + 0x14);
        func_80032488(work);
    }
}

void func_801019D0(u8 *work);
void func_80101AB8(u8 *work);

/* Runs the setup on the first frame and the update on every frame. */
void func_80101B20(u8 *work) {
    if (work[0x8] == 0) {
        func_801019D0(work);
    }
    func_80101AB8(work);
}

/* Move the actor forward at a fixed speed. */
void func_80101B64(void *work) {
    func_8002FEA4(work, 0x100, 0, 0);
}

INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80101B8C);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80101B94);
INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80101C40);
s32 rsin(s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101C90(void *arg0) {
    u8 temp_v0;
    u8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 0xA);
    switch (temp_v1) {                              /* irregular */
    case 1:
        break;
    case 0:
        func_800322A8(arg0, 1, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
        break;
    case 2:
        M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 0xFFFF0000);
        break;
    }
    temp_v0 = M2C_FIELD(arg0, u8 *, 0xC) + 1;
    M2C_FIELD(arg0, u8 *, 0xC) = temp_v0;
    M2C_FIELD(arg0, s32 *, 0x20) = (s32) (rsin((s32) (temp_v0 << 0x18) >> 0x13) * 0xA0);
}

M2C_UNK func_80030150(u8 *, u8 *);
M2C_UNK func_80032488(u8 *);
extern s32 (*D_80102EBC[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101D4C(u8 *work) {
    D_80102EBC[M2C_FIELD(work, u8 *, 9)]();
    if (M2C_FIELD(work, s8 *, 0xD) == 0) {
        func_80030150(work + 0x1C, work + 0x14);
        func_80032488(work);
    }
}

void func_80101C40(u8 *work);
void func_80101D4C(u8 *work);

/* Runs the setup on the first frame and the update on every frame. */
void func_80101DB4(u8 *work) {
    if (work[0x8] == 0) {
        func_80101C40(work);
    }
    func_80101D4C(work);
}

INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80101DF8);
s32 rsin(s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101E80(void *arg0) {
    u8 temp_v0;
    u8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 0xA);
    switch (temp_v1) {                              /* irregular */
    case 1:
        break;
    case 0:
        func_800322A8(arg0, 0, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
        break;
    case 2:
        M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 0xFFFF0000);
        break;
    }
    temp_v0 = M2C_FIELD(arg0, u8 *, 0xC) + 1;
    M2C_FIELD(arg0, u8 *, 0xC) = temp_v0;
    M2C_FIELD(arg0, s32 *, 0x20) = (s32) (rsin((s32) (temp_v0 << 0x18) >> 0x13) * 0xA0);
}

M2C_UNK func_80030150(u8 *, u8 *);
M2C_UNK func_80032488(u8 *);
extern s32 (*D_80102EC0[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101F3C(u8 *work) {
    D_80102EC0[M2C_FIELD(work, u8 *, 9)]();
    if (M2C_FIELD(work, s8 *, 0xD) == 0) {
        func_80030150(work + 0x1C, work + 0x14);
        func_80032488(work);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST15/../../../asm/ST15/ovl0__progbin_r3_st15.bin/nonmatchings/Code80100034", func_80101FA4);

void func_80102080(u8 *work) {
    D_8010318C[work[0x8]](work);
}

extern u16 D_800AD168[];
extern PaletteStep *D_8010307C[];

/* Starts the palette animation chosen by the actor kind. */
void func_801020BC(PaletteAnim *anim) {
    PaletteStep *step;

    anim->steps = anim->step = D_8010307C[anim->kind];
    anim->duration = anim->step->duration;
    step = anim->steps;
    anim->timer = 0;
    anim->to = &D_800AD168[step->paletteLow + (step->paletteHigh << 8)];
    if (func_801023B4(anim) != 0) {
        Close_EVE_WORK(anim);
    }
    anim->pad4[4] = 1;
}

s32 func_801023B4(PaletteAnim *anim);
void func_801021C0(PaletteAnim *anim);
void Close_EVE_WORK(void *work);

/* Advances the timer. When the delay has passed and func_801023B4 reports the
 * end, closes the work. The per-frame update runs either way. */
void func_80102158(SequenceWork *work) {
    work->timer++;
    if (work->timer > work->delay && func_801023B4(work)) {
        Close_EVE_WORK(work);
    }
    func_801021C0((PaletteAnim *)work);
}

extern PaletteTarget D_801030E8[];

void func_801021C0(PaletteAnim *anim) {
    s32 first = D_801030E8[anim->kind].first;
    u16 blend = D_801030E8[anim->kind].blend;
    s32 count = D_801030E8[anim->kind].count;

    writePalette(anim, first, blend, count);
}

extern u16 D_800AD168[];

/* Advance a palette animation to its next step. Returns -1 once it has ended. */
s32 func_801023B4(PaletteAnim *anim) {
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


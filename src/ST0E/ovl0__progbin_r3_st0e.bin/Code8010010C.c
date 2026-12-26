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

extern s8 D_800C1B62;
extern s8 D_800C1B61;
extern u8 D_800989F8[];
extern void (**D_8010FF04[])(void *);
/* Run the current script step. */
void func_8010031C(void) {
    D_8010FF04[D_800C1B62][D_800C1B61](&D_800989F8);
}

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
extern void (*D_80110150[])(u8 *);

/* Runs the current step, then updates the actor and its face. */
void func_80100B38(u8 *actor) {
    WideFaceAnim *face = (WideFaceAnim *)(actor + 0x500);

    D_80110150[actor[9]](actor);
    if (*(s8 *)(actor + 0xD) == 0) {
        func_80032488((UpdateActor *)actor);
    }
    func_801010D8(actor, face);
}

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

void func_8002F9C4(u8 *, s32);
void func_80036478(u8 *, s32, s32);
typedef struct { u8 b[8]; } Bytes8_80106974;
void func_80101E6C(Bytes8_80106974 *, s32, s32, s32, s32);
extern u8 **D_80098844;
extern u8 D_801102B0[];
extern u8 D_801102BC[];

/* Initialises the actor, its trail point offset and its health-like value. */
void func_801012F0(u8 *actor) {
    Bytes8_80106974 out;
    s32 value;

    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s16 *)(actor + 0x64) = 0x40;
    actor[0] |= 6;
    func_8002F9C4(actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x200;
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s32 *)(actor + 0x20) = (*(s16 *)(actor + 0x16) = func_80048E6C(actor)) << 16;
    *(void **)(actor + 0x78) = D_801102BC;
    *(void **)(actor + 0x10) = D_801102B0;
    *(s16 *)(actor + 0x44) = 0xA;
    *(s16 *)(actor + 0x46) = 0;
    *(s16 *)(actor + 0x48) = 0;
    actor[0x74] = 0;
    *(s16 *)(actor + 0x308) = 0;
    *(Bytes8_80106974 *)(actor + 0x310) = *(Bytes8_80106974 *)(actor + 0x14);
    *(s16 *)(actor + 0x318) = -0x30;
    *(s16 *)(actor + 0x31A) = -0x48;
    *(s16 *)(actor + 0x31E) = 0x48;
    *(s16 *)(actor + 0x31C) = 0;
    *(s32 *)(actor + 0x30C) = 0x08880000;
    *(s16 *)(actor + 0x30A) = 0;
    func_80036478(actor + 0x328, 0, -0x60);
    func_80101E6C(&out, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x318), *(s16 *)(actor + 0x31A), *(s16 *)(actor + 0x31C));
    *(Bytes8_80106974 *)(actor + 0x310) = out;
    *(u16 *)(actor + 0x310) += *(u16 *)(actor + 0x14);
    *(u16 *)(actor + 0x312) += *(u16 *)(actor + 0x16);
    *(u16 *)(actor + 0x314) += *(u16 *)(actor + 0x18);
    value = D_80098844[actor[2]][8];
    actor[9] = 0;
    *(s16 *)(actor + 0x6E) = value;
    *(s16 *)(actor + 0xB0) = value;
    *(s16 *)(actor + 0xB2) = value;
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010148C);
/* Actor update: records the previous action, runs the state routine, then sends the sprite and clears a timer. */
extern s32 (*D_8011029C[])();

void func_801018C4(UpdateActor *arg0) {
    u8 *s1;
    u16 flags;

    arg0->prevAction = arg0->action;
    s1 = (u8 *)arg0 + 0x308;
    arg0->x15E = 0x4210;
    if (arg0->routine != 0) {
        if (func_8003648C((u8 *)arg0 + 0x328, arg0) != 0) {
            flags = *(u16 *)s1 | 1;
        } else {
            flags = *(u16 *)s1 & 0xFFFE;
        }
        *(u16 *)((u8 *)arg0 + 0x308) = flags;
    }
    D_8011029C[arg0->routine](arg0);
    if (arg0->routine == 0) {
        func_80051B68(arg0, 1, -1, 0x01000000);
    } else {
        func_800341BC(s1 + 8, *(s16 *)(s1 + 0x16), 0, 0x8000, arg0->x1, s1 + 0x18, *(s32 *)(s1 + 4), 0, 0);
    }
    if (arg0->prevAction == arg0->action) {
        func_80032488(arg0);
    }
    *(s32 *)(s1 + 0x18) = 0;
}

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
extern u8 D_801102EC[];
void func_8003354C(void *);
void func_801028BC(void *);

/* Initialises the enemy from its kind table and picks its opening routine. */
void func_80102724(u8 *actor) {
    u8 *state;

    func_8003354C(actor);
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    actor[0] |= 2;
    func_8002F9C4(actor, 0);
    *(s32 *)(actor + 0x158) = 0x01000100;
    *(s32 *)(actor + 0x15C) = 0x100;
    *(void **)(actor + 0x78) = D_801102EC;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x70) = 0;
    *(s32 *)(actor + 0x74) = 0;
    actor[0x386] = 0;
    actor[0x73] = D_80098844[actor[2]][0xA];
    *(s16 *)(actor + 0xC8) = D_80098844[actor[2]][0xB];
    actor[0x1DC] = 0;
    *(s16 *)(actor + 0x1D8) = 0;
    actor[0x1DD] = 0x1E;
    actor[0x67] = 0;
    actor[0xCA] = 0;
    func_80036478(actor + 0x368, 5, -0x60);
    state = actor + 0x348;
    *(s16 *)(actor + 0xB2) = *(s16 *)(actor + 0xB0) = *(s16 *)(actor + 0x6E) = D_80098844[actor[2]][8] << 4;
    actor[8] = 1;
    if (actor[3] == 0) {
        *(s16 *)(actor + 0x44) = 0x50;
        actor[9] = 0;
        actor[0xA] = 0;
        actor[0xF] = 0;
        actor[0xAC] = 1;
        actor[0x385] = 0x78;
        actor[0x384] = 0;
    } else {
        actor[8] = 3;
        *(s16 *)(actor + 0x44) = 0x1E0;
        actor[0xAC] = 0;
        actor[0x385] = 0x78;
        actor[0x384] = 0;
    }
    *(s16 *)(actor + 0x15E) = 0x4210;
    *(s16 *)(actor + 0x4E) = 0x30;
    func_800322A8(actor, actor[0xAC], 0);
    *(s32 *)(state + 8) = 0;
    func_801028BC(actor);
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801028BC);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801031D0);
/* Mode check: reset to the held state when the timer is low or the mode is 0x21D, else run the common update; a type-2 actor clears its flag. */
extern u16 D_800C1B60;

void func_801031F0(UpdateActor *arg0) {
    u8 *s1;

    s1 = (u8 *)arg0 + 0x64;
    if (*(u32 *)((u8 *)arg0 + 0x80) <= 0x80000 || D_800C1B60 == 0x21D) {
        *((u8 *)arg0 + 0x8) = 1;
        *((u8 *)arg0 + 0x9) = 5;
        *((u8 *)arg0 + 0xA) = 0;
        *((u8 *)arg0 + 0xAC) = 6;
        func_800322A8(arg0, 6, 0);
        *((u8 *)arg0 + 0xCA) = *((u8 *)arg0 + 0xCA) | 0x40;
    } else {
        func_80032488(arg0);
    }
    if (*((u8 *)arg0 + 0x3) == 2) {
        *(s16 *)((u8 *)arg0 + 0x15E) = -0x8000;
        s1[2] = 0;
        s1[1] = 0;
        s1[0] = 0;
    }
}

extern void (*D_8011032C[])(u8 *);
/* Run the current state, then fade the colour of variant 2. */
void func_801032AC(u8 *actor) {
    u16 r;
    u16 g;
    u16 b;

    D_8011032C[actor[0xA]](actor);
    if (actor[3] == 2) {
        r = actor[0x64] & 0x1F;
        g = actor[0x65] & 0x1F;
        b = actor[0x66] & 0x1F;
        M2C_FIELD(actor, u16 *, 0x15E) = r | (g << 5) | (b << 0xA);
        actor[0x64] -= 4;
        actor[0x65] -= 4;
        if ((s8) actor[0x64] < 0) {
            actor[0x64] = 0;
            actor[0x65] = 0;
            M2C_FIELD(actor, u16 *, 0x15E) |= 0x8000;
        }
        if (M2C_FIELD(actor, s16 *, 0x15E) & 0x8000) {
            if ((s8) --actor[0x66] < 0) {
                actor[0x66] = 0;
            }
        }
    }
}

s32 func_80103674(void *);

/* Walk; turn around when blocked, or stop at the end of a walk cycle. */
void func_80103398(u8 *work) {
    s32 unused[1];

    if (M2C_FIELD(work, s32 *, 0xC4) & 0xF00) {
        M2C_FIELD(work, s16 *, 0x380) = (M2C_FIELD(work, u16 *, 0x56) + 0x800) & 0xFFF;
        work[0xA] = 5;
        if (M2C_FIELD(work, s16 *, 0x56) > M2C_FIELD(work, s16 *, 0x380)) {
            work[0xAC] = 0xE;
        } else {
            work[0xAC] = 0xD;
        }
        func_800322A8(work, work[0xAC], 0);
        func_80103674(work);
        return;
    }
    func_8002FEA4((void *)work, M2C_FIELD(work, s16 *, 0x44), 0, 0);
    if (M2C_FIELD(work, s8 *, 0x385) == 0) {
        if (M2C_FIELD(work, s8 *, 0xA6) == 1) {
            if (!(M2C_FIELD(work, u16 *, 0x1DA) & 1)) {
                if (M2C_FIELD(work, s8 *, 0xF) == 0) {
                    work[0x384]++;
                }
                if (work[0x384] != 1) {
                    work[0x385] = 0x78;
                    work[0xF] = 0;
                    return;
                }
            }
            work[0xA] = 3;
            M2C_FIELD(work, s8 *, 0xD) = -0x80;
            work[0xE] = 0;
            work[0xF] = 3;
            M2C_FIELD(work, ActorVector *, 0x378) = M2C_FIELD(work, ActorVector *, 0x14);
            M2C_FIELD(work, u16 *, 0x380) = M2C_FIELD(work, u16 *, 0x56);
            work[0x385] = 0xA;
            work[0x384] = 0;
        }
    } else {
        M2C_FIELD(work, s8 *, 0x385)--;
    }
}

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

/* Picks the turning motion from a status bit. */
void func_801035EC(u8 *actor) {
    actor[0xA] = 1;
    actor[0x385] = 0xA;
    if (*(u16 *)(actor + 0x1DA) & 1) {
        actor[0xE] = 0;
        actor[0xAC] = 0xD;
    } else {
        actor[0xE] = 1;
        actor[0xAC] = 0xE;
    }
    func_800322A8(actor, actor[0xAC], 0);
}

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

extern M2C_UNK D_800B51C4;

/* Turn toward the player until the wait ends, then start walking. */
void func_8010397C(u8 *work) {
    s8 state;

    M2C_FIELD(work, s8 *, 0x387) = 1;
    if (M2C_FIELD(work, s8 *, 0x385) != 0) {
        M2C_FIELD(work, s8 *, 0x385)--;
        M2C_FIELD(work, u16 *, 0x56) = (M2C_FIELD(work, u16 *, 0x56) + func_80031BEC(work + 0x14, &D_800B51C4, M2C_FIELD(work, s16 *, 0x56), 0x80)) & 0xFFF;
    } else {
        state = 2;
        work[0xAC] = state;
        func_800322A8(work, 2, 0);
        if (work[3] == 2) {
            work[0x387] = 7;
            work[0x64] = 0;
            work[0x65] = 0;
            work[0x66] = 0;
        }
        M2C_FIELD(work, s16 *, 0x44) = 0x1E0;
        work[0xA] = state;
        M2C_FIELD(work, s16 *, 0x382) = 0x10;
    }
}

s32 func_80031DCC(void *, s32, s32, void *, s32, s32);
void func_80103710(void *);
void func_80103BB4(u8 *);
void func_80103CDC(void *);
extern u8 D_800B51CC[];
extern s16 D_800B5206;
/* Watch for the player and pick the attack while the timer runs. */
void func_80103A44(u8 *actor) {
    if ((func_80031DCC(actor + 0x1C, *(s16 *) (actor + 0x56), 0x400, D_800B51CC, D_800B5206, 0x400) == 0 ||
         actor[0x1DE] == 0)) {
        if (actor[3] == 2 && actor[0x1DE] == 0) {
            actor[9] = 5;
            actor[0xA] = 0;
            actor[0xAC] = 6;
            func_800322A8(actor, 6, 0);
            actor[0xCA] |= 0x40;
        } else {
            actor[0xA] = 3;
            actor[0x385] = 0x14;
            actor[0xCB] = 0;
            actor[0xCA] |= 0x80;
            func_80103BB4(actor);
        }
    } else {
        actor[0x1DE]--;
        if (*(u32 *) (actor + 0x80) <= 0x1387F) {
            actor[0xAC] = 4;
            actor[9] = 2;
            actor[0xCA] |= 2;
            func_800322A8(actor, actor[0xAC], 0);
            Sound_call2(0x15B, actor + 0x14);
            *(u16 *) (actor + 0xC8) = D_80098844[actor[2]][0xC];
            func_80103CDC(actor);
        } else {
            func_80103710(actor);
        }
    }
}

/* Turns back on hitting a wall, otherwise keeps moving. */
void func_80103BB4(u8 *actor) {
    if (*(s32 *)(actor + 0xC4) & 0xF00) {
        *(s16 *)(actor + 0x44) = 0x50;
        actor[0xA] = 5;
        actor[9] = 0;
        *(s16 *)(actor + 0x380) = (*(u16 *)(actor + 0x56) + 0x800) & 0xFFF;
        if (*(s16 *)(actor + 0x380) < *(s16 *)(actor + 0x56)) {
            actor[0xAC] = 0xE;
        } else {
            actor[0xAC] = 0xD;
        }
        func_800322A8(actor, actor[0xAC], 0);
        func_80103674(actor);
    } else if (*(s8 *)(actor + 0x385) != 0) {
        func_8002FEA4(actor, *(s16 *)(actor + 0x44), 0, 0);
        actor[0x385]--;
    } else if (*(s8 *)(actor + 0xA6) != 1) {
        func_8002FEA4(actor, *(s16 *)(actor + 0x44), 0, 0);
    } else {
        actor[9] = 0;
        *(s16 *)(actor + 0x44) = 0x50;
    }
}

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

/* On animation end, choose the next state for this variant. */
void func_80103F90(u8 *actor) {
    u8 *state = actor + 0x348;
    u8 *motion = actor + 0xC4;

    if (*(s8 *) (actor + 0xA7) == -1) {
        actor[0x386] = 0x3C;
        if (actor[3] != 2) {
            actor[9] = 0;
            actor[0xA] = 6;
        } else {
            actor[9] = 8;
            actor[0xA] = 0;
        }
        if (motion[6] & 0x80) {
            motion[7] = 0;
            motion[6] |= 0x80;
        }
        *(s16 *) (state + 0x3A) = 0x10;
        actor[0xAC] = 1;
        func_800322A8(actor, 1, 0);
    }
}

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
extern s32 (*D_80110384[])();

/* Run the state handler, then fade the actor's tint out step by step. */
void func_80104980(u8 *work) {
    s8 delay;

    D_80110384[work[0xA]]();
    delay = M2C_FIELD(work, s8 *, 0x387);
    if (delay == 0) {
        M2C_FIELD(work, s16 *, 0x15E) = (M2C_FIELD(work, s8 *, 0x64) & 0x1F) | ((M2C_FIELD(work, s8 *, 0x65) & 0x1F) << 5) | ((M2C_FIELD(work, s8 *, 0x66) & 0x1F) << 10);
        M2C_FIELD(work, s8 *, 0x64) -= 4;
        M2C_FIELD(work, s8 *, 0x65) -= 4;
        if (M2C_FIELD(work, s8 *, 0x64) < 0) {
            M2C_FIELD(work, s8 *, 0x64) = 0;
            M2C_FIELD(work, s8 *, 0x65) = 0;
            M2C_FIELD(work, s16 *, 0x15E) |= 0x8000;
        }
        if (M2C_FIELD(work, s16 *, 0x15E) & 0x8000) {
            if (--M2C_FIELD(work, s8 *, 0x66) < 0) {
                M2C_FIELD(work, s8 *, 0x66) = 0;
            }
        }
    } else {
        M2C_FIELD(work, s8 *, 0x387) = delay - 1;
        M2C_FIELD(work, s16 *, 0x15E) = 0x4210;
    }
}

/* Starts the hit reaction on the side chosen by a status bit and tints the actor. */
void func_80104A80(u8 *actor) {
    u8 *state = actor + 0x348;
    u8 *tint = actor + 0x64;

    if (*(u16 *)(actor + 0x1DA) & 1) {
        actor[0xAC] = 0xD;
        func_800322A8(actor, 0xD, 0);
        actor[0xE] = 0;
        *(u16 *)(actor + 0x380) = *(u16 *)(actor + 0x56);
    } else {
        actor[0xAC] = 0xE;
        func_800322A8(actor, 0xE, 0);
        actor[0xE] = 1;
        *(u16 *)(actor + 0x380) = *(u16 *)(actor + 0x56);
    }
    actor[0xA] = 1;
    state[0x3F] = 1;
    tint[0] = 0x10;
    tint[1] = 0x10;
    tint[2] = 0x10;
}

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
/* Turn toward the stored heading, then switch state when it is reached. */
void func_80104C94(u8 *actor) {
    s16 heading = *(s16 *) (actor + 0x56);
    s16 target = *(s16 *) (actor + 0x380);

    if (heading == target) {
        *(s16 *) (actor + 0x44) = 0x50;
        actor[9] = 0;
        actor[0xA] = 0;
        actor[0xF] = 0;
        actor[0x384] = 0;
        actor[0xAC] = 1;
        actor[0xCA] &= 0xFE;
        func_800322A8(actor, 1, 0);
    } else if (target < heading) {
        *(s16 *) (actor + 0x56) = heading - 0x80;
    } else {
        *(s16 *) (actor + 0x56) = heading + 0x80;
    }
    *(u16 *) (actor + 0x56) &= 0xFFF;
}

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

extern u8 D_80110480[];
/* Set up the hovering actor and measure its height above the floor. */
void func_80106E9C(u8 *actor) {
    u8 *part = actor + 0xCC;
    s32 ground;

    actor[0] |= 6;
    func_8002F9C4((s32) actor, 0);
    *(u8 **) (actor + 0x78) = D_80110480;
    actor[0x74] = 1;
    actor[0xC] = 0;
    *(s16 *) (actor + 0x44) = 0;
    *(s16 *) (actor + 0x56) = rand() & 0xFFF;
    *(s32 *) (actor + 0xB4) = 0x808080;
    *(s32 *) (actor + 0xE4) = 0x02000000;
    ((void (*)(void *, s32, s32)) func_80036478)(part, 1, -0x60);
    *(s32 *) (actor + 0xEC) = 0;
    *(s32 *) (actor + 0xE8) = 0;
    *(s16 *) (actor + 0xDC) = rand() & 0xFFF;
    ground = func_80048E6C(actor);
    *(s16 *) (actor + 0xDE) = ground;
    if ((s16) ground - 0x82 < *(s16 *) (actor + 0x16)) {
        *(s16 *) (actor + 0x16) = ground - 0x82;
        *(s16 *) (actor + 0xE0) = 0x82;
    } else {
        *(s16 *) (actor + 0xE0) = *(s16 *) (actor + 0x16) - ground;
    }
    *(s16 *) (part + 0x16) = -0x82;
    actor[8]++;
}

void func_80030150(void *, void *);
s32 rsin(s32);

/* Slow to a stop while bobbing and turning, keeping level with the ground. */
void func_80106F9C(u8 *work) {
    u8 *st = work + 0xCC;
    s16 floor;
    s16 diff;

    if (func_80106E54((s32)work) != 0) {
        work[9] = 1;
        M2C_FIELD(work, s16 *, 0x46) = 0;
        M2C_FIELD(work, u16 *, 0x66) = M2C_FIELD(work, u16 *, 0x56);
    }
    M2C_FIELD(work, s16 *, 0xDC) += 0x22;
    M2C_FIELD(work, s32 *, 0x20) = ((M2C_FIELD(work, s16 *, 0xDE) + M2C_FIELD(work, s16 *, 0xE0)) << 16) + rsin(M2C_FIELD(work, s16 *, 0xDC)) * 0x190;
    M2C_FIELD(work, u16 *, 0x56) = (M2C_FIELD(work, u16 *, 0x56) + 0x14) & 0xFFF;
    M2C_FIELD(work, s16 *, 0x44) -= 5;
    if (M2C_FIELD(work, s16 *, 0x44) < 0) {
        M2C_FIELD(work, s16 *, 0x44) = 0;
    }
    func_8002FFC4(work + 0x14, work + 0x1C, M2C_FIELD(work, s16 *, 0x66), M2C_FIELD(work, s16 *, 0x44), 0, 0);
    if (func_8004B414((void *)work) == 0) {
        floor = func_80048E6C(work);
        diff = floor - M2C_FIELD(work, u16 *, 0xDE);
        if (diff >= 0 ? diff > 10 : -diff > 10) {
            if (diff >= 0) {
                M2C_FIELD(st, u16 *, 0x12) += 10;
            } else {
                M2C_FIELD(st, u16 *, 0x12) -= 10;
            }
        } else {
            M2C_FIELD(st, u16 *, 0x12) = floor;
        }
        M2C_FIELD(work, s32 *, 0x20) = ((M2C_FIELD(st, s16 *, 0x12) + M2C_FIELD(st, s16 *, 0x14)) << 16) + rsin(M2C_FIELD(st, s16 *, 0x10)) * 0x190;
        func_80030150(work + 0x1C, work + 0x14);
    }
}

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
/* Runs the state routine, then rebuilds the pose matrix at 0x8C from the rotation at 0x54 with unit scale 0x1000. */
extern s32 (*D_801104EC[])();
void RotMatrixYXZ(void *, void *);

void func_801082D8(void *arg0) {
    s32 scale[3];

    D_801104EC[*((u8 *)arg0 + 8)](arg0);
    RotMatrixYXZ((u8 *)arg0 + 0x54, (u8 *)arg0 + 0x8C);
    scale[0] = 0x1000;
    scale[1] = 0x1000;
    scale[2] = 0x1000;
    ScaleMatrix((s32)((u8 *)arg0 + 0x8C), scale);
}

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
/* Runs the state routine, then rebuilds the pose matrix at 0x18 from the rotation at 0x30 with unit scale 0x1000. */
extern s32 (*D_8011065C[])();

void func_8010B1A8(void *arg0) {
    s32 scale[3];

    D_8011065C[*((u8 *)arg0 + 8)](arg0);
    RotMatrixYXZ((u8 *)arg0 + 0x30, (u8 *)arg0 + 0x18);
    scale[0] = 0x1000;
    scale[1] = 0x1000;
    scale[2] = 0x1000;
    ScaleMatrix((s32)((u8 *)arg0 + 0x18), scale);
}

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
/* Runs the state routine, then rebuilds the pose matrix at 0x18 from the rotation at 0x2c with unit scale 0x1000. */
extern s32 (*D_801106BC[])();

void func_8010BD90(void *arg0) {
    s32 scale[3];

    D_801106BC[*((u8 *)arg0 + 9)](arg0);
    RotMatrixYXZ((u8 *)arg0 + 0x2c, (u8 *)arg0 + 0x18);
    scale[0] = 0x200;
    scale[1] = 0x200;
    scale[2] = 0x200;
    ScaleMatrix((s32)((u8 *)arg0 + 0x18), scale);
}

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
s32 func_80048C60(u16 *);

/* Start opening once the event flag is set or the carried object changes. */
void func_8010D250(u8 *work) {
    if (Sce_flag_test(0x7B0) != 0) {
        if (Sce_flag_test(0x7B1) == 0) {
        work[0xB] = 0x10;
        M2C_FIELD(work, s32 *, 0x18) = 0x1000;
        M2C_FIELD(work, s32 *, 0x1C) = 0;
        M2C_FIELD(work, s32 *, 0x20) = 0x1000;
        M2C_FIELD(work, s32 *, 0x24) = 0;
        M2C_FIELD(work, s32 *, 0x28) = 0x1000;
        M2C_FIELD(work, s16 *, 0x18) = 0;
        work[8]++;
        RotMatrixY(M2C_FIELD(work, s8 *, 0xC) << 0xA, work + 0x18);
        work[0] |= 2;
        Sce_flag_on(0x7B2);
        Sound_call2(0x106, work + 0x38);
        }
    } else if (M2C_FIELD(work, s32 *, 0x44) != func_80048C60(&D_800B51C4)) {
        work[0xB] = 0x10;
        M2C_FIELD(work, s32 *, 0x18) = 0x1000;
        M2C_FIELD(work, s32 *, 0x1C) = 0;
        M2C_FIELD(work, s32 *, 0x20) = 0x1000;
        M2C_FIELD(work, s32 *, 0x24) = 0;
        M2C_FIELD(work, s32 *, 0x28) = 0x1000;
        M2C_FIELD(work, s16 *, 0x18) = 0;
        work[8]++;
        RotMatrixY(M2C_FIELD(work, s8 *, 0xC) << 0xA, work + 0x18);
        work[0] |= 2;
        Sce_flag_on(0x7B2);
        Sound_call2(0x106, work + 0x38);
        Sce_flag_off(0x7B1);
    }
}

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

#include "stage_texture_scroll.h"
extern ScrollEntry D_80110C1C[];
extern u8 *D_80098934;
s32 func_8007C8A8(void *, ScrollRect *, s32, s32);

/* Scroll a wrapping texture, at full and half size, by moving video memory. */
void func_8010E424(u8 *work) {
    ScrollRect rect;
    s32 kind = work[3];
    s32 scroll = work[0xA];
    ScrollMovePrim *prim;

    if (Sce_flag_test(D_80110C1C[kind].flag) == 0) {
        return;
    }
    if (M2C_FIELD(work, s8 *, 0xC) != 2) {
        prim = (*(ScrollMovePrim **)0x1F800070)++;
        
        rect.x = D_80110C1C[kind].bigX;
        rect.y = D_80110C1C[kind].bigY + scroll;
        rect.w = 0x10;
        rect.h = 0x40 - scroll;
        func_8007C8A8(prim, &rect, D_80110C1C[kind].bigX, D_80110C1C[kind].bigY - 0x40);
        SCROLL_ADD_PRIM(D_80098934 + 0x88, prim);
        if (scroll != 0) {
            prim = (*(ScrollMovePrim **)0x1F800070)++;
            
            rect.y = D_80110C1C[kind].bigY;
            rect.h = scroll;
            func_8007C8A8(prim, &rect, D_80110C1C[kind].bigX, D_80110C1C[kind].bigY - scroll);
            SCROLL_ADD_PRIM(D_80098934 + 0x88, prim);
        }
    }
    scroll >>= 1;
    if (M2C_FIELD(work, s8 *, 0xC) != 1) {
        prim = (*(ScrollMovePrim **)0x1F800070)++;
        
        rect.x = D_80110C1C[kind].smallX;
        rect.y = D_80110C1C[kind].smallY + scroll;
        rect.w = 8;
        rect.h = 0x20 - scroll;
        func_8007C8A8(prim, &rect, D_80110C1C[kind].smallX, D_80110C1C[kind].smallY - 0x20);
        SCROLL_ADD_PRIM(D_80098934 + 0x88, prim);
        if (scroll != 0) {
            prim = (*(ScrollMovePrim **)0x1F800070)++;
            
            rect.y = D_80110C1C[kind].smallY;
            rect.h = scroll;
            func_8007C8A8(prim, &rect, D_80110C1C[kind].smallX, D_80110C1C[kind].smallY - scroll);
            SCROLL_ADD_PRIM(D_80098934 + 0x88, prim);
        }
    }
    if (work[0xB] != 0) {
        work[0xA] = (work[0xA] + D_80110C1C[kind].speed) & 0x3F;
    } else {
        work[0xA] = (work[0xA] - D_80110C1C[kind].speed) & 0x3F;
    }
}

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

void *func_800317AC(s32);
/* Spawn a follow-up effect in a free slot, then close this one. */
void func_8010ED68(void *work) {
    s32 i;
    u8 *slot;

    for (i = 0x1F; i >= 0; i--) {
        slot = func_800317AC(i);
        if (slot != NULL) {
            slot[0] = 1;
            slot[2] = 0;
            break;
        }
    }
    Close_EVE_WORK(work);
}


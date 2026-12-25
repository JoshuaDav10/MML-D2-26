#include "common.h"
#include "stage_script_state.h"
#include "stage_sequence_work.h"
#include "stage_palette_anim.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_801076FC[])(u8 *);
extern void (*D_80107710[])(u8 *);
extern void (*D_80107994[])(u8 *);
extern void (*D_801079A0[])(u8 *);
extern void (*D_801079AC[])(u8 *);
extern void (*D_801079BC[])(u8 *);
extern void (*D_80107AAC[])(u8 *);
extern void (*D_80107AB8[])(u8 *);
extern void (*D_80107B44[])(u8 *);
extern void (*D_80107E1C[])(u8 *);

extern u8 D_801067A4[];
extern u8 D_80106844[];
extern u8 D_80106864[];
extern u8 D_80106868[];
extern u8 D_8010688C[];
extern u8 D_801068A8[];

/* Points the scene system's scratchpad slots at this stage's tables. */
void func_80100048(void) {
    *(u8 **)0x1F800058 = D_801067A4;
    *(u8 **)0x1F80005C = D_80106844;
    *(u8 **)0x1F800060 = D_80106864;
    *(u8 **)0x1F800064 = D_80106868;
    *(u8 **)0x1F800068 = D_8010688C;
    *(u8 **)0x1F80006C = D_801068A8;
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801000B0);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80100204);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80100238);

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

/* Requests sound sequence `index` of bank 2 and resets the playback state. */
void func_801002C8(u8 index) {
    D_800C356C = -1;
    D_800C356E = 2;
    D_800C356F = index;
    D_800C3560 = 0;
    D_800C3562 = 0;
    D_800C3564 = 0;
    D_800C356A = 0;
    D_800C356D = 0;
    D_800C3571 = 0xFF;
    D_800C3570 = 0xFF;
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_8010032C);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80100450);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80100524);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_8010068C);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80100694);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80100728);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80100828);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80100830);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_8010086C);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80100874);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801008D8);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80100914);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80100950);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80100970);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801009D4);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801009F4);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80100A28);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80100B6C);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80100C90);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80100D78);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80100E74);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80100EA4);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80100EE4);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80100F80);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80100F88);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801010D4);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80101154);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80101240);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801012A0);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801012E8);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80101420);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801014BC);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80101500);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80101588);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801015B0);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_8010176C);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80101800);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_8010189C);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801018DC);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801019DC);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80101B2C);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80101C80);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80101CC0);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80101FD8);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80102040);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80102080);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801020B0);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801021D0);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801021D8);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80102244);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80102258);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80102270);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80102278);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801022CC);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801022F0);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80102330);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80102338);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80102394);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801023C0);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801023F4);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80102450);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80102458);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80102514);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80102538);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_8010262C);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801026E0);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801026E8);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801027A8);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80102830);

void func_80101FD8(u8 *work);
void func_80102830(u8 *work);

/* Runs the setup step first and the update step afterwards. */
void func_80102888(u8 *work) {
    if (work[0x8] == 0) {
        func_80101FD8(work);
    } else {
        func_80102830(work);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801028C8);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80102914);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80102970);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80102990);

extern u8 *D_801075F0[];

extern ScriptState D_8010A5F8;

s32 func_8002D404(u8, s32, s32, s32);
void func_8002D320(void *, s32, s32);

/* Selects an animation script by index and applies its first entry. */
void func_801029F4(u8 *actor, s32 index) {
    s32 value;

    D_8010A5F8.entry = D_801075F0[index];
    D_8010A5F8.frame = 0;
    value = func_8002D404(*D_8010A5F8.entry, 0x2A, 0x33, 6);
    func_8002D320(*(void **)(actor + 0x88), 0x110010, value);
}

extern u8 *D_80107614[];

extern ScriptState D_8010A600;

/* Selects an animation script by index and applies its first entry. */
void func_80102A68(u8 *actor, s32 index) {
    s32 value;

    D_8010A600.entry = D_80107614[index];
    D_8010A600.frame = 0;
    value = func_8002D404(*D_8010A600.entry, 0x2A, 0x33, 6);
    func_8002D320(*(void **)(actor + 0x88), 0x130012, value);
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80102ADC);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80102C44);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80102D54);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80102DDC);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80102E1C);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80102EA4);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80102ED4);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80102F14);

void func_80102F1C(u8 *work) {
    D_801076FC[work[0xa]](work);
}

void func_800322A8(void *, s32, s32);

/* On the first step, starts animation 18 and advances. */
void func_80102F58(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 18, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 19 and advances. */
void func_80102FA4(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 19, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 20 and advances. */
void func_80102FF0(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 20, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 21 and advances. */
void func_8010303C(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 21, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 22 and advances. */
void func_80103088(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 22, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 23 and advances. */
void func_801030D4(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 23, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 24 and advances. */
void func_80103120(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 24, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 25 and advances. */
void func_8010316C(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 25, 0);
        actor[0xA]++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801031B8);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801031F8);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80103230);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80103274);

void func_8010327C(u8 *work) {
    D_80107710[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801032B8);

void func_80102D54(u8 *work);
void func_801032B8(u8 *work);

/* Runs the setup step first and the update step afterwards. */
void func_80103320(u8 *work) {
    if (work[0x8] == 0) {
        func_80102D54(work);
    } else {
        func_801032B8(work);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80103360);

extern u8 *D_8010781C[];

extern ScriptState D_8010A610;

/* Selects an animation script by index and applies its first entry. */
void func_801033A4(u8 *actor, s32 index) {
    s32 value;

    D_8010A610.entry = D_8010781C[index];
    D_8010A610.frame = 0;
    value = func_8002D404(*D_8010A610.entry, 0x33, 0x37, 5);
    func_8002D320(*(void **)(actor + 0x88), 0x110010, value);
}

extern u8 *D_80107844[];

extern ScriptState D_8010A618;

/* Selects an animation script by index and applies its first entry. */
void func_80103418(u8 *actor, s32 index) {
    s32 value;

    D_8010A618.entry = D_80107844[index];
    D_8010A618.frame = 0;
    value = func_8002D404(*D_8010A618.entry, 0x33, 0x37, 5);
    func_8002D320(*(void **)(actor + 0x88), 0x130012, value);
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_8010348C);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801035F4);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80103704);

/* On the first step, starts animation 1 and advances. */
void func_80103788(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 1, 0);
        actor[0xA]++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801037D4);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80103818);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80103850);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_8010388C);

/* On the first step, starts animation 7 and advances. */
void func_80103894(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 7, 0);
        actor[0xA]++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801038E0);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80103934);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80103988);

void func_80103990(u8 *work) {
    D_80107994[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801039CC);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80103A20);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80103A74);

void func_80103A7C(u8 *work) {
    D_801079A0[work[0xa]](work);
}

/* On the first step, starts animation 5 and advances. */
void func_80103AB8(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 5, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 6 and advances. */
void func_80103B04(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 6, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 7 and advances. */
void func_80103B50(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 7, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 8 and advances. */
void func_80103B9C(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 8, 0);
        actor[0xA]++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80103BE8);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80103C28);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80103C58);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80103C98);

void func_80103CA0(u8 *work) {
    D_801079AC[work[0xa]](work);
}

void func_80103CDC(u8 *work) {
    D_801079BC[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80103D18);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80103D8C);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80103F08);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80103F5C);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80103FEC);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80104070);

void func_801040D8(u8 *work) {
    D_80107AAC[work[0x9]](work);
}

void func_80103F08(u8 *work);

/* Runs the setup step first and the update step afterwards. */
void func_80104114(u8 *work) {
    if (work[0x8] == 0) {
        func_80103F08(work);
    } else {
        func_801040D8(work);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80104154);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80104184);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80104210);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80104244);

void func_80104264(u8 *work) {
    D_80107AB8[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801042A0);

void func_80031988(void *work);
void func_801042A0(u8 *work);

/* Kind 1 has its own update. Other kinds update until step 2 closes them. */
void func_801043E8(u8 *work) {
    if (work[0x3] == 1) {
        func_80104264(work);
    } else if (work[0x8] != 2) {
        func_801042A0(work);
    } else {
        func_80031988(work);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80104448);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80104550);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_8010469C);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80104870);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801048C0);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80104A04);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80104A4C);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80104AB8);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80104CCC);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80104D30);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80104D88);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80104EC8);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80104F1C);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80104F9C);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80104FE4);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80104FF8);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801051EC);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80105250);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80105258);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80105298);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801052F4);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80105380);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80105464);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_8010554C);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80105618);

void func_801056E8(u8 *work) {
    D_80107B44[work[0x3]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80105724);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80105884);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_8010592C);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80105A48);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80105AB8);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80105C28);

void func_80105D20(u8 *work) {
    D_80107E1C[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80105D5C);

s32 func_80106054(PaletteAnim *anim);
void func_80105E60(SequenceWork *work);
void Close_EVE_WORK(void *work);

/* Advances the timer. When the delay has passed and func_80106054 reports the
 * end, closes the work. The per-frame update runs either way. */
void func_80105DF8(SequenceWork *work) {
    work->timer++;
    if (work->timer > work->delay && func_80106054(work)) {
        Close_EVE_WORK(work);
    }
    func_80105E60(work);
}

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80105E60);

extern u16 D_800AD168[];

/* Advance a palette animation to its next step. Returns -1 once it has ended. */
s32 func_80106054(PaletteAnim *anim) {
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

INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80106108);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_80106200);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_8010628C);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_8010636C);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_8010644C);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_8010652C);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801066DC);
INCLUDE_ASM("config/overlay/splat.us.ST02/../../../asm/ST02/ovl0__PROGBIN_R3_ST02.BIN/nonmatchings/Code80100048", func_801066E4);

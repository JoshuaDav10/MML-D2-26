#include "common.h"
#include "stage_script_state.h"
#include "stage_face_cue.h"
#include "stage_face_track.h"
#include "stage_small_face_anim.h"
#include "stage_sequence_work.h"
#include "stage_palette_anim.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_80105B80[])(u8 *);
extern void (*D_801066C4[])(u8 *);
extern void (*D_801066D0[])(u8 *);
extern void (*D_801066D8[])(u8 *);
extern void (*D_801066E8[])(u8 *);
extern void (*D_80106908[])(u8 *);
extern void (*D_80106BFC[])(u8 *);
extern void (*D_80106F04[])(u8 *);

extern u8 D_801054D4[];
extern u8 D_80105584[];
extern u8 D_801055B4[];
extern u8 D_801055B8[];
extern u8 D_801055F0[];
extern u8 D_80105604[];

/* Points the scene system's scratchpad slots at this stage's tables. */
void func_80100048(void) {
    *(u8 **)0x1F800058 = D_801054D4;
    *(u8 **)0x1F80005C = D_80105584;
    *(u8 **)0x1F800060 = D_801055B4;
    *(u8 **)0x1F800064 = D_801055B8;
    *(u8 **)0x1F800068 = D_801055F0;
    *(u8 **)0x1F80006C = D_80105604;
}

INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_801000B0);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_8010020C);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_8010021C);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80100270);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_801002CC);

void func_80100330(u8 *work) {
    D_80105B80[work[0x4]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_8010036C);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80100598);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_801006D8);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_801007E0);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80100834);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_8010086C);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80100944);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_801009B8);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80100B14);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80100B98);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80100C4C);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80100CCC);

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

/* Requests sound sequence `index` of bank 7 and resets the playback state. */
void func_80100CD4(u8 index) {
    D_800C356C = -1;
    D_800C356E = 7;
    D_800C356F = index;
    D_800C3560 = 0;
    D_800C3562 = 0;
    D_800C3564 = 0;
    D_800C356A = 0;
    D_800C356D = 0;
    D_800C3571 = 0xFF;
    D_800C3570 = 0xFF;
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

/* Requests sound sequence `index` of bank 7 and resets the playback state. */
void func_80100D38(u8 index) {
    D_800C356C = -1;
    D_800C356E = 7;
    D_800C356F = index;
    D_800C3564 = 0;
    D_800C3562 = 0;
    D_800C3560 = 0;
    D_800C356A = 0;
    D_800C356D = 0;
    D_800C3571 = 0xFF;
    D_800C3570 = 0xFF;
}

INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80100D9C);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80100ED0);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80100F8C);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_8010117C);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_801011C4);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80101258);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_801012A0);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_8010136C);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_801013F0);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80101430);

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

/* Requests sound sequence `index` of bank 7 and resets the playback state. */
void func_80101678(u8 index) {
    D_800C356C = -1;
    D_800C356E = 7;
    D_800C356F = index;
    D_800C3564 = 0;
    D_800C3562 = 0;
    D_800C3560 = 0;
    D_800C356A = 0;
    D_800C356D = 0;
    D_800C3571 = 0xFF;
    D_800C3570 = 0xFF;
}

INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_801016DC);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80101810);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_801018CC);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80101A54);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80101A98);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80101AFC);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80101BB8);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80101BE0);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80101C08);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80101C30);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80101D5C);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80101DE0);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80101E20);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_8010205C);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_8010212C);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_801021DC);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80102238);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_801022B8);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_8010239C);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_8010241C);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80102500);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80102590);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80102678);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_801026F8);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80102760);

void func_800322A8(void *, s32, s32);

/* On the first step, starts animation 1 and advances. */
void func_801027AC(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 1, 0);
        actor[0xA]++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_801027F8);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80102854);

/* On the first step, starts animation 4 and advances. */
void func_801028A8(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 4, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 5 and advances. */
void func_801028F4(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 5, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 6 and advances. */
void func_80102940(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 6, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 7 and advances. */
void func_8010298C(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 7, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 8 and advances. */
void func_801029D8(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 8, 0);
        actor[0xA]++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80102A24);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80102A90);

void func_80102AB0(u8 *work) {
    D_801066C4[work[0x8]](work);
}

void func_80102AEC(u8 *work) {
    D_801066D0[work[0x3]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80102B28);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80102C18);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80102C80);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80102CCC);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80102D28);

void func_80102D48(u8 *work) {
    D_801066D8[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80102D84);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80102EA8);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80102FCC);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80103034);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80103080);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_801030DC);

void func_801030FC(u8 *work) {
    D_801066E8[work[0x8]](work);
}

extern ScriptState D_80108C10;

s32 func_8002D404(s32, s32, s32, s32);
void func_8002D320(void *, s32, s32);

/* Restarts the current animation script and applies its first entry. */
void func_80103138(u8 *actor) {
    s32 value;

    D_80108C10.frame = 0;
    value = func_8002D404(*D_80108C10.entry, 0x33, 0x37, 5);
    func_8002D320(*(void **)(actor + 0x88), 0x10000F, value);
}

extern ScriptState D_80108C18;

/* Restarts the current animation script and applies its first entry. */
void func_80103194(u8 *actor) {
    s32 value;

    D_80108C18.frame = 0;
    value = func_8002D404(*D_80108C18.entry, 0x33, 0x37, 5);
    func_8002D320(*(void **)(actor + 0x88), 0x120011, value);
}

INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_801031F0);

struct SCENE_WORK;
extern struct SCENE_WORK Scene_work;
extern FaceCue *D_80108C20, *D_80108C24;
extern u8 *D_80106720[], *D_801067F4[];
extern ScriptState D_80108C10, D_80108C18;
void func_801031F0(void *);

/* Start the next frame list of either track when its cue comes up, then update the face. */
void func_80103318(void *actor) {
    CueScene *scene = (CueScene *)&Scene_work;

    if (*(u8 *)&D_80108C20->scene != 0xFF && D_80108C20->scene == scene->scene &&
        D_80108C20->time == scene->time) {
        D_80108C10.entry = D_80106720[D_80108C20->frames];
        func_80103138(actor);
        D_80108C20++;
    }
    if (*(u8 *)&D_80108C24->scene != 0xFF && D_80108C24->scene == scene->scene &&
        D_80108C24->time == scene->time) {
        D_80108C18.entry = D_801067F4[D_80108C24->frames];
        func_80103194(actor);
        D_80108C24++;
    }
    func_801031F0(actor);
}

INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80103460);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_8010351C);

/* On the first step, starts animation 1 and advances. */
void func_80103568(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 1, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 1 and advances. */
void func_801035B4(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 1, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 2 and advances. */
void func_80103600(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 2, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 3 and advances. */
void func_8010364C(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 3, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 4 and advances. */
void func_80103698(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 4, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 5 and advances. */
void func_801036E4(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 5, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 6 and advances. */
void func_80103730(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 6, 0);
        actor[0xA]++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_8010377C);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_801037F0);

void func_80103810(u8 *work) {
    D_80106908[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_8010384C);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80103A24);

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_80103A6C(u8 *actor, SmallFaceAnim *face) {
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

extern ScriptState D_80108C28;

/* Restarts the current animation script and applies its first entry. */
void func_80103BB4(u8 *actor) {
    s32 value;

    D_80108C28.frame = 0;
    value = func_8002D404(*D_80108C28.entry, 0x2A, 0x40, 6);
    func_8002D320(*(void **)(actor + 0x88), 0x110010, value);
}

extern ScriptState D_80108C30;

/* Restarts the current animation script and applies its first entry. */
void func_80103C10(u8 *actor) {
    s32 value;

    D_80108C30.frame = 0;
    value = func_8002D404(*D_80108C30.entry, 0x2A, 0x40, 6);
    func_8002D320(*(void **)(actor + 0x88), 0x130012, value);
}

INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80103C6C);

struct SCENE_WORK;
extern struct SCENE_WORK Scene_work;
extern FaceCue *D_80108C38, *D_80108C3C;
extern u8 *D_80106A38[], *D_80106AC8[];
extern ScriptState D_80108C28, D_80108C30;
void func_80103C6C(void *);

/* Start the next frame list of either track when its cue comes up, then update the face. */
void func_80103D94(void *actor) {
    CueScene *scene = (CueScene *)&Scene_work;

    if (*(u8 *)&D_80108C38->scene != 0xFF && D_80108C38->scene == scene->scene &&
        D_80108C38->time == scene->time) {
        D_80108C28.entry = D_80106A38[D_80108C38->frames];
        func_80103BB4(actor);
        D_80108C38++;
    }
    if (*(u8 *)&D_80108C3C->scene != 0xFF && D_80108C3C->scene == scene->scene &&
        D_80108C3C->time == scene->time) {
        D_80108C30.entry = D_80106AC8[D_80108C3C->frames];
        func_80103C10(actor);
        D_80108C3C++;
    }
    func_80103C6C(actor);
}

INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80103EDC);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80103F90);

/* On the first step, starts animation 1 and advances. */
void func_80103FDC(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 1, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 2 and advances. */
void func_80104028(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 2, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 3 and advances. */
void func_80104074(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 3, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 4 and advances. */
void func_801040C0(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 4, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 5 and advances. */
void func_8010410C(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 5, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 1 and advances. */
void func_80104158(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 1, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 2 and advances. */
void func_801041A4(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 2, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 3 and advances. */
void func_801041F0(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 3, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 4 and advances. */
void func_8010423C(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 4, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 5 and advances. */
void func_80104288(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 5, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 6 and advances. */
void func_801042D4(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 6, 0);
        actor[0xA]++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80104320);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80104394);

void func_801043B4(u8 *work) {
    D_80106BFC[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_801043F0);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_801043F8);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80104520);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_8010453C);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_801046A0);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_8010470C);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_801047E0);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80104904);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_801049F4);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80104AB4);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80104B34);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80104CD4);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80104CF4);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80104D34);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80104DF0);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80104E10);
INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80104E7C);

void func_80104EF4(u8 *work) {
    D_80106F04[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80104F30);

s32 func_80105228(PaletteAnim *anim);
void func_80105034(SequenceWork *work);
void Close_EVE_WORK(void *work);

/* Advances the timer. When the delay has passed and func_80105228 reports the
 * end, closes the work. The per-frame update runs either way. */
void func_80104FCC(SequenceWork *work) {
    work->timer++;
    if (work->timer > work->delay && func_80105228(work)) {
        Close_EVE_WORK(work);
    }
    func_80105034(work);
}

INCLUDE_ASM("config/overlay/splat.us.ST07/../../../asm/ST07/ovl0__progbin_r3_st07.bin/nonmatchings/Code80100048", func_80105034);

extern u16 D_800AD168[];

/* Advance a palette animation to its next step. Returns -1 once it has ended. */
s32 func_80105228(PaletteAnim *anim) {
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


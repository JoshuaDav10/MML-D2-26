#include "common.h"
#include "stage_script_state.h"
#include "stage_face_cue.h"
#include "stage_sequence_work.h"
#include "stage_palette_anim.h"

typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  x4;       /* 0x04 - event step */
} EVE_WORK;

void func_8001DDE4(s32);

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_801058DC[])(u8 *);
extern void (*D_80105BB0[])(u8 *);

extern u8 D_80103DC8[];
extern u8 D_80103F3C[];
extern u8 D_80103F58[];
extern u8 D_8010403C[];
extern u8 D_801040C8[];
extern u8 D_801040E4[];
extern u8 D_800B5320;

/* Points the scene system's scratchpad slots at this stage's tables. */
void func_801000AC(void) {
    *(u8 **)0x1F800058 = D_80103DC8;
    *(u8 **)0x1F80005C = D_80103F3C;
    *(u8 **)0x1F800060 = D_80103F58;
    *(u8 **)0x1F800064 = D_8010403C;
    *(u8 **)0x1F800068 = D_801040C8;
    *(u8 **)0x1F80006C = D_801040E4;
    D_800B5320 = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_8010011C);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_8010028C);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_8010029C);

void func_801002F0(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DDE4(76);
        evp->x4++;
    }
}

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

/* Requests sound sequence `index` of bank 30 and resets the playback state. */
void func_8010033C(u8 index) {
    D_800C356C = -1;
    D_800C356E = 30;
    D_800C356F = index;
    D_800C3560 = 0;
    D_800C3562 = 0;
    D_800C3564 = 0;
    D_800C356A = 0;
    D_800C356D = 0;
    D_800C3571 = 0xFF;
    D_800C3570 = 0xFF;
}

INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_801003A0);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_8010043C);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_801004F8);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80100530);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80100568);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_801005B0);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_8010061C);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80100664);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_801006E0);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80100720);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80100780);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_801007B8);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_801008F0);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80100998);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80100A14);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80100A90);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80100C2C);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80100C64);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80100C9C);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80100D84);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80100E60);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80100ED4);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80101078);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80101118);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80101158);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80101350);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_801013FC);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_801014A8);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80101554);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80101600);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_801016EC);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80101798);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80101844);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80101930);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_801019C0);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80101AF0);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80101B54);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80101B5C);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80101B84);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80101BAC);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80101BF4);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80101C0C);

void func_80101AF0(u8 *work);
void func_80101C0C(u8 *work);

/* Runs the setup on the first frame and the update on every frame. */
void func_80101C74(u8 *work) {
    if (work[0x8] == 0) {
        func_80101AF0(work);
    }
    func_80101C0C(work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80101CB8);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80101CF8);

void func_800322A8(void *, s32, s32);

/* On the first step, starts animation 1 and advances. */
void func_80101D44(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 1, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 2 and advances. */
void func_80101D90(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 2, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 3 and advances. */
void func_80101DDC(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 3, 0);
        actor[0xA]++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80101E28);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80101E3C);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80101EA4);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80101EC4);

extern ScriptState D_801098E8;

s32 func_8002D404(u8, s32, s32, s32);
void func_8002D320(void *, s32, s32);

/* Restarts the current animation script and applies its first entry. */
void func_80101F54(u8 *actor) {
    s32 value;

    D_801098E8.frame = 0;
    value = func_8002D404(*D_801098E8.entry, 0x2A, 0x33, 6);
    func_8002D320(*(void **)(actor + 0x88), 0x110010, value);
}

extern ScriptState D_801098F0;

/* Restarts the current animation script and applies its first entry. */
void func_80101FB0(u8 *actor) {
    s32 value;

    D_801098F0.frame = 0;
    value = func_8002D404(*D_801098F0.entry, 0x2A, 0x33, 6);
    func_8002D320(*(void **)(actor + 0x88), 0x130012, value);
}

INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_8010200C);

struct SCENE_WORK;
extern struct SCENE_WORK Scene_work;
extern FaceCue *D_801098F8, *D_801098FC;
extern u8 *D_80104C54[], *D_80104CA8[];
extern ScriptState D_801098E8, D_801098F0;
void func_8010200C(void *);

/* Start the next frame list of either track when its cue comes up, then update the face. */
void func_80102134(void *actor) {
    CueScene *scene = (CueScene *)&Scene_work;

    if (*(u8 *)&D_801098F8->scene != 0xFF && D_801098F8->scene == scene->scene &&
        D_801098F8->time == scene->time) {
        D_801098E8.entry = D_80104C54[D_801098F8->frames];
        func_80101F54(actor);
        D_801098F8++;
    }
    if (*(u8 *)&D_801098FC->scene != 0xFF && D_801098FC->scene == scene->scene &&
        D_801098FC->time == scene->time) {
        D_801098F0.entry = D_80104CA8[D_801098FC->frames];
        func_80101FB0(actor);
        D_801098FC++;
    }
    func_8010200C(actor);
}

INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_8010227C);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_801022F0);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_8010238C);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80102468);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_8010258C);

/* On the first step, starts animation 22 and advances. */
void func_8010264C(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 22, 0);
        actor[0xA]++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80102698);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80102708);

extern ScriptState D_80109900;

/* Restarts the current animation script and applies its first entry. */
void func_80102760(u8 *actor) {
    s32 value;

    D_80109900.frame = 0;
    value = func_8002D404(*D_80109900.entry, 0x33, 0x37, 5);
    func_8002D320(*(void **)(actor + 0x88), 0x110010, value);
}

extern ScriptState D_80109908;

/* Restarts the current animation script and applies its first entry. */
void func_801027BC(u8 *actor) {
    s32 value;

    D_80109908.frame = 0;
    value = func_8002D404(*D_80109908.entry, 0x33, 0x37, 5);
    func_8002D320(*(void **)(actor + 0x88), 0x130012, value);
}

INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80102818);

struct SCENE_WORK;
extern struct SCENE_WORK Scene_work;
extern FaceCue *D_80109910, *D_80109914;
extern u8 *D_80105098[], *D_801050EC[];
extern ScriptState D_80109900, D_80109908;
void func_80102818(void *);

/* Start the next frame list of either track when its cue comes up, then update the face. */
void func_80102940(void *actor) {
    CueScene *scene = (CueScene *)&Scene_work;

    if (*(u8 *)&D_80109910->scene != 0xFF && D_80109910->scene == scene->scene &&
        D_80109910->time == scene->time) {
        D_80109900.entry = D_80105098[D_80109910->frames];
        func_80102760(actor);
        D_80109910++;
    }
    if (*(u8 *)&D_80109914->scene != 0xFF && D_80109914->scene == scene->scene &&
        D_80109914->time == scene->time) {
        D_80109908.entry = D_801050EC[D_80109914->frames];
        func_801027BC(actor);
        D_80109914++;
    }
    func_80102818(actor);
}

INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80102A88);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80102AFC);

/* On the first step, starts animation 1 and advances. */
void func_80102BB8(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 1, 0);
        actor[0xA]++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80102C04);

/* On the first step, starts animation 5 and advances. */
void func_80102C8C(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 5, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 6 and advances. */
void func_80102CD8(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 6, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 7 and advances. */
void func_80102D24(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 7, 0);
        actor[0xA]++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80102D70);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80102DE0);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80102E4C);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80102ED8);

void func_80102F68(u8 *work) {
    D_801058DC[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80102FA4);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80102FD8);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_801031D8);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_8010320C);

void func_80103378(u8 *work) {
    D_80105BB0[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_801033B4);

s32 func_801036AC(PaletteAnim *anim);
void func_801034B8(SequenceWork *work);
void Close_EVE_WORK(void *work);

/* Advances the timer. When the delay has passed and func_801036AC reports the
 * end, closes the work. The per-frame update runs either way. */
void func_80103450(SequenceWork *work) {
    work->timer++;
    if (work->timer > work->delay && func_801036AC(work)) {
        Close_EVE_WORK(work);
    }
    func_801034B8(work);
}

INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_801034B8);

extern u16 D_800AD168[];

/* Advance a palette animation to its next step. Returns -1 once it has ended. */
s32 func_801036AC(PaletteAnim *anim) {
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

INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80103760);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80103858);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_801038E4);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_801039C4);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80103AA4);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80103B84);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80103D34);
INCLUDE_ASM("config/overlay/splat.us.ST1E/../../../asm/ST1E/ovl0__progbin_r3_st1e.bin/nonmatchings/Code801000AC", func_80103D3C);

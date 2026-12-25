#include "common.h"
#include "stage_channel_pair.h"
#include "stage_wide_face_anim.h"
#include "stage_actor_update.h"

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
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010030C);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010031C);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80100370);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80100474);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801004A4);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801004D4);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80100504);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80100534);

void func_80100564(u8 *work) {
    D_8010FF44[work[0x4]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801005A0);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801007A8);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80100870);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801009AC);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80100AB8);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80100AC0);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80100AE8);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80100B38);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80100BAC);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80100CA8);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80100D88);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80100E00);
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
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80101B3C);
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
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80102518);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010254C);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80102724);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801028BC);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801031D0);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801031F0);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801032AC);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80103398);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80103500);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80103588);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801035EC);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80103644);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80103674);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80103710);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010381C);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010392C);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010397C);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80103A44);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80103BB4);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80103CA8);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80103CDC);

void func_80103E30(u8 *work) {
    D_8011035C[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80103E6C);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80103F14);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80103F30);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80103F58);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80103F90);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010402C);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801040F4);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801041E0);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801042EC);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801044D0);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80104518);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801045B4);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80104624);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801048F8);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80104980);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80104A80);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80104B34);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80104B74);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80104BDC);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80104C94);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80104D34);

void func_80104DBC(u8 *work) {
    D_80110398[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80104DF8);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80104F10);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801050A0);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80105148);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801051B0);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80105228);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801052EC);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80105344);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801053AC);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80105414);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80105490);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801054F0);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80105580);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801055F8);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801056B8);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010571C);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80105738);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010576C);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80105798);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801057C4);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801057F8);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801059A8);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80105AB0);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80105B40);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80105B60);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80105D6C);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80105D80);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80105D94);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80105EF0);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80105FA0);

void func_80105FF4(u8 *work) {
    D_801103FC[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80106030);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801060DC);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80106288);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80106338);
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

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80106630);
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

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80106A08);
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
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80106CAC);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80106D34);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80106E34);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80106E54);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80106E78);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80106E9C);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80106F9C);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010714C);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80107450);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010753C);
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
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010857C);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010859C);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801085A4);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801085AC);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_801085B4);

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
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80109C8C);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80109D00);

void func_80109D74(u8 *work) {
    D_80110604[work[0x3]](work);
}

void func_80109DB0(u8 *work) {
    D_80110624[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_80109DEC);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010A228);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010A284);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010A2A4);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010A5D8);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010A798);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010AA3C);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010ABC4);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010AC1C);

void func_8010AC74(u8 *work) {
    D_80110648[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010ACB0);

void func_8010AD48(u8 *work) {
    D_80110654[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010AD84);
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
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010B4A4);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010B4C4);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010B4CC);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010B554);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010B5D8);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010B6A8);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010B6C8);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010B6D0);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010B7A0);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010B810);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010B89C);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010B9D0);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010BC44);

void func_8010BC64(u8 *work) {
    D_801106A0[work[0x3]](work);
}

void func_8010BCA0(u8 *work) {
    D_801106B0[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010BCDC);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010BD90);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010BE04);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010BE24);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010BF34);

void func_8010BF78(u8 *work) {
    D_801106C4[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010BFB4);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010C1C0);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010C694);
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
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010D7EC);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010D8AC);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010D8E4);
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

INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010E408);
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
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010ED60);
INCLUDE_ASM("config/overlay/splat.us.ST0E/../../../asm/ST0E/ovl0__progbin_r3_st0e.bin/nonmatchings/Code8010010C", func_8010ED68);

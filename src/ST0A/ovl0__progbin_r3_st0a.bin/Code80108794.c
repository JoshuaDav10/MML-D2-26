#include "common.h"
#include "stage_effect_init.h"
#include "stage_anim_actor.h"
#include "stage_spinning_actor.h"
#include "stage_face_track.h"
#include "stage_face_anim.h"
#include "stage_hazard.h"
#include "stage_actor_update.h"
#include "stage_thrown_object.h"
#include "stage_projectile.h"
#include "auto_draft.h"

/* Split from Code80100314.c. Jump tables are aligned to 8 bytes from the
 * start of each original source file, and the tables on either side of
 * this point are aligned differently. The original boundary lies after
 * func_80107C14 and no later than func_80108794. */

extern void (*D_80116410[])(u8 *);
extern void (*D_80116544[])(u8 *);
extern void (*D_80116574[])(u8 *);
extern void (*D_80116580[])(u8 *);
extern void (*D_80116594[])(u8 *);

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80108794);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80108958);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80108B14);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80108BDC);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80108C88);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80108D90);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80108EB8);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80108FE0);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_801090D0);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_801091F0);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80109294);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80109364);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80109448);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_801094F8);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80109664);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80109958);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80109978(void *arg0) {
    if (!(M2C_FIELD(arg0, u8 *, 3) & 0xF0)) {
        if (M2C_FIELD(arg0, u8 *, 0x332) & 0x10) {
            M2C_FIELD(arg0, s8 *, 9) = 1;
        }
    } else if (M2C_FIELD(arg0, u8 *, 0x332) & 0x10) {
        M2C_FIELD(arg0, s8 *, 9) = 2;
        M2C_FIELD(arg0, s16 *, 0x32E) = (s16) (M2C_FIELD(arg0, s8 *, 0xD) * 0x3C);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_801099DC);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80109F0C);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010A02C);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010A350);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010A424);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010A5B0);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010A6C0);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010A8B8);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010AAD8);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010AC9C);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010ADD8);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010AEE4);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010AF04);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010B0A8);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010B374);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010B444);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010B548);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010B710);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010B768);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010B7C0);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010B804);

extern void (*D_801161D8[])(AnimActor *);

/* Saves the previous pose, runs the current routine, then draws the shadow and
 * steps the animation. The first call only counts itself and does not animate. */
void func_8010B848(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_801161D8[actor->routine](actor);
    if (actor->flags & 2) {
        func_8002C8CC(actor, 0xC, 0x200, 0);
    }
    if (actor->xB != 0) {
        func_80032488(actor);
    } else {
        actor->xB++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010B938);

void func_8010BB90(SpinningActor *actor);

/* Spins the actor. When the timer runs out, switches to routine 3. */
void func_8010BA38(SpinningActor *actor) {
    actor->angle = (actor->angle + actor->turnRate) & 0xFFF;
    if (--actor->timer == 0) {
        actor->routine = 3;
        actor->step = 0;
    }
    func_8010BB90(actor);
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010BA90);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010BB70);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010BB90);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010BC6C);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010BCC0);
extern s32 (*D_80116208[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010BE60(void *arg0) {
    s32 var_v1;
    void *var_v0;

    D_80116208[M2C_FIELD(arg0, u8 *, 8)]();
    var_v1 = 5;
    var_v0 = arg0 + 0x490;
    M2C_FIELD(arg0, s32 *, 0x454) = 0;
    M2C_FIELD(arg0, s32 *, 0x490) = 0;
    M2C_FIELD(arg0, s32 *, 0x4A0) = 0;
    do {
        M2C_FIELD(var_v0, s32 *, 0x90) = 0;
        var_v1 -= 1;
        var_v0 -= 0x10;
    } while (var_v1 >= 0);
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010BECC);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010C0A0);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010CB1C);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010CBB4);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010CBBC);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010CE0C);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010CFE8);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010D2F4);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010D6C0);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010DAA8);
M2C_UNK Sound_call2(M2C_UNK, void *);
M2C_UNK Swing_Camera2(M2C_UNK, M2C_UNK, M2C_UNK, void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010DC08(void *arg0) {
    s32 temp_v1;
    u8 temp_a0;
    void *temp_s0;

    temp_a0 = M2C_FIELD(arg0, u8 *, 0xA);
    temp_v1 = temp_a0 & 0xFF;
    switch (temp_v1) {                              /* irregular */
    case 0:
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (temp_a0 + 1);
        M2C_FIELD(arg0, s8 *, 0xAC) = 0xC;
        return;
    case 1:
        if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
            M2C_FIELD(arg0, u8 *, 0xA) = (u8) (temp_a0 + 1);
            M2C_FIELD(arg0, s8 *, 0xAC) = 8;
            return;
        }
        return;
    case 2:
        if (M2C_FIELD(arg0, s8 *, 0xA6) != 0) {
            temp_s0 = arg0 + 0x14;
            Sound_call2(0x151, temp_s0);
            Swing_Camera2(0x10, 0x400, 0x2000, temp_s0);
        }
        if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
            M2C_FIELD(arg0, s8 *, 0xAC) = 0xB;
            M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
            return;
        }
        break;
    case 3:
        if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
            M2C_FIELD(arg0, u16 *, 0x440) = (u16) (M2C_FIELD(arg0, u16 *, 0x440) | 1);
        }
        break;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010DD20);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010E164);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010E254);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E584(void *arg0) {
    M2C_FIELD(arg0, s8 *, 172) = 10;
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010E590);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010E8A0);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010E95C);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010E9C8);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010EB40);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010EBE8);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010ED90);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010EE60);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010EF3C);
M2C_UNK func_8010CB1C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F0D4(void) {
    func_8010CB1C();
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010F0F4);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010F1F0);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010F774);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010FA0C);

s32 func_8002D404(s32, s32, s32, s32);
void func_8002D320(void *, s32, s32);

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_8010FA88(u8 *actor, FaceAnim *face) {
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

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010FBD0);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010FCB8);

extern u8 D_801163D4[], D_801163E0[];
s32 func_80049C24(void *);
void func_800341BC(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);

/* Choose the look, size, strength and lifetime of a hazard from its options. */
void func_8010FD54(Hazard *hazard) {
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
            hazard->u = D_801163D4[0];
            hazard->v = D_801163D4[1];
        } else {
            hazard->u = D_801163E0[0];
            hazard->v = D_801163E0[1];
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

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8010FF18);

void *func_80031618(void);
void func_800318D8(void *work);
void func_801101EC(u8 *work, u8 *spawned);
void func_8011022C(u8 *work, u8 *spawned);

/* Spawns one object, set up by the kind in the low bit of 0x0F, then closes. */
void func_80110180(u8 *work) {
    u8 *spawned = func_80031618();

    if (spawned != 0) {
        if (work[0xF] & 1) {
            func_801101EC(work, spawned);
        } else {
            func_8011022C(work, spawned);
        }
    }
    work[0] = 0;
    func_800318D8(work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_801101EC);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8011022C);

void func_8011025C(u8 *work) {
    D_80116410[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80110298);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8011038C);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80110438);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80110878);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8011092C);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80110A0C);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80110AC4);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80110D60);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8011105C);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80111118);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_801112C0);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_801113CC);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_801114D0);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80111680);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80111788);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80111864(void *arg0) {
    func_800341BC(arg0 + 0x14, 0x20, 0, 0x8000, (s32) M2C_FIELD(arg0, u8 *, 1), arg0 + 0xC4, 0x04000005, 0, 0);
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_801118B4);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8011191C);

extern TextureOffset D_80116500[], D_80116518[];
s32 rsin(s32);
s32 rcos(s32);
void func_80030150(void *, void *);
s16 func_8011239C(ThrownObject *);

/* Launch an object: set its speed from the facing angle and prepare its sprite. */
void func_80111A44(ThrownObject *object) {
    s32 unused[4]; /* Never used, but the original stack frame has room for it. */

    object->xB = 0;
    object->xA = 0;
    object->xC = 0;
    object->xE = 0;
    object->frame = 0;
    object->x7C = 0;
    object->speedX = (u32)(-rsin(object->angle) * object->launchSpeed) >> 4;
    object->speedY = -object->launchLift << 8;
    object->speedZ = (u32)(-rcos(object->angle) * object->launchSpeed) >> 4;
    object->accelX = 0;
    object->accelY = 0x200;
    object->accelZ = 0;
    object->launchSpeed = 0;
    object->texture = 0x3D48000E;
    object->color = 0x2C808080;
    func_80030150(&object->fixed, &object->pos);
    object->prevFixed.x = object->fixed.x - (object->speedX << 10);
    object->prevFixed.y = object->fixed.y;
    object->prevFixed.z = object->fixed.z - (object->speedZ << 10);
    func_80030150(&object->prevFixed, &object->prevPos);
    object->x78 = 0;
    if (object->kind & 0x80) {
        object->u = D_80116518[object->frame].u;
        object->v = D_80116518[object->frame].v;
    } else {
        object->u = D_80116500[object->frame].u;
        object->v = D_80116500[object->frame].v;
    }
    object->radius = 0x20;
    object->x74 = 1;
    object->flags |= 2;
    if (func_8011239C(object)) {
        object->routine = 3;
        object->xD = 0;
    }
    object->drawX = object->pos.x;
    object->drawY = object->pos.y - 0x10;
    object->drawZ = object->pos.z;
    object->xE &= ~4;
    object->routine++;
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80111C3C);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80111EB0);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80111FBC);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80112250);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8011239C);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80112638);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_8011272C);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80112784);

void func_801127C0(u8 *work) {
    D_80116544[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_801127FC);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80112AC8);

extern u8 D_80116558[];
void func_8002FEA4(void *, s32, s32, s32);

/* Move a shot, animate it, leave a trail and check whether it hit something. */
void func_80112D24(Projectile *shot) {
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
        shot->u = D_80116558[shot->frame];
        shot->v = D_80116558[shot->frame + 1];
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

extern u8 D_80116558[];

/* Move a shot, animate it, leave a trail and check whether it hit something. */
void func_80112F3C(Projectile *shot) {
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
        shot->u = D_80116558[shot->frame];
        shot->v = D_80116558[shot->frame + 1];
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

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80113154);
M2C_UNK func_80051BAC(void *);
extern s32 (*D_8011656C[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80113174(void *arg0) {
    D_8011656C[M2C_FIELD(arg0, u8 *, 8)]();
    func_80051BAC(arg0);
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_801131C4);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_801135CC);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80113744);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80113888);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80113988);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80113A14);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80113A48);

void func_80113A68(u8 *work) {
    D_80116574[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80113AA4);

void func_80031988(void *work);
void func_80113AA4(u8 *work);

/* Kind 1 has its own update. Other kinds update until step 2 closes them. */
void func_80113BEC(u8 *work) {
    if (work[0x3] == 1) {
        func_80113A68(work);
    } else if (work[0x8] != 2) {
        func_80113AA4(work);
    } else {
        func_80031988(work);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80113C4C);

void func_80113D54(u8 *work) {
    D_80116580[work[0x8]](work);
}

void func_80113D90(StageEffect *effect) {
    initStageEffect(effect);
}

/* Fades and grows the effect until its counter runs out, then closes it. */
void func_80114020(StageEffect *effect) {
    if (--effect->xA.bytes.high == 0) {
        func_80031988(effect);
    } else {
        effect->color += 0xFFDFDFE0;
        effect->x24 += 8;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80114084);

/* Shrinks and fades the effect, and closes it once its size reaches zero. */
void func_80114168(StageEffect *effect) {
    s16 size = effect->x24;

    if (size <= 0) {
        func_80031988(effect);
    } else {
        effect->x24 = size - 8;
        effect->color -= effect->x26;
    }
}

/* Fades and resizes the effect until its counter runs out, then closes it. */
void func_801141BC(StageEffect *effect) {
    if (effect->x9 == 0) {
        func_80031988(effect);
    } else {
        effect->color += 0xFFF5F5F6;
        effect->x24 += effect->variant;
        effect->x9--;
    }
}

void func_8011422C(u8 *work) {
    D_80116594[work[0x3]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80114268);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_801143F8);
INCLUDE_ASM("config/overlay/splat.us.ST0A/../../../asm/ST0A/ovl0__progbin_r3_st0a.bin/nonmatchings/Code80108794", func_80114580);

#include "common.h"
#include "stage_effect_init.h"
#include "stage_actor_update.h"
#include "stage_thrown_object.h"
#include "stage_projectile.h"
#include "stage_spawn_actor.h"
#include "stage_npc.h"
#include "stage_npc_actor.h"
#include "stage_talk_update.h"
#include "stage_sequence_work.h"
#include "stage_palette_anim.h"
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
void func_80100988(void);
extern SCE_TBL D_80117294;
extern SCE_TBL D_8011729C;

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_80117500[])(u8 *);
extern void (*D_80117534[])(u8 *);
extern void (*D_80117540[])(u8 *);
extern void (*D_80117590[])(u8 *);
extern void (*D_801175AC[])(u8 *);
extern void (*D_80117630[])(u8 *);
extern void (*D_80117660[])(u8 *);
extern void (*D_80117664[])(u8 *);
extern void (*D_80117670[])(u8 *);
extern void (*D_80117720[])(u8 *);
extern void (*D_80117740[])(u8 *);
extern void (*D_80117764[])(u8 *);
extern void (*D_80117770[])(u8 *);
extern void (*D_80117784[])(u8 *);
extern void (*D_80117838[])(u8 *);
extern void (*D_80118208[])(u8 *);
extern void (*D_80118238[])(u8 *);
extern void (*D_80118288[])(u8 *);
extern void (*D_80118324[])(u8 *);
extern void (*D_80118380[])(u8 *);
extern void (*D_801183EC[])(u8 *);
extern void (*D_801183FC[])(u8 *);
extern void (*D_80118408[])(u8 *);
extern void (*D_80118420[])(u8 *);
extern void (*D_80118434[])(u8 *);
extern void (*D_801184E4[])(u8 *);
extern void (*D_80118570[])(u8 *);
extern void (*D_801189D4[])(u8 *);
extern void (*D_80118C34[])(u8 *);
extern void (*D_80118C3C[])(u8 *);
extern void (*D_80118C48[])(u8 *);
extern void (*D_80118C60[])(u8 *);

extern u8 D_8011607C[];
extern u8 D_8011621C[];
extern u8 D_80116264[];
extern u8 D_801162B4[];
extern u8 D_80116304[];
extern u8 D_8011638C[];

/* Points the scene system's scratchpad slots at this stage's tables. */
void func_801002E8(void) {
    *(u8 **)0x1F800058 = D_8011607C;
    *(u8 **)0x1F80005C = D_8011621C;
    *(u8 **)0x1F800060 = D_80116264;
    *(u8 **)0x1F800064 = D_801162B4;
    *(u8 **)0x1F800068 = D_80116304;
    *(u8 **)0x1F80006C = D_8011638C;
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80100350);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801004D8);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010051C);
M2C_UNK Sce_flag_on(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);
M2C_UNK func_8001DDE4(M2C_UNK);
extern s16 D_800C1CA4;
extern s16 D_800C1CA6;
extern s16 D_800C1CA8;
extern s16 D_800C1CAA;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801005BC(void *arg0) {
    u8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 4);
    switch (temp_v1) {                              /* irregular */
    case 0:
        D_800C1CA4 = 0;
        if (Sce_flag_test(0x642) == 0) {
            D_800C1CA6 = 0;
            D_800C1CA8 = 0;
            D_800C1CAA = 0;
            Sce_flag_on(0x642);
        }
        M2C_FIELD(arg0, u8 *, 4) = (u8) (M2C_FIELD(arg0, u8 *, 4) + 1);
        return;
    case 1:
        if (Sce_flag_test(0x7B0) != 0) {
            func_8001DDE4(0);
        }
        return;
    }
}

s32 Sce_flag_test(M2C_UNK);
M2C_UNK func_8001DDE4(M2C_UNK);
M2C_UNK func_8001E460(M2C_UNK, M2C_UNK, M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100664(void *arg0) {
    if (Sce_flag_test(0x7B0) != 0) {
        func_8001DDE4(0);
        return;
    }
    if ((M2C_FIELD(arg0, u8 *, 4) == 0) && (Sce_flag_test(0x4C) == 0)) {
        func_8001E460(3, 1, 0);
        M2C_FIELD(arg0, u8 *, 4) = 0xFFU;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801006DC);
s32 Sce_flag_test(M2C_UNK);
M2C_UNK func_8001DDE4(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801007D0(void) {
    if (Sce_flag_test(0x7B0) != 0) {
        func_8001DDE4(0);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80100800);

void func_80100808(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_80117294);
        evp->x4 = 0xFF;
    }
}

void func_80100854(EVE_WORK *evp) {
    if (evp->x4 == 0) {
        func_8001DF10(&D_8011729C);
        func_80100988();
        evp->x4 = 0xFF;
    }
}

M2C_UNK Sce_flag_on(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);
M2C_UNK func_8001EB98(M2C_UNK *);
M2C_UNK func_801009C8();
extern M2C_UNK D_8011738C;

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_801008A8(void *arg0) {
    if ((M2C_FIELD(arg0, u8 *, 4) == 0) && (Sce_flag_test(0x238) != 0)) {
        if (Sce_flag_test(0x239) != 0) {
            func_801009C8();
        } else {
            Sce_flag_on(0x239);
            func_8001EB98(&D_8011738C);
        }
    }
    Sce_flag_on(0x1FF);
    return 0;
}

M2C_UNK Sce_flag_on(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);
M2C_UNK func_801009C8();

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_80100920(void *arg0) {
    if ((M2C_FIELD(arg0, u8 *, 4) == 0) && (Sce_flag_test(0x239) != 0)) {
        func_801009C8();
    }
    Sce_flag_on(0x1FF);
    return 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80100968);
M2C_UNK Sce_flag_off(s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100988(void) {
    s32 var_s0;

    var_s0 = 0x621;
    do {
        Sce_flag_off(var_s0 & 0xFFFF);
        var_s0 += 1;
    } while ((u32) (var_s0 & 0xFFFF) < 0x63BU);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801009C8);

void func_80100B70(u8 *work) {
    D_80117500[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80100BAC);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80100CA0);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80100DDC);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80100FA4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010103C);

void func_80101174(u8 *work);
void func_801011FC(u8 *work);

/* Runs the setup step first and the update step afterwards. */
void func_80101134(u8 *work) {
    if (work[0xA] == 0) {
        func_80101174(work);
    } else {
        func_801011FC(work);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101174(u8 *work) {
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

M2C_UNK func_80101BD8();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801011FC(u8 *work) {
    if (M2C_FIELD(work, s8 *, 0xA7) != 0) {
        func_80101BD8();
        return;
    }
    func_80032488((UpdateActor *) work);
}

void func_8010127C(u8 *work);
void func_801012E8(u8 *work);

/* Runs the setup step first and the update step afterwards. */
void func_8010123C(u8 *work) {
    if (work[0xA] == 0) {
        func_8010127C(work);
    } else {
        func_801012E8(work);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010127C(u8 *work) {
    if (M2C_FIELD(work, s8 *, 0xA7) != 0) {
        func_800322A8(work, 2, 0);
        M2C_FIELD(work, u8 *, 0xA) = (u8) (M2C_FIELD(work, u8 *, 0xA) + 1);
        return;
    }
    func_80032488((UpdateActor *) work);
    func_8002FEA4(work, (s32) M2C_FIELD(work, s16 *, 0x44), (s32) M2C_FIELD(work, s16 *, 0x46), (s32) M2C_FIELD(work, s16 *, 0x48));
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801012E8);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010150C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010160C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80101614);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80101704);
M2C_UNK func_80101BD8();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801017DC(u8 *work) {
    if (M2C_FIELD(work, s8 *, 0xA7) != 0) {
        func_80101BD8();
        return;
    }
    func_80032488((UpdateActor *) work);
}

void func_8010185C(u8 *work);
void func_801018E4(u8 *work);

/* Runs the setup step first and the update step afterwards. */
void func_8010181C(u8 *work) {
    if (work[0xA] == 0) {
        func_8010185C(work);
    } else {
        func_801018E4(work);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010185C);
M2C_UNK func_80101B84();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801018E4(u8 *work) {
    if (M2C_FIELD(work, s8 *, 0xA7) != 0) {
        func_80101B84();
        return;
    }
    M2C_FIELD(work, u16 *, 0x56) = (u16) ((M2C_FIELD(work, u16 *, 0x56) + M2C_FIELD(work, u16 *, 0x51A)) & 0xFFF);
    func_80032488((UpdateActor *) work);
}

void func_80101938(u8 *work) {
    D_80117534[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80101974);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101A84(UpdateActor *arg0) {
    if (arg0->seqCode != 0) {
        func_800322A8(arg0, 0xD, 0);
        arg0->padA[0] += 1;
        return;
    }
    func_80032488(arg0);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101ADC(UpdateActor *arg0) {
    if (arg0->seqCode != 0) {
        arg0->rot.y -= 0x400;
        func_80101BD8();
        return;
    }
    func_80032488(arg0);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101B28(UpdateActor *arg0, s32 arg1) {
    if (arg0->prevAction != arg1) {
        func_800322A8(arg0, arg1, (s32) arg0->seq0);
        arg0->padA[0] += 1;
        return;
    }
    func_80032488(arg0);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80101B84);
s32 func_80101B84();

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_80101BD8(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x516) = 0;
    return func_80101B84();
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80101BF8);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101C4C(void *arg0) {
    func_800322A8(arg0, 6, 0);
    M2C_FIELD(arg0, s16 *, 0x44) = 0;
    M2C_FIELD(arg0, s16 *, 0x46) = 0;
    M2C_FIELD(arg0, s16 *, 0x4E) = 0;
    M2C_FIELD(arg0, s8 *, 9) = 4;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80101C94);
M2C_UNK func_8003187C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101D1C(void) {
    func_8003187C();
}

void func_80101D3C(u8 *work) {
    D_80117540[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80101D78);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80101E4C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101F30(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xC) == 0) {
        func_800318D8(arg0);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80101F60);

extern TextureOffset D_8011754C[], D_80117564[];
s32 rsin(s32);
s32 rcos(s32);
void func_80030150(void *, void *);
s16 func_801029E0(ThrownObject *);

/* Launch an object: set its speed from the facing angle and prepare its sprite. */
void func_80102088(ThrownObject *object) {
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
        object->u = D_80117564[object->frame].u;
        object->v = D_80117564[object->frame].v;
    } else {
        object->u = D_8011754C[object->frame].u;
        object->v = D_8011754C[object->frame].v;
    }
    object->radius = 0x20;
    object->x74 = 1;
    object->flags |= 2;
    if (func_801029E0(object)) {
        object->routine = 3;
        object->xD = 0;
    }
    object->drawX = object->pos.x;
    object->drawY = object->pos.y - 0x10;
    object->drawZ = object->pos.z;
    object->xE &= ~4;
    object->routine++;
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80102280);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801024F4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80102600);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80102894);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801029E0);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80102C7C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80102D70);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80102DC8);

void func_80102E04(u8 *work) {
    D_80117590[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80102E40);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010310C);

extern u8 D_801175A4[];
void func_800318D8(void *);
void func_8002FEA4(void *, s32, s32, s32);
TrailEffect *func_80031618(void);
s32 func_80049C24(void *);
void func_800341BC(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);

/* Move a shot, animate it, leave a trail and check whether it hit something. */
void func_80103368(Projectile *shot) {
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
        shot->u = D_801175A4[shot->frame];
        shot->v = D_801175A4[shot->frame + 1];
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

extern u8 D_801175A4[];

/* Move a shot, animate it, leave a trail and check whether it hit something. */
void func_80103580(Projectile *shot) {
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
        shot->u = D_801175A4[shot->frame];
        shot->v = D_801175A4[shot->frame + 1];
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

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80103798);

void func_801037B8(u8 *work) {
    D_801175AC[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801037F4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801038A0);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80103A4C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103AFC(void *arg0) {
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

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80103B44);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80103C20);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80103D2C);

void func_80103DF4(u8 *work);
void func_80103E30(u8 *work);

/* Runs the setup step first and the update step afterwards. */
void func_80103DB4(u8 *work) {
    if (work[0xA] == 0) {
        func_80103DF4(work);
    } else {
        func_80103E30(work);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103DF4(u8 *work) {
    s16 temp_v1;

    temp_v1 = M2C_FIELD(work, s16 *, 0x54);
    if (temp_v1 == 0xC0) {
        M2C_FIELD(work, u8 *, 0xA) = (u8) (M2C_FIELD(work, u8 *, 0xA) + 1);
        return;
    }
    M2C_FIELD(work, s16 *, 0x54) = (s16) (temp_v1 + 0x20);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80103E30);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80103EFC);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80103F4C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80103FAC);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010405C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80104104);

void func_801041CC(u8 *work);
void func_80104240(u8 *work);

/* Runs the setup step first and the update step afterwards. */
void func_8010418C(u8 *work) {
    if (work[0xA] == 0) {
        func_801041CC(work);
    } else {
        func_80104240(work);
    }
}

extern s32 D_800B51C4;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801041CC(u8 *work) {
    s16 temp_v0;

    temp_v0 = func_80031BEC(work + 0x14, &D_800B51C4, M2C_FIELD(work, s16 *, 0x56), 0x80);
    if ((temp_v0 << 0x10) != 0) {
        M2C_FIELD(work, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(work, s16 *, 0x56) + temp_v0) & 0xFFF);
        return;
    }
    M2C_FIELD(work, u8 *, 0xA) = (u8) (M2C_FIELD(work, u8 *, 0xA) + 1);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80104240);

void func_801043A8(u8 *work);
void func_80104470(u8 *work);

/* Runs the setup step first and the update step afterwards. */
void func_80104368(u8 *work) {
    if (work[0xA] == 0) {
        func_801043A8(work);
    } else {
        func_80104470(work);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801043A8);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80104470(u8 *work) {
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

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801044F8);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801045F8);

void func_80104618(u8 *work) {
    D_80117630[work[0x8]](work);
}

void func_80104654(StageEffect *effect) {
    initStageEffect(effect);
}

void func_80031988(void *work);

/* Fades and grows the effect until its counter runs out, then closes it. */
void func_801048E4(StageEffect *effect) {
    if (--effect->xA.bytes.high == 0) {
        func_80031988(effect);
    } else {
        effect->color += 0xFFDFDFE0;
        effect->x24 += 8;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80104948);

/* Shrinks and fades the effect, and closes it once its size reaches zero. */
void func_80104A2C(StageEffect *effect) {
    s16 size = effect->x24;

    if (size <= 0) {
        func_80031988(effect);
    } else {
        effect->x24 = size - 8;
        effect->color -= effect->x26;
    }
}

/* Fades and resizes the effect until its counter runs out, then closes it. */
void func_80104A80(StageEffect *effect) {
    if (effect->x9 == 0) {
        func_80031988(effect);
    } else {
        effect->color += 0xFFF5F5F6;
        effect->x24 += effect->variant;
        effect->x9--;
    }
}

void func_80104AF0(u8 *work) {
    D_80117660[work[0x3]](work);
}

void func_80104B2C(u8 *work) {
    D_80117664[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80104B68);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80104C9C);
void *func_80036294(s8);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80104F10(void *arg0) {
    void *temp_v0;

    temp_v0 = func_80036294(M2C_FIELD(arg0, s8 *, 0xC));
    M2C_FIELD(temp_v0, u8 *, 0xC) = (u8) (M2C_FIELD(temp_v0, u8 *, 0xC) - 1);
    func_80031988(arg0);
}

void func_80104F54(u8 *work) {
    D_80117670[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80104F90);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80105088);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80105548);

void func_801059E4(u8 *work) {
    D_80117720[work[0x3]](work);
}

void func_80105A20(u8 *work) {
    D_80117740[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80105A5C);
extern s32 (*D_8011774C[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80105E98(UpdateActor *arg0) {
    D_8011774C[arg0->step]();
    func_80051B68(arg0, 5, -1, 0);
}

M2C_UNK func_80031A4C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80105EF4(void) {
    func_80031A4C();
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80105F14);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80106248);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80106408);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801066AC);
M2C_UNK func_80042314(struct PL_WORK2 *);
extern s16 D_80098A72;
extern s8 D_800C356C;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80106834(void) {
    if ((D_800C356C == 2) && (D_80098A72 == 0)) {
        D_800C356C += 1;
        func_80042314(&Player_work);
    }
}
/* Warning: struct PL_WORK2 is not defined (only forward-declared) */

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010688C);

void func_801068E4(u8 *work) {
    D_80117764[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80106920);

void func_801069B8(u8 *work) {
    D_80117770[work[0x9]](work);
}

M2C_UNK func_80031A4C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801069F4(void) {
    func_80031A4C();
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80106A14);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80106A9C);

void func_80106DD4(u8 *work) {
    D_80117764[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80106E10);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80106E18);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80106E8C);

void func_80106F6C(u8 *work) {
    D_80117784[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80106FA8);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801070D8);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010710C);
M2C_UNK func_80031A4C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80107114(void) {
    func_80031A4C();
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80107134);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010713C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801071C4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80107248);
M2C_UNK func_80031A4C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80107318(void) {
    func_80031A4C();
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80107338);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80107340);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80107410);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80107480);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010750C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80107640);
M2C_UNK func_80031A4C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801078B4(void) {
    func_80031A4C();
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801078D4);
M2C_UNK Sce_flag_on(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801079DC(void *arg0) {
    if ((Sce_flag_test(0x4C) == 0) && (Sce_flag_test(0x644) == 0)) {
        Sce_flag_on(0x644);
        MojiTaskExec2(4, 7);
    }
    M2C_FIELD(arg0, s8 *, 8) = 0;
}

M2C_UNK Sce_flag_on(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);
extern s16 D_800B51C6;
extern s8 D_800B5224;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80107A38(void *arg0) {
    u8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 0xA);
    switch (temp_v1) {                              /* irregular */
    case 0:
        if ((Sce_flag_test(0x4C) != 0) || (Sce_flag_test(0x645) != 0) || (D_800B5224 == 0)) {
            M2C_FIELD(arg0, s8 *, 8) = 0;
            M2C_FIELD(arg0, s8 *, 9) = 0;
            return;
        }
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
        return;
    case 1:
        if (D_800B5224 == 0) {
            if (D_800B51C6 >= -0x22) {
                Sce_flag_on(0x645);
                MojiTaskExec2(4, 9);
            }
            M2C_FIELD(arg0, s8 *, 8) = 0;
            M2C_FIELD(arg0, s8 *, 9) = 0;
            M2C_FIELD(arg0, u8 *, 0xA) = 0U;
        }
        return;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80107B1C);
M2C_UNK Sce_flag_on(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);
extern s32 D_80098B20;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80107C48(void *arg0) {
    u8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 0xA);
    switch (temp_v1) {                              /* irregular */
    case 0:
        if ((Sce_flag_test(0x53) != 0) || (Sce_flag_test(0x64A) != 0)) {
            M2C_FIELD(arg0, s8 *, 8) = 0;
            M2C_FIELD(arg0, s8 *, 9) = 0;
            return;
        }
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    case 1:
        if (D_80098B20 != 0) {
            M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
            return;
        }
        return;
    case 2:
        if (D_80098B20 == 0) {
            Sce_flag_on(0x64A);
            MojiTaskExec2(0, 0x10);
            M2C_FIELD(arg0, s8 *, 8) = 0;
            M2C_FIELD(arg0, s8 *, 9) = 0;
            M2C_FIELD(arg0, u8 *, 0xA) = 0U;
        }
        break;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80107D40);

void func_80107DA0(u8 *work) {
    D_80117838[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80107DDC);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80108090);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010834C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80108530);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80108824);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80108840);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801088B4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80108978);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80108AA4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80108B44);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80108B70);

void func_80108F14(u8 *work) {
    D_80118208[work[0x8]](work);
}

extern u8 D_801181FC[];
void func_8002F9C4(s32, s32);
void func_80109110(UpdateActor *);

/* Sets up a new townsperson: settings for its kind, home position and angle,
 * activity range and first routine, then runs one update. */
void func_80108F50(SpawnActor *actor) {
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
    actor->table = D_801181FC;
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
    func_80109110((UpdateActor *)actor);
}

extern ActorParams D_80117CAC[];
s32 func_8010B87C(struct ACTOR_WORK *, s16, s32);
void func_8010B6D4(UpdateActor *);
extern void (*D_80118214[])(UpdateActor *);

void func_80109110(UpdateActor *actor) {
    ActorParams *params = &D_80117CAC[actor->kind];
    UpdateState *state = &actor->state;

    if (!(func_8010B87C((struct ACTOR_WORK *)actor, 0, state->range) & 0xFF)) {
        return;
    }
    saveActorPose(actor);
    if (state->flags & 2) {
        func_8010B6D4(actor);
    }
    D_80118214[actor->step](actor);

    finishActorUpdate(actor, state, params);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801092CC);

void func_801092EC(u8 *work) {
    D_80118238[work[0xa]](work);
}

extern u8 D_80118248[][16];

s32 func_8010B7DC(u8 kind);
s32 rand(void);

/* Starts the idle action and picks a random wait from the actor's table row. */
void func_80109328(StageNpc *npc) {
    u8 *waits = D_80118248[npc->param0 & 3];

    npc->action = func_8010B7DC(npc->kind);
    npc->timer = waits[rand() & 0xF];
    npc->step++;
}

s32 func_8010B73C(u8 kind);

/* When the wait ends, starts the next action and sets how long it lasts. */
void func_80109398(StageNpc *npc) {
    if (--npc->timer == 0) {
        if (npc->kind == 0x49) {
            npc->timer = 120;
        } else {
            npc->timer = 1;
        }
        npc->action = func_8010B73C(npc->kind);
        npc->step++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010940C(void *arg0) {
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

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80109474);

void func_80109490(u8 *work) {
    D_80118288[work[0xa]](work);
}

s32 func_8010B82C(void *, s32);

/* Resets the route counters and sets the walking speed. */
void func_801094CC(StageNpc *npc) {
    npc->x35C = 0;
    npc->x366 = npc->param0 * 8;
    npc->x35E = npc->x366;
    npc->speedX = func_8010B82C(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->step++;
}

extern u8 D_801182B4[], D_801182F4[], D_80118314[];
s32 func_8010B7EC(u8 kind);

/* Picks a patrolling actor's next move at random: walk, stand, or turn round.
 * The options select one of four tables of choices. */
void func_80109524(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *delays = D_801182F4;
    u8 *choices = D_801182B4 + (actor->options & 0x30);
    u8 choice = choices[rand() & 0xF];

    switch (choice) {
    case 0:
        actor->action = func_8010B7EC(actor->kind);
        actor->speed = func_8010B82C(actor, 1);
        break;
    case 1:
        delays += 0x10;
        actor->action = func_8010B7DC(actor->kind);
        break;
    default:
        if (state->lane == state->limit) {
            choice = 0xFF;
        } else {
            actor->action = func_8010B7EC(actor->kind);
            if (state->returning != 0) {
                actor->targetAngle = state->homeAngle;
            } else {
                actor->targetAngle = (state->homeAngle + 0x800) & 0xFFF;
            }
            delays = D_80118314;
        }
        break;
    }
    state->timer = delays[rand() & 0xF];
    if (choice != 0xFF) {
        actor->phase += choice + 1;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80109688);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010976C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80109794);

s16 func_80031D5C(s16 target, s16 current, s16 step);

/* Turns towards the target angle, then waits 20 frames in the idle action. */
void func_80109810(StageNpc *npc) {
    s16 turn = func_80031D5C(npc->targetAngle, npc->angle, 0x40);

    if (turn == 0) {
        npc->timer = 20;
        npc->action = func_8010B7DC(npc->kind);
        npc->step++;
    }
    npc->angle = (npc->angle + turn) & 0xFFF;
}

/* When the wait ends, starts the next action with a 70 frame timer. */
void func_8010988C(StageNpc *npc) {
    if (--npc->timer == 0) {
        npc->action = func_8010B73C(npc->kind);
        npc->timer = 70;
        npc->step++;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801098F0(void *arg0) {
    u16 temp_v0;
    u8 temp_a0;
    u8 temp_a0_2;
    void *temp_s1;

    temp_s1 = arg0 + 0x348;
    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        temp_a0 = M2C_FIELD(arg0, u8 *, 2);
        if (temp_a0 != 0x49) {
            M2C_FIELD(arg0, s8 *, 0xAC) = func_8010B7DC(temp_a0);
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
            M2C_FIELD(arg0, s8 *, 0xAC) = func_8010B7EC(temp_a0_2);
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

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801099D8);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80109A94(struct ACTOR_WORK *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x350) - 1;
    M2C_FIELD(arg0, u16 *, 0x350) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        if (func_8010B87C(arg0, 0x40, 0x64) & 0xFF) {
            if (M2C_FIELD(arg0, s16 *, 0x35E) >= (M2C_FIELD(arg0, s16 *, 0x366) - 5)) {
                M2C_FIELD(arg0, u16 *, 0x350) = 0x3CU;
                return;
            }
            M2C_FIELD(arg0, s8 *, 0xAC) = func_8010B7EC(M2C_FIELD(arg0, u8 *, 2));
            M2C_FIELD(arg0, s8 *, 0xA) = 4;
            M2C_FIELD(arg0, s16 *, 0x64) = (s16) ((M2C_FIELD(arg0, u16 *, 0x56) + 0x800) & 0xFFF);
            return;
        }
        M2C_FIELD(arg0, s8 *, 0xA) = 1;
    }
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

/* When the animation ends, starts the turning action and moves to step 8. */
void func_80109B38(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->step = 8;
        npc->action = func_8010B7EC(npc->kind);
    }
}

void func_80109B7C(u8 *work) {
    D_80118324[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80109BB8);

extern u8 D_80118340[], D_80118350[];

/* Picks a patrolling actor's next move at random: walk on, stand, or look behind.
 * D_80118350 holds sixteen delays for each. */
void func_80109BEC(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *delays = D_80118350;

    switch (D_80118340[rand() & 0xF]) {
    case 0:
        if (state->lane == 0) {
            actor->phase += 1;
        } else {
            actor->phase += 2;
        }
        if (actor->options & 8) {
            actor->speed = func_8010B82C(actor, 2);
            actor->action = 2;
        } else {
            actor->speed = func_8010B82C(actor, 1);
            actor->action = func_8010B7EC(actor->kind);
        }
        delays = D_80118350;
        break;
    case 1:
        actor->action = func_8010B7DC(actor->kind);
        delays += 0x10;
        actor->phase += 3;
        break;
    case 2:
        actor->action = func_8010B7EC(actor->kind);
        delays += 0x20;
        state->laneAngle = (actor->rot.y + 0x800) & 0xFFF;
        actor->phase += 4;
        break;
    }
    state->timer = delays[rand() & 0xF];
}

/* Walks one step of a patrol. The position is reset at either end of the line so
 * that errors do not build up. */
void func_80109D58(NpcActor *actor) {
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
    } else if ((u8)func_8010B87C((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
        actor->action = func_8010B7DC(actor->kind);
        state->timer = 60;
        actor->phase = 6;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80109F2C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010A05C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010A084);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010A12C(struct ACTOR_WORK *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x350) - 1;
    M2C_FIELD(arg0, u16 *, 0x350) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        if (func_8010B87C(arg0, 0x40, 0x64) & 0xFF) {
            M2C_FIELD(arg0, s8 *, 0xAC) = func_8010B7EC(M2C_FIELD(arg0, u8 *, 2));
            M2C_FIELD(arg0, u16 *, 0x350) = 0x64U;
            M2C_FIELD(arg0, s8 *, 0xA) = 5;
            M2C_FIELD(arg0, s16 *, 0x364) = (s16) ((M2C_FIELD(arg0, u16 *, 0x56) + 0x800) & 0xFFF);
            return;
        }
        M2C_FIELD(arg0, s8 *, 0xA) = 1;
    }
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

void func_8010A1B8(u8 *work) {
    D_80118380[work[0xa]](work);
}

/* Sets the walking speed and reads the route limits from the parameters. */
void func_8010A1F4(StageNpc *npc) {
    npc->speedX = func_8010B82C(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->x35C = npc->param0 * 16;
    npc->x35E = npc->param1 * 16;
    npc->step++;
}

extern u8 D_8011839C[], D_801183AC[], D_801183BC[], D_801183CC[], D_801183DC[];

/* Picks the next thing a wandering actor does (walk on, stand, run home or turn)
 * from random tables, and how long it lasts. */
void func_8010A250(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;
    u8 *choices;
    u8 *runChances;
    u8 *delays;
    u8 choice;
    u16 x;
    u16 z;

    if (actor->kind == 0x2A) {
        choices = D_801183AC;
        runChances = D_801183CC;
        delays = D_801183DC;
    } else {
        choices = D_8011839C;
        runChances = D_801183BC;
        delays = D_801183DC;
    }
    choice = choices[rand() & 0xF];
    switch (choice) {
    case 0:
        if ((actor->options & 8) || runChances[rand() & 0xF]) {
            actor->action = 2;
            actor->speed = func_8010B82C(actor, 2);
        } else {
            actor->action = func_8010B7EC(actor->kind);
            actor->speed = func_8010B82C(actor, 1);
        }
        break;
    case 1:
        actor->action = func_8010B7DC(actor->kind);
        break;
    case 2:
        x = actor->pos.x - state->home.x + (state->width >> 1);
        z = actor->pos.z - state->home.z + (state->depth >> 1);
        if (x < state->width && z < state->depth) {
            actor->speed = func_8010B82C(actor, 1);
            actor->action = 2;
        } else {
            choice = 0xFF;
        }
        break;
    default:
        actor->targetAngle = rand() & 0xFFF;
        actor->action = func_8010B7EC(actor->kind);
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
void func_8010A478(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;

    if ((u8)func_8010B87C((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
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

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010A618);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010A640(struct ACTOR_WORK *arg0) {
    u16 temp_v0_2;
    u8 temp_v0;

    if (func_8010B87C(arg0, 0x40, 0x64) & 0xFF) {
        temp_v0 = M2C_FIELD(arg0, u8 *, 0xA);
        M2C_FIELD(arg0, u8 *, 0xA) = 6U;
        M2C_FIELD(arg0, s16 *, 0x360) = (s16) temp_v0;
        M2C_FIELD(arg0, s16 *, 0x362) = (s16) M2C_FIELD(arg0, u8 *, 0xAC);
        M2C_FIELD(arg0, u8 *, 0xAC) = func_8010B7DC(M2C_FIELD(arg0, u8 *, 2));
        return;
    }
    temp_v0_2 = M2C_FIELD(arg0, u16 *, 0x350) - 1;
    M2C_FIELD(arg0, u16 *, 0x350) = temp_v0_2;
    if ((temp_v0_2 << 0x10) == 0) {
        M2C_FIELD(arg0, u8 *, 0xA) = 1U;
    }
    func_8002FEA4(arg0, (s32) M2C_FIELD(arg0, s16 *, 0x44), 0, 0);
    M2C_FIELD(arg0, u16 *, 0x56) = (u16) ((M2C_FIELD(arg0, u16 *, 0x56) + 0x80) & 0xFFF);
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010A6E8);

/* Prepares a half turn, after which step 1 follows. */
void func_8010A74C(StageNpc *npc) {
    npc->targetAngle = (npc->angle + 0x800) & 0xFFF;
    npc->action = func_8010B7EC(npc->kind);
    npc->x366 = 1;
    npc->step = 5;
}

void func_8010A79C(u8 *work) {
    D_801183EC[work[0x34b]](work);
}

s32 func_80063BC8(void *, s32, s32, s32);

/* Starts a conversation: remembers the pose to return to and sets the turn rate
 * to an eighth of the angle to the player. */
void func_8010A7D8(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = func_8010B7DC(actor->kind);
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010A8C4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010A998);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010AA3C);

u8 func_8010AA3C(NpcActor *actor);

/* Turns back to the angle held before the conversation, then resumes the old
 * action and routine. */
void func_8010AAC0(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = func_80031D5C(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || func_8010AA3C(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

void func_8010AB84(u8 *work) {
    D_801183FC[work[0x34b]](work);
}

/* Starts a conversation: remembers the pose to return to and sets the turn rate
 * to an eighth of the angle to the player. */
void func_8010ABC0(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = func_8010B7DC(actor->kind);
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010ACAC);

/* Turns back to the angle held before the conversation, then resumes the old
 * action and routine. */
void func_8010AD80(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = func_80031D5C(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || func_8010AA3C(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

void func_8010AE44(u8 *work) {
    D_80118408[work[0x34b]](work);
}

/* Starts a conversation. If the player is not in front, the actor takes a turning
 * step first and uses its second voice line. */
void func_8010AE80(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;
    u8 voice;

    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    if ((u8)func_8010B87C((struct ACTOR_WORK *)actor, 0xFA, 0xC8)) {
        actor->action = func_8010B7DC(actor->kind);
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
void func_8010AFD4(StageNpc *npc) {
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
void func_8010B024(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->action = func_8010B7DC(npc->kind);
        npc->action = npc->talk.arrivalAction;
        npc->talk.flags |= 2;
        npc->routine = npc->nextRoutine & 7;
    }
}

void func_8010B088(u8 *work) {
    D_80118420[work[0x34b]](work);
}

extern s32 D_800A396C;
s32 func_80031198(ActorVector *, ActorVector *);
void func_80039FAC(ActorFixed *, s32, s32, s32);

/* Starts a conversation with the player held still and the camera aimed at the
 * speaker. */
void func_8010B0C4(NpcActor *actor) {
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
    actor->action = func_8010B7DC(actor->kind);
    state->turnRate = NPC_ABS(func_80031BEC(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    state->step++;
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010B224);
extern M2C_UNK D_800B51C4;
extern s8 Game_work;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010B2AC(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(arg0, s16 *, 0x56) + func_80031BEC(arg0 + 0x14, &D_800B51C4, M2C_FIELD(arg0, s16 *, 0x56), M2C_FIELD(arg0, s16 *, 0x34E))) & 0xFFF);
    if (*D_800987B0 == 0) {
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) & 0xFFFB);
        M2C_FIELD(arg0, u8 *, 0x34B) = (u8) (M2C_FIELD(arg0, u8 *, 0x34B) + 2);
        M2C_FIELD(arg0, s8 *, 0xAC) = func_8010B7DC(M2C_FIELD(arg0, u8 *, 2));
        func_80039E18();
        return;
    }
    if (Game_work == 6) {
        M2C_FIELD(arg0, u8 *, 0x34B) = (u8) (M2C_FIELD(arg0, u8 *, 0x34B) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010B364);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010B3BC);

void func_8010B490(u8 *work) {
    D_80118434[work[0x34b]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010B4CC);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010B5B4);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010B634(void *arg0) {
    s16 temp_s1;

    temp_s1 = func_80031D5C(M2C_FIELD(arg0, s16 *, 0x34C), M2C_FIELD(arg0, s16 *, 0x56), M2C_FIELD(arg0, s16 *, 0x34E));
    if ((M2C_FIELD(arg0, s8 *, 0xA7) < 0) && ((temp_s1 << 0x10) == 0)) {
        M2C_FIELD(arg0, u8 *, 0xAC) = func_8010B7DC(M2C_FIELD(arg0, u8 *, 2));
        M2C_FIELD(arg0, u8 *, 0xAC) = (u8) M2C_FIELD(arg0, u8 *, 0x34A);
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) | 2);
        M2C_FIELD(arg0, s8 *, 9) = (s8) (M2C_FIELD(arg0, u8 *, 0xD) & 7);
    }
    M2C_FIELD(arg0, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(arg0, s16 *, 0x56) + temp_s1) & 0xFFF);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010B6D4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010B73C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010B7DC);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010B7EC);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010B82C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010B87C);

extern void (*D_80118440[])(UpdateActor *);

/* Save the previous pose, run the handler for this kind of actor and draw its shadow. */
void func_8010B924(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_80118440[actor->pad3[0]](actor);
    if (actor->flags & 2) {
        func_8002C8CC(actor, 12, 0x200, 0);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010B9F0);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010BB8C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010BFC4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010C0DC);
M2C_UNK func_8010C504();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010C23C(void *arg0) {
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
    func_8010C504();
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010C2AC);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010C388);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010C400);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010C420);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010C46C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010C504);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010C56C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010C64C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010C764);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010C93C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010CAD4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010D3E8);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010D408);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010D4C4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010D5B0);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D718(void *arg0) {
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
void func_8010D7A0(void *arg0) {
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

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010D804);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010D85C(void *arg0) {
    s8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, s8 *, 0x385);
    if (temp_v0 == 0) {
        M2C_FIELD(arg0, s8 *, 0xA) = 1;
        return;
    }
    M2C_FIELD(arg0, s8 *, 0x385) = (s8) (temp_v0 - 1);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010D88C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010D928);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010D9F8);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010DA34);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010DB44(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xAC) = 0;
    func_800322A8(arg0, 0, 0);
    M2C_FIELD(arg0, s8 *, 0x385) = 0xA;
    M2C_FIELD(arg0, s8 *, 0x1DE) = 0x5A;
    M2C_FIELD(arg0, s8 *, 0xA) = 1;
    M2C_FIELD(arg0, s8 *, 0x387) = 1;
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010DB94);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010DC5C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010DDCC);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010DEC0(void *arg0) {
    s8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, s8 *, 0x385);
    if (temp_v0 != 0) {
        M2C_FIELD(arg0, s8 *, 0x385) = (s8) (temp_v0 - 1);
        return;
    }
    M2C_FIELD(arg0, s8 *, 9) = 0;
    M2C_FIELD(arg0, s16 *, 0x44) = 0x50;
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010DEF4);

void func_8010E048(u8 *work) {
    D_801184E4[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010E084);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E12C(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA6) == 2) {
        M2C_FIELD(arg0, s8 *, 0xA) = 2;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E148(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0x395) = (u8) (M2C_FIELD(arg0, u8 *, 0x395) + 8);
    if (M2C_FIELD(arg0, s8 *, 0xA6) == 1) {
        M2C_FIELD(arg0, s8 *, 0xA) = 3;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E170(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0x395) - 8;
    M2C_FIELD(arg0, u8 *, 0x395) = temp_v0;
    if ((u32) (temp_v0 & 0xFF) < 0x21U) {
        M2C_FIELD(arg0, s8 *, 0xA) = 4;
        M2C_FIELD(arg0, u8 *, 0xCA) = (u8) (M2C_FIELD(arg0, u8 *, 0xCA) & 0xFD);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010E1A8);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010E244);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010E30C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010E3F8);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010E504);
M2C_UNK Sound_call2(M2C_UNK, void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E6E8(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA6) == 1) {
        M2C_FIELD(arg0, s16 *, 0x46) = -0x200;
        M2C_FIELD(arg0, s8 *, 0xA) = 1;
        M2C_FIELD(arg0, s8 *, 0x74) = 1;
        Sound_call2(0x15F, arg0 + 0x14);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010E730);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E7CC(void *arg0) {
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

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010E83C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010EB10);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010EB98);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010EC98);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010ED4C(void *arg0) {
    func_8010D718(arg0);
    M2C_FIELD(arg0, s8 *, 0x387) = 1;
    M2C_FIELD(arg0, s8 *, 0x64) = 0x10;
    M2C_FIELD(arg0, s8 *, 0x65) = 0x10;
    M2C_FIELD(arg0, s8 *, 0x66) = 0x10;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010ED8C(void *arg0) {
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

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010EDF4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010EEAC);
s32 func_8004B414(UpdateActor *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010EF4C(UpdateActor *arg0) {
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

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010EFD4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010F310);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010F4A0);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010F588);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010F61C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F658(void *arg0) {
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

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010F6E8);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010F7B8);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F8BC(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 2;
        M2C_FIELD(arg0, u8 *, 9) = (u8) (M2C_FIELD(arg0, u8 *, 9) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010F8E4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010F928);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010F9D0);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010FA04(void *arg0) {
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
void func_8010FA48(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        M2C_FIELD(arg0, s8 *, 8) = 1;
        M2C_FIELD(arg0, s8 *, 9) = 0;
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) & 0xFFFD);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010FA74);

void func_8010FB74(u8 *work) {
    D_80118570[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010FBB0);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010FBF8);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010FD0C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010FE28);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010FEF4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8010FFF8);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80110070);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801102D4);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801103DC(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA7) < 0) {
        M2C_FIELD(arg0, s8 *, 8) = 2;
        M2C_FIELD(arg0, s8 *, 9) = 0;
        M2C_FIELD(arg0, u16 *, 0x348) = (u16) (M2C_FIELD(arg0, u16 *, 0x348) & 0xFFFD);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80110408);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8011043C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801105BC);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8011070C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80110870);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801109F0);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80110A10);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80110D6C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80110E1C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80110FF4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80111004);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80111230);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80111474);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801114F0);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801115A8);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80111634);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801116A4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80111814);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801119CC);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80111B50);
M2C_UNK func_8003187C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80111E70(void) {
    func_8003187C();
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80111E90);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80111F88);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80112180);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80112348);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80112638);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80112850);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80112A54);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80112B64);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80112D7C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80112F78);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8011305C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801131F8);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8011341C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801134E4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80113758);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80113794);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801137D0);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801138B8);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801138C0);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80113910);
M2C_UNK func_8001E6C0(M2C_UNK, M2C_UNK, M2C_UNK);
extern M2C_UNK *D_800BC7F0;
extern M2C_UNK D_8011862C;
extern M2C_UNK D_801186F4;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80113958(void *arg0) {
    func_8001E6C0(0, 0, 0);
    D_800BC7F0 = &D_8011862C;
    M2C_FIELD(arg0, M2C_UNK **, 0xA4) = &D_801186F4;
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801139A8);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801139E8);

void func_80113C58(u8 *work) {
    D_801189D4[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80113C94);

s32 func_80113F8C(PaletteAnim *anim);
void func_80113D98(SequenceWork *work);
void Close_EVE_WORK(void *work);

/* Advances the timer. When the delay has passed and func_80113F8C reports the
 * end, closes the work. The per-frame update runs either way. */
void func_80113D30(SequenceWork *work) {
    work->timer++;
    if (work->timer > work->delay && func_80113F8C(work)) {
        Close_EVE_WORK(work);
    }
    func_80113D98(work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80113D98);

extern u16 D_800AD168[];

/* Advance a palette animation to its next step. Returns -1 once it has ended. */
s32 func_80113F8C(PaletteAnim *anim) {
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

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80114040);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80114088);
s32 Sce_flag_test(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80114138(void *arg0) {
    if (Sce_flag_test(0x60D) != 0) {
        M2C_FIELD(arg0, s8 *, 9) = 0;
        M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8011417C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801142D4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801144F4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8011459C);

void func_80114620(u8 *work) {
    D_80118C34[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8011465C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80114748);

void func_80114960(u8 *work) {
    D_80118C3C[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_8011499C);
s32 Sce_flag_test(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801149A8(void *arg0) {
    if (Sce_flag_test(0x60C) != 0) {
        M2C_FIELD(arg0, s8 *, 8) = 2;
        M2C_FIELD(arg0, s8 *, 9) = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801149E4);

void func_80114B8C(u8 *work) {
    D_80118C48[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80114BC8);

void func_80114CF0(u8 *work) {
    D_80118C60[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80114D2C);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80114E98);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80114F98);
M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);
extern u8 D_80098788;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80115060(void *arg0) {
    if (D_80098788 == 0) {
        Sound_call(0x31, 0, 0);
        M2C_FIELD(arg0, u8 *, 9) = (u8) (M2C_FIELD(arg0, u8 *, 9) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801150B0);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801150D4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_801150F4);
INCLUDE_ASM("config/overlay/splat.us.ST13/../../../asm/ST13/ovl0__progbin_r3_st13.bin/nonmatchings/Code801002E8", func_80115268);

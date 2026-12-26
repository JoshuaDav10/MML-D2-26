#include "common.h"
#include "auto_draft.h"

/* Split from Code80100BB0.c. Jump tables are aligned to 8 bytes from the
 * start of each original source file, and the tables on either side of
 * this point are aligned differently. The original boundary lies after
 * func_80105CA8 and no later than func_80109B1C. */

extern void (*D_8010D82C[])(void);
extern void (*D_8010D808[])(void);
extern void (*D_8010D81C[])(void);

typedef struct EVE_WORK {
    u8  pad0[0x4];
    u8  x4;       /* 0x04 - "already fired" latch, set to 0xFF */
} EVE_WORK;

/* Views of the actor struct used by the ST0C step/sweep handlers. Kept as
 * separate typedefs (rather than merged into WORK/ACTOR_WORK) because only the
 * OFFSETS matter and separate views cannot shift each other's fields. */
typedef struct SWEEP_WORK {
    u8  pad0[0x9];
    u8  x9;                      /* 0x009 routine */
    u8  padA[0xC - 0xA];
    s16 xC;                      /* 0x00C */
    u8  padE[0x22 - 0xE];
    u8  x22;                     /* 0x022 */
    u8  pad23[0x38 - 0x23];
    s16 x38;                     /* 0x038 */
    s16 x3A;                     /* 0x03A */
} SWEEP_WORK;
s16 x;
s16 y;
s16 z;
s16 unk6;
u16     x16;
s8      routine_0;
s16 x0;
s16 x4;
s16 x6;
s16 x8;
s16 xC;
s16 xE;
void func_800318D8(void);
void func_80031988(void);

INCLUDE_ASM("config/overlay/splat.us.ST0CB/../../../asm/ST0CB/ovl0__progbin_r3_st0c.bin/nonmatchings/Code80109B1C", func_80109B1C);

s32 func_8002FFC4(void *, void *, s32, s16, s32, s32);
extern u8 D_8010D740[][8];

/* Speed up along the path and move on when the next point is close. */
void func_80109F28(u8 *work) {
    u8 *st = work + 0xCC;
    u8 *pos;

    if (M2C_FIELD(work, s16 *, 0x44) != 0x140) {
        M2C_FIELD(work, s16 *, 0x44) += M2C_FIELD(work, u16 *, 0x4C);
    }
    if (M2C_FIELD(work, s16 *, 0x56) != 0x800) {
        M2C_FIELD(work, s16 *, 0x56) -= 0xA;
        if (M2C_FIELD(work, s16 *, 0x56) < 0x800) {
            M2C_FIELD(work, s16 *, 0x56) = 0x800;
        }
    }
    pos = work + 0x14;
    func_8002FFC4(pos, work + 0x1C, M2C_FIELD(work, s16 *, 0x56) + 0x800, M2C_FIELD(work, s16 *, 0x44), 0, 0);
    func_8010A048((void *)work);
    M2C_FIELD(st, s32 *, 0x10) = func_800302E4((void *)pos, (void *)D_8010D740[st[0x20]]);
    if (M2C_FIELD(st, s32 *, 0x10) < 0x25D) {
        M2C_FIELD(st, s32 *, 0x14) = M2C_FIELD(st, s32 *, 0x10) = func_800302E4((void *)pos, (void *)D_8010D740[st[0x20] - 1]);
        work[9] = 3;
        st[0x21] = 0x3C;
        M2C_FIELD(st, s16 *, 0x1E) = 0x400;
        M2C_FIELD(work, s16 *, 0x44) = 0;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0CB/../../../asm/ST0CB/ovl0__progbin_r3_st0c.bin/nonmatchings/Code80109B1C", func_8010A048);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010A0B4(void *arg0) {
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0xCC), u8 *, 2) != 0x33) {
        M2C_FIELD(arg0, u8 *, 0xEE) = (u8) (M2C_FIELD(arg0, u8 *, 0xEE) & 0xFE);
    }
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0xD0), u8 *, 2) != 0x33) {
        M2C_FIELD(arg0, u8 *, 0xEE) = (u8) (M2C_FIELD(arg0, u8 *, 0xEE) & 0xFD);
    }
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0xD4), u8 *, 2) != 0x33) {
        M2C_FIELD(arg0, u8 *, 0xEE) = (u8) (M2C_FIELD(arg0, u8 *, 0xEE) & 0xFB);
    }
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0xD8), u8 *, 2) != 0x33) {
        M2C_FIELD(arg0, u8 *, 0xEE) = (u8) (M2C_FIELD(arg0, u8 *, 0xEE) & 0xF7);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0CB/../../../asm/ST0CB/ovl0__progbin_r3_st0c.bin/nonmatchings/Code80109B1C", func_8010A15C);

extern u8 D_8010D7AC[];
extern u8 D_8010D7B8[];
void func_8002F9C4(s32, s32);
typedef struct { u8 b[8]; } Bytes8_8010A2A4;

/* Stops the actor where it is and picks its next routine. */
void func_8010A2A4(u8 *actor) {
    *(Bytes8_8010A2A4 *)(actor + 0xAC) = *(Bytes8_8010A2A4 *)(actor + 0x14);
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x44) = 0;
    *(s32 *)(actor + 0x48) = 0;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x70) = 0;
    *(s32 *)(actor + 0x74) = 0;
    actor[0] |= 6;
    func_8002F9C4((s32)actor, 0);
    *(void **)(actor + 0x78) = D_8010D7AC;
    *(void **)(actor + 0x10) = D_8010D7B8;
    if (*(s8 *)(actor + 0xD) != 0) {
        actor[8] = 3;
    } else {
        actor[8] = 1;
    }
    actor[0xA] = 0;
    *(s32 *)(actor + 0xB4) = 0x808080;
}

#include "stage_npc_actor.h"

extern NpcActor *D_800B5334;
extern u8 Moji_flag[8];
extern u8 Player_work[];
void func_80063BC8(void *, s32, s32, s32);
extern s16 D_800B5206;
extern u16 D_800C1B60;
extern u8 D_800C1B91;

/* Notices the player addressing this actor from in front. In area 0x1B it
 * opens message 0xD2 first and reports once the reply is in; anywhere else it
 * reports at once. */
void func_8010A35C(NpcActor *actor) {
    s32 flag;
    s32 diff;

    if (*(s8 *)&D_800C1B60 == 0x1B) {
        if (actor->phase == 0) {
            if (D_800B5334 == actor) {
                D_800B5334 = NULL;
                diff = ((D_800B5206 & 0xFFF) - (*(u16 *)&actor->rot.y & 0xFFF) + 0x180) & 0xFFF;
                if (diff < 0x300 && !(*(u32 *)&Moji_flag & 0x08000000)) {
                    func_80063BC8(Player_work, 0, 0, 0xD2);
                    actor->phase = 1;
                }
            }
        } else {
            flag = *(u32 *)&Moji_flag;
            if (!(flag & 0x08000000)) {
                if ((flag & 0xFF) == 0) {
                    D_800C1B91 = 1;
                    actor->phase = 0;
                } else if ((flag & 0xFF) == 1) {
                    actor->phase = 0;
                }
            }
        }
    } else {
        if (D_800B5334 == actor) {
            D_800B5334 = NULL;
            diff = ((D_800B5206 & 0xFFF) - (*(u16 *)&actor->rot.y & 0xFFF) + 0x180) & 0xFFF;
            if (diff < 0x300) {
                D_800C1B91 = 1;
            }
        }
    }
}

extern u8 Player_work[];
void func_80063BC8(void *, s32, s32, s32);
extern s8 D_800987B0;
/* Wait for the player to touch this actor, then show its message. */
void func_8010A4B4(u8 *actor) {
    u8 *player = Player_work;

    switch (actor[0xA]) {
    case 0:
        actor[0xA]++;
        M2C_FIELD(actor, s32 *, 0x44) = 0;
        M2C_FIELD(actor, s32 *, 0x48) = 0;
    case 1:
        if (M2C_FIELD(player, u8 **, 0x184) == actor) {
            func_80063BC8(actor + 0x14, 0, 0, M2C_FIELD(actor, s8 *, 0xC));
            actor[0xA]++;
        }
        break;
    case 2:
        if (D_800987B0 == 0) {
            actor[0xA] = 1;
        }
        break;
    }
}

void func_8010A570(void) {
    func_800318D8();
}

M2C_UNK func_80051BAC(void *);
extern s32 (*D_8010D7D0[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010A590(void *arg0) {
    D_8010D7D0[M2C_FIELD(arg0, u8 *, 8)]();
    func_80051BAC(arg0);
}

INCLUDE_ASM("config/overlay/splat.us.ST0CB/../../../asm/ST0CB/ovl0__progbin_r3_st0c.bin/nonmatchings/Code80109B1C", func_8010A5E0);

typedef struct { s32 x, y, z, pad; } ShotFixed;
typedef struct { s16 x, y, z, pad; } ShotVector;
s32 func_80037694(void *, s32);
s32 func_8010AB60(void *);
s32 func_8010ACA4(void *, s32);

/* Move the shot until it hits something or its lifetime runs out. */
void func_8010A9E8(u8 *work) {
    u8 life;

    if (func_80037694(work, 0) || M2C_FIELD(work, s16 *, 0x7C) != 0) {
        if (work[3] & 0x40) {
            ((s32 (*)())func_800318D8)((void *)work);
        } else {
            func_80031930((void *)work);
        }
        func_8010ACA4(work, 1);
        return;
    }
    M2C_FIELD(work, ShotFixed *, 0x34) = M2C_FIELD(work, ShotFixed *, 0x1C);
    M2C_FIELD(work, ShotVector *, 0x2C) = M2C_FIELD(work, ShotVector *, 0x14);
    life = work[0xB];
    work[0xB] = life + 0xFF;
    if (life != 0) {
        M2C_FIELD(work, s32 *, 0x1C) += M2C_FIELD(work, s16 *, 0x44) << 8;
        M2C_FIELD(work, s32 *, 0x20) += M2C_FIELD(work, s16 *, 0x46) << 8;
        M2C_FIELD(work, s32 *, 0x24) += M2C_FIELD(work, s16 *, 0x48) << 8;
        M2C_FIELD(work, u16 *, 0xAC) = M2C_FIELD(work, u16 *, 0x14) = M2C_FIELD(work, u16 *, 0x1E);
        M2C_FIELD(work, u16 *, 0xAE) = M2C_FIELD(work, u16 *, 0x16) = M2C_FIELD(work, u16 *, 0x22);
        M2C_FIELD(work, u16 *, 0xB0) = M2C_FIELD(work, u16 *, 0x18) = M2C_FIELD(work, u16 *, 0x26);
    } else {
        if (work[3] & 0x40) {
            ((s32 (*)())func_800318D8)((void *)work);
        } else {
            func_80031930((void *)work);
        }
        return;
    }
    func_8010AB60(work);
}

extern s8 D_800B5321;
s32 func_800375D4(void *, s32);
void func_8003430C(void *, s32, void *, s32, s32, s32, s32, void *, s32, s32, s32);
typedef struct { s16 x, y, z, pad; } Vec_80126F10;

/* Registers the actor's hit sphere, mirrored around its anchor point. */
s32 func_8010AB60(void *arg) {
    Vec_80126F10 mirrored;
    s32 mode = func_800375D4(&Player_work, 2);

    mirrored.x = *(s16 *)(((u8 *)arg) + 0x14) * 2 - *(u16 *)(((u8 *)arg) + 0x2C);
    mirrored.y = *(s16 *)(((u8 *)arg) + 0x16) * 2 - *(u16 *)(((u8 *)arg) + 0x2E);
    mirrored.z = *(s16 *)(((u8 *)arg) + 0x18) * 2 - *(u16 *)(((u8 *)arg) + 0x30);
    if (D_800B5321 == 0) {
        mode = 0x1000;
    }
    if (((u8 *)arg)[3] & 0x40) {
        mode = 0x8000005;
        func_8003430C(&mirrored, 0x20, ((u8 *)arg) + 0x14, 0x20, 0x200, 0xA000, ((u8 *)arg)[1], ((u8 *)arg) + 0xC4, mode, 0, 0x80);
    } else if (*(s8 *)(((u8 *)arg) + 0xC) != 0) {
        func_8003430C(&mirrored, 0x20, ((u8 *)arg) + 0x14, 0x20, 0x200, 0x6000, ((u8 *)arg)[1], ((u8 *)arg) + 0xC4, mode | 0x8000000, 0, 0x80);
    } else {
        func_8003430C(&mirrored, 0x20, ((u8 *)arg) + 0x14, 0x20, 0x200, 0x4000, ((u8 *)arg)[1], ((u8 *)arg) + 0xC4, mode | 0x8000000, 0, 0x80);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0CB/../../../asm/ST0CB/ovl0__progbin_r3_st0c.bin/nonmatchings/Code80109B1C", func_8010ACA4);

extern void (*D_8010D7D8[])();
extern void (*D_8010D7E0[])();

/* Run the handler for the actor's state, or its start-up handler by kind. */
void func_8010ADA4(u8 *work) {
    void (*handler)();

    if (M2C_FIELD(work, s8 *, 0xD) == 0) {
        handler = D_8010D7E0[work[3]];
    } else {
        handler = D_8010D7D8[work[8]];
    }
    handler();
}

void *func_80031618();
/* Sheds a particle every sixteenth frame and frees the emitter after one round. */
void func_8010AE10(u8 *emitter) {
    u8 *particle;

    if (!(emitter[0xB] & 0xF)) {
        particle = func_80031618();
        particle[0] = 3;
        particle[2] = emitter[0xC];
        particle[3] = emitter[3];
        particle[0xC] = emitter[0xC];
        particle[0xD] = 1;
        particle[0xE] = emitter[0xE];
        *(u16 *)(particle + 0x1C) = *(u16 *)(emitter + 0x1C);
        *(u16 *)(particle + 0x1E) = *(u16 *)(emitter + 0x1E);
        *(u16 *)(particle + 0x20) = *(u16 *)(emitter + 0x20);
        if (*(s8 *)(particle + 0xE) == 7) {
            *(s32 *)(particle + 0x14) = 0x3D48000E;
        } else {
            *(s32 *)(particle + 0x14) = 0x3D48002E;
        }
        *(s32 *)(particle + 0x18) = 0x2E000000;
        particle[0x22] = 0xA0;
        particle[0x23] = 0x60;
        *(s16 *)(particle + 0x24) = 0x10;
        if (particle[3] == 0) {
            particle[0xB] = 0x4E;
        } else {
            particle[0xB] = 0xF0;
        }
    }
    if (emitter[0xB] >= 0x10) {
        ((void (*)(void *))func_80031988)(emitter);
    }
    emitter[0xB]++;
}

/* Moves the actor's position by a table step while its timer byte is in range, then counts the timer down and advances the state byte at zero. */
extern s32 D_8010D7E8[];

void func_8010AF34(void *arg0) {
    u8 *a;
    u8 c;

    a = (u8 *)arg0;
    switch (a[3]) {
    case 0:
        c = a[0xB];
        if (c >= 0x3F) {
            goto add;
        }
        if (c < 0x21) {
            *(s32 *)(a + 0x18) = *(s32 *)(a + 0x18) - (D_8010D7E8[(s8)a[0xE]] << 2);
        }
        break;
    case 1:
        if (a[0xB] < 0xE1) {
            break;
        }
add:
        *(s32 *)(a + 0x18) = *(s32 *)(a + 0x18) + (D_8010D7E8[(s8)a[0xE]] << 3);
        break;
    }
    a[0xB] = a[0xB] - 1;
    if (a[0xB] == 0) {
        a[8] = a[8] + 1;
    }
}

void func_8010B008(void) {
    func_80031988();
}

void func_8010B028(u8 *o) {
    D_8010D808[o[0x8]]();
}

#include "stage_effect_init.h"
void func_8010B064(StageEffect *effect) {
    initStageEffect(effect);
}

/* Fades and grows the effect until its counter runs out, then closes it. */
void func_8010B2F4(StageEffect *effect) {
    if (--effect->xA.bytes.high == 0) {
        ((void (*)(void *))func_80031988)(effect);
    } else {
        effect->color += 0xFFDFDFE0;
        effect->x24 += 8;
    }
}

#include "stage_color_fade.h"

/* Brightens a primitive colour in the channel chosen by kind. */
void func_8010B358(ColorFade *fade) {
    switch (fade->state) {
    case 0:
        fade->state = 1;
        switch (fade->kind) {
        case 0:
            fade->color = 0x2E000080;
            fade->step = 8;
            break;
        case 1:
            fade->color = 0x2E008000;
            fade->step = 0x800;
            break;
        case 2:
            fade->color = 0x2E008080;
            fade->step = 0x808;
            break;
        }
    case 1:
        if (fade->level >= 0x20) {
            fade->state = 2;
            fade->level = 0;
        } else {
            fade->level += 6;
            fade->color += fade->step;
        }
        break;
    case 2:
        break;
    }
}

/* Shrinks and fades the effect, and closes it once its size reaches zero. */
void func_8010B43C(StageEffect *effect) {
    s16 size = effect->x24;

    if (size <= 0) {
        ((void (*)(void *))func_80031988)(effect);
    } else {
        effect->x24 = size - 8;
        effect->color -= effect->x26;
    }
}

/* Fades and resizes the effect until its counter runs out, then closes it. */
void func_8010B490(StageEffect *effect) {
    if (effect->x9 == 0) {
        ((void (*)(void *))func_80031988)(effect);
    } else {
        effect->color += 0xFFF5F5F6;
        effect->x24 += effect->variant;
        effect->x9--;
    }
}

void func_8010B500(EVE_WORK *evp) {
}

void func_8010B508(SWEEP_WORK *work) {
    work->x38 += 2;
    work->x3A -= 1;
    if (work->x3A == -0x64) {
        work->x9++;
    }
}

void func_8010B54C(EVE_WORK *evp) {
}

void func_8010B554(SWEEP_WORK *work) {
    work->x38 -= 2;
    if (++work->x3A == 0) {
        work->x9 = 0;
    }
}

void func_8010B580(u8 *o) {
    D_8010D81C[o[0x9]]();
}

void func_8010B5BC(EVE_WORK *evp) {
}

void func_8010B5C4(SWEEP_WORK *work) {
    work->x38 -= 2;
    work->x3A += 1;
    if (work->x3A == 0x64) {
        work->x9++;
    }
}

void func_8010B608(EVE_WORK *evp) {
}

void func_8010B610(SWEEP_WORK *work) {
    work->x38 += 2;
    work->x3A -= 1;
    if (work->x38 == 0) {
        work->x9 = 0;
    }
}

void func_8010B640(u8 *o) {
    D_8010D82C[o[0x9]]();
}

void func_8010B67C(EVE_WORK *evp) {
}

void func_8010B684(SWEEP_WORK *work) {
    work->xC += 0x11;
}

/* Runs the setup step first and the update step afterwards. */
void func_8010B698(u8 *work) {
    if (work[0x9] == 0) {
        func_8010B67C(work);
    } else {
        func_8010B684(work);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST0CB/../../../asm/ST0CB/ovl0__progbin_r3_st0c.bin/nonmatchings/Code80109B1C", func_8010B6D8);

extern s32 (*D_8010D848[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010B7EC(void *arg0) {
    D_8010D848[M2C_FIELD(arg0, u8 *, 8)]();
    M2C_FIELD(arg0, s32 *, 0x48) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST0CB/../../../asm/ST0CB/ovl0__progbin_r3_st0c.bin/nonmatchings/Code80109B1C", func_8010B838);

INCLUDE_ASM("config/overlay/splat.us.ST0CB/../../../asm/ST0CB/ovl0__progbin_r3_st0c.bin/nonmatchings/Code80109B1C", func_8010BAE8);

RODATA_FILE(01);
INCLUDE_ASM("config/overlay/splat.us.ST0CB/../../../asm/ST0CB/ovl0__progbin_r3_st0c.bin/nonmatchings/Code80109B1C", func_8010BBD4);

/* PARKED: the C form needs a symbol reference (lui %hi + lhu %lo folded) to
 * reproduce the target's 7 words, but ST0C ovl0's linker inputs do not define
 * System_timer (0x1F800002) -- the original baked the address in as a literal,
 * so splat never added it to undefined_syms_auto. A raw-address deref builds the
 * address in a register instead and costs a word (8 vs 7). Needs a symbol added
 * to this chunk's linker inputs; not worth destabilising the build for one fn. */

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010BE64(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0x22) = (s8) ((*(u16 *)0x1F800002 * 8) & 0x60);
}


#include "common.h"

/* --- decls: parallel grind wave 2, 2026-07-26 --- */
/* func_80019D18 */
extern u16 *D_80082320[]; /* 0x80082320: per-stage u16 sound-code table ptrs */
/* 1-byte alias of Game_work: Game_work is large, so with -G8 its address is
   "expensive" and cc1 CSEs &Game_work+0x50 into a callee-saved register.
   The alias makes the address cheap, so cc1 emits independent bare refs and
   GAS -G0 expands them to the target's lui/%lo(Game_work+0x50) form.
   Game_work has no %gp_rel( hit in the extracted asm, so gprel.py drops the
   resulting `.extern Game_work,1` (no COMMON leak) and does not gp-rewrite. */
extern u8 Game_work_b __asm__("Game_work");

#define GWB(off, type) (*(type *)((u8 *)&Game_work_b + (off)))
/* both defined later in this file (lines ~172 / ~306); forward-declare */
void Sound_call(s32 code, s32 arg1, s32 arg2);

void func_8001B33C(void);

extern u8 D_80098AFD[];

extern u8 D_8008241C[];

void func_8001AEF0(void);

/* --- func_8001A744: SPU key-on from a VAB tone attribute --- */
typedef struct {
    s16 left;
    s16 right;
} SpuVolume;

typedef struct {
    u32 voice;
    u32 mask;
    SpuVolume volume;
    SpuVolume volmode;
    SpuVolume volumex;
    u16 pitch;
    u16 note;
    u16 sample_note;
    s16 envx;
    u32 addr;
    u32 loop_addr;
    s32 a_mode;
    s32 s_mode;
    s32 r_mode;
    u16 ar;
    u16 dr;
    u16 sr;
    u16 rr;
    u16 sl;
    u16 adsr1;
    u16 adsr2;
} SpuVoiceAttr; /* 0x40 — PSYQ libspu voice attributes */

typedef struct {
    u8 prior, mode, vol, pan;
    u8 center, shift, min, max;
    u8 vibW, vibT, porW, porT;
    u8 pbmin, pbmax, reserved1, reserved2;
    u16 adsr1;
    u16 adsr2;
    s16 prog;
    s16 vag;
    s16 reserved[4];
} VagAtr; /* 0x20 — PSYQ libsnd tone attribute (matches caller's 0x20 stride) */

typedef struct {
    u8 x0;
    u8 x1;
    u8 x2; /* low nibble -> D_80098B48[ch] */
    u8 x3; /* low 5 bits -> SPU voice number */
} SND_VOICE; /* 0x4 — entry of D_8008241C */

extern u8 D_80098B48[];

void func_8001A274(void *, u16, s16 *, s16 *, s16);

s32 func_8001A6DC(s32, s32);

s32 SsUtGetVagAddr(s16, s16);

void SpuSetKeyOnWithAttr(SpuVoiceAttr *);

extern u16 *D_80082320[];

extern u8 D_800C356E;

extern u8 D_800C356F;

void Sound_fade_request(u8);

/* --- decls: parallel grind wave 1, 2026-07-26 --- */
/* func_8001AE6C */
extern u8 D_80098840;   /* fade step; written by func_80019DE0 (still INCLUDE_ASM) */
/* func_8001B33C */
void func_80070114(s16);
void func_8007013C(s16, u8);

s32 func_80071220();
void SpuSetKey(s32, u32);

extern s32 D_800821F8[];
extern s32 *D_800AD15C[];
extern s16 D_80082274;
extern s16 D_800822D6;
extern s16 D_80082218;
s32 Sce_flag_test(s32);
extern void (*Unk_stage_func_tbl[])(s32);
extern s32 D_80098958; // lui-accessed (not sdata)
extern s8 Game_work[]; // this TU only reads byte x53; full type in game.h

extern s16 D_8008222A;
extern s16 D_8008222C;
extern s16 D_80082278;

void func_800198C0(void) {
    s32 a;
    s32 i;
    s16 *p;

    a = (Sce_flag_test(6) == 0 || Sce_flag_test(0x2C) != 0) ? 7 : 2;
    i = 5;
    p = &D_8008222A;
    do {
        *p-- = a;
    } while (--i >= 0);
}

void func_80019918(void) {
    s32 v;
    if (Sce_flag_test(0x204) != 0) {
        if (Sce_flag_test(0x206) == 0) {
            v = 0x39;
            goto done;
        }
    }
    if (Sce_flag_test(0x212) == 0) {
        v = 0x7;
        goto done;
    }
    v = Sce_flag_test(0x213);
    if (v != 0) v = 0x7;
    else v = 0x39;
done:
    D_8008222C = v;
}

void func_8001997C(void) {
    if (Game_work[0x53] == 1) {
        D_80082274 = 0x29;
    } else {
        D_80082274 = 0x108;
    }
}

void func_800199A4(void) {
    s8 v = Game_work[0x53];
    s16 out;
    switch (v) {
    case 1:
    case 2:
    case 3:
        if (Sce_flag_test(0x30) == 0) {
            out = 0x16;
            break;
        }
        /* fallthrough */
    default:
        out = 0x108;
        break;
    }
    D_80082278 = out;
}

extern s16 D_800822A6;

void func_800199F8(void) {
    s16 *p;
    s32 i;
    s16 v = (Game_work[0x53] == 1) ? 0x17 : 0x108;
    i = 5;
    p = &D_800822A6;
    for (; i >= 0; i--) {
        *p-- = v;
    }
}

extern s16 D_800822B0;

void func_80019A34(void) {
    s16 *p;
    s32 i;
    s16 v = (Game_work[0x53] == 1) ? 0x17 : 0x108;
    i = 4;
    p = &D_800822B0;
    for (; i >= 0; i--) {
        *p-- = v;
    }
}

void func_80019A70(void) {
    if (Sce_flag_test(0x1E1)) {
        D_800822D6 = 0x25;
    } else {
        D_800822D6 = 0x30;
    }
}

extern u16 D_800822F2;
extern u16 D_800822F4;

void func_80019AA4(void) {
    s32 v = Sce_flag_test(0x35);
    if (v != 0) v = 0x2D;
    else v = 0xFFFF;
    D_800822F2 = v;
    D_800822F4 = v;
}

void func_80019AE0(void) {
    if (Sce_flag_test(0x1E1)) {
        D_80082218 = 0x25;
    } else {
        D_80082218 = 0x30;
    }
}

extern u16 D_80082314[];

/* Picks this slot's area sound code, or silences it once the flag is set. */
void func_80019B14(s32 useSaved) {
    s8 slot;

    if (useSaved == 0) {
        slot = GWB(0x51, u8);
    } else {
        slot = D_800C356F;
    }
    switch ((s8)(slot % 3)) {
    case 0:
        D_80082314[slot] = Sce_flag_test(0x616) ? 0xFFFF : 0x3A;
        break;
    case 1:
        D_80082314[slot] = Sce_flag_test(0x617) ? 0xFFFF : 0x3B;
        break;
    case 2:
        D_80082314[slot] = Sce_flag_test(0x68) ? 0xFFFF : 0x3C;
        break;
    }
}

void func_80019C20(void) {
    void (*fn)(s32);
    u16 *p;
    u16 cur;
    s32 chg;

    fn = Unk_stage_func_tbl[D_800C356E];
    if (fn != 0) {
        fn(1);
    }

    chg = 0;
    p = D_80082320[D_800C356E];
    if (p == 0) {
        chg = 1;
    } else {
        cur = p[D_800C356F];
        if (cur == 0xFFFF) {
            chg = 1;
        } else {
            p = D_80082320[Game_work[0x50]];
            if (p[Game_work[0x51]] != cur) chg = 1;
        }
    }
    if (chg != 0) {
        Sound_fade_request(0x10);
        D_80098958 |= 0x800;
    }
}

void func_80019D18(void) {
    void (*fn)(s32);
    u16 *p;
    u16 code;
    s32 ok;

    fn = Unk_stage_func_tbl[GWB(0x50, s8)];
    if (fn != 0) {
        fn(0);
    }

    p = D_80082320[GWB(0x50, s8)];
    code = 0;
    ok = 0;
    if (p != 0) {
        code = p[GWB(0x51, s8)];
        ok = code != 0xFFFF;
    }
    if (ok) {
        Sound_call(code, 0, 0);
    } else {
        func_8001B33C();
    }
    D_80098958 &= ~0x800;
}

/* Starts the sound library: sets the tick mode and volumes, empties the command queue and the bank, sequence and slot tables. */
void func_80019DE0(void) {
    typedef struct {
        u32 mask;
        u32 queueing;
    } SpuEnv_80019DE0;
    void func_8006B594(void);
    void SsSetTableSize(u8 *, s32, s32);
    void SsSetTickMode(s32);
    void SsSetSerialAttr(s32, s32, s32);
    void SsSetSerialVol(s32, s32, s32);
    void SpuSetEnv(SpuEnv_80019DE0 *);
    void SsStart(void);
    extern u8 D_800C1010[];
    extern u8 D_800BE4F8[];
    extern u8 *D_80098938;
    extern u8 Sound_fade_bits;
    extern s16 D_800AD144, D_800AD146, D_800AD148, D_800AD14A;
    extern s16 D_800AD14C, D_800AD14E, D_800AD150, D_800AD152;
    extern u8 D_800AD158, D_800AD159, D_800AD15A;
    extern s32 D_800AD160;
    extern s8 D_80098AFA[];
    extern u8 D_80098AD0[];
    extern u8 Player_work[];
    extern u8 *p_Player_work;
    SpuEnv_80019DE0 env;
    s32 i;
    s32 offset;

    func_8006B594();
    SsSetTableSize(D_800C1010, 4, 4);
    SsSetTickMode(1);
    D_80098938 = D_800BE4F8;
    Sound_fade_bits = 0;
    D_80098958 = 0;
    D_800AD144 = 0x7F;
    D_800AD146 = 0x7F;
    D_800AD148 = 0x40;
    D_800AD14A = 0x64;
    D_80098840 = 4;
    D_800AD152 = 0x7F;
    D_800AD150 = 0x7F;
    D_800AD14E = 0x7F;
    D_800AD14C = 0x7F;
    D_800AD158 = 0xF;
    D_800AD159 = 0;
    SsSetSerialAttr(0, 0, 1);
    SsSetSerialVol(0, 0x7F, 0x7F);
    D_800AD15A = 0;
    D_800AD160 = 0;
    D_800AD15C[0] = D_800821F8;
    for (i = 0; i < 5; i++) {
        offset = i * 8;
        *(s16 *)&Game_work[0x1B8 + offset] = -1;
        ((u8 *)Game_work)[0x1BA + offset] = 0xFF;
    }
    for (i = 0; i < 4; i++) {
        offset = i * 8;
        D_80098AFA[offset] = -1;
        D_80098AD0[offset] = 0xFF;
    }
    p_Player_work = Player_work;
    env.mask = 1;
    env.queueing = 0;
    SpuSetEnv(&env);
    SsStart();
    D_80098958 |= 1;
}

void func_80019F94(s32 arg0) {
    D_800AD15C[0] = &D_800821F8[arg0];
}

void func_80019FB4(void) {
    void (*fn)(s32) = Unk_stage_func_tbl[Game_work[0x50]];
    D_80098958 |= 0x800;
    if (fn != 0) {
        fn(0);
    }
}

typedef struct {
    s8 x0;    // cleared on enqueue
    s8 x1;
    s16 x2;   // sound code
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
} SND_CMD; // 0x14 — sound command queue entry

/* moved below the SND_CMD typedef (it is defined mid-file, not at the top) */
extern SND_CMD D_800BE4F8[];
extern void (*D_80082C64[])(SND_CMD *);

extern SND_CMD *D_80098938;
extern SND_CMD D_800BE6D8; // queue-full sentinel slot

void Sound_call(s32 code, s32 arg1, s32 arg2) {
    SND_CMD *q;

    if (D_80098938 != &D_800BE6D8) {
        D_80098938->x0 = 0;
        q = D_80098938;
        q->x2 = code;
        q->x4 = arg1;
        q->x8 = arg2;
        D_80098938 = q + 1;
    }
}

void Sound_call2(s32 code, s32 *args) {
    SND_CMD *q;

    if (D_80098938 != &D_800BE6D8) {
        D_80098938->x0 = 1;
        q = D_80098938;
        q->x2 = code;
        q->x4 = args[0];
        q->x8 = args[1];
        /* q++ (not q + 1) — the in-place increment's anti-dependence stops
           cc1's scheduler hoisting the queue-pointer store above q->x8 */
        q++;
        D_80098938 = q;
    }
}

extern s16 D_80098AF8[]; // seq table, stride 8: {s16 seq, s8 flag, u8 x3, u8 vol, ...}
extern s8 D_80098AFA[];
extern u8 D_80098AFC[];
s16 SsIsEos(s16, s16);

s32 func_8001A0A8(s32 n) {
    s32 ret = 0;

    if (D_80098AFA[n << 3] != -1) {
        s16 seq = D_80098AF8[n << 2];
        if (seq != -1) {
            ret = SsIsEos(seq, D_80098AFC[n << 3]);
        }
    }
    return ret;
}

// Sound frame tick: poll the 4 seq slots, then drain the command queue by
// dispatching each entry through a 4-entry handler table selected by the top
// 2 bits of a per-sound-code attribute byte.
// Two IVs (i and off) keep the D_80098AFD store in the symbol-indexed
// lui/$at + addu + sb form (COMPILER_IDIOMS s4: one IV would pointer-march).
void func_8001A110(void) {
    SND_CMD *q;
    s32 i, off;

    if (D_80098958 != 0) {
        func_8001AEF0();
        for (i = 0, off = 0; i < 4; i++, off += 8) {
            D_80098AFD[off] = func_8001A0A8(i);
        }
        q = D_800BE4F8;
        if (D_80098938 != q) {
            do {
                D_80082C64[D_8008241C[q->x2 * 4] >> 6](q);
                q++;
            } while (q != D_80098938);
        }
        D_80098938 = D_800BE4F8;
    }
}

// 5-entry table at Game_work+0x1BA, stride 8; the separate `off` variable
// (not i*8) keeps the per-iteration lui/$at symbol-indexed lbu form
s32 func_8001A1FC(s32 key) {
    s32 i, off;
    i = 0;
    for (off = 0; i < 5; i++, off += 8) {
        if (((u8*)Game_work)[0x1BA + off] == key) return i;
    }
    return -1;
}

extern u8 D_80098AD0[];

s32 func_8001A238(s32 key) {
    s32 i, off;
    i = 0;
    for (off = 0; i < 5; i++, off += 8) {
        if (D_80098AD0[off] == key) return i;
    }
    return -1;
}

/* Works out the left and right volume of a sound from its pan and distance, or from where its source stands to the player. */
void func_8001A274(void *arg0, u16 volume, s16 *arg2, s16 *arg3, s16 distance) {
    typedef struct {
        u8 kind;  /* 0: pan and distance are given, 1: a position in the world */
        u8 x1[3];
        s32 pan;  /* 0x4, or the source's x */
        s32 away; /* 0x8, or the source's z */
    } Source_8001A274;
    s32 Vec_heading_coords(s16, s16, s16, s16);
    s32 ccos(s32);
    extern u8 *p_Player_work;
    extern u8 D_800AD140[];
#define source ((Source_8001A274 *)arg0)
#define left ((u16 *)arg2)
#define right ((u16 *)arg3)
    u16 level = volume * 0x81;
    s32 angle;
    s32 gain;

    switch (source->kind) {
    case 0:
        if (source->pan > 0) {
            *left = level * (0x80 - (u16)source->pan) / 128;
            *right = level;
        } else {
            *left = level;
            *right = level * (u16)(source->pan + 0x80) / 128;
        }
        if (Game_work[0x58] != 0) {
            if (*left > *right) {
                *right = *left;
            } else {
                *left = *right;
            }
        }
        *left = *left * (0x80 - source->away) / 128;
        *right = *right * (0x80 - source->away) / 128;
        break;
    case 1:
        if (distance == 0) {
            *right = level;
            *left = level;
            return;
        }
        angle = (*(s16 *)(p_Player_work + 0x56)
                 - Vec_heading_coords(*(s16 *)(p_Player_work + 0x14), *(s16 *)(p_Player_work + 0x18),
                                 source->pan, source->away));
        angle &= 0xFFF;
        gain = (ccos(angle) << 7) >> 12;
        if (gain < 0) {
            gain = -gain;
        }
        if (angle < 0x800) {
            *left = level;
            *right = level * gain / 128;
        } else {
            *left = level * gain / 128;
            *right = level;
        }
        if (Game_work[0x58] != 0) {
            if (*left > *right) {
                *right = *left;
            } else {
                *left = *right;
            }
        }
        *left = *left * (0x1388 - distance) / 0x1388;
        *right = *right * (0x1388 - distance) / 0x1388;
        break;
    }
    *left = *left * *(s16 *)(D_800AD140 + 8) / 127;
    *right = *right * *(s16 *)(D_800AD140 + 8) / 127;
    *left = *left * *(s16 *)(D_800AD140 + 0x10) / 127;
    *right = *right * *(s16 *)(D_800AD140 + 0x10) / 127;
#undef source
#undef left
#undef right
}

extern s32 D_80082C70[];
extern s32 D_80082CA0[];

s32 func_8001A63C(s32 arg0) {
    s32 a1 = 0x1000;
    s32 v0;
    if (arg0 >= 0) {
        v0 = D_80082C70[arg0 % 12];
        a1 <<= arg0 / 12;
    } else {
        arg0 = -arg0;
        v0 = D_80082CA0[arg0 % 12];
        a1 >>= arg0 / 12;
    }
    a1 = a1 * v0;
    return a1 >> 16;
}

/* Linear interpolation between two adjacent table values, 7-bit fraction. */
s32 func_8001A6DC(s32 index, s32 fraction) {
    s32 base = func_8001A63C(index);

    do {
    } while (0);
    return base + (func_8001A63C(index + 1) - base) * fraction / 128;
}

void func_8001A744(s32 vabId, SND_VOICE *v, VagAtr *tone, void *src) {
    SpuVoiceAttr attr;
    s32 ch;

    ch = v->x3 & 0x1F;
    func_8001A274(src, tone->vol, &attr.volume.left, &attr.volume.right,
                  ((s16 *)&Game_work[0x1E0])[ch]);
    attr.voice = 1 << ch;
    attr.mask = 0x60093;
    attr.addr = SsUtGetVagAddr(vabId, tone->vag);
    attr.pitch = func_8001A6DC(tone->min - tone->center, tone->shift);
    attr.adsr1 = tone->adsr1;
    attr.adsr2 = tone->adsr2;
    D_80098B48[ch] = v->x2 & 0xF;
    SpuSetKeyOnWithAttr(&attr);
}

s32 SpuGetKeyStatus(u32);
s32 SquareRoot0(s32);
extern u8 *p_Player_work;

/* Decides whether a positional sound may take its voice, and records its distance. */
s32 func_8001A834(u8 *tone, u8 *source) {
    s32 voice = tone[3] & 0x1F;
    s32 status = SpuGetKeyStatus(1 << voice);

    if (status == 1 && (tone[2] & 0xF) < D_80098B48[voice]) {
        return 0;
    }
    if (source[0] == 1) {
        s32 dx = *(s16 *)(p_Player_work + 0x14) - *(s16 *)(source + 4);
        s32 dz;
        s32 distance;

        dx *= dx;
        dz = *(s16 *)(p_Player_work + 0x18) - *(s16 *)(source + 8);
        dz *= dz;
        distance = SquareRoot0(dx + dz);

        if (distance >= 0x1388 ||
            (status == 1 && D_80098B48[voice] >= (tone[2] & 0xF) && distance >= 0xBB9)) {
            return 0;
        }
        ((s16 *)(Game_work + 0x1E0))[voice] = distance;
    }
    return 1;
}

/* Keys on every layer of a sound effect's tone block that may take a voice. */
void func_8001A968(u8 *source) {
    SND_VOICE *entry = &((SND_VOICE *)D_8008241C)[*(s16 *)(source + 2)];
    s32 vab = func_8001A1FC(entry->x0 & 0x3F);

    if (vab != -1) {
        u16 voice = entry->x3 & 0x1F;
        VagAtr *tone = &((VagAtr (*)[0xC1])0x8014B820)[vab][(entry->x2 >> 4) + (entry->x1 & 0x7F) * 16];
        s32 layers = (entry->x3 & 0x60) >> 5;
        u16 vabId = *(u16 *)(Game_work + 0x1B8 + vab * 8);

        for (; layers >= 0; tone++, layers--, voice++) {
            if (voice >= 0x18) {
                break;
            }
            if (func_8001A834((u8 *)entry, source)) {
                func_8001A744(vabId, entry, tone, source);
            }
        }
    }
}

#include "stage_seq_slot.h"

void SsSeqClose(s16);
void SsSepClose(s16);
s16 SsSeqOpen(s32, s16);
void SsSeqPlay(s16, s32, s32);
extern s32 D_80098AD4[];
extern u8 D_800AD140[];

/* Opens and plays the sequence for a music request unless a stronger one holds its slot. */
void func_8001AA8C(u8 *source) {
    SND_VOICE *entry = &((SND_VOICE *)D_8008241C)[*(s16 *)(source + 2)];
    s32 vab = func_8001A1FC(entry->x0 & 0x3F);
    s32 seq;
    StageSeqSlot *slot;
    u8 layer;

    if (vab == -1) {
        return;
    }
    seq = func_8001A238(entry->x1 & 0x7F);
    if (seq == -1) {
        return;
    }
    slot = &((StageSeqSlot *)D_80098AF8)[entry->x2 >> 4];
    if (*(s32 *)(source + 4) == 0 && slot->keep != 0 && slot->code == *(s16 *)(source + 2)) {
        return;
    }
    if ((entry->x2 & 0xF) < slot->priority) {
        return;
    }
    if (slot->handle != -1 && slot->kind != -1) {
        if (slot->kind == 0) {
            func_80070114(slot->handle);
            SsSeqClose(slot->handle);
        } else {
            func_8007013C(slot->handle, slot->sepIndex);
            SsSepClose(slot->handle);
        }
    }
    slot->handle = SsSeqOpen(D_80098AD4[seq * 2], *(s16 *)(Game_work + 0x1B8 + vab * 8));
    layer = entry->x2;
    slot->kind = 0;
    slot->priority = layer & 0xF;
    if (slot->handle != -1) {
        u8 *state = D_800AD140;

        if (entry->x1 != 0) {
            SsSeqPlay(slot->handle, 1, 0);
        } else {
            SsSeqPlay(slot->handle, 1, 1);
        }
        *(s16 *)(state + 0x12) = 0x7F;
        slot->code = *(u16 *)(source + 2);
    }
}

s16 SsSepOpen(s32, s16, s32);
void SsSepPlay(s16, s32, s32, s32);
extern u8 D_80098AD1[];
extern s16 D_800AD152;

/* Opens and plays one SEP track for a request unless a stronger one holds its slot. */
void func_8001AC58(u8 *source) {
    SND_VOICE *entry = &((SND_VOICE *)D_8008241C)[*(s16 *)(source + 2)];
    u8 *state = D_800AD140;
    s32 vab = func_8001A1FC(entry->x0 & 0x3F);
    s32 seq;
    StageSeqSlot *slot;

    if (vab == -1) {
        return;
    }
    seq = func_8001A238(entry->x1 & 0x7F);
    if (seq == -1) {
        return;
    }
    slot = &((StageSeqSlot *)D_80098AF8)[entry->x2 >> 4];
    if (*(s32 *)(source + 4) == 0 && slot->keep != 0 && slot->code == *(s16 *)(source + 2)) {
        D_800AD152 = 0x7F;
        return;
    }
    if ((entry->x2 & 0xF) < slot->priority) {
        return;
    }
    if (slot->handle != -1 && slot->kind != -1) {
        if (slot->kind == 0) {
            func_80070114(slot->handle);
            SsSeqClose(slot->handle);
        } else {
            func_8007013C(slot->handle, slot->sepIndex);
            SsSepClose(slot->handle);
        }
    }
    slot->handle = SsSepOpen(D_80098AD4[seq * 2], *(s16 *)(Game_work + 0x1B8 + vab * 8), D_80098AD1[seq * 8]);
    {
        u8 layer = entry->x2;

        slot->kind = 1;
        slot->priority = layer & 0xF;
    }
    if (slot->handle != -1) {
        slot->sepIndex = entry->x3 & 0x1F;
        if (entry->x1 & 0x80) {
            SsSepPlay(slot->handle, slot->sepIndex, 1, 0);
        } else {
            SsSepPlay(slot->handle, slot->sepIndex, 1, 1);
        }
        *(s16 *)(state + 0x12) = 0x7F;
        slot->code = *(u16 *)(source + 2);
    }
}

s32 func_8001AE6C(s32 arg0, s16 *arg1) {
    s32 ret = 0;

    if (arg0 & 3) {
        ret = 1;
        if (arg0 & 1) {
            *arg1 -= D_80098840;
            if (*arg1 <= 0) {
                *arg1 = 0;
                ret = 0;
            }
        } else {
            *arg1 += D_80098840;
            if (*arg1 >= 0x7F) {
                *arg1 = 0x7F;
                ret = 0;
            }
        }
    }
    return ret;
}

/* Runs the volume fades and sends the master, CD, sequence and reverb settings to the sound library for this frame. */
void func_8001AEF0(void) {
    typedef struct {
        s16 pad0;
        u16 flags;            /* 0x02, bit 15: leave the CD volume alone */
        s16 masterVolume;     /* 0x04 */
        s16 cdVolume;         /* 0x06 */
        s16 pad8;
        s16 seqVolume;        /* 0x0A */
        s16 masterFade;       /* 0x0C */
        s16 cdFade;           /* 0x0E */
        s16 effectFade;       /* 0x10 */
        s16 seqFade;          /* 0x12 */
        u8 cdMix[4];          /* 0x14 */
        s8 reservedVoices;    /* 0x18 */
        s8 reservedVoicesSet; /* 0x19 */
        u8 reverbStep;        /* 0x1A */
        u8 reverbTimer;       /* 0x1B */
        u8 *reverb;           /* 0x1C, type, return volume, depth */
        u8 *reverbSet;        /* 0x20 */
    } SoundState_8001AEF0;
    extern u8 Sound_fade_bits;
    void func_8001D494(s32, s32, s32);
    void SsSetMVol(s16, s16);
    void SsSetSerialVol(s16, s16, s16);
    void CdMix(u8 *);
    void func_80075AA4(void);
    void func_80075AB8(void);
    void func_80070634(s16, s16, s16);
    void func_80070694(s16, s16, s16, s16);
    void func_80070974(s32, s8);
    void SsSetReservedVoice(u8);
    void SsUtSetReverbType(s16);
    void func_800721C4(void);
    void SsUtSetReverbDepth(s16, s16);
    void SsSetRVol(s16, s16);
    SoundState_8001AEF0 *state = (SoundState_8001AEF0 *)D_800AD140;
    s32 i;
    s16 *handle;
    StageSeqSlot *slot;
    u8 *reverb;
    s16 volume;
    s32 bits;             /* scratch: the CD fade bits, later the mask that ends the busy flag */

    if (func_8001AE6C(Sound_fade_bits & 3, &state->masterFade) == 0) {
        Sound_fade_bits &= 0xFC;
    }
    if (func_8001AE6C((Sound_fade_bits & 0xC) >> 2, &state->effectFade) == 0) {
        Sound_fade_bits &= 0xF3;
    }
    if (func_8001AE6C((Sound_fade_bits & 0x30) >> 4, &state->seqFade) == 0) {
        Sound_fade_bits &= 0xCF;
    }
    bits = Sound_fade_bits & 0xC0;
    D_80098958 |= 0x400;
    if (func_8001AE6C(bits >> 6, &state->cdFade) == 0) {
        if (Sound_fade_bits & 0x40) {
            func_8001D494(0, 1, 0);
        }
        Sound_fade_bits &= 0x3F;
    }
    volume = state->masterVolume * state->masterFade / 127;
    SsSetMVol(volume, volume);
    if (!(state->flags & 0x8000)) {
        volume = state->cdVolume * state->cdFade / 127;
        SsSetSerialVol(0, volume, volume);
        if (Game_work[0x58] != 0) {
            state->cdMix[0] = 0x7F;
            state->cdMix[1] = 0x7F;
            state->cdMix[2] = 0x7F;
            state->cdMix[3] = 0x7F;
        } else {
            state->cdMix[0] = 0x7F;
            state->cdMix[1] = 0;
            state->cdMix[2] = 0x7F;
            state->cdMix[3] = 0;
        }
        CdMix(state->cdMix);
    }
    if (Game_work[0x58] != 0) {
        func_80075AA4();
    } else {
        func_80075AB8();
    }
    handle = D_80098AF8;
    slot = (StageSeqSlot *)(D_80098AFC - 4); /* the same table, walked beside its handles */
    for (i = 0; i < 4; slot++, i++, handle += 4) {
        if (*handle != -1 && slot->kind != -1) {
            volume = state->seqVolume * state->seqFade / 127;
            if (slot->kind == 0) {
                func_80070634(*handle, volume, volume);
            } else {
                func_80070694(*handle, slot->sepIndex, volume, volume);
            }
        }
    }
    bits = ~0x400;
    D_80098958 &= bits;
    if (state->reservedVoices != state->reservedVoicesSet) {
        func_80070974(0, state->reservedVoices);
        SsSetReservedVoice(state->reservedVoices);
    }
    state->reservedVoicesSet = state->reservedVoices;
    reverb = state->reverb;
    switch (state->reverbStep) {
    case 0:
        if (reverb != state->reverbSet) {
            SsUtSetReverbType(reverb[0]);
            func_800721C4();
            state->reverbTimer = 0x1E;
            state->reverbStep++;
        }
        break;
    case 1:
        if (--state->reverbTimer == 0) {
            if (reverb[0] != 0) {
                SsUtSetReverbDepth(reverb[2], reverb[2]);
                SsSetRVol(reverb[1], reverb[1]);
            }
            state->reverbStep = 0;
            state->reverbSet = reverb;
        }
        break;
    }
}

void func_8001B2F0(s16 arg0) {
    func_80071220(arg0);
}

void func_8001B314(void) {
    SpuSetKey(0, 0xFF8000);
}

void func_8001B33C(void) {
    s32 i;
    s16 *seqp;
    u8 *volp;
    s16 seq;
    s8 f;

    seqp = D_80098AF8;
    for (i = 0; i < 4; i++, seqp += 4) {
        volp = &D_80098AFC[i * 8];
        seq = *seqp;
        if (seq != -1) {
            f = ((s8 *)volp)[-2];
            if (f != -1) {
                if (f == 0) {
                    func_80070114(seq);
                } else {
                    func_8007013C(seq, *volp);
                }
            }
        }
    }
}

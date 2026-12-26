#include "common.h"

/* Keep these routines in link order. */
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80033F04", func_80033F04);
/* Queue a light or effect record and hand its position to the flagged objects. */
s32 func_800341BC(void *pos, u32 kind, s32 bits, s32 mode, s32 type, void *owner, s32 extra, s32 color, s32 mark) {
    typedef struct { s16 vx, vy, vz, pad; } SVec_800341BC;
    typedef struct { SVec_800341BC pos; s32 attr; } Rec_800341BC;
    extern u32 D_800988E0;
    extern s32 D_80098798;
    extern Rec_800341BC D_800A2F48[];
    extern s32 D_800A32E0[];
    extern u8 *D_800BE478[];
    u32 mask;
    u32 n;
    u32 i;
    Rec_800341BC *rec;

    n = D_800988E0;
    if (n >= 0x40) {
        return 0;
    }
    rec = &D_800A2F48[n];
    rec->pos = *(SVec_800341BC *)pos;
    rec->pos.pad = (kind >> 2) | bits | mode;
    rec->attr = (type << 24) | ((s32)owner & 0x7FFFFF) | color;
    D_800A32E0[n] = extra;
    i = *(u32 *)((u8 *)owner + 4);
    mask = i & D_80098798;
    D_800988E0++;
    if (mask & 0x80) {
        mask &= ~0xFF;
    }
    *(s32 *)((u8 *)owner + 4) = mask | mark;
    if (mask != 0) {
        for (i = 0; i < 0x18; i++) {
            if (mask > 0x7FFFFFFF) {
                *(SVec_800341BC *)(D_800BE478[i] + 0xBC) = *(SVec_800341BC *)pos;
            }
            mask <<= 1;
        }
    }
    return 1;
}

/* Queue a two-ended effect record pair and hand the midpoint to the flagged objects. */
s32 func_8003430C(void *pos, u32 kind, void *pos2, u32 kind2, s32 bits, s32 mode, s32 type, void *owner, s32 extra, s32 color, s32 mark) {
    typedef struct { s16 vx, vy, vz, pad; } SVec_8003430C;
    typedef struct { SVec_8003430C pos; s32 attr; } Rec_8003430C;
    extern u32 D_800988E0;
    extern s32 D_80098798;
    extern Rec_8003430C D_800A2F48[];
    extern s32 D_800A32E0[];
    extern u8 *D_800BE478[];
    SVec_8003430C mid;
    u32 n;
    u32 mask;
    u32 i;
    Rec_8003430C *rec;

    n = D_800988E0;
    if (n >= 0x3F) {
        return 0;
    }
    rec = &D_800A2F48[n];
    rec->pos = *(SVec_8003430C *)pos;
    rec->pos.pad = (kind >> 2) | bits | mode;
    rec->attr = (type << 24) | ((s32)owner & 0x7FFFFF) | color;
    D_800A32E0[n] = extra;
    n++;
    rec = &D_800A2F48[n];
    rec->pos = *(SVec_8003430C *)pos2;
    rec->pos.pad = (kind2 >> 2) | bits | mode;
    rec->attr = (type << 24) | ((s32)owner & 0x7FFFFF) | color;
    D_800A32E0[n] = extra;
    i = *(u32 *)((u8 *)owner + 4);
    mask = i & D_80098798;
    D_800988E0 += 2;
    *(s32 *)((u8 *)owner + 4) = mask | mark;
    if (mask != 0) {
        for (i = 0; i < 0x18; i++) {
            if (mask > 0x7FFFFFFF) {
                mid.vx = (((SVec_8003430C *)pos)->vx + ((SVec_8003430C *)pos2)->vx) >> 1;
                mid.vy = (((SVec_8003430C *)pos)->vy + ((SVec_8003430C *)pos2)->vy) >> 1;
                mid.vz = (((SVec_8003430C *)pos)->vz + ((SVec_8003430C *)pos2)->vz) >> 1;
                *(SVec_8003430C *)(D_800BE478[i] + 0xBC) = mid;
            }
            mask <<= 1;
        }
    }
    return 1;
}

/* Run the frame's collision pass over the queued records, timing it. */
void func_8003450C(void) {
    typedef struct { s16 vx, vy, vz; u16 pad; } SVec_8003450C;
    typedef struct { SVec_8003450C pos; s32 attr; } Rec_8003450C;
    extern u32 D_800988E0;
    extern s32 D_80097D08;
    extern u8 D_80097D00[];
    extern Rec_8003450C D_800A2F48[];
    extern u8 D_800A2F4E[];
    extern u8 Player_work[];
    s32 VSync();
    void func_80034EB8();
    s32 func_800358F0();
    void func_800346AC();
    u32 i;
    u32 j;
    u32 n;
    u32 group;

    *(s32 *)0x800D9BE4 = VSync(1);
    func_80034EB8();
    D_80097D08 = func_800358F0(Player_work);
    group = 0xFF000000;
    n = D_800988E0;
    D_800988E0 = 0;
    if (n >= 2) {
        *(s32 *)0x800D9BF4 = (u16)(VSync(1) - *(s32 *)0x800D9BE4);
        for (i = 0; i < n - 1; i++) {
            for (j = i + 1; j < n; j++) {
                if ((D_80097D00[*(u16 *)(D_800A2F4E + i * 12) >> 13] << (*(u16 *)(D_800A2F4E + j * 12) >> 13)) & 0x80) {
                    if ((D_800A2F48[i].attr ^ D_800A2F48[j].attr) & group) {
                        func_800346AC(&i, &j);
                    }
                }
            }
        }
        *(s32 *)0x800D9BF8 = (u16)(VSync(1) - *(s32 *)0x800D9BE4);
    }
}

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80033F04", func_800346AC);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80033F04", func_80034EB8);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80033F04", func_8003545C);

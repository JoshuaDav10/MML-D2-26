#include "common.h"

/* Keep these routines in link order. */
/* Apply the stored far colour and fog, and reload the light settings. */
void func_80036B40(void) {
    typedef struct { u8 b[0x28]; } Light_80036B40;
    extern u8 D_800BC818[];
    extern u8 D_800BC819, D_800BC81A;
    extern u16 D_800BC81C;
    extern u8 D_8009A350[];
    void SetFarColor();
    void SetFogNear();

    SetFarColor(D_800BC818[0], D_800BC819, D_800BC81A);
    SetFogNear(D_800BC81C, 0x180);
    *(Light_80036B40 *)D_8009A350 = *(Light_80036B40 *)(D_800BC818 - 0x20);
}

/* Register an id and its value in one of four free slots. */
void func_80036C50(s32 id, s32 value) {
    typedef struct { u8 id; u8 pad1[8]; s8 toggle; u8 pad10[10]; } Slot_80036C50;
    typedef struct { s32 v; u8 pad[0x10]; } Value_80036C50;
    extern Slot_80036C50 D_8009A306[];
    extern Value_80036C50 D_8009A310[];
    extern u32 D_80098560;
    u32 i;

    if (D_8009A306[0].id == (id & 0xFF)) {
        return;
    }
    if (D_8009A306[1].id == (id & 0xFF)) {
        return;
    }
    if (D_8009A306[2].id == (id & 0xFF)) {
        return;
    }
    if (D_8009A306[3].id == (id & 0xFF)) {
        return;
    }
    if (D_80098560 < 4) {
        for (i = 0; i < 4; i++) {
            if (D_8009A306[i].id == 0) {
                D_8009A306[i].id = id;
                D_8009A310[i].v = value;
                if (D_8009A306[i].toggle != 0) {
                    D_8009A306[i].toggle = 0;
                } else {
                    D_8009A306[i].toggle = 1;
                }
                D_80098560++;
                break;
            }
        }
    }
}

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80036B40", func_80036D40);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80036B40", func_800371A0);
/* Count the live shots of each weapon and test whether the current one may fire again. */
s32 func_80037440(void) {
    typedef struct { s32 w[4]; } Counts_80037440;
    typedef struct { u8 flags; u8 pad1; u8 kind; u8 pad3[0x109]; } Shot_80037440;
    extern u8 Player_work[];
    extern Shot_80037440 D_800BFB20[];
    extern s32 D_8009856C, D_80098570, D_80098574, D_80098578;
    extern u8 D_800899E0[][16];
    s32 weapon;
    s32 level;
    s32 i;
    s32 n;

    weapon = *(s8 *)(Player_work + 0x170);
    D_8009856C = 0;
    D_80098570 = 0;
    D_80098574 = 0;
    D_80098578 = 0;
    for (i = 0; i < 0x10; i++) {
        if (D_800BFB20[i].flags & 1) {
            n = D_800BFB20[i].kind - 0x80;
            if (n < 0x10) {
                ((u8 *)&D_8009856C)[n]++;
            }
        }
    }
    if (weapon == 6) {
        level = *(s8 *)(Player_work + 0x528);
    } else {
        level = *(s8 *)(Player_work + weapon * 8 + 0x4F7);
    }
    if (level >= 4) {
        level = 3;
    }
    return D_800899E0[level][weapon] > ((u8 *)&D_8009856C)[weapon];
}

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80036B40", func_80037534);
/* Refill the ammo of the player's equipped weapon from its level table. */
void func_80037594(void) {
    typedef struct { u8 pad[0x172]; s8 weapon; } Pl_80037594;
    extern u8 Player_work[];
    extern u8 *D_80089EAC[];
    s32 weapon;
    u8 *slot;

    weapon = ((Pl_80037594 *)Player_work)->weapon;
    slot = Player_work + weapon * 8;
    *(u16 *)(slot + 0x4FA) = *(u16 *)(D_80089EAC[weapon] + *(s8 *)(slot + 0x4F5) * 8 + 2);
}


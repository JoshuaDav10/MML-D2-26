#include "common.h"

INCLUDE_ASM("config/overlay/splat.us.ARM13R/../../../asm/ARM13R/ovl0__progbin_r3_shl0a.bin/nonmatchings/Code800D8804", func_800D8804);

INCLUDE_ASM("config/overlay/splat.us.ARM13R/../../../asm/ARM13R/ovl0__progbin_r3_shl0a.bin/nonmatchings/Code800D8804", func_800D8854);

INCLUDE_ASM("config/overlay/splat.us.ARM13R/../../../asm/ARM13R/ovl0__progbin_r3_shl0a.bin/nonmatchings/Code800D8804", func_800D8A88);

typedef struct { s16 x, y, z, w; } Pos_800D8BE8;

/* Spawn a burst of effects at the shot's position: one in the middle and a ring
   of 4, or of 8 and wider when D_800B56F4 is not zero. */
void func_800D8BE8(u8 *shot) {
    extern u8 *func_80031618();
    extern s32 rcos();
    extern s32 rsin();
    extern s8 D_800B56F4;
    u8 *effect;
    s32 i;

    if (D_800B56F4 == 0) {
        effect = func_80031618();
        if (effect != 0) {
            effect[0] = 5;
            effect[2] = 0x80;
            effect[3] = 2;
            effect[0xD] = 1;
            effect[0xE] = 1;
            *(Pos_800D8BE8 *)(effect + 0x38) = *(Pos_800D8BE8 *)(shot + 0x14);
        }
        for (i = 0; i < 4; i++) {
            effect = func_80031618();
            if (effect != 0) {
                effect[0] = 5;
                effect[2] = 0x80;
                effect[3] = 2;
                effect[0xD] = 0;
                effect[0xE] = 1;
                *(s16 *)(effect + 0x38) = *(u16 *)(shot + 0x14) + (rcos(i << 10) * 150 >> 12);
                *(s16 *)(effect + 0x3C) = *(u16 *)(shot + 0x18) + (rsin(i << 10) * 150 >> 12);
                *(s16 *)(effect + 0x3A) = *(s16 *)(shot + 0x16);
            }
        }
    } else {
        effect = func_80031618();
        if (effect != 0) {
            effect[0] = 5;
            effect[2] = 0x80;
            effect[3] = 2;
            effect[0xD] = 2;
            effect[0xE] = 1;
            *(Pos_800D8BE8 *)(effect + 0x38) = *(Pos_800D8BE8 *)(shot + 0x14);
        }
        for (i = 0; i < 8; i++) {
            effect = func_80031618();
            if (effect != 0) {
                effect[0] = 5;
                effect[2] = 0x80;
                effect[3] = 2;
                effect[0xD] = 1;
                effect[0xE] = 1;
                *(s16 *)(effect + 0x38) = *(u16 *)(shot + 0x14) + (rcos(i << 9) * 250 >> 12);
                *(s16 *)(effect + 0x3C) = *(u16 *)(shot + 0x18) + (rsin(i << 9) * 250 >> 12);
                *(s16 *)(effect + 0x3A) = *(s16 *)(shot + 0x16);
            }
        }
    }
}

extern u8 Player_work[];
s32 func_800375D4(void *, s32);
void func_8003430C();

/* Draws the effect between the points at 0x14 and 0x2C; a set byte at 0xC picks the larger of two sizes. */
void func_800D8E48(u8 *shot)
{
    s32 type = *(u16 *)(shot + 0x98);
    s32 color = func_800375D4(Player_work, 1);

    if (*(s8 *)(shot + 0xC) != 0) {
        func_8003430C(shot + 0x14, type, shot + 0x2C, type, 0x200, 0x6000, *(u8 *)(shot + 1), shot + 0xC4, color | 0x88000000, 0, 0x80);
    } else {
        func_8003430C(shot + 0x14, type, shot + 0x2C, type, 0x200, 0x4000, *(u8 *)(shot + 1), shot + 0xC4, color | 0x88000000, 0, 0x80);
    }
}


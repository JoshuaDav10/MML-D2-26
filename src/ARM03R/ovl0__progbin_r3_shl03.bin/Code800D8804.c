#include "common.h"

INCLUDE_ASM("config/overlay/splat.us.ARM03R/../../../asm/ARM03R/ovl0__progbin_r3_shl03.bin/nonmatchings/Code800D8804", func_800D8804);

INCLUDE_ASM("config/overlay/splat.us.ARM03R/../../../asm/ARM03R/ovl0__progbin_r3_shl03.bin/nonmatchings/Code800D8804", func_800D8854);

#include "stage_a3_vec.h"
extern u8 Player_work[];
s32 func_80037694();
s32 func_80037634(void *, s32);
void func_80031930();
void Swing_Camera2();
void func_800D8C6C();
void func_800D8CF4();

/* One frame of a shot: blasts and removes it on a hit; else moves it (slowing sideways speed for its first 15 frames) until the range stat runs out. */
void func_800D8A7C(u8 *shot)
{
    s32 unused[8]; /* the original frame has 32 bytes that nothing uses */
    u8 life;

    if (func_80037694(shot, 0x20) || *(s16 *)(shot + 0x7C) != 0) {
        func_800D8C6C(shot);
        Swing_Camera2(0x14, 0x64, 0xFA0, shot + 0x14);
        func_80031930(shot);
        return;
    }
    *(A3Vec *)(shot + 0x34) = *(A3Vec *)(shot + 0x1C);
    *(A3SVec *)(shot + 0x2C) = *(A3SVec *)(shot + 0x14);
    if (shot[0xB] < 0xF) {
        *(u16 *)(shot + 0x44) += *(u16 *)(shot + 0x4C);
        *(u16 *)(shot + 0x46) += *(u16 *)(shot + 0x4E);
        *(u16 *)(shot + 0x48) += *(u16 *)(shot + 0x50);
    }
    life = shot[0xB];
    shot[0xB] = life + 1;
    if (life < func_80037634(Player_work, 3)) {
        if (shot[0xB] & 1) {
            shot[0x96] = 0xA0;
            shot[0x97] = 0x60;
        } else {
            shot[0x96] = 0x80;
            shot[0x97] = 0x80;
        }
        *(s32 *)(shot + 0x1C) += *(s16 *)(shot + 0x44) << 8;
        *(s32 *)(shot + 0x20) += *(s16 *)(shot + 0x46) << 8;
        *(s32 *)(shot + 0x24) += *(s16 *)(shot + 0x48) << 8;
        *(s32 *)(shot + 0x8C) = 0x2C808080;
        *(u16 *)(shot + 0x90) = *(u16 *)(shot + 0x14) = *(u16 *)(shot + 0x1E);
        *(u16 *)(shot + 0x92) = *(u16 *)(shot + 0x16) = *(u16 *)(shot + 0x22);
        *(u16 *)(shot + 0x94) = *(u16 *)(shot + 0x18) = *(u16 *)(shot + 0x26);
    } else {
        func_80031930(shot);
        return;
    }
    func_800D8D5C(shot);
    if (shot[0xB] & 1) {
        func_800D8CF4(shot);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ARM03R/../../../asm/ARM03R/ovl0__progbin_r3_shl03.bin/nonmatchings/Code800D8804", func_800D8C6C);

/* Spawns an effect of type 0x83 at this object's position. */
void func_800D8CF4(u8 *obj) {
    u8 *func_80031618();
    u8 *child = func_80031618();

    if (child != 0) {
        child[0] = 1;
        child[2] = 0x83;
        child[3] = 1;
        *(u16 *)(child + 0x1C) = *(u16 *)(obj + 0x14);
        *(u16 *)(child + 0x1E) = *(u16 *)(obj + 0x16);
        *(u16 *)(child + 0x20) = *(u16 *)(obj + 0x18);
    }
}

s32 func_800375D4(void *, s32);
void func_8003430C();

/* Draws the effect between the points at 0x14 and 0x2C; a set byte at 0xC picks the larger of two sizes. */
void func_800D8D5C(u8 *shot)
{
    s32 type = *(u16 *)(shot + 0x98);
    s32 color = func_800375D4(Player_work, 3);

    if (*(s8 *)(shot + 0xC) != 0) {
        func_8003430C(shot + 0x14, type, shot + 0x2C, type, 0x200, 0x6000, *(u8 *)(shot + 1), shot + 0xC4, color | 0x88000000, 0, 0x80);
    } else {
        func_8003430C(shot + 0x14, type, shot + 0x2C, type, 0x200, 0x4000, *(u8 *)(shot + 1), shot + 0xC4, color | 0x88000000, 0, 0x80);
    }
}


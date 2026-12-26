#include "common.h"

/* Keep these routines in link order. */
/* Sets up an actor's collision sizes and model data, then starts it, or marks it dead when it has no model. */
void func_80014AC0(u8 *actor, u8 *model)
{
    extern void func_8002F9C4();
    extern void func_800150E0();
    extern u8 D_800979FC[];
    extern s32 *D_800820E0[];
    s32 data;

    actor[0] |= 2;
    func_8002F9C4(actor, 0);
    *(s32 *)(actor + 0x158) = 0x04000400;
    *(s32 *)(actor + 0x15C) = 0x42100400;
    *(u8 **)(actor + 0x78) = D_800979FC;
    *(s16 *)(actor + 0x54) = 0;
    *(s16 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x64) = 0;
    *(s32 *)(actor + 0x44) = 0;
    *(s32 *)(actor + 0x48) = 0;
    *(s32 *)(actor + 0x4C) = 0;
    *(s32 *)(actor + 0x50) = 0;
    *(s32 *)(actor + 0x54) = 0;
    *(s32 *)(actor + 0x58) = 0;
    *(s32 *)(actor + 0x10) = 0;
    data = D_800820E0[*(s8 *)(actor + 0xC)][actor[3]];
    *(s32 *)model = data;
    if (data == 0) {
        actor[8] = 2;
        return;
    }
    *(s16 *)(model + 4) = 0;
    *(s16 *)(model + 6) = 0;
    *(s16 *)(model + 8) = 0;
    model[0x12] = 0;
    actor[0xAC] = 0xFF;
    model[0x13] = 0xFF;
    *(s16 *)(model + 0xA) = 0;
    *(s16 *)(model + 0xC) = 0;
    *(s16 *)(model + 0xE) = 0;
    actor[8]++;
    func_800150E0(actor, model);
}

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80014AC0", func_80014BCC);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80014AC0", func_800150E0);

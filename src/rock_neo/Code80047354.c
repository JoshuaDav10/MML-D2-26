#include "common.h"

/* Keep these routines in link order. */
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80047354", func_80047354);
/* Runs the effect's update and draws its sprite in the colour its kind asks for. */
void func_800476A4(u8 *actor) {
    extern void (*D_8008A718[])();
    extern u8 D_800986D8[];
    void func_800341BC();
    u8 flags;

    D_8008A718[actor[9]](actor);
    flags = actor[3];
    if (flags & 0x40) {
        func_800341BC(actor + 0x38, *(s16 *)(actor + 0x3E) / 2, 0, 0xA000, actor[1], D_800986D8, 0x10000008, 0, 0x80);
    } else if (flags == 6) {
        func_800341BC(actor + 0x38, *(s16 *)(actor + 0x3E) / 2, 0, 0xC000, actor[1], D_800986D8, 0x30000000, 0, 0x80);
    } else {
        func_800341BC(actor + 0x38, *(s16 *)(actor + 0x3E) / 2, 0, 0xC000, actor[1], D_800986D8, 0x10000008, 0, 0x80);
    }
}

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80047354", func_800477A0);

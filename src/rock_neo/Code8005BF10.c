#include "common.h"

/* Keep these routines in link order. */
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code8005BF10", func_8005BF10);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code8005BF10", func_8005BFC0);
/* Writes a two-digit number as glyphs, replacing a leading zero with a space. */
void func_8005C0E4(u32 value, u8 *out) {
    extern u8 D_8008D028[];

    out[0] = D_8008D028[value / 10];
    out[1] = D_8008D028[value % 10];
    if (out[0] == D_8008D028[0]) {
        out[0] = 0x4F;
    }
}

/* Starts one of three kinds of message window for an entry of the message table. */
void func_8005C150(s32 entry, u32 kind, s32 value, void *arg) {
    extern u16 D_8008AF40[];
    extern s32 D_8008CACC[];
    extern s32 D_8008CAD0[];
    extern s32 D_8008CAD4[];
    extern u8 D_80098830;
    extern s32 D_80098AF4;
    void MojiTaskExec();

    switch (kind) {
    case 0:
        D_80098830 = value;
        MojiTaskExec(arg, D_8008CAD0[D_8008AF40[entry]], 0xFF);
        break;
    case 1:
        D_80098AF4 = value;
        MojiTaskExec(arg, D_8008CAD4[D_8008AF40[entry]], 0xFF);
        break;
    case 2:
        MojiTaskExec(arg, D_8008CACC[D_8008AF40[entry]], 0xFF);
        break;
    }
}


#include "common.h"

/* Keep these routines in link order. */
/* Writes a number as six digit glyphs, blanking the leading zeros. */
void func_8005BF10(s32 blank, u32 value, u8 *out) {
    extern u32 D_8008AF24[];
    extern u8 D_8008AF3C[];
    extern u8 D_8008D028[];
    extern s32 D_800986F0;
    u32 digit;
    u32 i;

    for (i = 0; i < 6; i++) {
        digit = value / D_8008AF24[i];
        if (D_800986F0 == 1 || digit != 0) {
            out[i] = D_8008D028[digit];
            D_800986F0 = 1;
        } else {
            out[i] = D_8008AF3C[blank];
        }
        value %= D_8008AF24[i];
    }
    D_800986F0 = 0;
    out[6] = D_8008D028[0];
}

/* Writes a play time given in frames as minute, second and hundredth glyphs. */
void func_8005BFC0(u32 frames, u8 *out) {
    extern u8 D_8008D028[];
    u32 seconds = frames / 30;
    u32 minutes;
    u32 digit;

    digit = frames % 3 * 3;
    out[6] = D_8008D028[digit];
    digit = frames % 30 / 3;
    out[5] = D_8008D028[digit];
    minutes = seconds / 60;
    digit = seconds % 10;
    out[3] = D_8008D028[digit];
    digit = seconds % 60 / 10;
    out[2] = D_8008D028[digit];
    digit = minutes % 10;
    out[0] = D_8008D028[digit];
}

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
    extern s32 Moji_script_tbl[];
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
        MojiTaskExec(arg, Moji_script_tbl[D_8008AF40[entry]], 0xFF);
        break;
    }
}


#include "common.h"

/* Keep these routines in link order. */
/* Writes value as six digit glyphs followed by a zero glyph: money is kept in tens. Leading zeros become the blank
 * glyph picked by blank. D_800986F0 is non-zero once a digit has been written. */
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

/* Writes a time given in frames (30 a second) as glyphs: out[0] minutes, out[2] and out[3] seconds, out[5]
 * tenths, out[6] the frames left over times 3. out[1] and out[4] are left alone. */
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

/* Writes a number below 100 as two digit glyphs; a leading zero is replaced by glyph 0x4F. */
void func_8005C0E4(u32 value, u8 *out) {
    extern u8 D_8008D028[];

    out[0] = D_8008D028[value / 10];
    out[1] = D_8008D028[value % 10];
    if (out[0] == D_8008D028[0]) {
        out[0] = 0x4F;
    }
}

/* Starts the "You found" message of a searched place: entry 0 a garbage pail, 1 a box, 2 neither named. kind 0 found
 * an item (value its number), kind 1 money (value the amount in tens), kind 2 nothing. The three scripts of an
 * entry lie next to each other in Moji_script_tbl: nothing, item, money. */
void func_8005C150(s32 entry, u32 kind, s32 value, void *task) {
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
        MojiTaskExec(task, D_8008CAD0[D_8008AF40[entry]], 0xFF);
        break;
    case 1:
        D_80098AF4 = value;
        MojiTaskExec(task, D_8008CAD4[D_8008AF40[entry]], 0xFF);
        break;
    case 2:
        MojiTaskExec(task, Moji_script_tbl[D_8008AF40[entry]], 0xFF);
        break;
    }
}


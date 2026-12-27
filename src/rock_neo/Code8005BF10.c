#include "common.h"

/* Keep these routines in link order. */
/* Writes value as six digit glyphs followed by a zero glyph: money is kept in tens. Leading zeros become the blank
 * glyph picked by blank. Text_number_started is non-zero once a digit has been written. */
void Text_number_write(s32 blank, u32 value, u8 *out) {
    extern u32 Text_digit_place_tbl[];
    extern u8 Text_blank_digit_tbl[];
    extern u8 Moji_digit_glyph_tbl[];
    extern s32 Text_number_started;
    u32 digit;
    u32 i;

    for (i = 0; i < 6; i++) {
        digit = value / Text_digit_place_tbl[i];
        if (Text_number_started == 1 || digit != 0) {
            out[i] = Moji_digit_glyph_tbl[digit];
            Text_number_started = 1;
        } else {
            out[i] = Text_blank_digit_tbl[blank];
        }
        value %= Text_digit_place_tbl[i];
    }
    Text_number_started = 0;
    out[6] = Moji_digit_glyph_tbl[0];
}

/* Writes a time given in frames (30 a second) as glyphs: out[0] minutes, out[2] and out[3] seconds, out[5]
 * tenths, out[6] the frames left over times 3. out[1] and out[4] are left alone. */
void Text_time_write(u32 frames, u8 *out) {
    extern u8 Moji_digit_glyph_tbl[];
    u32 seconds = frames / 30;
    u32 minutes;
    u32 digit;

    digit = frames % 3 * 3;
    out[6] = Moji_digit_glyph_tbl[digit];
    digit = frames % 30 / 3;
    out[5] = Moji_digit_glyph_tbl[digit];
    minutes = seconds / 60;
    digit = seconds % 10;
    out[3] = Moji_digit_glyph_tbl[digit];
    digit = seconds % 60 / 10;
    out[2] = Moji_digit_glyph_tbl[digit];
    digit = minutes % 10;
    out[0] = Moji_digit_glyph_tbl[digit];
}

/* Writes a number below 100 as two digit glyphs; a leading zero is replaced by glyph 0x4F. */
void Text_number2_write(u32 value, u8 *out) {
    extern u8 Moji_digit_glyph_tbl[];

    out[0] = Moji_digit_glyph_tbl[value / 10];
    out[1] = Moji_digit_glyph_tbl[value % 10];
    if (out[0] == Moji_digit_glyph_tbl[0]) {
        out[0] = 0x4F;
    }
}

/* Starts the "You found" message of a searched place: entry 0 a garbage pail, 1 a box, 2 neither named. kind 0 found
 * an item (value its number), kind 1 money (value the amount in tens), kind 2 nothing. The three scripts of an
 * entry lie next to each other in Moji_script_tbl: nothing, item, money. */
void Text_found_start(s32 entry, u32 kind, s32 value, void *task) {
    extern u16 Text_found_row_tbl[];
    extern s32 Moji_script_tbl[];
    extern s32 Text_found_item_script_tbl[];
    extern s32 Text_found_money_script_tbl[];
    extern u8 Text_arg_item;
    extern s32 Text_arg_money;
    void MojiTaskExec();

    switch (kind) {
    case 0:
        Text_arg_item = value;
        MojiTaskExec(task, Text_found_item_script_tbl[Text_found_row_tbl[entry]], 0xFF);
        break;
    case 1:
        Text_arg_money = value;
        MojiTaskExec(task, Text_found_money_script_tbl[Text_found_row_tbl[entry]], 0xFF);
        break;
    case 2:
        MojiTaskExec(task, Moji_script_tbl[Text_found_row_tbl[entry]], 0xFF);
        break;
    }
}


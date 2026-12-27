#include "common.h"

/* Keep these routines in link order. */
#define IS_DIGIT(c) ((c) >= '0' && (c) <= '9')
/* The next argument after the format, stepping past it. */
#define NEXT_ARG(type) (args += 4, *(type *)(args - 4))
/* Appends formatted text to the debug text buffer. place packs x (bits 0-8), y (bits 9-16) and colour (17-19).
   Takes printf-like % formats, and $ plus a letter for a character of the symbol set. Does nothing when
   Debug_page_write names a page other than the one shown; the room left is tested only before writing. */
void Debug_print(u32 place, const u8 *format, ...) {
    extern u8 Moji_flag[];
    extern s32 Screen_freeze_flag;
    extern s8 Debug_page_write;
    extern s8 Debug_page_shown;
    extern u8 *Debug_text_end;
    extern u8 Debug_text_buf_end[];
    extern s32 Debug_number_format();
    s8 *args;
    u32 flags;
    s32 width;
    s32 value;
    u8 *text;
    u8 letter;
    s32 symbol;

    if (*(s32 *)Moji_flag & 0x400000) {
        return;
    }
    if (Screen_freeze_flag != 0) {
        return;
    }
    if (Debug_page_write != 0 && Debug_page_write != Debug_page_shown) {
        return;
    }
    if (Debug_text_end >= Debug_text_buf_end) {
        return;
    }
    *Debug_text_end++ = (place & 0x100) >> 8;
    *Debug_text_end++ = place;
    *Debug_text_end++ = place >> 9;
    *Debug_text_end++ = (place >> 17) & 7;
    flags = 0;
    args = (s8 *)&format + 4;
    while (*format != 0) {
        letter = *format;
        if (letter == '%') {
            format++;
            switch (*format++) {
            case '-':
                flags |= 0x80000000;
                break;
            case '+':
                flags |= 0x2B0;
                break;
            case ' ':
                flags |= 0x200;
                break;
            case '0':
                flags |= 0x40000000;
                break;
            case '%':
                *Debug_text_end++ = '%';
                continue;
            default:
                format--;
                break;
            }
            if (IS_DIGIT(*format)) {
                width = 0;
                while (IS_DIGIT(*format)) {
                    width *= 10;
                    width += *format++ - '0';
                }
            } else if (*format == '*') {
                width = NEXT_ARG(s32);
                format++;
            } else {
                width = -1;
                flags &= 0x7FFFFFFF;
            }
            if (*format++ == 'l') {
                flags |= 0x10000000;
            } else {
                format--;
            }
            switch (*format++) {
            case 'X':
            case 'x':
                flags &= 0xF7FFF00F;
                /* The l size and the plain size read the same argument, here and below: both are 32 bits. */
                if (flags & 0x10000000) {
                    value = NEXT_ARG(s32);
                } else {
                    value = NEXT_ARG(s32);
                }
                Debug_text_end += Debug_number_format(flags | 0xF, value, Debug_text_end, width);
                break;
            case 'd':
            case 'i':
                flags |= 0x08000000;
                if (flags & 0x10000000) {
                    value = NEXT_ARG(s32);
                } else {
                    value = NEXT_ARG(s32);
                }
                if (value < 0) {
                    flags &= ~0xFF0;
                    flags |= 0x2D0;
                }
                Debug_text_end += Debug_number_format(flags | 9, value, Debug_text_end, width);
                break;
            case 'u':
                if (flags & 0x10000000) {
                    value = NEXT_ARG(s32);
                } else {
                    value = NEXT_ARG(s32);
                }
                Debug_text_end += Debug_number_format(flags | 9, value, Debug_text_end, width);
                break;
            case 'o':
                flags &= 0xF7FFF00F;
                if (flags & 0x10000000) {
                    value = NEXT_ARG(s32);
                } else {
                    value = NEXT_ARG(s32);
                }
                Debug_text_end += Debug_number_format(flags | 7, value, Debug_text_end, width);
                break;
            case 'b':
                flags &= 0xF7FFF00F;
                if (flags & 0x10000000) {
                    value = NEXT_ARG(s32);
                } else {
                    value = NEXT_ARG(s32);
                }
                Debug_text_end += Debug_number_format(flags | 1, value, Debug_text_end, width);
                break;
            case 'c':
                *Debug_text_end++ = NEXT_ARG(u8);
                break;
            case 's':
                text = NEXT_ARG(u8 *);
                while ((*Debug_text_end++ = *text++) != 0) {
                    if (width-- == 0) {
                        break;
                    }
                }
                Debug_text_end--;
                while (width-- > 0) {
                    *Debug_text_end++ = ' ';
                }
                break;
            default:
                format--;
                break;
            }
            flags = 0;
        } else {
            if (letter == '$') {
                symbol = format[1];
                if (symbol == '$') {
                    format++;
                    *Debug_text_end++ = '$';
                } else if ((u32)(symbol - 'A') < 0x1C) {
                    format++;
                    *Debug_text_end++ = symbol + 0x3E;
                }
            } else {
                *Debug_text_end++ = letter;
            }
            format++;
        }
    }
    *Debug_text_end++ = 0;
}
#undef NEXT_ARG
#undef IS_DIGIT

RODATA_WORDS(D_80010A0C, "0x00000000");

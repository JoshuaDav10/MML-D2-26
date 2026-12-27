#include "common.h"

/* Keep these routines in link order. */
#define IS_DIGIT(c) ((c) >= '0' && (c) <= '9')
/* The next argument after the format, stepping past it. */
#define NEXT_ARG(type) (args += 4, *(type *)(args - 4))
/* Appends formatted text to the debug text buffer. place packs x (bits 0-8), y (bits 9-16) and colour (17-19).
   Takes printf-like % formats, and $ plus a letter for a character of the symbol set. Does nothing when
   D_800987D4 names a page other than the one shown; the room left is tested only before writing. */
void func_8001FE38(u32 place, const u8 *format, ...) {
    extern u8 Moji_flag[];
    extern s32 D_80098824;
    extern s8 D_800987D4;
    extern s8 D_800987DC;
    extern u8 *D_8009893C;
    extern u8 D_800BEF88[];
    extern s32 func_800207F8();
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
    if (D_80098824 != 0) {
        return;
    }
    if (D_800987D4 != 0 && D_800987D4 != D_800987DC) {
        return;
    }
    if (D_8009893C >= D_800BEF88) {
        return;
    }
    *D_8009893C++ = (place & 0x100) >> 8;
    *D_8009893C++ = place;
    *D_8009893C++ = place >> 9;
    *D_8009893C++ = (place >> 17) & 7;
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
                *D_8009893C++ = '%';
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
                D_8009893C += func_800207F8(flags | 0xF, value, D_8009893C, width);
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
                D_8009893C += func_800207F8(flags | 9, value, D_8009893C, width);
                break;
            case 'u':
                if (flags & 0x10000000) {
                    value = NEXT_ARG(s32);
                } else {
                    value = NEXT_ARG(s32);
                }
                D_8009893C += func_800207F8(flags | 9, value, D_8009893C, width);
                break;
            case 'o':
                flags &= 0xF7FFF00F;
                if (flags & 0x10000000) {
                    value = NEXT_ARG(s32);
                } else {
                    value = NEXT_ARG(s32);
                }
                D_8009893C += func_800207F8(flags | 7, value, D_8009893C, width);
                break;
            case 'b':
                flags &= 0xF7FFF00F;
                if (flags & 0x10000000) {
                    value = NEXT_ARG(s32);
                } else {
                    value = NEXT_ARG(s32);
                }
                D_8009893C += func_800207F8(flags | 1, value, D_8009893C, width);
                break;
            case 'c':
                *D_8009893C++ = NEXT_ARG(u8);
                break;
            case 's':
                text = NEXT_ARG(u8 *);
                while ((*D_8009893C++ = *text++) != 0) {
                    if (width-- == 0) {
                        break;
                    }
                }
                D_8009893C--;
                while (width-- > 0) {
                    *D_8009893C++ = ' ';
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
                    *D_8009893C++ = '$';
                } else if ((u32)(symbol - 'A') < 0x1C) {
                    format++;
                    *D_8009893C++ = symbol + 0x3E;
                }
            } else {
                *D_8009893C++ = letter;
            }
            format++;
        }
    }
    *D_8009893C++ = 0;
}
#undef NEXT_ARG
#undef IS_DIGIT

RODATA_WORDS(D_80010A0C, "0x00000000");

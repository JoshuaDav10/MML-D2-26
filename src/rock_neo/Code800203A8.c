#include "common.h"

/* Keep these routines in link order. */
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code800203A8", func_800203A8);
/* Formats a number into a text field of the given width and returns the length written.
   flags: low 4 bits base - 1, bits 4-11 a prefix character, 0x04000000 leading character first,
   0x08000000 signed, 0x40000000 pad with zeros, 0x80000000 left aligned. */
s32 func_800207F8(u32 flags, s32 value, u8 *out, s32 width) {
    extern u8 D_80097C64[];
    u8 digits[0x20];
    s16 count;
    s16 pad;
    u32 base;
    u32 digit;
    u32 quotient;

    if ((flags & 0x08000000) && value < 0) {
        value = ~value + 1;
    }
    count = 0;
    base = (flags & 0xF) + 1;
    do {
        quotient = (u32)value / base;
        digit = (u32)value % base;
        digits[count++] = D_80097C64[digit];
        value = quotient;
    } while (value != 0);
    if (flags & 0xFF0) {
        digits[count++] = (flags & 0xFF0) >> 4;
        flags |= 0x04000000;
    }
    if (width - count > 0) {
        if (flags & 0x80000000) {
            pad = count;
            while (count > 0) {
                *out++ = digits[--count];
            }
            while (count++ < width - pad) {
                *out++ = 0x20;
            }
        } else {
            pad = width - count;
            if (flags & 0x40000000) {
                if (flags & 0x04000000) {
                    *out++ = digits[--count];
                }
                while (pad-- > 0) {
                    *out++ = 0x30;
                }
            } else {
                while (pad-- > 0) {
                    *out++ = 0x20;
                }
            }
            while (count > 0) {
                *out++ = digits[--count];
            }
        }
    } else {
        width = 0;
        while (count > 0) {
            *out++ = digits[--count];
            width++;
        }
    }
    return width;
}


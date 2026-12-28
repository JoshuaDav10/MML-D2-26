#include "common.h"

/* Keep these routines in link order. */
/* Draws and empties the debug text buffer, one 8x8 sprite for each character; returns early when the buffer is empty.
   First lets the pad change the shown page (0 to 0x1E): button bit 1 held, with bit 0x10 (up) or 0x40 (down).
   In the text, 7 toggles colour cycling, 8 steps back, 9 skips 32 dots, 10 starts a new line, 11 moves down. */
void Debug_text_draw(void) {
    typedef struct {
        unsigned next : 24;
        unsigned length : 8;
    } Tag_800203A8;
    typedef struct {
        Tag_800203A8 tag;
        u8 r, g, b, code;
        s16 x, y;
        u8 u, v;
        u16 clut;
    } Sprite_800203A8;
    typedef struct {
        u8 pad00[0x70];
        Tag_800203A8 front;
    } Table_800203A8;
    extern u8 Moji_flag[];
    extern s32 Screen_freeze_flag;
    extern u16 Pad2_held;
    extern u16 Pad2_pressed;
    extern s8 Debug_page_shown;
    extern s8 Debug_page_hold_count;
    extern s8 Debug_text_rainbow;
    extern s8 Debug_text_rainbow_index;
    extern s8 Debug_text_rainbow_timer;
    extern s8 Debug_text_rainbow_start;
    extern u8 *Debug_text_end;
    extern u8 Debug_text_buf[];
    extern u8 Debug_text_rainbow_tbl[];
    extern u16 Debug_text_clut_tbl[];
    extern Table_800203A8 *Draw_buf_now;
    extern void SetDrawMode();
    Sprite_800203A8 *sprite;
    void *mode;
    u8 *text;
    s32 x;
    s32 high;
    s32 left;
    s32 y;
    u8 color;
    u8 shade;

    if (*(s32 *)Moji_flag & 0x400000) {
        return;
    }
    if (Screen_freeze_flag != 0) {
        return;
    }
    if (Pad2_held & 1) {
        if (Pad2_pressed & 0x10) {
            Debug_page_hold_count = 0;
            Debug_page_shown++;
        } else if (Pad2_held & 0x10) {
            if (Debug_page_hold_count >= 0x10) {
                Debug_page_shown++;
            } else {
                Debug_page_hold_count++;
            }
        } else if (Pad2_pressed & 0x40) {
            Debug_page_hold_count = 0;
            Debug_page_shown--;
        } else if (Pad2_held & 0x40) {
            if (Debug_page_hold_count >= 0x10) {
                Debug_page_shown--;
            } else {
                Debug_page_hold_count++;
            }
        }
        if (Debug_page_shown >= 0x1F) {
            Debug_page_shown = 0;
        }
        if (Debug_page_shown < 0) {
            Debug_page_shown = 0x1E;
        }
    }
    if (Debug_text_end == Debug_text_buf) {
        return;
    }
    if (++Debug_text_rainbow_timer == 10) {
        Debug_text_rainbow_timer = 0;
        if (++Debug_text_rainbow_start == 5) {
            Debug_text_rainbow_start = 0;
        }
    }
    text = Debug_text_buf;
    while (text < Debug_text_end) {
        high = *text++ << 8;
        x = *text++ | high;
        y = *text++;
        color = *text++;
        left = x;
        for (;;) {
            switch (*text) {
            case 0:
                Debug_text_rainbow = 0;
                text++;
                goto next;
            case 7:
                Debug_text_rainbow ^= 1;
                Debug_text_rainbow_index = Debug_text_rainbow_start;
                break;
            case 8:
                x -= 8;
                break;
            case 9:
                x += 0x20;
                break;
            case 10:
                x = left;
            case 11:
                y += 8;
                break;
            case 12:
            case 13:
                break;
            case 32:
                x += 8;
                break;
            default:
                if (Debug_text_rainbow == 0) {
                    shade = color;
                } else {
                    shade = Debug_text_rainbow_tbl[Debug_text_rainbow_index];
                    if (++Debug_text_rainbow_index == 5) {
                        Debug_text_rainbow_index = 0;
                    }
                }
                if (*text >= 0x5F) {
                    *text -= 0x5F;
                    shade += 8;
                } else {
                    *text -= 0x21;
                }
                sprite = (*(Sprite_800203A8 **)0x1F800070)++;
                ((u8 *)sprite)[3] = 3;
                sprite->code = 0x74;
                sprite->r = 0x80;
                sprite->g = 0x80;
                sprite->b = 0x80;
                sprite->x = x;
                sprite->y = y;
                sprite->u = (*text & 1) * 8 - 0x10;
                sprite->v = (*text & 0xFE) * 4;
                sprite->clut = Debug_text_clut_tbl[shade];
                sprite->tag.next = Draw_buf_now->front.next;
                Draw_buf_now->front.next = (u32)sprite;
                x += 8;
                break;
            }
            text++;
        }
    next:;
    }
    mode = *(void **)0x1F800070;
    *(u8 **)0x1F800070 = (u8 *)mode + 0xC;
    SetDrawMode(mode, 0, 0, 0x1F, 0);
    ((Tag_800203A8 *)mode)->next = Draw_buf_now->front.next;
    Draw_buf_now->front.next = (u32)mode;
    Debug_text_end = Debug_text_buf;
}

/* Writes a number as text, padded to width if it is shorter, and returns the number of characters written.
   flags: low 4 bits base - 1, bits 4-11 a prefix character, 0x04000000 prefix before the zeros,
   0x08000000 signed (the caller supplies the '-'), 0x40000000 pad with zeros, 0x80000000 left aligned. */
s32 Debug_number_format(u32 flags, s32 value, u8 *out, s32 width) {
    extern u8 Debug_digit_tbl[];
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
        digits[count++] = Debug_digit_tbl[digit];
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


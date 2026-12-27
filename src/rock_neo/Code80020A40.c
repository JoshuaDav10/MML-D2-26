#include "common.h"

extern s32 D_80097C3C;

/* Clears D_80097C3C; the crash screen calls it before its frame loop. What reads the word is unknown. */
void Debug_exception_word_clear(void) {
    D_80097C3C = 0;
}

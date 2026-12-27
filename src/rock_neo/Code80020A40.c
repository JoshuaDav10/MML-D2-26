#include "common.h"

extern s32 Debug_exception_word;

/* Clears Debug_exception_word; the crash screen calls it before its frame loop. What reads the word is unknown. */
void Debug_exception_word_clear(void) {
    Debug_exception_word = 0;
}

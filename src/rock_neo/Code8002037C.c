#include "common.h"

extern u8  Debug_text_buf[];
extern u8 *Debug_text_end;
extern s8  Debug_page_write;
extern s8  Debug_page_shown;

/* Empties the debug text buffer and sets both debug page numbers to 0; called once at start-up. */
void Debug_text_init(void) {
    Debug_text_buf[0] = 0;
    Debug_text_end = Debug_text_buf;
    Debug_page_write = 0;
    Debug_page_shown = 0;
}

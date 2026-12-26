#include "common.h"

#include "stage_colour4.h"

/* Returns the colour stored at the head of a 16-byte table entry. */
StageColour4 func_8002DD68(u8 *table, s32 index) {
    StageColour4 colour;

    *(s32 *)&colour = *(s32 *)(table + index * 16);
    return colour;
}


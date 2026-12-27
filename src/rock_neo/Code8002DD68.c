#include "common.h"

#include "stage_colour4.h"

/* Returns the first word of 16-byte record `index` of a table, typed as a colour. No caller has
   been found, so which table this is and whether it is a colour are unconfirmed.
   func_8002DE20 writes the same word. */
StageColour4 func_8002DD68(u8 *table, s32 index) {
    StageColour4 colour;

    *(s32 *)&colour = *(s32 *)(table + index * 16);
    return colour;
}


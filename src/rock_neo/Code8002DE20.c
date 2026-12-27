#include "common.h"

/* Writes the first word of 16-byte record `index` of a table; func_8002DD68 reads it.
   No caller has been found. */
void func_8002DE20(s32 *table, s32 index, s32 *word) {
    table[index * 4] = *word;
}

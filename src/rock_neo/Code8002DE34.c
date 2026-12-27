#include "common.h"
#include "auto_draft.h"

/* Writes the last three words of 16-byte record `index` of a table; func_8002DDA0 reads them.
   No caller has been found. */
void func_8002DE34(s32 table, s32 index, void *words) {
    void *entry;

    entry = (index * 0x10) + table;
    M2C_FIELD(entry, s32 *, 4) = (s32) M2C_FIELD(words, s32 *, 0);
    M2C_FIELD(entry, s32 *, 8) = (s32) M2C_FIELD(words, s32 *, 4);
    M2C_FIELD(entry, s32 *, 0xC) = (s32) M2C_FIELD(words, s32 *, 8);
}


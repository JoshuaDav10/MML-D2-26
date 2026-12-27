#include "common.h"

/* Writes eight-byte record `index` of a table. Stages use it to put back a quad's four (u, v)
   texture coordinate pairs after moving them; func_8002DD1C reads them. */
void func_8002DE04(s32 table, s32 index, s32 *record) {
    s32 *entry;
    index = index * 8 + table;
    entry = (s32 *)index;
    entry[0] = record[0];
    entry[1] = record[1];
}

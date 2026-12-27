#include "common.h"

/* Keep these routines in link order. */
typedef struct {
    u8 bytes[12];
} Record_8002DDA0;

/* Returns the last three words of 16-byte record `index` of a table; func_8002DE34 writes them.
   No caller has been found, so what the words hold is unknown. */
Record_8002DDA0 func_8002DDA0(s32 table, s32 index) {
    Record_8002DDA0 record;
    s32 *entry = (s32 *)(index * 0x10 + table);

    ((s32 *)record.bytes)[0] = entry[1];
    ((s32 *)record.bytes)[1] = entry[2];
    ((s32 *)record.bytes)[2] = entry[3];
    return record;
}


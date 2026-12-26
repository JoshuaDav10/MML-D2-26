#include "common.h"

/* Keep these routines in link order. */
/* Returns the last three words of one sixteen-byte record as an unaligned value. */
typedef struct {
    u8 bytes[12];
} Record_8002DDA0;

Record_8002DDA0 func_8002DDA0(s32 table, s32 index) {
    Record_8002DDA0 record;
    s32 *entry = (s32 *)(index * 0x10 + table);

    ((s32 *)record.bytes)[0] = entry[1];
    ((s32 *)record.bytes)[1] = entry[2];
    ((s32 *)record.bytes)[2] = entry[3];
    return record;
}


#include "common.h"

/* Keep these routines in link order. */
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code8002D320", func_8002D320);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code8002D320", func_8002D404);
/* Reserves a 40-byte primitive from the scratchpad heap and remembers it, up to 256 of them. */
s32 func_8002D464(void) {
    extern u32 D_800988FC;
    extern s32 D_800BE6D8[];
    u32 count = D_800988FC;
    s32 *heap;
    s32 packet;

    if (count >= 0x100) {
        return 0;
    }
    heap = (s32 *)0x1F800070;
    packet = *heap;
    D_800988FC = count + 1;
    D_800BE6D8[count] = packet;
    *heap = packet + 0x28;
    return packet;
}

/* Reserves a 32-byte primitive from the scratchpad heap and remembers it, up to 256 of them. */
s32 func_8002D4B8(void) {
    extern u32 D_800988FC;
    extern s32 D_800BE6D8[];
    u32 count = D_800988FC;
    s32 *heap;
    s32 packet;

    if (count >= 0x100) {
        return 0;
    }
    heap = (s32 *)0x1F800070;
    packet = *heap;
    D_800988FC = count + 1;
    D_800BE6D8[count] = packet;
    *heap = packet + 0x20;
    return packet;
}

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code8002D320", func_8002D50C);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code8002D320", func_8002D9A0);
/* Returns the header word, frame time and two colour words of one animation frame. */
typedef struct {
    u32 header;
    u32 time;
    u32 first;
    u32 second;
} Frame_8002DC84;

Frame_8002DC84 func_8002DC84(s32 model, s32 slot, s32 index) {
    u32 *table = *(u32 **)(slot * 4 + model + 0x18);
    Frame_8002DC84 frame;
    u32 word = *table;

    table = table + (word & 0xFF) + (index * 2 + 1);
    frame.header = word;
    frame.first = (table[0] & 0xFFFFFF) | 0x80000000;
    word = table[1];
    frame.time = word >> 24;
    frame.second = (word & 0xFFFFFF) | 0x80000000;
    return frame;
}

/* Returns one eight-byte record of a table as an unaligned value. */
typedef struct {
    u8 bytes[8];
} Record_8002DD1C;

Record_8002DD1C func_8002DD1C(s32 *table, s32 index) {
    Record_8002DD1C record;

    ((s32 *)record.bytes)[0] = table[index * 2];
    ((s32 *)record.bytes)[1] = table[index * 2 + 1];
    return record;
}


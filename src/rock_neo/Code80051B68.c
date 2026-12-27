#include "common.h"

/* Keep these routines in link order. */
/* Queues an object for this frame as something solid that others can touch (tested by func_80051BE4):
 * shape test kind, part number and a size word. Only while bit 0 or 1 of its first byte is set. */
void func_80051B68(void *object, s32 kind, s32 part, s32 size) {
    typedef struct {
        void *object;
        s16 first;
        s16 second;
        s32 value;
    } Record_80051B68;
    extern Record_80051B68 *D_80098894;

    if (*(u8 *)object & 3) {
        D_80098894->object = object;
        D_80098894->first = kind;
        D_80098894->second = part;
        D_80098894->value = size;
        D_80098894++;
    }
}


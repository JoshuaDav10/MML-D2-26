#include "common.h"

/* Keep these routines in link order. */
/* Appends a twelve-byte record to the list while the object is active. */
void func_80051B68(void *object, s32 first, s32 second, s32 value) {
    typedef struct {
        void *object;
        s16 first;
        s16 second;
        s32 value;
    } Record_80051B68;
    extern Record_80051B68 *D_80098894;

    if (*(u8 *)object & 3) {
        D_80098894->object = object;
        D_80098894->first = first;
        D_80098894->second = second;
        D_80098894->value = value;
        D_80098894++;
    }
}


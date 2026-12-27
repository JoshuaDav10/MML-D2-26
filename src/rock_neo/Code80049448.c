#include "common.h"

void func_80049470(u8 *, s32, u8);

/* Returns the ceiling height above an object, using its body box (0x78). */
void func_80049448(u8 *object) {
    func_80049470(object + 0x14, *(s32 *)(object + 0x78), object[1]);
}

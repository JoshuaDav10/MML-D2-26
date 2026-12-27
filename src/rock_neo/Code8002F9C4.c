#include "common.h"

void func_8002FA38(s32, s32, s32);

/* Gives an object its model: func_8002FA38 looks up the object's class and id in the
   model list at 0x8016C000 and sets its data pointers. variant points at a variant
   byte the entry must also match (often object + 3), or 0 to take any. */
void func_8002F9C4(s32 object, s32 variant) {
    func_8002FA38(object, 0x8016C000, variant);
}

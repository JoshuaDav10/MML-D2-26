#include "common.h"

/* Sets the depth limit at 0x1F800076, past which func_80021834 drops a map cell. The Draw_scale
   functions set it too. No caller has been found in the C. */
void func_80036A78(s16 limit) {
    *(s16*)0x1F800076 = limit;
}

#include "common.h"

extern u8 D_800BC728[];
extern u8 *Mtx_stack_ptr;

void func_800333A0(void) {
    Mtx_stack_ptr = D_800BC728;
}

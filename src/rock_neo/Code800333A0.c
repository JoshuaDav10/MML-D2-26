#include "common.h"

extern u8 D_800BC728[];
extern u8 *Mtx_stack_ptr;

/* Empties the matrix stack: points Mtx_stack_ptr at its base. The stack grows downward
   (Mtx_stack_push). */
void Mtx_stack_init(void) {
    Mtx_stack_ptr = D_800BC728;
}

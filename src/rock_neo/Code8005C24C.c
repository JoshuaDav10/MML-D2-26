#include "common.h"

extern s8 D_800989D4;

/* Stores the row number that the next message's script commands look things up by. */
void func_8005C24C(s8 index) {
    D_800989D4 = index;
}

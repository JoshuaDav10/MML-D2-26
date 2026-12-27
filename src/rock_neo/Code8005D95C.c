#include "common.h"

extern u8 D_800BBD87;

/* Returns the flag that holds the life alarm up, whatever the ward timer says. */
u8 func_8005D95C(void) {
    return D_800BBD87;
}

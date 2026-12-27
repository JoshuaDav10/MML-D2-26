#include "common.h"

extern u8 D_800BBD85[];
extern u8 D_800BBD81;

/* Raises the life alarm (the life panel's state 2, with a 28 frame timer) when it is fully down. */
void func_8005D4F8(void)
{
    if (D_800BBD85[0] == 0) {
        D_800BBD85[0] = 2;
        D_800BBD81 = 0x1C;
    }
}

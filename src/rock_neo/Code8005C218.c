#include "common.h"

extern s8 D_80098830;

/* Stores the item number that the next message prints. */
void func_8005C218(s8 item) {
    D_80098830 = item;
}

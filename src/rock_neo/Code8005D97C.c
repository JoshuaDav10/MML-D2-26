#include "common.h"

extern s8 D_800BBD84;
extern s8 D_800BBDAB;

/* Restarts the wait of the weapon gauge panel before weapon 1's ammo is filled up again. */
void func_8005D97C(void) { D_800BBDAB = 0; }

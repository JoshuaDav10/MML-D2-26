#include "common.h"

/* Keep these routines in link order. */
/* Runs the three-step spawner: creates sixteen effects, advances a colour cycle on a timer, then restarts. */
void func_80015428(u8 *work)
{
    extern s16 D_80098A72;
    extern u8 *func_80031418();
    extern void Obj_work_flag_change();
    s32 i;
    u8 *obj;

    switch (*(s16 *)(work + 0xA)) {
    case 0:
        if (D_80098A72 == 0) {
            for (i = 0; i < 0x10; i++) {
                obj = func_80031418();
                if (obj != 0) {
                    obj[0] = 1;
                    obj[3] = i;
                    obj[2] = 0;
                    *(s16 *)(obj + 4) = 0;
                    *(s32 *)(obj + 0xC) = 0;
                    obj[0xC] = *(u16 *)(work + 8);
                }
            }
            *(s16 *)(work + 6) = 0x12C;
            (*(u16 *)(work + 0xA))++;
        }
        break;
    case 1:
        if (*(s16 *)(work + 6) == 0) {
            Obj_work_flag_change(2, 0x80);
            if ((s16)++(*(u16 *)(work + 8)) >= 9) {
                *(u16 *)(work + 8) = 0;
            }
            (*(u16 *)(work + 0xA))++;
        } else {
            (*(s16 *)(work + 6))--;
        }
        break;
    case 2:
        if (D_80098A72 == 0) {
            if ((u32)(work[0] - 4) < 2 || (s8)work[0] == 6) {
                *(s16 *)(work + 0xA) = 0;
            }
        }
        break;
    }
}


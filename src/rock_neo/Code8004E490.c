#include "common.h"

/* Keep these routines in link order. */
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code8004E490", func_8004E490);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code8004E490", func_8004E750);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code8004E490", func_8004EA10);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code8004E490", func_8004ECD0);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code8004E490", func_8004EF90);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code8004E490", func_8004F150);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code8004E490", func_8004F44C);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code8004E490", func_8004F8BC);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code8004E490", func_8004FBE8);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code8004E490", func_8004FF14);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code8004E490", func_800501E8);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code8004E490", func_80050400);
/* Reports whether a surface can be climbed given its slope limit and contact flags. */
s32 func_80050808(s16 *slope) {
    s32 limit;
    s32 value;
    s32 steep;
    s32 result;

    limit = *(s16 *)0x1F8000D0;
    steep = 0;
    if (limit != 0) {
        value = *slope;
        if (limit < 0) {
            limit = -limit;
        }
        if ((value >= 0 && limit < value) || (value < 0 && limit < -value)) {
            steep = 1;
        }
    } else {
        steep = 1;
    }
    result = steep ^ 1;
    if (result != 0) {
        if (*slope > 0) {
            if (!(*(u8 *)0x1F8000FF & 2)) {
                result &= 1;
            } else {
                result = 0;
            }
        } else {
            if (!(*(u8 *)0x1F8000FF & 1)) {
                result &= 1;
            } else {
                result = 0;
            }
        }
    }
    return result;
}

/* Same surface test as func_80050808, for the depth axis. */
s32 func_800508BC(s16 slope[2]) {
    s32 limit;
    s32 value;
    s32 steep;
    s32 result;

    limit = *(s16 *)0x1F8000D4;
    steep = 0;
    if (limit != 0) {
        value = slope[2];
        if (limit < 0) {
            limit = -limit;
        }
        if ((value >= 0 && limit < value) || (value < 0 && limit < -value)) {
            steep = 1;
        }
    } else {
        steep = 1;
    }
    result = steep ^ 1;
    if (result != 0) {
        if (slope[2] > 0) {
            if (!(*(u8 *)0x1F8000FF & 8)) {
                result &= 1;
            } else {
                result = 0;
            }
        } else {
            if (!(*(u8 *)0x1F8000FF & 4)) {
                result &= 1;
            } else {
                result = 0;
            }
        }
    }
    return result;
}

/* Same surface test as func_80050808, for the vertical axis. */
s32 func_80050970(s16 slope[1]) {
    s32 limit;
    s32 value;
    s32 steep;
    s32 result;

    limit = *(s16 *)0x1F8000D2;
    steep = 0;
    if (limit != 0) {
        value = slope[1];
        if (limit < 0) {
            limit = -limit;
        }
        if ((value >= 0 && limit < value) || (value < 0 && limit < -value)) {
            steep = 1;
        }
    } else {
        steep = 1;
    }
    result = steep ^ 1;
    if (result != 0) {
        if (slope[1] > 0) {
            if (!(*(u8 *)0x1F8000FF & 0x20)) {
                result &= 1;
            } else {
                result = 0;
            }
        } else {
            if (!(*(u8 *)0x1F8000FF & 0x10)) {
                result &= 1;
            } else {
                result = 0;
            }
        }
    }
    return result;
}

/* Reports whether a surface is solid for the side it is approached from. */
s32 func_80050A24(s16 *slope) {
    s32 result;

    result = *(s16 *)0x1F8000D0 != 0;
    if (result != 0) {
        if (*slope > 0) {
            if (!(*(u8 *)0x1F8000FF & 2)) {
                result &= 1;
            } else {
                result = 0;
            }
        } else {
            if (!(*(u8 *)0x1F8000FF & 1)) {
                result &= 1;
            } else {
                result = 0;
            }
        }
    }
    return result;
}

/* Same surface test as func_80050A24, for the depth axis. */
s32 func_80050A90(s16 slope[2]) {
    s32 result;

    result = *(s16 *)0x1F8000D4 != 0;
    if (result != 0) {
        if (slope[2] > 0) {
            if (!(*(u8 *)0x1F8000FF & 8)) {
                result &= 1;
            } else {
                result = 0;
            }
        } else {
            if (!(*(u8 *)0x1F8000FF & 4)) {
                result &= 1;
            } else {
                result = 0;
            }
        }
    }
    return result;
}

/* Same surface test as func_80050A24, for the vertical axis. */
s32 func_80050AFC(s16 slope[1]) {
    s32 result;

    result = *(s16 *)0x1F8000D2 != 0;
    if (result != 0) {
        if (slope[1] > 0) {
            if (!(*(u8 *)0x1F8000FF & 0x20)) {
                result &= 1;
            } else {
                result = 0;
            }
        } else {
            if (!(*(u8 *)0x1F8000FF & 0x10)) {
                result &= 1;
            } else {
                result = 0;
            }
        }
    }
    return result;
}


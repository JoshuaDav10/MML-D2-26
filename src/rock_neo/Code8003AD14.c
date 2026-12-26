#include "common.h"

/* Keep these routines in link order. */
/* Rebuilds the area object table from the saved object states: picks each object's model and damage flags. */
void func_8003AD14(void) {
    typedef struct { u8 pad[0x50]; s8 area; u8 pad51[0x13]; u16 update; } Game_8003AD14;
    typedef struct { u32 *model; u32 pad[2]; } Entry_8003AD14;
    typedef struct { u16 flags; u16 pad[5]; } Flags_8003AD14;
    extern Game_8003AD14 Game_work;
    extern s8 D_80089F04[];
    extern u32 D_80089F24[2][2][4];
    extern u8 D_800BD3B8[];
    extern Entry_8003AD14 D_8015C008[];
    extern s16 D_8015D554, D_8015D556, D_8015D558;
    extern s16 D_8015D7A0, D_8015D7A2, D_8015D7A4;
    u32 func_8003AC24();
    s32 func_8003B2D4();
    void func_8003B5B4();
    u32 *models[2][2][4];
    s32 bank;
    s32 area;
    s32 i;
    s32 j;
    s32 k; /* loop counter, and the saved state of two objects in area 6 */
    u32 *saved;
    u32 bits;

    if (Game_work.update != 0) {
        func_8003B5B4();
    }
    area = Game_work.area;
    bank = D_80089F04[area];
    if (bank >= 0) {
        D_8015C008[0].model = (u32 *)1;
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 2; j++) {
                for (k = 0; k < 4; k++) {
                    models[i][j][k] = (u32 *)func_8003AC24(D_80089F24[i][j][k]);
                }
            }
        }
        if (Game_work.area == 6) {
            k = func_8003B2D4(6, 0x1C7);
            if (k == 1 || k == 2) {
                D_8015D554 = -0x1200;
                D_8015D556 = -0x300;
                D_8015D558 = 0xA00;
            } else {
                D_8015D554 = -0x11F0;
                D_8015D556 = -0x300;
                D_8015D558 = 0xA10;
            }
            k = func_8003B2D4(6, 0x1F8);
            if (k == 1 || k == 2) {
                D_8015D7A0 = 0x2000;
                D_8015D7A2 = -0x300;
                D_8015D7A4 = 0xE00;
            } else {
                D_8015D7A0 = 0x2010;
                D_8015D7A2 = -0x300;
                D_8015D7A4 = 0xE10;
            }
        }
        saved = (u32 *)(D_800BD3B8 + bank * 0x200);
        for (k = 0; k < 0x800; k += 16) {
            bits = saved[k >> 4];
            for (j = 0; j < 16; j++) {
                if (D_8015C008[k + j].model == 0) {
                    return;
                }
                if (k + j != 0) {
                    switch ((bits >> (j * 2)) & 3) {
                    case 0:
                        ((Flags_8003AD14 *)0x8015C006)[k + j].flags = 0;
                        break;
                    case 1:
                        ((Flags_8003AD14 *)0x8015C006)[k + j].flags = 100;
                        if ((area == 5 || area == 6) && (*D_8015C008[k + j].model & 0xFFFF0000) == 0x81000000) {
                            D_8015C008[k + j].model = models[0][0][(*(u32 *)(D_8015C008[k + j].model[6] & 0xFFFFFF) >> 14) & 3];
                        } else {
                            D_8015C008[k + j].model = models[1][0][(*(u32 *)(D_8015C008[k + j].model[6] & 0xFFFFFF) >> 14) & 3];
                        }
                        break;
                    case 2:
                        ((Flags_8003AD14 *)0x8015C006)[k + j].flags = 200;
                        if ((area == 5 || area == 6) && (*D_8015C008[k + j].model & 0xFFFF0000) == 0x81000000) {
                            D_8015C008[k + j].model = models[0][1][(*(u32 *)(D_8015C008[k + j].model[6] & 0xFFFFFF) >> 14) & 3];
                        } else {
                            D_8015C008[k + j].model = models[1][1][(*(u32 *)(D_8015C008[k + j].model[6] & 0xFFFFFF) >> 14) & 3];
                        }
                        break;
                    }
                }
            }
        }
        D_8015C008[0].model = 0;
    }
}

/* Updates the saved per-area visibility bits from the object entries. */
void func_8003B140(void) {
    typedef struct { u32 model; u32 pad[2]; } Entry_8003B140;
    typedef struct { u16 flags; u16 pad[5]; } Flags_8003B140;
    typedef struct { u8 pad[0x50]; s8 area; } Game_8003B140;
    extern Game_8003B140 Game_work;
    extern s8 D_80089F04[];
    extern Entry_8003B140 D_8015C008[];
    extern Flags_8003B140 D_8015C006[];
    extern u8 D_800BD3B8[];
    void func_8003BC44();
    s32 bank;
    u32 *saved;
    u32 bits;
    s32 i;
    s32 j;

    func_8003BC44();
    bank = D_80089F04[Game_work.area];
    if (bank >= 0) {
        D_8015C008[0].model = 1;
        saved = (u32 *)(D_800BD3B8 + bank * 0x200);
        for (i = 0; i < 0x800; i += 16) {
            bits = saved[i >> 4];
            for (j = 0; j < 16; j++) {
                s32 k = i + j;
                u32 model = D_8015C008[k].model;

                if (model == 0) {
                    return;
                }
                if (k != 0) {
                    if (!(*(u32 *)(*(u32 *)(model + 0x18) & 0xFFFFFF) & 0xF0000000)) {
                        bits |= 3 << (j * 2);
                    } else if (!(D_8015C006[k].flags & 0xFFF)) {
                        bits &= ~(3 << (j * 2));
                    }
                }
            }
            saved[i >> 4] = bits;
        }
        D_8015C008[0].model = 0;
    }
}

/* Clears the area object table, or restores it from the saved copy. */
void func_8003B278(s32 restore) {
    extern u8 D_800B6230[];
    extern s32 D_800BD3B8[];
    void func_800176DC();
    s32 i;
    s32 none;

    if (restore == 0) {
        none = -1;
        for (i = 0x37F; i >= 0; i--) {
            D_800BD3B8[i] = none;
        }
    } else {
        func_800176DC(D_800B6230, D_800BD3B8, 0x70);
    }
}

/* Returns the saved 2-bit state of an object in the given area, or -1. */
s32 func_8003B2D4(s32 area, s32 id) {
    extern s8 D_80089F04[];
    extern u32 D_800BD3B8[][0x80];
    s32 bank;
    u32 *saved;
    u32 word;

    if (id >= 0) {
        bank = D_80089F04[area];
        if (bank >= 0) {
            saved = D_800BD3B8[bank];
            word = saved[id >> 4];
            switch ((word >> ((id & 0xF) * 2)) & 3) {
        case 0:
            return 0;
        case 1:
            return 1;
        case 2:
            return 2;
        case 3:
            return 3;
        default:
            return -1;
        }
        }
    }
    return -1;
}

/* Returns an object's saved state, treating objects without flags as state 0. */
s32 func_8003B360(s32 id) {
    typedef struct { u16 flags; u16 pad[5]; } Flags_8003B360;
    extern Flags_8003B360 D_8015C006[];
    typedef struct { u8 pad[0x50]; s8 area; } Game_8003B360;
    extern Game_8003B360 Game_work;
    extern s8 D_80089F04[];
    extern u32 D_800BD3B8[][0x80];
    s32 bank;
    u32 *saved;
    u32 word;

    if (id >= 0) {
        bank = D_80089F04[Game_work.area];
        if (bank >= 0) {
            if (D_8015C006[id].flags & 0xFFF) {
                saved = D_800BD3B8[bank];
            word = saved[id >> 4];
        switch ((word >> ((id & 0xF) * 2)) & 3) {
        case 0:
            return 0;
        case 1:
            return 1;
        case 2:
            return 2;
        case 3:
            return 3;
        default:
            return -1;
        }
            }
            goto none;
        }
    }
    return -1;
none:
    return 0;
}

/* Returns the saved 2-bit state of an object in the current area, or -1. */
s32 func_8003B420(s32 id) {
    typedef struct { u8 pad[0x50]; s8 area; } Game_8003B420;
    extern Game_8003B420 Game_work;
    extern s8 D_80089F04[];
    extern u32 D_800BD3B8[][0x80];
    s32 bank;
    u32 *saved;
    u32 word;

    if (id >= 0) {
        bank = D_80089F04[Game_work.area];
        if (bank >= 0) {
            saved = D_800BD3B8[bank];
            word = saved[id >> 4];
        switch ((word >> ((id & 0xF) * 2)) & 3) {
        case 0:
            return 0;
        case 1:
            return 1;
        case 2:
            return 2;
        case 3:
            return 3;
        default:
            return -1;
        }
        }
    }
    return -1;
}

/* Raises an object's saved 2-bit state by one, up to 3. */
s32 func_8003B4BC(s32 area, s32 id) {
    extern s8 D_80089F04[];
    extern u32 D_800BD3B8[][0x80];
    s32 bank;
    u32 *saved;
    u32 *cell;
    u32 word;
    s32 shift;
    s32 state;

    if (id >= 0) {
        bank = D_80089F04[area];
        if (bank >= 0) {
            saved = D_800BD3B8[bank];
            cell = (u32 *)((id >> 4) * 4 + (s32)saved);
            shift = (id & 0xF) * 2;
            word = *cell;
            state = (word >> shift) & 3;
            if (state != 3) {
                state++;
                *cell = (word & ~(3 << shift)) | (state << shift);
                return 1;
            }
            return 0;
        }
    }
    return -1;
}

/* Sets an object's saved 2-bit state. */
s32 func_8003B540(s32 area, s32 id, s32 value) {
    extern s8 D_80089F04[];
    extern u32 D_800BD3B8[][0x80];
    s32 bank;
    u32 *saved;
    s32 shift;

    if (id >= 0) {
        bank = D_80089F04[area];
        if (bank >= 0) {
            saved = D_800BD3B8[bank];
            saved[id >> 4] = (saved[id >> 4] & ~(3 << ((id & 0xF) * 2))) | (value << ((id & 0xF) * 2));
            return 1;
        }
    }
    return -1;
}

/* Spends the current area's remaining counts on its objects and records their states. */
void func_8003B5B4(void) {
    typedef struct {
        u8 pad0[0x28];
        u32 count28, count2C, count30, count34, points38, points3C;
        u8 pad40[0x10];
        s8 area;
        u8 pad51[0x13];
        u8 update64, update65, left66, left67;
    } Game_8003B5B4;
    typedef struct { u32 *model; u32 pad[2]; } Entry_8003B5B4;
    extern Game_8003B5B4 Game_work;
    extern Entry_8003B5B4 D_8015C008[];
    extern u32 D_80089F64;
    extern u32 D_80089F68;
    extern u32 D_80089F6C;
    extern u32 D_80089F70;
    extern u32 D_80089F74;
    extern u32 D_80089F78;
    void func_8003B8B0();
    void func_8003BA58();
    u32 i;
    u32 steps;
    u32 kind;
    s32 state;

    if (Game_work.area == 5 || Game_work.area == 6) {
        if (Game_work.area == 5 && Game_work.update64 != 0) {
            Game_work.update64 = 0;
            func_8003B8B0(&Game_work.count34, 200, D_80089F64, 5, 0x240);
            kind = D_80089F68;
            steps = Game_work.points38 / 150;
            for (i = 1; i < 0x800; i++) {
                if (D_8015C008[i].model == 0) {
                    break;
                }
                if ((*D_8015C008[i].model & 0xFFFF0000) == kind) {
                    state = 0;
                    switch (func_8003B360(i)) {
                    case 0:
                    default:
                        if (steps != 0) {
                            steps--;
                            state = 1;
                            Game_work.left66--;
                            Game_work.points38 -= 150;
                        }
                        break;
                    case 1:
                        state = 2;
                        break;
                    case 2:
                    case 3:
                        state = 3;
                        break;
                    }
                    func_8003B540(5, i, state);
                }
            }
        }
        if (Game_work.area == 6 && Game_work.update65 != 0) {
            Game_work.update65 = 0;
            func_8003BA58(&Game_work.count28, 500, D_80089F6C, 6);
            func_8003B8B0(&Game_work.count2C, 200, D_80089F70, 6, 0x23E);
            func_8003B8B0(&Game_work.count30, 250, D_80089F74, 6, 0x23F);
            kind = D_80089F78;
            steps = Game_work.points3C / 180;
            for (i = 1; i < 0x800; i++) {
                if (D_8015C008[i].model == 0) {
                    break;
                }
                if ((*D_8015C008[i].model & 0xFFFF0000) == kind) {
                    state = 0;
                    switch (func_8003B360(i)) {
                    case 0:
                    default:
                        if (steps != 0) {
                            steps--;
                            state = 1;
                            Game_work.left67--;
                            Game_work.points3C -= 180;
                        }
                        break;
                    case 1:
                        state = 2;
                        break;
                    case 2:
                    case 3:
                        state = 3;
                        break;
                    }
                    func_8003B540(6, i, state);
                }
            }
        }
    }
}

/* Grades every object of one kind by the remaining count and records it. */
void func_8003B8B0(u32 *remaining, u32 total, u32 kind, s32 area, s32 flag) {
    typedef struct { u32 *model; u32 pad[2]; } Entry_8003B8B0;
    extern Entry_8003B8B0 D_8015C008[];
    s32 func_8003B360();
    s32 func_8003B540();
    void Sce_flag_on();
    void Sce_flag_off();
    u32 level;
    u32 i;
    s32 first;

    if (*remaining == 0) {
        level = 0;
    } else if (*remaining <= total >> 1) {
        level = 1;
    } else if (*remaining < total) {
        level = 2;
    } else {
        level = 3;
    }
    i = 1;
    first = 1;
    for (; i < 0x800; i++) {
        if (D_8015C008[i].model == 0) {
            return;
        }
        if ((*D_8015C008[i].model & 0xFFFF0000) == kind) {
            if (first) {
                first = 0;
                switch (func_8003B360(i)) {
                case 0:
                default:
                    if (level != 0) {
                        level = 1;
                    }
                    break;
                case 1:
                    if (level >= 2) {
                        level = 2;
                    }
                    break;
                case 2:
                    if (level >= 3) {
                        level = 3;
                        *remaining -= total;
                        Sce_flag_on(flag + 6);
                    }
                    break;
                case 3:
                    return;
                }
            }
            func_8003B540(area, i, level);
        }
    }
    if (level < 3) {
        Sce_flag_on(flag);
    } else {
        Sce_flag_off(flag);
    }
}

/* Records the ids of the seven objects of one kind and grades them all by the remaining count. */
void func_8003BA58(u32 *remaining, u32 total, u32 kind) {
    extern u8 D_80097D74[][7];
    s32 func_8003B360();
    s32 func_8003B540();
    void Sce_flag_on();
    void Sce_flag_off();
    s32 ids[7];
    u32 level;
    u32 i;
    s32 first;
    u32 **entry;

    if (*remaining == 0) {
        level = 0;
    } else if (*remaining <= total >> 1) {
        level = 1;
    } else if (*remaining < total) {
        level = 2;
    } else {
        level = 3;
    }
    i = 1;
    first = 1;
    for (entry = (u32 **)0x8015C014; i < 0x800; i++, entry += 3) {
        if (*entry == 0) {
            break;
        }
        if ((**entry & 0xFFFF0000) == kind) {
            ids[(**entry >> 8) & 0xFF] = i;
            if (**entry == 0x40400 && first) {
                first = 0;
                switch (func_8003B360(i)) {
                case 0:
                default:
                    if (level != 0) {
                        level = 1;
                    }
                    break;
                case 1:
                    if (level >= 2) {
                        level = 2;
                    }
                    break;
                case 2:
                    if (level >= 3) {
                        level = 3;
                        *remaining -= total;
                        Sce_flag_on(0x243);
                    }
                    break;
                case 3:
                    return;
                }
            }
        }
    }
    for (i = 0; i < 7; i++) {
        func_8003B540(6, ids[i], D_80097D74[level][i]);
    }
    if (level < 3) {
        Sce_flag_on(0x23D);
    } else {
        Sce_flag_off(0x23D);
    }
}

/* Updates the per-area collection counters. */
void func_8003BC44(void) {
    typedef struct {
        u8 pad0[0x28];
        u32 count28, count2C, count30, count34;
        u8 pad38[0x18];
        s8 area;
        u8 pad51[0x15];
        u8 left66, left67;
    } Game_8003BC44;
    extern Game_8003BC44 Game_work;
    extern u32 D_80089F7C;
    extern u32 D_80089F80;
    extern u32 D_80089F84;
    extern u32 D_80089F88;
    extern u32 D_80089F8C;
    extern u32 D_80089F90;
    void func_8003BD0C();
    void func_8003BDC0();

    if (Game_work.area == 5 || Game_work.area == 6) {
        if (Game_work.area == 5) {
            func_8003BD0C(&Game_work.count34, D_80089F7C);
            func_8003BDC0(&Game_work.left66, D_80089F80, 0x8FFF0000);
        }
        if (Game_work.area == 6) {
            func_8003BD0C(&Game_work.count28, D_80089F84);
            func_8003BD0C(&Game_work.count2C, D_80089F88);
            func_8003BD0C(&Game_work.count30, D_80089F8C);
            func_8003BDC0(&Game_work.left67, D_80089F90, 0x8FFF0000);
        }
    }
}

/* Clears the counter when an unflagged object of this kind is already recorded. */
void func_8003BD0C(u32 *remaining, u32 kind) {
    s32 func_8003B420();
    u8 *entry;
    u32 mask;
    u32 i;

    i = 1;
    mask = 0xFFFF0000;
    for (entry = (u8 *)0x8015C012; i < 0x800; i++, entry += 0xC) {
        if (*(u32 **)(entry + 2) == 0) {
            break;
        }
        if ((**(u32 **)(entry + 2) & mask) == kind) {
            if (*(s16 *)entry == 0) {
                if (func_8003B420(i) > 0) {
                    *remaining = 0;
                    break;
                }
            }
        }
    }
}

/* Counts the unflagged objects of either of two kinds. */
void func_8003BDC0(u8 *count, u32 kind, u32 other) {
    u8 *entry;
    u32 mask;
    u32 found;
    u32 i;

    *count = 0;
    i = 1;
    mask = 0xFFFF0000;
    for (entry = (u8 *)0x8015C012; i < 0x800; i++, entry += 0xC) {
        if (*(u32 **)(entry + 2) == 0) {
            break;
        }
        found = **(u32 **)(entry + 2) & mask;
        if (found == kind || found == other) {
            if (*(s16 *)entry == 0) {
                (*count)++;
            }
        }
    }
}


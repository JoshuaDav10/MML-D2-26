#include "common.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
/* Closes one screen effect slot, or all of them when the id is negative. */
void Game_logo_kill(s32 id)
{
    typedef struct { s8 active; s8 locked; s8 type; u8 pad3; s8 sound; s8 layer; u8 pad6[2]; s32 data; } Logo_80063F28;
    extern Logo_80063F28 D_800C3528[];
    void Obj_work_flag_change();
    void func_80063EF0();
    Logo_80063F28 *slot;
    s32 i;

    if (id < 0) {
        slot = D_800C3528;
        for (i = 0; i < 4; i++, slot++) {
            i |= slot->locked;
        }
        if (i != 0) {
            Obj_work_flag_change(0x3FF, 2);
        }
        func_80063EF0();
    } else {
        slot = &D_800C3528[id];
        slot->active = 0;
        if (slot->locked != 0) {
            Obj_work_flag_change(0x3FF, 2);
        }
    }
}

/* Opens a screen effect slot from the effect table. */
void func_80063FC0(s32 id, s32 request)
{
    typedef struct { s8 active; s8 locked; s8 type; u8 pad3; s8 sound; s8 layer; u8 pad6[2]; s32 data; } Logo_80063FC0;
    typedef struct { u16 type; u16 sound; s32 data; } Def_80063FC0;
    extern Logo_80063FC0 D_800C3528[];
    extern Def_80063FC0 D_8008ECDC[];
    void Obj_work_flag_change();
    Logo_80063FC0 *slot = &D_800C3528[id];
    s32 n;

    n = request & 0xFF;
    slot->active = 1;
    slot->layer = request >> 16;
    slot->sound = D_8008ECDC[n].sound;
    slot->type = D_8008ECDC[n].type;
    slot->data = D_8008ECDC[n].data;
    if (request >= 0) {
        slot->locked = 1;
        Obj_work_flag_change(0x3FF, 1);
    } else {
        slot->locked = 0;
    }
}

/* Runs the handler of every open screen effect slot. */
void func_80064060(void)
{
    typedef struct { s8 active; s8 locked; s8 type; u8 pad3; s8 sound; s8 layer; u8 pad6[2]; s32 data; } Logo_80064060;
    extern Logo_80064060 D_800C3528[];
    extern void (*D_8008DD64[])();
    extern s32 D_80098824[];
    Logo_80064060 *slot;
    s32 i;

    if (D_80098824[0] == 0) {
        slot = D_800C3528;
        for (i = 0; i < 4; i++, slot++) {
            if (slot->active != 0) {
                D_8008DD64[slot->type](slot);
            }
        }
    }
}

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80063F28", func_800640F0);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80063F28", func_8006430C);
/* Points the message tables at the set for the current game mode. */
void func_8006471C(void)
{
    extern u8 Game_work[];
    extern s32 D_8008EDC4[], D_8008EF64[], D_8008EFC4[], D_8008F048[], D_8008F060[], D_8008F200[], D_8008F260[], D_8008F2E4[];
    extern s32 *D_80098844, *D_8009884C, *D_80098928, *D_8009892C;

    if ((s8)Game_work[0x5B] == 2) {
        D_80098844 = D_8008F060;
        D_8009884C = D_8008F200;
        D_80098928 = D_8008F260;
        D_8009892C = D_8008F2E4;
    } else {
        D_80098844 = D_8008EDC4;
        D_8009884C = D_8008EF64;
        D_80098928 = D_8008EFC4;
        D_8009892C = D_8008F048;
    }
}

M2C_UNK EnableEvent(s32);
s32 OpenEvent(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK _bu_init();
M2C_UNK func_8007FC88(M2C_UNK);
M2C_UNK func_8007FCE0();
M2C_UNK func_8007FF70();
M2C_UNK func_8007FF80();
extern s32 D_80098708;
extern s32 D_8009870C;
extern s32 D_80098710;
extern s32 D_80098714;
extern s32 D_80098718;
extern s32 D_8009871C;
extern s32 D_80098720;
extern s32 D_80098724;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8006479C(void) {
    func_8007FF70();
    D_80098708 = OpenEvent(0xF4000001, 4, 0x2000, 0);
    D_8009870C = OpenEvent(0xF4000001, 0x8000, 0x2000, 0);
    D_80098710 = OpenEvent(0xF4000001, 0x100, 0x2000, 0);
    D_80098714 = OpenEvent(0xF4000001, 0x2000, 0x2000, 0);
    D_80098718 = OpenEvent(0xF0000011, 4, 0x2000, 0);
    D_8009871C = OpenEvent(0xF0000011, 0x8000, 0x2000, 0);
    D_80098720 = OpenEvent(0xF0000011, 0x100, 0x2000, 0);
    D_80098724 = OpenEvent(0xF0000011, 0x2000, 0x2000, 0);
    func_8007FF80();
    EnableEvent(D_80098708);
    EnableEvent(D_8009870C);
    EnableEvent(D_80098710);
    EnableEvent(D_80098714);
    EnableEvent(D_80098718);
    EnableEvent(D_8009871C);
    EnableEvent(D_80098720);
    EnableEvent(D_80098724);
    func_8007FC88(1);
    func_8007FCE0();
    _bu_init();
}

/* Waits for one of the four memory card events and says which came. */
s32 func_8006491C(void)
{
    extern s32 D_80098708, D_80098710, D_80098714, D_8009870C;

    for (;;) {
        if (TestEvent(D_80098708) != 0) {
            return 0;
        }
        if (TestEvent(D_80098710) != 0) {
            return 1;
        }
        if (TestEvent(D_80098714) != 0) {
            return 2;
        }
        if (TestEvent(D_8009870C) != 0) {
            return 3;
        }
    }
}

/* Waits for one of the four memory card events and says which came. */
s32 func_80064984(void)
{
    extern s32 D_80098718, D_80098720, D_8009871C, D_80098724;

    for (;;) {
        if (TestEvent(D_80098718) != 0) {
            return 0;
        }
        if (TestEvent(D_80098720) != 0) {
            return 1;
        }
        if (TestEvent(D_8009871C) != 0) {
            return 2;
        }
        if (TestEvent(D_80098724) != 0) {
            return 3;
        }
    }
}

M2C_UNK TestEvent(s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_800649EC(void) {
    TestEvent(D_80098708);
    TestEvent(D_80098710);
    TestEvent(D_8009870C);
    TestEvent(D_80098714);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80064A34(void) {
    TestEvent(D_80098718);
    TestEvent(D_80098720);
    TestEvent(D_8009871C);
    TestEvent(D_80098724);
}

/* Checks the memory card in a port and loads its directory; returns a status code. */
s32 func_80064A7C(s32 port)
{
    void VSync();
    s32 _card_clear();
    void _card_load();
    s32 func_80064984();
    s32 result;
    s32 chan;

    VSync(0);
retry:
    chan = port << 4;
    func_800649EC();
    _card_info(chan);
    result = func_8006491C();
    if (result == 3) {
        return 3;
    }
    if (result == 1) {
        return 1;
    }
    if (result == 2) {
        func_80064A34();
        if (_card_clear(chan) != 1) {
            goto retry;
        }
        if (func_80064984() != 0) {
            return 3;
        }
    }
    func_800649EC();
    _card_load(port << 4);
    VSync(0x48);
    result = func_8006491C();
    if (result == 2) {
        return 4;
    }
    return result ? 3 : 0;
}

M2C_UNK _card_info(s32);
s32 func_8006491C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_80064B60(s32 arg0) {
    s32 temp_v0;
    s32 var_v0;

    _card_info(arg0 * 0x10);
    temp_v0 = func_8006491C();
    if (temp_v0 == 1) {
        return 0;
    }
    if ((temp_v0 == 2) || (var_v0 = -1, (temp_v0 == 0))) {
        var_v0 = 1;
    }
    return var_v0;
}

/* Asks the memory card in a port for its state. */
s32 func_80064BB4(s32 port)
{
    s32 event;

    _card_info(port << 4);
    event = func_8006491C();
    if (event == 1) {
        return 0;
    }
    if (event == 0) {
        return 1;
    }
    if (event == 2) {
        return 2;
    }
    return -1;
}

/* Returns the number of free blocks on the memory card in a port. */
u32 func_80064C08(s32 port)
{
    typedef struct { char name[20]; s32 attr; s32 size; s32 next; s32 head; char system[4]; } Dir_80064C08;
    typedef struct { s32 word[6]; } Path_80064C08;
    extern s32 D_8009808C[2], D_80098094[2];
    Dir_80064C08 *firstfile();
    Dir_80064C08 *nextfile();
    Dir_80064C08 dir;
    Path_80064C08 path;
    s32 left = 0x1E000;

    if (port == 0) {
        __builtin_memcpy(&path, D_8009808C, 7);
    } else {
        __builtin_memcpy(&path, D_80098094, 7);
    }
    if (firstfile(&path, &dir) == &dir) {
        left -= dir.size;
        for (;;) {
            if (nextfile(&dir) != &dir) {
                break;
            }
            left -= dir.size;
        }
    }
    return (u32)left >> 13;
}

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80063F28", func_80064CB8);
/* Writes a save file to the memory card, creating it when it does not exist. */
s32 func_80064D74(s32 port, char *name, void *buf, s32 size)
{
    extern char *D_8008FA5C[];
    s32 func_80064A7C();
    u32 func_80064C08();
    void strcpy();
    void strcat();
    s32 open();
    s32 close();
    s32 write();
    char path[32];
    s32 status;
    u32 blocks;
    u32 space;
    s32 fd;

    status = func_80064A7C(port);
    if (status != 0) {
        return status;
    }
    blocks = (u32)(size + 0x1FFF) >> 13;
    space = func_80064C08(port);
    strcpy(path, D_8008FA5C[port]);
    strcat(path, name);
    fd = open(path, 2);
    if (fd == -1) {
        fd = open(path, (blocks << 16) | 0x200);
        if (fd == -1) {
            if (space < blocks) {
                return 2;
            }
            return -1;
        }
        if (close(fd) == -1) {
            return -1;
        }
        fd = open(path, 2);
        if (fd == -1) {
            return -1;
        }
    }
    if (write(fd, buf, size) == -1) {
        return -1;
    }
    close(fd);
    return 0;
}

/* Reads a save file from the memory card. */
s32 func_80064EA4(s32 port, char *name, void *buf, s32 size)
{
    extern char *D_8008FA5C[];
    s32 func_80064A7C();
    u32 func_80064C08();
    void strcpy();
    void strcat();
    s32 open();
    s32 close();
    s32 read();
    char path[32];
    s32 status;
    u32 blocks;
    u32 space;
    s32 fd;

    status = func_80064A7C(port);
    if (status != 0) {
        return status;
    }
    blocks = (u32)(size + 0x1FFF) >> 13;
    space = func_80064C08(port);
    strcpy(path, D_8008FA5C[port]);
    strcat(path, name);
    fd = open(path, 1);
    if (fd == -1) {
        if (space < blocks) {
            return 2;
        }
        return -1;
    }
    if (read(fd, buf, size) == -1) {
        return 3;
    }
    close(fd);
    return 0;
}

/* Formats the memory card in a port; returns -1 on failure. */
s32 func_80064F8C(s32 port)
{
    extern char *D_8008FA5C[];
    void format();

    if (func_80064A7C(port) == 1) {
        return -1;
    }
    format(D_8008FA5C[port]);
    return func_80064A7C(port) == 1 ? -1 : 0;
}

/* Writes a test sector to the memory card and reports whether it worked. */
s32 func_80064FF0(s32 port)
{
    extern u8 D_8009AB30[];
    void _new_card();
    void _card_write();
    extern u8 D_8009AB31;

    D_8009AB31 = 0xFF;
    D_8009AB30[0] = 0xFF;
    func_80064A34();
    _new_card();
    if (port == 0) {
        _card_write(0, 0, D_8009AB30);
    } else {
        _card_write(0x10, 0, D_8009AB30);
    }
    return func_80064984() == 0;
}

/* Packs the current game and player state into the save buffer. */
void func_80065064(void)
{
    typedef struct { u16 x, y, z, w; } Vec_80065064;
    typedef struct { u8 pad0[0xc]; s32 time; s32 x10; s32 x14; u16 x18; u16 x1A; s32 x1C; s32 x20; s32 x24; s32 x28; s32 x2C; s32 x30; s32 x34; s32 x38; s32 x3C; u16 x40; u16 x42; u16 x44; u16 x46; u16 x48; u16 x4A; s32 x4C; u8 x50; u8 x51; u8 x52; u8 x53; u8 x54; u8 x55; u8 x56; u8 pad57[0x1]; u8 x58; u8 x59; u8 x5A; u8 x5B; u8 pad5C[0x4]; u16 x60; u16 x62; s32 x64; u8 pad68[0x10]; u8 x78; u8 x79; u8 x7A; u8 x7B; u8 x7C; u8 x7D; u8 pad7E[0x6]; u8 x84; } Game_80065064;
    typedef struct { u8 pad0[0x101]; u8 x101[0x8]; u8 pad109[0x1f]; s32 x10; s32 x14; u16 x18; u16 x1A; u8 pad134[0x4c]; s32 time; s32 x1C; s32 x20; s32 x24; s32 x4C; u8 x50; u8 x51; u8 x52; u8 x53; u8 x54; u8 x55; u8 x56; u8 pad19B[0x1]; u8 x58; u8 x59; u8 x5A; u8 x5B; u8 flag; u8 pad1A1[0x1f]; Vec_80065064 pos; u16 p56; u8 pad1CA[0x2]; u16 p6E; u16 pB0; u16 x60; u16 x62; u8 p16A; u8 p16B; u8 p16C; u8 pad1D7[0x1]; u8 p170; u8 p171; u8 p172; u8 p173; u8 p44C; u8 pad1DD[0x1]; u8 p44E; u8 p44F; s32 x64; u8 pad1E4[0x1c]; u8 x7C; u8 x7D; u8 pad202[0x2]; u8 x78; u8 x79; u8 x7A; u8 x7B; s32 p450; u8 list1[0x20]; u8 list8[0x154]; u8 flags[0x100]; u8 big[0xe00]; u8 mid[0xa00]; u8 list4[0x80]; s32 x28; s32 x2C; s32 x30; s32 x34; s32 x38; s32 x3C; u16 x40; u16 x42; u16 x44; u16 x46; u16 x48; u16 x4A; u8 pad1D24[0x1c]; u8 tail[0x4]; } Save_80065064;
    typedef struct { u8 pad0[0x14]; Vec_80065064 pos; u8 pad1C[0x3a]; u16 p56; u8 pad58[0x16]; u16 p6E; u8 pad70[0x40]; u16 pB0; u8 padB2[0xb8]; u8 p16A; u8 p16B; u8 p16C; u8 pad16D[0x3]; u8 p170; u8 p171; u8 p172; u8 p173; u8 pad174[0x2d8]; u8 p44C; u8 pad44D[0x1]; u8 p44E; u8 p44F; s32 p450; u8 list1[0x20]; u8 list4[0x80]; u8 list8[0x40]; } Pl_80065064;
    extern u8 Game_work[];
    extern u8 Player_work[];
    extern u8 Sce_flag[];
    extern u8 D_800B5DB0[];
    extern u8 D_800B5EB0;
    extern u8 D_800BD3B8[];
    extern u8 D_800BC9B8[];
    extern u8 D_8008FA64[];
    extern u8 D_80097FD4[];
    void func_80067D10();
    void func_80064CB8();
    void func_8003B140();
    void func_800176DC();
    void func_800176A4();
    Pl_80065064 *player = (Pl_80065064 *)Player_work;
    Game_80065064 *game = (Game_80065064 *)Game_work;
    Save_80065064 *save;
    s8 i;

    func_80067D10();
    save = (Save_80065064 *)D_800B5DB0;
    func_80064CB8(save, D_8008FA64);
    D_800B5EB0 = ((Game_80065064 *)Game_work)->x50;
    for (i = 0; i < 8; i++) {
        save->x101[i] = D_80097FD4[i];
    }
    func_8003B140();
    save->x10 = game->x10;
    save->x14 = game->x14;
    save->x18 = game->x18;
    save->x1A = game->x1A;
    save->time = game->time;
    save->x1C = game->x1C;
    save->x20 = game->x20;
    save->x24 = game->x24;
    save->x28 = game->x28;
    save->x2C = game->x2C;
    save->x30 = game->x30;
    save->x34 = game->x34;
    save->x38 = game->x38;
    save->x3C = game->x3C;
    save->x40 = game->x40;
    save->x42 = game->x42;
    save->x44 = game->x44;
    save->x46 = game->x46;
    save->x48 = game->x48;
    save->x4A = game->x4A;
    save->x4C = game->x4C;
    save->x50 = game->x50;
    save->x51 = game->x51;
    save->x52 = game->x52;
    save->x53 = game->x53;
    save->x60 = game->x60;
    save->x78 = game->x78;
    save->x79 = game->x79;
    save->x7A = game->x7A;
    save->x7B = game->x7B;
    save->x7C = game->x7C;
    save->x7D = game->x7D;
    save->x62 = game->x62;
    save->x64 = game->x64;
    save->x54 = game->x54;
    save->x55 = game->x55;
    save->x56 = game->x56;
    save->x58 = game->x58;
    save->x59 = game->x59;
    save->x5A = game->x5A;
    save->x5B = game->x5B;
    save->pos = player->pos;
    save->p56 = player->p56;
    save->p6E = player->p6E;
    save->pB0 = player->pB0;
    save->p16A = player->p16A;
    save->p16B = player->p16B;
    save->p16C = player->p16C;
    save->p170 = player->p170;
    save->p171 = player->p171;
    save->p172 = player->p172;
    save->p173 = player->p173;
    save->p44C = player->p44C;
    save->p44E = player->p44E;
    save->p44F = player->p44F;
    save->p450 = player->p450;
    func_800176DC(player->list1, save->list1, 1);
    func_800176DC(player->list4, save->list4, 4);
    func_800176DC(player->list8, save->list8, 8);
    func_800176DC(Sce_flag, save->flags, 8);
    func_800176DC(D_800BD3B8, save->big, 0x70);
    func_800176DC(D_800BC9B8, save->mid, 0x50);
    func_800176A4(&game->x84, save->tail, 0xF);
}

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80063F28", func_80065384);
/* Restores the game state from the loaded save buffer. */
void func_80065AA8(void)
{
    typedef struct { u16 x, y, z, w; } Vec_80065AA8;
    typedef struct { s8 b[8]; } Block_80065AA8;
    typedef struct { u8 pad0[0xc]; s32 time; s32 x10; s32 x14; u16 x18; u16 x1A; s32 x1C; s32 x20; s32 x24; s32 x28; s32 x2C; s32 x30; s32 x34; s32 x38; s32 x3C; u16 x40; u16 x42; u16 x44; u16 x46; u16 x48; u16 x4A; s32 x4C; u8 x50; u8 x51; u8 x52; u8 x53; u8 x54; u8 x55; u8 x56; u8 pad57[0x1]; u8 x58; u8 x59; u8 x5A; u8 x5B; u8 pad5C[0x4]; u16 x60; u16 x62; s32 x64; u8 pad68[0x10]; u8 x78; u8 x79; u8 x7A; u8 x7B; u8 x7C; u8 x7D; u8 pad7E[0x6]; u8 x84; } Game_80065AA8;
    typedef struct { u8 pad0[0x101]; u8 x101[0x8]; u8 pad109[0x1f]; s32 x10; s32 x14; u16 x18; u16 x1A; u8 pad134[0x4c]; s32 time; s32 x1C; s32 x20; s32 x24; s32 x4C; u8 x50; u8 x51; u8 x52; u8 x53; u8 x54; u8 x55; u8 x56; u8 pad19B[0x1]; u8 x58; u8 x59; u8 x5A; u8 x5B; u8 flag; u8 pad1A1[0x1f]; Vec_80065AA8 pos; u16 p56; u8 pad1CA[0x2]; u16 p6E; u16 pB0; u16 x60; u16 x62; u8 p16A; u8 p16B; u8 p16C; u8 pad1D7[0x1]; u8 p170; u8 p171; u8 p172; u8 p173; u8 p44C; u8 pad1DD[0x1]; u8 p44E; u8 p44F; s32 x64; u8 pad1E4[0x1c]; u8 x7C; u8 x7D; u8 pad202[0x2]; u8 x78; u8 x79; u8 x7A; u8 x7B; s32 p450; u8 list1[0x20]; u8 list8[0x154]; u8 flags[0x100]; u8 big[0xe00]; u8 mid[0xa00]; u8 list4[0x80]; s32 x28; s32 x2C; s32 x30; s32 x34; s32 x38; s32 x3C; u16 x40; u16 x42; u16 x44; u16 x46; u16 x48; u16 x4A; u8 pad1D24[0x1c]; u8 tail[0x4]; } Save_80065AA8;
    extern u8 Game_work[];
    extern u8 D_800B5DB0[];
    extern Block_80065AA8 D_800B5F70;
    extern Block_80065AA8 D_800C3560;
    extern u16 D_800B5F78;
    extern u16 D_800C356A;
    extern s8 D_800C356D;
    extern u8 D_800C356E;
    extern u8 D_800C356F;
    extern u8 D_800C3570;

    ((Game_80065AA8 *)Game_work)->x10 = ((Save_80065AA8 *)D_800B5DB0)->x10;
    ((Game_80065AA8 *)Game_work)->x14 = ((Save_80065AA8 *)D_800B5DB0)->x14;
    ((Game_80065AA8 *)Game_work)->x18 = ((Save_80065AA8 *)D_800B5DB0)->x18;
    ((Game_80065AA8 *)Game_work)->x1A = ((Save_80065AA8 *)D_800B5DB0)->x1A;
    ((Game_80065AA8 *)Game_work)->time = ((Save_80065AA8 *)D_800B5DB0)->time;
    ((Game_80065AA8 *)Game_work)->x1C = ((Save_80065AA8 *)D_800B5DB0)->x1C;
    ((Game_80065AA8 *)Game_work)->x20 = ((Save_80065AA8 *)D_800B5DB0)->x20;
    ((Game_80065AA8 *)Game_work)->x24 = ((Save_80065AA8 *)D_800B5DB0)->x24;
    ((Game_80065AA8 *)Game_work)->x28 = ((Save_80065AA8 *)D_800B5DB0)->x28;
    ((Game_80065AA8 *)Game_work)->x2C = ((Save_80065AA8 *)D_800B5DB0)->x2C;
    ((Game_80065AA8 *)Game_work)->x30 = ((Save_80065AA8 *)D_800B5DB0)->x30;
    ((Game_80065AA8 *)Game_work)->x34 = ((Save_80065AA8 *)D_800B5DB0)->x34;
    ((Game_80065AA8 *)Game_work)->x38 = ((Save_80065AA8 *)D_800B5DB0)->x38;
    ((Game_80065AA8 *)Game_work)->x3C = ((Save_80065AA8 *)D_800B5DB0)->x3C;
    ((Game_80065AA8 *)Game_work)->x40 = ((Save_80065AA8 *)D_800B5DB0)->x40;
    ((Game_80065AA8 *)Game_work)->x42 = ((Save_80065AA8 *)D_800B5DB0)->x42;
    ((Game_80065AA8 *)Game_work)->x44 = ((Save_80065AA8 *)D_800B5DB0)->x44;
    ((Game_80065AA8 *)Game_work)->x46 = ((Save_80065AA8 *)D_800B5DB0)->x46;
    ((Game_80065AA8 *)Game_work)->x48 = ((Save_80065AA8 *)D_800B5DB0)->x48;
    ((Game_80065AA8 *)Game_work)->x4A = ((Save_80065AA8 *)D_800B5DB0)->x4A;
    ((Game_80065AA8 *)Game_work)->x4C = ((Save_80065AA8 *)D_800B5DB0)->x4C;
    ((Game_80065AA8 *)Game_work)->x50 = D_800C356E = ((Save_80065AA8 *)D_800B5DB0)->x50;
    ((Game_80065AA8 *)Game_work)->x51 = D_800C356F = ((Save_80065AA8 *)D_800B5DB0)->x51;
    ((Game_80065AA8 *)Game_work)->x52 = ((Save_80065AA8 *)D_800B5DB0)->x52;
    ((Game_80065AA8 *)Game_work)->x53 = ((Save_80065AA8 *)D_800B5DB0)->x53;
    ((Game_80065AA8 *)Game_work)->x60 = ((Save_80065AA8 *)D_800B5DB0)->x60;
    ((Game_80065AA8 *)Game_work)->x78 = ((Save_80065AA8 *)D_800B5DB0)->x78;
    ((Game_80065AA8 *)Game_work)->x79 = ((Save_80065AA8 *)D_800B5DB0)->x79;
    ((Game_80065AA8 *)Game_work)->x7A = ((Save_80065AA8 *)D_800B5DB0)->x7A;
    ((Game_80065AA8 *)Game_work)->x7B = ((Save_80065AA8 *)D_800B5DB0)->x7B;
    ((Game_80065AA8 *)Game_work)->x7C = ((Save_80065AA8 *)D_800B5DB0)->x7C;
    ((Game_80065AA8 *)Game_work)->x7D = ((Save_80065AA8 *)D_800B5DB0)->x7D;
    ((Game_80065AA8 *)Game_work)->x62 = ((Save_80065AA8 *)D_800B5DB0)->x62;
    ((Game_80065AA8 *)Game_work)->x64 = ((Save_80065AA8 *)D_800B5DB0)->x64;
    *(u16 *)&((Game_80065AA8 *)Game_work)->x64 = 0;
    if (((u8 *)Game_work)[0x66] >= 0x18) {
        ((u8 *)Game_work)[0x66] = 0;
    }
    if (((u8 *)Game_work)[0x67] >= 6) {
        ((u8 *)Game_work)[0x67] = 0;
    }
    D_800C3560 = D_800B5F70;
    D_800C3570 = 2;
    D_800C356D = 0;
    ((Game_80065AA8 *)Game_work)->x54 = ((Save_80065AA8 *)D_800B5DB0)->x54;
    ((Game_80065AA8 *)Game_work)->x55 = ((Save_80065AA8 *)D_800B5DB0)->x55;
    ((Game_80065AA8 *)Game_work)->x56 = ((Save_80065AA8 *)D_800B5DB0)->x56;
    ((Game_80065AA8 *)Game_work)->x58 = ((Save_80065AA8 *)D_800B5DB0)->x58;
    ((Game_80065AA8 *)Game_work)->x59 = ((Save_80065AA8 *)D_800B5DB0)->x59;
    ((Game_80065AA8 *)Game_work)->x5A = ((Save_80065AA8 *)D_800B5DB0)->x5A;
    ((Game_80065AA8 *)Game_work)->x5B = ((Save_80065AA8 *)D_800B5DB0)->x5B;
    D_800C356A = D_800B5F78;
}

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code80063F28", func_80065E08);
/* Resets the game state for a new game. */
void func_800664BC(void)
{
    typedef struct { u8 pad0[0xC]; s32 time; u8 pad10[0xC]; s32 x1C, x20, x24, x28, x2C, x30, x34, x38, x3C; u16 x40, x42, x44, x46, x48, x4A; s32 x4C; u16 x50; u8 pad52[8]; u8 x5A; u8 pad5B[5]; u16 x60, x62; s32 x64; u8 pad68[0x10]; s8 x78, x79, x7A, x7B, x7C, x7D; u8 pad7E[4]; s8 x82; } Game_800664BC;
    typedef struct { u8 pad0[0x15]; u8 x15; } Sys_800664BC;
    extern Game_800664BC Game_work;
    extern Sys_800664BC D_800C3558;
    extern u8 D_800C3570;
    s32 options;
    Sys_800664BC *sys;

    Game_work.x60 = 0x80;
    Game_work.x79 = -1;
    Game_work.x7A = -1;
    Game_work.x5A = 1;
    options = Game_work.x82;
    sys = &D_800C3558;
    Game_work.time = 0;
    Game_work.x1C = 0;
    Game_work.x20 = 0;
    Game_work.x24 = 0;
    Game_work.x28 = 0;
    Game_work.x2C = 0;
    Game_work.x30 = 0;
    Game_work.x34 = 0;
    Game_work.x38 = 0;
    Game_work.x3C = 0;
    Game_work.x40 = 0;
    Game_work.x42 = 0;
    Game_work.x44 = 0;
    Game_work.x46 = 0;
    Game_work.x48 = 0;
    Game_work.x4A = 0;
    Game_work.x4C = 0;
    Game_work.x78 = 0;
    Game_work.x7B = 0;
    Game_work.x7C = 0;
    Game_work.x7D = 0;
    Game_work.x62 = 0;
    Game_work.x64 = 0;
    if (!(options & 0x80) && Game_work.x50 != 0) {
        D_800C3570 = 2;
    } else {
        D_800C3570 = 0xFF;
    }
    sys->x15 = 1;
}


#include "common.h"
#include "rock_neo/player_work.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
/* Closes screen sprite slot `id`; a negative id closes all four and sends the objects' work flag 2.
   The loop ORs each slot's `locked` into its own counter, so after it the test is always true:
   probably meant as a separate "any slot locked" flag. */
void Game_logo_kill(s32 id)
{
    typedef struct { s8 active; s8 locked; s8 type; u8 pad3; s8 page; s8 layer; u8 pad6[2]; s32 data; } Logo_80063F28;
    extern Logo_80063F28 Game_logo_work[];
    void Obj_work_flag_change();
    void Game_logo_init();
    Logo_80063F28 *slot;
    s32 i;

    if (id < 0) {
        slot = Game_logo_work;
        for (i = 0; i < 4; i++, slot++) {
            i |= slot->locked;
        }
        if (i != 0) {
            Obj_work_flag_change(0x3FF, 2);
        }
        Game_logo_init();
    } else {
        slot = &Game_logo_work[id];
        slot->active = 0;
        if (slot->locked != 0) {
            Obj_work_flag_change(0x3FF, 2);
        }
    }
}

/* Opens screen sprite slot `id` with a row of the definition table. `request`: bits 0-7 the row,
   bits 16-23 the drawing layer; unless bit 31 is set the slot also sends the objects' work flag 1. */
void Game_logo_open(s32 id, s32 request)
{
    typedef struct { s8 active; s8 locked; s8 type; u8 pad3; s8 page; s8 layer; u8 pad6[2]; s32 data; } Logo_80063FC0;
    typedef struct { u16 type; u16 page; s32 data; } Def_80063FC0;
    extern Logo_80063FC0 Game_logo_work[];
    extern Def_80063FC0 Game_logo_def_tbl[];
    void Obj_work_flag_change();
    Logo_80063FC0 *slot = &Game_logo_work[id];
    s32 number;

    number = request & 0xFF;
    slot->active = 1;
    slot->layer = request >> 16;
    slot->page = Game_logo_def_tbl[number].page;
    slot->type = Game_logo_def_tbl[number].type;
    slot->data = Game_logo_def_tbl[number].data;
    if (request >= 0) {
        slot->locked = 1;
        Obj_work_flag_change(0x3FF, 1);
    } else {
        slot->locked = 0;
    }
}

/* Draws every open screen sprite slot through the routine for its type (0 plain list, 1 icon list);
   does nothing while Screen_freeze_flag is set. */
void Game_logo_run(void)
{
    typedef struct { s8 active; s8 locked; s8 type; u8 pad3; s8 page; s8 layer; u8 pad6[2]; s32 data; } Logo_80064060;
    extern Logo_80064060 Game_logo_work[];
    extern void (*Game_logo_type_tbl[])();
    extern s32 Screen_freeze_flag[];
    Logo_80064060 *slot;
    s32 i;

    if (Screen_freeze_flag[0] == 0) {
        slot = Game_logo_work;
        for (i = 0; i < 4; i++, slot++) {
            if (slot->active != 0) {
                Game_logo_type_tbl[slot->type](slot);
            }
        }
    }
}

/* Draws a slot's list of sprites into its layer. The high byte of a part's flags: 1 blinks fast,
   2 blinks by play time, 3 stretches the part by the player's s16 at 0xB0 (maximum life) above 0x50. */
void Game_logo_list_draw(void *arg)
{
    typedef struct { u32 addr : 24; u32 len : 8; } Tag_800640F0;
    typedef struct { s8 active; s8 locked; s8 type; u8 pad3; s8 page; s8 layer; u8 pad6[2]; u8 *data; } Slot_800640F0;
    typedef struct { u16 flags; u16 pad2; u32 xy; u32 uv; u32 wh; } Part_800640F0;
    typedef struct { u32 tag; u32 color; u32 xy; u8 u, v; u16 clut; u16 w, h; } Sprt_800640F0;
    typedef struct { u32 tag; u32 mode; u32 pad; u32 pad2[2]; } Mode_800640F0;
    extern u8 *Draw_buf_now;
    extern u8 Game_work[];
    extern u8 Player_work[];
    Slot_800640F0 *slot = arg;
    Part_800640F0 *part = (Part_800640F0 *)slot->data;
    Sprt_800640F0 *prim = *(Sprt_800640F0 **)0x1F800070;
    Mode_800640F0 *first;
    s32 page;

    first = (Mode_800640F0 *)prim;
    prim->tag = 0x02000000;
    page = slot->page;
    ((Tag_800640F0 *)prim)->addr = (u32)((Mode_800640F0 *)prim + 1);
    first->mode = page | 0xE1000000;
    first->pad = 0;
    prim = (Sprt_800640F0 *)((Mode_800640F0 *)prim + 1);
    do {
        prim->tag = ((u32)(prim + 1) & 0xFFFFFF) | 0x04000000;
        prim->color = 0x64808080;
        prim->xy = part->xy;
        *(u32 *)&prim->u = part->uv;
        *(u32 *)&prim->w = part->wh;
        switch ((s16)part->flags >> 8) {
        case 1:
            if (*(u16 *)0x1F800002 & 0x10) {
                goto skip;
            }
            break;
        case 2:
            if ((*(u32 *)&Game_work[0xC] / 15) % 60 & 1) {
                goto skip;
            }
            break;
        case 3: {
            s32 life = ((PLAYER_WORK *)&Player_work)->life_max;

            /* one variable: first the life shown, then how far the gauge grows */
            if (life > 0x50) {
                life = ((life - 0x41) >> 4) * 5;
                prim->u -= life;
                prim->w += life;
            }
            break;
        }
        }
        prim++;
    skip:
        part++;
    } while ((s16)part->flags >= 0);
    ((Tag_800640F0 *)(prim - 1))->addr = ((Tag_800640F0 *)(Draw_buf_now + slot->layer * 4 + 0x70))->addr;
    ((Tag_800640F0 *)(Draw_buf_now + slot->layer * 4 + 0x70))->addr = (u32)first;
    *(Sprt_800640F0 **)0x1F800070 = prim;
}

/* Draws a slot's icon list on a six-column grid. Each part names an event flag and a way to choose the
   picture: by that flag and the two after it, by the two digits of Game_work 0x7C or 0x7D, or by the
   player's bytes 0x16A to 0x16C. */
void Game_logo_icon_draw(void *arg)
{
    typedef struct { u32 addr : 24; u32 len : 8; } Tag_8006430C;
    typedef struct { s8 active; s8 locked; s8 type; u8 pad3; s8 page; s8 layer; u8 pad6[2]; u8 *data; } Slot_8006430C;
    typedef struct { s16 kind; s16 flagId; s16 x, y; u32 uv; u32 wh; } Part_8006430C;
    typedef struct { u32 tag; u32 color; u32 xy; u32 uv; u32 wh; u32 pad[5]; } Sprt_8006430C;
    extern u8 *Draw_buf_now;
    extern u8 Game_work[];
    extern u8 Player_work[];
    s32 Sce_flag_test();
    Slot_8006430C *slot = arg;
    Part_8006430C *part = (Part_8006430C *)slot->data;
    Sprt_8006430C *prim = *(Sprt_8006430C **)0x1F800070;
    s32 word;
    Sprt_8006430C *first;
    s32 flagId;
    s32 cell;
    u32 kind;
    s32 on;
    s32 second;
    s32 count;
    u32 value = 0;

    first = prim;
    prim->tag = 0x02000000;
    prim->color = 0xE100000C;
    prim->xy = 0;
    prim->tag = ((u32)(prim + 1) & 0xFFFFFF) | 0x02000000;
    prim++;
    do {
        /* low byte: cell in a six-column grid, high byte: how the icon is chosen */
        word = part->kind;
        cell = word & 0xFF;
        flagId = part->flagId;
        prim->tag = ((u32)(prim + 1) & 0xFFFFFF) | 0x04000000;
        prim->color = 0x64808080;
        prim->xy = (cell % 6 * 0x2C + 0x22 + part->x) | ((cell / 6 * 0x28 + 0x3C + part->y) << 16);
        prim->wh = part->wh;
        on = Sce_flag_test(flagId);
        second = Sce_flag_test(flagId + 1);
        count = on + second + Sce_flag_test(flagId + 2);
        kind = word >> 8;
        switch (kind) {
        case 0:
        case 13:
            if (on == 0) {
                if (kind == 0) {
                    prim->uv = 0x3C484080;
                    prim++;
                }
            } else {
                prim->uv = part->uv;
                prim++;
            }
            break;
        case 1:
            if (count != 0) {
                prim->uv = part->uv;
            } else {
                prim->uv = 0x3C484080;
            }
            prim++;
            break;
        case 2:
            if (count != 0) {
                prim->uv = part->uv;
                prim++;
            }
            break;
        case 3:
            if (count != 0) {
                prim->uv = part->uv + (count - 1) * 8;
                prim++;
            }
            break;
        case 4:
            if (count != 0) {
                prim->uv = part->uv + (count - 1) * 32;
            } else {
                prim->uv = 0x3C484080;
            }
            prim++;
            break;
        case 5:
        case 7:
            if (kind == 5) {
                value = Game_work[0x7C];
            } else {
                value = Game_work[0x7D];
            }
            if (on != 0 && value >= 10) {
                prim->uv = part->uv + value / 10 * 8;
                prim++;
            }
            break;
        case 6:
        case 8:
            if (kind == 6) {
                value = Game_work[0x7C];
            } else {
                value = Game_work[0x7D];
            }
            if (on != 0) {
                prim->uv = part->uv + value % 10 * 8;
                prim++;
            }
            break;
        case 9:
        case 10:
        case 11:
        case 12:
            switch (kind) {
            case 9:
                value = ((s8 *)Player_work)[0x16A];
                break;
            case 10:
                value = Player_work[0x16B] & 2;
                break;
            case 11:
                value = Player_work[0x16B] & 1;
                break;
            case 12:
                value = ((s8 *)Player_work)[0x16C];
                break;
            }
            if (on != 0 && value != 0) {
                prim->uv = part->uv;
                prim++;
            }
            break;
        }
        part++;
    } while (part->kind >= 0);
    ((Tag_8006430C *)(prim - 1))->addr = ((Tag_8006430C *)(Draw_buf_now + slot->layer * 4 + 0x70))->addr;
    ((Tag_8006430C *)(Draw_buf_now + slot->layer * 4 + 0x70))->addr = (u32)first;
    *(Sprt_8006430C **)0x1F800070 = prim;
}

/* Picks the object parameter tables (actor, big actor, shot and one more) for the difficulty:
   difficulty 2 (Game_work 0x5B) has its own set. */
void Obj_param_tbl_set(void)
{
    extern u8 Game_work[];
    extern s32 Actor_param_normal_tbl[], Big_actor_param_normal_tbl[], Shot_param_normal_tbl[], Small_obj_param_normal_tbl[], Actor_param_hard_tbl[], Big_actor_param_hard_tbl[], Shot_param_hard_tbl[], Small_obj_param_hard_tbl[];
    extern s32 *Actor_param_tbl, *Big_actor_param_tbl, *Shot_param_tbl, *Small_obj_param_tbl;

    if ((s8)Game_work[0x5B] == 2) {
        Actor_param_tbl = Actor_param_hard_tbl;
        Big_actor_param_tbl = Big_actor_param_hard_tbl;
        Shot_param_tbl = Shot_param_hard_tbl;
        Small_obj_param_tbl = Small_obj_param_hard_tbl;
    } else {
        Actor_param_tbl = Actor_param_normal_tbl;
        Big_actor_param_tbl = Big_actor_param_normal_tbl;
        Shot_param_tbl = Shot_param_normal_tbl;
        Small_obj_param_tbl = Small_obj_param_normal_tbl;
    }
}

void EnableEvent(s32);
s32 OpenEvent(s32, s32, s32, s32);
void _bu_init();
void func_8007FC88(s32);
void func_8007FCE0();
void func_8007FF70();
void func_8007FF80();
extern s32 Card_sw_event_done;
extern s32 Card_sw_event_error;
extern s32 Card_sw_event_timeout;
extern s32 Card_sw_event_new;
extern s32 Card_hw_event_done;
extern s32 Card_hw_event_error;
extern s32 Card_hw_event_timeout;
extern s32 Card_hw_event_new;

/* Opens and enables the memory card events (four of class SwCARD, four of HwCARD) and starts the
   card system. */
void Card_init(void) {
    func_8007FF70();
    Card_sw_event_done = OpenEvent(0xF4000001, 4, 0x2000, 0);
    Card_sw_event_error = OpenEvent(0xF4000001, 0x8000, 0x2000, 0);
    Card_sw_event_timeout = OpenEvent(0xF4000001, 0x100, 0x2000, 0);
    Card_sw_event_new = OpenEvent(0xF4000001, 0x2000, 0x2000, 0);
    Card_hw_event_done = OpenEvent(0xF0000011, 4, 0x2000, 0);
    Card_hw_event_error = OpenEvent(0xF0000011, 0x8000, 0x2000, 0);
    Card_hw_event_timeout = OpenEvent(0xF0000011, 0x100, 0x2000, 0);
    Card_hw_event_new = OpenEvent(0xF0000011, 0x2000, 0x2000, 0);
    func_8007FF80();
    EnableEvent(Card_sw_event_done);
    EnableEvent(Card_sw_event_error);
    EnableEvent(Card_sw_event_timeout);
    EnableEvent(Card_sw_event_new);
    EnableEvent(Card_hw_event_done);
    EnableEvent(Card_hw_event_error);
    EnableEvent(Card_hw_event_timeout);
    EnableEvent(Card_hw_event_new);
    func_8007FC88(1);
    func_8007FCE0();
    _bu_init();
}

/* Waits for a software card event: 0 done, 1 time-out (no card), 2 new card, 3 error. */
s32 Card_event_wait(void)
{
    extern s32 Card_sw_event_done, Card_sw_event_timeout, Card_sw_event_new, Card_sw_event_error;

    for (;;) {
        if (TestEvent(Card_sw_event_done) != 0) {
            return 0;
        }
        if (TestEvent(Card_sw_event_timeout) != 0) {
            return 1;
        }
        if (TestEvent(Card_sw_event_new) != 0) {
            return 2;
        }
        if (TestEvent(Card_sw_event_error) != 0) {
            return 3;
        }
    }
}

/* Waits for a hardware card event: 0 done, 1 time-out (no card), 2 error, 3 new card. The last two are
   the other way round in Card_event_wait; the callers only test for 0. */
s32 Card_hw_event_wait(void)
{
    extern s32 Card_hw_event_done, Card_hw_event_timeout, Card_hw_event_error, Card_hw_event_new;

    for (;;) {
        if (TestEvent(Card_hw_event_done) != 0) {
            return 0;
        }
        if (TestEvent(Card_hw_event_timeout) != 0) {
            return 1;
        }
        if (TestEvent(Card_hw_event_error) != 0) {
            return 2;
        }
        if (TestEvent(Card_hw_event_new) != 0) {
            return 3;
        }
    }
}

void TestEvent(s32);

/* Tests the four software card events once, which clears any that are pending. */
void Card_events_clear(void) {
    TestEvent(Card_sw_event_done);
    TestEvent(Card_sw_event_timeout);
    TestEvent(Card_sw_event_error);
    TestEvent(Card_sw_event_new);
}

/* Tests the four hardware card events once, which clears any that are pending. */
void Card_hw_events_clear(void) {
    TestEvent(Card_hw_event_done);
    TestEvent(Card_hw_event_timeout);
    TestEvent(Card_hw_event_error);
    TestEvent(Card_hw_event_new);
}

/* Checks the card in a port and loads its directory; a new card is cleared first.
   Returns 0 ready, 1 no card, 3 error, 4 still "new" after loading (taken to be unformatted). */
s32 Card_dir_load(s32 port)
{
    void VSync();
    s32 _card_clear();
    void _card_load();
    s32 Card_hw_event_wait();
    s32 status;
    s32 channel;

    VSync(0);
retry:
    channel = port << 4;
    Card_events_clear();
    _card_info(channel);
    status = Card_event_wait();
    if (status == 3) {
        return 3;
    }
    if (status == 1) {
        return 1;
    }
    if (status == 2) {
        Card_hw_events_clear();
        if (_card_clear(channel) != 1) {
            goto retry;
        }
        if (Card_hw_event_wait() != 0) {
            return 3;
        }
    }
    Card_events_clear();
    _card_load(port << 4);
    VSync(0x48);
    status = Card_event_wait();
    if (status == 2) {
        return 4;
    }
    return status ? 3 : 0;
}

void _card_info(s32);
s32 Card_event_wait();

/* Is there a card in the port? 0 on time-out, 1 when the card answers (done or new), -1 on error. */
s32 Card_present_check(s32 port) {
    s32 event;
    s32 result;

    _card_info(port * 0x10);
    event = Card_event_wait();
    if (event == 1) {
        return 0;
    }
    if ((event == 2) || (result = -1, (event == 0))) {
        result = 1;
    }
    return result;
}

/* Asks for the card's state: returns 0 for time-out, 1 for done, 2 for new card, -1 for error.
   No caller is known. */
s32 Card_state_get(s32 port)
{
    s32 event;

    _card_info(port << 4);
    event = Card_event_wait();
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

/* Returns the free blocks on the card: 15 blocks of 8 KB less the sizes of the files found. */
u32 Card_free_blocks_get(s32 port)
{
    typedef struct { char name[20]; s32 attr; s32 size; s32 next; s32 head; char system[4]; } Dir_80064C08;
    typedef struct { s32 word[6]; } Path_80064C08;
    extern s32 Card_search_path[2], Card_search_path_1[2];
    Dir_80064C08 *firstfile();
    Dir_80064C08 *nextfile();
    Dir_80064C08 dir;
    Path_80064C08 path;
    s32 left = 0x1E000;

    if (port == 0) {
        __builtin_memcpy(&path, Card_search_path, 7);
    } else {
        __builtin_memcpy(&path, Card_search_path_1, 7);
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

/* Fills in a save file's header: "SC", one icon frame, one block, the 64-byte title, the icon's
   colour table (at 0x60) and its picture (at 0x80). */
void Card_header_set(u8 *header, u8 *src) {
    extern u8 Card_icon_image[];
    extern u8 Card_icon_clut[];
    u8 *ptr;
    s32 i;

    ptr = header + 4;
    header[0] = 'S';
    header[1] = 'C';
    header[2] = 0x11;
    header[3] = 1;
    for (i = 0; i < 0x40; i++) {
        *ptr++ = *src++;
    }
    ptr = header + 0x44;
    for (i = 0x1B; i >= 0; i--) {
        *ptr++ = 0;
    }
    ptr = Card_icon_image;
    src = header + 0x80;
    for (i = 0; i < 0x80; i++) {
        *src++ = *ptr++;
    }
    ptr = Card_icon_clut;
    src = header + 0x60;
    for (i = 0; i < 0x20; i++) {
        *src++ = *ptr++;
    }
}

/* Writes `size` bytes to a file on the card, creating it first when needed. Returns 0 on success,
   2 when there are not enough free blocks, -1 on another failure, else the card check's status. */
s32 Card_file_write(s32 port, char *name, void *buf, s32 size)
{
    extern char *Card_path_tbl[];
    s32 Card_dir_load();
    u32 Card_free_blocks_get();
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

    status = Card_dir_load(port);
    if (status != 0) {
        return status;
    }
    blocks = (u32)(size + 0x1FFF) >> 13;
    space = Card_free_blocks_get(port);
    strcpy(path, Card_path_tbl[port]);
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

/* Reads `size` bytes of a card file. Returns 0 on success, 2 when it cannot be opened and the card
   lacks room for it, -1 when it cannot be opened otherwise, 3 on a read error, else the card status. */
s32 Card_file_read(s32 port, char *name, void *buf, s32 size)
{
    extern char *Card_path_tbl[];
    s32 Card_dir_load();
    u32 Card_free_blocks_get();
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

    status = Card_dir_load(port);
    if (status != 0) {
        return status;
    }
    blocks = (u32)(size + 0x1FFF) >> 13;
    space = Card_free_blocks_get(port);
    strcpy(path, Card_path_tbl[port]);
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

/* Formats the card in a port; returns -1 when there is no card before or after, else 0.
   The result of format() itself is not tested. */
s32 Card_format(s32 port)
{
    extern char *Card_path_tbl[];
    void format();

    if (Card_dir_load(port) == 1) {
        return -1;
    }
    format(Card_path_tbl[port]);
    return Card_dir_load(port) == 1 ? -1 : 0;
}

/* Writes a buffer starting FF FF over sector 0, the card's header, which should leave the card
   unformatted. Returns 1 when the write finishes. No caller is known. */
s32 Card_unformat(s32 port)
{
    extern u8 Card_unformat_buf[];
    void _new_card();
    void _card_write();
    extern u8 Card_unformat_buf_1;

    Card_unformat_buf_1 = 0xFF;
    Card_unformat_buf[0] = 0xFF;
    Card_hw_events_clear();
    _new_card();
    if (port == 0) {
        _card_write(0, 0, Card_unformat_buf);
    } else {
        _card_write(0x10, 0, Card_unformat_buf);
    }
    return Card_hw_event_wait() == 0;
}

/* Packs the save file into Io_buf: header and title, the game's fields, the player's fields, the item
   lists, the story flags and the map state. */
void Save_data_pack(void)
{
    typedef struct { u16 x, y, z, w; } Vec_80065064;
    typedef struct { u8 pad0[0xc]; s32 time; s32 unk_10; s32 clear_time; u16 difficulty_unlocked_0; u16 difficulty_unlocked_1; s32 money; s32 spent; s32 spent_other; s32 repair_paid_city_hall; s32 repair_paid_bank; s32 repair_paid_police; s32 repair_paid_library; s32 repair_pool_houses; s32 repair_pool_condos; u16 x40; u16 x42; u16 x44; u16 x46; u16 x48; u16 x4A; s32 damage_taken; u8 stage_no; u8 area_no; u8 story_phase; u8 next_phase; u8 pad_layout; u8 aim_pitch_flip; u8 aim_by_hand; u8 pad57[0x1]; u8 mono; u8 small_map_off; u8 skip_ok; u8 difficulty; u8 pad5C[0x4]; u16 karma; u16 stage_loads; s32 repair_counts; u8 pad68[0x10]; u8 exit_ok; u8 exit_stage_no; u8 exit_area_no; u8 x7B; u8 canteen; u8 canteen_max; u8 pad7E[0x6]; u8 race_best; } Game_80065064;
    typedef struct { u8 pad0[0x101]; u8 time_text[0x8]; u8 pad109[0x1f]; s32 unk_10; s32 clear_time; u16 difficulty_unlocked_0; u16 difficulty_unlocked_1; u8 pad134[0x4c]; s32 time; s32 money; s32 spent; s32 spent_other; s32 damage_taken; u8 stage_no; u8 area_no; u8 story_phase; u8 next_phase; u8 pad_layout; u8 aim_pitch_flip; u8 aim_by_hand; u8 pad19B[0x1]; u8 mono; u8 small_map_off; u8 skip_ok; u8 difficulty; u8 flag; u8 pad1A1[0x1f]; Vec_80065064 pos; u16 heading; u8 pad1CA[0x2]; u16 life; u16 life_max; u16 karma; u16 stage_loads; u8 knockdown_resist; u8 move_options; u8 armor; u8 pad1D7[0x1]; u8 weapon_right_no; u8 weapon_left_no; u8 chosen_weapon_no; u8 chosen_left_no; u8 weapon12_flags; u8 pad1DD[0x1]; u8 weapon_mode; u8 weapon_on; s32 repair_counts; u8 pad1E4[0x1c]; u8 canteen; u8 canteen_max; u8 pad202[0x2]; u8 exit_ok; u8 exit_stage_no; u8 exit_area_no; u8 x7B; s32 parts_equipped; u8 parts_sort[0x20]; u8 weapon_levels[0x154]; u8 flags[0x100]; u8 map_block_states[0xe00]; u8 area_map_fog[0xa00]; u8 unk_474[0x80]; s32 repair_paid_city_hall; s32 repair_paid_bank; s32 repair_paid_police; s32 repair_paid_library; s32 repair_pool_houses; s32 repair_pool_condos; u16 x40; u16 x42; u16 x44; u16 x46; u16 x48; u16 x4A; u8 pad1D24[0x1c]; u8 race_best[0x4]; } Save_80065064;
    typedef struct { u8 pad0[0x14]; Vec_80065064 pos; u8 pad1C[0x3a]; u16 heading; u8 pad58[0x16]; u16 life; u8 pad70[0x40]; u16 life_max; u8 padB2[0xb8]; u8 knockdown_resist; u8 move_options; u8 armor; u8 pad16D[0x3]; u8 weapon_right_no; u8 weapon_left_no; u8 chosen_weapon_no; u8 chosen_left_no; u8 pad174[0x2d8]; u8 weapon12_flags; u8 pad44D[0x1]; u8 weapon_mode; u8 weapon_on; s32 parts_equipped; u8 parts_sort[0x20]; u8 unk_474[0x80]; u8 weapon_levels[0x40]; } Pl_80065064;
    extern u8 Game_work[];
    extern u8 Player_work[];
    extern u8 Sce_flag[];
    extern u8 Io_buf[];
    extern u8 Save_stage_no;
    extern u8 Map_block_state_tbl[];
    extern u8 Area_map_fog_bits[];
    extern u8 Card_save_title[];
    extern u8 Game_time_text[];
    void Card_title_set();
    void Card_header_set();
    void Map_state_save();
    void func_800176DC();
    void func_800176A4();
    Pl_80065064 *player = (Pl_80065064 *)Player_work;
    Game_80065064 *game = (Game_80065064 *)Game_work;
    Save_80065064 *save;
    s8 i;

    Card_title_set();
    save = (Save_80065064 *)Io_buf;
    Card_header_set(save, Card_save_title);
    Save_stage_no = ((Game_80065064 *)Game_work)->stage_no;
    for (i = 0; i < 8; i++) {
        save->time_text[i] = Game_time_text[i];
    }
    Map_state_save();
    save->unk_10 = game->unk_10;
    save->clear_time = game->clear_time;
    save->difficulty_unlocked_0 = game->difficulty_unlocked_0;
    save->difficulty_unlocked_1 = game->difficulty_unlocked_1;
    save->time = game->time;
    save->money = game->money;
    save->spent = game->spent;
    save->spent_other = game->spent_other;
    save->repair_paid_city_hall = game->repair_paid_city_hall;
    save->repair_paid_bank = game->repair_paid_bank;
    save->repair_paid_police = game->repair_paid_police;
    save->repair_paid_library = game->repair_paid_library;
    save->repair_pool_houses = game->repair_pool_houses;
    save->repair_pool_condos = game->repair_pool_condos;
    save->x40 = game->x40;
    save->x42 = game->x42;
    save->x44 = game->x44;
    save->x46 = game->x46;
    save->x48 = game->x48;
    save->x4A = game->x4A;
    save->damage_taken = game->damage_taken;
    save->stage_no = game->stage_no;
    save->area_no = game->area_no;
    save->story_phase = game->story_phase;
    save->next_phase = game->next_phase;
    save->karma = game->karma;
    save->exit_ok = game->exit_ok;
    save->exit_stage_no = game->exit_stage_no;
    save->exit_area_no = game->exit_area_no;
    save->x7B = game->x7B;
    save->canteen = game->canteen;
    save->canteen_max = game->canteen_max;
    save->stage_loads = game->stage_loads;
    save->repair_counts = game->repair_counts;
    save->pad_layout = game->pad_layout;
    save->aim_pitch_flip = game->aim_pitch_flip;
    save->aim_by_hand = game->aim_by_hand;
    save->mono = game->mono;
    save->small_map_off = game->small_map_off;
    save->skip_ok = game->skip_ok;
    save->difficulty = game->difficulty;
    save->pos = player->pos;
    save->heading = player->heading;
    save->life = player->life;
    save->life_max = player->life_max;
    save->knockdown_resist = player->knockdown_resist;
    save->move_options = player->move_options;
    save->armor = player->armor;
    save->weapon_right_no = player->weapon_right_no;
    save->weapon_left_no = player->weapon_left_no;
    save->chosen_weapon_no = player->chosen_weapon_no;
    save->chosen_left_no = player->chosen_left_no;
    save->weapon12_flags = player->weapon12_flags;
    save->weapon_mode = player->weapon_mode;
    save->weapon_on = player->weapon_on;
    save->parts_equipped = player->parts_equipped;
    func_800176DC(player->parts_sort, save->parts_sort, 1);
    func_800176DC(player->unk_474, save->unk_474, 4);
    func_800176DC(player->weapon_levels, save->weapon_levels, 8);
    func_800176DC(Sce_flag, save->flags, 8);
    func_800176DC(Map_block_state_tbl, save->map_block_states, 0x70);
    func_800176DC(Area_map_fog_bits, save->area_map_fog, 0x50);
    func_800176A4(&game->race_best, save->race_best, 0xF);
}

/* Clears the three running sums. */
#define CLEAR_80065384() \
    for (i = 0; i < 3; i++) { \
        sum[i] = 0; \
    }
/* Adds up the words FIRST to SEED - 1, mixed with the random word at SEED. */
#define ADD_80065384(FIRST, SEED) \
    for (i = FIRST; i < SEED; i++) { \
        word = save[i]; \
        sum[0] += (word << 16) | (word >> 16); \
        if (i & 1) { \
            sum[1] += word ^ (save[SEED] + i); \
        } else { \
            sum[2] += word ^ (save[SEED] + i); \
        } \
    }
/* Signs the six sections of the save buffer: a random word and three checksums each, then a total
   over all of them. Save_data_check checks the same sums. */
void Save_data_sign(void) {
    extern u32 Io_buf[];
    s32 rand();
    u32 *save = Io_buf;
    u32 sum[3];
    u32 i;
    u32 word;

    save[0x5C] = (rand() << 16) | rand();
    save[0x6C] = (rand() << 16) | rand();
    save[0x7C] = (rand() << 16) | rand();
    save[0xDC] = (rand() << 16) | rand();
    save[0x74C] = (rand() << 16) | rand();
    save[0x7B8] = (rand() << 16) | rand();
    CLEAR_80065384();
    ADD_80065384(0x0, 0x5C);
    save[0x5D] = save[0x5C] + sum[0];
    save[0x5E] = (save[0x5C] ^ 0xE1E1E1E1) + sum[1];
    save[0x5F] = (save[0x5C] ^ 0x57575757) + sum[2];
    CLEAR_80065384();
    ADD_80065384(0x60, 0x6C);
    save[0x6D] = ~save[0x6C] + sum[0];
    save[0x6E] = (save[0x6C] ^ 0x33333333) + sum[1];
    save[0x6F] = (save[0x6C] ^ 0xCCCCCCCC) + sum[2];
    CLEAR_80065384();
    ADD_80065384(0x70, 0x7C);
    save[0x7D] = (save[0x7C] ^ 0x69696969) + sum[0];
    save[0x7E] = (save[0x7C] ^ 0x2B2B2B2B) + sum[1];
    save[0x7F] = (save[0x7C] ^ 0xB8B8B8B8) + sum[2];
    CLEAR_80065384();
    ADD_80065384(0x80, 0xDC);
    save[0xDD] = save[0xDC] + sum[0];
    save[0xDE] = (save[0xDC] ^ 0x1E1E1E1E) + sum[1];
    save[0xDF] = (save[0xDC] ^ 0x75757575) + sum[2];
    CLEAR_80065384();
    ADD_80065384(0xE0, 0x74C);
    save[0x74D] = ~save[0x74C] + sum[0];
    save[0x74E] = (save[0x74C] ^ 0x33333333) + sum[1];
    save[0x74F] = (save[0x74C] ^ 0xCCCCCCCC) + sum[2];
    CLEAR_80065384();
    ADD_80065384(0x750, 0x7B8);
    save[0x7B9] = (save[0x7B8] ^ 0x96969696) + sum[0];
    save[0x7BA] = (save[0x7B8] ^ 0xB2B2B2B2) + sum[1];
    save[0x7BB] = (save[0x7B8] ^ 0x8B8B8B8B) + sum[2];
    save[0x7BD] = ((save[0x5D] + save[0x6D]) ^ save[0x5C])
        + ((save[0x7D] + save[0xDD]) ^ save[0x7C])
        + ((save[0x74D] + save[0x7B9]) ^ save[0x74C]);
    save[0x7BE] = ((save[0x5E] + save[0x6E]) ^ save[0x6C])
        + ((save[0x7E] + save[0xDE]) ^ save[0xDC])
        + ((save[0x74E] + save[0x7BA]) ^ save[0x7B8]);
    save[0x7BF] = ((save[0x5F] + save[0x6F]) ^ save[0x5C])
        + ((save[0x7F] + save[0xDF]) ^ save[0x6C])
        + ((save[0x74F] + save[0x7BB]) ^ save[0x7C]);
    save[0x7BC] = ~save[0x7BD] + (save[0x7BE] ^ 0xAAAAAAAA) + (save[0x7BF] ^ 0x55555555);
}
#undef CLEAR_80065384
#undef ADD_80065384

/* Restores Game_work from the loaded save and asks for the change to the saved stage and area.
   The player, flags and map are restored elsewhere. */
void Save_data_game_restore(void)
{
    typedef struct { u16 x, y, z, w; } Vec_80065AA8;
    typedef struct { s8 b[8]; } Block_80065AA8;
    typedef struct { u8 pad0[0xc]; s32 time; s32 unk_10; s32 clear_time; u16 difficulty_unlocked_0; u16 difficulty_unlocked_1; s32 money; s32 spent; s32 spent_other; s32 repair_paid_city_hall; s32 repair_paid_bank; s32 repair_paid_police; s32 repair_paid_library; s32 repair_pool_houses; s32 repair_pool_condos; u16 x40; u16 x42; u16 x44; u16 x46; u16 x48; u16 x4A; s32 damage_taken; u8 stage_no; u8 area_no; u8 story_phase; u8 next_phase; u8 pad_layout; u8 aim_pitch_flip; u8 aim_by_hand; u8 pad57[0x1]; u8 mono; u8 small_map_off; u8 skip_ok; u8 difficulty; u8 pad5C[0x4]; u16 karma; u16 stage_loads; s32 repair_counts; u8 pad68[0x10]; u8 exit_ok; u8 exit_stage_no; u8 exit_area_no; u8 x7B; u8 canteen; u8 canteen_max; u8 pad7E[0x6]; u8 race_best; } Game_80065AA8;
    typedef struct { u8 pad0[0x101]; u8 time_text[0x8]; u8 pad109[0x1f]; s32 unk_10; s32 clear_time; u16 difficulty_unlocked_0; u16 difficulty_unlocked_1; u8 pad134[0x4c]; s32 time; s32 money; s32 spent; s32 spent_other; s32 damage_taken; u8 stage_no; u8 area_no; u8 story_phase; u8 next_phase; u8 pad_layout; u8 aim_pitch_flip; u8 aim_by_hand; u8 pad19B[0x1]; u8 mono; u8 small_map_off; u8 skip_ok; u8 difficulty; u8 flag; u8 pad1A1[0x1f]; Vec_80065AA8 pos; u16 heading; u8 pad1CA[0x2]; u16 life; u16 life_max; u16 karma; u16 stage_loads; u8 knockdown_resist; u8 move_options; u8 armor; u8 pad1D7[0x1]; u8 weapon_right_no; u8 weapon_left_no; u8 chosen_weapon_no; u8 chosen_left_no; u8 weapon12_flags; u8 pad1DD[0x1]; u8 weapon_mode; u8 weapon_on; s32 repair_counts; u8 pad1E4[0x1c]; u8 canteen; u8 canteen_max; u8 pad202[0x2]; u8 exit_ok; u8 exit_stage_no; u8 exit_area_no; u8 x7B; s32 parts_equipped; u8 parts_sort[0x20]; u8 weapon_levels[0x154]; u8 flags[0x100]; u8 map_block_states[0xe00]; u8 area_map_fog[0xa00]; u8 unk_474[0x80]; s32 repair_paid_city_hall; s32 repair_paid_bank; s32 repair_paid_police; s32 repair_paid_library; s32 repair_pool_houses; s32 repair_pool_condos; u16 x40; u16 x42; u16 x44; u16 x46; u16 x48; u16 x4A; u8 pad1D24[0x1c]; u8 race_best[0x4]; } Save_80065AA8;
    extern u8 Game_work[];
    extern u8 Io_buf[];
    extern Block_80065AA8 Save_place_pos;
    extern Block_80065AA8 Area_change_pos;
    extern u16 Save_place_heading;
    extern u16 Area_change_heading;
    extern s8 Area_change_pos_from_list;
    extern u8 Area_change_stage_no;
    extern u8 Area_change_area_no;
    extern u8 Area_change_fade_in;

    ((Game_80065AA8 *)Game_work)->unk_10 = ((Save_80065AA8 *)Io_buf)->unk_10;
    ((Game_80065AA8 *)Game_work)->clear_time = ((Save_80065AA8 *)Io_buf)->clear_time;
    ((Game_80065AA8 *)Game_work)->difficulty_unlocked_0 = ((Save_80065AA8 *)Io_buf)->difficulty_unlocked_0;
    ((Game_80065AA8 *)Game_work)->difficulty_unlocked_1 = ((Save_80065AA8 *)Io_buf)->difficulty_unlocked_1;
    ((Game_80065AA8 *)Game_work)->time = ((Save_80065AA8 *)Io_buf)->time;
    ((Game_80065AA8 *)Game_work)->money = ((Save_80065AA8 *)Io_buf)->money;
    ((Game_80065AA8 *)Game_work)->spent = ((Save_80065AA8 *)Io_buf)->spent;
    ((Game_80065AA8 *)Game_work)->spent_other = ((Save_80065AA8 *)Io_buf)->spent_other;
    ((Game_80065AA8 *)Game_work)->repair_paid_city_hall = ((Save_80065AA8 *)Io_buf)->repair_paid_city_hall;
    ((Game_80065AA8 *)Game_work)->repair_paid_bank = ((Save_80065AA8 *)Io_buf)->repair_paid_bank;
    ((Game_80065AA8 *)Game_work)->repair_paid_police = ((Save_80065AA8 *)Io_buf)->repair_paid_police;
    ((Game_80065AA8 *)Game_work)->repair_paid_library = ((Save_80065AA8 *)Io_buf)->repair_paid_library;
    ((Game_80065AA8 *)Game_work)->repair_pool_houses = ((Save_80065AA8 *)Io_buf)->repair_pool_houses;
    ((Game_80065AA8 *)Game_work)->repair_pool_condos = ((Save_80065AA8 *)Io_buf)->repair_pool_condos;
    ((Game_80065AA8 *)Game_work)->x40 = ((Save_80065AA8 *)Io_buf)->x40;
    ((Game_80065AA8 *)Game_work)->x42 = ((Save_80065AA8 *)Io_buf)->x42;
    ((Game_80065AA8 *)Game_work)->x44 = ((Save_80065AA8 *)Io_buf)->x44;
    ((Game_80065AA8 *)Game_work)->x46 = ((Save_80065AA8 *)Io_buf)->x46;
    ((Game_80065AA8 *)Game_work)->x48 = ((Save_80065AA8 *)Io_buf)->x48;
    ((Game_80065AA8 *)Game_work)->x4A = ((Save_80065AA8 *)Io_buf)->x4A;
    ((Game_80065AA8 *)Game_work)->damage_taken = ((Save_80065AA8 *)Io_buf)->damage_taken;
    ((Game_80065AA8 *)Game_work)->stage_no = Area_change_stage_no = ((Save_80065AA8 *)Io_buf)->stage_no;
    ((Game_80065AA8 *)Game_work)->area_no = Area_change_area_no = ((Save_80065AA8 *)Io_buf)->area_no;
    ((Game_80065AA8 *)Game_work)->story_phase = ((Save_80065AA8 *)Io_buf)->story_phase;
    ((Game_80065AA8 *)Game_work)->next_phase = ((Save_80065AA8 *)Io_buf)->next_phase;
    ((Game_80065AA8 *)Game_work)->karma = ((Save_80065AA8 *)Io_buf)->karma;
    ((Game_80065AA8 *)Game_work)->exit_ok = ((Save_80065AA8 *)Io_buf)->exit_ok;
    ((Game_80065AA8 *)Game_work)->exit_stage_no = ((Save_80065AA8 *)Io_buf)->exit_stage_no;
    ((Game_80065AA8 *)Game_work)->exit_area_no = ((Save_80065AA8 *)Io_buf)->exit_area_no;
    ((Game_80065AA8 *)Game_work)->x7B = ((Save_80065AA8 *)Io_buf)->x7B;
    ((Game_80065AA8 *)Game_work)->canteen = ((Save_80065AA8 *)Io_buf)->canteen;
    ((Game_80065AA8 *)Game_work)->canteen_max = ((Save_80065AA8 *)Io_buf)->canteen_max;
    ((Game_80065AA8 *)Game_work)->stage_loads = ((Save_80065AA8 *)Io_buf)->stage_loads;
    ((Game_80065AA8 *)Game_work)->repair_counts = ((Save_80065AA8 *)Io_buf)->repair_counts;
    *(u16 *)&((Game_80065AA8 *)Game_work)->repair_counts = 0;
    if (((u8 *)Game_work)[0x66] >= 0x18) {
        ((u8 *)Game_work)[0x66] = 0;
    }
    if (((u8 *)Game_work)[0x67] >= 6) {
        ((u8 *)Game_work)[0x67] = 0;
    }
    Area_change_pos = Save_place_pos;
    Area_change_fade_in = 2;
    Area_change_pos_from_list = 0;
    ((Game_80065AA8 *)Game_work)->pad_layout = ((Save_80065AA8 *)Io_buf)->pad_layout;
    ((Game_80065AA8 *)Game_work)->aim_pitch_flip = ((Save_80065AA8 *)Io_buf)->aim_pitch_flip;
    ((Game_80065AA8 *)Game_work)->aim_by_hand = ((Save_80065AA8 *)Io_buf)->aim_by_hand;
    ((Game_80065AA8 *)Game_work)->mono = ((Save_80065AA8 *)Io_buf)->mono;
    ((Game_80065AA8 *)Game_work)->small_map_off = ((Save_80065AA8 *)Io_buf)->small_map_off;
    ((Game_80065AA8 *)Game_work)->skip_ok = ((Save_80065AA8 *)Io_buf)->skip_ok;
    ((Game_80065AA8 *)Game_work)->difficulty = ((Save_80065AA8 *)Io_buf)->difficulty;
    Area_change_heading = Save_place_heading;
}

/* Clears the three running sums. */
#define CLEAR_80065E08() \
    for (i = 0; i < 3; i++) { \
        sum[i] = 0; \
    }
/* Adds up the words FIRST to SEED - 1, mixed with the random word at SEED. */
#define ADD_80065E08(FIRST, SEED) \
    for (i = FIRST; i < SEED; i++) { \
        word = save[i]; \
        sum[0] += (word << 16) | (word >> 16); \
        if (i & 1) { \
            sum[1] += word ^ (save[SEED] + i); \
        } else { \
            sum[2] += word ^ (save[SEED] + i); \
        } \
    }
/* Checks every checksum of the loaded save buffer: 0 when it is sound, 3 when it is damaged. */
s32 Save_data_check(void) {
    extern u32 Io_buf[];
    u32 *save = Io_buf;
    u32 sum[3];
    u32 i;
    u32 word;

    CLEAR_80065E08();
    ADD_80065E08(0x0, 0x5C);
    if (save[0x5D] != save[0x5C] + sum[0]) {
        return 3;
    }
    if (save[0x5E] != (save[0x5C] ^ 0xE1E1E1E1) + sum[1]) {
        return 3;
    }
    if (save[0x5F] != (save[0x5C] ^ 0x57575757) + sum[2]) {
        return 3;
    }
    CLEAR_80065E08();
    ADD_80065E08(0x60, 0x6C);
    if (save[0x6D] != ~save[0x6C] + sum[0]) {
        return 3;
    }
    if (save[0x6E] != (save[0x6C] ^ 0x33333333) + sum[1]) {
        return 3;
    }
    if (save[0x6F] != (save[0x6C] ^ 0xCCCCCCCC) + sum[2]) {
        return 3;
    }
    CLEAR_80065E08();
    ADD_80065E08(0x70, 0x7C);
    if (save[0x7D] != (save[0x7C] ^ 0x69696969) + sum[0]) {
        return 3;
    }
    if (save[0x7E] != (save[0x7C] ^ 0x2B2B2B2B) + sum[1]) {
        return 3;
    }
    if (save[0x7F] != (save[0x7C] ^ 0xB8B8B8B8) + sum[2]) {
        return 3;
    }
    CLEAR_80065E08();
    ADD_80065E08(0x80, 0xDC);
    if (save[0xDD] != save[0xDC] + sum[0]) {
        return 3;
    }
    if (save[0xDE] != (save[0xDC] ^ 0x1E1E1E1E) + sum[1]) {
        return 3;
    }
    if (save[0xDF] != (save[0xDC] ^ 0x75757575) + sum[2]) {
        return 3;
    }
    CLEAR_80065E08();
    ADD_80065E08(0xE0, 0x74C);
    if (save[0x74D] != ~save[0x74C] + sum[0]) {
        return 3;
    }
    if (save[0x74E] != (save[0x74C] ^ 0x33333333) + sum[1]) {
        return 3;
    }
    if (save[0x74F] != (save[0x74C] ^ 0xCCCCCCCC) + sum[2]) {
        return 3;
    }
    CLEAR_80065E08();
    ADD_80065E08(0x750, 0x7B8);
    if (save[0x7B9] != (save[0x7B8] ^ 0x96969696) + sum[0]) {
        return 3;
    }
    if (save[0x7BA] != (save[0x7B8] ^ 0xB2B2B2B2) + sum[1]) {
        return 3;
    }
    if (save[0x7BB] != (save[0x7B8] ^ 0x8B8B8B8B) + sum[2]) {
        return 3;
    }
    if (save[0x7BD] != ((save[0x5D] + save[0x6D]) ^ save[0x5C])
        + ((save[0x7D] + save[0xDD]) ^ save[0x7C])
        + ((save[0x74D] + save[0x7B9]) ^ save[0x74C])) {
        return 3;
    }
    if (save[0x7BE] != ((save[0x5E] + save[0x6E]) ^ save[0x6C])
        + ((save[0x7E] + save[0xDE]) ^ save[0xDC])
        + ((save[0x74E] + save[0x7BA]) ^ save[0x7B8])) {
        return 3;
    }
    if (save[0x7BF] != ((save[0x5F] + save[0x6F]) ^ save[0x5C])
        + ((save[0x7F] + save[0xDF]) ^ save[0x6C])
        + ((save[0x74F] + save[0x7BB]) ^ save[0x7C])) {
        return 3;
    }
    if (save[0x7BC] != ~save[0x7BD] + (save[0x7BE] ^ 0xAAAAAAAA) + (save[0x7BF] ^ 0x55555555)) {
        return 3;
    }
    return 0;
}
#undef CLEAR_80065E08
#undef ADD_80065E08

/* Sets Game_work up for a new game (play time and counters cleared, 0x60 to 0x80), picks the fade-in of
   the first area and sets byte 0x15 of the area change request, which makes the stage load keep the stage
   and area already in Game_work. */
void Game_work_new_set(void)
{
    typedef struct { u8 pad0[0xC]; s32 time; u8 pad10[0xC]; s32 money, spent, spent_other, repair_paid_city_hall, repair_paid_bank, repair_paid_police, repair_paid_library, repair_pool_houses, repair_pool_condos; u16 x40, x42, x44, x46, x48, x4A; s32 damage_taken; u16 stage_no; u8 pad52[8]; u8 skip_ok; u8 pad5B[5]; u16 karma, stage_loads; s32 repair_counts; u8 pad68[0x10]; s8 exit_ok, exit_stage_no, exit_area_no, x7B, canteen, canteen_max; u8 pad7E[4]; s8 run_flags; } Game_800664BC;
    typedef struct { u8 pad0[0x15]; u8 keep_area; } Sys_800664BC;
    extern Game_800664BC Game_work;
    extern Sys_800664BC Area_change_work;
    extern u8 Area_change_fade_in;
    s32 options;
    Sys_800664BC *sys;

    Game_work.karma = 0x80;
    Game_work.exit_stage_no = -1;
    Game_work.exit_area_no = -1;
    Game_work.skip_ok = 1;
    options = Game_work.run_flags;
    sys = &Area_change_work;
    Game_work.time = 0;
    Game_work.money = 0;
    Game_work.spent = 0;
    Game_work.spent_other = 0;
    Game_work.repair_paid_city_hall = 0;
    Game_work.repair_paid_bank = 0;
    Game_work.repair_paid_police = 0;
    Game_work.repair_paid_library = 0;
    Game_work.repair_pool_houses = 0;
    Game_work.repair_pool_condos = 0;
    Game_work.x40 = 0;
    Game_work.x42 = 0;
    Game_work.x44 = 0;
    Game_work.x46 = 0;
    Game_work.x48 = 0;
    Game_work.x4A = 0;
    Game_work.damage_taken = 0;
    Game_work.exit_ok = 0;
    Game_work.x7B = 0;
    Game_work.canteen = 0;
    Game_work.canteen_max = 0;
    Game_work.stage_loads = 0;
    Game_work.repair_counts = 0;
    if (!(options & 0x80) && Game_work.stage_no != 0) {
        Area_change_fade_in = 2;
    } else {
        Area_change_fade_in = 0xFF;
    }
    sys->keep_area = 1;
}


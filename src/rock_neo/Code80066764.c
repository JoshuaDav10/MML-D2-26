#include "common.h"

/* Keep these routines in link order. */
/* Memory card menu, step 0: asks which card to use. Answer 0 or 1 is kept as the card port
   and leads to the card scan; answer 2 sets mode 3, which leaves the menu. Mode is 1 when
   saving and 2 when loading. */
s32 Card_menu_port_pick(void *arg)
{
    typedef struct { u8 pad0[4]; s8 mode; u8 step; union { s8 b; s16 h; } state; } Menu_80066764;
    extern s32 D_8008CAEC[], D_8008CAF0[], D_8008CAF4[], D_8008CB40[], D_8008CB44[], D_8008CB48[];
    extern s32 Moji_flag[];
    extern u8 D_80098A48;
    void MojiTaskKill();
    void MojiTaskExec();
    Menu_80066764 *menu = arg;
    s16 answer;

    switch (menu->state.b) {
    case 0:
        MojiTaskKill();
        if (menu->mode == 1) {
            MojiTaskExec(0, D_8008CAEC[0], -1);
            MojiTaskExec(1, D_8008CAF0[0], -1);
            MojiTaskExec(2, D_8008CAF4[0], -1);
        } else {
            MojiTaskExec(0, D_8008CB40[0], -1);
            MojiTaskExec(1, D_8008CB44[0], -1);
            MojiTaskExec(2, D_8008CB48[0], -1);
        }
        menu->state.b++;
    case 1:
        if (Moji_flag[0] & 0x40000000) {
            answer = Moji_flag[0] & 0xFF;
            switch (answer) {
            case 0:
            case 1:
                menu->step = 1;
                menu->state.h = 0;
                D_80098A48 = answer;
                break;
            case 2:
                menu->mode = 3;
                break;
            }
        }
        break;
    }
    return 1;
}

/* Menu step 1: reads the header of each of the five save files on the chosen card and fills in
   the place name and play time of each row. Goes on to the no card (2), no room (3),
   unformatted (4) or nothing to load (6) step, otherwise to the file list (5). A damaged file
   is announced first. */
s32 Card_menu_scan(void *arg)
{
    typedef struct {
        u8 pad0[4];
        s8 mode;
        u8 step;
        union { struct { s8 b; s8 damaged; } s; s16 h; } state;
        u8 pad8[4];
        s32 delay;
    } Menu_8006689C;
    typedef struct { u8 pad0[0x100]; u8 place; u8 time[8]; u8 status; u8 pad10A[0x76]; } Slot_8006689C;
    extern s32 D_8008CAEC[], D_8008CB40[], D_8008CAF8[], D_8008CB00[], D_8008CB38[];
    extern s32 Moji_flag[];
    extern u8 D_80098A48;
    extern u8 D_8008CE94[][13];
    extern u8 *D_8008D168[];
    extern u8 *D_8008D184[];
    extern u8 D_80097FAC[];
    extern u8 D_80097FC0[];
    extern u8 D_80097FFC[];
    extern char *D_800980AC[];
    extern Slot_8006689C D_800BAF38[];
    void MojiTaskKill();
    void MojiTaskExec();
    s32 Card_file_read();
    void Card_menu_rows_init();
    Menu_8006689C *menu = arg;
    Slot_8006689C *slot;
    s16 result;
    s16 i;
    s16 j;
    s16 empty;
    s16 noRoom;

    switch (menu->state.s.b) {
    case 0:
        MojiTaskKill();
        if (menu->mode == 1) {
            MojiTaskExec(0, D_8008CAEC[0], -1);
        } else {
            MojiTaskExec(0, D_8008CB40[0], -1);
        }
        MojiTaskExec(1, D_8008CAF8[D_80098A48], -1);
        MojiTaskExec(2, D_8008CB00[0], -1);
        menu->delay = 0xF;
        menu->state.s.b++;
        Card_menu_rows_init();
        break;
    case 1:
        if (--menu->delay == 0) {
            noRoom = 0;
            empty = 0;
            for (i = 0; i < 5; i++) {
                slot = &D_800BAF38[i];
                result = Card_file_read(D_80098A48, D_800980AC[i], slot, 0x180);
                switch (result) {
                case -1:
                    slot->status = 1;
                    empty++;
                    break;
                case 0:
                    for (j = 0; j < 13; j++) {
                        D_8008D168[i][j] = D_8008CE94[slot->place][j];
                    }
                    for (j = 0; j < 8; j++) {
                        D_8008D184[i][j] = slot->time[j];
                    }
                    slot->status = 0;
                    break;
                case 1:
                    menu->step = 2;
                    menu->state.h = 0;
                    return 0;
                case 2:
                    noRoom++;
                    if (noRoom == 5) {
                        menu->step = 3;
                        menu->state.h = 0;
                        return 0;
                    }
                    for (j = 0; j < 13; j++) {
                        D_8008D168[i][j] = D_80097FAC[j];
                    }
                    for (j = 0; j < 8; j++) {
                        D_8008D184[i][j] = slot->time[j] = D_80097FFC[j];
                    }
                    slot->status = 2;
                    slot->place = 0;
                    break;
                case 3:
                default:
                    for (j = 0; j < 13; j++) {
                        D_8008D168[i][j] = D_80097FC0[j];
                    }
                    for (j = 0; j < 8; j++) {
                        D_8008D184[i][j] = slot->time[j] = D_80097FFC[j];
                    }
                    menu->state.s.damaged = 1;
                    slot->status = 3;
                    break;
                case 4:
                    menu->step = 4;
                    menu->state.h = 0;
                    return 0;
                }
            }
            if (menu->mode == 2 && empty == 5) {
                menu->step = 6;
                menu->state.h = 0;
                return 0;
            }
            menu->state.s.b++;
        }
        break;
    case 2:
        if (menu->state.s.damaged != 0) {
            MojiTaskExec(2, D_8008CB38[0], -1);
            menu->state.s.b++;
        } else {
            menu->step = 5;
            menu->state.h = 0;
        }
        break;
    case 3:
        if (Moji_flag[0] & 0x80000) {
            menu->step = 5;
            menu->state.h = 0;
        }
        break;
    }
    return 1;
}

/* Menu step 2: the message for no card in the chosen port. Returns to the card question
   when the message closes. */
s32 Card_menu_no_card(void *arg)
{
    typedef struct { u8 pad0[4]; s8 mode; u8 step; union { s8 b; s16 h; } state; } Menu_80066D60;
    extern s32 D_8008CAEC[], D_8008CB40[], D_8008CAF8[], D_8008CB04[];
    extern s32 Moji_flag[];
    extern u8 D_80098A48;
    void MojiTaskKill();
    void MojiTaskExec();
    Menu_80066D60 *menu = arg;

    switch (menu->state.b) {
    case 0:
        MojiTaskKill();
        if (menu->mode == 1) {
            MojiTaskExec(0, D_8008CAEC[0], -1);
        } else {
            MojiTaskExec(0, D_8008CB40[0], -1);
        }
        MojiTaskExec(1, D_8008CAF8[D_80098A48], -1);
        MojiTaskExec(2, D_8008CB04[0], -1);
        menu->state.b++;
        break;
    case 1:
        if (Moji_flag[0] & 0x80000) {
            menu->step = 0;
            menu->state.h = 0;
        }
        break;
    }
    return 1;
}

/* Menu step 3: the message for a card with none of the game's files and no room for one; the
   text differs between saving and loading. Returns to the card question when it closes. */
s32 Card_menu_no_room(void *arg)
{
    typedef struct { u8 pad0[4]; s8 mode; u8 step; union { s8 b; s16 h; } state; } Menu_80066E48;
    extern s32 D_8008CAEC[], D_8008CB40[], D_8008CAF8[], D_8008CB08[], D_8008CADC[];
    extern s32 Moji_flag[];
    extern u8 D_80098A48;
    void MojiTaskKill();
    void MojiTaskExec();
    Menu_80066E48 *menu = arg;

    switch (menu->state.b) {
    case 0:
        MojiTaskKill();
        if (menu->mode == 1) {
            MojiTaskExec(0, D_8008CAEC[0], -1);
            MojiTaskExec(2, D_8008CB08[0], -1);
        } else {
            MojiTaskExec(0, D_8008CB40[0], -1);
            MojiTaskExec(2, D_8008CADC[0], -1);
        }
        MojiTaskExec(1, D_8008CAF8[D_80098A48], -1);
        menu->state.b++;
        break;
    case 1:
        if (Moji_flag[0] & 0x80000) {
            menu->step = 0;
            menu->state.h = 0;
        }
        break;
    }
    return 1;
}

/* Menu step 4: the card is not formatted. When loading it only says so. When saving it offers
   to format the card; answer 0 formats it, shows how that went and goes back to the card scan.
   The card is polled every 30 frames while the question is up. */
s32 Card_menu_unformatted(void *arg)
{
    typedef struct {
        u8 pad0[4];
        s8 mode;
        u8 step;
        union { s8 b; s16 h; } state;
        u8 pad8[4];
        s32 delay;
        s32 poll;
    } Menu_80066F40;
    extern s32 D_8008CAEC[], D_8008CAF8[], D_8008CB10[], D_8008CB14[], D_8008CB18[], D_8008CB1C[];
    extern s32 D_8008CB40[], D_8008CB5C[];
    extern s32 Moji_flag[];
    extern u8 D_80098A48;
    extern s16 D_80098728;
    void MojiTaskKill();
    void MojiTaskExec();
    s32 Card_present_check();
    s32 Card_format();
    Menu_80066F40 *menu = arg;

    switch (menu->state.b) {
    case 0:
        MojiTaskKill();
        MojiTaskExec(1, D_8008CAF8[D_80098A48], -1);
        if (menu->mode == 1) {
            MojiTaskExec(0, D_8008CAEC[0], -1);
            MojiTaskExec(2, D_8008CB10[0], -1);
            menu->state.b++;
        } else {
            MojiTaskExec(0, D_8008CB40[0], -1);
            MojiTaskExec(2, D_8008CB5C[0], -1);
            menu->state.b = 5;
        }
        menu->poll = 0x1E;
        break;
    case 1:
        if (Moji_flag[0] & 0x40000000) {
            D_80098728 = Moji_flag[0] & 0xFF;
            if (D_80098728 == 0) {
                MojiTaskExec(2, D_8008CB14[0], -1);
                menu->delay = 0xF;
                menu->state.b++;
            } else {
                menu->step = 0;
                menu->state.h = 0;
            }
        } else if (menu->poll != 0) {
            menu->poll--;
        } else {
            menu->poll = 0x1E;
            if (Card_present_check(D_80098A48) == 0) {
                menu->step = 2;
                menu->state.h = 0;
            }
        }
        break;
    case 2:
        if (--menu->delay == 0) {
            menu->state.b += Card_format(D_80098A48) + 2;
        }
        break;
    case 3:
        MojiTaskExec(2, D_8008CB1C[0], -1);
        menu->state.b += 2;
        break;
    case 4:
        MojiTaskExec(2, D_8008CB18[0], -1);
        menu->state.b++;
        break;
    case 5:
        if (Moji_flag[0] & 0x80000) {
            if (menu->mode == 1) {
                menu->step = 1;
                menu->state.h = 0;
            } else {
                menu->step = 0;
                menu->state.h = 0;
            }
        }
        break;
    }
    return 1;
}

/* Menu step 5: the list of five files. When saving, packs and signs the game and writes the
   chosen file; when loading, reads it, checks its checksums and, after the last message, sets
   mode 3 and bit 0 of Game_work+0x82 (restore the loaded save). Loading needs a file that is
   there; saving refuses a damaged one. Choice 5 goes back to the card question. */
s32 Card_menu_file(void *arg)
{
    typedef struct {
        u8 pad0[4];
        s8 mode;
        u8 step;
        union { s8 b; s16 h; } state;
        u8 pad8[4];
        s32 delay;
        s32 poll;
    } Menu_80067174;
    typedef struct {
        u8 pad0[0x100];
        u8 place;
        u8 time[8];
        u8 status;
        u8 pad10A[0x76];
    } Slot_80067174;
    extern s32 D_8008CAEC[], D_8008CAF8[], D_8008CB20[], D_8008CB24[], D_8008CB28[], D_8008CB2C[];
    extern s32 D_8008CB30[], D_8008CB34[], D_8008CB40[], D_8008CB4C[], D_8008CB50[], D_8008CB54[], D_8008CB58[];
    extern u8 D_8008CE94[][13];
    extern u8 D_8008D029[];
    extern u8 *D_8008D17C[];
    extern u8 *D_8008D198[];
    extern char *D_800980AC[];
    extern u8 Io_buf[];
    extern Slot_80067174 D_800BAF38[];
    extern u8 Game_work[];
    extern s32 Moji_flag[];
    extern u8 D_80098A04;
    extern u8 D_80098A48;
    void MojiTaskKill();
    void MojiTaskExec();
    void Sound_call();
    s32 Card_present_check();
    s32 Card_file_write();
    s32 Card_file_read();
    void Save_data_pack();
    void Save_data_sign();
    s32 Save_data_check();
    Menu_80067174 *menu = arg;
    Slot_80067174 *slot;
    s16 i;
    s16 result;

    switch (menu->state.b) {
    case 0:
        MojiTaskKill();
        if (menu->mode == 1) {
            MojiTaskExec(0, D_8008CAEC[0], -1);
        } else {
            MojiTaskExec(0, D_8008CB40[0], -1);
        }
        MojiTaskExec(1, D_8008CAF8[D_80098A48], -1);
        MojiTaskExec(2, D_8008CB20[0], -1);
        menu->poll = 0x1E;
        menu->state.b++;
        break;
    case 1:
        if (Moji_flag[0] & 0x60000000) {
            D_80098A04 = Moji_flag[0];
            if (D_80098A04 == 5) {
                menu->step = 0;
                menu->state.h = 0;
                Sound_call(0x83, 1, 0);
            } else {
                slot = &D_800BAF38[D_80098A04];
                if ((menu->mode == 2 && slot->status == 0) || (menu->mode == 1 && slot->status < 3)) {
                    for (i = 0; i < 13; i++) {
                        D_8008D17C[0][i] = D_8008CE94[slot->place][i];
                    }
                    for (i = 0; i < 8; i++) {
                        D_8008D198[0][i] = slot->time[i];
                    }
                    D_8008D17C[0][-2] = D_8008D029[D_80098A04];
                    MojiTaskExec(2, D_8008CB24[0], -1);
                    if (menu->mode == 1) {
                        MojiTaskExec(3, D_8008CB28[0], -1);
                    } else {
                        MojiTaskExec(3, D_8008CB4C[0], -1);
                    }
                    menu->state.b++;
                    Sound_call(0x82, 1, 0);
                } else {
                    Sound_call(0x83, 1, 0);
                }
            }
        } else if (menu->poll != 0) {
            menu->poll--;
        } else {
            menu->poll = 0x1E;
            if (Card_present_check(D_80098A48) == 0) {
                menu->step = 2;
                menu->state.h = 0;
            }
        }
        break;
    case 2:
        if (Moji_flag[0] & 0x40000000) {
            if ((Moji_flag[0] & 0xFF) == 0) {
                if (menu->mode == 1) {
                    MojiTaskExec(3, D_8008CB2C[0], -1);
                    menu->state.b++;
                } else {
                    MojiTaskExec(3, D_8008CB50[0], -1);
                    menu->state.b = 10;
                }
                menu->delay = 0xF;
            } else {
                menu->step = 5;
                menu->state.h = 0;
            }
        } else if (menu->poll != 0) {
            menu->poll--;
        } else {
            menu->poll = 0x1E;
            if (Card_present_check(D_80098A48) == 0) {
                menu->step = 2;
                menu->state.h = 0;
            }
        }
        break;
    case 3:
        if (--menu->delay == 0) {
            Save_data_pack();
            Save_data_sign();
            slot = (Slot_80067174 *)Io_buf;
            result = Card_file_write(D_80098A48, D_800980AC[D_80098A04], slot, 0x1F00);
            switch (result) {
            case 0:
                for (i = 0; i < 13; i++) {
                    D_8008D17C[0][i] = D_8008CE94[slot->place][i];
                }
                for (i = 0; i < 8; i++) {
                    D_8008D198[0][i] = slot->time[i];
                }
                menu->state.b++;
                MojiTaskExec(3, D_8008CB30[0], -1);
                break;
            case 1:
                menu->step = 2;
                menu->state.h = 0;
                return 0;
            case 2:
                menu->step = 3;
                menu->state.h = 0;
                return 0;
            default:
            case -1:
            case 3:
                MojiTaskExec(3, D_8008CB34[0], -1);
                menu->state.b++;
                break;
            case 4:
                menu->step = 4;
                menu->state.h = 0;
                return 0;
            }
        }
        break;
    case 4:
        if (Moji_flag[0] & 0x80000) {
            menu->step = 0;
            menu->state.h = 0;
        }
        break;
    case 10:
        if (--menu->delay == 0) {
            result = Card_file_read(D_80098A48, D_800980AC[D_80098A04], Io_buf, 0x1F00);
            if (result == 0) {
                result = Save_data_check();
            }
            switch (result) {
            case 0:
                menu->state.b++;
                MojiTaskExec(3, D_8008CB54[0], -1);
                break;
            case 1:
                menu->step = 2;
                menu->state.h = 0;
                return 0;
            default:
            case -1:
            case 2:
            case 3:
                MojiTaskExec(3, D_8008CB58[0], -1);
                menu->state.b = 4;
                break;
            case 4:
                menu->step = 4;
                menu->state.h = 0;
                return 0;
            }
        }
        break;
    case 11:
        if (Moji_flag[0] < 0) {
            menu->mode = 3;
            Game_work[0x82] |= 1;
        }
        break;
    }
    return 1;
}

/* Menu step 6: loading from a card with no save file on it. Says so and returns to the card
   question when the message closes. */
s32 Card_menu_no_data(void *arg)
{
    typedef struct { u8 pad0[4]; s8 mode; u8 step; union { s8 b; s16 h; } state; } Menu_80066D60;
    extern s32 D_8008CAEC[], D_8008CB40[], D_8008CAF8[], D_8008CAD8[];
    extern s32 Moji_flag[];
    extern u8 D_80098A48;
    void MojiTaskKill();
    void MojiTaskExec();
    Menu_80066D60 *menu = arg;

    switch (menu->state.b) {
    case 0:
        MojiTaskKill();
        if (menu->mode == 1) {
            MojiTaskExec(0, D_8008CAEC[0], -1);
        } else {
            MojiTaskExec(0, D_8008CB40[0], -1);
        }
        MojiTaskExec(1, D_8008CAF8[D_80098A48], -1);
        MojiTaskExec(2, D_8008CAD8[0], -1);
        menu->state.b++;
        break;
    case 1:
        if (Moji_flag[0] & 0x80000) {
            menu->step = 0;
            menu->state.h = 0;
        }
        break;
    }
    return 1;
}

/* Sets up the five file rows of the card menu: writes a card file header into each slot
   buffer and fills each row's text with the number of the file, a default place name and
   a default time. */
void Card_menu_rows_init(void)
{
    extern u8 D_8008CE94[][13];
    extern u8 D_8008D029[];
    extern u8 *D_8008D168[];
    extern u8 *D_8008D184[];
    extern u8 Card_save_title[];
    extern u8 D_80097FFC[];
    extern u8 D_800BAF38[][0x180];
    void Card_header_set();
    s32 i;
    s32 j;

    for (i = 0; i < 5; i++) {
        u8 *slot = D_800BAF38[i];

        Card_header_set(slot, Card_save_title);
        slot[0x109] = 0;
        slot[0x100] = 0;
        for (j = 0; j < 13; j++) {
            D_8008D168[i][j] = D_8008CE94[slot[0x100]][j];
        }
        for (j = 0; j < 8; j++) {
            D_8008D184[i][j] = (slot + j)[0x101] = D_80097FFC[j];
        }
        D_8008D168[i][-2] = D_8008D029[i];
    }
}

/* Writes the play time (Game_work+0xC, frames at 30 a second) as hours, minutes and seconds:
   glyph codes into one text and the six digit values into D_80098800 and on. Only the last two
   digits of the hours are kept. */
void Game_time_text_set(void)
{
    extern struct { u8 pad0[0xC]; u32 time; } Game_work;
    extern u8 D_8008D028[];
    extern u8 D_80097FDB[];
    extern u8 D_80097FDA[];
    extern u8 D_80097FD8[];
    extern u8 D_80097FD7[];
    extern u8 D_80097FD5[];
    extern u8 D_80097FD4[];
    extern u8 D_80098800[];
    extern u8 D_80098801[];
    extern u8 D_80098802[];
    extern u8 D_80098803[];
    extern u8 D_80098804[];
    extern u8 D_80098805[];
    u32 total = Game_work.time / 30;
    u32 minutes;
    u32 hours;
    u32 digit;

    digit = total % 10;
    D_80097FDB[0] = D_8008D028[digit];
    D_80098805[0] = digit;
    digit = total % 60 / 10;
    D_80097FDA[0] = D_8008D028[digit];
    D_80098804[0] = digit;
    minutes = total / 60;
    digit = minutes % 10;
    D_80097FD8[0] = D_8008D028[digit];
    D_80098803[0] = digit;
    digit = minutes % 60 / 10;
    D_80097FD7[0] = D_8008D028[digit];
    D_80098802[0] = digit;
    hours = minutes / 60;
    digit = hours % 10;
    D_80097FD5[0] = D_8008D028[digit];
    D_80098801[0] = digit;
    digit = hours % 100 / 10;
    D_80097FD4[0] = D_8008D028[digit];
    D_80098800[0] = digit;
}

/* The same split as Game_time_text_set for the counter at Game_work+0x14, into another text; no
   digit values are kept. It is the clear time: stage 0x1B copies the play time there, and stage
   0x15 calls this before the message "Clear Time". */
void Game_clear_time_text_set(void)
{
    extern struct { u8 pad0[0x14]; u32 time; } Game_work;
    extern u8 D_8008D028[];
    extern u8 D_80097FFB[];
    extern u8 D_80097FFA[];
    extern u8 D_80097FF8[];
    extern u8 D_80097FF7[];
    extern u8 D_80097FF5[];
    extern u8 D_80097FF4[];
    u32 total = Game_work.time / 30;
    u32 minutes;
    u32 hours;
    u32 digit;

    digit = total % 10;
    D_80097FFB[0] = D_8008D028[digit];
    digit = total % 60 / 10;
    D_80097FFA[0] = D_8008D028[digit];
    minutes = total / 60;
    digit = minutes % 10;
    D_80097FF8[0] = D_8008D028[digit];
    digit = minutes % 60 / 10;
    D_80097FF7[0] = D_8008D028[digit];
    hours = minutes / 60;
    digit = hours % 10;
    D_80097FF5[0] = D_8008D028[digit];
    digit = hours % 100 / 10;
    D_80097FF4[0] = D_8008D028[digit];
}

/* Puts the number of the chosen file and the play time digits, as full width characters, into
   the title of the save file (Card_save_title). unused is there for the match. */
void Card_title_set(void)
{
    extern u8 D_80098A04;
    extern u16 D_80098124[];
    extern u16 D_80098126[];
    extern u16 D_8008FA84[], D_8008FA88[], D_8008FA8A[], D_8008FA8E[], D_8008FA90[], D_8008FA94[], D_8008FA96[];
    extern u8 D_80098800[], D_80098801[], D_80098802[], D_80098803[], D_80098804[], D_80098805[];
    s32 unused[2];

    D_8008FA84[0] = D_80098126[D_80098A04];
    D_8008FA96[0] = D_80098124[D_80098805[0]];
    D_8008FA94[0] = D_80098124[D_80098804[0]];
    D_8008FA90[0] = D_80098124[D_80098803[0]];
    D_8008FA8E[0] = D_80098124[D_80098802[0]];
    D_8008FA8A[0] = D_80098124[D_80098801[0]];
    D_8008FA88[0] = D_80098124[D_80098800[0]];
}


#include "common.h"

/* Keep these routines in link order. */
/* Memory card menu, step 0: asks which card to use. Answer 0 or 1 is kept as the card port
   and leads to the card scan; answer 2 sets mode 3, which leaves the menu. Mode is 1 when
   saving and 2 when loading. */
s32 Card_menu_port_pick(void *arg)
{
    typedef struct { u8 pad0[4]; s8 mode; u8 step; union { s8 b; s16 h; } state; } Menu_80066764;
    extern s32 Card_msg_save_head[], Card_msg_save_port_ask[], Card_msg_save_port_choice[], Card_msg_load_head[], Card_msg_load_port_ask[], Card_msg_load_port_choice[];
    extern s32 Moji_flag[];
    extern u8 Card_port_pick;
    void MojiTaskKill();
    void MojiTaskExec();
    Menu_80066764 *menu = arg;
    s16 answer;

    switch (menu->state.b) {
    case 0:
        MojiTaskKill();
        if (menu->mode == 1) {
            MojiTaskExec(0, Card_msg_save_head[0], -1);
            MojiTaskExec(1, Card_msg_save_port_ask[0], -1);
            MojiTaskExec(2, Card_msg_save_port_choice[0], -1);
        } else {
            MojiTaskExec(0, Card_msg_load_head[0], -1);
            MojiTaskExec(1, Card_msg_load_port_ask[0], -1);
            MojiTaskExec(2, Card_msg_load_port_choice[0], -1);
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
                Card_port_pick = answer;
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
    extern s32 Card_msg_save_head[], Card_msg_load_head[], Card_msg_port_tbl[], Card_msg_checking[], Card_msg_damaged_file[];
    extern s32 Moji_flag[];
    extern u8 Card_port_pick;
    extern u8 Card_place_name_tbl[][13];
    extern u8 *Card_row_place_text_tbl[];
    extern u8 *Card_row_time_text_tbl[];
    extern u8 Card_no_room_name_text[];
    extern u8 Card_damaged_name_text[];
    extern u8 Card_default_time_text[];
    extern char *Card_file_name_tbl[];
    extern Slot_8006689C Card_file_head_tbl[];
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
            MojiTaskExec(0, Card_msg_save_head[0], -1);
        } else {
            MojiTaskExec(0, Card_msg_load_head[0], -1);
        }
        MojiTaskExec(1, Card_msg_port_tbl[Card_port_pick], -1);
        MojiTaskExec(2, Card_msg_checking[0], -1);
        menu->delay = 0xF;
        menu->state.s.b++;
        Card_menu_rows_init();
        break;
    case 1:
        if (--menu->delay == 0) {
            noRoom = 0;
            empty = 0;
            for (i = 0; i < 5; i++) {
                slot = &Card_file_head_tbl[i];
                result = Card_file_read(Card_port_pick, Card_file_name_tbl[i], slot, 0x180);
                switch (result) {
                case -1:
                    slot->status = 1;
                    empty++;
                    break;
                case 0:
                    for (j = 0; j < 13; j++) {
                        Card_row_place_text_tbl[i][j] = Card_place_name_tbl[slot->place][j];
                    }
                    for (j = 0; j < 8; j++) {
                        Card_row_time_text_tbl[i][j] = slot->time[j];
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
                        Card_row_place_text_tbl[i][j] = Card_no_room_name_text[j];
                    }
                    for (j = 0; j < 8; j++) {
                        Card_row_time_text_tbl[i][j] = slot->time[j] = Card_default_time_text[j];
                    }
                    slot->status = 2;
                    slot->place = 0;
                    break;
                case 3:
                default:
                    for (j = 0; j < 13; j++) {
                        Card_row_place_text_tbl[i][j] = Card_damaged_name_text[j];
                    }
                    for (j = 0; j < 8; j++) {
                        Card_row_time_text_tbl[i][j] = slot->time[j] = Card_default_time_text[j];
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
            MojiTaskExec(2, Card_msg_damaged_file[0], -1);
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
    extern s32 Card_msg_save_head[], Card_msg_load_head[], Card_msg_port_tbl[], Card_msg_no_card[];
    extern s32 Moji_flag[];
    extern u8 Card_port_pick;
    void MojiTaskKill();
    void MojiTaskExec();
    Menu_80066D60 *menu = arg;

    switch (menu->state.b) {
    case 0:
        MojiTaskKill();
        if (menu->mode == 1) {
            MojiTaskExec(0, Card_msg_save_head[0], -1);
        } else {
            MojiTaskExec(0, Card_msg_load_head[0], -1);
        }
        MojiTaskExec(1, Card_msg_port_tbl[Card_port_pick], -1);
        MojiTaskExec(2, Card_msg_no_card[0], -1);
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
    extern s32 Card_msg_save_head[], Card_msg_load_head[], Card_msg_port_tbl[], Card_msg_no_room_save[], Card_msg_no_room_load[];
    extern s32 Moji_flag[];
    extern u8 Card_port_pick;
    void MojiTaskKill();
    void MojiTaskExec();
    Menu_80066E48 *menu = arg;

    switch (menu->state.b) {
    case 0:
        MojiTaskKill();
        if (menu->mode == 1) {
            MojiTaskExec(0, Card_msg_save_head[0], -1);
            MojiTaskExec(2, Card_msg_no_room_save[0], -1);
        } else {
            MojiTaskExec(0, Card_msg_load_head[0], -1);
            MojiTaskExec(2, Card_msg_no_room_load[0], -1);
        }
        MojiTaskExec(1, Card_msg_port_tbl[Card_port_pick], -1);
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
    extern s32 Card_msg_save_head[], Card_msg_port_tbl[], Card_msg_format_ask[], Card_msg_formatting[], Card_msg_format_done[], Card_msg_format_failed[];
    extern s32 Card_msg_load_head[], Card_msg_unformatted[];
    extern s32 Moji_flag[];
    extern u8 Card_port_pick;
    extern s16 Card_format_answer;
    void MojiTaskKill();
    void MojiTaskExec();
    s32 Card_present_check();
    s32 Card_format();
    Menu_80066F40 *menu = arg;

    switch (menu->state.b) {
    case 0:
        MojiTaskKill();
        MojiTaskExec(1, Card_msg_port_tbl[Card_port_pick], -1);
        if (menu->mode == 1) {
            MojiTaskExec(0, Card_msg_save_head[0], -1);
            MojiTaskExec(2, Card_msg_format_ask[0], -1);
            menu->state.b++;
        } else {
            MojiTaskExec(0, Card_msg_load_head[0], -1);
            MojiTaskExec(2, Card_msg_unformatted[0], -1);
            menu->state.b = 5;
        }
        menu->poll = 0x1E;
        break;
    case 1:
        if (Moji_flag[0] & 0x40000000) {
            Card_format_answer = Moji_flag[0] & 0xFF;
            if (Card_format_answer == 0) {
                MojiTaskExec(2, Card_msg_formatting[0], -1);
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
            if (Card_present_check(Card_port_pick) == 0) {
                menu->step = 2;
                menu->state.h = 0;
            }
        }
        break;
    case 2:
        if (--menu->delay == 0) {
            menu->state.b += Card_format(Card_port_pick) + 2;
        }
        break;
    case 3:
        MojiTaskExec(2, Card_msg_format_failed[0], -1);
        menu->state.b += 2;
        break;
    case 4:
        MojiTaskExec(2, Card_msg_format_done[0], -1);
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
    extern s32 Card_msg_save_head[], Card_msg_port_tbl[], Card_msg_file_pick[], Card_msg_file_picked[], Card_msg_save_ask[], Card_msg_saving[];
    extern s32 Card_msg_save_done[], Card_msg_save_failed[], Card_msg_load_head[], Card_msg_load_ask[], Card_msg_loading[], Card_msg_load_done[], Card_msg_load_failed[];
    extern u8 Card_place_name_tbl[][13];
    extern u8 Moji_count_glyph_tbl[];
    extern u8 *Card_picked_place_text_tbl[];
    extern u8 *Card_picked_time_text_tbl[];
    extern char *Card_file_name_tbl[];
    extern u8 Io_buf[];
    extern Slot_80067174 Card_file_head_tbl[];
    extern u8 Game_work[];
    extern s32 Moji_flag[];
    extern u8 Card_file_pick;
    extern u8 Card_port_pick;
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
            MojiTaskExec(0, Card_msg_save_head[0], -1);
        } else {
            MojiTaskExec(0, Card_msg_load_head[0], -1);
        }
        MojiTaskExec(1, Card_msg_port_tbl[Card_port_pick], -1);
        MojiTaskExec(2, Card_msg_file_pick[0], -1);
        menu->poll = 0x1E;
        menu->state.b++;
        break;
    case 1:
        if (Moji_flag[0] & 0x60000000) {
            Card_file_pick = Moji_flag[0];
            if (Card_file_pick == 5) {
                menu->step = 0;
                menu->state.h = 0;
                Sound_call(0x83, 1, 0);
            } else {
                slot = &Card_file_head_tbl[Card_file_pick];
                if ((menu->mode == 2 && slot->status == 0) || (menu->mode == 1 && slot->status < 3)) {
                    for (i = 0; i < 13; i++) {
                        Card_picked_place_text_tbl[0][i] = Card_place_name_tbl[slot->place][i];
                    }
                    for (i = 0; i < 8; i++) {
                        Card_picked_time_text_tbl[0][i] = slot->time[i];
                    }
                    Card_picked_place_text_tbl[0][-2] = Moji_count_glyph_tbl[Card_file_pick];
                    MojiTaskExec(2, Card_msg_file_picked[0], -1);
                    if (menu->mode == 1) {
                        MojiTaskExec(3, Card_msg_save_ask[0], -1);
                    } else {
                        MojiTaskExec(3, Card_msg_load_ask[0], -1);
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
            if (Card_present_check(Card_port_pick) == 0) {
                menu->step = 2;
                menu->state.h = 0;
            }
        }
        break;
    case 2:
        if (Moji_flag[0] & 0x40000000) {
            if ((Moji_flag[0] & 0xFF) == 0) {
                if (menu->mode == 1) {
                    MojiTaskExec(3, Card_msg_saving[0], -1);
                    menu->state.b++;
                } else {
                    MojiTaskExec(3, Card_msg_loading[0], -1);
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
            if (Card_present_check(Card_port_pick) == 0) {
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
            result = Card_file_write(Card_port_pick, Card_file_name_tbl[Card_file_pick], slot, 0x1F00);
            switch (result) {
            case 0:
                for (i = 0; i < 13; i++) {
                    Card_picked_place_text_tbl[0][i] = Card_place_name_tbl[slot->place][i];
                }
                for (i = 0; i < 8; i++) {
                    Card_picked_time_text_tbl[0][i] = slot->time[i];
                }
                menu->state.b++;
                MojiTaskExec(3, Card_msg_save_done[0], -1);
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
                MojiTaskExec(3, Card_msg_save_failed[0], -1);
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
            result = Card_file_read(Card_port_pick, Card_file_name_tbl[Card_file_pick], Io_buf, 0x1F00);
            if (result == 0) {
                result = Save_data_check();
            }
            switch (result) {
            case 0:
                menu->state.b++;
                MojiTaskExec(3, Card_msg_load_done[0], -1);
                break;
            case 1:
                menu->step = 2;
                menu->state.h = 0;
                return 0;
            default:
            case -1:
            case 2:
            case 3:
                MojiTaskExec(3, Card_msg_load_failed[0], -1);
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
    extern s32 Card_msg_save_head[], Card_msg_load_head[], Card_msg_port_tbl[], Card_msg_no_data[];
    extern s32 Moji_flag[];
    extern u8 Card_port_pick;
    void MojiTaskKill();
    void MojiTaskExec();
    Menu_80066D60 *menu = arg;

    switch (menu->state.b) {
    case 0:
        MojiTaskKill();
        if (menu->mode == 1) {
            MojiTaskExec(0, Card_msg_save_head[0], -1);
        } else {
            MojiTaskExec(0, Card_msg_load_head[0], -1);
        }
        MojiTaskExec(1, Card_msg_port_tbl[Card_port_pick], -1);
        MojiTaskExec(2, Card_msg_no_data[0], -1);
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
    extern u8 Card_place_name_tbl[][13];
    extern u8 Moji_count_glyph_tbl[];
    extern u8 *Card_row_place_text_tbl[];
    extern u8 *Card_row_time_text_tbl[];
    extern u8 Card_save_title[];
    extern u8 Card_default_time_text[];
    extern u8 Card_file_head_tbl[][0x180];
    void Card_header_set();
    s32 i;
    s32 j;

    for (i = 0; i < 5; i++) {
        u8 *slot = Card_file_head_tbl[i];

        Card_header_set(slot, Card_save_title);
        slot[0x109] = 0;
        slot[0x100] = 0;
        for (j = 0; j < 13; j++) {
            Card_row_place_text_tbl[i][j] = Card_place_name_tbl[slot[0x100]][j];
        }
        for (j = 0; j < 8; j++) {
            Card_row_time_text_tbl[i][j] = (slot + j)[0x101] = Card_default_time_text[j];
        }
        Card_row_place_text_tbl[i][-2] = Moji_count_glyph_tbl[i];
    }
}

/* Writes the play time (Game_work+0xC, frames at 30 a second) as hours, minutes and seconds:
   glyph codes into one text and the six digit values into Game_time_hour_tens and on. Only the last two
   digits of the hours are kept. */
void Game_time_text_set(void)
{
    extern struct { u8 pad0[0xC]; u32 time; } Game_work;
    extern u8 Moji_digit_glyph_tbl[];
    extern u8 Game_time_text_second_ones[];
    extern u8 Game_time_text_second_tens[];
    extern u8 Game_time_text_minute_ones[];
    extern u8 Game_time_text_minute_tens[];
    extern u8 Game_time_text_hour_ones[];
    extern u8 Game_time_text[];
    extern u8 Game_time_hour_tens[];
    extern u8 Game_time_hour_ones[];
    extern u8 Game_time_minute_tens[];
    extern u8 Game_time_minute_ones[];
    extern u8 Game_time_second_tens[];
    extern u8 Game_time_second_ones[];
    u32 total = Game_work.time / 30;
    u32 minutes;
    u32 hours;
    u32 digit;

    digit = total % 10;
    Game_time_text_second_ones[0] = Moji_digit_glyph_tbl[digit];
    Game_time_second_ones[0] = digit;
    digit = total % 60 / 10;
    Game_time_text_second_tens[0] = Moji_digit_glyph_tbl[digit];
    Game_time_second_tens[0] = digit;
    minutes = total / 60;
    digit = minutes % 10;
    Game_time_text_minute_ones[0] = Moji_digit_glyph_tbl[digit];
    Game_time_minute_ones[0] = digit;
    digit = minutes % 60 / 10;
    Game_time_text_minute_tens[0] = Moji_digit_glyph_tbl[digit];
    Game_time_minute_tens[0] = digit;
    hours = minutes / 60;
    digit = hours % 10;
    Game_time_text_hour_ones[0] = Moji_digit_glyph_tbl[digit];
    Game_time_hour_ones[0] = digit;
    digit = hours % 100 / 10;
    Game_time_text[0] = Moji_digit_glyph_tbl[digit];
    Game_time_hour_tens[0] = digit;
}

/* The same split as Game_time_text_set for the counter at Game_work+0x14, into another text; no
   digit values are kept. It is the clear time: stage 0x1B copies the play time there, and stage
   0x15 calls this before the message "Clear Time". */
void Game_clear_time_text_set(void)
{
    extern struct { u8 pad0[0x14]; u32 time; } Game_work;
    extern u8 Moji_digit_glyph_tbl[];
    extern u8 Game_clear_time_second_ones[];
    extern u8 Game_clear_time_second_tens[];
    extern u8 Game_clear_time_minute_ones[];
    extern u8 Game_clear_time_minute_tens[];
    extern u8 Game_clear_time_hour_ones[];
    extern u8 Game_clear_time_text[];
    u32 total = Game_work.time / 30;
    u32 minutes;
    u32 hours;
    u32 digit;

    digit = total % 10;
    Game_clear_time_second_ones[0] = Moji_digit_glyph_tbl[digit];
    digit = total % 60 / 10;
    Game_clear_time_second_tens[0] = Moji_digit_glyph_tbl[digit];
    minutes = total / 60;
    digit = minutes % 10;
    Game_clear_time_minute_ones[0] = Moji_digit_glyph_tbl[digit];
    digit = minutes % 60 / 10;
    Game_clear_time_minute_tens[0] = Moji_digit_glyph_tbl[digit];
    hours = minutes / 60;
    digit = hours % 10;
    Game_clear_time_hour_ones[0] = Moji_digit_glyph_tbl[digit];
    digit = hours % 100 / 10;
    Game_clear_time_text[0] = Moji_digit_glyph_tbl[digit];
}

/* Puts the number of the chosen file and the play time digits, as full width characters, into
   the title of the save file (Card_save_title). unused is there for the match. */
void Card_title_set(void)
{
    extern u8 Card_file_pick;
    extern u16 Card_title_digit_tbl[];
    extern u16 Card_title_file_number_tbl[];
    extern u16 Card_title_file_no[], Card_title_hour_tens[], Card_title_hour_ones[], Card_title_minute_tens[], Card_title_minute_ones[], Card_title_second_tens[], Card_title_second_ones[];
    extern u8 Game_time_hour_tens[], Game_time_hour_ones[], Game_time_minute_tens[], Game_time_minute_ones[], Game_time_second_tens[], Game_time_second_ones[];
    s32 unused[2];

    Card_title_file_no[0] = Card_title_file_number_tbl[Card_file_pick];
    Card_title_second_ones[0] = Card_title_digit_tbl[Game_time_second_ones[0]];
    Card_title_second_tens[0] = Card_title_digit_tbl[Game_time_second_tens[0]];
    Card_title_minute_ones[0] = Card_title_digit_tbl[Game_time_minute_ones[0]];
    Card_title_minute_tens[0] = Card_title_digit_tbl[Game_time_minute_tens[0]];
    Card_title_hour_ones[0] = Card_title_digit_tbl[Game_time_hour_ones[0]];
    Card_title_hour_tens[0] = Card_title_digit_tbl[Game_time_hour_tens[0]];
}


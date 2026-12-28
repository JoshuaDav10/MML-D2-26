#ifndef ROCK_NEO_SUB_SCRN_H
#define ROCK_NEO_SUB_SCRN_H

#include "rock_neo.h"
#include "rock_neo/player.h"

void Sub_screen_back_ground_set(); /* 0x80062368 */
s32 Sub_screen_basic_param_set();  /* 0x80061E0C */
typedef struct SUB_SCREEN_WORK {
    s8 routine_0, routine_1;
    s16 routine_2;
    u8 pick;                /* 0x04: entry picked in the page's list */
    u8 message_no;          /* 0x05: text shown for it, 0 for none */
    s8 ease_left;           /* 0x06: steps left until the gauges reach their new values */
    u8 x7;
    u16 parts_before;       /* 0x08: the first two buster parts as they were when the menu opened */
    u8 rb_parts_no_2;
    u8 weapon_no;
    u16 used_flag;          /* 0x0C: story flag of the item used up */
    u8 xE[0x11 - 0xE];
    u8 attack_end_0, x12, x13, attack_end_1;
    u8 x15[4];
    u8 bullet_end_0, x1A, x1B, bullet_end_1;
    u8 x1D[4];
    u8 dist_end_0, x22, x23, dist_end_1;
    u8 x25[4];
    u8 repeat_end_0, x29, x2A, repeat_end_1;
} SUB_SCREEN_WORK;

/* One gauge of the status display; the second set is the buster parts under the cursor. */
typedef struct SUB_SCREEN_GAUGE {
    u8 from, to, now;       /* length: at the start of the ease, wanted and shown */
    u8 from2, to2, now2;
    u8 unlimited;           /* 0x06: draws the mark for no limit */
    u8 x7;
} SUB_SCREEN_GAUGE;

/* The same record with all five gauges: attack, bullets, distance, repeat, special. SUB_SCREEN_WORK
   stops short of the end because the size of a global shows in the assembly. */
typedef struct SUB_SCREEN_GAUGES {
    u8 x0[0x10];
    SUB_SCREEN_GAUGE gauge[5]; /* 0x10 */
} SUB_SCREEN_GAUGES;
extern void (*Sub_screen_tbl[])(
    SUB_SCREEN_WORK*); // sub_scrn.c function/routine pointer table I think

extern SUB_SCREEN_WORK Sub_screen_work;

void Sub_screen_run(void);     /* 0x8005EC34 */
s32 Sub_screen_menu_init(s32* arg0); /* 0x8005EC80 */
void Sub_screen_rb_parts_draw(void);     /* 0x800605DC */
void Sub_screen_gauge_ease_set(SUB_SCREEN_WORK*);
s32 Sub_screen_parts_run(SUB_SCREEN_WORK*);
void Sub_screen_shift_check(SUB_SCREEN_WORK*);
unknown_t Sub_screen_close_run(SUB_SCREEN_WORK*);
void Sub_screen_sort_sub(PL_WORK*, s32, s32);
void Sub_screen_sound_reinit(PL_WORK*);

#endif

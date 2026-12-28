#ifndef ROCK_NEO_PLAYER_H
#define ROCK_NEO_PLAYER_H

#include "rock_neo.h"
#include "rock_neo/player_work.h"

extern WPN_DATA Rock_buster_parts_tbl[];

/* The player as the main program sees it: PLAYER_WORK without the levels of the later weapons. */
typedef struct PL_WORK {
    PLAYER_WORK_FIELDS
} PL_WORK;
extern PL_WORK Player_work;

/* step and side of a player as one u16: starting an action clears both at once. */
#define PL_STEP_SIDE(pl) (*(u16 *)&(pl)->step)

unknown_t Pl00_shot_enable_off(PL_WORK*);
unknown_t Pl00_shot_enable_on(PL_WORK*);

#define PL_KEY_ITEM_06 0x526

/* A change of area asked for by an exit. */
typedef struct _unkstruc_800C3558 {
    s16 from[4];                /* place and heading of the exit used */
    s16 to[4];                  /* 0x08: place and heading in the new area */
    u8 x10[4];
    s8 mode;                    /* 0x14: -1 moves in place, above 0 fades out and loads, 0 none */
    s8 keep_area;               /* 0x15: not zero: Game_work already holds the stage and area */
    u8 stage, area;             /* 0x16: where to */
} _unkstruc_800C3558;
unknown_t Pl_pos_set(PL_WORK*, _unkstruc_800C3558*, unknown_t);
extern _unkstruc_800C3558 Area_change_work;

#endif

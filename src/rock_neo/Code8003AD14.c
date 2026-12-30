#include "common.h"
#include "memory_map.h"
#include "rock_neo/part_kinds.h"

/* Keep these routines in link order. */
/* Applies the stage's saved block states to the map, spending any new donations first: 0 leaves the
   block with no life, 1 and 2 give it life 100 or 200 and a damaged model, 3 leaves it whole. Stage 6
   also places two blocks by their state. Stages with no saved states are skipped. */
void Map_state_load(void) {
    typedef struct { u8 pad[0x50]; s8 stage_no; u8 pad51[0x13]; u16 update; } Game_8003AD14;
    typedef struct { u32 *model; u32 pad[2]; } Entry_8003AD14;
    typedef struct { u16 flags; u16 pad[5]; } Flags_8003AD14;
    extern Game_8003AD14 Game_work;
    extern s8 Map_state_bank_tbl[];
    extern u32 Map_state_model_id_tbl[2][2][4];
    extern u8 Map_block_state_tbl[];
    extern Entry_8003AD14 Map_block_models[];
    extern s16 Map_block_1C7_x, Map_block_1C7_y, Map_block_1C7_z;
    extern s16 Map_block_1F8_x, Map_block_1F8_y, Map_block_1F8_z;
    u32 Model_find();
    s32 Map_state_get();
    void Map_repair_apply();
    u32 *models[2][2][4];
    s32 bank;
    s32 stage_no;
    s32 i;
    s32 j;
    s32 k; /* loop counter, and the saved state of two objects in stage 6 */
    u32 *saved;
    u32 bits;

    if (Game_work.update != 0) {
        Map_repair_apply();
    }
    stage_no = Game_work.stage_no;
    bank = Map_state_bank_tbl[stage_no];
    if (bank >= 0) {
        Map_block_models[0].model = (u32 *)1;
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 2; j++) {
                for (k = 0; k < 4; k++) {
                    models[i][j][k] = (u32 *)Model_find(Map_state_model_id_tbl[i][j][k]);
                }
            }
        }
        if (Game_work.stage_no == 6) {
            k = Map_state_get(6, 0x1C7);
            if (k == 1 || k == 2) {
                Map_block_1C7_x = -0x1200;
                Map_block_1C7_y = -0x300;
                Map_block_1C7_z = 0xA00;
            } else {
                Map_block_1C7_x = -0x11F0;
                Map_block_1C7_y = -0x300;
                Map_block_1C7_z = 0xA10;
            }
            k = Map_state_get(6, 0x1F8);
            if (k == 1 || k == 2) {
                Map_block_1F8_x = 0x2000;
                Map_block_1F8_y = -0x300;
                Map_block_1F8_z = 0xE00;
            } else {
                Map_block_1F8_x = 0x2010;
                Map_block_1F8_y = -0x300;
                Map_block_1F8_z = 0xE10;
            }
        }
        saved = (u32 *)(Map_block_state_tbl + bank * 0x200);
        for (k = 0; k < 0x800; k += 16) {
            bits = saved[k >> 4];
            for (j = 0; j < 16; j++) {
                if (Map_block_models[k + j].model == 0) {
                    return;
                }
                if (k + j != 0) {
                    switch ((bits >> (j * 2)) & 3) {
                    case 0:
                        ((Flags_8003AD14 *)(MEM_STAGE_IDX + 6))[k + j].flags = 0;
                        break;
                    case 1:
                        ((Flags_8003AD14 *)(MEM_STAGE_IDX + 6))[k + j].flags = 100;
                        if ((stage_no == 5 || stage_no == 6) && (*Map_block_models[k + j].model & 0xFFFF0000) == 0x81000000) {
                            Map_block_models[k + j].model = models[0][0][(*(u32 *)(Map_block_models[k + j].model[6] & 0xFFFFFF) >> 14) & 3];
                        } else {
                            Map_block_models[k + j].model = models[1][0][(*(u32 *)(Map_block_models[k + j].model[6] & 0xFFFFFF) >> 14) & 3];
                        }
                        break;
                    case 2:
                        ((Flags_8003AD14 *)(MEM_STAGE_IDX + 6))[k + j].flags = 200;
                        if ((stage_no == 5 || stage_no == 6) && (*Map_block_models[k + j].model & 0xFFFF0000) == 0x81000000) {
                            Map_block_models[k + j].model = models[0][1][(*(u32 *)(Map_block_models[k + j].model[6] & 0xFFFFFF) >> 14) & 3];
                        } else {
                            Map_block_models[k + j].model = models[1][1][(*(u32 *)(Map_block_models[k + j].model[6] & 0xFFFFFF) >> 14) & 3];
                        }
                        break;
                    }
                }
            }
        }
        Map_block_models[0].model = 0;
    }
}

/* Records the stage's map blocks in the saved states, after Map_repair_check: a block whose model has
   no toughness becomes 3, one with no life left 0, and the others keep their state. */
void Map_state_save(void) {
    typedef struct { u32 model; u32 pad[2]; } Entry_8003B140;
    typedef struct { u16 flags; u16 pad[5]; } Flags_8003B140;
    typedef struct { u8 pad[0x50]; s8 stage_no; } Game_8003B140;
    extern Game_8003B140 Game_work;
    extern s8 Map_state_bank_tbl[];
    extern Entry_8003B140 Map_block_models[];
    extern Flags_8003B140 Map_block_life[];
    extern u8 Map_block_state_tbl[];
    void Map_repair_check();
    s32 bank;
    u32 *saved;
    u32 bits;
    s32 i;
    s32 j;

    Map_repair_check();
    bank = Map_state_bank_tbl[Game_work.stage_no];
    if (bank >= 0) {
        Map_block_models[0].model = 1;
        saved = (u32 *)(Map_block_state_tbl + bank * 0x200);
        for (i = 0; i < 0x800; i += 16) {
            bits = saved[i >> 4];
            for (j = 0; j < 16; j++) {
                s32 k = i + j;
                u32 model = Map_block_models[k].model;

                if (model == 0) {
                    return;
                }
                if (k != 0) {
                    if (!(*(u32 *)((u32)((CELL_MODEL *)model)->near_faces & 0xFFFFFF) & 0xF0000000)) {
                        bits |= 3 << (j * 2);
                    } else if (!(Map_block_life[k].flags & 0xFFF)) {
                        bits &= ~(3 << (j * 2));
                    }
                }
            }
            saved[i >> 4] = bits;
        }
        Map_block_models[0].model = 0;
    }
}

/* Sets up the saved block states of all stages: all 3 (whole) for a new game, or, if `restore` is
   not 0, copied from the loaded save. */
void Map_state_init(s32 restore) {
    extern u8 Save_map_state[];
    extern s32 Map_block_state_tbl[];
    void func_800176DC();
    s32 i;
    s32 none;

    if (restore == 0) {
        none = -1;
        for (i = 0x37F; i >= 0; i--) {
            Map_block_state_tbl[i] = none;
        }
    } else {
        func_800176DC(Save_map_state, Map_block_state_tbl, 0x70);
    }
}

/* Returns the saved state (0 to 3; 3 is whole) of a map block of the given stage, or -1 if the block
   number is negative or the stage keeps none. It does not look at the block's life now. */
s32 Map_state_get(s32 stage_no, s32 id) {
    extern s8 Map_state_bank_tbl[];
    extern u32 Map_block_state_tbl[][0x80];
    s32 bank;
    u32 *saved;
    u32 word;

    if (id >= 0) {
        bank = Map_state_bank_tbl[stage_no];
        if (bank >= 0) {
            saved = Map_block_state_tbl[bank];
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

/* Returns the state of a block of the current stage: 0 if it has no life left now, else its saved
   state; -1 as in Map_state_get. */
s32 Map_state_now(s32 id) {
    typedef struct { u16 flags; u16 pad[5]; } Flags_8003B360;
    extern Flags_8003B360 Map_block_life[];
    typedef struct { u8 pad[0x50]; s8 stage_no; } Game_8003B360;
    extern Game_8003B360 Game_work;
    extern s8 Map_state_bank_tbl[];
    extern u32 Map_block_state_tbl[][0x80];
    s32 bank;
    u32 *saved;
    u32 word;

    if (id >= 0) {
        bank = Map_state_bank_tbl[Game_work.stage_no];
        if (bank >= 0) {
            if (Map_block_life[id].flags & 0xFFF) {
                saved = Map_block_state_tbl[bank];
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

/* Map_state_get for the current stage. */
s32 Map_state_get_here(s32 id) {
    typedef struct { u8 pad[0x50]; s8 stage_no; } Game_8003B420;
    extern Game_8003B420 Game_work;
    extern s8 Map_state_bank_tbl[];
    extern u32 Map_block_state_tbl[][0x80];
    s32 bank;
    u32 *saved;
    u32 word;

    if (id >= 0) {
        bank = Map_state_bank_tbl[Game_work.stage_no];
        if (bank >= 0) {
            saved = Map_block_state_tbl[bank];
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

/* Raises a block's saved state by one. Returns 1, or 0 if it was already 3, or -1 as in
   Map_state_get. Nothing found calls it. */
s32 Map_state_raise(s32 stage_no, s32 id) {
    extern s8 Map_state_bank_tbl[];
    extern u32 Map_block_state_tbl[][0x80];
    s32 bank;
    u32 *saved;
    u32 *cell;
    u32 word;
    s32 shift;
    s32 state;

    if (id >= 0) {
        bank = Map_state_bank_tbl[stage_no];
        if (bank >= 0) {
            saved = Map_block_state_tbl[bank];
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

/* Sets a block's saved state to `value` (0 to 3). Returns 1, or -1 as in Map_state_get. */
s32 Map_state_set(s32 stage_no, s32 id, s32 value) {
    extern s8 Map_state_bank_tbl[];
    extern u32 Map_block_state_tbl[][0x80];
    s32 bank;
    u32 *saved;
    s32 shift;

    if (id >= 0) {
        bank = Map_state_bank_tbl[stage_no];
        if (bank >= 0) {
            saved = Map_block_state_tbl[bank];
            saved[id >> 4] = (saved[id >> 4] & ~(3 << ((id & 0xF) * 2))) | (value << ((id & 0xF) * 2));
            return 1;
        }
    }
    return -1;
}

/* In stages 5 and 6, if donations are waiting (Game_work bytes 0x64 and 0x65), turns the money given
   into new saved states for the buildings and the other damaged blocks (150 zenny a step in stage 5,
   180 in stage 6). */
void Map_repair_apply(void) {
    typedef struct {
        u8 pad0[0x28];
        u32 paid28, paid2C, paid30, paid34, pool38, pool3C;
        u8 pad40[0x10];
        s8 stage_no;
        u8 pad51[0x13];
        u8 update64, update65, ruined66, ruined67;
    } Game_8003B5B4;
    typedef struct { u32 *model; u32 pad[2]; } Entry_8003B5B4;
    extern Game_8003B5B4 Game_work;
    extern Entry_8003B5B4 Map_block_models[];
    extern u32 Map_repair_st5_library_id;
    extern u32 Map_repair_st5_block_id;
    extern u32 Map_repair_st6_seven_id;
    extern u32 Map_repair_st6_bank_id;
    extern u32 Map_repair_st6_police_id;
    extern u32 Map_repair_st6_block_id;
    void Map_repair_building();
    void Map_repair_seven();
    u32 i;
    u32 raises;
    u32 kind;
    s32 state;

    if (Game_work.stage_no == 5 || Game_work.stage_no == 6) {
        if (Game_work.stage_no == 5 && Game_work.update64 != 0) {
            Game_work.update64 = 0;
            Map_repair_building(&Game_work.paid34, 200, Map_repair_st5_library_id, 5, 0x240);
            kind = Map_repair_st5_block_id;
            raises = Game_work.pool38 / 150;
            for (i = 1; i < 0x800; i++) {
                if (Map_block_models[i].model == 0) {
                    break;
                }
                if ((*Map_block_models[i].model & 0xFFFF0000) == kind) {
                    state = 0;
                    switch (Map_state_now(i)) {
                    case 0:
                    default:
                        if (raises != 0) {
                            raises--;
                            state = 1;
                            Game_work.ruined66--;
                            Game_work.pool38 -= 150;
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
                    Map_state_set(5, i, state);
                }
            }
        }
        if (Game_work.stage_no == 6 && Game_work.update65 != 0) {
            Game_work.update65 = 0;
            Map_repair_seven(&Game_work.paid28, 500, Map_repair_st6_seven_id, 6);
            Map_repair_building(&Game_work.paid2C, 200, Map_repair_st6_bank_id, 6, 0x23E);
            Map_repair_building(&Game_work.paid30, 250, Map_repair_st6_police_id, 6, 0x23F);
            kind = Map_repair_st6_block_id;
            raises = Game_work.pool3C / 180;
            for (i = 1; i < 0x800; i++) {
                if (Map_block_models[i].model == 0) {
                    break;
                }
                if ((*Map_block_models[i].model & 0xFFFF0000) == kind) {
                    state = 0;
                    switch (Map_state_now(i)) {
                    case 0:
                    default:
                        if (raises != 0) {
                            raises--;
                            state = 1;
                            Game_work.ruined67--;
                            Game_work.pool3C -= 180;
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
                    Map_state_set(6, i, state);
                }
            }
        }
    }
}

/* Sets the saved state of every block of model kind `kind` from the share of `total` paid so far.
   The state can rise one step a call, judged by the first block; on reaching 3 the total is spent
   and flag `flag` + 6 is set. `flag` itself stays on while the state is below 3. */
void Map_repair_building(u32 *paid, u32 total, u32 kind, s32 stage_no, s32 flag) {
    typedef struct { u32 *model; u32 pad[2]; } Entry_8003B8B0;
    extern Entry_8003B8B0 Map_block_models[];
    s32 Map_state_now();
    s32 Map_state_set();
    void Sce_flag_on();
    void Sce_flag_off();
    u32 level;
    u32 i;
    s32 first;

    if (*paid == 0) {
        level = 0;
    } else if (*paid <= total >> 1) {
        level = 1;
    } else if (*paid < total) {
        level = 2;
    } else {
        level = 3;
    }
    i = 1;
    first = 1;
    for (; i < 0x800; i++) {
        if (Map_block_models[i].model == 0) {
            return;
        }
        if ((*Map_block_models[i].model & 0xFFFF0000) == kind) {
            if (first) {
                first = 0;
                switch (Map_state_now(i)) {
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
                        *paid -= total;
                        Sce_flag_on(flag + 6);
                    }
                    break;
                case 3:
                    return;
                }
            }
            Map_state_set(stage_no, i, level);
        }
    }
    if (level < 3) {
        Sce_flag_on(flag);
    } else {
        Sce_flag_off(flag);
    }
}

/* Map_repair_building for the stage 6 building made of seven blocks: the block with model 0x40400 is
   judged, and Map_repair_seven_state_tbl gives each of the seven its state for the level reached. Flags 0x23D
   (still damaged) and 0x243 (completed). */
void Map_repair_seven(u32 *paid, u32 total, u32 kind) {
    extern u8 Map_repair_seven_state_tbl[][7];
    s32 Map_state_now();
    s32 Map_state_set();
    void Sce_flag_on();
    void Sce_flag_off();
    s32 ids[7];
    u32 level;
    u32 i;
    s32 first;
    u32 **entry;

    if (*paid == 0) {
        level = 0;
    } else if (*paid <= total >> 1) {
        level = 1;
    } else if (*paid < total) {
        level = 2;
    } else {
        level = 3;
    }
    i = 1;
    first = 1;
    for (entry = (u32 **)(MEM_STAGE_IDX + 0x14); i < 0x800; i++, entry += 3) {
        if (*entry == 0) {
            break;
        }
        if ((**entry & 0xFFFF0000) == kind) {
            ids[(**entry >> 8) & 0xFF] = i;
            if (**entry == 0x40400 && first) {
                first = 0;
                switch (Map_state_now(i)) {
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
                        *paid -= total;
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
        Map_state_set(6, ids[i], Map_repair_seven_state_tbl[level][i]);
    }
    if (level < 3) {
        Sce_flag_on(0x23D);
    } else {
        Sce_flag_off(0x23D);
    }
}

/* In stages 5 and 6, before states are saved: forfeits the money paid towards a building that has
   been destroyed again, and counts the other blocks left with no life. */
void Map_repair_check(void) {
    typedef struct {
        u8 pad0[0x28];
        u32 paid28, paid2C, paid30, paid34;
        u8 pad38[0x18];
        s8 stage_no;
        u8 pad51[0x15];
        u8 ruined66, ruined67;
    } Game_8003BC44;
    extern Game_8003BC44 Game_work;
    extern u32 Map_check_st5_library_id;
    extern u32 Map_check_st5_block_id;
    extern u32 Map_check_st6_seven_id;
    extern u32 Map_check_st6_bank_id;
    extern u32 Map_check_st6_police_id;
    extern u32 Map_check_st6_block_id;
    void Map_repair_forfeit();
    void Map_ruin_count();

    if (Game_work.stage_no == 5 || Game_work.stage_no == 6) {
        if (Game_work.stage_no == 5) {
            Map_repair_forfeit(&Game_work.paid34, Map_check_st5_library_id);
            Map_ruin_count(&Game_work.ruined66, Map_check_st5_block_id, 0x8FFF0000);
        }
        if (Game_work.stage_no == 6) {
            Map_repair_forfeit(&Game_work.paid28, Map_check_st6_seven_id);
            Map_repair_forfeit(&Game_work.paid2C, Map_check_st6_bank_id);
            Map_repair_forfeit(&Game_work.paid30, Map_check_st6_police_id);
            Map_ruin_count(&Game_work.ruined67, Map_check_st6_block_id, 0x8FFF0000);
        }
    }
}

/* Clears the money paid (`paid`) if a block of model kind `kind` has no life left but its saved
   state is above 0, that is, it was destroyed since the states were last saved. */
void Map_repair_forfeit(u32 *paid, u32 kind) {
    s32 Map_state_get_here();
    u8 *entry;
    u32 mask;
    u32 i;

    i = 1;
    mask = 0xFFFF0000;
    for (entry = (u8 *)(MEM_STAGE_IDX + 0x12); i < 0x800; i++, entry += 0xC) {
        if (*(u32 **)((BLOCK_LIFE *)entry)->model_header_ptr == 0) {
            break;
        }
        if ((**(u32 **)((BLOCK_LIFE *)entry)->model_header_ptr & mask) == kind) {
            if (((BLOCK_LIFE *)entry)->life == 0) {
                if (Map_state_get_here(i) > 0) {
                    *paid = 0;
                    break;
                }
            }
        }
    }
}

/* Counts into `count` the blocks of either of two model kinds that have no life left. */
void Map_ruin_count(u8 *count, u32 kind, u32 other) {
    u8 *entry;
    u32 mask;
    u32 found;
    u32 i;

    *count = 0;
    i = 1;
    mask = 0xFFFF0000;
    for (entry = (u8 *)(MEM_STAGE_IDX + 0x12); i < 0x800; i++, entry += 0xC) {
        if (*(u32 **)((BLOCK_LIFE *)entry)->model_header_ptr == 0) {
            break;
        }
        found = **(u32 **)((BLOCK_LIFE *)entry)->model_header_ptr & mask;
        if (found == kind || found == other) {
            if (((BLOCK_LIFE *)entry)->life == 0) {
                (*count)++;
            }
        }
    }
}


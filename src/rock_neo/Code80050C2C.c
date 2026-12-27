#include "common.h"
#include "rock_neo/player_work.h"

/* Keep these routines in link order. */
/* Runs the map trigger that an object is in or facing and returns its kind, 0 for none. For objects of class 0 (the
   player), while no control bit is set: exits and doors (area changes, locks, exit scenes), messages for examined
   spots and story flags. Kind 16 carries any grounded object 8 units along x while flag 0x60F is on. */
s32 Map_trigger_run(void *arg) {
    typedef struct {
        u8 pad0;
        u8 kind;
        u8 pad2[0x14 - 0x2];
        s16 x;
        s16 y;
        s16 z;
        s16 pad1A;
        s32 x_fixed;
        u8 pad20[0x56 - 0x20];
        s16 yaw;
        u8 pad58[0x74 - 0x58];
        s8 airborne;
        u8 pad75[0x78 - 0x75];
        s32 body_box;
        u8 pad7C[0xBD - 0x7C];
        s8 control;
    } Actor_80050C2C;
    typedef struct {
        s16 x, y, z, w;
    } Spot_80050C2C;
    typedef struct {
        s16 flags;
        s16 event;
        s16 message;
        u8 stage;
        u8 area;
        Spot_80050C2C from;
        Spot_80050C2C to;
    } Exit_80050C2C;
    typedef struct {
        Spot_80050C2C at;
        u16 kind;
        u16 param;
    } Trigger_80050C2C;
    typedef struct {
        Spot_80050C2C from;
        Spot_80050C2C to;
        s16 fromTurn;
        s16 toTurn;
        s8 mode;
        s8 step;
        u8 stage;
        u8 area;
        s8 fade;
        s8 effect;
    } Request_80050C2C;
    typedef struct {
        u8 pad0[0x50];
        s8 stage;
        u8 pad51[0x174 - 0x51];
        s32 stage_vars;
        u16 pad178;
        u16 stage_var1_high;
    } Game_80050C2C;
    extern Request_80050C2C Area_change_work;
    extern Game_80050C2C Game_work;
    extern u8 Map_msg_kind47_tbl[], Map_msg_kind68_tbl[], Map_msg_base_tbl[], Map_msg_kind56_tbl[];
    extern u8 Map_msg_kind59_tbl[], Map_msg_kind44_tbl[], Map_msg_kind96_tbl[];
    s32 Map_trigger_find();
    s32 Pl_talk_input_check(PLAYER_WORK *);
    s32 Sce_exit_lock_message(u16 *);
    s32 Sce_exit_event_try(s16 *);
    s32 Sce_flag_test();
    void Sce_flag_on();
    void Obj_work_flag_change();
    void Sce_next_area_seek();
    void Talk_start();
    Trigger_80050C2C hit;
    Exit_80050C2C *exit;
    Actor_80050C2C *actor = arg;
    Actor_80050C2C *player;
    s32 kind;
    u16 param;

    if (Map_trigger_find(actor, actor->body_box, &hit) == 0) {
        return 0;
    }
    player = 0;
    if ((actor->kind & 0xF0) == 0) {
        player = actor;
        if (player->control != 0) {
            return 0;
        }
    }
    kind = hit.kind;
    param = hit.param;
    switch (kind) {
    case 1:
        if (player != 0) {
            exit = *(Exit_80050C2C **)0x1F800050;
            while (exit->flags != -1) {
                if (hit.at.x == exit->from.x && hit.at.y == exit->from.y && hit.at.z == exit->from.z) {
                    Area_change_work.mode = -1;
                    Area_change_work.to.x = exit->to.x + player->x - exit->from.x;
                    Area_change_work.to.y = player->y;
                    Area_change_work.to.z = exit->to.z + player->z - exit->from.z;
                    Area_change_work.toTurn = player->yaw;
                    Area_change_work.stage = exit->stage;
                    Area_change_work.area = exit->area;
                    Area_change_work.step = 0;
                    break;
                }
                exit++;
            }
        }
        break;
    case 2:
    case 4:
    case 5:
    case 6:
        if (Pl_talk_input_check((u8 *)player) != 0) {
            exit = *(Exit_80050C2C **)0x1F800050;
            while (exit->flags != -1) {
                if (hit.at.x == exit->from.x && hit.at.y == exit->from.y && hit.at.z == exit->from.z
                    && ((hit.at.w - exit->from.w + 0x200) & 0xFFF) <= 0x400) {
                    if (Sce_exit_lock_message((u16 *)exit) != 0) {
                        break;
                    }
                    if (Sce_exit_event_try((s16 *)exit) != 0) {
                        break;
                    }
                    Area_change_work.mode = 2;
                    Area_change_work.to = exit->to;
                    Area_change_work.toTurn = exit->to.w;
                    Area_change_work.stage = exit->stage;
                    Area_change_work.area = exit->area;
                    Area_change_work.step = 0;
                    Area_change_work.effect = 0x15;
                    Area_change_work.fade = 2;
                    Sce_next_area_seek();
                    break;
                }
                exit++;
            }
        }
        break;
    case 3:
        if (Pl_talk_input_check((u8 *)player) != 0) {
            exit = *(Exit_80050C2C **)0x1F800050;
            /* The do/while (0) does nothing at run time. It only sets which registers the search uses. */
            do {
                while (exit->flags != -1) {
                    if (hit.at.x == exit->from.x && hit.at.y == exit->from.y && hit.at.z == exit->from.z
                        && ((hit.at.w - exit->from.w + 0x200) & 0x400) == 0) {
                        s32 side = ((hit.at.w + 0x200) / 0x400) & 3;

                        if (!(side == 0 && actor->z < hit.at.z)
                            && !(side == 1 && actor->x < hit.at.x)
                            && !(side == 2 && actor->z > hit.at.z)
                            && !(side == 3 && actor->x > hit.at.x)) {
                            if (Sce_exit_lock_message((u16 *)exit) != 0) {
                                break;
                            }
                            if (exit->flags & 0x8000) {
                                Area_change_work.from = hit.at;
                                Area_change_work.to = exit->to;
                                Area_change_work.fromTurn = exit->from.w;
                                Area_change_work.toTurn = exit->to.w;
                                Area_change_work.stage = exit->stage;
                                Area_change_work.area = exit->area;
                                Area_change_work.step = 0;
                                Area_change_work.effect = 0xA;
                                Area_change_work.fade = 2;
                                Obj_work_flag_change(0x56, 5);
                                Sce_flag_on(0x7B0);
                                Sce_next_area_seek();
                                break;
                            }
                            Sce_flag_on(0x7B1);
                            break;
                        }
                    }
                    exit++;
                }
            } while (0);
        }
        break;
    case 8:
        if (Pl_talk_input_check((u8 *)player) != 0) {
            exit = *(Exit_80050C2C **)0x1F800050;
            while (exit->flags != -1) {
                if (hit.at.x == exit->from.x && hit.at.y == exit->from.y && hit.at.z == exit->from.z) {
                    if (Sce_exit_lock_message((u16 *)exit) != 0) {
                        break;
                    }
                    Area_change_work.mode = 2;
                    Area_change_work.to = exit->to;
                    Area_change_work.toTurn = exit->to.w;
                    Area_change_work.stage = exit->stage;
                    Area_change_work.area = exit->area;
                    Area_change_work.step = 0;
                    Area_change_work.effect = 0x15;
                    Area_change_work.fade = 2;
                    Sce_next_area_seek();
                    break;
                }
                exit++;
            }
        }
        break;
    case 16:
        if (actor->airborne != 0) {
            break;
        }
        if (Sce_flag_test(0x60F) != 0) {
            actor->x += 8;
            actor->x_fixed += 0x80000;
        }
        break;
    case 32: case 33: case 34: case 35: case 36: case 37: case 38: case 39:
    case 42: case 43:
    case 48: case 49: case 50: case 51: case 52: case 53: case 54: case 55:
    case 57: case 58:
    case 60: case 61: case 62: case 63: case 64: case 65: case 66: case 67:
    case 69: case 70: case 71: case 72: case 73:
    case 85:
        if (Pl_talk_input_check((u8 *)player) != 0) {
            Talk_start(0, 0, 0, Map_msg_base_tbl[kind] + (param & 0xF));
        }
        break;
    case 97: case 98: case 99: case 100:
        if (Pl_talk_input_check((u8 *)player) != 0) {
            Talk_start(0, 0x10, 0, Map_msg_base_tbl[kind] + (param & 0xF));
        }
        break;
    case 44: case 45:
        if (Pl_talk_input_check((u8 *)player) != 0) {
            Talk_start(0, 0, 0, Map_msg_kind44_tbl[param & 0xF]);
        }
        break;
    case 47:
        if (Pl_talk_input_check((u8 *)player) != 0) {
            Talk_start(0, 0, 0, Map_msg_kind47_tbl[param & 0xF]);
        }
        break;
    case 56:
        if (Pl_talk_input_check((u8 *)player) != 0) {
            Talk_start(0, 0, 0, Map_msg_kind56_tbl[param & 0xF]);
        }
        break;
    case 59:
        if (Pl_talk_input_check((u8 *)player) != 0) {
            Talk_start(0, 0, 0, Map_msg_kind59_tbl[param & 0xF]);
        }
        break;
    case 68:
        if (Pl_talk_input_check((u8 *)player) != 0) {
            Talk_start(0, 0, 0, Map_msg_kind68_tbl[param & 0xF]);
        }
        break;
    case 80:
        if (Pl_talk_input_check((u8 *)player) != 0) {
            if ((param & 0xFF) == 0) {
                Talk_start(0, 0, 0, 6);
            } else if (Game_work.stage == 0xE) {
                if (Sce_flag_test(0x1E) != 0) {
                    break;
                }
                Sce_flag_on(0x608);
                break;
            } else {
                if (Sce_flag_test(0x27) != 0) {
                    break;
                }
                Sce_flag_on(0x605);
                break;
            }
        }
        break;
    case 82:
        if (Pl_talk_input_check((u8 *)player) != 0) {
            if ((param & 0xFF) == 0) {
                if (Sce_flag_test(0x44) != 0) {
                    break;
                }
                Talk_start(0, 0, 0, 0xC);
            } else {
                if (Sce_flag_test(0x49) != 0) {
                    break;
                }
                Talk_start(0, 0, 0, 0x11);
            }
        }
        break;
    case 83:
        if (Pl_talk_input_check((u8 *)player) != 0) {
            if ((param & 0xFF) != 0) {
                break;
            }
            if (Sce_flag_test(0x56) == 0) {
                Game_work.stage_var1_high |= 0x40;
            } else {
                Talk_start(0, 0, 0, 1);
            }
        }
        break;
    case 84:
        if (Pl_talk_input_check((u8 *)player) != 0) {
            Game_work.stage_vars |= 1 << param;
        }
        break;
    case 86:
        if (Pl_talk_input_check((u8 *)player) != 0) {
            if ((param & 0xFF) != 0) {
                break;
            }
            Talk_start(0, 0, 0, 0x1C);
        }
        break;
    case 96:
        if (Pl_talk_input_check((u8 *)player) != 0) {
            Talk_start(0, 0x10, 0, Map_msg_kind96_tbl[param & 0xF]);
        }
        break;
    }
    return kind;
}

/* Looks for a trigger slab (shape 0x100 and up) in the map cells around an object. Slabs with flag 0x8000 are tested
   at the point 64 units ahead, others at the object. On a hit writes the slab's centre, the object's yaw, the kind
   (high byte of the shape) and the flags word to found and returns 1; else zeroes kind and value and returns 0.
   body_box may be 0. Its y values are taken off twice, here and in Map_slab_shape_apply, so a trigger reaches further up
   and down than a wall. The footprint test is not given the shape, so shapes 0x25 to 0x55 test as their plain kind. */
s32 Map_trigger_find(void *arg, s32 *body_box, void *found) {
    typedef struct { s16 x, y, z, pad; } Pos_800514FC;
    typedef struct { u8 pad0[0x14]; Pos_800514FC pos; u8 pad1C[0x3A]; s16 yaw; } Actor_800514FC;
    typedef struct { s16 x, y, z, yaw, kind, value; } Found_800514FC;
    typedef struct { s32 x, z, y; } Margin_800514FC;
    typedef struct { s16 low, high; u16 shape, flags; } Slab_800514FC;
    typedef struct { s16 x0, x1, z0, z1; Slab_800514FC *slabs; s32 count; } Part_800514FC;
    typedef struct { s32 pad; Part_800514FC *turned; Part_800514FC *plain; } Model_800514FC;
    typedef struct { u16 x, y, z, attr; u32 model; } Cell_800514FC;
    typedef struct { s16 x0, x1, z0, z1, low, high; } Box_800514FC;
    extern s32 (*Map_shape_check_tbl[])();
    s32 Map_cell_id_get();
    void Map_slab_shape_apply();
    s32 Map_cells_near_get();
    void RotMatrixY();
    void ApplyMatrixSV();
    Pos_800514FC here;
    Pos_800514FC ahead;
    Pos_800514FC origin;
    Box_800514FC box;
    Pos_800514FC step;
    Pos_800514FC turned;
    s32 matrix[8];
    Cell_800514FC *cell;
    Model_800514FC *model;
    Part_800514FC *part;
    Slab_800514FC *slab;
    s32 yaw;
    s32 count;
    s32 cells;
    s32 type;

    ahead = ((Actor_800514FC *)arg)->pos;
    here = ahead;
    cells = Map_cells_near_get(&here, 0);
    matrix[1] = 0;
    matrix[2] = 0x1000;
    matrix[3] = 0;
    matrix[4] = 0x1000;
    matrix[5] = 0;
    matrix[6] = 0;
    matrix[7] = 0;
    yaw = ((Actor_800514FC *)arg)->yaw;
    matrix[0] = 0x1000;
    RotMatrixY(yaw, matrix);
    step.x = 0;
    step.y = 0;
    step.z = -0x40;
    ApplyMatrixSV(matrix, &step, &turned);
    ahead.x += turned.x;
    ahead.z += turned.z;
    if (body_box != 0) {
        ((Margin_800514FC *)0x1F800124)->x = body_box[0];
        ((Margin_800514FC *)0x1F800124)->z = body_box[1];
        ((Margin_800514FC *)0x1F800124)->y = body_box[2];
    } else {
        ((Margin_800514FC *)0x1F800124)->x = 0;
        ((Margin_800514FC *)0x1F800124)->z = 0;
        ((Margin_800514FC *)0x1F800124)->y = 0;
    }
    while (cells-- != 0) {
        type = Map_cell_id_get(((s16 *)0x1F800118)[cells]);
        if (type <= 0) {
            continue;
        }
        cell = &(*(Cell_800514FC **)0x1F80004C)[type];
        model = (Model_800514FC *)(cell->model & 0xFFFFFF);
        if (cell->attr & 0xFFF) {
            part = model->turned;
        } else {
            part = model->plain;
        }
        origin.x = cell->x;
        origin.y = cell->y;
        origin.z = cell->z;
        while (part->slabs != 0) {
            box.x0 = origin.x + part->x0;
            box.x1 = origin.x + part->x1;
            box.z0 = origin.z + part->z0;
            box.z1 = origin.z + part->z1;
            slab = part->slabs;
            if (slab->shape < 0x100) {
                part++;
                continue;
            }
            if (slab->flags & 0x8000) {
                *(Pos_800514FC *)0x1F8000C0 = ahead;
            } else {
                *(Pos_800514FC *)0x1F8000C0 = here;
            }
            if (Map_shape_check_tbl[(slab->shape & 0xF0) >> 4](&box) == 0) {
                part++;
                continue;
            }
            count = part->count;
            do {
                box.low = origin.y + slab->low - *(u16 *)0x1F80012E;
                box.high = origin.y + slab->high - *(u16 *)0x1F80012C;
                Map_slab_shape_apply(&box, *(u8 *)&slab->shape);
                if (*(s16 *)0x1F8000C2 > box.low && *(s16 *)0x1F8000C2 < box.high) {
                    ((Found_800514FC *)found)->x = origin.x + (part->x0 + part->x1) / 2;
                    ((Found_800514FC *)found)->y = origin.y + (slab->low + slab->high) / 2;
                    ((Found_800514FC *)found)->z = origin.z + (part->z0 + part->z1) / 2;
                    ((Found_800514FC *)found)->yaw = ((Actor_800514FC *)arg)->yaw;
                    ((Found_800514FC *)found)->kind = slab->shape >> 8;
                    ((Found_800514FC *)found)->value = slab->flags;
                    return 1;
                }
                slab++;
            } while (--count != 0);
            part++;
        }
    }
    ((Found_800514FC *)found)->kind = 0;
    ((Found_800514FC *)found)->value = 0;
    return 0;
}

/* Tests whether the player pressed the talk key this frame while standing, walking or turning, with no object
   already examined and Pl_arm_busy_check false. 0 for a null player. */
s32 Pl_talk_input_check(PLAYER_WORK *player) {
    s32 Pl_arm_busy_check();

    if (player != 0) {
        u32 action = player->act;
        s32 examined = (s32)player->examine_obj;
        u16 pressed = player->keys_pressed;

        if (examined == 0 && (action < 2 || action == 4)) {
            if ((player->key_examine & pressed) && !Pl_arm_busy_check()) {
                return 1;
            }
        }
    }
    return 0;
}

/* Tests whether the exit is locked (flag 0x7E0 for all exits, 0x7E0 + n for this one) and returns 1 if so. Unless the
   matching silent flag (0x7C0 + n) is on, also opens the exit's locked message. */
s32 Sce_exit_lock_message(u16 *exit) {
    s32 Sce_flag_test();
    void Talk_start();

    if (Sce_flag_test(0x7E0) == 0 && Sce_flag_test((*exit & 0x1F) | 0x7E0) == 0) {
        return 0;
    }
    if (Sce_flag_test(0x7C0) != 0 || Sce_flag_test((*exit & 0x1F) | 0x7C0) != 0) {
        return 1;
    }
    Talk_start(0, 0, 0, *(s16 *)&exit[2]);
    return 1;
}

/* Starts the scene an exit record asks for instead of the door, by its event number 1 to 3, and returns 1 if one
   started. Events 2 and 3 happen once; event 1 needs story phase 0 and flag 0x2C. */
s32 Sce_exit_event_try(s16 *exit) {
    typedef struct {
        u8 pad0[0x52];
        s8 story_phase;
    } Game_80051A78;
    extern Game_80051A78 Game_work;
    s32 Sce_flag_test();
    void Sce_flag_on();
    void Sce_event_start();

    switch (exit[1]) {
    case 0:
        break;
    case 1:
        if (Game_work.story_phase == 0) {
            if (Sce_flag_test(0x2C) != 0) {
                Sce_event_start(0x1B);
                return 1;
            }
            return 0;
        }
        break;
    case 2:
        if (Sce_flag_test(0x28) == 0) {
            Sce_flag_on(0x28);
            Sce_event_start(0x18);
            return 1;
        }
        break;
    case 3:
        if (Sce_flag_test(0x29) == 0) {
            Sce_flag_on(0x29);
            Sce_event_start(0x27);
            return 1;
        }
        break;
    }
    return 0;
}


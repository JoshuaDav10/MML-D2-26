#include "common.h"
#include "stage_actor_update.h"
#include "stage_talk_update.h"
#include "stage_flyer_update.h"
#include "stage_hop_actor.h"
#include "stage_spawn_actor.h"
#include "stage_npc.h"
#include "stage_npc_actor.h"
#include "stage_flying_actor.h"
#include "stage_anim_actor.h"
#include "auto_draft.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_801231D4[])(u8 *);
extern void (*D_80123490[])(u8 *);
extern void (*D_801239E8[])(u8 *);
extern void (*D_801245F0[])(u8 *);
extern void (*Npc_mode_tbl[])(u8 *);
extern void (*D_80124F28[])(u8 *);
extern void (*D_80124F78[])(u8 *);
extern void (*D_80125014[])(u8 *);
extern void (*D_80125070[])(u8 *);
extern void (*D_801250DC[])(u8 *);
extern void (*D_801250EC[])(u8 *);
extern void (*D_801250F8[])(u8 *);
extern void (*D_80125110[])(u8 *);
extern void (*D_80125124[])(u8 *);
extern void (*D_80125130[])(u8 *);
extern void (*D_8012513C[])(u8 *);
extern void (*D_80125164[])(u8 *);

extern u8 Stage_actor_tbl[];
extern u8 Stage_big_actor_tbl[];
extern u8 Stage_shot_tbl[];
extern u8 Stage_effect_tbl[];
extern u8 Stage_eve_work_tbl[];
extern u8 Stage_small_obj_tbl[];

/* Stores this stage's six kind tables (actor, big actor, shot, effect, event work, small object) in
   the scratchpad, where the object loops read them. */
void Stage_tables_set(void) {
    *(u8 **)0x1F800058 = Stage_actor_tbl;
    *(u8 **)0x1F80005C = Stage_big_actor_tbl;
    *(u8 **)0x1F800060 = Stage_shot_tbl;
    *(u8 **)0x1F800064 = Stage_effect_tbl;
    *(u8 **)0x1F800068 = Stage_eve_work_tbl;
    *(u8 **)0x1F80006C = Stage_small_obj_tbl;
}

#include "stage_area_picture.h"
extern s8 Game_area_no;
extern s8 Game_story_phase;
extern u8 Area_change_pos_from_list;
extern u8 Player_weapon_mode;
extern s32 D_80121EE4[];
extern s32 D_801220A0[];
extern s32 D_80122208[];
extern s32 D_80122220[][10];
extern u8 D_80122310[][8];
extern s32 D_801224F0[];
extern StageAreaPicture Map_area_grids[];
void Bg_init(s32);
void Obj_list_create(s32, s32);
void Area_look_load(void *, void *);
void func_8005DC10(s32);
void func_801006B8(void);

/* Loads and shows the picture for the current area. */
void Stage_area_enter(void) {
    s8 *current = &Game_area_no;
    s32 area;
    PictureScratch *scratch = (PictureScratch *)0x1F800040;
    u8 width, height, u, v;
    s32 image;
    s32 address = 0x8015C000;

    Bg_init(D_80121EE4[*current]);
    area = *current;
    width = Map_area_grids[area].w;
    scratch->width = width;
    height = Map_area_grids[area].h;
    scratch->height = height;
    u = Map_area_grids[area].x;
    scratch->u0 = u;
    v = Map_area_grids[area].y;
    scratch->u1 = width + u;
    scratch->v0 = v;
    scratch->v1 = height + v;
    image = Map_area_grids[area].image;
    scratch->address = address;
    scratch->image = image;
    if (Game_story_phase == 0 && area == 2) {
        Player_weapon_mode = 1;
    } else {
        Player_weapon_mode = 0;
    }
    current = &Game_area_no;
    *(s32 *)0x1F800050 = D_80122208[*current];
    Obj_list_create(D_801220A0[*current], *(s8 *)&Area_change_pos_from_list);
    Area_look_load(D_80122310[D_801224F0[*current]], D_80122220[*current]);
    func_8005DC10(0);
    func_801006B8();
}

extern u8 D_801226A4[];
extern u8 D_801226AC[][8];
extern s8 Sce_area_step;
s32 Sce_flag_test(M2C_UNK);
void Sce_actor_tbl_clear(void);
void Sce_exit_lock_set_list(u8 *, u8 *);

/* Loads the room's script, with extra ones for room 0 by story flag. */
void func_801006B8(void) {
    u8 *script;
    s8 *room;

    Sce_actor_tbl_clear();
    script = D_801226A4;
    room = &Game_story_phase;
    Sce_exit_lock_set_list(script, D_801226AC[*room]);
    if (*room == 0) {
        if (Sce_flag_test(1) != 0) {
            Sce_exit_lock_set_list(script, D_801226AC[13]);
        } else if (Sce_flag_test(2) != 0) {
            Sce_exit_lock_set_list(script, D_801226AC[12]);
        }
    }
    *(s32 *)&Sce_area_step = 0;
}

/* Runs the first event handler when flag 0x1FF is clear, else the table handler for the pair of indices. */
extern s32 (*D_80122650[])();
extern s32 *D_80122610[];
extern s32 Sce_area_work[];
extern s8 Game_area_no;
extern s8 Game_story_phase;

/* Each frame with no scene running: calls the area's own routine while story
   flag 0x1FF is clear, then the routine for this story phase and area once it
   is set. */
void Stage_event_check(void) {
    s32 *row;

    if (Sce_flag_test(0x1FF) == 0) {
        D_80122650[Game_area_no]((void *)Sce_area_work);
    }
    if (Sce_flag_test(0x1FF) != 0) {
        row = D_80122610[Game_story_phase];
        ((void (*)(void *))row[Game_area_no])((void *)Sce_area_work);
    }
}

extern u8 Scene_step;
extern u8 *D_8012BE94;
extern u8 *D_8012BE98;

/* Step the area's opening event from the story flags. */
void func_80100804(u8 *work) {
    u8 *event;

    switch (work[4]) {
    case 0:
        if (Sce_flag_test(0x47) != 0) {
            func_8010214C(1);
            work[4] = 0xFF;
        } else if (Sce_flag_test(2) != 0) {
            Sce_event_start(0x62);
            Sce_flag_on(0x47);
            work[4] = 0xFF;
        } else {
            func_8010214C(0);
            work[4] = 1;
        }
        break;
    case 1:
        event = D_8012BE94;
        event[3] = 1;
        event[4] = 3;
        *(s32 *)(event + 8) = 0;
        *(s32 *)(event + 0xC) = 0;
        event = D_8012BE98;
        event[4] = 3;
        event[3] = 0;
        *(s32 *)(event + 8) = 0;
        *(s32 *)(event + 0xC) = 0;
        work[4] = 2;
        break;
    case 2:
        if (Sce_flag_test(0x605) != 0) {
            Sce_event_start(0xD);
            Scene_step = 0;
            work[4] = 3;
        }
        break;
    }
}

M2C_UNK Sce_flag_on(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sce_event_start(M2C_UNK);
M2C_UNK func_801010E4(M2C_UNK *);
extern M2C_UNK D_8012271C;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100928(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        if (Sce_flag_test(0x2C) == 0) {
            if (Sce_flag_test(2) != 0) {
                func_801010E4(&D_8012271C);
            } else {
                Sce_flag_on(2);
                Sce_event_start(0xB);
            }
        }
        M2C_FIELD(arg0, u8 *, 4) = 0xFFU;
    }
}

M2C_UNK Sce_exit_lock_set(M2C_UNK, M2C_UNK, M2C_UNK);
u8 *Eve_work_alloc(void);

/* Runs the area's story event: plays messages as their flags come on. */
void func_801009AC(u8 *work) {
    u8 *spawned;

    switch (work[4]) {
    case 0:
        if (Sce_flag_test(0x641) == 0) {
            Sce_exit_lock_set(5, 1, 0);
            Sce_exit_lock_set(0, 1, 0);
            Sce_flag_on(0x620);
            Sce_event_start(0xF);
            spawned = Eve_work_alloc();
            if (spawned != NULL) {
                spawned[0] = 1;
                spawned[2] = 8;
            }
            work[4] = 1;
        } else {
            work[4] = 2;
        }
        break;
    case 1:
        if (Sce_flag_test(0x621) != 0) {
            Sce_event_start(0x10);
        } else if (Sce_flag_test(0x640) != 0) {
            if (Sce_flag_test(0x630) == 0) {
                Sce_flag_on(0x641);
                Sce_event_start(0x11);
            }
            work[4] = 2;
        }
        break;
    case 2:
        Sce_event_start(0x13);
        work[4] = 0xFF;
        break;
    }
}

M2C_UNK Sce_flag_on(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sce_event_start(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100ADC(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        if (Sce_flag_test(0x630) == 0) {
            Sce_flag_on(0x630);
            Sce_event_start(0x12);
        }
        M2C_FIELD(arg0, u8 *, 4) = 0xFFU;
    }
}

extern u8 D_80122668[];
s32 func_80048E18(void *);
void func_8010214C(s32);
M2C_UNK func_80102288(s8);

void func_80100B38(u8 *actor) {
    if (actor[4] == 0) {
        func_8010214C(2);
        actor[4] = 0xFF;
        if (func_80048E18(D_80122668) == 0x4B) {
            func_80102288(3);
        } else {
            func_80102288(2);
        }
    }
}

M2C_UNK Sce_flag_on(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sce_event_start(M2C_UNK);
M2C_UNK func_801010E4(M2C_UNK *);
extern M2C_UNK D_80123F4C;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100BA0(void *arg0) {
    M2C_UNK *var_a0;

    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        if (Sce_flag_test(0x13) == 0) {
            if (Sce_flag_test(0x10) != 0) {
                Sce_flag_on(0x13);
                Sce_event_start(0x1A);
            } else {
                if (Sce_flag_test(0x2C) != 0) {
                    var_a0 = &D_80123F4C;
                } else {
                    goto block_6;
                }
                goto block_7;
            }
        } else {
block_6:
            var_a0 = &D_8012271C;
block_7:
            func_801010E4(var_a0);
        }
        M2C_FIELD(arg0, u8 *, 4) = 0xFFU;
    }
}

M2C_UNK Sce_flag_on(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sce_event_start(M2C_UNK);
M2C_UNK func_801010E4(M2C_UNK *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100C44(void *arg0) {
    M2C_UNK *var_a0;

    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        if (Sce_flag_test(0x13) == 0) {
            if (Sce_flag_test(0x10) != 0) {
                Sce_flag_on(0x13);
                Sce_event_start(0x1A);
            } else {
                if (Sce_flag_test(0x2C) != 0) {
                    var_a0 = &D_80123F4C;
                } else {
                    goto block_6;
                }
                goto block_7;
            }
        } else {
block_6:
            var_a0 = &D_8012271C;
block_7:
            func_801010E4(var_a0);
        }
        M2C_FIELD(arg0, u8 *, 4) = 0xFFU;
    }
}

s32 func_80048E18(void *);
void func_8010214C(s32);
M2C_UNK func_80102288(s8);
extern u8 D_80122668[];
extern u8 D_80122678[];
/* One-time setup of the message state for this stage. */
void func_80100CE8(u8 *actor) {
    if (actor[4] == 0) {
        func_8010214C(3);
        if (func_80048E18(D_80122668) == 0x4B) {
            func_80102288(3);
        } else {
            func_80102288(2);
        }
        if (func_80048E18(D_80122678) != 0x4B) {
            func_80102288(5);
        }
        actor[4] = 0xFF;
    }
}

/* Area routine with nothing to do: it only marks its step as finished (0xFF). */
void func_80100D78(void *work) {
    if (M2C_FIELD(work, u8 *, 4) == 0) {
        M2C_FIELD(work, u8 *, 4) = 0xFFU;
    }
}

extern u8 D_80122680[];
/* One-time setup of the message state for this stage. */
void func_80100D94(u8 *actor) {
    if (actor[4] == 0) {
        func_8010214C(4);
        if (func_80048E18(D_80122668) == 0x4B) {
            func_80102288(5);
        } else {
            func_80102288(1);
        }
        if (func_80048E18(D_80122680) != 0x4B) {
            func_80102288(3);
        }
        actor[4] = 0xFF;
    }
}

/* One-time setup of the message state for this stage. */
void func_80100E24(u8 *actor) {
    if (actor[4] == 0) {
        func_8010214C(5);
        if (func_80048E18(D_80122668) == 0x4B) {
            func_80102288(5);
        } else {
            func_80102288(1);
        }
        if (func_80048E18(D_80122680) != 0x4B) {
            func_80102288(3);
        }
        actor[4] = 0xFF;
    }
}

/* One-time setup of the message state for this stage. */
void func_80100EB4(u8 *actor) {
    if (actor[4] == 0) {
        func_8010214C(6);
        if (func_80048E18(D_80122668) == 0x4B) {
            func_80102288(5);
        } else {
            func_80102288(1);
        }
        if (func_80048E18(D_80122680) != 0x4B) {
            func_80102288(3);
        }
        actor[4] = 0xFF;
    }
}

/* One-time setup of the message state for this stage. */
void func_80100F44(u8 *actor) {
    if (actor[4] == 0) {
        func_8010214C(7);
        if (func_80048E18(D_80122668) == 0x4B) {
            func_80102288(5);
        } else {
            func_80102288(1);
        }
        if (func_80048E18(D_80122680) != 0x4B) {
            func_80102288(3);
        }
        actor[4] = 0xFF;
    }
}

M2C_UNK Sce_flag_on(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sce_event_start(M2C_UNK);
extern s8 Game_story_phase;

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_80100FD4(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        if (Sce_flag_test(0x236) != 0) {
            Sce_flag_on(0x7E1);
            Sce_flag_on(0x7E3);
            Sce_flag_on(0x7E4);
            Sce_flag_on(0x7E5);
        }
        if (((Sce_flag_test(0x245) != 0) || (Sce_flag_test(0x243) != 0) || (Sce_flag_test(0x244) != 0)) && (Game_story_phase < 0xB)) {
            Sce_event_start(0x59);
        }
    }
    Sce_flag_on(0x1FF);
    return 0;
}

M2C_UNK Sce_flag_on(M2C_UNK);
void func_801011D8(u8 *spawn);
extern M2C_UNK D_80122688;

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_80101084(void) {
    if (Game_story_phase >= 2) {
        func_801011D8(&D_80122688);
    }
    Sce_flag_on(0x1FF);
    return 0;
}

/* Area routine that only sets story flag 0x1FF, so that the routine of the story phase runs. */
s32 func_801010C4(void) {
    Sce_flag_on(0x1FF);
    return 0;
}

u8 *Actor_alloc();
extern void *D_8012BEC8;
#include "stage_spawn_801010e4.h"
// Spawns the two objects described by the list and remembers them.
M2C_UNK func_801010E4(M2C_UNK *arg) {
    s32 i;
    void **slot = &D_8012BEC8;
    Spawn_801010E4 *spawn = (Spawn_801010E4 *)arg;

    for (i = 0; i < 2; spawn++, i++) {
        u8 *object = Actor_alloc();

        if (object != NULL) {
            slot[i] = object;
            object[0] = 1;
            object[2] = spawn->kind;
            object[4] = spawn->variant;
            object[3] = 1;
            *(s32 *)(object + 0x14) = *(s32 *)&spawn->x;
            *(s32 *)(object + 0xC) = spawn->param;
            *(u16 *)(object + 0x18) = spawn->z;
            *(u16 *)(object + 0x56) = spawn->angle;
            *(s32 *)(object + 0x1C) = *(s16 *)&spawn->x << 16;
            *(s32 *)(object + 0x20) = spawn->y << 16;
            *(s32 *)(object + 0x24) = spawn->z << 16;
        }
    }
}

/* Spawns an actor from a placement record. */
void func_801011D8(u8 *spawn) {
    u8 *actor = Actor_alloc();

    if (actor != 0) {
        actor[0] = 1;
        actor[2] = spawn[1];
        actor[4] = spawn[2];
        actor[3] = spawn[4];
        *(s32 *)(actor + 0x14) = *(s32 *)(spawn + 0xC);
        *(s32 *)(actor + 0xC) = *(s32 *)(spawn + 8);
        *(u16 *)(actor + 0x18) = *(u16 *)(spawn + 0x10);
        *(u16 *)(actor + 0x56) = *(u16 *)(spawn + 0x12);
        *(s32 *)(actor + 0x1C) = *(s16 *)(spawn + 0xC) << 16;
        *(s32 *)(actor + 0x20) = *(s16 *)(spawn + 0xE) << 16;
        *(s32 *)(actor + 0x24) = *(s16 *)(spawn + 0x10) << 16;
    }
}

extern void *D_8012BEC8;
extern void *D_8012BECC;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101294(void) {
    Actor_free(D_8012BEC8);
    Actor_free(D_8012BECC);
}

void func_8010130C(u8 *work);
void func_80101470(u8 *work);

/* Runs the setup step first and the update step afterwards. */
void Scene0B_main(u8 *work) {
    if (work[0x4] == 0) {
        func_8010130C(work);
    } else {
        func_80101470(work);
    }
}

#include "stage_w5_player_8010130c.h"
extern M2C_UNK *Sce_camera_script;
extern M2C_UNK D_80122744;
extern s32 D_80122894;
M2C_UNK Sce_camera_start(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK Sce_actor_spawn(M2C_UNK *);
M2C_UNK Sce_camera_move();
M2C_UNK Sce_cue_update();
s32 func_80042238(struct PL_WORK2 *);

/* Sets up the scene, then puts the player in place once they can act. */
void func_8010130C(u8 *work) {
    Player_8010130C *player = (Player_8010130C *)&Player_work;

    switch (work[5]) {
    case 0:
        Sce_camera_start(0, 0, 0);
        Sce_camera_script = (M2C_UNK *)D_80122894;
        *(M2C_UNK **)(work + 0xA4) = &D_80122744;
        Sce_actor_spawn(&D_8012271C);
        Sce_actor_spawn((M2C_UNK *)((u8 *)&D_8012271C + 0x14));
        D_8012BEC8 = *(void **)(work + 0x24);
        D_8012BECC = *(void **)(work + 0x28);
        work[0xA] = 0;
        work[0xB] = 0;
        *(s32 *)(work + 0xC) = 0;
        work[5]++;
    case 1:
        if (func_80042238((struct PL_WORK2 *)player) != 0) {
            player->mode = 3;
            player->step = 1;
            player->x = 0;
            player->y = -1;
            player->z = -0x8C;
            player->aimY = 0x800;
            player->aimX = 0;
            player->aimZ = 0;
            player->x448 = 0x30;
            player->flags |= 0x10;
            player->posX = player->x << 16;
            player->posY = player->y << 16;
            player->posZ = player->z << 16;
            work[5] = 0;
            work[4]++;
        }
        break;
    }
    Sce_camera_move();
    Sce_cue_update();
}

#include "stage_talk_event_80101470.h"

/* Event scene: two people talk to the player in turn, message by message. Can be skipped until its last part. */
void func_80101470(u8 *work) {
#define event ((TalkEvent_80101470 *)work)
#define MESSAGE_SHOWN (*(s32 *)Moji_flag & 0x8000000)
#define PLAYER_FLAGS (((UpdateActor *)&Player_work)->flags)
    extern s8 D_800C1B11;
    extern u8 D_80122754[];
    extern s32 D_80122898;
    extern s32 D_8012289C;
    extern s32 D_801228A0;
    extern s16 Screen_fade_state;
    extern s8 Camera_mode;
    extern s8 Player_place_anim;
    M2C_UNK Screen_fade_start(M2C_UNK);
    M2C_UNK Cd_xa_control(M2C_UNK, M2C_UNK, M2C_UNK);
    s32 Sce_skip_check();
    M2C_UNK Sce_cue_reset();
    void Actor_free(void *actor);
    M2C_UNK Draw_scale_1();
    M2C_UNK Camera_reset();
    M2C_UNK func_80042314(struct PL_WORK2 *);
    M2C_UNK func_80053AA4(M2C_UNK);

    switch (event->step) {
    case 0:
        event->script->run(event);
        if (D_800C1B11 == 2 && event->left->routine != 0 && event->right->routine != 0) {
            Sce_cue_reset();
            Sce_camera_script = (void *)D_80122894;
            event->script = (SceneStep_80101470 *)D_80122754;
            event->step++;
        }
        break;
    case 1:
        event->script->run(event);
        if (event->script->opcode == 0xFF) {
            event->step++;
        }
        break;
    case 2:
        MojiTaskExec2(0, 0xC);
        event->speaker = 1;
        event->step++;
        break;
    case 3:
        if (!MESSAGE_SHOWN) {
            Sce_cue_reset();
            Sce_camera_script = (void *)D_80122898;
            event->script = (SceneStep_80101470 *)D_80122754;
            event->step++;
        }
        break;
    case 4:
        PLAYER_FLAGS &= 0xFD;
        event->script->run(event);
        if (event->script->opcode == 0xFF) {
            event->step++;
        }
        break;
    case 5:
        MojiTaskExec2(0, 0xD);
        event->speaker = 2;
        event->step++;
        break;
    case 6:
        if (!MESSAGE_SHOWN) {
            Sce_cue_reset();
            Sce_camera_script = (void *)D_8012289C;
            event->script = (SceneStep_80101470 *)D_80122754;
            event->step++;
        }
        break;
    case 7:
        PLAYER_FLAGS |= 2;
        event->script->run(event);
        if (event->script->opcode == 0xFF) {
            event->step++;
        }
        break;
    case 8:
        MojiTaskExec2(0, 0xE);
        event->speaker = 1;
        event->step++;
        break;
    case 9:
        if (!MESSAGE_SHOWN) {
            event->step++;
        }
        break;
    case 10:
        MojiTaskExec2(0, 0xF);
        event->speaker = 2;
        event->step++;
        break;
    case 11:
        if (!MESSAGE_SHOWN) {
            event->step++;
        }
        break;
    case 12:
        MojiTaskExec2(0, 0x10);
        event->speaker = 1;
        event->step++;
        break;
    case 13:
        if (!MESSAGE_SHOWN) {
            Sce_cue_reset();
            Sce_camera_script = (void *)D_801228A0;
            event->script = (SceneStep_80101470 *)D_80122754;
            event->step++;
        }
        break;
    case 14:
        event->script->run(event);
        if (event->script->opcode == 0xFF) {
            event->step++;
        }
        break;
    case 15:
        MojiTaskExec2(0, 0x11);
        event->speaker = 2;
        event->step++;
        break;
    case 16:
        if (!MESSAGE_SHOWN) {
            Player_place_anim = 0;
            Sce_cue_reset();
            Sce_camera_script = (void *)D_80122894;
            event->script = (SceneStep_80101470 *)D_80122754;
            event->step++;
        }
        break;
    case 17:
        event->script->run(event);
        if (event->script->opcode == 0xFF) {
            event->step++;
        }
        break;
    case 18:
        MojiTaskExec2(0, 0x12);
        event->speaker = 1;
        event->step++;
        break;
    case 19:
        event->flags |= 0x80;
        if (!MESSAGE_SHOWN) {
            event->step = 21;
        }
        break;
    case 20:
        if (Screen_fade_state == 0) {
            Screen_fade_start(1);
            event->step++;
        }
        break;
    case 21:
        if (Screen_fade_state == 0) {
            event->step++;
        }
        break;
    case 22:
        ((void (*)(void *))func_80042314)(&Player_work);
        Draw_scale_1();
        Camera_mode = 1;
        Camera_reset();
        Actor_free(event->left);
        Actor_free(event->right);
        func_801010E4(&D_8012271C);
        event->active = 0;
        break;
    }
    if (*(s32 *)Moji_flag & 0x200000) {
        if (event->speaker == 1) {
            event->left->action = 8;
            event->left->prevAction = 0xFF;
        } else if (event->speaker == 2) {
            event->right->action = 8;
            event->right->prevAction = 0xFF;
        }
    }
    if (Sce_skip_check() && !(event->flags & 0x80)) {
        Screen_fade_start(9);
        if (MESSAGE_SHOWN) {
            func_80053AA4(0);
            Cd_xa_control(0, 1, 0);
        }
        event->step = 20;
        event->flags |= 0x81;
    }
#undef event
#undef MESSAGE_SHOWN
#undef PLAYER_FLAGS
}

M2C_UNK Sce_camera_move();
M2C_UNK Sce_cue_update();

/* A cue routine that only keeps the scene going: runs the scene's camera
   script for this frame, then advances the cue clocks. */
void func_80101A38(void) {
    Sce_camera_move();
    Sce_cue_update();
}

#include "stage_w6_slot.h"
extern void (*D_801228A8[])(void);
extern W6Slot101A60 w6Slots101A60[] asm("D_8012B990");

/* Runs the state handler and then every active slot. */
void Scene0D_main(u8 *actor) {
    W6Slot101A60 *slot;

    D_801228A8[actor[4]]();
    for (slot = w6Slots101A60; slot < w6Slots101A60 + 8; slot++) {
        if (slot->flags & 1) {
            slot->run(slot);
        }
    }
}

extern s16 Screen_fade_state;
extern s8 Camera_mode;
extern s16 Area_change_pos;
extern s16 Area_change_pos_y;
extern s16 Area_change_pos_z;
extern s16 Area_change_heading;
extern s8 Area_change_state;
extern u8 Area_change_stage_no;
extern u8 Area_change_area_no;
extern u8 Area_change_fade_in;
extern u8 Area_change_fade_out;
extern M2C_UNK D_80123130[];
extern M2C_UNK D_80123140[];
M2C_UNK Sce_flag_off(M2C_UNK);
M2C_UNK Screen_fade_start(M2C_UNK);
M2C_UNK Cd_xa_control(M2C_UNK, M2C_UNK, M2C_UNK);
s32 Sce_skip_check();
M2C_UNK Sce_cue_reset();
M2C_UNK func_80042314(struct PL_WORK2 *);
void func_80102238(void);
void func_80102388(u8 arg0, u8 arg1);
void func_801023D0(s32 arg0);
void func_801023F4(void);
void MojiTaskKill(void);
void Sound_effect_off_all(void);
void func_80063BA8(void);

typedef struct {
    u8 kind;
    void (*update)(u8 *);
} TalkStep_80101AF4;

/* Runs a scripted talk: opens the text and its three pictures, waits for the end, then leaves the room. */
void func_80101AF4(u8 *work) {
    struct PL_WORK2 *player = &Player_work;

    switch (work[6]) {
    case 0:
        if (func_80042238(player)) {
            Sce_cue_reset();
            Sce_camera_start(0, 0, 0);
            Sce_camera_script = D_80123140;
            *(M2C_UNK **)(work + 0xA4) = D_80123130;
            MojiTaskExec2(0, 0xA);
            Sce_flag_off(0x607);
            Sce_flag_off(0x608);
            Sce_flag_off(0x609);
            Sce_flag_off(0x604);
            func_801023F4();
            func_80102388(0, 0);
            func_80102388(1, 1);
            func_80102388(2, 2);
            work[6]++;
        }
        break;
    case 1:
        if (!(*(s32 *)Moji_flag & 0x08000000)) {
            Sce_flag_on(0x608);
            work[6]++;
        }
        break;
    case 2:
        if (Sce_flag_test(0x604)) {
            Sce_flag_off(0x604);
            Screen_fade_start(0xA);
            work[6]++;
        }
        break;
    case 3:
        if (Screen_fade_state == 0) {
            func_801023D0(0);
            func_801023D0(1);
            func_801023D0(2);
            func_80102238();
            Area_change_state = 2;
            Area_change_stage_no = 6;
            Area_change_area_no = 1;
            Area_change_pos = 0;
            Area_change_pos_y = 0;
            Area_change_pos_z = 0;
            Area_change_heading = 0;
            Area_change_pos_from_list = 0;
            Area_change_fade_out = 0xFF;
            Area_change_fade_in = 2;
            Camera_mode = 1;
            func_80042314(player);
            work[0] = 0;
        }
        break;
    }
    if (work[6] != 0) {
        if ((*(TalkStep_80101AF4 **)(work + 0xA4))->kind != 0xFF) {
            (*(TalkStep_80101AF4 **)(work + 0xA4))->update(work);
        }
        if (work[6] != 0 && work[6] < 3U && Sce_skip_check()) {
            MojiTaskKill();
            func_80063BA8();
            Cd_xa_control(0, 1, 0);
            Sound_effect_off_all();
            Sce_flag_on(0x604);
            work[6] = 2;
        }
    }
}

RODATA_FILE(01);
M2C_UNK Vec_fixed_to_short(void *, void *);

/* Places the player for the scene, then on flag 0x607 runs two waits, turning the player during the second. */
void func_80101DAC(u8 *work) {
    u8 *player = (u8 *)&Player_work;

    switch (*(s8 *)(work + 2)) {
    case 0:
        work[2]++;
    case 1:
        player[8] = 3;
        player[9] = 1;
        *(s32 *)(player + 0x428) = 0x2580000;
        *(s32 *)(player + 0x42C) = 0xFCFF0000;
        *(s32 *)(player + 0x430) = 0x8340000;
        player[0xBD] |= 0x10;
        Vec_fixed_to_short(player + 0x428, player + 0x438);
        *(s16 *)(player + 0x440) = 0;
        *(s16 *)(player + 0x442) = 0x990;
        *(s16 *)(player + 0x444) = 0;
        player[0x448] = 0x30;
        work[2]++;
        break;
    case 2:
        if (Sce_flag_test(0x607)) {
            Sce_flag_off(0x607);
            *(s16 *)(work + 8) = 0x20;
            work[2]++;
        }
        break;
    case 3:
        if (--*(s16 *)(work + 8) == 0) {
            player[0x448] = 0xD;
            *(s16 *)(work + 8) = 0x10;
            work[2]++;
        }
        break;
    case 4:
        if (--*(s16 *)(work + 8) == 0) {
            player[0x448] = 0x30;
            Sce_flag_off(0x608);
            work[2]++;
        } else {
            *(s16 *)(player + 0x442) = (*(s16 *)(player + 0x442) - 0x30) & 0xFFF;
        }
        break;
    case 5:
        break;
    }
}

/* Directs the partner actor through a talk scene, one step for each time flag 0x608 is raised. */
void func_80101F1C(u8 *work) {
    u8 *partner = D_8012BE94;

    switch (*(s8 *)(work + 2)) {
    case 0:
        *(s16 *)(partner + 0x56) = 0x200;
        work[2]++;
        break;
    case 1:
        if (Sce_flag_test(0x608)) {
            Sce_flag_off(0x608);
            Sce_flag_on(0x607);
            partner[9] = 3;
            *(s16 *)(partner + 0xA) = 0;
            partner[0xD] = 0;
            work[2]++;
        }
        break;
    case 2:
        if (Sce_flag_test(0x608)) {
            Sce_flag_off(0x608);
            Sce_flag_off(0x607);
            partner[9] = 3;
            *(s16 *)(partner + 0xA) = 0;
            partner[0xD] = 1;
            *(s16 *)(partner + 0x56) = 0;
            work[2]++;
        }
        break;
    case 3:
        if (Sce_flag_test(0x608)) {
            Sce_flag_off(0x608);
            partner[9] = 1;
            *(s16 *)(partner + 0xA) = 0;
            MojiTaskExec2(0, 0xB);
            work[2]++;
        }
        break;
    case 4:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            Sce_flag_on(0x604);
            work[2]++;
        }
        break;
    }
}

/* Waits, signals the partner object, then waits for flag 0x609. */
void func_8010205C(u8 *actor)
{
    u8 *partner = D_8012BE98;

    switch (*(s8 *)(actor + 2)) {
    case 0:
        *(u16 *)(actor + 8) = 0x258;
        actor[2]++;
    case 1:
        if (--*(s16 *)(actor + 8) == 0) {
            partner[9] = 2;
            *(s16 *)(partner + 0xA) = 0;
            actor[2]++;
        }
        break;
    case 2:
        if (Sce_flag_test(0x609)) {
            Sce_flag_off(0x609);
            actor[2]++;
        }
        break;
    }
}

M2C_UNK Sce_camera_move();
M2C_UNK Sce_cue_update();

/* A cue routine that only keeps the scene going: runs the scene's camera
   script for this frame, then advances the cue clocks. */
void func_80102124(void) {
    Sce_camera_move();
    Sce_cue_update();
}

/* Releases the listed textures and marks their slots. */
#include "stage_list_8010214c.h"
extern List8010214C D_80123194[];
extern u8 *Scene_actors[];
extern u8 *D_8012BE88[];
extern s32 D_801228A4;

void func_8010214C(s32 arg0) {
    List8010214C *list = &D_80123194[(s8)arg0];
    s16 i;
    s32 id;
    u8 *object;

    for (i = 0; i < list->count; i++) {
        id = list->items[i].id;
        Sce_actor_spawn((M2C_UNK *)&list->items[i]);
        object = D_8012BE88[id] = Scene_actors[id];
        object[6] &= 0xDF;
        D_801228A4 |= 0x80000000U >> id;
    }
}

M2C_UNK func_80102288(s8);
extern s32 D_801228A4;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102238(void) {
    s8 var_s0;

    var_s0 = 0;
    if (D_801228A4 != 0) {
        do {
            func_80102288(var_s0);
            var_s0 += 1;
        } while (D_801228A4 != 0);
    }
}

s32 Obj_class_from_id();

/* Runs the start routine of slot n when its bit is set in the waiting mask, then clears that bit. */
M2C_UNK func_80102288(n) s8 n; {
    u8 *entry;

    if (D_801228A4 & (0x80000000U >> n)) {
        entry = D_8012BE88[n];
        switch (((s32 (*)(u8))Obj_class_from_id)(entry[1])) {
        case 0x20:
            entry[8] = 2;
            (*(void (****)())0x1F800058)[entry[2]][entry[4]](entry);
            break;
        case 0x60:
            entry[8] = 2;
            (*(void (***)())0x1F800060)[entry[2]](entry);
            break;
        }
        D_801228A4 &= ~(0x80000000U >> n);
    }
}

typedef struct { u8 flags; u8 pad1; u8 b2, b3; void *run; u8 pad8[4]; } Slot80102388;
extern s32 D_80123188[];
extern Slot80102388 gSlots80102388[] asm("D_8012B990");
/* Starts task slot arg0 on routine arg1. */
void func_80102388(u8 arg0, u8 arg1) {
    Slot80102388 *slot;

    slot = &gSlots80102388[arg0];
    slot->flags = 1;
    slot->b2 = 0;
    slot->b3 = 0;
    slot->run = *(void **)&D_80123188[arg1];
}

typedef struct { u8 flags; u8 pad[0xB]; } Slot1023D0;
extern Slot1023D0 D_8012B990[];

/* Stops a scene task slot. */
void func_801023D0(s32 slotNo) {
    D_8012B990[slotNo & 0xFF].flags = 0;
}

#ifndef STAGE_TASK_SLOT_H
#define STAGE_TASK_SLOT_H
#include "types.h"
typedef struct StageTaskSlot {
    u8 flags;
    u8 pad01[3];
    void (*run)(struct StageTaskSlot *);
    u8 pad08[4];
} StageTaskSlot;
#endif

/* Empties the eight scene task slots and writes each one's number in it. The store after the loop is the
   original's: it clears one byte just past the last slot. The do/while(0) is there for the match. */
void func_801023F4(void) {
    s32 i = 0;
    StageTaskSlot *slot = D_8012B990;

    for (; i < 8; i++) {
        slot->flags = 0;
        slot->pad01[0] = i;
        slot->pad01[1] = 0;
        slot->pad01[2] = 0;
        slot++;
    }
    do { slot->flags = 0; } while (0);
}

/* Scene 0x08: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene0F_main(u8 *scene) {
    D_801231D4[scene[0x4]](scene);
}

RODATA_FILE(02);
/* Sets up the scene, places the player on its mark, starts the area change and hands over to the next step. */
void func_8010246C(u8 *work) {
    u8 *player = (u8 *)&Player_work;
    extern u16 Pad_script_held;
    extern s16 D_800AD146;
    extern M2C_UNK D_801231E0[];
    extern M2C_UNK D_801231F4[];
    extern M2C_UNK D_80123240[];
    extern M2C_UNK D_80123250[];
    extern M2C_UNK D_80123468[];
    M2C_UNK Cd_xa_play();
    s32 Cd_reading_check();
    M2C_UNK Sce_cue_reset();

    switch (work[5]) {
    case 0:
        Sce_camera_start(0, 0, 0);
        Sce_camera_script = D_801231F4;
        *(M2C_UNK **)(work + 0xA4) = D_80123240;
        *(s32 *)(work + 0xC) = 0;
        work[0xA] = 0;
        work[5]++;
        /* fallthrough */
    case 1:
        if (func_80042238((struct PL_WORK2 *)player) != 0) {
            player[8] = 3;
            player[9] = 1;
            *(s16 *)(player + 0x438) = 0;
            *(s16 *)(player + 0x43A) = -1;
            *(s16 *)(player + 0x43C) = -0x2580;
            *(s16 *)(player + 0x440) = 0;
            *(s16 *)(player + 0x442) = 0x800;
            *(s16 *)(player + 0x444) = 0;
            player[0x448] = 0x30;
            Pad_script_held = 0;
            player[0xBD] |= 0x10;
            *(s32 *)(player + 0x428) = *(s16 *)(player + 0x438) << 16;
            *(s32 *)(player + 0x42C) = *(s16 *)(player + 0x43A) << 16;
            *(s32 *)(player + 0x430) = *(s16 *)(player + 0x43C) << 16;
            Sce_actor_spawn(D_801231E0);
            work[5]++;
        }
        break;
    case 2:
        player[9]++;
        work[5]++;
        break;
    case 3:
        D_800AD146 = 0x6E;
        player[0xBD] |= 0x20;
        Cd_xa_play(0xB000A);
        work[5]++;
        break;
    case 4:
        if (Cd_reading_check() != 0) {
            Sce_cue_reset();
            Sce_camera_script = D_80123250;
            *(M2C_UNK **)(work + 0xA4) = D_80123468;
            work[5] = 0;
            work[4]++;
        }
        break;
    }
    Sce_camera_move();
    Sce_cue_update();
}

s32 Sce_skip_check();
M2C_UNK Sce_cue_update();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010263C(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 8) != 0xFF) {
        if (Sce_skip_check() != 0) {
            M2C_FIELD(arg0, s8 *, 0xA) = 1;
            M2C_FIELD(arg0, s8 *, 5) = 0;
            M2C_FIELD(arg0, u8 *, 4) = (u8) (M2C_FIELD(arg0, u8 *, 4) + 1);
        }
        M2C_FIELD(M2C_FIELD(arg0, void **, 0xA4), M2C_UNK (**)(void *), 4)(arg0);
    } else {
        M2C_FIELD(arg0, s8 *, 5) = 1;
        M2C_FIELD(arg0, u8 *, 4) = (u8) (M2C_FIELD(arg0, u8 *, 4) + 1);
    }
    Sce_cue_update();
}

extern u8 Sound_fade_bits;
extern u8 Player_mode;
extern u8 Player_action;
extern u8 Player_status_flag;
extern s32 Player_place_x_fixed;
extern s32 Player_place_y_fixed;
extern s32 Player_place_z_fixed;
extern s16 Player_place_x;
extern s16 Player_place_y;
extern s16 Player_place_z;
extern s16 Player_place_rot_x;
extern s16 Player_place_heading;
extern s16 Player_place_rot_z;
extern s8 Player_place_anim;
M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);
void Actor_free(void *actor);
M2C_UNK Draw_scale_1();
M2C_UNK Camera_reset();

/* Scene step: places the player at the start point, shows a message, then plays a sound and ends. */
void func_801026CC(u8 *scene) {
    switch (scene[5]) {
    case 0:
        Draw_scale_1();
        Player_mode = 3;
        Player_action = 1;
        Player_place_x = -0x72D;
        Player_place_y = -0x301;
        Player_place_z = 0x9D;
        Player_place_x_fixed = -0x72D << 16;
        Player_place_y_fixed = -0x301 << 16;
        Player_place_z_fixed = 0x9D << 16;
        Player_place_rot_x = 0;
        Player_place_heading = 0xA08;
        Player_place_rot_z = 0;
        Player_place_anim = 0;
        Player_status_flag |= 0x10;
        scene[5]++;
        break;
    case 1:
        Cd_xa_control(0, 1, 0);
        Actor_free(*(void **)(scene + 0x24));
        func_80042314(&Player_work);
        if (scene[0xA] != 0) {
            Camera_mode = 1;
            Camera_reset();
        }
        scene[5]++;
        break;
    case 2:
        if (Sound_fade_bits == 0) {
            MojiTaskExec2(0, 0xB);
            scene[5]++;
        }
        break;
    case 3:
        if (!(*(u32 *)Moji_flag & 0x8000000)) {
            Sound_call(9, 0, 0);
            scene[5]++;
        }
        break;
    case 4:
        scene[0] = 0;
        break;
    }
}

M2C_UNK Sce_camera_move();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102878(void) {
    Sce_camera_move();
}

M2C_UNK Sce_camera_move();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102898(void) {
    Sce_camera_move();
}

extern u16 D_800B52D4;
extern u16 Pad_script_held;

/* Copies the buttons once the timer has passed, then runs the common update. */
void func_801028B8(u8 *work) {
    u16 *buttons = &Pad_script_held;

    *buttons = 0;
    if (*(s32 *)(work + 0x10) >= 0x131) {
        *buttons = D_800B52D4;
    }
    Sce_camera_move();
}

extern s8 Camera_mode;
extern u8 Player_status_flag;
extern s32 Player_place_x_fixed;
extern s32 Player_place_y_fixed;
extern s32 Player_place_z_fixed;
extern s16 Player_place_x;
extern s16 Player_place_y;
extern s16 Player_place_z;
extern s16 Player_place_rot_x;
extern s16 Player_place_heading;
extern s16 Player_place_rot_z;
M2C_UNK Camera_reset();

/* Sets the camera on the first frame and relays the pad during the opening. */
void func_80102908(u8 *actor) {
    u8 *player = (u8 *)&Player_work;
    u16 *pad;

    if (*(s32 *)(actor + 0x10) == 0) {
        Player_place_x = -0x804;
        Player_place_y = -1;
        Player_place_z = -0xE20;
        Player_place_x_fixed = 0xF7FC0000;
        Player_place_y_fixed = 0xFFFF0000;
        Player_place_z_fixed = 0xF1E00000;
        Player_place_rot_x = 0;
        Player_place_heading = 0x800;
        Player_place_rot_z = 0;
        Player_status_flag |= 0x10;
    } else if (*(s32 *)(actor + 0x10) == 1) {
        Camera_mode = 1;
        Camera_reset();
    }
    pad = &Pad_script_held;
    *pad = 0;
    if (*(s32 *)(actor + 0x10) < 0x78) {
        *pad = *(u16 *)(player + 0x124);
        if ((u32)(*(s32 *)(actor + 0x10) - 0x69) < 0xD) {
            *pad |= *(u16 *)(player + 0x12A);
        }
    }
}

/* Scene 0x08: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene10_main(u8 *scene) {
    D_80123490[scene[0x4]](scene);
}

/* Picks the event variant from the story flags once the player is in place. */
void func_80102A70(u8 *actor) {
    if (func_80042238(&Player_work) != 0) {
        if (Sce_flag_test(0x626) != 0) {
            actor[0xB] = 4;
            actor[4] = 4;
            actor[5] = 0;
        } else {
            if (Sce_flag_test(0x622) != 0 && Sce_flag_test(0x62A) == 0) {
                Sce_flag_on(0x62A);
                actor[0xB] = 0;
            } else {
                if (Sce_flag_test(0x623) != 0) {
                    actor[0xB] = 1;
                }
                if (Sce_flag_test(0x624) != 0) {
                    actor[0xB] = 2;
                }
                if (Sce_flag_test(0x625) != 0) {
                    actor[0xB] = 3;
                }
            }
            actor[4] = 1;
            actor[5] = 0;
        }
    }
}

extern u8 Player_mode;
extern u8 Player_action;
extern s32 D_801238CC[];
extern s32 D_801238E0[];
extern s32 D_801238F4[];
M2C_UNK Cd_xa_play(M2C_UNK);
s32 Cd_reading_check();

/* Load the area's data and hand control back. */
void func_80102B3C(u8 *work) {
    u8 *player = (u8 *)&Player_work;

    switch (work[5]) {
    case 0:
        Cd_xa_play(D_801238F4[work[0xB]]);
        work[5]++;
        break;
    case 1:
        if (Cd_reading_check() != 0) {
            Sce_camera_start(0, 0, 0);
            Sce_camera_script = (M2C_UNK *)D_801238CC[work[0xB]];
            *(s32 *)(work + 0xA4) = D_801238E0[work[0xB]];
            *(s32 *)(work + 0xC) = 0;
            Player_mode = 3;
            Player_action = 0;
            player[0] &= 0xFD;
            work[0xA] = 0;
            Sce_camera_move();
            Sce_cue_update();
            work[5] = 0;
            work[4]++;
        }
        break;
    }
}

s32 Sce_skip_check();
M2C_UNK Sce_camera_move();
M2C_UNK Sce_cue_update();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102C5C(void *arg0) {
    u8 temp_v1;

    if (Sce_skip_check() != 0) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) | 1);
    }
    if ((M2C_FIELD(arg0, u8 *, 8) == 0xFF) || ((temp_v1 = M2C_FIELD(arg0, u8 *, 0xA), ((temp_v1 & 1) != 0)) && !(temp_v1 & 0x80))) {
        M2C_FIELD(arg0, s8 *, 5) = 0;
        M2C_FIELD(arg0, u8 *, 4) = (u8) (M2C_FIELD(arg0, u8 *, 4) + 1);
    }
    Sce_camera_move();
    Sce_cue_update();
}

M2C_UNK Sce_flag_off(M2C_UNK);
M2C_UNK Cd_xa_control(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK Draw_scale_1();
M2C_UNK Camera_reset();
M2C_UNK func_80042314(struct PL_WORK2 *);
extern s8 Camera_mode;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102CE8(s8 *arg0) {
    Cd_xa_control(0, 1, 0);
    Draw_scale_1();
    func_80042314(&Player_work);
    Camera_mode = 1;
    Camera_reset();
    Sce_flag_off(0x621);
    *arg0 = 0;
}
/* Warning: struct PL_WORK2 is not defined (only forward-declared) */

extern s8 Player_place_anim;
M2C_UNK Obj_work_flag_change(M2C_UNK, M2C_UNK);
extern M2C_UNK D_801234AC;
M2C_UNK Sce_file_load(M2C_UNK, M2C_UNK, M2C_UNK);

/* Sets up the camera and player state for an event scene. */
void func_80102D54(u8 *work) {
    u8 *player;

    Obj_work_flag_change(0x1A, 0x80);
    Sce_camera_start(0, 0, 0);
    Sce_camera_script = (M2C_UNK *)D_801238CC[work[0xB]];
    *(s32 *)(work + 0xA4) = D_801238E0[work[0xB]];
    *(s32 *)(work + 0xC) = 0;
    player = (u8 *)&Player_work;
    Player_mode = 3;
    Player_action = 1;
    Player_place_x = 0x200;
    Player_place_y = -1;
    Player_place_x_fixed = 0x2000000;
    Player_place_y_fixed = -0x10000;
    Player_place_z = 0;
    Player_place_z_fixed = 0;
    Player_place_rot_x = 0;
    Player_place_heading = 0x800;
    Player_place_rot_z = 0;
    Player_place_anim = 0;
    *player &= 0xFD;
    Player_status_flag |= 0x10;
    Sce_actor_spawn(&D_801234AC);
    work[0xA] = 0x80;
    Sce_file_load(0x60, 0, 1);
    work[5] = 0;
    work[4]++;
    Sce_camera_move();
    Sce_cue_update();
}

s32 Sce_skip_check();
M2C_UNK Sce_camera_move();
M2C_UNK Sce_cue_update();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80102EB8(void *arg0) {
    u8 temp_v1;

    if (Sce_skip_check() != 0) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) | 1);
    }
    if ((M2C_FIELD(arg0, u8 *, 8) == 0xFF) || ((M2C_FIELD(M2C_FIELD(arg0, void **, 0xA4), M2C_UNK (**)(void *), 4)(arg0), temp_v1 = M2C_FIELD(arg0, u8 *, 0xA), ((temp_v1 & 1) != 0)) && !(temp_v1 & 0x80))) {
        M2C_FIELD(arg0, s8 *, 5) = 0;
        M2C_FIELD(arg0, u8 *, 4) = (u8) (M2C_FIELD(arg0, u8 *, 4) + 1);
    }
    Sce_camera_move();
    Sce_cue_update();
}

#include "stage_pos_80102f5c.h"
M2C_UNK Big_actor_free(void *);
M2C_UNK Camera_return_from_last();
M2C_UNK func_801188E4(void *);

void func_80102F5C(u8 *actor) {
    Mover80102F5C *mover = *(Mover80102F5C **)(actor + 0x24);

    Cd_xa_control(0, 1, 0);
    Draw_scale_1();
    Camera_mode = 1;
    if (actor[0xA] & 1) {
        *(u8 *)&Player_work |= 2;
        mover->x = 0x200;
        mover->y = -0x4B0;
        mover->z = 0x800;
        mover->angle = 0;
        mover->fx = mover->x << 16;
        mover->fy = mover->y << 16;
        mover->fz = mover->z << 16;
        Camera_reset();
    } else {
        Camera_return_from_last();
    }
    func_80042314(&Player_work);
    Sce_flag_off(0x621);
    func_801188E4(mover);
    Big_actor_free(mover);
    actor[0] = 0;
}

extern u8 Sound_fade_bits;
s32 Cd_read_sync2();
M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK Sce_cue_next();
// Plays the sound, waits for the load and the timer, then finishes.
void func_8010305C(u8 *work) {
    switch (work[6]) {
    case 0:
        if (Sound_fade_bits == 0) {
            Sound_call(0xA, 0, 0);
            work[6]++;
        }
        break;
    case 1:
        if (Cd_read_sync2() == 0 && *(s32 *)(work + 0x10) >= 0x65) {
            Cd_xa_play(0x20000013);
            work[6]++;
        }
        break;
    case 2:
        if (Cd_reading_check() != 0) {
            work[6] = 0;
            Sce_cue_next();
        }
        break;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010313C(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 2) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) & 0x7F);
    }
}

/* Places the linked object at its start position. */
void func_80103164(u8 *actor) {
    u8 *target;

    if (*(s32 *)(actor + 0x10) == 0) {
        target = *(u8 **)(actor + 0x24);
        *(s16 *)(target + 0x14) = -0x6E0;
        *(s16 *)(target + 0x16) = -0x640;
        *(s16 *)(target + 0x18) = 0x20D0;
        *(s16 *)(target + 0x56) = 0xF80;
        *(s32 *)(target + 0x1C) = *(s16 *)(target + 0x14) << 16;
        *(s32 *)(target + 0x20) = *(s16 *)(target + 0x16) << 16;
        *(s32 *)(target + 0x24) = *(s16 *)(target + 0x18) << 16;
    }
}

/* On the first frame, hides the player and places the linked object. */
void func_801031C4(u8 *actor) {
    u8 *object;

    if (*(s32 *)(actor + 0x10) == 0) {
        *(u8 *)&Player_work |= 2;
        object = *(u8 **)(actor + 0x24);
        *(s16 *)(object + 0x14) = 0x200;
        *(s16 *)(object + 0x16) = -0x708;
        *(s16 *)(object + 0x18) = 0x800;
        *(s16 *)(object + 0x56) = 0;
        *(s32 *)(object + 0x1C) = *(s16 *)(object + 0x14) << 16;
        *(s32 *)(object + 0x20) = *(s16 *)(object + 0x16) << 16;
        *(s32 *)(object + 0x24) = *(s16 *)(object + 0x18) << 16;
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80103238(void) {
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103240(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 8) = 2;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x59) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 8) = 1;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103280(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0xF) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x2C), s8 *, 8) = 2;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x1E) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 8) = 5;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x37) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 8) = 3;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x3B) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x2C), s8 *, 8) = 1;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 8) = 4;
    }
}

M2C_UNK Screen_fade_start(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103304(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 8) = 4;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 8) = 2;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x3B) {
        Screen_fade_start(0xA);
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x59) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 8) = 1;
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80103384(void) {
}

M2C_UNK Obj_work_flag_change(M2C_UNK, M2C_UNK);
M2C_UNK Sce_camera_start(M2C_UNK, M2C_UNK, M2C_UNK);
extern M2C_UNK *Sce_camera_script;
extern M2C_UNK D_80123944;
extern M2C_UNK D_801239C0;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010338C(void *arg0) {
    Sce_camera_start(0, 0, 0);
    Sce_camera_script = &D_80123944;
    M2C_FIELD(arg0, M2C_UNK **, 0xA4) = &D_801239C0;
    M2C_FIELD(arg0, s8 *, 0xB) = 0;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    Obj_work_flag_change(0x56, 0x80);
}

/* The per-entity "act" trampoline: unless the routine byte is the 0xFF dead
 * sentinel, call slot 1 of the vtable at 0xA4. This body appears 34 times
 * across the level files.
 *
 * Caveat: the target sets up no $a0 (the parameter is already in place), so
 * `act(work)` and `act()` are byte-identical -- the byte match does NOT prove
 * the callee takes an argument. The (work) form is kept as the sensible one.
 *
 * Mirror lives at src/ST03B/... Keep in sync.
 */
typedef struct ENTITY_FUNCS {
    void (*init)(void *);
    void (*act)(void *);
} ENTITY_FUNCS;

typedef struct ENTITY_WORK {
    u8             pad0[0x8];
    u8             routine;      /* 0x008; 0xFF = dead */
    u8             pad9[0xA4 - 0x9];
    ENTITY_FUNCS  *funcs;        /* 0x0A4 */
} ENTITY_WORK;

/* Calls the routine of the scene's current cue with the scene work, unless the shot number is 0xFF (the
   end of the cue list). The names `routine` and `funcs->act` stand for scene +8 (shot) and the cue's
   routine at +4. */
void func_801033F8(ENTITY_WORK *work) {
    if (work->routine != 0xFF) {
        work->funcs->act(work);
    }
}

RODATA_FILE(03);
typedef struct {
    u8 active;
    u8 pad01[3];
    u8 step;
    u8 pad05[3];
    u8 cue;
    u8 pad09;
    u8 flags;
    u8 pad0B;
    s32 timer;
} Scene_80103438;

/* Runs a talk scene that may be skipped and then sends the player to another area. */
void Scene11_main(void *arg) {
    extern u8 D_80123908[];
    void func_8005D7C0();
    void func_801033F8();
    M2C_UNK Sce_karma_add(s16);
    Scene_80103438 *scene = arg;
    u8 *player = (u8 *)&Player_work;

    switch (scene->step) {
    case 0:
        func_8010338C(scene);
        scene->step++;
        break;
    case 1:
        if (func_80042238((struct PL_WORK2 *)player)) {
            ((u8 *)&Player_work)[8] = 3;
            ((u8 *)&Player_work)[9] = 0;
            player[0x448] = 0;
            Sce_actor_spawn((M2C_UNK *)D_80123908);
            Sce_actor_spawn((M2C_UNK *)(D_80123908 + 0x28));
            Cd_xa_play(0x2000000B);
            scene->step++;
        }
        break;
    case 2:
        if (Cd_reading_check()) {
            scene->flags |= 1;
            func_8005D7C0();
            scene->timer = 0;
            scene->step++;
        }
        break;
    case 3:
        if (++scene->timer == 0x20) {
            scene->step++;
            ((u8 *)&Player_work)[0] ^= 2;
            Sce_actor_spawn((M2C_UNK *)(D_80123908 + 0x14));
        }
        break;
    case 4:
        if (scene->cue == 0xFF) {
            scene->step++;
        } else if (Sce_skip_check() && scene->flags == 1 && Screen_fade_state == 0 && Sound_fade_bits == 0) {
            Screen_fade_start(10);
            scene->step++;
        } else {
            func_801033F8(scene);
            Sce_camera_move();
            Sce_cue_update();
        }
        break;
    case 5:
        if (Screen_fade_state == 0 && Sound_fade_bits == 0) {
            Camera_mode = 1;
            Camera_reset();
            scene->step++;
            if (Sce_flag_test(0x629) == 0) {
                Sce_karma_add(0x12);
            }
        }
        break;
    case 6:
        if (!(*(s32 *)Moji_flag & 0x08000000)) {
            Cd_xa_control(0, 1, 0);
            ((u8 *)&Player_work)[9]++;
            Camera_reset();
            Obj_work_flag_change(0x56, 0x80);
            Area_change_state = -1;
            Area_change_stage_no = 6;
            Area_change_area_no = 5;
            Area_change_pos_from_list = 0;
            Area_change_fade_out = 0xFF;
            Area_change_fade_in = 2;
            ((u8 *)&Player_work)[0] &= 0xFC;
            ((u8 *)&Player_work)[0x76] = 0;
            scene->active = 0;
        }
        break;
    }
}

/* Scene 0x08: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void Scene12_main(u8 *scene) {
    D_801239E8[scene[0x4]](scene);
}

M2C_UNK Cd_read_comb(M2C_UNK);
M2C_UNK Sce_cue_reset();
extern s16 Screen_fade_state;
extern s8 Bg_layers;
extern u16 D_800BBAB0;
extern u16 D_800BBAB2;
extern M2C_UNK D_801239F4;
extern M2C_UNK D_80123A30;
extern M2C_UNK D_80123A80;
extern M2C_UNK D_80123E70;
extern M2C_UNK D_80123E80;
extern u8 D_80123EF0;
extern u16 D_80123EF2;
extern u16 D_80123EF4;

/* Loads the event's data step by step, then moves the actor on. */
void func_8010374C(u8 *actor) {
    switch (actor[5]) {
    case 0:
        Sce_camera_start(0, 0, 0);
        actor[0xA] = 0x80;
        *(s32 *)(actor + 0xC) = 0;
        Sce_camera_script = &D_80123A30;
        *(M2C_UNK **)(actor + 0xA4) = &D_80123E70;
        Sce_actor_spawn(&D_801239F4);
        Bg_layers = D_80123EF0;
        D_800BBAB0 = D_80123EF2;
        D_800BBAB2 = D_80123EF4;
        actor[5]++;
        break;
    case 1:
        Screen_fade_start(3);
        Cd_read_comb(0x62);
        actor[5]++;
        break;
    case 2:
        if (Screen_fade_state == 0 && Cd_read_sync2() == 0) {
            Cd_xa_play(0x20000007);
            actor[5]++;
        }
        break;
    case 3:
        if (Cd_reading_check() != 0) {
            Sce_cue_reset();
            Sce_camera_script = &D_80123A80;
            *(M2C_UNK **)(actor + 0xA4) = &D_80123E80;
            actor[5] = 0;
            actor[0xA] &= 1;
            actor[4]++;
        }
        break;
    }
    if (Sce_skip_check() != 0) {
        actor[0xA] |= 1;
    }
    Sce_camera_move();
    Sce_cue_update();
}

/* Runs the actor's handler and ends the state once it is done. */
void func_80103904(u8 *actor) {
    if (actor[8] == 0xFF) {
        Screen_fade_start(0x14);
        actor[5] = 0;
        actor[4]++;
    } else {
        (*(void (**)(u8 *))(*(u8 **)(actor + 0xA4) + 4))(actor);
        if (Sce_skip_check() != 0 || actor[0xA] == 1) {
            Screen_fade_start(8);
            actor[5] = 0;
            actor[4]++;
        }
    }
    Sce_camera_move();
    Sce_cue_update();
}

void func_80103ED0(u8 index);
extern s8 Area_change_state;

/* Starts the scene's menu step, then closes the actor. */
void func_80103998(u8 *actor)
{
    if (Screen_fade_state == 0) {
        switch (actor[5]) {
        case 0:
            Cd_xa_control(0, 1, 0);
            Obj_work_flag_change(0x7E, 0x80);
            Draw_scale_1();
            Camera_mode = 1;
            Camera_reset();
            func_80103ED0(2);
            Area_change_state = 2;
            actor[5]++;
            break;
        case 1:
            *(u8 *)&Bg_layers |= 3;
            actor[0] = 0;
            break;
        }
    }
    if (actor[0xA] != 0) {
        Sce_camera_move();
        Sce_cue_update();
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80103A84(void) {
}

M2C_UNK Sce_actor_spawn(M2C_UNK *);
extern s8 Bg_layers;
extern M2C_UNK D_80123A08;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103A8C(void *arg0) {
    void *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        Bg_layers = 0;
        Actor_free(M2C_FIELD(arg0, void **, 0x24));
        Sce_actor_spawn(&D_80123A08);
        func_80103ED0(3U);
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 1) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_v1, s8 *, 9) = 1;
        M2C_FIELD(temp_v1, s8 *, 0xA) = 0;
    }
}

/* Changes the attached part's animation at fixed times. */
#include "stage_part_80103b0c.h"

void func_80103B0C(Work80103B0C *work) {
    Part80103B0C *part;

    if (work->timer == 0) {
        part = work->part;
        work->step = 0;
        part->anim = 2;
        part->frame = 0;
    }
    if (work->timer == 0x32) {
        part = work->part;
        part->flag = 0;
    }
    if (work->timer == 0x78) {
        part = work->part;
        part->anim = 3;
        part->frame = 0;
        part->flag = 0;
    }
    if (work->timer == 0x1C2) {
        part = work->part;
        part->anim = 4;
        part->frame = 0;
        part->flag = 0;
    }
}

/* Sets the target's state at the start of the scene and clears a flag later. */
void func_80103B98(u8 *work) {
    u8 *target;

    if (*(s32 *)(work + 0x10) == 0) {
        target = *(u8 **)(work + 0x28);
        target[9] = 5;
        target[0xA] = 0;
    }
    if (*(s32 *)(work + 0x10) == 0x1E) {
        target = *(u8 **)(work + 0x28);
        target[0xD] = 0;
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80103BDC(void) {
}

/* Sends the target to a new step at two points of the timeline. */
void func_80103BE4(u8 *cue) {
    u8 *target;

    if (*(s32 *)(cue + 0x10) == 0) {
        target = *(u8 **)(cue + 0x28);
        target[9] = 6;
        target[0xA] = 0;
        target[0xD] = 0;
    }
    if (*(s32 *)(cue + 0x10) == 0x1E) {
        target = *(u8 **)(cue + 0x28);
        target[9] = 7;
        target[0xA] = 0;
        target[0xD] = 0;
    }
}

extern u8 D_80123A1C[];
extern u8 D_80123EF6[];

/* Sets up the four extra slots when the sequence starts. */
void func_80103C34(u8 *actor) {
    s32 i;
    s32 off;
    u8 *src;
    u8 *task;

    if (*(s32 *)(actor + 0x10) == 0) {
        Sce_actor_spawn((M2C_UNK *)D_80123A1C);
        task = *(u8 **)(actor + 0x28);
        task[9] = 8;
        task[0xA] = 0;
        i = 1;
        src = D_80123EF6;
        off = 0x38;
        for (; i < 5; i++) {
            *((u8 *)&Bg_layers + off) = src[0];
            *(u16 *)((u8 *)&D_800BBAB0 + off) = *(u16 *)(src + 2);
            *(u16 *)((u8 *)&D_800BBAB2 + off) = *(u16 *)(src + 4);
            off += 0x38;
        }
    }
}

/* Run the timed steps of the scene. */
void func_80103CD8(u8 *work) {
    u8 *actor;
    s32 i;
    s32 offset;

    if (*(s32 *)(work + 0x10) == 0) {
        Actor_free(*(void **)(work + 0x2C));
        for (i = 1, offset = 0x38; i < 5; i++, offset += 0x38) {
            (&Bg_layers)[offset] = 0;
        }
        actor = *(u8 **)(work + 0x28);
        actor[9] = 9;
        actor[0xA] = 0;
        actor[0xD]++;
    }
    if (*(s32 *)(work + 0x10) == 0x6E) {
        actor = *(u8 **)(work + 0x28);
        actor[0xD] = 0;
    }
    if (*(s32 *)(work + 0x10) == 0xBE) {
        actor = *(u8 **)(work + 0x28);
        actor[9] = 0xA;
        actor[0xA] = 0;
        actor[0xD] = 0;
    }
    if (*(s32 *)(work + 0x10) == 0xFA) {
        actor = *(u8 **)(work + 0x28);
        actor[9] = 0xB;
        actor[0xA] = 0;
        actor[0xD] = 0;
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80103DC0(void) {
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103DC8(void *arg0) {
    void *temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v0 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_v0, s8 *, 9) = 0xC;
        M2C_FIELD(temp_v0, s8 *, 0xA) = 0;
        M2C_FIELD(temp_v0, s8 *, 0xD) = 0;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103DF4(void *arg0) {
    void *temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v0 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_v0, s8 *, 9) = 0xd;
        M2C_FIELD(temp_v0, s8 *, 0xA) = 0;
        M2C_FIELD(temp_v0, s8 *, 0xD) = 0;
    }
}

/* Sets the linked actor's state at fixed points of the timer. */
void func_80103E20(u8 *work) {
    u8 *part;

    switch (*(s32 *)(work + 0x10)) {
    case 0:
        part = *(u8 **)(work + 0x28);
        part[9] = 0xE;
        part[0xA] = 0;
        part[0xD] = 0;
        break;
    case 0x168:
        part = *(u8 **)(work + 0x28);
        part[9] = 0xF;
        part[0xA] = 0;
        part[0xD] = 0;
        break;
    case 0x190:
        part = *(u8 **)(work + 0x28);
        part[9] = 0x10;
        part[0xA] = 0;
        part[0xD] = 0;
        break;
    case 0x1E0:
        part = *(u8 **)(work + 0x28);
        part[9] = 0x11;
        part[0xA] = 0;
        part[0xD] = 0;
        break;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103EA4(void *arg0) {
    void *temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x50) {
        temp_v0 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_v0, s8 *, 9) = 0x12;
        M2C_FIELD(temp_v0, s8 *, 0xA) = 0;
        M2C_FIELD(temp_v0, s8 *, 0xD) = 0;
    }
}

extern s16 Area_change_pos;
extern s16 Area_change_pos_y;
extern s16 Area_change_pos_z;
extern s16 Area_change_heading;
extern s8 Area_change_state;
extern u8 Area_change_pos_from_list;
extern u8 Area_change_stage_no;
extern u8 Area_change_area_no;
extern u8 Area_change_fade_in;
extern u8 Area_change_fade_out;

/* Requests sound sequence `index` of bank 6 and resets the playback state. */
void func_80103ED0(u8 index) {
    Area_change_state = -1;
    Area_change_stage_no = 6;
    Area_change_area_no = index;
    Area_change_pos = 0;
    Area_change_pos_y = 0;
    Area_change_pos_z = 0;
    Area_change_heading = 0;
    Area_change_pos_from_list = 0;
    Area_change_fade_out = 0xFF;
    Area_change_fade_in = 0xFF;
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80103F34(void) {
}

void func_80103F3C(u8 *actor) {
    if (*(s32 *)(actor + 0x10) == 1) {
        MojiTaskExec2(0, 1);
        Player_place_anim = 0x35;
    }
    if (!(*(s32 *)Moji_flag & 0x08000000)) {
        Sce_cue_next();
    }
}

extern s8 Player_place_anim;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103F98(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x1F) {
        MojiTaskExec2(0, 5);
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x29) {
        Player_place_anim = 0x2D;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) >= 0x34) {
        Sce_cue_next();
    }
}

M2C_UNK Sce_actor_spawn(M2C_UNK *);
M2C_UNK Sce_cue_next();
extern M2C_UNK D_80123EFC;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010400C(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x1E) {
        Sce_actor_spawn(&D_80123EFC);
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 3) = 0;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xE) = 0;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xD) = 1;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s16 *, 0x56) = 0x800;
        Sce_cue_next();
    }
}

#define OBJ (*(u8 **)(work + 0x24))
// Moves the linked object at two timer points, then repositions it and the camera.
void func_80104084(u8 *work) {
    if (*(s32 *)(work + 0x10) == 1) {
        *(s16 *)(OBJ + 0x44) = 0x140;
        OBJ[0xE] = 2;
        OBJ[0xD] = 1;
        OBJ[8] = 2;
    }
    if (*(s32 *)(work + 0x10) == 0x5B) {
        *(s16 *)(OBJ + 0x44) = 0;
    }
    if (*(s32 *)(work + 0x10) > 0x5A && !(*(s32 *)Moji_flag & 0x08000000)) {
        Player_place_x = 0x329;
        Player_place_y = -0x301;
        Player_place_z = 0x498;
        Player_place_x_fixed = 0x3290000;
        Player_place_y_fixed = 0xFCFF0000;
        Player_place_z_fixed = 0x4980000;
        Player_place_heading = 0x4F6;
        Player_place_anim = 0x30;
        *(s16 *)(OBJ + 0x14) = 0x2CE;
        *(s16 *)(OBJ + 0x16) = -0x301;
        *(s16 *)(OBJ + 0x18) = 0x4C0;
        *(s32 *)(OBJ + 0x1C) = 0x2CE0000;
        *(s32 *)(OBJ + 0x20) = 0xFCFF0000;
        *(s32 *)(OBJ + 0x24) = 0x4C00000;
        *(s16 *)(OBJ + 0x56) = 0xCF6;
        OBJ[0xE] = 0;
        OBJ[0xD] = 1;
        *(s16 *)(OBJ + 0x44) = 0;
        Sce_cue_next();
    }
}
#undef OBJ

extern s32 Player_place_x_fixed;
extern s32 Player_place_y_fixed;
extern s32 Player_place_z_fixed;
extern s16 Player_place_x;
extern s16 Player_place_y;
extern s16 Player_place_z;
extern s16 Player_place_heading;

#define W4OBJ (*(u8 **)(work + 0x24))
/* Speaks a line on one frame, then places the camera and object for the next shot. */
void func_801041FC(u8 *work) {
    if (*(s32 *)(work + 0x10) == 0x1F) {
        W4OBJ[0xE] = 8;
        W4OBJ[0xD] = 1;
        MojiTaskExec2(0, 6);
    }
    if (*(s32 *)(work + 0x10) > 0x32 && !(*(s32 *)Moji_flag & 0x08000000)) {
        Player_place_x = 0x269;
        Player_place_y = -0x301;
        Player_place_z = 0x382;
        Player_place_x_fixed = 0x2690000;
        Player_place_y_fixed = 0xFCFF0000;
        Player_place_z_fixed = 0x3820000;
        Player_place_heading = 0x800;
        Player_place_anim = 0xC;
        *(s16 *)(W4OBJ + 0x14) = 0x1A1;
        *(s16 *)(W4OBJ + 0x16) = -0x301;
        *(s16 *)(W4OBJ + 0x18) = 0x385;
        *(s32 *)(W4OBJ + 0x1C) = 0x1A10000;
        *(s32 *)(W4OBJ + 0x20) = 0xFCFF0000;
        *(s32 *)(W4OBJ + 0x24) = 0x3850000;
        *(s16 *)(W4OBJ + 0x56) = 0x800;
        W4OBJ[0xE] = 1;
        W4OBJ[0xD] = 1;
        Sce_cue_next();
    }
}

/* Scrolls the view and, on frame 150, starts the fade. */
s32 func_80104344(u8 *actor) {
    if (*(s32 *)(actor + 0x10) == 1) {
        *(s16 *)(*(u8 **)(actor + 0x24) + 0x44) = 0x40;
    }
    Player_place_z_fixed += 0x50000;
    Player_place_z = Player_place_z_fixed >> 16;
    if (*(s32 *)(actor + 0x10) == 0x96) {
        Area_change_stage_no = 6;
        Area_change_fade_out = 0xA;
        Area_change_state = 1;
        Area_change_area_no = 1;
        Area_change_pos_from_list = 0;
        Area_change_fade_in = 0xFF;
        actor[0xB] = 1;
        actor[0xA] = 0;
        Sce_cue_next();
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_801043F4(void) {
}

/* Poses the player and the four parts of the scene on the first frame. */
void func_801043FC(u8 *actor) {
    if (*(s32 *)(actor + 0x10) == 0) {
        Player_place_x = -0x4E;
        Player_place_y = -1;
        Player_place_z = -0x51;
        Player_place_x_fixed = -0x4E0000;
        Player_place_y_fixed = -0x10000;
        Player_place_z_fixed = -0x510000;
        Player_place_heading = 0x800;
        Player_place_anim = 0x30;
        Sce_actor_spawn(&D_80123EFC);
        (*(u8 **)(actor + 0x24))[3] = 0;
        *(s16 *)(*(u8 **)(actor + 0x24) + 0x14) = 0x51;
        *(s16 *)(*(u8 **)(actor + 0x24) + 0x16) = -1;
        *(s16 *)(*(u8 **)(actor + 0x24) + 0x18) = -0x51;
        *(s32 *)(*(u8 **)(actor + 0x24) + 0x1C) = 0x510000;
        *(s32 *)(*(u8 **)(actor + 0x24) + 0x20) = -0x10000;
        *(s32 *)(*(u8 **)(actor + 0x24) + 0x24) = -0x510000;
        *(s16 *)(*(u8 **)(actor + 0x24) + 0x56) = 0x800;
        (*(u8 **)(actor + 0x24))[0xE] = 0;
        (*(u8 **)(actor + 0x24))[0xD] = 1;
        *(s16 *)(*(u8 **)(actor + 0x24) + 0x44) = 0;
        Sce_actor_spawn((M2C_UNK *)((u8 *)&D_80123EFC + 0x14));
        Sce_actor_spawn((M2C_UNK *)((u8 *)&D_80123EFC + 0x28));
        Sce_actor_spawn((M2C_UNK *)((u8 *)&D_80123EFC + 0x3C));
        *(s16 *)(*(u8 **)(actor + 0x28) + 0x56) = 0;
        *(s16 *)(*(u8 **)(actor + 0x28) + 0x44) = 0;
        *(s16 *)(*(u8 **)(actor + 0x2C) + 0x56) = 0;
        *(s16 *)(*(u8 **)(actor + 0x2C) + 0x44) = 0;
        *(s16 *)(*(u8 **)(actor + 0x30) + 0x56) = 0x800;
        *(s16 *)(*(u8 **)(actor + 0x30) + 0x44) = 0;
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_801045AC(void) {
}

/* Releases the linked parts and, on one message, gives control back. */
void func_801045B4(u8 *actor) {
    u8 *part = *(u8 **)(actor + 0x28);

    if (part[8] == 1) {
        part[8] = 2;
        (*(u8 **)(actor + 0x2C))[8] = 2;
        (*(u8 **)(actor + 0x30))[8] = 2;
    }
    if (*(s32 *)(actor + 0x10) == 0x3D) {
        s8 mask = ~2;

        Sce_cue_next();
        *(u8 *)&Player_work &= mask;
        **(u8 **)(actor + 0x24) &= mask;
    }
}

/* Open the message at frame 0x1F and end the event once it has closed. */
void func_80104654(u8 *work) {
    if (M2C_FIELD(work, s32 *, 0x10) == 0x1F) {
        M2C_FIELD(work, u8 **, 0x28)[0xE] = 8;
        M2C_FIELD(work, u8 **, 0x28)[0xD] = 1;
        MojiTaskExec2(0, 0x37);
    }
    if (M2C_FIELD(work, s32 *, 0x10) >= 0x33 && !(*(s32 *)Moji_flag & 0x08000000)) {
        Sce_cue_next();
    }
}

/* Drives the linked object by the scene timer. */
void func_801046DC(u8 *work)
{
    if (*(s32 *)(work + 0x10) == 1) {
        (*(u8 **)(work + 0x24))[0] |= 2;
    }
    if (*(s32 *)(work + 0x10) == 0x10) {
        (*(u8 **)(work + 0x24))[0xE] = 8;
        (*(u8 **)(work + 0x24))[0xD] = 1;
        MojiTaskExec2(0, 0x38);
    }
    if (*(s32 *)(work + 0x10) >= 0x20 && !(*(s32 *)Moji_flag & 0x08000000)) {
        Sce_cue_next();
    }
}

#include "stage_w5_flagbyte.h"

/* Plays the timed steps of a message event. */
void func_8010478C(u8 *work) {
    if (*(s32 *)(work + 0x10) == 1) {
        ((W5FlagByte *)&Player_work)->flags |= 2;
    }
    if (*(s32 *)(work + 0x10) == 0x10) {
        (*(u8 **)(work + 0x2C))[0xE] = 8;
        (*(u8 **)(work + 0x2C))[0xD] = 1;
        MojiTaskExec2(0, 0x39);
    }
    if (*(s32 *)(work + 0x10) >= 0x20 && !(*(s32 *)Moji_flag & 0x08000000)) {
        Sce_cue_next();
    }
}

/* Open the message at frame 0x10 and end the event once it has closed. */
void func_8010483C(u8 *work) {
    if (M2C_FIELD(work, s32 *, 0x10) == 0x10) {
        M2C_FIELD(work, u8 **, 0x28)[0xE] = 8;
        M2C_FIELD(work, u8 **, 0x28)[0xD] = 1;
        MojiTaskExec2(0, 0x3a);
    }
    if (M2C_FIELD(work, s32 *, 0x10) >= 0x20 && !(*(s32 *)Moji_flag & 0x08000000)) {
        Sce_cue_next();
    }
}

/* Open the message at frame 0x10 and end the event once it has closed. */
void func_801048C4(u8 *work) {
    if (M2C_FIELD(work, s32 *, 0x10) == 0x10) {
        M2C_FIELD(work, u8 **, 0x2c)[0xE] = 8;
        M2C_FIELD(work, u8 **, 0x2c)[0xD] = 1;
        MojiTaskExec2(0, 0x3b);
    }
    if (M2C_FIELD(work, s32 *, 0x10) >= 0x20 && !(*(s32 *)Moji_flag & 0x08000000)) {
        Sce_cue_next();
    }
}

/* Runs the timed door-opening events. */
#include "stage_event_8010494c.h"

void func_8010494C(Work8010494C *work) {
    if (work->timer == 0x10) {
        Sound_call(0x18C, 0, 0);
    }
    if (work->timer == 0x1F) {
        Sound_call(0x18D, 0, 0);
        work->lamp->kind = 8;
        work->lamp->request = 1;
        MojiTaskExec2(0, 0x3C);
        work->door->kind = 1;
        work->door->request = 1;
        Player_place_anim = 0xC;
    }
    if ((u32)(work->timer - 0x20) < 0x1F) {
        ((Short8010494C *)&Player_place_heading)->value += 0x40;
        work->door->height -= 0x40;
    }
    if (work->timer == 0x3F) {
        work->door->kind = 0;
        work->door->request = 1;
        Player_place_anim = 0x30;
    }
    if (work->timer >= 0x4A && !(*(s32 *)Moji_flag & 0x08000000)) {
        Sce_cue_next();
    }
}

/* Shows the message for its span of frames, then ends the scene. */
void func_80104AAC(u8 *work) {
    if (*(s32 *)(work + 0x10) == 0x10) {
        (*(u8 **)(work + 0x30))[0xE] = 1;
        (*(u8 **)(work + 0x30))[0xD] = 1;
        *(s16 *)(*(u8 **)(work + 0x30) + 0x44) = 0x3C;
        MojiTaskExec2(0, 0x3D);
    }
    if (*(s32 *)(work + 0x10) >= 0x56) {
        (*(u8 **)(work + 0x30))[0xE] = 0;
        (*(u8 **)(work + 0x30))[0xD] = 1;
        *(s16 *)(*(u8 **)(work + 0x30) + 0x44) = 0;
    }
    if (*(s32 *)(work + 0x10) >= 0x57 && !(*(s32 *)Moji_flag & 0x08000000)) {
        Sce_cue_next();
    }
}

/* Open the message at frame 0x10 and end the event once it has closed. */
void func_80104B74(u8 *work) {
    if (M2C_FIELD(work, s32 *, 0x10) == 0x10) {
        M2C_FIELD(work, u8 **, 0x2c)[0xE] = 8;
        M2C_FIELD(work, u8 **, 0x2c)[0xD] = 1;
        MojiTaskExec2(0, 0x3e);
    }
    if (M2C_FIELD(work, s32 *, 0x10) >= 0x20 && !(*(s32 *)Moji_flag & 0x08000000)) {
        Sce_cue_next();
    }
}

/* Cues the target and message, then releases the player. */
void func_80104BFC(u8 *cue) {
    u8 *player;

    if (*(s32 *)(cue + 0x10) == 0x10) {
        (*(u8 **)(cue + 0x28))[0xE] = 8;
        (*(u8 **)(cue + 0x28))[0xD] = 1;
        MojiTaskExec2(0, 0x3F);
    }
    if (*(s32 *)(cue + 0x10) >= 0x20 && !(*(s32 *)Moji_flag & 0x08000000)) {
        player = (u8 *)&Player_work;
        *player &= 0xFD;
        Sce_cue_next();
    }
}

/* Open the message at frame 0x10 and end the event once it has closed. */
void func_80104C98(u8 *work) {
    if (M2C_FIELD(work, s32 *, 0x10) == 0x10) {
        M2C_FIELD(work, u8 **, 0x2c)[0xE] = 8;
        M2C_FIELD(work, u8 **, 0x2c)[0xD] = 1;
        MojiTaskExec2(0, 0x40);
    }
    if (M2C_FIELD(work, s32 *, 0x10) >= 0x20 && !(*(s32 *)Moji_flag & 0x08000000)) {
        Sce_cue_next();
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80104D20(void) {
}

/* Shows the first message and waits for the text window to close. */
void func_80104D28(u8 *actor) {
    if (*(s32 *)(actor + 0x10) == 1) {
        *(u8 *)&Player_place_anim = 0x82;
        MojiTaskExec2(0, 2);
    }
    if (!(*(s32 *)Moji_flag & 0x08000000)) {
        Sce_cue_next();
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80104D84(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x1F) {
        MojiTaskExec2(0, 7);
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x29) {
        Player_place_anim = 0x2D;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) >= 0x34) {
        Sce_cue_next();
    }
}

M2C_UNK Sce_actor_spawn(M2C_UNK *);
M2C_UNK Sce_cue_next();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80104DF8(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x1E) {
        Sce_actor_spawn(&D_80123EFC);
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 3) = 0;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xE) = 0;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xD) = 1;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s16 *, 0x56) = 0x800;
        Sce_cue_next();
    }
}

#define OBJ (*(u8 **)(work + 0x24))
// Moves the linked object at two timer points, then repositions it and the camera.
void func_80104E70(u8 *work) {
    if (*(s32 *)(work + 0x10) == 1) {
        *(s16 *)(OBJ + 0x44) = 0x140;
        OBJ[0xE] = 2;
        OBJ[0xD] = 1;
        OBJ[8] = 2;
    }
    if (*(s32 *)(work + 0x10) == 0x5B) {
        *(s16 *)(OBJ + 0x44) = 0;
    }
    if (*(s32 *)(work + 0x10) > 0x5A && !(*(s32 *)Moji_flag & 0x08000000)) {
        Player_place_x = 0x329;
        Player_place_y = -0x301;
        Player_place_z = 0x498;
        Player_place_x_fixed = 0x3290000;
        Player_place_y_fixed = 0xFCFF0000;
        Player_place_z_fixed = 0x4980000;
        Player_place_heading = 0x4F6;
        Player_place_anim = 0x30;
        *(s16 *)(OBJ + 0x14) = 0x2CE;
        *(s16 *)(OBJ + 0x16) = -0x301;
        *(s16 *)(OBJ + 0x18) = 0x4C0;
        *(s32 *)(OBJ + 0x1C) = 0x2CE0000;
        *(s32 *)(OBJ + 0x20) = 0xFCFF0000;
        *(s32 *)(OBJ + 0x24) = 0x4C00000;
        *(s16 *)(OBJ + 0x56) = 0xCF6;
        OBJ[0xE] = 0;
        OBJ[0xD] = 1;
        *(s16 *)(OBJ + 0x44) = 0;
        Sce_cue_next();
    }
}
#undef OBJ

/* Open the message at frame 0x1F and end the event once it has closed. */
void func_80104FE8(u8 *work) {
    if (M2C_FIELD(work, s32 *, 0x10) == 0x1F) {
        M2C_FIELD(work, u8 **, 0x24)[0xE] = 8;
        M2C_FIELD(work, u8 **, 0x24)[0xD] = 1;
        MojiTaskExec2(0, 0x8);
    }
    if (M2C_FIELD(work, s32 *, 0x10) >= 0x33 && !(*(s32 *)Moji_flag & 0x08000000)) {
        Sce_cue_next();
    }
}

/* Start the timed message and poll for it. */
void func_80105070(u8 *work) {
    if (*(s32 *)(work + 0x10) == 0x1F) {
        Player_place_anim = 0x32;
        MojiTaskExec2(0, 9);
    }
    if (*(s32 *)(work + 0x10) >= 0x33 && !(*(s32 *)Moji_flag & 0x08000000)) {
        Sce_cue_next();
    }
}

#undef W4OBJ
#define W4OBJ (*(u8 **)(work + 0x24))
/* Speaks a line on one frame, then places the camera and object for the next shot. */
void func_801050EC(u8 *work) {
    if (*(s32 *)(work + 0x10) == 0x1F) {
        W4OBJ[0xE] = 18;
        W4OBJ[0xD] = 1;
        MojiTaskExec2(0, 10);
    }
    if (*(s32 *)(work + 0x10) > 0x32 && !(*(s32 *)Moji_flag & 0x08000000)) {
        Player_place_x = 0x269;
        Player_place_y = -0x301;
        Player_place_z = 0x382;
        Player_place_x_fixed = 0x2690000;
        Player_place_y_fixed = 0xFCFF0000;
        Player_place_z_fixed = 0x3820000;
        Player_place_heading = 0x800;
        Player_place_anim = 0xC;
        *(s16 *)(W4OBJ + 0x14) = 0x1A1;
        *(s16 *)(W4OBJ + 0x16) = -0x301;
        *(s16 *)(W4OBJ + 0x18) = 0x385;
        *(s32 *)(W4OBJ + 0x1C) = 0x1A10000;
        *(s32 *)(W4OBJ + 0x20) = 0xFCFF0000;
        *(s32 *)(W4OBJ + 0x24) = 0x3850000;
        *(s16 *)(W4OBJ + 0x56) = 0x800;
        W4OBJ[0xE] = 1;
        W4OBJ[0xD] = 1;
        Sce_cue_next();
    }
}

/* Scrolls the camera down and, at frame 150, starts the next fade. */
void func_80105234(u8 *work) {
    if (*(s32 *)(work + 0x10) == 1) {
        *(s16 *)(*(u8 **)(work + 0x24) + 0x44) = 0x40;
    }
    Player_place_z_fixed += 0x50000;
    Player_place_z = Player_place_z_fixed >> 16;
    if (*(s32 *)(work + 0x10) == 0x96) {
        Area_change_state = 1;
        Area_change_pos_from_list = 0;
        Area_change_stage_no = 6;
        Area_change_area_no = 4;
        Area_change_fade_out = 0xA;
        Area_change_fade_in = 0xFF;
        work[0xB] = 1;
        work[0xA] = 0;
        Sce_cue_next();
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_801052E8(void) {
}

/* Poses the player and the four parts of the scene on the first frame. */
void func_801052F0(u8 *actor) {
    if (*(s32 *)(actor + 0x10) == 0) {
        Player_place_x = -0x4E;
        Player_place_y = -1;
        Player_place_z = -0x51;
        Player_place_x_fixed = -0x4E0000;
        Player_place_y_fixed = -0x10000;
        Player_place_z_fixed = -0x510000;
        Player_place_heading = 0x800;
        Player_place_anim = 0x30;
        Sce_actor_spawn(&D_80123EFC);
        (*(u8 **)(actor + 0x24))[3] = 0;
        *(s16 *)(*(u8 **)(actor + 0x24) + 0x14) = 0x51;
        *(s16 *)(*(u8 **)(actor + 0x24) + 0x16) = -1;
        *(s16 *)(*(u8 **)(actor + 0x24) + 0x18) = -0x51;
        *(s32 *)(*(u8 **)(actor + 0x24) + 0x1C) = 0x510000;
        *(s32 *)(*(u8 **)(actor + 0x24) + 0x20) = -0x10000;
        *(s32 *)(*(u8 **)(actor + 0x24) + 0x24) = -0x510000;
        *(s16 *)(*(u8 **)(actor + 0x24) + 0x56) = 0x800;
        (*(u8 **)(actor + 0x24))[0xE] = 0;
        (*(u8 **)(actor + 0x24))[0xD] = 1;
        *(s16 *)(*(u8 **)(actor + 0x24) + 0x44) = 0;
        Sce_actor_spawn((M2C_UNK *)((u8 *)&D_80123EFC + 0x14));
        Sce_actor_spawn((M2C_UNK *)((u8 *)&D_80123EFC + 0x28));
        Sce_actor_spawn((M2C_UNK *)((u8 *)&D_80123EFC + 0x3C));
        *(s16 *)(*(u8 **)(actor + 0x28) + 0x56) = 0;
        *(s16 *)(*(u8 **)(actor + 0x28) + 0x44) = 0;
        *(s16 *)(*(u8 **)(actor + 0x2C) + 0x56) = 0;
        *(s16 *)(*(u8 **)(actor + 0x2C) + 0x44) = 0;
        *(s16 *)(*(u8 **)(actor + 0x30) + 0x56) = 0x800;
        *(s16 *)(*(u8 **)(actor + 0x30) + 0x44) = 0;
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_801054A0(void) {
}

/* Releases the linked parts and, on one message, gives control back. */
void func_801054A8(u8 *actor) {
    u8 *part = *(u8 **)(actor + 0x28);

    if (part[8] == 1) {
        part[8] = 2;
        (*(u8 **)(actor + 0x2C))[8] = 2;
        (*(u8 **)(actor + 0x30))[8] = 2;
    }
    if (*(s32 *)(actor + 0x10) == 0x3D) {
        s8 mask = ~2;

        Sce_cue_next();
        *(u8 *)&Player_work &= mask;
        **(u8 **)(actor + 0x24) &= mask;
    }
}

/* Open the message at frame 0x1F and end the event once it has closed. */
void func_80105548(u8 *work) {
    if (M2C_FIELD(work, s32 *, 0x10) == 0x1F) {
        M2C_FIELD(work, u8 **, 0x28)[0xE] = 8;
        M2C_FIELD(work, u8 **, 0x28)[0xD] = 1;
        MojiTaskExec2(0, 0x37);
    }
    if (M2C_FIELD(work, s32 *, 0x10) >= 0x33 && !(*(s32 *)Moji_flag & 0x08000000)) {
        Sce_cue_next();
    }
}

/* Drives the linked object by the scene timer. */
void func_801055D0(u8 *work)
{
    if (*(s32 *)(work + 0x10) == 1) {
        (*(u8 **)(work + 0x24))[0] |= 2;
    }
    if (*(s32 *)(work + 0x10) == 0x10) {
        (*(u8 **)(work + 0x24))[0xE] = 8;
        (*(u8 **)(work + 0x24))[0xD] = 1;
        MojiTaskExec2(0, 0x38);
    }
    if (*(s32 *)(work + 0x10) >= 0x20 && !(*(s32 *)Moji_flag & 0x08000000)) {
        Sce_cue_next();
    }
}

/* Plays the timed steps of a message event. */
void func_80105680(u8 *work) {
    if (*(s32 *)(work + 0x10) == 1) {
        ((W5FlagByte *)&Player_work)->flags |= 2;
    }
    if (*(s32 *)(work + 0x10) == 0x10) {
        (*(u8 **)(work + 0x2C))[0xE] = 8;
        (*(u8 **)(work + 0x2C))[0xD] = 1;
        MojiTaskExec2(0, 0x41);
    }
    if (*(s32 *)(work + 0x10) >= 0x20 && !(*(s32 *)Moji_flag & 0x08000000)) {
        Sce_cue_next();
    }
}

/* Open the message at frame 0x10 and end the event once it has closed. */
void func_80105730(u8 *work) {
    if (M2C_FIELD(work, s32 *, 0x10) == 0x10) {
        M2C_FIELD(work, u8 **, 0x28)[0xE] = 8;
        M2C_FIELD(work, u8 **, 0x28)[0xD] = 1;
        MojiTaskExec2(0, 0x42);
    }
    if (M2C_FIELD(work, s32 *, 0x10) >= 0x20 && !(*(s32 *)Moji_flag & 0x08000000)) {
        Sce_cue_next();
    }
}

/* Open the message at frame 0x10 and end the event once it has closed. */
void func_801057B8(u8 *work) {
    if (M2C_FIELD(work, s32 *, 0x10) == 0x10) {
        M2C_FIELD(work, u8 **, 0x2c)[0xE] = 8;
        M2C_FIELD(work, u8 **, 0x2c)[0xD] = 1;
        MojiTaskExec2(0, 0x43);
    }
    if (M2C_FIELD(work, s32 *, 0x10) >= 0x20 && !(*(s32 *)Moji_flag & 0x08000000)) {
        Sce_cue_next();
    }
}

/* Runs the timed door-opening events. */

void func_80105840(Work8010494C *work) {
    if (work->timer == 0x10) {
        Sound_call(0x18C, 0, 0);
    }
    if (work->timer == 0x1F) {
        Sound_call(0x18D, 0, 0);
        work->lamp->kind = 8;
        work->lamp->request = 1;
        MojiTaskExec2(0, 0x3C);
        work->door->kind = 1;
        work->door->request = 1;
        Player_place_anim = 0xC;
    }
    if ((u32)(work->timer - 0x20) < 0x1F) {
        ((Short8010494C *)&Player_place_heading)->value += 0x40;
        work->door->height -= 0x40;
    }
    if (work->timer == 0x3F) {
        work->door->kind = 0;
        work->door->request = 1;
        Player_place_anim = 0x30;
    }
    if (work->timer >= 0x4A && !(*(s32 *)Moji_flag & 0x08000000)) {
        Sce_cue_next();
    }
}

/* Shows the message for its span of frames, then ends the scene. */
void func_801059A0(u8 *work) {
    if (*(s32 *)(work + 0x10) == 0x10) {
        (*(u8 **)(work + 0x30))[0xE] = 1;
        (*(u8 **)(work + 0x30))[0xD] = 1;
        *(s16 *)(*(u8 **)(work + 0x30) + 0x44) = 0x3C;
        MojiTaskExec2(0, 0x3D);
    }
    if (*(s32 *)(work + 0x10) >= 0x56) {
        (*(u8 **)(work + 0x30))[0xE] = 0;
        (*(u8 **)(work + 0x30))[0xD] = 1;
        *(s16 *)(*(u8 **)(work + 0x30) + 0x44) = 0;
    }
    if (*(s32 *)(work + 0x10) >= 0x57 && !(*(s32 *)Moji_flag & 0x08000000)) {
        Sce_cue_next();
    }
}

/* Open the message at frame 0x10 and end the event once it has closed. */
void func_80105A68(u8 *work) {
    if (M2C_FIELD(work, s32 *, 0x10) == 0x10) {
        M2C_FIELD(work, u8 **, 0x2c)[0xE] = 8;
        M2C_FIELD(work, u8 **, 0x2c)[0xD] = 1;
        MojiTaskExec2(0, 0x3e);
    }
    if (M2C_FIELD(work, s32 *, 0x10) >= 0x20 && !(*(s32 *)Moji_flag & 0x08000000)) {
        Sce_cue_next();
    }
}

/* Cues the target and message, then releases the player. */
void func_80105AF0(u8 *cue) {
    u8 *player;

    if (*(s32 *)(cue + 0x10) == 0x10) {
        (*(u8 **)(cue + 0x28))[0xE] = 8;
        (*(u8 **)(cue + 0x28))[0xD] = 1;
        MojiTaskExec2(0, 0x3F);
    }
    if (*(s32 *)(cue + 0x10) >= 0x20 && !(*(s32 *)Moji_flag & 0x08000000)) {
        player = (u8 *)&Player_work;
        *player &= 0xFD;
        Sce_cue_next();
    }
}

/* Open the message at frame 0x10 and end the event once it has closed. */
void func_80105B8C(u8 *work) {
    if (M2C_FIELD(work, s32 *, 0x10) == 0x10) {
        M2C_FIELD(work, u8 **, 0x2c)[0xE] = 8;
        M2C_FIELD(work, u8 **, 0x2c)[0xD] = 1;
        MojiTaskExec2(0, 0x40);
    }
    if (M2C_FIELD(work, s32 *, 0x10) >= 0x20 && !(*(s32 *)Moji_flag & 0x08000000)) {
        Sce_cue_next();
    }
}

M2C_UNK Sce_cue_next();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80105C14(void) {
    Sce_cue_next();
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80105C34(void) {
}

M2C_UNK Sce_flag_on(M2C_UNK);
s32 Sce_flag_test(M2C_UNK);
M2C_UNK Sce_flag_pick_2E0(M2C_UNK);
M2C_UNK Sce_camera_start(M2C_UNK, M2C_UNK, M2C_UNK);
extern M2C_UNK D_80123F74;
extern M2C_UNK D_8012411C;
extern M2C_UNK D_801242C4;
extern M2C_UNK D_80124374;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80105C3C(void *arg0) {
    Sce_camera_start(0, 0, 0);
    if (Sce_flag_test(0x629) != 0) {
        Sce_camera_script = &D_8012411C;
        M2C_FIELD(arg0, M2C_UNK **, 0xA4) = &D_80124374;
        Sce_flag_pick_2E0(0x2E1);
    } else {
        Sce_camera_script = &D_80123F74;
        M2C_FIELD(arg0, M2C_UNK **, 0xA4) = &D_801242C4;
    }
    M2C_FIELD(arg0, s8 *, 0xB) = 0;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s8 *, 0xB) = 0;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    Sce_flag_on(0x52C);
}

/* The per-entity "act" trampoline: unless the routine byte is the 0xFF dead
 * sentinel, call slot 1 of the vtable at 0xA4. This body appears 34 times
 * across the level files.
 *
 * Caveat: the target sets up no $a0 (the parameter is already in place), so
 * `act(work)` and `act()` are byte-identical -- the byte match does NOT prove
 * the callee takes an argument. The (work) form is kept as the sensible one.
 *
 * Mirror lives at src/ST03B/... Keep in sync.
 */

/* Calls the routine of the scene's current cue with the scene work, unless the shot number is 0xFF (the
   end of the cue list). The names `routine` and `funcs->act` stand for scene +8 (shot) and the cue's
   routine at +4. */
void func_80105CE0(ENTITY_WORK *work) {
    if (work->routine != 0xFF) {
        work->funcs->act(work);
    }
}

RODATA_FILE(04);
#include "stage_scene_80105d20.h"

/* Runs the scene from its opening pictures to the talk, and puts the actors in place when it is skipped. */
void Scene13_main(void *arg) {
    extern u8 Area_change_work[];
    extern void func_80105CE0();
    extern M2C_UNK Sce_phase_advance();
    extern M2C_UNK func_80053AA4(M2C_UNK);
    Scene_80105D20 *scene = arg;
    Player_80105D20 *player = (Player_80105D20 *)&Player_work;
    s32 unused[4];

    switch (scene->phase) {
    case 0:
        Screen_fade_start(2);
        func_80105C3C(scene);
        scene->phase++;
        player->actor.flags |= 3;
        Sce_camera_move();
        Sce_cue_update();
        break;
    case 1:
        if (func_80042238((struct PL_WORK2 *)player)) {
            player->actor.routine = 3;
            player->actor.step = 1;
            player->zoom = 0x30;
            player->eye.x = 0x200;
            player->eye.y = -0x301;
            player->eye.z = 0x2E8;
            player->eyeFixed.x = 0x2000000;
            player->eyeFixed.y = -0x3010000;
            player->eyeFixed.z = 0x2E80000;
            player->eyeRot.x = 0;
            player->eyeRot.y = 0x800;
            player->eyeRot.z = 0;
            player->control |= 0x10;
            scene->phase++;
        }
        Sce_camera_move();
        Sce_cue_update();
        break;
    case 2:
        if (Screen_fade_state == 0) {
            scene->phase++;
        }
        Sce_camera_move();
        Sce_cue_update();
        break;
    case 3:
        Pad_script_held = 0;
        player->control |= 0x20;
        scene->ready = 1;
        Sce_cue_next();
        scene->phase++;
        Sce_camera_move();
        Sce_cue_update();
        break;
    case 4:
        if (scene->skip != 0) {
            scene->phase++;
            break;
        }
        if (Sce_skip_check() != 0 && scene->ready == 1) {
            func_80053AA4(0);
            Cd_xa_control(0, 1, 0);
            scene->phase = 12;
        }
        func_80105CE0(scene);
        Sce_camera_move();
        Sce_cue_update();
        break;
    case 5:
        if (((Fade_80105D20 *)&Area_change_state)->mode == 2) {
            Actor_free(scene->partner);
            scene->phase++;
            ((Fade_80105D20 *)&Area_change_state)->mode++;
        }
        func_80105CE0(scene);
        Sce_camera_move();
        Sce_cue_update();
        break;
    case 6:
        if (Area_change_state == 0) {
            Screen_fade_start(2);
            Sce_camera_start(0, 0, 0);
            scene->phase++;
            Sce_cue_next();
        }
        func_80105CE0(scene);
        Sce_camera_move();
        Sce_cue_update();
        break;
    case 7:
        scene->phase++;
        Sce_cue_next();
        break;
    case 8:
        if (Screen_fade_state == 0) {
            scene->ready = 1;
            scene->phase++;
            Sce_cue_next();
        }
        func_80105CE0(scene);
        Sce_camera_move();
        Sce_cue_update();
        break;
    case 9:
        if (scene->done == 0xFF) {
            scene->phase++;
            break;
        }
        if (Sce_skip_check() != 0 && scene->ready == 1) {
            func_80053AA4(0);
            Cd_xa_control(0, 1, 0);
            scene->phase = 16;
        }
        func_80105CE0(scene);
        Sce_camera_move();
        Sce_cue_update();
        break;
    case 10:
        if (Screen_fade_state == 0) {
            scene->phase++;
        }
        break;
    case 11:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            ((Actor_80105D20 *)&Player_work)->flags |= 2;
            func_80042314(&Player_work);
            Draw_scale_1();
            Camera_mode = 1;
            Camera_reset();
            scene->partner->kind = scene->parts[2]->kind = 1;
            scene->partner->routine = scene->parts[2]->routine = 0;
            scene->partner->script = 0x46;
            scene->parts[2]->script = 0x47;
            scene->partner->pos.x = 0x6F;
            scene->partner->pos.z -= 0x14;
            scene->parts[2]->pos.x += 0xA;
            scene->parts[2]->pos.z = -0x13D;
            Actor_free(scene->parts[0]);
            Actor_free(scene->parts[1]);
            Actor_free(scene->parts[2]);
            Sce_actor_spawn(&D_80123F4C);
            Sce_actor_spawn((M2C_UNK *)((u8 *)&D_80123F4C + 0x14));
            Sce_flag_on(0x2C);
            Sce_flag_off(0x7E0);
            Sce_phase_advance();
            scene->active = 0;
        }
        break;
    case 12: {
        u8 *fade = Area_change_work;

        Area_change_state = 1;
        Area_change_stage_no = 6;
        if (Sce_flag_test(0x629) != 0) {
            Area_change_area_no = 4;
        } else {
            Area_change_area_no = 1;
        }
        fade[0x19] = 9;
        fade[0x15] = 0;
        fade[0x18] = 0xFF;
        scene->phase++;
        break;
    }
    case 13:
        if (((Fade_80105D20 *)&Area_change_state)->mode == 2) {
            Actor_free(scene->partner);
            Draw_scale_1();
            Camera_mode = 1;
            Camera_reset();
            scene->phase++;
            ((Fade_80105D20 *)&Area_change_state)->mode++;
        }
        break;
    case 14:
        if (Area_change_state == 0) {
            player->actor.pos.x = player->eye.x = -0x4E;
            player->actor.pos.y = player->eye.y = -1;
            player->actor.pos.z = player->eye.z = -0x51;
            player->actor.fixed.x = player->eyeFixed.x = -0x4E0000;
            player->actor.fixed.y = player->eyeFixed.y = -0x10000;
            player->actor.fixed.z = player->eyeFixed.z = -0x510000;
            player->actor.rot.y = player->eyeRot.y = 0x800;
            player->zoom = 0x30;
            ((Actor_80105D20 *)&Player_work)->flags |= 2;
            Sce_actor_spawn(&D_80123EFC);
            scene->partner->pos.x = 0x6F;
            scene->partner->pos.y = -1;
            scene->partner->pos.z = -0x65;
            scene->partner->fixed.x = 0x6F0000;
            scene->partner->fixed.y = -0x10000;
            scene->partner->fixed.z = -0x650000;
            scene->partner->rot.y = 0;
            scene->partner->motion = 0;
            scene->partner->request = 1;
            scene->partner->speed = 0;
            Sce_actor_spawn((M2C_UNK *)((u8 *)&D_80123EFC + 0x50));
            Sce_actor_spawn((M2C_UNK *)((u8 *)&D_80123EFC + 0x64));
            Sce_actor_spawn((M2C_UNK *)((u8 *)&D_80123EFC + 0x3C));
            scene->partner->kind = scene->parts[2]->kind = 1;
            scene->parts[2]->pos.x += 0xA;
            scene->parts[2]->pos.z = -0x13D;
            scene->partner->routine = scene->parts[2]->routine = 0;
            scene->partner->script = 0x46;
            scene->parts[2]->script = 0x47;
            scene->parts[0]->rot.y = 0;
            scene->parts[0]->speed = 0;
            scene->parts[1]->rot.y = 0;
            scene->parts[1]->speed = 0;
            scene->parts[2]->rot.y = 0x800;
            scene->parts[2]->speed = 0;
            Screen_fade_start(1);
            scene->phase++;
        }
        break;
    case 15:
        if (Screen_fade_state == 0) {
            Sce_flag_on(0x2C);
            func_80042314(&Player_work);
            Actor_free(scene->parts[3]);
            Actor_free(scene->parts[4]);
            Actor_free(scene->parts[2]);
            Sce_actor_spawn(&D_80123F4C);
            Sce_actor_spawn((M2C_UNK *)((u8 *)&D_80123F4C + 0x14));
            Sce_flag_off(0x7E0);
            Sce_phase_advance();
            scene->active = 0;
        }
        break;
    case 16:
        ((Actor_80105D20 *)&Player_work)->flags |= 2;
        Draw_scale_1();
        Camera_mode = 1;
        Camera_reset();
        scene->partner->pos.x = 0x6F;
        scene->partner->pos.y = -1;
        scene->partner->pos.z = -0x65;
        scene->partner->fixed.x = 0x6F0000;
        scene->partner->fixed.y = -0x10000;
        scene->partner->fixed.z = -0x650000;
        scene->partner->rot.y = 0;
        scene->partner->motion = 0;
        scene->partner->request = 1;
        scene->partner->speed = 0;
        scene->partner->kind = scene->parts[2]->kind = 1;
        scene->parts[2]->pos.x += 0xA;
        scene->parts[2]->pos.z = -0x13D;
        Actor_free(scene->parts[0]);
        Actor_free(scene->parts[1]);
        Actor_free(scene->parts[2]);
        Sce_actor_spawn(&D_80123F4C);
        Sce_actor_spawn((M2C_UNK *)((u8 *)&D_80123F4C + 0x14));
        scene->partner->routine = scene->parts[2]->routine = 0;
        scene->partner->script = 0x46;
        scene->parts[2]->script = 0x47;
        scene->parts[2]->rot.y = 0x800;
        scene->parts[2]->speed = 0;
        Sce_flag_on(0x2C);
        func_80042314(&Player_work);
        Actor_free(scene->parts[0]);
        Actor_free(scene->parts[1]);
        Actor_free(scene->parts[2]);
        Sce_flag_off(0x7E0);
        Sce_phase_advance();
        scene->active = 0;
        break;
    }
}

RODATA_FILE(05);
/* Runs the player's scripted glide: waits for the scene, rises for sixty frames, then turns to face front. */
void func_80106618(void *arg) {
    extern u8 Scene_work[];
    typedef struct {
        u8 pad0[0xD];
        s8 step, timer;
        u8 padF[0x428 - 0xF];
        s32 x, y, z;
        u8 pad434[0x442 - 0x434];
        s16 angle;
        u8 pad444[0x448 - 0x444];
        u8 action;
    } Actor_80106618;
    Actor_80106618 *actor = arg;
    u8 *scene = Scene_work;

    switch (actor->step) {
    case 0:
        actor->action = 0x30;
        actor->step++;
        break;
    case 1:
        if (scene[9] == 1) {
            actor->step++;
        }
        break;
    case 2:
        actor->action = 0xC;
        actor->timer = 0;
        actor->step++;
        break;
    case 3:
        actor->timer++;
        actor->z += 0x50000;
        if (actor->timer == 0x3C) {
            actor->step++;
        }
        break;
    case 4:
        actor->angle = 0x700;
        actor->action = 0x30;
        actor->x += 0x64;
        actor->step++;
        break;
    case 5:
        if (scene[9] == 5) {
            actor->angle = 0x800;
            actor->step++;
        }
        break;
    case 6:
        break;
    }
}

M2C_UNK Vec_fixed_to_short(void *, void *);
extern s32 (*D_801245AC[])();

/* Runs the scene's script for the player, picked by the player's byte 0xC,
   then rounds the scripted place and the position into their s16 copies. */
void func_80106720(void *player) {
    D_801245AC[M2C_FIELD(player, s8 *, 0xC)]();
    Vec_fixed_to_short(player + 0x428, player + 0x438);
    Vec_fixed_to_short(player + 0x1C, player + 0x14);
}

extern s32 Player_place_x_fixed;
extern s32 Player_place_y_fixed;
extern s32 Player_place_z_fixed;
extern s16 Player_place_heading;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80106780(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        Player_place_z_fixed = 0xFE3E0000;
        Player_place_x_fixed = 0;
        Player_place_y_fixed = 0;
        Player_place_heading = 0x800;
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_801067BC(void) {
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_801067C4(void) {
}

extern s32 D_800B51BC;
extern u8 D_80124434[];
extern u8 D_80124484[];
extern u8 D_801245B0[];

void func_801067CC(u8 *actor) {
    s32 i;

    Sce_camera_start(0, 0, 0);
    Sce_camera_script = (M2C_UNK *)D_80124484;
    *(u8 **)(actor + 0xA4) = D_801245B0;
    for (i = 0; i < 2; i++) {
        u8 *entry = (u8 *)Sce_actor_spawn((M2C_UNK *)&D_80124434[i * 0x14]);
        entry[6] &= 0xDF;
    }
    Player_mode = 3;
    Player_action = 1;
    D_800B51BC = 0;
}

/* The per-entity "act" trampoline: unless the routine byte is the 0xFF dead
 * sentinel, call slot 1 of the vtable at 0xA4. This body appears 34 times
 * across the level files.
 *
 * Caveat: the target sets up no $a0 (the parameter is already in place), so
 * `act(work)` and `act()` are byte-identical -- the byte match does NOT prove
 * the callee takes an argument. The (work) form is kept as the sensible one.
 *
 * Mirror lives at src/ST03B/... Keep in sync.
 */

/* Calls the routine of the scene's current cue with the scene work, unless the shot number is 0xFF (the
   end of the cue list). The names `routine` and `funcs->act` stand for scene +8 (shot) and the cue's
   routine at +4. */
void func_8010687C(ENTITY_WORK *work) {
    if (work->routine != 0xFF) {
        work->funcs->act(work);
    }
}

typedef struct {
    /* 0x00 */ u8 active;
    /* 0x01 */ u8 pad01[3];
    /* 0x04 */ u8 step;
    /* 0x05 */ u8 pad05[0x9F];
    /* 0xA4 */ u8 *script;
} Event_801068BC;

extern s8 D_800989FD;
M2C_UNK Sce_phase_advance();
M2C_UNK Sce_karma_add(s16);
M2C_UNK func_80053AA4(M2C_UNK);
void func_8010687C(ENTITY_WORK *work);

/* Runs a scripted scene from holding the player to letting go again, and can be skipped. */
void Scene1A_main(Event_801068BC *event) {
    switch (event->step) {
    case 0:
        if (func_80042238(&Player_work) != 0) {
            func_801067CC((u8 *)event);
            Sce_camera_move();
            event->step++;
        }
        break;
    case 1:
    case 2:
        event->step++;
        break;
    case 3:
        if (*event->script == 0xFF) {
            event->step++;
        }
        if (Sce_skip_check() != 0) {
            event->step = 0xA;
        }
    case 4:
        func_8010687C((u8 *)event);
        func_80106720(&Player_work);
        Sce_camera_move();
        Sce_cue_update();
        if (event->step == 4) {
            event->step = 0xB;
        }
        break;
    case 10:
        func_80053AA4(0);
        Cd_xa_control(0, 1, 0);
        Camera_mode = 1;
        Camera_reset();
        Sce_flag_on(0x52B);
        event->step++;
        break;
    case 11:
        func_80042314(&Player_work);
        Camera_mode = 1;
        Camera_return_from_last();
        D_800989FD = 1;
        event->active = 0;
        Sce_karma_add(0x16);
        Sce_phase_advance();
        break;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80106A44(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    Area_change_state = 1;
    Area_change_stage_no = 6;
    Area_change_fade_out = 0xA;
    Area_change_area_no = 0;
    Area_change_pos = arg0;
    Area_change_pos_y = arg1;
    Area_change_pos_z = arg2;
    Area_change_heading = arg3;
    Area_change_pos_from_list = 0;
    Area_change_fade_in = 2;
}

extern s8 Actor_pool[];
extern s8 D_800C1B88;
extern s8 Game_exit_stage_no;
extern s8 Game_exit_area_no;
extern u8 D_8012BA00;
// Once the player is ready, finds the object of kind 5 and starts its event.
void func_80106AAC(u8 *work) {
    s32 i;
    u8 *object;

    if (func_80042238(&Player_work) != 0) {
        object = (u8 *)Actor_pool;
        for (i = 0; i < 0x10; i++, object += 0x3C0) {
            if (*(s8 *)object != 0 && object[2] == 5) {
                break;
            }
        }
        *(u8 **)(work + 0x24) = object;
        D_800C1B88 = 1;
        Game_exit_stage_no = 6;
        Game_exit_area_no = 0;
        Player_status_flag = (Player_status_flag | 0x20) & 0xBF;
        Sce_flag_on(0x318);
        Sce_flag_on(0x319);
        Sce_flag_on(0x31A);
        D_8012BA00 = 0;
        work[5] = 0;
        work[6] = 0;
        work[7] = 0;
        work[4]++;
    }
}

typedef struct {
    s16 x, y, z, pad;
} Vec_80106B98;

typedef struct {
    s32 x, y, z, pad;
} Fixed_80106B98;

/* An actor posed by the scene. */
typedef struct {
    u8 active, pad1, kind, variant, param;
    u8 pad5[0xD - 5];
    u8 request, motion;
    u8 padF[0x14 - 0xF];
    Vec_80106B98 pos;
    Fixed_80106B98 fixed;
    u8 pad2C[0x44 - 0x2C];
    s16 speed;
    u8 pad46[0x54 - 0x46];
    Vec_80106B98 rot;
} Actor_80106B98;

/* The scene task. */
typedef struct {
    u8 pad0[4];
    u8 phase, step;
    u8 pad6[0x10 - 6];
    s32 timer;
    u8 pad14[0x24 - 0x14];
    Actor_80106B98 *partner;
    Actor_80106B98 *parts[2];
} Scene_80106B98;

/* The player, with the camera's place behind the common actor part. */
typedef struct {
    u8 pad0[8];
    u8 routine, step;
    u8 padA[0x14 - 0xA];
    Vec_80106B98 pos;
    u8 pad1C[0xBD - 0x1C];
    u8 control;
    u8 padBE[0x428 - 0xBE];
    Fixed_80106B98 eyeFixed;
    Vec_80106B98 eye;
    Vec_80106B98 eyeRot;
    u8 zoom;
} Player_80106B98;

typedef struct {
    u8 pad0[0x10];
    Fixed_80106B98 pos;
    u8 pad20[0x40 - 0x20];
    Fixed_80106B98 look;
} Camera_80106B98;

typedef struct {
    s8 mode;
} Fade_80106B98;

/* Runs the scene where the partner meets two people: talk, camera moves and turns, one step at a time. */
void func_80106B98(Scene_80106B98 *work) {
    extern u8 D_800BC730[];
    void Camera_move_to();
    s32 Vec_heading();
    u8 *Shot_alloc();
    double func_80069630(s32);
    double func_80069038(double, long long);
    s32 func_80069530(double);
    Player_80106B98 *player = (Player_80106B98 *)&Player_work;
    Camera_80106B98 *camera = (Camera_80106B98 *)D_800BC730;
    Actor_80106B98 *actor = work->partner;
    Fixed_80106B98 target;
    s32 i;

    switch (work->step) {
    case 0:
        MojiTaskExec2(0, 0x15);
        work->step++;
        break;
    case 1:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            target.x = actor->pos.x;
            target.y = actor->pos.y - 0x80;
            target.z = actor->pos.z - 0x102;
            Camera_move_to(&target, 0, 0, 0);
            D_8012BA00 = 1;
            work->step++;
        }
        break;
    case 2:
        if (Camera_in_move() == 0) {
            actor->motion = 8;
            actor->request = 1;
            MojiTaskExec2(0, 0x16);
            work->step++;
        }
        break;
    case 3:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            func_80106A44(0x200, -0x300, 0x9E1, 0);
            work->step++;
        }
        break;
    case 4:
        if (((Fade_80106B98 *)&Area_change_state)->mode == 2) {
            ((Fade_80106B98 *)&Area_change_state)->mode++;
            Camera_return();
            D_8012BA00 = 0;
            work->step++;
        }
        break;
    case 5:
        if (Area_change_state == 0) {
            actor = (Actor_80106B98 *)Actor_alloc();
            if (actor != NULL) {
                actor->active = 1;
                actor->kind = 5;
                actor->variant = 0;
                actor->param = 5;
                actor->motion = 0;
                actor->pos.x = 0x2C2;
                actor->pos.y = -0x301;
                actor->pos.z = 0x7D0;
                actor->rot.y = 0x800;
                actor->fixed.x = actor->pos.x << 16;
                actor->fixed.y = actor->pos.y << 16;
                actor->fixed.z = actor->pos.z << 16;
                work->partner = actor;
            }
            Sce_camera_start(0, 0, 0);
            camera->pos.x = actor->pos.x << 16;
            camera->pos.y = (actor->pos.y - 0x84) << 16;
            camera->pos.z = (actor->pos.z + 0x120) << 16;
            camera->look.x = 0x8000000;
            camera->look.y = 0;
            camera->look.z = 0xFFE00000;
            work->step++;
        }
        break;
    case 6:
        if (Screen_fade_state == 0) {
            actor->motion = 8;
            actor->request = 1;
            MojiTaskExec2(0, 0x6C);
            work->step++;
        }
        break;
    case 7:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            camera->pos.x = 0x9300000;
            camera->pos.y = 0xF8EB0000;
            camera->pos.z = 0x6DB0000;
            camera->look.x = 0x6100000;
            camera->look.y = 0x1540000;
            camera->look.z = 0xFFE00000;
            for (i = 0; i < 2; i++) {
                Actor_80106B98 *part = (Actor_80106B98 *)Shot_alloc();
                if (part != NULL) {
                    part->active = 1;
                    part->kind = 0x29;
                    part->pos.x = i * 0x35C + 0x1DDF;
                    part->pos.y = -0x301;
                    part->pos.z = -0x3E8;
                    part->rot.y = 0x400;
                    part->speed = 0x500;
                    part->fixed.x = part->pos.x << 16;
                    part->fixed.y = part->pos.y << 16;
                    part->fixed.z = part->pos.z << 16;
                    work->parts[i] = part;
                }
            }
            actor->motion = 0;
            actor->request = 1;
            Sound_call(0x18E, 1, 0);
            work->step++;
        }
        break;
    case 8:
        if (work->parts[0]->pos.x < 0xBB8) {
            camera->pos.x = 0x2FA0000;
            camera->pos.y = 0xFC720000;
            camera->pos.z = 0x8C60000;
            camera->look.x = 0x8D00000;
            camera->look.y = 0x340000;
            camera->look.z = 0xFFE00000;
            player->routine = 3;
            player->step = 1;
            player->control |= 0x10;
            player->eye.x = actor->pos.x - 0x64;
            player->eye.y = player->pos.y;
            player->eye.z = actor->pos.z + 0x64;
            player->eyeFixed.x = player->eye.x << 16;
            player->eyeFixed.y = player->eye.y << 16;
            player->eyeFixed.z = player->eye.z << 16;
            player->eyeRot.x = 0;
            player->eyeRot.y = Vec_heading(&player->eye, &actor->pos);
            player->eyeRot.z = 0;
            player->zoom = 0x30;
            Sound_call(0x18F, 1, 0);
            work->partner->rot.y = 0;
            work->step++;
        }
        break;
    case 9: {
        Vec_80106B98 *from = &actor->pos;
        Vec_80106B98 *to = &work->parts[0]->pos;
        s16 turn;

        Vec_turn_step(from, to, actor->rot.y, 0x40);
        if (actor->rot.y < 0x200) {
            turn = Vec_turn_step(from, to, actor->rot.y, 0x40);
            if (turn > 0) {
                actor->rot.y += turn;
            }
        } else {
            MojiTaskExec2(0, 0x6D);
            work->step++;
        }
        break;
    }
    case 10:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            work->timer = 0x10;
            work->step++;
        }
        break;
    case 11: {
        s16 turn;
        double value;
        long long factor;

        if (work->timer != 0) {
            work->timer--;
            /* The camera moves 13.4375, -12.25 and 49.1875 units a frame (16.16 fixed point).
             * The original was probably plain double arithmetic, which calls these three
             * soft-float helpers. Our compiler writes double constants wrongly, so each
             * amount is given as the bits of the double. The tests of actor do nothing:
             * i is not read again. They only split the block, so that the constant is
             * loaded ahead of the other argument as in the original. */
            value = func_80069630(camera->pos.x);
            factor = 0x412AE00000000000LL;
            if (actor != NULL) {
                i = 0;
            }
            camera->pos.x = func_80069530(func_80069038(value, factor));
            value = func_80069630(camera->pos.z);
            factor = 0xC128800000000000LL;
            if (actor != NULL) {
                i = 0;
            }
            camera->pos.z = func_80069530(func_80069038(value, factor));
            value = func_80069630(camera->look.x);
            factor = 0x4148980000000000LL;
            if (actor != NULL) {
                i = 0;
            }
            camera->look.x = func_80069530(func_80069038(value, factor));
            camera->look.y += 0x20000;
        }
        turn = Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x40);
        actor->rot.y += turn;
        if (work->timer == 0 && turn == 0) {
            MojiTaskExec2(0, 0x6E);
            player->zoom = 0x32;
            work->step++;
        }
        break;
    }
    case 12:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            MojiTaskExec2(0, 0x6F);
            actor->motion = 8;
            actor->request = 1;
            work->step++;
        }
        break;
    case 13:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            MojiTaskExec2(0, 0x70);
            player->zoom = 0x32;
            work->step++;
        }
        break;
    case 14:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            MojiTaskExec2(0, 0x71);
            actor->motion = 8;
            actor->request = 1;
            work->step++;
        }
        break;
    case 15:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            MojiTaskExec2(0, 0x72);
            player->zoom = 0x32;
            work->step++;
        }
        break;
    case 16:
        if (!(*(s32 *)Moji_flag & 0x8000000)) {
            player->zoom = 0xD;
            work->timer = 0x10;
            work->step++;
        }
        break;
    case 17:
        if (work->timer != 0) {
            work->timer--;
            player->eyeRot.y += 0x80;
        } else {
            player->zoom = 1;
            work->timer = 0x1E;
            work->step++;
        }
        break;
    case 18:
        if (work->timer != 0) {
            work->timer--;
            player->control |= 0x10;
            player->eye.x -= 0x14;
            player->eye.z += 0x14;
            player->eyeFixed.x = player->eye.x << 16;
            player->eyeFixed.z = player->eye.z << 16;
        } else {
            work->step = 0;
            work->phase++;
        }
        break;
    }
    if (Sce_skip_check() != 0 && Area_change_state == 0 && Screen_fade_state == 0 && work->phase == 1) {
        func_80053AA4(0);
        Cd_xa_control(0, 1, 0);
        work->step = 0;
        work->phase++;
    }
}

#include "stage_state_107418.h"
M2C_UNK Camera_return();

/* Starts the scripted move and ends it once the fade state reaches 2. */
void func_80107418(u8 *actor) {
    State107418 *fade;

    switch (actor[5]) {
    case 0:
        func_80106A44(0x1A9, -0x301, 0x1940, 0x800);
        actor[5]++;
        break;
    case 1:
        fade = (State107418 *)&Area_change_state;
        if (fade->number == 2) {
            if (D_8012BA00) {
                Camera_return();
            }
            fade->number++;
            func_80042314(&Player_work);
            Camera_mode = 1;
            Camera_reset();
            actor[0] = 0;
        }
        break;
    }
}

/* Scene 0x08: runs the routine for the scene's step (byte 4), which whoever
   starts the scene picks. Each step is a separate story scene. */
void func_801074F0(u8 *scene) {
    D_801245F0[scene[0x4]](scene);
}

/* Sets the done flag, shows the message, then closes the event once it is read. */
void func_8010752C(u8 *actor) {
    if (*(s32 *)(actor + 0x10) == 0) {
        Sce_flag_off((M2C_UNK)(actor[6] + 0x243));
        MojiTaskExec2(0, 0x49);
    }
    if (!(*(s32 *)Moji_flag & 0x08000000)) {
        Screen_fade_start((M2C_UNK)9);
        actor[0xA] = 0;
        Sce_cue_next();
    }
}

#include "stage_w6_warp.h"
extern W6Start1075A0 D_801245FC[];
extern W6Scene1075A0 D_80124634[];
extern s32 D_801247D8[];

/* Moves the player to the start point of the chosen destination. */
void func_801075A0(u8 *actor) {
    if (Screen_fade_state == 0) {
        Sce_actor_spawn((M2C_UNK *)&D_80124634[actor[6]]);
        Player_place_x = D_801245FC[actor[6]].x;
        Player_place_y = D_801245FC[actor[6]].y;
        Player_place_z = D_801245FC[actor[6]].z;
        Player_place_x_fixed = D_801245FC[actor[6]].x << 16;
        Player_place_y_fixed = D_801245FC[actor[6]].y << 16;
        Player_place_z_fixed = D_801245FC[actor[6]].z << 16;
        Player_place_heading = D_801245FC[actor[6]].angle;
        actor[7] = 1;
        Sce_camera_start(0, 0, 0);
        Sce_camera_script = (M2C_UNK *)D_801247D8[actor[6]];
        Screen_fade_start(1);
        Sce_cue_next();
    }
}

M2C_UNK Sce_cue_next();
extern s16 Screen_fade_state;

/* Cue routine. When the fade is done, allows the scene to be skipped and goes to the next cue. */
void func_8010772C(void *scene) {
    if (Screen_fade_state == 0) {
        M2C_FIELD(scene, s8 *, 0xA) = 1;
        Sce_cue_next();
    }
}

M2C_UNK Sce_cue_next();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010775C(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 1) {
        MojiTaskExec2(0, 0x4A);
        M2C_FIELD(M2C_FIELD(((M2C_FIELD(arg0, u8 *, 6) * 4) + arg0), void **, 0x24), s8 *, 0xE) = 8;
        M2C_FIELD(M2C_FIELD(((M2C_FIELD(arg0, u8 *, 6) * 4) + arg0), void **, 0x24), s8 *, 0xD) = 1;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x3D) {
        Sce_cue_next();
    }
}

/* Ends the scene once the timer passes its limit and no message is up. */
void func_801077EC(u8 *work)
{
    if (!(*(s32 *)Moji_flag & 0x08000000) && *(s32 *)(work + 0x10) >= 0xB6) {
        Sce_cue_next();
    }
}

/* Shows the result message, or closes when the check fails. */
s8 func_80107DB0();

void func_80107834(u8 *actor) {
    if (*(s32 *)(actor + 0x10) == 1) {
        if (func_80107DB0() != -1) {
            MojiTaskExec2(0, 0x4B);
            ((u8 **)(actor + 0x24))[actor[6]][0xE] = 8;
            ((u8 **)(actor + 0x24))[actor[6]][0xD] = 1;
        } else {
            Screen_fade_start(9);
            actor[0xA] = 0;
            actor[4] = 4;
        }
    } else if (!(*(s32 *)Moji_flag & 0x08000000)) {
        Screen_fade_start(9);
        actor[0xA] = 0;
        Sce_cue_next();
    }
}

extern u8 D_801247F4[];

/* Moves the player to the start of a randomly chosen scene. */
void func_80107908(u8 *actor) {
    u8 scene;

    if (Screen_fade_state == 0) {
        Actor_free(*(void **)(actor + actor[6] * 4 + 0x24));
        scene = func_80107DB0();
        actor[6] = scene;
        Sce_actor_spawn((M2C_UNK *)&D_80124634[scene]);
        Player_place_x = D_801245FC[actor[6]].x;
        Player_place_y = D_801245FC[actor[6]].y;
        Player_place_z = D_801245FC[actor[6]].z;
        Player_place_x_fixed = D_801245FC[actor[6]].x << 16;
        Player_place_y_fixed = D_801245FC[actor[6]].y << 16;
        Player_place_z_fixed = D_801245FC[actor[6]].z << 16;
        Player_place_heading = D_801245FC[actor[6]].angle;
        Sce_cue_reset();
        Sce_camera_start(0, 0, 0);
        Sce_camera_script = (M2C_UNK *)D_801247D8[actor[6]];
        Screen_fade_start(1);
        actor[4] = 3;
        actor[8] = 1;
        *(s32 *)(actor + 0x10) = 0;
        actor[9] = 0;
        *(u8 **)(actor + 0xA4) = D_801247F4;
        Sce_flag_off((M2C_UNK)(actor[6] + 0x243));
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80107AE8(void) {
}

M2C_UNK Obj_work_flag_change(M2C_UNK, M2C_UNK);
s8 func_80107DB0();
M2C_UNK func_80107E08(void *);
extern M2C_UNK D_801247E4;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80107AF0(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0xA4) = &D_801247E4;
    M2C_FIELD(arg0, s8 *, 0xB) = 0;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s8 *, 7) = 0;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    Obj_work_flag_change(0x56, 5);
    M2C_FIELD(arg0, s8 *, 6) = func_80107DB0();
    func_80107E08(arg0);
}

/* The per-entity "act" trampoline: unless the routine byte is the 0xFF dead
 * sentinel, call slot 1 of the vtable at 0xA4. This body appears 34 times
 * across the level files.
 *
 * Caveat: the target sets up no $a0 (the parameter is already in place), so
 * `act(work)` and `act()` are byte-identical -- the byte match does NOT prove
 * the callee takes an argument. The (work) form is kept as the sensible one.
 *
 * Mirror lives at src/ST03B/... Keep in sync.
 */

/* Runs the current cue's routine (the word at +4 of the cue at 0xA4) with the scene record,
   unless the byte at 8 (the cue's shot number) is 0xFF. Declared s32 but returns nothing. */
s32 func_80107B54(ENTITY_WORK *work) {
    if (work->routine != 0xFF) {
        work->funcs->act(work);
    }
}

RODATA_FILE(06);
/* Runs a talk scene from its start to its end: poses the player, plays the script and cleans up. */
void Scene59_main(void *arg) {
    extern void func_80107E8C(void *arg0);
    extern s32 func_80107B54();
    u8 *scene = arg;
    u8 *player = (u8 *)&Player_work;

    switch (scene[4]) {
    case 0:
        func_80107AF0(scene);
        scene[4]++;
        break;
    case 1:
        if (func_80042238((struct PL_WORK2 *)player) != 0) {
            Player_mode = 3;
            Player_action = 0;
            player[0x448] = 0x30;
            scene[4]++;
            Screen_fade_start(1);
        }
        break;
    case 2:
        if (Screen_fade_state == 0) {
            scene[4]++;
        }
        break;
    case 3:
        if (scene[8] == 0xFF) {
            scene[4]++;
        } else if (Sce_skip_check() != 0 && scene[0xA] == 1 && Screen_fade_state == 0) {
            func_80053AA4(0);
            Screen_fade_start(9);
            scene[4]++;
        } else {
            func_80107B54(scene);
            if (scene[7] != 0) {
                Sce_camera_move();
            }
            Sce_cue_update();
        }
        break;
    case 4:
        if (Screen_fade_state == 0) {
            Sce_flag_off(0x243);
            Sce_flag_off(0x244);
            Sce_flag_off(0x245);
            Screen_fade_start(1);
            Camera_mode = 1;
            Camera_reset();
            scene[4]++;
            Actor_free(*(void **)(scene + scene[6] * 4 + 0x24));
            Obj_work_flag_change(0x56, 0xA);
            func_80107E8C(scene);
            Camera_reset();
        }
        break;
    case 5:
        if (Screen_fade_state == 0) {
            func_80042314(&Player_work);
            scene[0] = 0;
        }
        break;
    }
}

/* Returns which of three story flags is reached first. */
s8 func_80107DB0(void) {
    if (Sce_flag_test(0x243)) {
        return 0;
    }
    if (Sce_flag_test(0x244)) {
        return 1;
    }
    if (Sce_flag_test(0x245)) {
        return 2;
    }
    return -1;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
s32 func_80107E08(void *arg0) {
    s32 var_v0;

    if (Sce_flag_test(0x243) != 0) {
        M2C_FIELD(arg0, u8 *, 5) = (u8) (M2C_FIELD(arg0, u8 *, 5) | 1);
    }
    if (Sce_flag_test(0x244) != 0) {
        M2C_FIELD(arg0, u8 *, 5) = (u8) (M2C_FIELD(arg0, u8 *, 5) | 2);
    }
    var_v0 = Sce_flag_test(0x245);
    if (var_v0 != 0) {
        var_v0 = M2C_FIELD(arg0, u8 *, 5) | 4;
        M2C_FIELD(arg0, u8 *, 5) = (u8) var_v0;
    }
    return var_v0;
}

M2C_UNK Sce_karma_add(s16);
extern s16 D_8012462C;
extern s16 D_8012462E;
extern s16 D_80124630;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80107E8C(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 5) & 1) {
        Sce_karma_add(D_8012462C);
    }
    if (M2C_FIELD(arg0, u8 *, 5) & 2) {
        Sce_karma_add(D_8012462E);
    }
    if (M2C_FIELD(arg0, u8 *, 5) & 4) {
        Sce_karma_add(D_80124630);
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80107F1C(void) {
}

typedef struct {
    /* 0x000 */ u8 pad00[0xD];
    /* 0x00D */ s8 step;
    /* 0x00E */ s8 timer;
    /* 0x00F */ u8 pad0F[0x175];
    /* 0x184 */ s32 speed;
    /* 0x188 */ u8 pad188[0x2A0];
    /* 0x428 */ s32 fixedX;
    /* 0x42C */ s32 fixedY;
    /* 0x430 */ s32 fixedZ;
    /* 0x434 */ u8 pad434[4];
    /* 0x438 */ s16 x;
    /* 0x43A */ s16 y;
    /* 0x43C */ s16 z;
    /* 0x43E */ u8 pad43E[2];
    /* 0x440 */ s16 rotX;
    /* 0x442 */ s16 rotY;
    /* 0x444 */ s16 rotZ;
    /* 0x446 */ u8 pad446[2];
    /* 0x448 */ u8 kind;
} Actor_80107F24;

typedef struct {
    /* 0x00 */ u8 pad00[9];
    /* 0x09 */ u8 step;
} Scene_80107F24;

M2C_UNK Cd_xa_seek(M2C_UNK);
extern u8 Scene_work[];

/* Places a scene actor, waits for the scene to start, shows its message and ends the event. */
void func_80107F24(Actor_80107F24 *actor) {
    Scene_80107F24 *scene = (Scene_80107F24 *)Scene_work;

    switch (actor->step) {
    case 0:
        actor->x = 0x206;
        actor->y = -0x301;
        actor->z = 0x90F;
        actor->kind = 0x30;
        actor->rotX = 0;
        actor->rotY = 0;
        actor->rotZ = 0;
        actor->speed = 0;
        actor->fixedX = actor->x << 16;
        actor->fixedY = actor->y << 16;
        actor->fixedZ = actor->z << 16;
        actor->step++;
        break;
    case 1:
        if (scene->step == 1) {
            actor->step++;
        }
        break;
    case 2:
        MojiTaskExec2(0, 0x13);
        actor->kind = 0x32;
        actor->step++;
        break;
    case 3:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            Cd_xa_seek(0x70003);
            actor->timer = 0xA;
            actor->step++;
        }
        break;
    case 4:
        if (--actor->timer == 0) {
            Sce_cue_next();
            actor->step++;
        }
        break;
    }
}

M2C_UNK Vec_fixed_to_short(void *, void *);
extern s32 (*D_80124954[])();

/* Runs the scene's script for the player, picked by the player's byte 0xC,
   then rounds the scripted place and the position into their s16 copies. */
void func_80108074(void *player) {
    D_80124954[M2C_FIELD(player, s8 *, 0xC)]();
    Vec_fixed_to_short(player + 0x428, player + 0x438);
    Vec_fixed_to_short(player + 0x1C, player + 0x14);
}

extern u8 D_80124824[];
extern u8 D_801248E4[];
extern u8 D_80124934[];

/* Loads the area's object set and resets the fade state. */
M2C_UNK func_801080D4(void *arg) {
    Sce_camera_start(0, 0, 0);
    Sce_camera_script = (M2C_UNK *)D_80124824;
    *(u8 **)((u8 *)arg + 0xA4) = D_80124934;
    Sce_actor_spawn((M2C_UNK *)D_801248E4);
    Sce_actor_spawn((M2C_UNK *)(D_801248E4 + 0x14));
    Sce_actor_spawn((M2C_UNK *)(D_801248E4 + 0x28));
    Sce_actor_spawn((M2C_UNK *)(D_801248E4 + 0x3C));
    Player_mode = 3;
    Player_action = 0;
    D_800B51BC = 0;
}

/* The per-entity "act" trampoline: unless the routine byte is the 0xFF dead
 * sentinel, call slot 1 of the vtable at 0xA4. This body appears 34 times
 * across the level files.
 *
 * Caveat: the target sets up no $a0 (the parameter is already in place), so
 * `act(work)` and `act()` are byte-identical -- the byte match does NOT prove
 * the callee takes an argument. The (work) form is kept as the sensible one.
 *
 * Mirror lives at src/ST03B/... Keep in sync.
 */

/* Calls the routine of the scene's current cue with the scene work, unless the shot number is 0xFF (the
   end of the cue list). The names `routine` and `funcs->act` stand for scene +8 (shot) and the cue's
   routine at +4. */
void func_80108170(ENTITY_WORK *work) {
    if (work->routine != 0xFF) {
        work->funcs->act(work);
    }
}

s32 func_80042238(struct PL_WORK2 *);
M2C_UNK func_80053AA4(M2C_UNK);
M2C_UNK func_801080D4(void *);
void func_80108170(ENTITY_WORK *work);
extern s8 Sce_area_step;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void Scene62_main(void *arg0) {
    u8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 4);
    switch (temp_v1) {
    case 0:
        if (func_80042238(&Player_work) != 0) {
            func_801080D4(arg0);
            Sce_camera_move();
            M2C_FIELD(arg0, u8 *, 4) = (u8) (M2C_FIELD(arg0, u8 *, 4) + 1);
            return;
        }
    default:
        return;
    case 1:
        if (*M2C_FIELD(arg0, u8 **, 0xA4) == 0xFF) {
            M2C_FIELD(arg0, u8 *, 4) = (u8) (M2C_FIELD(arg0, u8 *, 4) + 1);
        }
        if (Sce_skip_check() != 0) {
            M2C_FIELD(arg0, u8 *, 4) = 0xAU;
        }
        /* fallthrough */
    case 2:
        func_80108170(arg0);
        func_80108074(&Player_work);
        Sce_camera_move();
        Sce_cue_update();
        if (M2C_FIELD(arg0, u8 *, 4) == 2) {
            M2C_FIELD(arg0, u8 *, 4) = 0xBU;
            return;
        }
        break;
    case 10:
        func_80053AA4(0);
        Cd_xa_control(0, 1, 0);
        Draw_scale_1();
        M2C_FIELD(arg0, u8 *, 4) = (u8) (M2C_FIELD(arg0, u8 *, 4) + 1);
        Actor_free(M2C_FIELD(arg0, void **, 0x24));
        Actor_free(M2C_FIELD(arg0, void **, 0x28));
        return;
    case 11:
        Actor_free(M2C_FIELD(arg0, void **, 0x2C));
        Actor_free(M2C_FIELD(arg0, void **, 0x30));
        func_80042314(&Player_work);
        Camera_mode = 1;
        Camera_reset();
        M2C_FIELD(arg0, s8 *, 0) = 0;
        Sce_area_step = 0;
        break;
    }
}
/* Warning: struct PL_WORK2 is not defined (only forward-declared) */

extern s32 (*Actor00_r1_mode_tbl[])();

/* Entry: runs the mode routine, then clears the hit word at 0x35C. */
void Actor00_r1_main(void *actor) {
    Actor00_r1_mode_tbl[M2C_FIELD(actor, u8 *, 8)]();
    M2C_FIELD(actor, s32 *, 0x35c) = 0;
}

extern u8 **Actor_param_tbl;
extern u8 D_80124978[];
s32 Sight_probe_init(void *, s32, s32);
s32 Actor00_r1_play(void *);

/* Mode 0: loads the model, life (from the kind's parameter row), body box and sight probe. The
   variant picks the first action: 0 waits, 1 jumps back (with flag 0x100, which lets hits count,
   cleared until that ends), 2 starts in action 3, the one used when life is gone. */
void Actor00_r1_init(u8 *work) {
    work[0] |= 2;
    Obj_model_set((s32)work, 0);
    M2C_FIELD(work, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(work, s32 *, 0x15C) = 0x200;
    M2C_FIELD(work, s16 *, 0x15E) = 0x4210;
    M2C_FIELD(work, s16 *, 0x54) = 0;
    M2C_FIELD(work, s16 *, 0x58) = 0;
    M2C_FIELD(work, s32 *, 0x64) = 0;
    M2C_FIELD(work, s32 *, 0x44) = 0;
    M2C_FIELD(work, s32 *, 0x48) = 0;
    M2C_FIELD(work, u16 *, 0x348) = 0x10E;
    M2C_FIELD(work, s32 *, 0x34C) = 0;
    M2C_FIELD(work, s32 *, 0x350) = 0;
    M2C_FIELD(work, s32 *, 0x35C) = 0;
    M2C_FIELD(work, s32 *, 0x360) = 0;
    M2C_FIELD(work, s16 *, 0x37C) = 0;
    Sight_probe_init(work + 0x36C, 0, -0x60);
    M2C_FIELD(work, s16 *, 0x37E) = 0x12C;
    M2C_FIELD(work, s16 *, 0xB2) = M2C_FIELD(work, s16 *, 0xB0) = M2C_FIELD(work, s16 *, 0x6E) = Actor_param_tbl[work[2]][0x18];
    M2C_FIELD(work, u8 **, 0x78) = D_80124978;
    M2C_FIELD(work, s32 *, 0x10) = 0;
    switch (work[3]) {
    case 0:
        work[8] = 1;
        work[9] = 0;
        M2C_FIELD(work, s16 *, 0xA) = 0;
        Obj_anim_set(work, 0, 0);
        break;
    case 1:
        work[8] = 1;
        work[9] = 2;
        M2C_FIELD(work, s16 *, 0xA) = 0;
        Obj_anim_set(work, 0, 0);
        M2C_FIELD(work, u16 *, 0x348) &= 0xFEFF;
        break;
    case 2:
        work[8] = 1;
        work[9] = 3;
        M2C_FIELD(work, s16 *, 0xA) = 0;
        Obj_anim_set(work, 0, 0);
        break;
    }
    Actor00_r1_play(work);
}

s32 func_801090F0(u8 *work);
void Hit_sphere_add(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);
extern void (*Actor00_r1_act_tbl[])(void *);

typedef struct { s16 x, y, z, pad; } Vec16_8010A9EC;
typedef struct { s32 x, y, z, pad; } Vec32_8010A9EC;

typedef struct {
    u16 flags;
    s16 chance;
    s16 tick;
    u8 pad6[4];
    s16 wait;
    Vec16_8010A9EC mark;
    s32 markWork;
    u8 pad18[0x36 - 0x18];
    u16 rest;
} State_8010A9EC;

typedef struct {
    u8 state, slot;
    u8 pad2[4];
    u8 x6;
    u8 pad7[2];
    u8 routine, stage, sub;
    u8 padC[8];
    Vec16_8010A9EC pos;
    Vec32_8010A9EC fixed;
    Vec16_8010A9EC prevPos;
    Vec32_8010A9EC prevFixed;
    u8 pad44[0x54 - 0x44];
    Vec16_8010A9EC turn;
    Vec16_8010A9EC prevTurn;
    u8 pad64[0x80 - 0x64];
    u32 distance;
    u8 pad84[0xAC - 0x84];
    u8 action, prevAction;
    u8 padAE[0x15E - 0xAE];
    s16 x15E;
    u8 pad160[0x348 - 0x160];
    State_8010A9EC work;
} Actor_8010A9EC;

/* Mode 1: saves the last pose, takes damage while flags 4 and 0x100 are both set, and runs the action.
   Flag 1 means the action is done: actions 0, 1, 2 and 4 are followed by action 4. After the count at
   work + 0x36 runs out the actor is freed once it is far away and not marked as on screen. Then it
   animates, draws the shadow and, with flag 2, adds a hit sphere 0x28 above itself.
   The height is worked out before a `do { } while (0)` around the store and the call: only that form
   gives the original instruction order. */
s32 Actor00_r1_play(void *arg) {
    Actor_8010A9EC *actor = arg;
    State_8010A9EC *work;
    s32 y;

    actor->prevAction = actor->action;
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevTurn = actor->turn;
    actor->x15E = 0x4210;
    actor->work.chance = rand();
    work = &actor->work;
    if ((actor->work.flags & 0x104) == 0x104) {
        func_801090F0((u8 *)actor);
    }
    Actor00_r1_act_tbl[actor->routine](actor);
    if (actor->work.flags & 1) {
        switch (actor->routine) {
        case 0:
        case 1:
        case 2:
        case 4:
            actor->routine = 4;
            break;
        }
        *(s16 *)&actor->stage = 0;
        work->flags &= 0xFFFE;
    }
    if (work->rest == 0 && actor->distance > 0x800000 && !(actor->x6 & 0x80)) {
        Actor_free(actor);
    }
    if (work->wait != 0) {
        work->wait--;
    }
    if (work->rest != 0) {
        work->rest--;
    }
    if (actor->prevAction != actor->action) {
        Obj_anim_set(actor, actor->action, 0);
    } else {
        Obj_anim_step((UpdateActor *)actor);
    }
    if (actor->state & 2) {
        Shadow_queue_obj((UpdateActor *)actor, 0x30, 0x200, 0);
    }
    if (actor->state & 1) {
        if (work->flags & 2) {
            work->mark = actor->pos;
            y = (u16)work->mark.y - 0x28;
            do {
                work->mark.y = y;
                Hit_sphere_add(&work->mark, 0x28, 0, 0x8000, actor->slot, &work->markWork, 0x04000000, 0x800000, 0x80);
            } while (0);
        }
    }
}

extern void (*D_80116F44[])(void);
extern void (*D_80117054[])(void);
extern void (*D_80116EA8[])(void);
extern void (*D_8011700C[])(void);
extern void (*D_80116E58[])(void);
extern void (*D_80117028[])(void);
extern void (*D_80116FA0[])(void);
extern void (*D_80117040[])(void);
extern void (*D_8011701C[])(void);

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Actor00_r1_free alone has 144
 * copies in 33 level files -- so the C here is written to be copy-pasted.
 *
 * Notes that cost iterations, keep them:
 *  - PosXYZ being 2-aligned is load-bearing: it is what makes `w->pos =
 *    w->homePos` compile to the lwl/lwr + swl/swr pair instead of lw/sw.
 *  - lh vs lhu here is NOT a signedness signal on the field. Every 16-bit field
 *    below is s16; cc1-27 emits lhu when the value is only consumed by
 *    truncating arithmetic and lh when the full value matters. `angle` appears
 *    as both.
 *  - A 16-bit field tested after arithmetic emits `sll 16` when s16 and
 *    `andi 0xffff` when u16 (func_801083DC).
 *
 * Mirror of this file lives at src/ST03B/... (identical code chunk). Keep in sync.
 */
typedef struct PosXYZ {
    s16 x;
    s16 y;
    s16 z;
    s16 unk6;
} PosXYZ;

typedef struct WORK {
    u8      pad0[0xA];
    u8      xA;                  /* 0x00A routine/step byte */
    u8      padB[0xE - 0xB];
    u8      xE;                  /* 0x00E swing amplitude (units of 8) */
    u8      padF[0x14 - 0xF];
    PosXYZ  pos;                 /* 0x014 */
    s32     posFxX;              /* 0x01C 16.16 fixed-point position */
    s32     posFxY;              /* 0x020 */
    s32     posFxZ;              /* 0x024 */
    u8      pad28[0x46 - 0x28];
    s16     x46;                 /* 0x046 */
    s16     x48;                 /* 0x048 */
    u8      pad4A[0x56 - 0x4A];
    s16     angle;               /* 0x056 */
    u8      pad58[0x64 - 0x58];
    s16     targetAngle;         /* 0x064 */
    u8      pad66[0xA7 - 0x66];
    s8      xA7;                 /* 0x0A7 signed state flag */
    u8      padA8[0x350 - 0xA8];
    s16     x350;                /* 0x350 countdown timer / turn rate */
    s16     homeAngle;           /* 0x352 */
    PosXYZ  homePos;             /* 0x354 */
    s16     x35C;                /* 0x35C direction flag */
    s16     x35E;                /* 0x35E swing counter */
    s16     x360;                /* 0x360 */
    s16     x362;                /* 0x362 second direction flag */
    s16     x364;                /* 0x364 */
    s16     x366;                /* 0x366 swing limit / target step */
} WORK;

/* A second object genus in this cluster: actor/NPC handlers that talk to the
 * player. Kept as its own typedef because its 0x14 block is three u16 world
 * coords (not WORK's PosXYZ) and its 0x56 angle is u16 (not s16) -- and
 * signedness here is load-bearing, so merging the two would break both. */
typedef struct ACTOR_WORK {
    u8      pad0[0x9];
    u8      x9;                  /* 0x009 routine */
    u8      padA[0xC - 0xA];
    u8      xC;                  /* 0x00C */
    u8      xD;                  /* 0x00D next-routine; bit 7 = force */
    u8      padE[0x14 - 0xE];
    u16     x14;                 /* 0x014 world X */
    u16     x16;                 /* 0x016 */
    u16     x18;                 /* 0x018 world Z */
    u8      pad1A[0x56 - 0x1A];
    u16     x56;                 /* 0x056 facing angle (12-bit) */
    u8      pad58[0xAC - 0x58];
    u8      xAC;                 /* 0x0AC requested action id */
    u8      padAD[0x348 - 0xAD];
    u16     x348;                /* 0x348 flag bits */
    u8      x34A;                /* 0x34A action id to run on arrival */
    u8      x34B;                /* 0x34B subtask refcount */
    s16     x34C;                /* 0x34C target angle */
    s16     x34E;                /* 0x34E turn rate */
} ACTOR_WORK;

typedef struct PL_WORK2 {
    u8      x0;                  /* 0x000 status flag bits */
    u8      pad1[0x9 - 0x1];
    u8      x9;                  /* 0x009 routine */
    u8      xA;                  /* 0x00A sub-routine */
    u8      padB[0x14 - 0xB];
    u16     x14;                 /* 0x014 world X */
    u16     x16;
    u16     x18;                 /* 0x018 world Z */
} PL_WORK2;
extern PL_WORK2 Player_work;

typedef struct GAME_WORK2 {
    s8      routine_0;
} GAME_WORK2;

typedef struct OFS {
    s16 x0;
    s16 x2;                      /* X offset */
    s16 x4;
    s16 x6;
    s16 x8;
    s16 xA;                      /* Z offset */
    s16 xC;
    s16 xE;
} OFS;

/* Aggregate spelling is load-bearing: as a scalar, GCC 2.7 proves it cannot
 * alias a struct store and hoists the load above it. See LESSONS. */

s32  Camera_in_move(void);
s16  Vec_turn_step(void *, void *, s16, s16);
s32  MojiTaskExec2(s32, s32);

void Actor00_r1_free(void) {
    ((M2C_UNK (*)())Actor_free)();
}

#include "stage_bits_state.h"
/* Waits, holding animation 0, until flag 0x10 is set or the hit word shows damage; then marks the
   action done. */
void Actor00_r1_act0(u8 *actor) {
    BitsState *state = (BitsState *) (actor + 0x348);

    switch (actor[0xA]) {
    case 0:
        actor[0xA]++;
        actor[0xAC] = 0;
    case 1:
        if ((state->flags & 0x10) || (state->unk14 & 0xFFFFFF)) {
            state->flags |= 1;
        }
        break;
    }
}

void Obj_move_by_heading(void *, s32, s32, s32);
s32 func_8004B414(void *);

/* Leaps forward: crouches, rises and falls along an arc (a wall stops the forward speed), lands,
   recovers, then marks the action done and sets flags 8 and 0x100. */
void Actor00_r1_act1(HopActor *actor) {
    HopState *state = &actor->state;
    s32 contact;

    switch (actor->step) {
    case 0:
        actor->step++;
        actor->action = 0x21;
        actor->speedX = 13;
        actor->speedY = -24;
        actor->x110 = 7;
        state->timer = 4;
        state->x8 = 0;
        state->flags &= ~8;
        /* fallthrough */
    case 1:
        if (--state->timer >= 0) {
            if (state->timer < 2) {
                Obj_move_by_heading(actor, actor->speedX, actor->speedY, 0);
                func_8004B414(actor);
            }
            break;
        }
        state->timer = 7;
        actor->action = 0x22;
        actor->step++;
        /* fallthrough */
    case 2:
        state->timer--;
        actor->speedY = (4 - state->timer) << 3;
        Obj_move_by_heading(actor, actor->speedX * 16, actor->speedY * 16, 0);
        contact = func_8004B414(actor);
        if (contact) {
            if (contact & 0xF00) {
                actor->speedX = 0;
            }
            if ((contact & 0x1000) && state->timer <= 0) {
                state->timer = 18;
                actor->action = 0x23;
                actor->step++;
            }
        }
        break;
    case 3:
        if (--state->timer < 0) {
            actor->x110 = 6;
            state->flags |= 0x109;
        }
        break;
    }
}

typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 tick;
    u8 pad6[2];
    s16 x8;
} State_8010AECC;

typedef struct {
    u8 pad0[0xA];
    u8 stage;
    u8 padB[0x44 - 0xB];
    s16 speed, rise;
    u8 pad48[0xAC - 0x48];
    u8 action;
    u8 padAD[0x110 - 0xAD];
    u8 x110;
    u8 pad111[0x348 - 0x111];
    State_8010AECC state;
} Actor_8010AECC;

/* Leaps back: crouches for four frames, leaps away from where it faces (the rise grows by 8 a frame
   from a negative start), lands, waits and gets up; then the action is done.
   In stage 2 the new count stays in a whole-number local, read without its sign: reading the field
   back after `tick--` would extend the sign first, two instructions more. */
void Actor00_r1_act2(Actor_8010AECC *actor) {
    State_8010AECC *state = &actor->state;
    s32 hit;
    s32 n;

    switch (actor->stage) {
    case 0:
        actor->action = 0x25;
        actor->speed = -0xB;
        actor->rise = -0x18;
        actor->x110 = 7;
        actor->stage++;
        state->tick = 4;
        state->x8 = 0;
        state->flags &= 0xFFF7;
    case 1:
        state->tick--;
        if (state->tick >= 0) {
            if (state->tick < 2) {
                Obj_move_by_heading(actor, actor->speed, actor->rise, 0);
                func_8004B414(actor);
            }
            break;
        }
        state->tick = 0xB;
        actor->action = 0x26;
        actor->stage++;
    case 2:
        n = (u16)state->tick - 1;
        state->tick = n;
        actor->rise = (8 - n) * 8;
        Obj_move_by_heading(actor, actor->speed << 4, actor->rise << 4, 0);
        hit = func_8004B414(actor);
        if (hit != 0) {
            if (hit & 0xF00) {
                actor->speed = 0;
            }
            if (hit & 0x1000) {
                if (state->tick <= 0) {
                    state->tick = 0x26;
                    actor->action = 0x27;
                    actor->stage++;
                }
            }
        }
        break;
    case 3:
        state->tick--;
        if (state->tick >= 0) {
            break;
        }
        state->tick = 0x11;
        actor->action = 0x28;
        actor->stage++;
    case 4:
        state->tick--;
        if (state->tick < 0) {
            state->flags |= 0x109;
            actor->x110 = 6;
        }
        break;
    }
}

s32 Hit_side_calc(void *, void *, s16, s32);
extern u8 D_80124984[];
extern u8 D_80124988[][4];
void func_80047228(void *, void *, s32);

typedef struct { s16 x, y, z, pad; } Vec16_8010B0C4;

typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 tick;
    u8 pad6[2];
    s16 x8;
    u8 padA[0x14 - 0xA];
    s32 hit;
    u8 pad18[4];
    u8 from[0x18];
    s16 dropped;
} State_8010B0C4;

typedef struct {
    u8 pad0[0xA];
    u8 stage, sub;
    u8 padC[8];
    Vec16_8010B0C4 pos;
    u8 pad1C[0x44 - 0x1C];
    s16 speed, rise;
    u8 pad48[6];
    s16 fall;
    u8 pad50[6];
    s16 angle;
    u8 pad58[0xA4 - 0x58];
    u8 xA4;
    u8 padA5[7];
    u8 action;
    u8 padAD[0x110 - 0xAD];
    u8 x110;
    u8 pad111[0x15E - 0x111];
    s16 x15E;
    u8 pad160[0x180 - 0x160];
    Vec16_8010B0C4 parts[57];
    State_8010B0C4 state;
} Actor_8010B0C4;

/* The action the damage routine sets when life is gone. It hops (turning first by the side of the hit,
   if one started the hop), and on landing it can throw out pickups, at most three times and never on
   the first landing. It then lies in step 4, starting puffs at four joints four times in every 64
   frames (no more after the third drop), until a hit with bit 0x20000000 starts another hop.
   Step 0 writes the speed twice, as the original does. */
void Actor00_r1_act3(Actor_8010B0C4 *actor) {
    State_8010B0C4 *state = &actor->state;
    s32 i;
    u8 *effect;
    s32 hit;

    switch (actor->stage) {
    case 4:
        if (!(state->hit & 0x20000000)) {
            if (state->tick == D_80124984[actor->sub] && state->dropped < 3) {
                for (i = 0; i < 4; i++) {
                    effect = Effect_alloc();
                    if (effect == NULL) {
                        break;
                    }
                    effect[0] = 3;
                    effect[2] = 0x83;
                    effect[3] = 0;
                    *(s16 *)(effect + 0x1C) = actor->parts[D_80124988[actor->sub][i]].x;
                    *(s16 *)(effect + 0x1E) = actor->parts[D_80124988[actor->sub][i]].y - i * 0xC;
                    *(s16 *)(effect + 0x20) = actor->parts[D_80124988[actor->sub][i]].z;
                }
                actor->sub = (actor->sub + 1) & 3;
            }
            state->tick = (state->tick + 1) & 0x3F;
            break;
        }
        hit = Hit_side_calc(&actor->pos, state->from, actor->angle, 0);
        if (hit & 0xFFFF0000) {
            actor->angle = (hit + 0x800) & 0xFFF;
        } else {
            actor->angle = hit;
        }
        *(s16 *)&actor->stage = 0;
    case 0:
        actor->action = 4;
        actor->speed = -0x100;
        actor->rise = 0x300;
        actor->sub = 0;
        actor->x110 = 7;
        actor->stage++;
        state->x8 = 0;
        state->tick = 0;
        state->flags = (state->flags | 0x20) & 0xFFB3;
        actor->speed = 0x100;
        actor->rise = -0x300;
        actor->fall = 0x80;
        Sound_call2(0xA2, (s16 *)&actor->pos);
    case 1:
    case 2:
        Obj_move_by_heading(actor, actor->speed, actor->rise, 0);
        actor->rise += actor->fall;
        hit = func_8004B414(actor);
        if (hit != 0) {
            if (hit & 0xF00) {
                actor->angle = (actor->angle + 0x800) & 0xFFF;
            }
            if (hit & 0x1000) {
                if (!(state->flags & 0x40)) {
                    state->flags |= 0x40;
                    if ((state->flags & 0x80) && state->dropped < 3) {
                        state->dropped++;
                        func_80047228(actor, &actor->pos, 1);
                    }
                    state->flags |= 0x80;
                }
                Sound_call2(0xDA, (s16 *)&actor->pos);
                actor->speed = 0x60;
                actor->rise = -0x200;
                actor->stage++;
            }
        }
        break;
    case 3:
        if (actor->xA4 == 0) {
            actor->sub = 0;
            actor->action = 5;
            actor->stage++;
        }
        break;
    }
    actor->x15E = 0x190C;
}

typedef struct { u8 b[8]; } Bytes8_8010B438;
typedef struct { s32 w[4]; } Words4_8010B438;

/* Runs away from the player: turns its heading to point away from them and moves forward. On a wall or a change
   of floor height over 0x10 it goes back to its last position and turns round. On a frame where the random
   halfword is a multiple of 0x200 it changes to action 1, the leap forward. */
void Actor00_r1_act4(u8 *actor) {
    u8 *state = actor + 0x348;
    u8 *player = (u8 *)&Player_work;
    s32 hit;

    switch (actor[0xA]) {
    case 0:
        actor[0xA] = 1;
        *(s16 *)(actor + 0x44) = 0xC0;
        *(s16 *)(actor + 0x66) = 0x18;
        actor[0xAC] = 9;
    case 1:
        *(s16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + Vec_turn_step(player + 0x14, actor + 0x14, *(s16 *)(actor + 0x56), 0x18)) & 0xFFF;
        Obj_move_by_heading(actor, *(s16 *)(actor + 0x44), 0, 0);
        hit = func_8004B414(actor);
        *(s32 *)(actor + 0x20) = (*(s16 *)(actor + 0x16) = func_80048E6C(actor)) << 16;
        if ((hit & 0xF00) || ((*(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E)) >= 0 ? (*(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E)) : -(*(s16 *)(actor + 0x16) - *(s16 *)(actor + 0x2E))) > 0x10) {
            *(Bytes8_8010B438 *)(actor + 0x14) = *(Bytes8_8010B438 *)(actor + 0x2C);
            *(Words4_8010B438 *)(actor + 0x1C) = *(Words4_8010B438 *)(actor + 0x34);
            *(s16 *)(actor + 0x56) = (*(u16 *)(actor + 0x56) + 0x800) & 0xFFF;
        }
        if (!(*(u16 *)(state + 2) & 0x1FF)) {
            actor[9] = 1;
            *(s16 *)(actor + 0xA) = 0;
        }
        break;
    }
}

extern u8 D_80124998[];
s32 Hit_side_calc(void *, void *, s16, s32);

/* Takes the damage in the hit word; only hits with a bit of 0x38000000 lower the life. At no life
   left it starts four puffs and sets action 3. Otherwise, with flag 8, a hit with bit 0x20000000 or
   enough added-up damage (parameter byte 0x19) turns the actor and sets action 2 (leap back) for a hit from
   the front or action 1 (leap forward) for one from behind. Flashes the colour. Returns 1 always. */
s32 func_801090F0(u8 *work) {
    u8 *st = work + 0x348;
    s32 damage = M2C_FIELD(work, s32 *, 0x35C) & 0xFFFFFF;
    s16 i;
    s32 turn;
    u8 *part;
    u8 *joint1;
    u8 *joint2;
    u8 *joint3;

    if (damage != 0) {
        if (M2C_FIELD(work, s32 *, 0x35C) & 0x38000000) {
            M2C_FIELD(work, s16 *, 0xB2) = M2C_FIELD(work, u16 *, 0x6E);
            M2C_FIELD(work, s16 *, 0x6E) -= damage;
            if (M2C_FIELD(work, s16 *, 0x6E) <= 0) {
                M2C_FIELD(work, s16 *, 0x6E) = M2C_FIELD(work, s16 *, 0xB2) = -1;
                M2C_FIELD(work, u16 *, 0x348) &= 0xFFF3;
                damage = Actor_param_tbl[work[2]][0x19];
                for (i = 0; i < 4; i++) {
                    part = (u8 *)Effect_alloc();
                    if (part == NULL) {
                        break;
                    }
                    part[0] = 1;
                    part[2] = 0x83;
                    part[3] = 3;
                    joint1 = work + D_80124998[i] * 8;
                    M2C_FIELD(part, u16 *, 0x1C) = M2C_FIELD(joint1, u16 *, 0x180);
                    joint2 = work + D_80124998[i] * 8;
                    M2C_FIELD(part, u16 *, 0x1E) = M2C_FIELD(joint2, u16 *, 0x182) - i * 12;
                    joint3 = work + D_80124998[i] * 8;
                    M2C_FIELD(part, u16 *, 0x20) = M2C_FIELD(joint3, u16 *, 0x184);
                }
                work[9] = 3;
                M2C_FIELD(work, s16 *, 0xA) = 0;
            }
            if (M2C_FIELD(st, u16 *, 0) & 8) {
                M2C_FIELD(st, s16 *, 0xA) += damage;
                if ((M2C_FIELD(st, s32 *, 0x14) & 0x20000000) || M2C_FIELD(st, s16 *, 0xA) >= Actor_param_tbl[work[2]][0x19]) {
                    Sound_call2(0xA2, (void *)(work + 0x14));
                    turn = Hit_side_calc(work + 0x14, st + 0x1C, M2C_FIELD(work, s16 *, 0x56), 0);
                    M2C_FIELD(work, s16 *, 0x56) = turn + 0x800;
                    if (turn & 0xFFFF0000) {
                        work[9] = 1;
                    } else {
                        work[9] = 2;
                    }
                    M2C_FIELD(st, s16 *, 0xA) = 0;
                }
                M2C_FIELD(work, s16 *, 0xA) = 0;
            } else {
                Sound_call2(0xA0, (void *)(work + 0x14));
            }
            M2C_FIELD(work, s16 *, 0x15E) = 0x7FFF;
        } else {
            Sound_call2(0xA3, (void *)(work + 0x14));
        }
    }
    return 1;
}

/* Entry: runs the mode routine. */
void Npc_main(u8 *obj) {
    Npc_mode_tbl[obj[0x8]](obj);
}

extern u8 D_80124EEC[];
void Obj_model_set(s32, s32);
void Npc_play(UpdateActor *);

/* Sets up a townsperson: model, scale by kind, home point and facing, and how near
 * the player must be for it to run (more when options bit 4 is set). The low three
 * bits of the options pick its first action. Runs one frame at once. */
void Npc_init(SpawnActor *actor) {
    SpawnState *state = &actor->state;

    actor->flags |= 2;
    if (actor->param) {
        Obj_model_set((s32)actor, (s32)&actor->param);
    } else {
        Obj_model_set((s32)actor, 0);
    }
    if (actor->kind == 0x26) {
        actor->x158 = 0x01D701D7;
        actor->x15C.word = 0x1D7;
    } else if (actor->kind == 0x24 || actor->kind == 0x30 ||
               actor->kind == 0x42 || actor->kind == 0x53 ||
               actor->kind == 0x5C || actor->kind == 0x44) {
        actor->x158 = 0x021A021A;
        actor->x15C.word = 0x21A;
    } else if (actor->kind == 0x5E) {
        actor->x158 = 0x020001C0;
        actor->x15C.word = 0x180;
    } else {
        actor->x158 = 0x02000200;
        actor->x15C.word = 0x200;
    }
    actor->x15C.halves.high = 0x4210;
    state->mode = 2;
    state->timer = 0;
    if (actor->options & 0x10) {
        state->range = 10000;
    } else {
        state->range = 5000;
    }
    state->home = actor->pos;
    state->homeAngle = actor->angle;
    actor->table = D_80124EEC;
    actor->speed = 0;
    actor->x58 = 0;
    actor->x44 = 0;
    actor->x48 = 0;
    actor->x6E = 0;
    actor->xB0 = 0;
    actor->xB2 = 0;
    actor->x78 = 0;
    actor->routine = 1;
    actor->xA = 0;
    actor->xB = 0;
    actor->step = actor->options & 7;
    Obj_anim_set(actor, 0, 0);
    Npc_play((UpdateActor *)actor);
}

extern ActorParams D_8012499C[];
s32 func_8010BCB0(struct ACTOR_WORK *, s16, s32);
void func_8010BB08(UpdateActor *);
extern void (*Npc_act_tbl[])(UpdateActor *);

/* One frame of a townsperson; does nothing while the player is out of its range.
 * Takes an examine by the player, runs the action for byte 9, then keeps the actor
 * on the floor (unless options bit 5), steps the animation and queues its shadow. */
void Npc_play(UpdateActor *actor) {
    ActorParams *params = &D_8012499C[actor->kind];
    UpdateState *state = &actor->state;

    if (!(func_8010BCB0((struct ACTOR_WORK *)actor, 0, state->range) & 0xFF)) {
        return;
    }
    saveActorPose(actor);
    if (state->flags & 2) {
        func_8010BB08(actor);
    }
    Npc_act_tbl[actor->step](actor);

    finishActorUpdate(actor, state, params);
}

/* ST03 ovl0, high-duplicate cluster (64 functions, no jump tables).
 * These bodies recur across the whole game -- Npc_free alone has 144
 * copies in 33 level files -- so the C here is written to be copy-pasted.
 *
 * Notes that cost iterations, keep them:
 *  - PosXYZ being 2-aligned is load-bearing: it is what makes `w->pos =
 *    w->homePos` compile to the lwl/lwr + swl/swr pair instead of lw/sw.
 *  - lh vs lhu here is NOT a signedness signal on the field. Every 16-bit field
 *    below is s16; cc1-27 emits lhu when the value is only consumed by
 *    truncating arithmetic and lh when the full value matters. `angle` appears
 *    as both.
 *  - A 16-bit field tested after arithmetic emits `sll 16` when s16 and
 *    `andi 0xffff` when u16 (func_801083DC).
 *
 * Mirror of this file lives at src/ST03B/... (identical code chunk). Keep in sync.
 */

/* A second object genus in this cluster: actor/NPC handlers that talk to the
 * player. Kept as its own typedef because its 0x14 block is three u16 world
 * coords (not WORK's PosXYZ) and its 0x56 angle is u16 (not s16) -- and
 * signedness here is load-bearing, so merging the two would break both. */

/* Aggregate spelling is load-bearing: as a scalar, GCC 2.7 proves it cannot
 * alias a struct store and hoists the load above it. See LESSONS. */

void Npc_free(void) {
    ((M2C_UNK (*)())Actor_free)();
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Npc_act0(u8 *work) {
    D_80124F28[work[0xa]](work);
}

extern u8 D_80124F38[][16];

s32 func_8010BC10(u8 kind);

/* Standing, step 0: plays the idle animation and picks a random wait from the row
 * that the placement byte at 0xE selects. */
void func_8010975C(StageNpc *npc) {
    u8 *waits = D_80124F38[npc->param0 & 3];

    npc->action = func_8010BC10(npc->kind);
    npc->timer = waits[rand() & 0xF];
    npc->step++;
}

s32 func_8010BB70(u8 kind);

/* Standing, step 1: when the wait ends, plays a gesture animation. Kind 0x49 then
 * waits 120 frames in the next step and every other kind 1. */
void func_801097CC(StageNpc *npc) {
    if (--npc->timer == 0) {
        if (npc->kind == 0x49) {
            npc->timer = 120;
        } else {
            npc->timer = 1;
        }
        npc->action = func_8010BB70(npc->kind);
        npc->step++;
    }
}

/* Standing, step 2: waits for the timer and the end of the animation. Kind 0x49 plays
 * animation 9 and goes to step 3; other kinds start again at step 0. */
void func_80109840(void *actor) {
    s16 timer;
    s16 left;

    timer = M2C_FIELD(actor, s16 *, 0x350);
    if (((timer == 0) || (left = timer - 1, M2C_FIELD(actor, s16 *, 0x350) = left, ((left << 0x10) == 0))) && (M2C_FIELD(actor, s8 *, 0xA7) < 0)) {
        if (M2C_FIELD(actor, u8 *, 2) == 0x49) {
            M2C_FIELD(actor, s8 *, 0xAC) = 9;
            M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
            return;
        }
        M2C_FIELD(actor, u8 *, 0xA) = 0U;
    }
}

/* Standing, step 3: when the animation ends, starts again at step 0. */
void func_801098A8(WORK *actor) {
    if (actor->xA7 < 0) {
        actor->xA = 0;
    }
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Npc_act1(u8 *work) {
    D_80124F78[work[0xa]](work);
}

s32 func_8010BC60(void *, s32);

/* Patrol, step 0: the path is a straight line of (byte 0xE) * 8 frames of walking.
 * Sets the walking speed and the frames left to the far end. */
void func_80109900(StageNpc *npc) {
    npc->x35C = 0;
    npc->x366 = npc->param0 * 8;
    npc->x35E = npc->x366;
    npc->speedX = func_8010BC60(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->step++;
}

extern u8 D_80124FA4[], D_80124FE4[], D_80125004[];
s32 func_8010BC20(u8 kind);

/* Patrol, step 1: picks at random to walk on, stand, or turn back (not when at the
 * start of the line) and how long. Options bits 4 and 5 choose the row of choices. */
void func_80109958(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *waits = D_80124FE4;
    u8 *choices = D_80124FA4 + (actor->options & 0x30);
    u8 choice = choices[rand() & 0xF];

    switch (choice) {
    case 0:
        actor->action = func_8010BC20(actor->kind);
        actor->speed = func_8010BC60(actor, 1);
        break;
    case 1:
        waits += 0x10;
        actor->action = func_8010BC10(actor->kind);
        break;
    default:
        if (state->lane == state->limit) {
            choice = 0xFF;
        } else {
            actor->action = func_8010BC20(actor->kind);
            if (state->returning != 0) {
                actor->targetAngle = state->homeAngle;
            } else {
                actor->targetAngle = (state->homeAngle + 0x800) & 0xFFF;
            }
            waits = D_80125004;
        }
        break;
    }
    state->timer = waits[rand() & 0xF];
    if (choice != 0xFF) {
        actor->phase += choice + 1;
    }
}

/* Townsperson patrol, walking: one frame forward. At the end of the line it
   takes a facing from the placement byte and goes to step 5; when the walk
   time is up it picks again (step 1); with the player just ahead it stands
   and goes to step 9. */
void func_80109ABC(NpcActor *actor) {
    Obj_move_by_heading(actor, actor->speed, 0, 0);
    if (--actor->state.patrol.lane == 0) {
        if (actor->state.patrol.returning != 0) {
            actor->targetAngle = (actor->padE[1] & 0xF) << 8;
        } else {
            actor->targetAngle = ((u8) actor->padE[1] >> 4) << 8;
        }
        actor->phase = 5;
    } else if (--actor->state.patrol.timer == 0) {
        actor->phase = 1;
    } else if (func_8010BCB0((void *) actor, 0x40, 0x64) & 0xFF) {
        actor->action = func_8010BC10(actor->kind);
        actor->state.patrol.timer = 0x3C;
        actor->phase = 9;
    }
}

/* Counts the timer at 0x350 down and then goes back to step 1. */
void func_80109BA0(WORK *actor) {
    if (--actor->x350 == 0) {
        actor->xA = 1;
    }
}

/* Patrol, step 4: turns round on the spot, then walks the other way. The frames left
 * become the frames already walked. */
void func_80109BC8(WORK *actor) {
    s16 turn = Angle_turn_step(actor->targetAngle, actor->angle, 0x40);

    if (turn == 0) {
        actor->xA = 1;
        actor->x35C = 1 - actor->x35C;
        actor->x35E = actor->x366 - actor->x35E;
    }
    actor->angle = (actor->angle + turn) & 0xFFF;
}

/* Patrol, step 5: turns at the end of the line, then stands for 20 frames. */
void func_80109C44(StageNpc *npc) {
    s16 turn = Angle_turn_step(npc->targetAngle, npc->angle, 0x40);

    if (turn == 0) {
        npc->timer = 20;
        npc->action = func_8010BC10(npc->kind);
        npc->step++;
    }
    npc->angle = (npc->angle + turn) & 0xFFF;
}

/* Patrol, step 6: after the wait, plays a gesture animation for 70 frames. */
void func_80109CC0(StageNpc *npc) {
    if (--npc->timer == 0) {
        npc->action = func_8010BB70(npc->kind);
        npc->timer = 70;
        npc->step++;
    }
}

/* Patrol, step 7: when the 70 frames end, sets the facing to go back along the line.
 * Kind 0x49 first plays animation 9 (step 10); other kinds turn at once (step 8). */
void func_80109D24(void *actor) {
    u16 timer;
    u8 kind;
    u8 kind_now;
    void *state;

    state = actor + 0x348;
    if (M2C_FIELD(actor, s8 *, 0xA7) < 0) {
        kind = M2C_FIELD(actor, u8 *, 2);
        if (kind != 0x49) {
            M2C_FIELD(actor, s8 *, 0xAC) = func_8010BC10(kind);
        }
    }
    timer = M2C_FIELD(state, u16 *, 8) - 1;
    M2C_FIELD(state, u16 *, 8) = timer;
    if ((timer << 0x10) == 0) {
        kind_now = M2C_FIELD(actor, u8 *, 2);
        if (kind_now == 0x49) {
            M2C_FIELD(actor, s8 *, 0xAC) = 9;
            M2C_FIELD(actor, u8 *, 0xA) = 0xAU;
        } else {
            M2C_FIELD(actor, s8 *, 0xAC) = func_8010BC20(kind_now);
            M2C_FIELD(actor, u8 *, 0xA) = (u8) (M2C_FIELD(actor, u8 *, 0xA) + 1);
        }
        if (M2C_FIELD(state, s16 *, 0x14) != 0) {
            M2C_FIELD(actor, u16 *, 0x64) = (u16) M2C_FIELD(state, u16 *, 0xA);
        } else {
            M2C_FIELD(actor, u16 *, 0x64) = (u16) ((M2C_FIELD(state, u16 *, 0xA) + 0x800) & 0xFFF);
        }
        M2C_FIELD(state, u16 *, 0x16) = (u16) M2C_FIELD(state, u16 *, 0x1E);
    }
}

/* Patrol, step 8: turns to the new direction. After a walk back it is also put at its
 * home point and facing again, so that errors do not build up. */
void func_80109E0C(WORK *actor) {
    s16 turn = Angle_turn_step(actor->targetAngle, actor->angle, 0x40);

    actor->angle = (actor->angle + turn) & 0xFFF;
    if (turn == 0) {
        actor->xA = 1;
        if (actor->x35C != 0) {
            actor->pos = actor->homePos;
            actor->posFxX = actor->pos.x << 16;
            actor->posFxY = actor->pos.y << 16;
            actor->posFxZ = actor->pos.z << 16;
            actor->angle = actor->homeAngle;
        }
        actor->x35C = 1 - actor->x35C;
    }
}

/* Townsperson patrol, blocked by the player: when the wait ends and the
   player is still just ahead, either waits 60 frames more (within 5 frames of
   the start of the line) or turns back (step 4). With the way clear it picks
   again (step 1). */
void func_80109EC8(struct ACTOR_WORK *actor) {
    u16 time_left;

    time_left = M2C_FIELD(actor, u16 *, 0x350) - 1;
    M2C_FIELD(actor, u16 *, 0x350) = time_left;
    if ((time_left << 0x10) == 0) {
        if (func_8010BCB0(actor, 0x40, 0x64) & 0xFF) {
            if (M2C_FIELD(actor, s16 *, 0x35E) >= (M2C_FIELD(actor, s16 *, 0x366) - 5)) {
                M2C_FIELD(actor, u16 *, 0x350) = 0x3CU;
                return;
            }
            M2C_FIELD(actor, s8 *, 0xAC) = func_8010BC20(M2C_FIELD(actor, u8 *, 2));
            M2C_FIELD(actor, s8 *, 0xA) = 4;
            M2C_FIELD(actor, s16 *, 0x64) = (s16) ((M2C_FIELD(actor, u16 *, 0x56) + 0x800) & 0xFFF);
            return;
        }
        M2C_FIELD(actor, s8 *, 0xA) = 1;
    }
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

/* Patrol, step 10: when the animation ends, goes on to the turn in step 8. */
void func_80109F6C(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->step = 8;
        npc->action = func_8010BC20(npc->kind);
    }
}

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Npc_act2(u8 *work) {
    D_80125014[work[0xa]](work);
}

/* Circuit, step 0: the course is two straight sides of (byte 0xE) * 8 frames joined by
 * half turns. Clears the flags for the side, the direction and the turning. */
void func_80109FEC(WORK *actor) {
    actor->x35C = 0;
    actor->x35E = 0;
    actor->x362 = 0;
    actor->x46 = 0;
    actor->x48 = 0;
    actor->x366 = actor->xE * 8;
    actor->x360 = actor->x366;
    actor->xA++;
}

extern u8 D_80125030[], D_80125040[];

/* Circuit, step 1: picks at random to go on (straight or round the bend), stand, or
 * turn back the other way, and how long. Options bit 3 makes it run. */
void func_8010A020(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;
    u8 *waits = D_80125040;

    switch (D_80125030[rand() & 0xF]) {
    case 0:
        if (state->lane == 0) {
            actor->phase += 1;
        } else {
            actor->phase += 2;
        }
        if (actor->options & 8) {
            actor->speed = func_8010BC60(actor, 2);
            actor->action = 2;
        } else {
            actor->speed = func_8010BC60(actor, 1);
            actor->action = func_8010BC20(actor->kind);
        }
        waits = D_80125040;
        break;
    case 1:
        actor->action = func_8010BC10(actor->kind);
        waits += 0x10;
        actor->phase += 3;
        break;
    case 2:
        actor->action = func_8010BC20(actor->kind);
        waits += 0x20;
        state->laneAngle = (actor->rot.y + 0x800) & 0xFFF;
        actor->phase += 4;
        break;
    }
    state->timer = waits[rand() & 0xF];
}

/* Circuit, step 2: walks a straight side, then goes on to the half turn. At the home end
 * of the first side (its start, or its last frame the other way round) the position and
 * facing are set back to the home point. With the player in the way it stops for 60 frames. */
void func_8010A18C(NpcActor *actor) {
    NpcPatrolState *state = &actor->state.patrol;

    if (state->reversed == 0 && state->returning == 0 && state->stepsLeft == state->limit) {
        actor->rot.y = state->homeAngle;
        actor->pos = state->home;
        actor->fixed.x = actor->pos.x << 16;
        actor->fixed.y = actor->pos.y << 16;
        actor->fixed.z = actor->pos.z << 16;
    } else if (state->reversed != 0 && state->returning == 0 && state->stepsLeft == 1) {
        actor->rot.y = (state->homeAngle + 0x800) & 0xFFF;
        actor->pos = state->home;
        actor->fixed.x = actor->pos.x << 16;
        actor->fixed.y = actor->pos.y << 16;
        actor->fixed.z = actor->pos.z << 16;
    }
    Obj_move_by_heading(actor, actor->speed, 0, 0);
    if (--state->stepsLeft == 0) {
        actor->targetAngle = (actor->rot.y + 0x800) & 0xFFF;
        state->lane = 1 - state->lane;
        actor->phase = 1;
    } else if (--state->timer == 0) {
        actor->phase = 1;
    } else if ((u8)func_8010BCB0((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
        actor->action = func_8010BC10(actor->kind);
        state->timer = 60;
        actor->phase = 6;
    }
}

/* Circuit, step 3: walks round a half turn, at the turn rate in the byte at 0xF. It
 * stops for 60 frames if the player is in the way. */
void func_8010A360(u8 *actor) {
    u8 *state = actor + 0x348;
    s16 turn;

    turn = Angle_turn_step(M2C_FIELD(actor, s16 *, 0x64), M2C_FIELD(actor, s16 *, 0x56), M2C_FIELD(actor, s8 *, 0xF));
    if ((M2C_FIELD(actor, s16 *, 0x362) == 0 && turn < 0) || (M2C_FIELD(actor, s16 *, 0x362) != 0 && turn > 0)) {
        turn = -turn;
    }
    if (turn == 0) {
        M2C_FIELD(state, s16 *, 0x14) = 1 - M2C_FIELD(state, u16 *, 0x14);
        M2C_FIELD(state, s16 *, 0x18) = M2C_FIELD(state, u16 *, 0x1E);
        M2C_FIELD(state, s16 *, 0x16) = 1 - M2C_FIELD(state, u16 *, 0x16);
        actor[0xA] = 1;
    } else if (--M2C_FIELD(state, s16 *, 8) != 0) {
        if ((u8)func_8010BCB0((void *)actor, 0x40, 0x64)) {
            actor[0xAC] = func_8010BC10(actor[2]);
            M2C_FIELD(state, s16 *, 8) = 0x3C;
            actor[0xA] = 6;
            return;
        }
    } else {
        actor[0xA] = 1;
    }
    M2C_FIELD(actor, s16 *, 0x56) = (M2C_FIELD(actor, u16 *, 0x56) + turn) & 0xFFF;
    Obj_move_by_heading((void *)actor, M2C_FIELD(actor, s16 *, 0x44), 0, 0);
}

/* Counts the timer at 0x350 down and then goes back to step 1. */
void func_8010A490(WORK *actor) {
    if (--actor->x350 == 0) {
        actor->xA = 1;
    }
}

/* Circuit, step 5: turns round on the spot to go round the course the other way, at the
 * rate in the word at 0x350. */
void func_8010A4B8(WORK *actor) {
    s16 turn = Angle_turn_step(actor->x364, actor->angle, actor->x350);

    if (turn == 0) {
        if (actor->x35E != 0) {
            actor->x35C = 1 - actor->x35C;
        }
        actor->xA = 1;
        actor->x362 = 1 - actor->x362;
        actor->x360 = actor->x366 - actor->x360 + 1;
    }
    actor->angle = (actor->angle + turn) & 0xFFF;
}

/* Townsperson circuit, blocked by the player: when the wait ends and the
   player is still just ahead it turns to go round the other way (step 5),
   writing 0x64 to the timer word that the turn uses as its rate. With the way
   clear it picks again (step 1). */
void func_8010A560(struct ACTOR_WORK *actor) {
    u16 time_left;

    time_left = M2C_FIELD(actor, u16 *, 0x350) - 1;
    M2C_FIELD(actor, u16 *, 0x350) = time_left;
    if ((time_left << 0x10) == 0) {
        if (func_8010BCB0(actor, 0x40, 0x64) & 0xFF) {
            M2C_FIELD(actor, s8 *, 0xAC) = func_8010BC20(M2C_FIELD(actor, u8 *, 2));
            M2C_FIELD(actor, u16 *, 0x350) = 0x64U;
            M2C_FIELD(actor, s8 *, 0xA) = 5;
            M2C_FIELD(actor, s16 *, 0x364) = (s16) ((M2C_FIELD(actor, u16 *, 0x56) + 0x800) & 0xFFF);
            return;
        }
        M2C_FIELD(actor, s8 *, 0xA) = 1;
    }
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

/* Runs the routine for the object's step (byte 0xA) from a table. */
void Npc_act3(u8 *work) {
    D_80125070[work[0xa]](work);
}

/* Wander, step 0: the area reaches (byte 0xE) * 16 in x and (byte 0xF) * 16 in z to
 * each side of the home point. */
void func_8010A628(StageNpc *npc) {
    npc->speedX = func_8010BC60(npc, 1);
    npc->speedY = 0;
    npc->speedZ = 0;
    npc->x35C = npc->param0 * 16;
    npc->x35E = npc->param1 * 16;
    npc->step++;
}

extern u8 D_8012508C[], D_8012509C[], D_801250AC[], D_801250BC[], D_801250CC[];

/* Wander, step 1: picks at random to walk or run, stand, or turn to a random angle, and
 * how long. Kind 0x2A can also run in a circle, when it is near its home point. */
void func_8010A684(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;
    u8 *choices;
    u8 *runChances;
    u8 *waits;
    u8 choice;
    u16 x;
    u16 z;

    if (actor->kind == 0x2A) {
        choices = D_8012509C;
        runChances = D_801250BC;
        waits = D_801250CC;
    } else {
        choices = D_8012508C;
        runChances = D_801250AC;
        waits = D_801250CC;
    }
    choice = choices[rand() & 0xF];
    switch (choice) {
    case 0:
        if ((actor->options & 8) || runChances[rand() & 0xF]) {
            actor->action = 2;
            actor->speed = func_8010BC60(actor, 2);
        } else {
            actor->action = func_8010BC20(actor->kind);
            actor->speed = func_8010BC60(actor, 1);
        }
        break;
    case 1:
        actor->action = func_8010BC10(actor->kind);
        break;
    case 2:
        x = actor->pos.x - state->home.x + (state->width >> 1);
        z = actor->pos.z - state->home.z + (state->depth >> 1);
        if (x < state->width && z < state->depth) {
            actor->speed = func_8010BC60(actor, 1);
            actor->action = 2;
        } else {
            choice = 0xFF;
        }
        break;
    default:
        actor->targetAngle = rand() & 0xFFF;
        actor->action = func_8010BC20(actor->kind);
        state->nextPhase = 1;
        break;
    }
    state->timer = waits[rand() & 0xF];
    if (choice != 0xFF) {
        actor->phase += choice + 1;
    }
}

/* Wander, step 2: walks or runs forward and turns off the edges of its area. With the
 * player in the way it picks again; kind 0x2A turns round instead. */
void func_8010A8AC(NpcActor *actor) {
    NpcWanderState *state = &actor->state.wander;

    if ((u8)func_8010BCB0((struct ACTOR_WORK *)actor, 0x40, 0x64)) {
        if (actor->kind == 0x2A) {
            state->savedPhase = actor->phase;
            state->savedAction = actor->action;
            actor->phase = 6;
        } else {
            actor->phase = 1;
        }
        return;
    }
    Obj_move_by_heading(actor, actor->speed, 0, 0);
    if (actor->pos.x > state->home.x + state->width) {
        actor->pos.x = state->home.x + state->width;
        actor->phase = 5;
        state->nextPhase = 2;
        actor->targetAngle = 0x1000 - actor->rot.y;
        state->timer += 10;
    } else if (actor->pos.x < state->home.x - state->width) {
        actor->pos.x = state->home.x - state->width;
        actor->phase = 5;
        state->nextPhase = 2;
        actor->targetAngle = 0x1000 - actor->rot.y;
        state->timer += 10;
    }
    if (actor->pos.z > state->home.z + state->depth) {
        actor->pos.z = state->home.z + state->depth;
        actor->phase = 5;
        actor->targetAngle = (0x800 - actor->rot.y) & 0xFFF;
        state->nextPhase = 2;
        state->timer += 10;
    } else if (actor->pos.z < state->home.z - state->depth) {
        actor->pos.z = state->home.z - state->depth;
        actor->phase = 5;
        actor->targetAngle = (0x800 - actor->rot.y) & 0xFFF;
        state->nextPhase = 2;
        state->timer += 10;
    }
    actor->fixed.x = actor->pos.x << 16;
    actor->fixed.y = actor->pos.y << 16;
    actor->fixed.z = actor->pos.z << 16;
    if (--state->timer == 0) {
        actor->phase = 1;
    }
}

/* Counts the timer at 0x350 down and then goes back to step 1. */
void func_8010AA4C(WORK *actor) {
    if (--actor->x350 == 0) {
        actor->xA = 1;
    }
}

/* Wander step 4: moves the townsperson while turning them by 0x80 a frame, so in a circle, until the timer ends and
   step 1 picks again. If the player is just ahead, saves step and animation and goes to step 6. */
void func_8010AA74(struct ACTOR_WORK *actor) {
    u16 timer;
    u8 savedStep;

    if (func_8010BCB0(actor, 0x40, 0x64) & 0xFF) {
        savedStep = M2C_FIELD(actor, u8 *, 0xA);
        M2C_FIELD(actor, u8 *, 0xA) = 6U;
        M2C_FIELD(actor, s16 *, 0x360) = (s16) savedStep;
        M2C_FIELD(actor, s16 *, 0x362) = (s16) M2C_FIELD(actor, u8 *, 0xAC);
        M2C_FIELD(actor, u8 *, 0xAC) = func_8010BC10(M2C_FIELD(actor, u8 *, 2));
        return;
    }
    timer = M2C_FIELD(actor, u16 *, 0x350) - 1;
    M2C_FIELD(actor, u16 *, 0x350) = timer;
    if ((timer << 0x10) == 0) {
        M2C_FIELD(actor, u8 *, 0xA) = 1U;
    }
    Obj_move_by_heading(actor, (s32) M2C_FIELD(actor, s16 *, 0x44), 0, 0);
    M2C_FIELD(actor, u16 *, 0x56) = (u16) ((M2C_FIELD(actor, u16 *, 0x56) + 0x80) & 0xFFF);
}
/* Warning: struct ACTOR_WORK is not defined (only forward-declared) */

/* Wander, step 5: turns to the target angle and then goes to the step held at 0x366. */
void func_8010AB1C(WORK *actor) {
    s16 turn = Angle_turn_step(actor->targetAngle, actor->angle, 0x40);

    if (turn == 0) {
        actor->xA = actor->x366;
    }
    actor->angle = (actor->angle + turn) & 0xFFF;
}

/* Wander, step 6: sets up a half turn, after which it picks again (step 1). */
void func_8010AB80(StageNpc *npc) {
    npc->targetAngle = (npc->angle + 0x800) & 0xFFF;
    npc->action = func_8010BC20(npc->kind);
    npc->x366 = 1;
    npc->step = 5;
}

/* Townsperson action 4, the ordinary talk: runs the routine for the talk step
   in byte 0x34B. */
void Npc_act4(u8 *actor) {
    D_801250DC[actor[0x34b]](actor);
}

s32 func_80063BC8(void *, s32, s32, s32);

/* Talk, first step: keeps the facing and animation to return to, sets a turn rate of an
 * eighth of the angle to the player and starts the message numbered at byte 0xC. */
void func_8010AC0C(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = func_8010BC10(actor->kind);
    state->turnRate = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

extern s8 Talk_work[];
extern u8 Moji_flag[8];
/* Talk, step 1: faces the player and plays a gesture each time the message opens or turns
 * a page (Moji_flag bit 0x200000); neither with options bit 6. Goes to step 3 at its end. */
void func_8010ACF8(u8 *actor) {
    u8 *state = actor + 0x348;
    u8 *player = (u8 *)&Player_work;

    if (!(actor[0xD] & 0x40)) {
        ((struct { s16 v; } *)(actor + 0x56))->v = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x34E))) & 0xFFF;
        if (*(s32 *)Moji_flag & 0x200000) {
            actor[0xAC] = func_8010BB70(actor[2]);
            state[3] = state[3] + 1;
        }
    }
    if (Talk_work[0] == 0) {
        state[3] = 3;
        *(u16 *)state &= 0xFFFB;
        actor[0xAC] = func_8010BC10(actor[2]);
    }
}

extern M2C_UNK Player_pos;

/* Talk, step 2: faces the player while the gesture plays, then returns to step 1.
 * Goes to step 3 when the message has ended. */
void func_8010ADCC(void *actor) {
    M2C_FIELD(actor, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(actor, s16 *, 0x56) + Vec_turn_step(actor + 0x14, &Player_pos, M2C_FIELD(actor, s16 *, 0x56), M2C_FIELD(actor, s16 *, 0x34E))) & 0xFFF);
    if (M2C_FIELD(actor, s8 *, 0xA7) < 0) {
        M2C_FIELD(actor, s8 *, 0xAC) = func_8010BC10(M2C_FIELD(actor, u8 *, 2));
        M2C_FIELD(actor, u8 *, 0x34B) = (u8) (M2C_FIELD(actor, u8 *, 0x34B) - 1);
    }
    if (*Talk_work == 0) {
        M2C_FIELD(actor, u8 *, 0x34B) = 3U;
        M2C_FIELD(actor, u16 *, 0x348) = (u16) (M2C_FIELD(actor, u16 *, 0x348) & 0xFFFB);
        M2C_FIELD(actor, s8 *, 0xAC) = func_8010BC10(M2C_FIELD(actor, u8 *, 2));
    }
}

typedef struct {
    u8 pad0[0xA];
    u8 phase;
    u8 padB[0x34A - 0xB];
    u8 savedAction;
} Actor_801096AC;

/* Tells whether the interrupted animation and step are ones where the actor was already
 * turning (animation 1 at step 4, 5 or 8; animation 3 at step 4 or 5). */
u8 func_8010AE70(NpcActor *arg) {
    Actor_801096AC *actor = (void *)arg;

    switch (actor->savedAction) {
    case 1:
        switch (actor->phase) {
        case 4:
        case 5:
        case 8:
            return 1;
        }
        break;
    case 3:
        switch (actor->phase) {
        case 4:
        case 5:
            return 1;
        }
        break;
    }
    return 0;
}

u8 func_8010AE70(NpcActor *actor);

/* Talk, last step: turns back to the old facing, then resumes the old animation and the
 * action in the options. No turn back with options bit 7 or if it was turning before. */
void func_8010AEF4(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = Angle_turn_step(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || func_8010AE70(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

/* Townsperson action 4, the ordinary talk: runs the routine for the talk step
   in byte 0x34B. */
void Npc_act5(u8 *actor) {
    D_801250EC[actor[0x34b]](actor);
}

/* Talk, first step: keeps the facing and animation to return to, sets a turn rate of an
 * eighth of the angle to the player and starts the message numbered at byte 0xC. */
void func_8010AFF4(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    actor->action = func_8010BC10(actor->kind);
    state->turnRate = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

/* Talk, step 1: faces the player and plays a gesture each time the message opens or turns
 * a page (Moji_flag bit 0x200000); neither with options bit 6. Goes to step 3 at its end. */
void func_8010B0E0(u8 *actor) {
    u8 *state = actor + 0x348;
    u8 *player = (u8 *)&Player_work;

    if (!(actor[0xD] & 0x40)) {
        ((struct { s16 v; } *)(actor + 0x56))->v = (*(u16 *)(actor + 0x56) + Vec_turn_step(actor + 0x14, player + 0x14, *(s16 *)(actor + 0x56), *(s16 *)(actor + 0x34E))) & 0xFFF;
        if (*(s32 *)Moji_flag & 0x200000) {
            actor[0xAC] = func_8010BB70(actor[2]);
            state[3] = state[3] + 1;
        }
    }
    if (Talk_work[0] == 0) {
        state[3] = 3;
        *(u16 *)state &= 0xFFFB;
        actor[0xAC] = func_8010BC10(actor[2]);
    }
}

/* Talk, last step: turns back to the old facing, then resumes the old animation and the
 * action in the options. No turn back with options bit 7 or if it was turning before. */
void func_8010B1B4(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    s16 turn = Angle_turn_step(state->savedAngle, actor->rot.y, state->turnRate);

    if (turn == 0 || (actor->options & 0x80) || func_8010AE70(actor)) {
        actor->action = state->savedAction;
        state->flags |= 2;
        actor->step = actor->options & 7;
    } else {
        actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    }
}

/* Townsperson action 4, the ordinary talk: runs the routine for the talk step
   in byte 0x34B. */
void Npc_act6(u8 *actor) {
    D_801250F8[actor[0x34b]](actor);
}

/* Talk, first step: with the player in front, the usual talk. If not, plays animation
 * 3 or 4 by the side the player is on (no turn) and starts the next message number. */
void func_8010B2B4(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;
    u8 voice;

    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    if ((u8)func_8010BCB0((struct ACTOR_WORK *)actor, 0xFA, 0xC8)) {
        actor->action = func_8010BC10(actor->kind);
        state->turnRate = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        state->step++;
        voice = actor->voice;
    } else {
        /* This keeps the result of the comparison, not the turn itself. */
        if ((state->turnRate = Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x20) > 0)) {
            actor->action = 3;
        } else {
            actor->action = 4;
        }
        state->step = 4;
        voice = actor->voice + 1;
    }
    func_80063BC8(&actor->pos, 0, 0, voice);
}

extern s8 Talk_work[];

/* Talk from the side, step 4: when the message has ended, plays animation 5 or 6, to
 * match the side chosen at the start. */
void func_8010B408(StageNpc *npc) {
    NpcTalk *talk = &npc->talk;

    if (Talk_work[0] == 0) {
        talk->flags &= ~4;
        if (talk->turnRate != 0) {
            npc->action = 5;
        } else {
            npc->action = 6;
        }
        talk->step++;
    }
}

/* Talk from the side, step 5: when that animation ends, resumes the old animation and
 * the action in the options. */
void func_8010B458(StageNpc *npc) {
    if (npc->animState < 0) {
        npc->action = func_8010BC10(npc->kind);
        npc->action = npc->talk.arrivalAction;
        npc->talk.flags |= 2;
        npc->routine = npc->nextRoutine & 7;
    }
}

/* Townsperson action 4, the ordinary talk: runs the routine for the talk step
   in byte 0x34B. */
void Npc_act7(u8 *actor) {
    D_80125110[actor[0x34b]](actor);
}

extern s32 Camera_pitch;
s32 Vec_heading(ActorVector *, ActorVector *);
void Camera_shot_start(ActorFixed *, s32, s32, s32);

/* Talk with a camera shot, first step: puts the player in action 0x10, aims the camera at
 * the speaker and works out the turn rate toward the player. */
void func_8010B4F8(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    NpcPlayer *player = (NpcPlayer *)&Player_work;
    ActorFixed target;
    ActorVector pos;

    state->savedAngle = actor->rot.y;
    state->savedAction = actor->action;
    player->flags &= ~2;
    /* Going through `player` here would change the code. */
    ((NpcPlayer *)&Player_work)->routine = 0x10;
    ((NpcPlayer *)&Player_work)->step = 0;
    pos = actor->pos;
    target.x = actor->pos.x;
    target.y = actor->pos.y - 0x30;
    target.z = actor->pos.z;
    Camera_shot_start(&target, 0x100, Vec_heading(&pos, &player->pos), Camera_pitch + 0x6C);
    actor->action = func_8010BC10(actor->kind);
    state->turnRate = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
    state->step++;
}

/* Talk with a camera shot, step 1: faces the player and starts the message once the
 * camera has stopped moving. */
void func_8010B658(ACTOR_WORK *work) {
    PL_WORK2 *player = &Player_work;

    if (Camera_in_move() == 0) {
        func_80063BC8(&work->x14, 0xD, 0, work->xC);
        work->x34B++;
    }
    work->x56 = (work->x56 + Vec_turn_step(&work->x14, &player->x14, work->x56, work->x34E)) & 0xFFF;
}

extern M2C_UNK Player_pos;
extern s8 Game_work;

/* Talk with the camera on the speaker, while the message shows: keeps turning
   to the player. When the message closes it ends the camera shot and skips to
   the turn back. If the game goes to its save routine (6) it moves on one
   step to wait for the return. */
void func_8010B6E0(void *actor) {
    M2C_FIELD(actor, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(actor, s16 *, 0x56) + Vec_turn_step(actor + 0x14, &Player_pos, M2C_FIELD(actor, s16 *, 0x56), M2C_FIELD(actor, s16 *, 0x34E))) & 0xFFF);
    if (*Talk_work == 0) {
        M2C_FIELD(actor, u16 *, 0x348) = (u16) (M2C_FIELD(actor, u16 *, 0x348) & 0xFFFB);
        M2C_FIELD(actor, u8 *, 0x34B) = (u8) (M2C_FIELD(actor, u8 *, 0x34B) + 2);
        M2C_FIELD(actor, s8 *, 0xAC) = func_8010BC10(M2C_FIELD(actor, u8 *, 2));
        Camera_shot_end();
        return;
    }
    if (Game_work == 6) {
        M2C_FIELD(actor, u8 *, 0x34B) = (u8) (M2C_FIELD(actor, u8 *, 0x34B) + 1);
    }
}

/* Talk that led to the save screen: once the game is back in play (routine
   3), clears the text tasks, shows message 0xDC and goes back one step. */
void func_8010B798(void *actor_ptr) {
    u8 *actor = actor_ptr;
    if (*(s8 *)&Game_work == 3) {
        MojiTaskKill();
        MojiTaskExec2(0, 0xDC);
        actor[0x34B]--;
    }
}

/* Talk with a camera shot, step 4: turns back and, when the camera is still, frees the
 * player and resumes the old animation and the action in the options. */
void func_8010B7F0(ACTOR_WORK *actor) {
    PL_WORK2 *player = &Player_work;
    s16 turn = Angle_turn_step(actor->x34C, actor->x56, actor->x34E);

    if ((turn == 0) || (actor->xD & 0x80)) {
        if (Camera_in_move() == 0) {
            player->x0 |= 2;
            Player_work.x9 = 0;
            Player_work.xA = 0;
            actor->xAC = actor->x34A;
            actor->x348 |= 2;
            actor->x9 = actor->xD & 7;
        }
    }
    actor->x56 = (actor->x56 + turn) & 0xFFF;
}

/* Townsperson action 4, the ordinary talk: runs the routine for the talk step
   in byte 0x34B. */
void Npc_act8(u8 *actor) {
    D_80125124[actor[0x34b]](actor);
}

/* Talk with animation 8, first step: starts the animation and the message and keeps the
 * facing and animation to return to. */
void func_8010B900(NpcActor *actor) {
    NpcTalkState *state = &actor->state.talk;
    u8 old = actor->action;

    actor->action = 8;
    state->step++;
    state->savedAngle = actor->rot.y;
    state->savedAction = old;
    state->turnRate = NPC_ABS(Vec_turn_step(&actor->pos, &Player_pos, actor->rot.y, 0x800)) >> 3;
    func_80063BC8(&actor->pos, 0, 0, actor->voice);
}

/* Talk with animation 8, step 1: faces the player until the message ends, then plays
 * animation 9. */
void func_8010B9E8(ACTOR_WORK *actor) {
    actor->x56 = (actor->x56 + Vec_turn_step(&actor->x14, &Player_work.x14, actor->x56, actor->x34E)) & 0xFFF;
    if (Talk_work[0] == 0) {
        actor->xAC = 9;
        actor->x348 &= ~4;
        actor->x34B++;
    }
}

/* Talk with animation 8, step 2: turns back; when turned and the animation has ended,
 * resumes the old animation and the action in the options. */
void func_8010BA68(void *actor) {
    s16 turn;

    turn = Angle_turn_step(M2C_FIELD(actor, s16 *, 0x34C), M2C_FIELD(actor, s16 *, 0x56), M2C_FIELD(actor, s16 *, 0x34E));
    if ((M2C_FIELD(actor, s8 *, 0xA7) < 0) && ((turn << 0x10) == 0)) {
        M2C_FIELD(actor, u8 *, 0xAC) = func_8010BC10(M2C_FIELD(actor, u8 *, 2));
        M2C_FIELD(actor, u8 *, 0xAC) = (u8) M2C_FIELD(actor, u8 *, 0x34A);
        M2C_FIELD(actor, u16 *, 0x348) = (u16) (M2C_FIELD(actor, u16 *, 0x348) | 2);
        M2C_FIELD(actor, s8 *, 9) = (s8) (M2C_FIELD(actor, u8 *, 0xD) & 7);
    }
    M2C_FIELD(actor, s16 *, 0x56) = (s16) (((u16) M2C_FIELD(actor, s16 *, 0x56) + turn) & 0xFFF);
}

extern NpcActor *Player_examine_obj;

/* If this actor is the one the player examines, starts a talk: action 6 for
   kind 0x34, 7 for kind 0x11, 8 for kind 0x49, else 4; talk step 0, flag 4
   set and flag 2 cleared. */
void func_8010BB08(UpdateActor *actor) {
    u8 *work = (u8 *)actor;
    u8 *examined = (u8 *)Player_examine_obj;
    u8 *talk_state = work + 0x348;

    if (examined == work) {
        if (examined[2] == 0x34) {
            examined[9] = 6;
        } else if (examined[2] == 0x11) {
            examined[9] = 7;
        } else if (examined[2] == 0x49) {
            examined[9] = 8;
        } else {
            examined[9] = 4;
        }
        talk_state[3] = 0;
        M2C_FIELD(talk_state, u16 *, 0) = (M2C_FIELD(talk_state, u16 *, 0) | 4) & 0xFFFD;
    }
}

/* Returns the number of the gesture animation for a kind; random (8 or 9) for kind 0x53. */
s32 func_8010BB70(u8 kind) {
    switch (kind) {
    case 0x0:
    case 0x50:
        return 0;
    case 0x11:
        return 1;
    case 0x39:
        return 0;
    case 0x2A:
        return 9;
    case 0x53:
        return (rand() & 1) | 8;
    default:
        return 8;
    }
}

/* Returns the number of the idle animation: 1 for kind 0x11 and 0 for the others. */
s32 func_8010BC10(u8 kind) {
    return kind == 0x11;
}

/* Returns the number of the walk animation: 0 for kinds 0x39, 0x4C and 0x4D and 1 for others. */
s32 func_8010BC20(u8 kind) {
    switch (kind) {
    case 0x39:
    case 0x4C:
    case 0x4D:
        return 0;
    }
    return 1;
}

extern u8 D_80124E7C[];
/* Returns a speed for the actor's kind: mode 1 is the walking speed from a table, any
 * other mode a faster (running) speed. */
s32 func_8010BC60(void *obj, s32 mode) {
    NpcActor *actor = obj;
    if ((mode & 0xFF) != 1) {
        if (actor->kind == 0x2A) {
            return 0x40;
        }
        if (actor->kind == 5) {
            return 0x140;
        }
        return 0x180;
    }
    return D_80124E7C[actor->kind];
}

/* Tests whether the point `ahead` world units in front of the object is within `range` of the player on both X and Z.
   Height is not looked at. */
s32 func_8010BCB0(struct ACTOR_WORK *obj, s16 ahead, s32 range) {
    extern void Vec_offset_by_heading(void *, s32, s32, s32, s32);
    extern s16 Player_pos_z;
    u8 *work = (u8 *)obj;
    struct { s16 x0, x2, x4, x6, x8, xA, xC, xE; } ofs;
    s32 ox;
    s32 oz;
    s32 dx;
    s32 dz;

    Vec_offset_by_heading(&ofs, *(s16 *)(work + 0x56), (s16)(ahead << 4), 0, 0);
    ox = ofs.x2;
    oz = ofs.xA;
    dx = range + (*(u16 *)(work + 0x14) + ox - *(u16 *)&Player_pos);
    dz = range + (*(u16 *)(work + 0x18) + oz - *(u16 *)&Player_pos_z);
    if ((u16)dx < (u16)range * 2) {
        if ((u16)dz < (u16)range * 2) {
            return 1;
        }
    }
    return 0;
}

extern void (*D_80125150[])(UpdateActor *);
void func_8010BD58(UpdateActor *arg0) {
    arg0->x15E = 0x4210;
    if (arg0->flags & 2) {
        Shadow_queue_obj(arg0, 0x30, 0x200, 0);
    }
    D_80125150[arg0->pad3[0]](arg0);
    if (arg0->step != 0) {
        func_80051B68(arg0, 3, -1, 0);
    } else {
        func_80051B68(arg0, 1, -1, 0);
    }
}

/* Entry: runs the mode routine. */
void func_8010BDEC(u8 *obj) {
    D_80125130[obj[0x8]](obj);
}

/* Entry: runs the mode routine. */
void func_8010BE28(u8 *obj) {
    D_8012513C[obj[0x8]](obj);
}

#include "stage_spawn_10be64.h"

/* Set up a newly spawned actor and remember where it started. */
void func_8010BE64(u8 *arg) {
    Spawned10BE64 *obj = (Spawned10BE64 *)arg;

    obj->flags |= 2;
    Obj_model_set((s32)obj, 0);
    *(s32 *)(arg + 0x158) = 0x02000200;
    *(s32 *)(arg + 0x15C) = 0x200;
    *(s16 *)(arg + 0x15E) = 0x4210;
    obj->rx = 0;
    obj->rz = 0;
    obj->x78 = 0;
    obj->speed = 0;
    obj->x44 = 0;
    obj->x46 = 0;
    obj->fx = obj->x << 16;
    obj->fy = obj->y << 16;
    obj->fz = obj->z << 16;
    obj->homeFx = obj->fx;
    obj->homeFy = obj->fy;
    obj->homeZ = obj->z;
    obj->homeX = obj->x;
    obj->homeY = obj->y;
    obj->homeZ = obj->z;
    obj->homeRx = obj->rx; obj->homeRy = obj->ry; obj->homeRz = obj->rz;
    obj->x48 = 0;
    obj->x4C = 0;
    obj->x4E = 0;
    obj->x50 = 0;
    obj->pad9 = 0;
    obj->radius = 0x80;
    Obj_anim_set(obj, obj->kind, 0);
    obj->done = 0;
    obj->routine++;
}

extern u8 Player_status_flag;
extern s16 D_8012BA08;

/* When this actor is the talk partner, frame the player and start talking. */
void func_8010BF78(UpdateActor *actor) {
    u8 *player = (u8 *)&Player_work;
    ActorFixed target;

    if ((u8 *)Player_examine_obj == (u8 *)actor) {
        Player_examine_obj = 0;
        player[0] &= 0xFD;
        Player_status_flag |= 0x80;
        target.x = M2C_FIELD(actor, s16 *, 0x180);
        target.y = M2C_FIELD(actor, s16 *, 0x182) - 0x20;
        target.z = M2C_FIELD(actor, s16 *, 0x184);
        Camera_shot_start(&target, 0x100, Vec_heading((ActorVector *)(player + 0x14), &actor->pos) + 0x800, Camera_pitch);
        Obj_anim_set(actor, 1, 0);
        D_8012BA08 = Vec_heading(&actor->pos, (ActorVector *)(player + 0x14));
        actor->routine = 2;
    } else if ((s8)actor->options == 0) {
        Obj_anim_step(actor);
    } else {
        Obj_anim_set(actor, (s8)actor->padE[0], 0);
        actor->options = 0;
    }
}

/* Mode 1: moves forward at the actor's speed. When byte 0xD is set it starts the animation at byte
   0xE and clears byte 0xD; otherwise it steps the animation. Who writes these has not been traced. */
void func_8010C090(UpdateActor *actor) {
    Obj_move_by_heading(actor, actor->forward, 0, 0);
    if (M2C_FIELD(actor, s8 *, 0xD) == 0) {
        Obj_anim_step(actor);
        return;
    }
    Obj_anim_set(actor, M2C_FIELD(actor, s8 *, 0xE), 0);
    M2C_FIELD(actor, s8 *, 0xD) = 0;
}

extern u8 D_80125158[];
typedef struct {
    u8 flags;
    u8 pad1[7];
    u8 routine;
    u8 pad9[4];
    s8 done, kind;
    u8 padF;
    void *table;
    s16 x, y, z, pad1A;
    s32 fx, fy, fz, pad28;
    s16 homeX, homeY, homeZ, pad32;
    s32 homeFx, homeFy, homeFz, pad40;
    s16 speed, sink, x48, pad4A;
    s16 x4C, x4E, x50, pad52;
    u16 rx, ry, rz, pad5A;
    u16 homeRx, homeRy, homeRz, pad62;
    s16 radius;
    u8 pad66[0x78 - 0x66];
    s32 x78;
    u8 pad7C[0x158 - 0x7C];
    s32 scaleXY, scaleZ_pad;
} Spawned_8010C0F4;

/* Saves the spawn pose as the home pose and starts the idle motion. */
void func_8010C0F4(u8 *arg) {
    Spawned_8010C0F4 *obj = (Spawned_8010C0F4 *)arg;

    obj->flags |= 2;
    Obj_model_set((s32)obj, 0);
    obj->table = D_80125158;
    *(s32 *)(arg + 0x158) = 0x02000200;
    *(s32 *)(arg + 0x15C) = 0x200;
    obj->rx = 0;
    obj->rz = 0;
    obj->x78 = 0;
    obj->speed = 0;
    obj->sink = 0;
    obj->fx = obj->x << 16;
    obj->fy = obj->y << 16;
    obj->fz = obj->z << 16;
    *(s16 *)(arg + 0x15E) = 0x4210;
    obj->homeFz = obj->fz;
    obj->homeX = obj->x;
    obj->homeY = obj->y;
    obj->homeZ = obj->z;
    obj->homeRx = obj->rx;
    obj->homeRy = obj->ry;
    obj->homeRz = obj->rz;
    obj->homeFx = obj->fx;
    obj->homeFy = obj->fy;
    obj->x48 = 0;
    obj->x4C = 0;
    obj->x4E = 0;
    obj->x50 = 0;
    obj->radius = 0x80;
    Obj_anim_set(obj, obj->kind, 0);
    obj->done = 0;
    obj->routine++;
}

/* Turn to face the target; once aligned and idle, start the next action. */
void func_8010C20C(UpdateActor *actor) {
    s16 turn = Angle_turn_step(D_8012BA08, actor->rot.y, actor->turnRate);

    actor->rot.y = ((u16)actor->rot.y + turn) & 0xFFF;
    if (turn == 0 && Camera_in_move() == 0) {
        func_80063BC8(&actor->pos, 3, 0, (s8)actor->padA[2]);
        Obj_anim_set(actor, 8, 0);
        actor->step = 1;
        actor->routine++;
    } else {
        Obj_anim_step(actor);
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010C2B4(UpdateActor *arg0) {
    if (*Talk_work == 0) {
        Camera_shot_end();
        Obj_anim_set(arg0, 1, 0);
        arg0->routine += 1;
        return;
    }
    Obj_anim_step(arg0);
}

/* Turns toward the saved heading, then hands control back to the player. */
void func_8010C318(UpdateActor *actor) {
    u8 *player = (u8 *)&Player_work;
    s16 turn = Angle_turn_step(actor->prevRot.y, actor->rot.y, actor->turnRate);

    actor->rot.y = (actor->rot.y + turn) & 0xFFF;
    if (turn == 0 && Camera_in_move() == 0) {
        Obj_anim_set(actor, 0, 0);
        actor->step = 0;
        Player_status_flag &= 0x7F;
        player[0] |= 2;
        actor->routine = 1;
    } else {
        Obj_anim_step(actor);
    }
}

/* Runs the routine for the variant byte. */
void Actor0B_main(u8 *obj) {
    D_80125164[obj[0x3]](obj);
}

void Obj_model_set_extra(UpdateActor *, s32);

/* Sets the actor's colours once, then keeps its previous transform current. */
void func_8010C408(UpdateActor *actor) {
    if (actor->routine == 0) {
        actor->flags |= 2;
        Obj_model_set_extra(actor, 0);
        *(s32 *)((u8 *)actor + 0x158) = 0x02000200;
        *(s32 *)((u8 *)actor + 0x15C) = 0x200;
        *(u16 *)((u8 *)actor + 0x15E) = 0x4210;
        Obj_anim_set(actor, 0, 0);
        actor->routine++;
    } else {
        actor->prevPos = actor->pos;
        actor->prevFixed = actor->fixed;
        actor->prevRot = actor->rot;
        Obj_anim_step(actor);
    }
}

extern void (*D_80125168[])(UpdateActor *);

/* Actor kind 0x35, once a frame: keeps the last pose, runs the routine picked by the variant (byte 3) and
   queues the shadow while drawn. */
void Actor10_main(UpdateActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_80125168[actor->pad3[0]](actor);
    if (actor->flags & 2) {
        Shadow_queue_obj(actor, 12, 0x200, 0);
    }
}

extern u8 D_80125178[];
/* Setup of actor kind 0x10: model, body box, on the floor, turn rate 0x40, forward speed 0x80, no life,
 * step 0. The spin starts as 10 about x and 0 about y and z. */
void func_8010C5C4(UpdateActor *actor) {
    s16 floorY;

    actor->rot.x = 0;
    actor->rot.z = 0;
    actor->turnRate = 0x40;
    actor->flags |= 2;
    Obj_model_set((s32) actor, 0);
    M2C_FIELD(actor, s32 *, 0x158) = 0x02000200;
    M2C_FIELD(actor, s32 *, 0x15C) = 0x200;
    actor->x15E = 0x4210;
    M2C_FIELD(actor, u8 **, 0x78) = D_80125178;
    floorY = func_80048E6C(&actor->flags);
    actor->pos.y = floorY;
    actor->fixed.y = floorY << 0x10;
    M2C_FIELD(actor, s16 *, 0x360) = 0xA;
    actor->forward = 0x80;
    M2C_FIELD(actor, s16 *, 0x6E) = 0;
    M2C_FIELD(actor, s16 *, 0xB0) = 0;
    M2C_FIELD(actor, s16 *, 0xB2) = 0;
    M2C_FIELD(actor, s32 *, 0x10) = 0;
    M2C_FIELD(actor, s16 *, 0x362) = 0;
    M2C_FIELD(actor, s16 *, 0x364) = 0;
    actor->x74 = 0;
    M2C_FIELD(actor, s32 *, 0x348) = 0;
    M2C_FIELD(actor, s32 *, 0x34C) = 0;
    actor->rise = 0;
    M2C_FIELD(actor, s16 *, 0x48) = 0;
    M2C_FIELD(actor, s32 *, 0x350) = 0;
    M2C_FIELD(actor, s32 *, 0x354) = 0x80;
    actor->step = 0;
    actor->padA[2] = 0;
}

void func_8010C5C4(UpdateActor *);
void func_8010CDB0(UpdateActor *, s32);
void func_8010CD90(UpdateActor *, s32);
u8 func_8010CF7C(FlyingActor *actor, u32 *height);
void func_8010CC40(UpdateActor *, u32);
void func_8010CCC8(UpdateActor *);
void func_8010CF08(UpdateActor *, u32);

RODATA_FILE(07);
/* Frame routine of the flying form: the shared wander, back away, take off and circle routine of the
 * flyer header, with this object's own seven helpers. */
void func_8010C698(UpdateActor *actor) {
    updateWanderingFlyer(actor, func_8010C5C4, func_8010CDB0, func_8010CD90,
                         func_8010CF7C, func_8010CC40, func_8010CCC8,
                         func_8010CF08);
}

s32 func_8010CDD8(UpdateActor *);

/* Frame routine of the talking form: turns to the player when examined, shows message 0x2A, releases. */
void func_8010CAD8(UpdateActor *actor) {
    updateTalkingActor(actor, func_8010C5C4, func_8010CDD8, 0x2A);
}

/* Sets the turn per frame at 0x362 (with 0 tilt on the other two axes). With no contact bits: random,
 * -0x20 to 0x1C. With them: bit 0x1000 (floor) gives +0x10; bit 0x2000 (head) negates the value (old or
 * just set). The wall bits 0x100 to 0x800 are not looked at: the value stays. */
void func_8010CC40(UpdateActor *actor, u32 contactBits) {
    u8 *bytes = (u8 *)actor;
    s32 contact = contactBits;
    u8 *state = bytes + 0x348;
    s32 rate = M2C_FIELD(bytes, u16 *, 0x362);

    if (contact == 0) {
        rate = (((rand() * *(u16 *)0x1F800002) & 0xF) - 8) * 4;
    } else {
        contact >>= 0xC;
        if (contact & 1) {
            rate = 0x10;
        }
        if (contact & 2) {
            rate = -(s16)rate;
        }
    }
    M2C_FIELD(state, s16 *, 0x18) = 0;
    M2C_FIELD(state, s16 *, 0x1A) = rate;
    M2C_FIELD(state, s16 *, 0x1C) = 0;
}

u32 Obj_distance(struct PL_WORK2 *, UpdateActor *);

/* Picks the mode by the distance to the player: under 400 mode 4; under 600 mode 3 (animation 2, parts 1
 * and 2 hidden); farther, back to mode 1 if in neither 1 nor 2. */
void func_8010CCC8(UpdateActor *actor) {
    u32 dist = Obj_distance(&Player_work, actor);

    if (dist < 0x258) {
        if (dist < 0x190) {
            if (actor->routine != 4) {
                actor->routine = 4;
            }
        } else if (actor->routine != 3) {
            actor->routine = 3;
            Obj_anim_set(actor, 2, 0);
            func_8010CDB0(actor, 0);
            func_8010CD90(actor, 1);
        }
    } else if ((u32)(actor->routine - 1) >= 2) {
        actor->routine = 1;
        Obj_anim_set(actor, 1, 0);
        func_8010CDB0(actor, 0);
        func_8010CD90(actor, 1);
    }
}

/* Shows (flag nonzero) or hides model part 3: writes its shown byte at 0x107. */
void func_8010CD90(UpdateActor *actor, s32 shown) {
    s8 hidden;

    if (shown & 0xFF) {
        *(s8 *)((u8 *)actor + 0x107) = 0;
        return;
    }
    hidden = -1;
    *(s8 *)((u8 *)actor + 0x107) = hidden;
}

/* Shows (flag nonzero) or hides model parts 1 and 2: writes their shown bytes at 0xFF and 0x103. */
void func_8010CDB0(UpdateActor *actor, s32 shown) {
    if (shown & 0xFF) {
        M2C_FIELD(actor, s8 *, 0xFF) = 0;
        M2C_FIELD(actor, s8 *, 0x103) = 0;
    } else {
        M2C_FIELD(actor, s8 *, 0xFF) = -1;
        M2C_FIELD(actor, s8 *, 0x103) = -1;
    }
}

extern NpcActor *Player_examine_obj;
extern s32 Camera_pitch;
extern ActorFixed D_8012BA10;

/* If the player has examined this actor: sets its turn rate to 1/8 of the gap to the player, holds the
 * player (clears flag 2, sets bit 0x40 of 0xBD), starts a camera shot of the head and returns 1. */
s32 func_8010CDD8(UpdateActor *base) {
    NpcActor *actor = (NpcActor *)base;
    NpcPlayer *player = (NpcPlayer *)&Player_work;

    if (Player_examine_obj == actor) {
        actor->targetAngle = NPC_ABS(Vec_turn_step(&actor->pos, &player->pos, actor->rot.y, 0x800)) >> 3;
        player->flags &= ~2;
        player->xBD |= 0x40;
        player->x184 = 0;
        D_8012BA10.x = actor->head.x;
        D_8012BA10.y = actor->head.y - 0x20;
        D_8012BA10.z = actor->head.z;
        Camera_shot_start(&D_8012BA10, 0x100, Vec_heading(&player->pos, &actor->pos) + 0x800, Camera_pitch);
        return 1;
    }
    return 0;
}

extern void (*D_80117104[])(void);
extern void (*D_80117140[])(void);
extern void (*D_80117460[])(void);
extern void (*D_8011734C[])(void);
extern void (*D_801170E0[])(void);
extern void (*D_801171D8[])(void);

/* ST03 ovl0, second high-duplicate cluster (119 functions).
 * 7 functions in this range use jump tables and MUST stay INCLUDE_ASM: a C
 * file's .rodata can only be a TAIL of the rodata section, so C-ifying a switch
 * here would shift every jump table after it.
 *
 * The tail-call wrappers below are the single most duplicated shape in the game:
 * the Shot_free one appears 6x in ST03 and 60x across all level files.
 * `void f(void)` and `void f(WORK *p) { callee(p); }` are byte-indistinguishable
 * here ($a0 is already in place), so the parameter is not recoverable from the
 * bytes; the void form is used for consistency.
 *
 * Mirror lives at src/ST03B/... (identical code chunk). Keep in sync.
 */
void Shot_free(void);
void Effect_free(void);

/* Merged from the three handlers in this cluster. NOTE: the 0x38 identifier
 * block is declared 8 bytes, not 0x10 -- only its OFFSET matters for codegen
 * (it is just passed as a pointer), and 0x10 would overlap unk46 at 0x46. */
typedef struct ENEMY_WORK {
    u8      pad0[0x8];
    u8      routine;             /* 0x008 */
    u8      pad9[0xB - 0x9];
    u8      step;                /* 0x00B */
    s8      timer;               /* 0x00C frame counter */
    u8      padD[0x38 - 0xD];
    u8      name[0x8];           /* 0x038 identifier block (passed by address) */
    u8      pad40[0x46 - 0x40];
    s16     unk46;               /* 0x046 */
    u8      pad48[0x54 - 0x48];
    s16     speed;               /* 0x054 clamped to 0x400 */
    s16     angle;               /* 0x056 facing (12-bit) */
    u8      pad58[0x66 - 0x58];
    s16     targetAngle;         /* 0x066 */
} ENEMY_WORK;

extern s32  rand(void);
extern void Obj_anim_step_pose(ENEMY_WORK *);
extern void Obj_model_build_rot(ENEMY_WORK *);
extern s32  func_80048C60(void *);
extern s32  Sce_flag_test(s32);

/* A third genus in this cluster: the boss/enemy work struct. Kept separate from
 * ENEMY_WORK above because its `step` is at 0x9 (not 0xB) and its targetAngle is
 * at 0x34A (not 0x66) -- merging would silently move fields. */
typedef struct BOSS_WORK {
    u8      pad0[0x8];
    u8      routine;             /* 0x008 top-level state */
    u8      step;                /* 0x009 sub-state */
    u8      phase;               /* 0x00A intro/spawn phase counter */
    u8      padB[0x14 - 0xB];
    s16     pos[4];              /* 0x014 position (passed by address) */
    u8      pad1C[0x46 - 0x1C];
    s16     pitch;               /* 0x046 */
    u8      pad48[0x56 - 0x48];
    s16     angle;               /* 0x056 facing (12-bit) */
    u8      pad58[0x66 - 0x58];
    s16     targetPitch;         /* 0x066 */
    u8      pad68[0xAC - 0x68];
    u8      flags;               /* 0x0AC */
    u8      padAD[0x348 - 0xAD];
    u16     timer;               /* 0x348 frame counter (u16: andi+sltiu) */
    s16     targetAngle;         /* 0x34A */
    s16     wobble;              /* 0x34C odd 1..0x7F */
} BOSS_WORK;

extern void *func_80049C24(void);
extern void  Map_hit_life_get(BOSS_WORK *);
extern void  Map_break_hit(void *, s32);
extern void  Sound_call2(s32, s16 *);

/* Counts the frames on which the flyer touched a wall (the count is not cleared between them). On the
   61st it aims about half a turn round and changes to routine 8, which turns there. */
void func_8010CF08(UpdateActor * actor, u32 contact) {
    ENEMY_WORK * work = (ENEMY_WORK *)actor;
    s32 blocked = (s32)contact;
    if (blocked) {
        work->timer++;
        if (work->timer >= 0x3D) {
            work->timer = 0;
            /* The three summands must stay FLAT and left-to-right with the
             * constant in the middle -- parenthesising the rand term attaches
             * the addiu to the angle register instead. See LESSONS. */
            work->targetAngle = (work->angle + 0x7D0 + (rand() & 0x3F)) & 0xFFF;
            work->routine = 8;
        }
    }
}

void Actor_free(void *actor);
s32 func_80048DAC(s16 *position);

/* One frame of motion: moves by the forward and vertical speeds. Outside the map grid the actor is freed
 * and 1 is returned; else the map test runs, its contact bits go to the argument and 0 is returned. */
u8 func_8010CF7C(FlyingActor *actor, u32 *contact) {
    Obj_move_by_heading(actor, actor->speedX, actor->speedY, 0);
    if (func_80048DAC(&actor->x)) {
        Actor_free(actor);
        return 1;
    }
    *contact = func_8004B414(actor);
    return 0;
}

/* No caller or table entry was found. Adds 4 to the vertical speed (down) and tips the actor forward by
 * 0x20 up to a quarter turn, then steps the pose and rebuilds the model. It does not move it. */
void func_8010CFEC(ENEMY_WORK *actor) {
    actor->unk46 += 4;
    actor->speed += 0x20;
    if (actor->speed > 0x400) {
        actor->speed = 0x400;
    }
    Obj_anim_step_pose(actor);
    Obj_model_build_rot(actor);
}

/* Save the pose (position, fixed point, rotation), then run the routine at offset 8. */
typedef struct { s16 x, y, z, pad; } ActorVec16;
typedef struct { s32 x, y, z, pad; } ActorVec32;
extern void (*D_80125170[])();

/* Saves the last pose and runs the routine for mode byte 8 (the take-off, then the climb away).
 * No caller or table entry of this function was found. */
void func_8010D050(u8 *actor) {
    *(ActorVec16 *)(actor + 0x2C) = *(ActorVec16 *)(actor + 0x14);
    *(ActorVec32 *)(actor + 0x34) = *(ActorVec32 *)(actor + 0x1C);
    *(ActorVec16 *)(actor + 0x5C) = *(ActorVec16 *)(actor + 0x54);
    D_80125170[actor[8]](actor);
}

void Obj_anim_set();

typedef struct { s16 x, y, z, pad; } Vec16_8010C560;
typedef struct { s32 x, y, z, pad; } Vec32_8010C560;

typedef struct {
    u8 pad0[8];
    u8 routine;
    u8 pad9[0xB];
    Vec16_8010C560 pos;
    Vec32_8010C560 fixed;
    u8 pad2C[0x1A];
    s16 speedY;
    u8 pad48[0x2C];
    u8 airborne;
} Actor_8010C560;

/* Take-off for good: runs the setup, starts animation 3 at a random step, shows parts 1 and 2 and hides
 * part 3, lifts the actor 0x50, gives it an upward speed, plays sound 0x109 and goes to the next mode. */
void func_8010D0EC(void *arg) {
    Actor_8010C560 *actor = arg;

    ((void (*)(void *))func_8010C5C4)(actor);
    ((void (*)(void *, s32, s32))Obj_anim_set)(actor, 3, ((s32 (*)(void))rand)() & 3);
    ((void (*)(void *, s32))func_8010CDB0)(actor, 1);
    ((void (*)(void *, s32))func_8010CD90)(actor, 0);
    actor->speedY = -0x10;
    actor->airborne = 1;
    actor->pos.y -= 0x50;
    actor->fixed.y = actor->pos.y << 16;
    actor->routine++;
    ((void (*)(s32, void *))Sound_call2)(0x109, &actor->pos);
}

/* Climbs away: the upward speed grows by 0x10 each frame, and the actor is freed once it is more than
 * 2000 above the floor. The comparison is unsigned, so a y of 0 or more may also pass it. */
void func_8010D180(FlyingActor *actor) {
    u32 limit = (s16)func_80048E6C((u8 *)actor) - 2000;

    if (actor->y < limit) {
        Actor_free(actor);
    }
    actor->speedY -= 0x10;
    if (!func_8010CF7C(actor, &limit)) {
        Obj_anim_step(actor);
    }
}

extern void (*D_80125184[])(AnimActor *);

/* Saves last frame's placement, runs the routine picked by the variant (byte 3), then
 * queues the shadow and steps the animation. The first call only sets byte 9. */
void Actor14_main(AnimActor *actor) {
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    D_80125184[actor->type](actor);
    if (actor->flags & 2) {
        Shadow_queue_obj((UpdateActor *)actor, 0x30, 0x200, 0);
    }
    if (actor->step != 0) {
        Obj_anim_step((UpdateActor *)actor);
    } else {
        actor->step++;
    }
}


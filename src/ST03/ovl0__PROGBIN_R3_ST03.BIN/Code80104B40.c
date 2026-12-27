#include "common.h"
#include "auto_draft.h"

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
void func_80104B40(ENTITY_WORK *work) {
    if (work->routine != 0xFF) {
        work->funcs->act(work);
    }
}

s32 Sce_flag_on();
s32 Cd_xa_control();
s32 Sce_skip_check();
s32 Sce_camera_move();
s32 Sce_cue_update();
s32 Camera_reset();
s32 Draw_scale_1();
s32 func_80042238();
s32 func_80042314();
s32 func_80053AA4();
s32 func_80104AD4();
s32 func_80104A74();
extern u8 Player_work[];

typedef struct { u8 pad0[6]; u8 flags; } Door_80104B80;

typedef struct {
    u8 active, pad1[3];
    u8 step, pad5[0x1F];
    Door_80104B80 *door;
    u8 pad28[0xA4 - 0x28];
    u8 *script;
} Scene_80104B80;

/* Scene 0x60. Waits until the player can be taken over, sets the scene up and
   runs the cue, the player's script and the camera until the shot byte of the
   cue is 0xFF. A skip instead closes the text, stops the voice, resets the
   camera and clears bit 0 of byte 6 of the slot 0 actor. Both ways end by
   releasing the player and setting flag 0x45. */
void Scene60_main(void *arg) {
    extern s8 Camera_mode;
    extern s8 D_800C1B91;
    Scene_80104B80 *scene = arg;

    switch (scene->step) {
    case 0:
        if (((s32 (*)(void *))func_80042238)(Player_work) != 0) {
            ((void (*)(void *))func_80104AD4)(scene);
            scene->step++;
        }
        break;
    case 1:
        if (*scene->script == 0xFF) {
            scene->step++;
        }
        if (((s32 (*)(void))Sce_skip_check)() != 0) {
            scene->step = 10;
        }
    case 2:
        ((void (*)(void *))func_80104B40)(scene);
        ((void (*)(void *))func_80104A74)(Player_work);
        ((void (*)(void))Sce_camera_move)();
        ((void (*)(void))Sce_cue_update)();
        if (scene->step == 2) {
            scene->step = 11;
        }
        break;
    case 10:
        ((void (*)(s32))func_80053AA4)(0);
        ((void (*)(s32, s32, s32))Cd_xa_control)(0, 1, 0);
        ((void (*)(void))Draw_scale_1)();
        Camera_mode = 1;
        ((void (*)(void))Camera_reset)();
        scene->door->flags &= ~1;
        scene->step++;
        break;
    case 11:
        ((void (*)(void *))func_80042314)(Player_work);
        D_800C1B91 = 1;
        scene->active = 0;
        ((void (*)(s32))Sce_flag_on)(0x45);
        break;
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_80104CFC(void) {
}

extern u8 *Scene_actors;
extern u8 *D_800C4C70;
s32 MojiTaskExec2();
extern u8 Moji_flag[8];
extern u8 Scene_work[];
s32 Sce_cue_next();
s32 Vec_turn_step();

#define TURN_80104D04(target) (((s32 (*)(void *, void *, s16, s16))Vec_turn_step)(actor + 0x14, (target) + 0x14, *(s16 *)(actor + 0x56), 0x800))

/* The player's part in scene 0x61, stepped by player byte 0xD: put the player at a fixed place, turn
 * them to one scene actor and later to another, and start messages 0xB3 and 0xB8 when the cue reaches
 * its parts 1 and 6. Moves to the next cue once the message window has closed. */
void func_80104D04(void *arg) {
    u8 *actor = arg;
    u8 *scene = (u8 *)&Scene_work;

    switch (*(s8 *)(actor + 0xD)) {
    case 0:
        *(s16 *)(actor + 0x438) = 0x16F7;
        *(s16 *)(actor + 0x43A) = -1;
        *(s16 *)(actor + 0x43C) = 0x4E9A;
        *(s16 *)(actor + 0x440) = 0;
        *(s16 *)(actor + 0x442) = 0xC1C;
        *(s16 *)(actor + 0x444) = 0;
        actor[0x448] = 0x30;
        *(s32 *)(actor + 0x184) = 0;
        *(s32 *)(actor + 0x428) = *(s16 *)(actor + 0x438) << 16;
        *(s32 *)(actor + 0x42C) = *(s16 *)(actor + 0x43A) << 16;
        *(s32 *)(actor + 0x430) = *(s16 *)(actor + 0x43C) << 16;
        actor[0xD]++;
        break;
    case 1:
        *(s16 *)(actor + 0x442) = (*(u16 *)(actor + 0x442) + TURN_80104D04(*(u8 **)&D_800C4C70)) & 0xFFF;
        actor[0xD]++;
    case 2:
        if (scene[9] == 1) {
            ((void (*)(s32, s32))MojiTaskExec2)(0, 0xB3);
            actor[0xD]++;
        }
        break;
    case 4:
        if (scene[9] == 5) {
            *(s16 *)(actor + 0x442) = (*(u16 *)(actor + 0x442) + TURN_80104D04(*(u8 **)&Scene_actors)) & 0xFFF;
            actor[0xD]++;
        }
        break;
    case 5:
        if (scene[9] == 6) {
            ((void (*)(s32, s32))MojiTaskExec2)(0, 0xB8);
            actor[0xD]++;
        }
        break;
    case 3:
    case 6:
        if (!(*(s32 *)&Moji_flag & 0x8000000)) {
            actor[0xD]++;
            ((void (*)(void))Sce_cue_next)();
        }
        break;
    }
}
#undef TURN_80104D04

M2C_UNK Vec_fixed_to_short(void *, void *);
extern s32 (*D_80116860[])();

/* Runs the scene's script for the player, picked by the player's byte 0xC,
   then rounds the scripted place and the position into their s16 copies. */
void func_80104EBC(void *player) {
    D_80116860[M2C_FIELD(player, s8 *, 0xC)]();
    Vec_fixed_to_short(player + 0x428, player + 0x438);
    Vec_fixed_to_short(player + 0x1C, player + 0x14);
}

M2C_UNK Sce_camera_start(M2C_UNK, M2C_UNK, M2C_UNK);
void *Sce_actor_spawn(u8 *);
extern s8 Player_mode;
extern s8 Player_action;
extern s32 D_800B51BC;
extern u8 *Sce_camera_script;
extern u8 D_80116794[];
extern u8 D_801167E8[];
extern u8 D_80116810[];

/* First frame of scene 0x61: takes the camera, sets the camera script and the cue list, spawns the
 * two scene actors (clearing bit 0x20 of byte 6 of the first) and puts the player in scripted mode
 * with the scene's own player routine and step reset to 0. */
void func_80104F1C(u8 *actor) {
    u8 *obj;

    Sce_camera_start(0, 0, 0);
    Sce_camera_script = D_80116794;
    *(u8 **)(actor + 0xA4) = D_80116810;
    obj = Sce_actor_spawn(D_801167E8);
    obj[6] &= 0xDF;
    Sce_actor_spawn(D_801167E8 + 0x14);
    Player_mode = 3;
    Player_action = 0;
    D_800B51BC = 0;
}

/* Calls the routine of the scene's current cue with the scene work, unless the shot number is 0xFF (the
   end of the cue list). The names `routine` and `funcs->act` stand for scene +8 (shot) and the cue's
   routine at +4. */
void func_80104FB4(ENTITY_WORK *work) {
    if (work->routine != 0xFF) {
        work->funcs->act(work);
    }
}

RODATA_WORDS(D_80100174, "0x00000000");

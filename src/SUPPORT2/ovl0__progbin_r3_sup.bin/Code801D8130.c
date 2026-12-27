#include "common.h"
#include "auto_draft.h"

/* Clears the work area at 0x801EF000 and the 0xA0 bytes at Support_menu_work. */
void func_801D8130(void) {
    void func_800177CC();
    extern u8 Support_menu_work;

    func_800177CC(0x801EF000, 0x801EFFFC);
    func_800177CC(&Support_menu_work, &Support_menu_work + 0xA0);
}

extern s32 (*D_801DC174[])();
extern u8 Support_menu_work;
extern s16 D_801DC210;

/* Machine translation. Byte-exact, not yet read or named by a person. */
s16 func_801D816C(void) {
    D_801DC174[Support_menu_work]();
    return D_801DC210;
}

extern u8 D_801DC209;
extern s8 Game_stage_no;
extern s8 D_801DC138[];
extern s32 D_801DC214;
extern s32 D_801DC218;
extern s32 D_801DC21C;
extern s32 D_801DC224;
extern s32 D_801DC228;
extern s32 D_801DC22C;
extern u8 D_801EE008;
extern u8 D_801EE808;
void Sound_call();
void Sound_effect_off_all();
void func_801DBC5C();

/* First menu step: sets up the camera-like values at 0x801DC214 and the data at 0x801EE000 once, then waits for Sound_fade_bits to clear before advancing with a sound. */
void func_801D81B0(void)
{
    extern s32 D_801EE000;
    extern s32 D_801EE004;
    extern s32 D_801EE800;
    extern s32 D_801EE804;
    extern u8 Sound_fade_bits;

    u8 *step = &D_801DC209;

    switch (*step) {
    case 0:
    default:
        (*step)++;
        D_801EE000 = 0x112003;
        D_801DC224 = 0x180;
        D_801DC22C = 0x80;
        D_801DC214 = 0x40;
        D_801DC218 = -0x96;
        D_801DC228 = 0;
        D_801DC21C = 0;
        *(s32 *)&D_801EE008 = 0;
        D_801EE004 = 0x30000;
        *(s32 *)&D_801EE808 = 0;
        D_801EE800 = 0x52003;
        D_801EE804 = 0x30000;
        func_801DBC5C(D_801DC138[Game_stage_no]);
        Sound_effect_off_all();
        break;
    case 1:
        if (Sound_fade_bits == 0) {
            *step = 0;
            Support_menu_work++;
            Sound_call(0x2B, 1, 0);
        }
        break;
    }
}

/* Menu step: unless flag 0x24 picks entry 5 at once, show the text once and take
   the next state from the table D_801DC190 while Moji_flag is not negative. */
void func_801D82DC(void)
{
    extern s32 D_801DC190[];
    extern s32 Moji_flag;
    s32 Sce_flag_test(M2C_UNK);
    M2C_UNK Sce_flag_off(s32);
    M2C_UNK MojiTaskExec(M2C_UNK, M2C_UNK, M2C_UNK);
    u8 *step = &D_801DC209;

    if (*step == 0) {
        if (Sce_flag_test(0x24) != 0) {
            *(s32 *)&Support_menu_work = 5;
            Sce_flag_off(0x24);
            goto done;
        }
        (*step)++;
        MojiTaskExec(0, 0x801E4000, 1);
    }
    if (Moji_flag >= 0) {
        *(s32 *)&Support_menu_work = D_801DC190[Moji_flag & 0xFF];
    }
done:
    func_801D8490();
}

/*
 * Steps the text loading: starts a text task, waits for Moji_flag to stay
 * non-negative, then sets D_801DC210; func_801D8490 runs every time.
 */
void func_801D8390(void) {
    M2C_UNK MojiTaskExec(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK func_801D8490();
    extern s32 Moji_flag;
    u8 *step = &D_801DC209;
    u8 state = *step;

    switch (state) {
    case 0:
        MojiTaskExec(0, 0x801E4000, 0x1C);
        (*step)++;
        break;
    case 1:
        if (Moji_flag >= 0) {
            *step = state + 1;
        }
        break;
    case 2:
        D_801DC210 = 1;
        break;
    }
    func_801D8490();
}

M2C_UNK func_801D8490();
extern u8 D_801DC2A8;
extern s32 Moji_flag;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801D8448(void) {
    if (Moji_flag >= 0) {
        D_801DC210 = (s16) (s8) D_801DC2A8;
    }
    func_801D8490();
}

typedef struct { u32 addr : 24; u32 len : 8; } A3Tag;
void func_801D8524(void);
void func_801D8564(void);
void func_801D8594(void);
void func_801D86C4(void);

/* Draws the menu's four layers, then links the packet list at Draw_buf_now+0x80 into the ordering table of the current buffer. */
M2C_UNK func_801D8490()
{
    extern u8 *Draw_buf_now;
    extern u32 D_800A4D40[][0x1000];
    s32 length;

    func_801D8594();
    func_801D86C4();
    func_801D8524();
    func_801D8564();
    length = 0x1000; /* entries in one ordering table */
    ((A3Tag *)D_800A4D40[*(u8 *)0x1F800000])->addr = ((A3Tag *)(Draw_buf_now + 0x80))->addr;
    ((A3Tag *)(Draw_buf_now + 0x80))->addr = (u32)&D_800A4D40[*(u8 *)0x1F800000][length - 1];
}

M2C_UNK Map_fixed_model_draw(M2C_UNK *, s32, s32, s32);
extern M2C_UNK D_801DC214;
extern s32 D_801DC224;
extern s32 D_801DC228;
extern s32 D_801DC22C;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801D8524(void) {
    Map_fixed_model_draw(&D_801DC214, D_801DC224, D_801DC228, D_801DC22C);
}

M2C_UNK func_80028F90(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801D8564(void) {
    func_80028F90(0x801EE000);
    func_80028F90(0x801EE800);
}

extern s32 (*D_801DC19C[])();
extern u8 D_801EE008;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801D8594(void) {
    D_801DC19C[D_801EE008](0x801EE000);
}

typedef struct { s16 x, y, z, w; } Short4_801D85D4;
typedef struct { s32 x, y, z, w; } Fixed4_801D85D4;
typedef struct {
    u8 pad00[8];
    u8 state;                  /* 0x08 */
    u8 pad09[0x14 - 9];
    Short4_801D85D4 pos;       /* 0x14: whole part of the position */
    Fixed4_801D85D4 fine;      /* 0x1C: position in 1/65536 */
    Short4_801D85D4 last;      /* 0x2C */
    Fixed4_801D85D4 lastFine;  /* 0x34 */
    u8 pad44[0x54 - 0x44];
    s16 x54, x56, x58;         /* 0x54 */
    u8 pad5A[0x158 - 0x5A];
    s32 x158, x15C;            /* 0x158: drawing words */
} Object_801D85D4;

/* Put the object at (-0x30, -0x48, 0x22), give it the turn -0x150 at 0x56 and
   its drawing words, start its model and go to the next state. */
void func_801D85D4(Object_801D85D4 *object)
{
    void Obj_model_set();
    void Obj_anim_set();

    object->pos.x = object->last.x = -0x30;
    object->pos.y = object->last.y = -0x48;
    object->pos.z = object->last.z = 0x22;
    object->x58 = 0;
    object->x54 = 0;
    object->x56 = -0x150;
    object->fine.x = object->lastFine.x = object->pos.x << 16;
    object->fine.y = object->lastFine.y = object->pos.y << 16;
    object->fine.z = object->lastFine.z = object->pos.z << 16;
    Obj_model_set(object, 0);
    object->x158 = 0x2000200;
    object->x15C = 0x42100200;
    Obj_anim_set(object, 1, 0);
    object->state++;
}

#include "stage_actor_update.h"
/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801D869C(UpdateActor *arg0) {
    Obj_anim_step(arg0);
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_801D86BC(void) {
}

extern s32 (*D_801DC1A8[])();
extern u8 D_801EE808;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801D86C4(void) {
    D_801DC1A8[D_801EE808](0x801ee800);
}

/* Puts the object at (0x40, 0, 0x60), starts its model and clears D_801DC29C. */
void func_801D8704(u8 *obj) {
    void Obj_model_set();
    void Obj_anim_set();
    extern s16 D_801DC29C;

    *(s16 *)(obj + 0x2C) = *(s16 *)(obj + 0x14) = 0x40;
    *(s16 *)(obj + 0x2E) = *(s16 *)(obj + 0x16) = 0;
    *(s16 *)(obj + 0x18) = *(s16 *)(obj + 0x30) = 0x60;
    *(s16 *)(obj + 0x56) = 0;
    *(s16 *)(obj + 0x58) = 0;
    *(s16 *)(obj + 0x54) = 0;
    *(s32 *)(obj + 0x1C) = *(s32 *)(obj + 0x34) = *(s16 *)(obj + 0x14) << 16;
    *(s32 *)(obj + 0x20) = *(s32 *)(obj + 0x38) = *(s16 *)(obj + 0x16) << 16;
    *(s32 *)(obj + 0x24) = *(s32 *)(obj + 0x3C) = *(s16 *)(obj + 0x18) << 16;
    Obj_model_set(obj, 0);
    *(u32 *)(obj + 0x158) = 0x2000200;
    *(u32 *)(obj + 0x15C) = 0x42100200;
    Obj_anim_set(obj, 0, 0);
    obj[8]++;
    D_801DC29C = 0;
}

extern s16 D_801DC29C;
void Obj_anim_set();
void Obj_anim_step();

/* Releases the pending item in D_801DC29C if there is one, else runs the idle routine. */
void func_801D87CC(s32 first)
{
    s16 *pending = &D_801DC29C;

    if (*pending != 0) {
        Obj_anim_set(first, *pending, 0);
        *pending = 0;
    } else {
        Obj_anim_step(first);
    }
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_801D881C(void) {
}

#include "stage_support_menu.h"

M2C_UNK MojiTaskExec(M2C_UNK, M2C_UNK, M2C_UNK);

/* The top menu of the support program, one step for each call. 0 and 1 move
   the camera in over 16 frames, 2 opens the text and 3 waits for a choice.
   4 to 7 run the chosen part: 4 func_801D8DC0, 5 func_801D8E84, 6
   func_801DB1E0, 7 func_801DB5B8, which is passed over in area 0x13, room
   0xB. 9 and 10 move the camera back and 11 leaves. */
void func_801D8824(void) {
    extern void func_801D8B68(void);
    extern void func_801D8DC0();
    extern void func_801D8E84(void);
    extern void func_801DB1E0();
    extern void func_801DB5B8(void);
    extern s8 Game_stage_no;
    extern u8 D_801DC209;
    extern s16 D_801EE814, D_801EE816, D_801EE818;

    switch (SUPPORT_MENU.step[1]) {
    case 0:
        SUPPORT_MENU.from_eye = SUPPORT_MENU.eye;
        SUPPORT_MENU.from_x = SUPPORT_MENU.view_x;
        SUPPORT_MENU.from_y = SUPPORT_MENU.view_y;
        SUPPORT_MENU.from_z = SUPPORT_MENU.view_z;
        SUPPORT_MENU.to_eye.x = D_801EE814;
        SUPPORT_MENU.to_eye.y = D_801EE816 - 0x76;
        SUPPORT_MENU.to_eye.z = D_801EE818;
        SUPPORT_MENU.to_x = 0x100;
        SUPPORT_MENU.to_y = SUPPORT_MENU.view_y;
        SUPPORT_MENU.to_z = SUPPORT_MENU.view_z;
        SUPPORT_MENU.timer = 0x10;
        SUPPORT_MENU.step[1]++;
        break;
    case 2:
        MojiTaskExec(0, 0x801E4000, 5);
        SUPPORT_MENU.x94 = 8;
        SUPPORT_MENU.step[1]++;
        break;
    case 3:
        if (Moji_flag >= 0) {
            SUPPORT_MENU.step[1] = Moji_flag + 4;
        }
        break;
    case 4:
        func_801D8DC0();
        break;
    case 5:
        func_801D8E84();
        break;
    case 6:
        func_801DB1E0();
        break;
    case 7:
        if (*(u16 *)&Game_stage_no == 0xB13) {
            SUPPORT_CELL(u8, step[1]) += 2;
        } else {
            func_801DB5B8();
        }
        break;
    case 8:
    default:
        SUPPORT_CELL(u8, step[1])++;
        break;
    case 9:
        SUPPORT_MENU.from_eye = SUPPORT_MENU.eye;
        SUPPORT_MENU.from_x = SUPPORT_MENU.view_x;
        SUPPORT_MENU.from_y = SUPPORT_MENU.view_y;
        SUPPORT_MENU.from_z = SUPPORT_MENU.view_z;
        SUPPORT_MENU.to_eye.x = 0x40;
        SUPPORT_MENU.to_eye.y = -0x96;
        SUPPORT_MENU.to_eye.z = 0;
        SUPPORT_MENU.to_x = 0x180;
        SUPPORT_MENU.to_y = 0;
        SUPPORT_MENU.to_z = 0x80;
        SUPPORT_MENU.timer = 0x10;
        SUPPORT_MENU.step[1]++;
        break;
    case 1:
    case 10:
        if (--SUPPORT_CELL(s16, timer) == 0) {
            SUPPORT_MENU.step[1]++;
        }
        func_801D8B68();
        break;
    case 11:
        *(s32 *)&Support_menu_work = 1;
        break;
    }
    if (D_801DC210 >= 0) {
        func_801D8490();
    }
}

extern s16 D_801DC212;
extern s32 D_801DC214;
extern s32 D_801DC218;
extern s32 D_801DC21C;
extern s32 D_801DC230;
extern s32 D_801DC234;
extern s32 D_801DC238;
extern s32 D_801DC240;
extern s32 D_801DC244;
extern s32 D_801DC248;
extern s32 D_801DC24C;
extern s32 D_801DC250;
extern s32 D_801DC254;
extern s32 D_801DC25C;
extern s32 D_801DC260;
extern s32 D_801DC264;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801D8B68(void) {
    s32 temp_a0;

    temp_a0 = 0x10 - D_801DC212;
    D_801DC214 = (s32) ((D_801DC230 * D_801DC212) + (D_801DC24C * temp_a0)) >> 4;
    D_801DC218 = (s32) ((D_801DC234 * D_801DC212) + (D_801DC250 * temp_a0)) >> 4;
    D_801DC21C = (s32) ((D_801DC238 * D_801DC212) + (D_801DC254 * temp_a0)) >> 4;
    D_801DC224 = (s32) ((D_801DC240 * D_801DC212) + (D_801DC25C * temp_a0)) >> 4;
    D_801DC228 = (s32) ((D_801DC244 * D_801DC212) + (D_801DC260 * temp_a0)) >> 4;
    D_801DC22C = (s32) ((D_801DC248 * D_801DC212) + (D_801DC264 * temp_a0)) >> 4;
}

typedef struct { s32 x, y, z, w; } Vec_801D8CC8;
typedef struct { s32 x, y, z, a, b, c, pad, d, e, f; } Work_801D8CC8;
typedef struct { s16 v[6]; } Row_801D8CC8;

/* Reset the working view from the saved one and load the six values of row
   `index` of the table D_801DC1B4, with a count of 16 at D_801DC212. */
void func_801D8CC8(s32 index)
{
    extern Row_801D8CC8 D_801DC1B4[];
    extern s16 D_801DC212;

    *(Vec_801D8CC8 *)&D_801DC230 = *(Vec_801D8CC8 *)&D_801DC214;
    do {
    } while (0);
    ((Work_801D8CC8 *)&D_801DC240)->x = D_801DC224;
    ((Work_801D8CC8 *)&D_801DC240)->y = D_801DC228;
    ((Work_801D8CC8 *)&D_801DC240)->z = D_801DC22C;
    ((Work_801D8CC8 *)&D_801DC240)->a = D_801DC1B4[index].v[0];
    ((Work_801D8CC8 *)&D_801DC240)->b = D_801DC1B4[index].v[1];
    ((Work_801D8CC8 *)&D_801DC240)->c = D_801DC1B4[index].v[2];
    ((Work_801D8CC8 *)&D_801DC240)->d = D_801DC1B4[index].v[3];
    ((Work_801D8CC8 *)&D_801DC240)->e = D_801DC1B4[index].v[4];
    D_801DC212 = 0x10;
    ((Work_801D8CC8 *)&D_801DC240)->f = D_801DC1B4[index].v[5];
}

/*
 * Steps the text loading: starts text 0xA, waits for Moji_flag to stay
 * non-negative, takes one more step, then sets the menu steps to 0x203.
 */
void func_801D8DC0(void) {
    M2C_UNK MojiTaskExec(M2C_UNK, M2C_UNK, M2C_UNK);
    extern u8 D_801DC20A;
    u8 *step = &D_801DC20A;
    u8 state = *step;

    switch (state) {
    case 0:
        MojiTaskExec(0, 0x801E4000, 0xA);
        D_801DC29C = 8;
        (*step)++;
        break;
    case 1:
        if (Moji_flag < 0) {
            break;
        }
    case 2:
        *step = state + 1;
        break;
    case 3:
        *(s32 *)&Support_menu_work = 0x203;
        break;
    }
}

M2C_UNK MojiTaskExec(M2C_UNK, M2C_UNK, M2C_UNK);
void func_801D8F68(void);
void func_801DAB58(void);
extern u8 D_801DC20A;

/* Runs the step at D_801DC20A: opens messages 0xF and 0x10, waits for the
   player's answer, then runs the screen that answer picked (step 2 or 3) or
   leaves by setting the state word at Support_menu_work (step 4). */
void func_801D8E84(void) {
    switch (D_801DC20A) {
    case 0:
        MojiTaskExec(0, 0x801E4000, 0xF);
        MojiTaskExec(1, 0x801E4000, 0x10);
        D_801DC29C = 8;
        D_801DC20A += 1;
        break;
    case 1:
        if (Moji_flag >= 0) {
            D_801DC20A = Moji_flag + 2;
        }
        break;
    case 2:
        func_801D8F68();
        break;
    case 3:
        func_801DAB58();
        break;
    case 4:
        *(s32 *)&Support_menu_work = 0x203;
        break;
    }
}

/* Runs the item panel in which one item is picked, one step for each call:
   0 and 1 move the camera in over 16 frames and turn the figure at 0x801EE800,
   2 and 3 slide the panel in and open its text, 4 waits for the disc and for
   a choice, 5 and 6 wait for the text to end, 7 and 8 move the camera back,
   and 9 sets the first two step counters and clears the other two. */
void func_801D8F68(void) {
    extern s32 Cd_read_sync2();
    extern void func_801D9388();
    extern void func_801D952C();
    extern s16 D_801EE814, D_801EE816, D_801EE818;
    u8 *object = (u8 *)0x801EE800;

    switch (SUPPORT_MENU.step[3]) {
    case 0:
        SUPPORT_MENU.from_eye = SUPPORT_MENU.eye;
        SUPPORT_MENU.from_x = SUPPORT_MENU.view_x;
        SUPPORT_MENU.from_y = SUPPORT_MENU.view_y;
        SUPPORT_MENU.from_z = SUPPORT_MENU.view_z;
        SUPPORT_MENU.to_eye.x = D_801EE814 - 0x40;
        SUPPORT_MENU.to_eye.y = D_801EE816 - 0x76;
        SUPPORT_MENU.to_eye.z = D_801EE818;
        SUPPORT_MENU.to_x = 0xE0;
        SUPPORT_MENU.to_y = SUPPORT_MENU.view_y;
        SUPPORT_MENU.to_z = SUPPORT_MENU.view_z;
        SUPPORT_MENU.timer = 0x10;
        SUPPORT_MENU.step[3]++;
        break;
    case 1:
        if (--SUPPORT_CELL(s16, timer) == 0) {
            SUPPORT_MENU.step[3]++;
        }
        func_801D8B68();
        *(s16 *)(object + 0x56) += 0x24;
        break;
    case 2:
        SUPPORT_MENU.panel_x = -0xD0;
        SUPPORT_MENU.panel_y = 8;
        SUPPORT_MENU.scale.x = 0;
        SUPPORT_MENU.scale.y = 0x1000;
        SUPPORT_MENU.scale.z = 0;
        SUPPORT_MENU.model_scale.x = 0x100;
        SUPPORT_MENU.model_scale.y = 0x100;
        SUPPORT_MENU.model_scale.z = 0x100;
        SUPPORT_MENU.turn_x = SUPPORT_MENU.turn_y = SUPPORT_MENU.turn_z = 0;
        func_801D9388();
        SUPPORT_MENU.timer = 0x10;
        SUPPORT_MENU.step[3]++;
        break;
    case 3:
        SUPPORT_CELL(s32, scale.x) += 0x100;
        SUPPORT_MENU.scale.z += 0x100;
        SUPPORT_MENU.panel_x += 0xD;
        if (SUPPORT_MENU.panel_x >= 0) {
            SUPPORT_MENU.step[3]++;
            MojiTaskExec(0, 0x801E4000, 0x64);
            SUPPORT_MENU.x94 = 8;
            SUPPORT_MENU.choice = 0;
        }
        func_801D9504();
        break;
    case 4:
        if (Cd_read_sync2() == 0) {
            switch (SUPPORT_MENU.choice) {
            case 0:
            default:
                func_801D952C();
                break;
            case 1:
                SUPPORT_MENU.step[3] = 6;
                break;
            case 2:
                SUPPORT_MENU.step[3] = 7;
                break;
            }
        }
        func_801D9504();
        break;
    case 6:
        func_801D9504();
        if (Moji_flag < 0) {
            break;
        }
    case 5:
        SUPPORT_CELL(u8, step[3])++;
        break;
    case 7:
        SUPPORT_MENU.from_eye = SUPPORT_MENU.eye;
        SUPPORT_MENU.from_x = SUPPORT_MENU.view_x;
        SUPPORT_MENU.from_y = SUPPORT_MENU.view_y;
        SUPPORT_MENU.from_z = SUPPORT_MENU.view_z;
        SUPPORT_MENU.to_eye.x = D_801EE814;
        SUPPORT_MENU.to_eye.y = D_801EE816 - 0x76;
        SUPPORT_MENU.to_eye.z = D_801EE818;
        SUPPORT_MENU.to_x = 0x100;
        SUPPORT_MENU.to_y = SUPPORT_MENU.view_y;
        SUPPORT_MENU.to_z = SUPPORT_MENU.view_z;
        SUPPORT_MENU.timer = 0x10;
        SUPPORT_MENU.step[3]++;
        break;
    case 8:
        if (--SUPPORT_CELL(s16, timer) == 0) {
            SUPPORT_MENU.step[3]++;
        }
        func_801D8B68();
        *(s16 *)(object + 0x56) -= 0x24;
        break;
    case 9:
        *(s32 *)&Support_menu_work = 0x503;
        break;
    }
}

#include "stage_a3_menu.h"
extern u32 D_801DC268;
s32 Sce_flag_test(M2C_UNK);

/* Sets up the 40 parts of the menu at 0x801EF000: place and model from the table at D_801DBF48, an eighth of full size, plain grey. Parts 13 to 25 stand for the 13 items of Support_weapon_tbl and get model 5 while the item's flag is not set. */
void func_801D9388(void)
{
    extern void Obj_model_set_menu();
    extern struct { s16 x, y, z; u16 model; } D_801DBF48[];
    extern u16 Support_weapon_tbl[];
    extern u16 D_801DC0A4[];
    extern s16 D_801DC29A;
    extern s8 D_800B5322;
    A3MenuObj *objects = (A3MenuObj *)0x801EF000;
    A3MenuObj *object;
    s32 model;
    s32 i;

    for (i = 0; i < 40; i++) {
        object = &objects[i];
        object->kind = 7;
        object->b1 = 0xE0;
        object->b2 = 0x11;
        model = D_801DBF48[i].model;
        object->model = model;
        if (i >= 13 && i < 26) {
            if (Sce_flag_test(Support_weapon_tbl[i - 13] + 0x4C0)) {
                model = D_801DBF48[i].model;
                object->model = model;
            } else {
                object->model = 5;
            }
        } else {
            model = D_801DBF48[i].model;
            object->model = model;
        }
        *(s32 *)&object->count = 0;
        object->pos = *(A3Pos *)&D_801DBF48[i];
        object->color = 0x808080;
        object->matrix[0] = 0x200;
        object->matrix[1] = 0;
        object->matrix[2] = 0x200;
        object->matrix[3] = 0;
        object->matrix[4] = 0x200;
        Obj_model_set_menu(object, &object->model);
        object->count++;
    }
    D_801DC212 = 0;
    D_801DC29A = 0;
    D_801DC268 = D_801DC0A4[D_800B5322];
}

void func_801D9C74(void);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801D9504(void) {
    func_801D9C74();
}

/* Action 7, after action 6 has come to rest: does nothing, so the actor stays here until the damage
   routine throws it again or removes it. The only action in which hits take life. */
void func_801D9524(void) {
}

typedef struct { s16 value; } Cell_801D952C;
#define MENU_801D952C(type, offset) (*(type *)(&Support_menu_work + (offset)))
#include "stage_pad_801d9794.h"
/*
 * Item list input while no slide runs: left and right step through the items,
 * sliding the panel; one button backs out, another equips the item.
 */
void func_801D952C(void) {
    extern void func_80053AA4();
    extern void Pl_equip_file_load();
    extern void Weapon_ammo_refill();
    extern void Obj_work_flag_change();
    s32 Sce_flag_test();
    extern Pad_801D9794 Pad_held;
    extern u8 D_801DC088[];
    extern u16 Support_weapon_tbl[];
    extern u32 D_801DC268;
    extern u8 Player_weapon_right_no;
    extern u8 D_800B5322[];
    extern u8 D_800B55FF;
    extern s8 Player_weapon_mode;

    if (MENU_801D952C(s16, 0x0A) == 0) {
        if (Pad_held.held & 0x10) {
            MENU_801D952C(s16, 0x92) = -1;
        }
        if (Pad_held.held & 0x40) {
            MENU_801D952C(s16, 0x92) = 1;
        }
        D_801DC268 += MENU_801D952C(s16, 0x92);
        if ((s32)D_801DC268 >= 0xD) {
            D_801DC268 = 0;
        }
        if ((s32)D_801DC268 < 0) {
            D_801DC268 = 0xC;
        }
        if (!Sce_flag_test(Support_weapon_tbl[D_801DC268] + 0x4C0)) {
            MENU_801D952C(s16, 0x0A) = MENU_801D952C(s16, 0x92) * 16;
            return;
        }
        if (MENU_801D952C(s16, 0x92) != 0) {
            MENU_801D952C(s16, 0x0A) = MENU_801D952C(s16, 0x92) * 16;
            MENU_801D952C(s16, 0x92) = 0;
            func_80053AA4(0);
            MojiTaskExec(0, 0x801E4000, D_801DC088[D_801DC268 * 2]);
            MENU_801D952C(s16, 0x88) = MENU_801D952C(s16, 0x8A) = MENU_801D952C(s16, 0x8C) = 0;
        }
        if (Pad_held.pressed & 0x1000) {
            MENU_801D952C(s16, 0x90) = 2;
            func_80053AA4(0);
        }
        if (Pad_held.pressed & 0x4008) {
            func_80053AA4(0);
            MojiTaskExec(0, 0x801E4000, 0x65);
            Sound_call(0x88, 0, 0);
            MENU_801D952C(s16, 0x94) = 8;
            ((Cell_801D952C *)&MENU_801D952C(s16, 0x90))->value = 1;
            D_800B5322[0] = Support_weapon_tbl[D_801DC268];
            Weapon_ammo_refill();
            if (Player_weapon_mode > 0) {
                Obj_work_flag_change(8, 0x80);
                Player_weapon_right_no = D_800B5322[0];
                if ((s8)Player_weapon_right_no > 0) {
                    D_800B55FF = 1;
                } else {
                    D_800B55FF = 0;
                }
                Pl_equip_file_load();
            }
        }
    }
}

#define MENU_801D9794(type, offset) (*(type *)(&Support_menu_work + (offset)))
/*
 * Item list input while no slide runs: left and right step through the items,
 * sliding the panel; one button opens the line menu, another goes on.
 */
void func_801D9794(void) {
    extern void func_80053AA4();
    extern void func_8005C224(s32);
    void func_8005C24C();
    s32 Sce_flag_test();
    extern u8 D_800B56A4[];
    extern u16 D_8008D8EC[];
    extern Pad_801D9794 Pad_held;
    extern u16 Support_weapon_tbl[];
    extern u32 D_801DC268;

    if (MENU_801D9794(s16, 0x0A) == 0) {
        if (Pad_held.held & 0x10) {
            MENU_801D9794(s16, 0x92) = -1;
        }
        if (Pad_held.held & 0x40) {
            MENU_801D9794(s16, 0x92) = 1;
        }
        MENU_801D9794(s32, 0x60) += MENU_801D9794(s16, 0x92);
        if (MENU_801D9794(s32, 0x60) >= 0xD) {
            MENU_801D9794(s32, 0x60) = 0;
        }
        if (MENU_801D9794(s32, 0x60) < 0) {
            MENU_801D9794(s32, 0x60) = 0xC;
        }
        if (!Sce_flag_test(Support_weapon_tbl[D_801DC268] + 0x4C0)) {
            MENU_801D9794(s16, 0x0A) = MENU_801D9794(s16, 0x92) * 16;
            return;
        }
        if (MENU_801D9794(s16, 0x92) != 0) {
            MENU_801D9794(s16, 0x0A) = MENU_801D9794(s16, 0x92) * 16;
            MENU_801D9794(s16, 0x92) = 0;
            func_80053AA4(0);
            func_8005C24C(MENU_801D9794(s32, 0x60));
            MojiTaskExec(0, 0x801E4000, 0x83);
            MENU_801D9794(s16, 0x88) = MENU_801D9794(s16, 0x8A) = MENU_801D9794(s16, 0x8C) = 0;
        }
        if (Pad_held.pressed & 0x1000) {
            MENU_801D9794(s16, 0x90) = 2;
            MENU_801D9794(u8, 3)++;
            func_80053AA4(0);
            func_80053AA4(1);
        }
        if (Pad_held.pressed & 0x4008) {
            func_80053AA4(0);
            func_8005C224(((u16 (*)[20])D_8008D8EC)[D_801DC268][D_800B56A4[Support_weapon_tbl[D_801DC268] * 8]] * 10);
            MojiTaskExec(0, 0x801E4000, 0x99);
            MENU_801D9794(s16, 0x94) = 8;
            MENU_801D9794(s16, 0x90) = 1;
        }
    }
}
#undef MENU_801D9794

/* The step byte and the chosen line as members of their own. The compiler then
   holds their address in a register, as the original does. */
typedef struct {
    u8 value;
} StepCell_801D99CC;
typedef struct {
    s16 value;
} LineCell_801D99CC;
#define LINE (((LineCell_801D99CC *)&D_801DC29E)->value)

/* Handles the pad while one of the item's five lines is being chosen. Buttons
   0x10 and 0x40 move the chosen line up and down, and a move shows that line's
   price and text. Button 0x1000 goes back (choice 2). Buttons 0x4008 pick the
   line once its text is ready: the answer is choice 1 when the money is short
   and choice 3, with the price kept, when it is enough. */
void func_801D99CC(void) {
    extern void func_80053AA4();
    extern s32 func_8004327C(s32);
    extern void func_8005C224(s32);
    extern u16 D_8008D8EC[];
    extern u8 D_800B56A4[];
    extern u16 Pad_pressed[];
    extern u16 Support_weapon_tbl[];
    extern u8 D_801DC20B;
    extern s16 D_801DC29E;
    extern u8 D_801DC1E4[];
    extern u8 D_801DC1F4[];
    s32 redraw = 0;
    s32 offset;
    s32 price;
    s32 message;

    if (SUPPORT_MENU.x9C != 0) {
        redraw = 1;
    } else {
        if (*(u16 *)Pad_pressed & 0x10) {
            SUPPORT_MENU.line--;
            redraw = 1;
        }
        if (*(u16 *)Pad_pressed & 0x40) {
            SUPPORT_MENU.line++;
            redraw = 1;
        }
        if (SUPPORT_MENU.line < 0) {
            SUPPORT_MENU.line = 4;
        }
        if (SUPPORT_MENU.line >= 5) {
            SUPPORT_MENU.line = 0;
        }
    }
    /* Byte offset of the price: five lines for each item, four levels of two
       bytes for each line. */
    offset = D_800B56A4[Support_weapon_tbl[SUPPORT_MENU.item] * 8 + LINE];
    offset <<= 1;
    offset += (LINE + SUPPORT_MENU.item * 5) << 3;
    price = *(u16 *)((u8 *)D_8008D8EC + offset) * 10;
    if (redraw) {
        func_80053AA4(0);
        switch (LINE) {
        case 0:
        default:
            message = 0x99;
            break;
        case 1:
            message = D_801DC1E4[SUPPORT_MENU.item];
            break;
        case 2:
            message = 0x9C;
            break;
        case 3:
            message = 0x9D;
            break;
        case 4:
            message = D_801DC1F4[SUPPORT_MENU.item];
            break;
        }
        func_8005C224(price);
        MojiTaskExec(0, 0x801E4000, message);
    }
    if (Pad_pressed[0] & 0x1000) {
        SUPPORT_MENU.choice = 2;
        ((StepCell_801D99CC *)&D_801DC20B)->value++;
        func_80053AA4(0);
    }
    if ((Moji_flag & 0x20000) && (Pad_pressed[0] & 0x4008)) {
        func_80053AA4(0);
        if (func_8004327C(-price) != 0) {
            MojiTaskExec(0, 0x801E4000, 0x85);
            SUPPORT_MENU.choice = 1;
        } else {
            SUPPORT_MENU.price = price;
            MojiTaskExec(0, 0x801E4000, 0x86);
            SUPPORT_MENU.choice = 3;
        }
        SUPPORT_MENU.x94 = 8;
    }
}
#undef LINE

/* One textured rectangle of the GPU, as the drawing list holds it. */
typedef struct {
    u32 tag;
    u32 color;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} Quad_801D9C74;

/* The first word of a GPU packet: the packet drawn after it, and its length. */
typedef struct {
    u32 next : 24;
    u32 length : 8;
} Link_801D9C74;

/* The frame counter in the scratchpad. */
typedef struct {
    u16 x0;
    u16 frame;
} Clock_801D9C74;

/* One drawn part of the panel, 40 of them from 0x801EF000: 0 to 12 and 13 to
   25 are the two halves of the item list, 26 to 38 the items' models. */
typedef struct {
    s8 flags;
    u8 pad01[0x13];
    s32 x14;
    s32 matrix[8];
    s16 x, y, z, pad;
    s32 color;
    u8 pad44[0xC];
} Part_801D9C74;

/* A colour word: the GPU command byte and one shade for red, green, blue. */
#define GREY_801D9C74(code, shade) ((code) | ((shade) << 16) | ((shade) << 8) | (shade))

/* Links a rectangle at a place relative to the panel into a drawing list. */
/* Takes the next free packet of the frame. */
#define NEW_QUAD_801D9C74() \
    quad = (*(Quad_801D9C74 **)0x1F800070)++; \
    quad->tag = 0x09000000
#define PANEL_QUAD_801D9C74(list, code_color, left, right, top, bottom, \
                            u_left, u_right, v_top, v_bottom, palette) \
    quad->color = (code_color); \
    quad->x0 = quad->x2 = SUPPORT_CELL(s16, panel_x) + (left); \
    quad->x1 = quad->x3 = SUPPORT_CELL(s16, panel_x) + (right); \
    { \
        s32 down = (top); \
        quad->y0 = quad->y1 = SUPPORT_MENU.panel_y + down; \
    } \
    { \
        s32 down = (bottom); \
        quad->y2 = quad->y3 = SUPPORT_MENU.panel_y + down; \
    } \
    quad->u0 = quad->u2 = (u_left); \
    quad->u1 = quad->u3 = (u_right); \
    quad->v0 = quad->v1 = (v_top); \
    quad->v2 = quad->v3 = (v_bottom); \
    quad->clut = (palette); \
    quad->tpage = 0xC; \
    ((Link_801D9C74 *)quad)->next = ((Link_801D9C74 *)(list))->next; \
    ((Link_801D9C74 *)(list))->next = (u32)quad

/* Sets a matrix, reached here as whole words, to an eighth of full size. */
#define SMALL_MATRIX_801D9C74(m) \
    (m)[0] = 0x200; \
    (m)[1] = 0; \
    (m)[2] = 0x200; \
    (m)[3] = 0; \
    (m)[4] = 0x200

/* Moves and draws the item panel. In order: counts the scroll timer down (or
   up, when negative) to 0, with a sound at the end; while a line is being
   picked (steps 5 to 9 of func_801DAB58), the marker beside it; for an item
   the player owns, its five values and its label, dimmed while scrolling;
   the value the picked line would have one level higher; three pieces of the
   panel's frame; the turning model of the item on show; the list of 13 items,
   which wraps around; all 40 parts at the panel's scale; and a dark backdrop
   in another drawing list. */
void func_801D9C74(void) {
    extern s32 Sce_flag_test();
    extern void Sound_call();
    extern void func_801DA7DC();
    extern void Model_draw();
    extern void RotMatrix();
    extern void RotMatrixY();
    extern void ScaleMatrix();
    extern u8 D_8008D7E8[][5][4];
    extern u8 *Draw_buf_now;
    extern s8 D_800B56A4[][8];
    extern s16 Sin64_tbl[][2];
    extern u16 Support_weapon_tbl[];
    extern u8 D_801DC158[][2];
    Part_801D9C74 *parts = (Part_801D9C74 *)0x801EF000;
    s32 item = SUPPORT_MENU.item;
    Quad_801D9C74 *quad;
    s32 i;
    s32 row;
    Part_801D9C74 *part;
    s32 *matrix;

    if (SUPPORT_MENU.timer != 0) {
        if (SUPPORT_MENU.timer > 0) {
            SUPPORT_MENU.timer--;
        } else {
            SUPPORT_MENU.timer++;
        }
        if (SUPPORT_MENU.timer == 0) {
            Sound_call(0x87, 0, 0);
        }
    }
    if (SUPPORT_MENU.step[2] == 3 && SUPPORT_MENU.step[3] >= 5 && SUPPORT_MENU.step[3] < 10) {
        NEW_QUAD_801D9C74();
        i = Sin64_tbl[((Clock_801D9C74 *)0x1F800000)->frame & 0xF][0] >> 5;
        PANEL_QUAD_801D9C74(Draw_buf_now + 0x78, GREY_801D9C74(0x2E000000, i), 0x11, 0x31,
                            SUPPORT_MENU.line * 12 + 0x60, SUPPORT_MENU.line * 12 + 0x68,
                            0, 8, 0xF8, 0xFF, 0x3D09);
    }
    if (Sce_flag_test(Support_weapon_tbl[SUPPORT_MENU.item] + 0x4C0)) {
        func_801DA7DC(D_8008D7E8[item][0][D_800B56A4[Support_weapon_tbl[item]][0]], 0, 0);
        func_801DA7DC(D_8008D7E8[item][1][D_800B56A4[Support_weapon_tbl[item]][1]], 12, 0);
        func_801DA7DC(D_8008D7E8[item][2][D_800B56A4[Support_weapon_tbl[item]][2]], 24, 0);
        func_801DA7DC(D_8008D7E8[item][3][D_800B56A4[Support_weapon_tbl[item]][3]], 36, 0);
        func_801DA7DC(D_8008D7E8[item][4][D_800B56A4[Support_weapon_tbl[item]][4]], 48, 0);
        NEW_QUAD_801D9C74();
        i = (SUPPORT_MENU.timer < 0 ? SUPPORT_MENU.timer + 16 : 16 - SUPPORT_MENU.timer) * 8;
        PANEL_QUAD_801D9C74(Draw_buf_now + 0x78, GREY_801D9C74(0x2C000000, i), 0x1A, 0x62, 0x51, 0x58,
                            D_801DC158[SUPPORT_MENU.item][0], D_801DC158[SUPPORT_MENU.item][0] + 0x48,
                            D_801DC158[SUPPORT_MENU.item][1], D_801DC158[SUPPORT_MENU.item][1] + 7, 0x3D08);
    }
    if (SUPPORT_MENU.step[2] == 3 && SUPPORT_MENU.step[3] >= 5 && SUPPORT_MENU.step[3] < 8) {
        u8 level = ((u8 *)D_800B56A4)[Support_weapon_tbl[item] * 8 + SUPPORT_MENU.line];

        /* The entry after this level's in D_8008D7E8[item][line]. */
        i = ((u8 *)D_8008D7E8)[SUPPORT_MENU.line * 4 + item * 20 + level + 1];
        if (i != 0) {
            func_801DA7DC(i, SUPPORT_MENU.line * 12, 1);
        }
    }
    NEW_QUAD_801D9C74();
    PANEL_QUAD_801D9C74(Draw_buf_now + 0x78, 0x2C808080, 0, 0x80, 0, 0x5D, 0, 0x80, 0, 0x5D, 0x3D09);
    NEW_QUAD_801D9C74();
    PANEL_QUAD_801D9C74(Draw_buf_now + 0x78, 0x2C808080, 0x80, 0xC8, 0x18, 0x50, 0x80, 0xC8, 0x18, 0x50, 0x3D09);
    NEW_QUAD_801D9C74();
    PANEL_QUAD_801D9C74(Draw_buf_now + 0x78, 0x2C808080, 8, 0x3A, 0x5D, 0x9C, 8, 0x3A, 0x5D, 0x9C, 0x3D09);

    for (i = 0; i < 13; i++) {
        part = &parts[i];
        if (i == item && SUPPORT_CELL(s16, panel_x) >= 0) {
            if (Sce_flag_test(Support_weapon_tbl[SUPPORT_MENU.item] + 0x4C0)) {
                if (SUPPORT_CELL(s16, timer) != 0) {
                    s32 light;

                    if (SUPPORT_CELL(s16, timer) > 0) {
                        light = SUPPORT_CELL(s16, timer);
                    } else {
                        light = -SUPPORT_CELL(s16, timer);
                    }
                    light = (16 - light) * 8;
                    part[26].color = (light << 16) | (light << 8) | light;
                } else {
                    part[26].color = 0x808080;
                }
                part[26].flags = 7;
                matrix = part[26].matrix;
                RotMatrix(&SUPPORT_MENU.turn_x, matrix);
                ScaleMatrix(matrix, &SUPPORT_MENU.model_scale);
                SUPPORT_MENU.turn_y += 0x30;
            }
        } else {
            part[26].flags = 0;
        }
    }
    for (i = 0; i < 13; i++) {
        part = &parts[i];
        row = i;
        if (i - item >= 7) {
            row = i - 13;
        }
        if (row - item < -6) {
            row = i + 13;
        }
        {
            s32 top = SUPPORT_CELL(s16, timer) * 2 - 0x97;

            part[0].y = part[13].y = top - (item - row) * 32;
        }
        SMALL_MATRIX_801D9C74(part->matrix);
        RotMatrixY(SUPPORT_CELL(s16, timer) << 8, part->matrix);
        SMALL_MATRIX_801D9C74(part[13].matrix);
        RotMatrixY(SUPPORT_CELL(s16, timer) << 8, part[13].matrix);
        if (i == item && SUPPORT_CELL(s16, timer) == 0) {
            part[13].color = 0x808080;
        } else {
            part[13].color = 0x4040;
        }
    }
    i = 0;
    part = parts;
    SMALL_MATRIX_801D9C74(part[39].matrix);
    for (; i < 40; i++, part++) {
        ScaleMatrix(part->matrix, &SUPPORT_MENU.scale);
        if (part->flags & 2) {
            Model_draw(&part->x14, part->flags);
        }
    }
    NEW_QUAD_801D9C74();
    PANEL_QUAD_801D9C74(*(u8 **)0x1F80003C + 0xA0, 0x2C010101, 0x10, 0x70, 0x10, 0x50, 0x88, 0x90, 0, 7, 0x3D09);
}
#undef NEW_QUAD_801D9C74
#undef GREY_801D9C74
#undef PANEL_QUAD_801D9C74
#undef SMALL_MATRIX_801D9C74

/* Takes the next free packet of the frame. */
#define NEW_QUAD_801DA7DC() \
    quad = (*(Quad_801D9C74 **)0x1F800070)++; \
    quad->tag = 0x09000000

/* Links an 8 high rectangle at a place relative to the panel into the panel's drawing list. */
#define BAR_QUAD_801DA7DC(left, right, top, u_left, u_right, v_top, v_bottom) \
    quad->color = 0x2C808080; \
    quad->x0 = quad->x2 = SUPPORT_CELL(s16, panel_x) + left; \
    quad->x1 = quad->x3 = SUPPORT_CELL(s16, panel_x) + right; \
    quad->y0 = quad->y1 = SUPPORT_MENU.panel_y + (top); \
    quad->y2 = quad->y3 = SUPPORT_MENU.panel_y + (top) + 8; \
    quad->u0 = quad->u2 = (u_left); \
    quad->u1 = quad->u3 = (u_right); \
    quad->v0 = quad->v1 = (v_top); \
    quad->v2 = quad->v3 = (v_bottom); \
    quad->clut = 0x3D09; \
    quad->tpage = 0xC; \
    ((Link_801D9C74 *)quad)->next = ((Link_801D9C74 *)(Draw_buf_now + 0x78))->next; \
    ((Link_801D9C74 *)(Draw_buf_now + 0x78))->next = (u32)quad

/* Draws one of the item's value bars: `width` long on line `y`, in the colours
   of texture row `row`, with an end cap. A width of 0xFF is a full bar, and the
   first row's gets its label too. The bar shrinks while the panel scrolls. */
void func_801DA7DC(s32 width, s32 y, s32 row)
{
    extern u8 *Draw_buf_now;
    Quad_801D9C74 *quad;

    if (width == 0xFF) {
        if (SUPPORT_MENU.timer == 0 && row == 0) {
            s32 top = y + 0x60;

            NEW_QUAD_801DA7DC();
            BAR_QUAD_801DA7DC(0x4E, 0x76, top, 0, 0x28, 0xE8, 0xF0);
        }
        width = 0x58;
    }
    width = width * (SUPPORT_MENU.timer < 0 ? SUPPORT_MENU.timer + 16 : 16 - SUPPORT_MENU.timer) / 16;
    if (width >= 4) {
        s32 right = width + 0x36;
        s32 top = y + 0x60;

        NEW_QUAD_801DA7DC();
        BAR_QUAD_801DA7DC(0x36, right - 2, top, 0x88, 0xB8, row * 8, row * 8 + 8);
        NEW_QUAD_801DA7DC();
        BAR_QUAD_801DA7DC(right - 2, right, top, 0xB8, 0xBA, row * 8, row * 8 + 8);
    }
}
#undef NEW_QUAD_801DA7DC
#undef BAR_QUAD_801DA7DC

/* Runs the item panel in which the shown item is improved, one step for each
   call. 0 to 3 and 10 to 12 open and close it as func_801D8F68 does. 4 waits
   for a choice on the first page, 5 for one of the item's lines, 6 shows
   that the money is short, 7 asks yes or no. 8 raises the level of the chosen
   line by one, takes the price and refills the equipped weapon, and 9 waits
   for the text to end. */
void func_801DAB58(void) {
    extern void func_8005C24C();
    extern void func_80053AA4();
    extern void func_80043294();
    extern void Weapon_ammo_refill();
    extern void Sound_call();
    extern void func_801D9388();
    extern void func_801D9794();
    extern void func_801D99CC();
    extern void func_801DB1C0(void);
    extern u8 D_800B56A4[];
    extern u16 Support_weapon_tbl[];
    extern s16 D_801EE814, D_801EE816, D_801EE818;
    u8 *object = (u8 *)0x801EE800;

    switch (SUPPORT_MENU.step[3]) {
    case 0:
        SUPPORT_MENU.from_eye = SUPPORT_MENU.eye;
        SUPPORT_MENU.from_x = SUPPORT_MENU.view_x;
        SUPPORT_MENU.from_y = SUPPORT_MENU.view_y;
        SUPPORT_MENU.from_z = SUPPORT_MENU.view_z;
        SUPPORT_MENU.to_eye.x = D_801EE814 - 0x40;
        SUPPORT_MENU.to_eye.y = D_801EE816 - 0x76;
        SUPPORT_MENU.to_eye.z = D_801EE818;
        SUPPORT_MENU.to_x = 0xE0;
        SUPPORT_MENU.to_y = SUPPORT_MENU.view_y;
        SUPPORT_MENU.to_z = SUPPORT_MENU.view_z;
        SUPPORT_MENU.timer = 0x10;
        SUPPORT_MENU.step[3]++;
        break;
    case 1:
        if (--SUPPORT_CELL(s16, timer) == 0) {
            SUPPORT_MENU.step[3]++;
        }
        func_801D8B68();
        *(s16 *)(object + 0x56) += 0x24;
        break;
    case 2:
        SUPPORT_MENU.panel_x = -0xD0;
        SUPPORT_MENU.panel_y = 8;
        SUPPORT_MENU.scale.x = 0;
        SUPPORT_MENU.scale.y = 0x1000;
        SUPPORT_MENU.scale.z = 0;
        SUPPORT_MENU.model_scale.x = 0x100;
        SUPPORT_MENU.model_scale.y = 0x100;
        SUPPORT_MENU.model_scale.z = 0x100;
        SUPPORT_MENU.turn_x = SUPPORT_MENU.turn_y = SUPPORT_MENU.turn_z = 0;
        func_801D9388();
        SUPPORT_MENU.timer = 0x10;
        SUPPORT_MENU.step[3]++;
        break;
    case 3:
        SUPPORT_CELL(s32, scale.x) += 0x100;
        SUPPORT_MENU.scale.z += 0x100;
        SUPPORT_MENU.panel_x += 0xD;
        if (SUPPORT_MENU.panel_x >= 0) {
            SUPPORT_MENU.step[3]++;
            func_8005C24C(SUPPORT_MENU.item);
            MojiTaskExec(0, 0x801E4000, 0x83);
            MojiTaskExec(1, 0x801E4000, 0x82);
            SUPPORT_MENU.x94 = 8;
            SUPPORT_MENU.choice = 0;
        }
        func_801D9504();
        break;
    case 4:
        MojiTaskExec(3, 0x801E4000, 2);
        func_801D9794();
        func_801DB1C0();
        switch (SUPPORT_CELL(s16, choice)) {
        case 0:
            break;
        case 1:
            MojiTaskExec(1, 0x801E4000, 0x84);
            SUPPORT_MENU.step[3] = 5;
            SUPPORT_CELL(s16, choice) = 0;
            SUPPORT_MENU.line = 0;
            SUPPORT_MENU.x9C = 1;
            break;
        case 2:
            SUPPORT_MENU.step[3] = 10;
            SUPPORT_CELL(s16, choice) = 0;
            break;
        }
        break;
    case 5:
        func_801D99CC();
        SUPPORT_MENU.x9C = 0;
        func_801DB1C0();
        switch (SUPPORT_MENU.choice) {
        case 0:
            break;
        case 1:
            SUPPORT_MENU.choice = 0;
            SUPPORT_MENU.step[3] = 6;
            func_80053AA4(1);
            break;
        case 2:
            func_8005C24C(SUPPORT_MENU.item);
            MojiTaskExec(0, 0x801E4000, 0x83);
            MojiTaskExec(1, 0x801E4000, 0x82);
            SUPPORT_MENU.x94 = 8;
            SUPPORT_MENU.choice = 0;
            SUPPORT_MENU.step[3] = 4;
            break;
        case 3:
            SUPPORT_MENU.choice = 0;
            SUPPORT_MENU.step[3] = 7;
            func_80053AA4(1);
            break;
        }
        break;
    case 7:
        func_801DB1C0();
        if (!(Moji_flag & 0x08000000)) {
            if ((Moji_flag & 0xFF) == 0) {
                SUPPORT_MENU.step[3] = 8;
            } else {
                MojiTaskExec(1, 0x801E4000, 0x84);
                SUPPORT_MENU.step[3] = 5;
                SUPPORT_MENU.x9C = 1;
            }
        }
        break;
    case 8:
        D_800B56A4[Support_weapon_tbl[SUPPORT_MENU.item] * 8 + SUPPORT_MENU.line]++;
        func_80043294(-SUPPORT_MENU.price, 0, 0);
        func_801DB1C0();
        Weapon_ammo_refill();
        MojiTaskExec(0, 0x801E4000, 0x87);
        Sound_call(0x89, 0, 0);
        SUPPORT_MENU.step[3]++;
        break;
    case 6:
    case 9:
        func_801DB1C0();
        if (!(Moji_flag & 0x08000000)) {
            MojiTaskExec(1, 0x801E4000, 0x84);
            SUPPORT_MENU.step[3] = 5;
            SUPPORT_MENU.x9C = 1;
        }
        break;
    case 10:
        func_80053AA4(3);
        SUPPORT_MENU.from_eye = SUPPORT_MENU.eye;
        SUPPORT_MENU.from_x = SUPPORT_MENU.view_x;
        SUPPORT_MENU.from_y = SUPPORT_MENU.view_y;
        SUPPORT_MENU.from_z = SUPPORT_MENU.view_z;
        SUPPORT_MENU.to_eye.x = D_801EE814;
        SUPPORT_MENU.to_eye.y = D_801EE816 - 0x76;
        SUPPORT_MENU.to_eye.z = D_801EE818;
        SUPPORT_MENU.to_x = 0x100;
        SUPPORT_MENU.to_y = SUPPORT_MENU.view_y;
        SUPPORT_MENU.to_z = SUPPORT_MENU.view_z;
        SUPPORT_MENU.timer = 0x10;
        SUPPORT_MENU.step[3]++;
        break;
    case 11:
        if (--SUPPORT_CELL(s16, timer) == 0) {
            SUPPORT_MENU.step[3]++;
        }
        func_801D8B68();
        *(s16 *)(object + 0x56) -= 0x24;
        break;
    case 12:
        *(s32 *)&Support_menu_work = 0x503;
        break;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801DB1C0(void) {
    func_801D9C74();
}

/* One menu screen by its step at D_801DC20A: show the text, take the choice from
   Moji_flag, run the chosen step, then go to menu state 0x203. */
void func_801DB1E0(void)
{
    extern s32 Moji_flag;
    void func_801DB2AC(void);
    u8 *step = &D_801DC20A;

    switch (*step) {
    case 0:
        MojiTaskExec(0, 0x801E4000, 0x14);
        D_801DC29C = 8;
        (*step)++;
        break;
    case 1:
        if (Moji_flag >= 0) {
            *step = Moji_flag + 2;
        }
        break;
    case 2:
        func_801DB2AC();
        break;
    case 3:
        *(s32 *)&Support_menu_work = 0x203;
        break;
    }
}

M2C_UNK Screen_fade_start(M2C_UNK);
s8 func_801DB43C();
extern s16 Screen_fade_state;
extern u8 D_801DC20B;
extern u8 D_801DC2A9;
extern s8 D_801DC2AA;

/* Views a byte global as a one-member struct. The compiler then holds its
   address in a register, as the original does. */
typedef struct {
    u8 value;
} Step_801DB2AC;
typedef struct {
    s8 value;
} Timer_801DB2AC;
#define STEP (((Step_801DB2AC *)&D_801DC20B)->value)
#define TIMER (((Timer_801DB2AC *)&D_801DC2A9)->value)

/* Runs the step at D_801DC20B: calls Screen_fade_start(9), waits for Screen_fade_state
   to clear, counts 60 frames, keeps the result of func_801DB43C, then shows
   message 0x15 or 0x17 by that result, waits for it to close and leaves by
   setting the state word at Support_menu_work. */
void func_801DB2AC(void) {
    switch (D_801DC20B) {
    case 0:
        Screen_fade_start(9);
        STEP++;
        break;
    case 1:
        if (Screen_fade_state == 0) {
            D_801DC2A9 = 60;
            STEP++;
        }
        break;
    case 2:
        if (--TIMER == 0) {
            D_801DC20B += 1;
        }
        break;
    case 3:
        D_801DC2AA = func_801DB43C();
        Screen_fade_start(1);
        D_801DC20B += 1;
        break;
    case 4:
        if (Screen_fade_state == 0) {
            STEP++;
        }
        break;
    case 5:
        if (D_801DC2AA != 0) {
            MojiTaskExec(0, 0x801E4000, 0x15);
        } else {
            MojiTaskExec(0, 0x801E4000, 0x17);
        }
        D_801DC29C = 8;
        goto next_step;
    case 6:
        if (Moji_flag >= 0) {
        next_step:
            STEP++;
        }
        break;
    case 7:
        *(s32 *)&Support_menu_work = 0x203;
        break;
    }
}
#undef STEP
#undef TIMER

/*
 * Goes through the table of item combinations (up to three flags in the 0x500
 * group each): when all are set, clears them and sets the result flag.
 * Returns 1 if any combination was made.
 */
s8 func_801DB43C(void) {
    extern s32 D_801DBE90[][2];
    extern s32 D_801DBE94[][2];
    struct {
        u8 flag[4];
    } parts;
    s32 made = 0;
    s32 i;

    for (i = 0; *(s32 *)&parts = D_801DBE90[i][0], parts.flag[0] != 0xFF; i++) {
        if (parts.flag[2] == 0xFF) {
            if (parts.flag[1] == 0xFF) {
                if (Sce_flag_test(parts.flag[0] | 0x500)) {
                    goto clear_first;
                }
            } else if (Sce_flag_test(parts.flag[0] | 0x500) && Sce_flag_test(parts.flag[1] | 0x500)) {
                goto clear_second;
            }
        } else if (Sce_flag_test(parts.flag[0] | 0x500) && Sce_flag_test(parts.flag[1] | 0x500) &&
                   Sce_flag_test(parts.flag[2] | 0x500)) {
            Sce_flag_off(parts.flag[2] | 0x500);
        clear_second:
            Sce_flag_off(parts.flag[1] | 0x500);
        clear_first:
            Sce_flag_off(parts.flag[0] | 0x500);
            Sce_flag_on(D_801DBE94[i][0] + 0x2F4);
            made = 1;
        }
    }
    Sound_call(made ? 0x8A : 0x8B, 0, 0);
    return made;
}

M2C_UNK Sce_flag_off(s32);
M2C_UNK Sce_flag_on(s32);
s32 Sce_flag_test(M2C_UNK);
M2C_UNK Map_state_save();
M2C_UNK func_801DB800();
extern u8 Game_area_no;
extern u8 Game_exit_stage_no;
extern u8 Game_exit_area_no;
extern u32 D_801DC268;

/* Destination menu, run by the step at D_801DC20A. Hides the entry for the
   area the player is in, opens message 0x19 and waits for a choice. Entry 8
   leaves; any other entry sets the area (Game_stage_no) and the entry point in it
   (Game_area_no), copies both and calls func_801DB800. */
void func_801DB5B8(void) {
    u8 *step = &D_801DC20A;

    switch (*step) {
    case 0:
        Sce_flag_on(0x318);
        Sce_flag_on(0x319);
        Sce_flag_on(0x31A);
        Sce_flag_off(D_801DC138[Game_stage_no] + 0x318);
        MojiTaskExec(0, 0x801E4000, 0x19);
        D_801DC29C = 8;
        (*step)++;
        break;
    case 1:
        if (Moji_flag >= 0) {
            Sce_flag_on(D_801DC138[Game_stage_no] + 0x318);
            D_801DC268 = (u8)Moji_flag;
            if (D_801DC268 == 8) {
                *step = 3;
            } else {
                Map_state_save();
                (*step)++;
            }
        }
        break;
    case 2:
        switch (D_801DC268) {
        case 0:
            if (Sce_flag_test(0x55) != 0) {
                Game_stage_no = 0x1B;
            } else {
                Game_stage_no = 3;
            }
            Game_area_no = 1;
            break;
        case 1:
            Game_stage_no = 5;
            Game_area_no = 0;
            break;
        case 2:
            Game_stage_no = 6;
            Game_area_no = 0;
            break;
        case 3:
            Game_stage_no = 8;
            Game_area_no = 0;
            break;
        case 4:
            Game_stage_no = 0xC;
            Game_area_no = 0;
            break;
        case 5:
            Game_stage_no = 0x19;
            Game_area_no = 3;
            break;
        case 6:
            Game_stage_no = 0x19;
            Game_area_no = 2;
            break;
        case 7:
            Game_stage_no = 0x12;
            Game_area_no = 0;
            break;
        }
        Game_exit_stage_no = Game_stage_no;
        Game_exit_area_no = Game_area_no;
        func_801DB800();
        break;
    case 3:
        *(s32 *)&Support_menu_work = 0x203;
        break;
    }
}

void Sound_fade_request();
void Sound_fade_wait();
void Sound_seq_stop_all();
void Sound_area_music_leave();
void Sce_stage_load();
void Sce_area_enter();

/* Menu loading step: requests the files, then copies the two bytes at 0x800C1B60 across and reloads the screen. */
M2C_UNK func_801DB800()
{
    extern s32 Sound_flags;
    extern u8 Area_change_stage_no;
    extern u8 Area_change_area_no;
    u8 *step = &D_801DC20B;
    s8 *choice;

    switch (*step) {
    case 0:
        Screen_fade_start(0x17);
        Sound_fade_request(0x10);
        (*step)++;
        break;
    case 1:
        Sound_fade_wait();
        Sound_seq_stop_all();
        Sound_effect_off_all();
        choice = &Game_stage_no;
        Sound_flags |= 0x800;
        Area_change_stage_no = *(u8 *)choice;
        Area_change_area_no = Game_area_no;
        Sound_area_music_leave();
        Sce_stage_load();
        Sce_area_enter();
        func_801DBC5C(D_801DC138[*choice]);
        D_801DC210 = -1;
        break;
    }
}

M2C_UNK func_801DBBE0();
extern s16 D_801EE014;
extern s16 D_801EE018;

typedef struct {
    s32 x, y, z, w;
} Vector_801DB8F8;
/* These views make the compiler hold the address in a register, as the
   original does. */
typedef struct {
    u8 value;
} Step_801DB8F8;
typedef struct {
    s16 value;
} Timer_801DB8F8;

/* Runs the step at D_801DC209. Steps 0 and 9 save the current view and set the
   view to move to, 16 frames long; steps 1 and 10 count those frames and move
   the view (func_801D8B68). Steps 2 and 3 show message 0x8F and act on the
   answer, step 4 runs func_801DBBE0 and step 11 leaves. */
void func_801DB8F8(void) {
    switch (D_801DC209) {
    case 0:
        *(Vector_801DB8F8 *)&D_801DC230 = *(Vector_801DB8F8 *)&D_801DC214;
        D_801DC240 = D_801DC224;
        D_801DC244 = D_801DC228;
        D_801DC248 = D_801DC22C;
        D_801DC24C = D_801EE014;
        D_801DC250 = -0x96;
        D_801DC254 = D_801EE018;
        D_801DC25C = 0x100;
        D_801DC260 = -0x150;
        D_801DC264 = -0x20;
        D_801DC212 = 16;
        D_801DC209++;
        break;
    case 2:
        MojiTaskExec(0, 0x801E4000, 0x8F);
        ((Step_801DB8F8 *)&D_801DC209)->value++;
        break;
    case 3:
        if (Moji_flag >= 0) {
            switch (Moji_flag & 0xFF) {
            case 1:
                D_801DC209 = 4;
                break;
            case 3:
                D_801DC209 = 9;
                break;
            default:
                D_801DC209 = 2;
                break;
            }
        }
        break;
    case 4:
        func_801DBBE0();
        break;
    case 9:
        *(Vector_801DB8F8 *)&D_801DC230 = *(Vector_801DB8F8 *)&D_801DC214;
        D_801DC240 = D_801DC224;
        D_801DC244 = D_801DC228;
        D_801DC248 = D_801DC22C;
        D_801DC24C = 0x40;
        D_801DC250 = -0x96;
        D_801DC254 = 0;
        D_801DC25C = 0x180;
        D_801DC260 = 0;
        D_801DC264 = 0x80;
        D_801DC212 = 16;
        D_801DC209++;
        break;
    case 1:
    case 10:
        if (--((Timer_801DB8F8 *)&D_801DC212)->value == 0) {
            D_801DC209++;
        }
        func_801D8B68();
        break;
    case 11:
        *(s32 *)&Support_menu_work = 1;
        break;
    }
    func_801D8490();
}

/* Wait on func_800665FC(1), then end the text task and set the menu step at
   D_801DC209 to 2. */
M2C_UNK func_801DBBE0(void)
{
    s32 func_800665FC();
    void MojiTaskKill();
    u8 *step = &D_801DC20A;

    switch (*step) {
    case 0:
        *step += func_800665FC(1);
        break;
    case 1:
        MojiTaskKill();
        D_801DC209 = 2;
        *step = 0;
        break;
    }
}

#include "stage_spot_801dbc5c.h"
/* Places the player at spot `index` of D_801DC0E8 (areas 0xB13 and 0x61B use spot 9). */
void func_801DBC5C(index) s32 index; {
    extern Spot_801DBC5C D_801DC0E8[];
    extern u16 Player_pos[], Player_pos_y[], Player_pos_z[], D_800B51DC[], D_800B51DE[], D_800B51E0[];
    extern u16 D_800B5204[], Player_heading[], D_800B5208[], D_800B520C[], D_800B520E[], D_800B5210[];
    extern s32 Player_pos_fixed[], D_800B51D0[], D_800B51D4[], D_800B51E4[], D_800B51E8[], D_800B51EC[];
    extern u8 D_800B5224[], D_800B5225[], D_800B5226[], D_800B5227[];
    u16 value;

    if (*(u16 *)&Game_stage_no == 0xB13) {
        index = 9;
    }
    if (*(u16 *)&Game_stage_no == 0x61B) {
        index = 9;
    }
    value = D_801DC0E8[index].x;
    Player_pos[0] = D_800B51DC[0] = value;
    Player_pos_fixed[0] = D_800B51E4[0] = value << 16;
    value = D_801DC0E8[index].y;
    Player_pos_y[0] = D_800B51DE[0] = value;
    D_800B51D0[0] = D_800B51E8[0] = value << 16;
    value = D_801DC0E8[index].z;
    D_800B5204[0] = D_800B520C[0] = 0;
    Player_pos_z[0] = D_800B51E0[0] = value;
    D_800B51D4[0] = D_800B51EC[0] = value << 16;
    value = D_801DC0E8[index].angle;
    D_800B5208[0] = D_800B5210[0] = 0;
    D_800B5224[0] = D_800B5225[0] = 0;
    D_800B5226[0] = D_800B5227[0] = 0;
    Player_heading[0] = D_800B520E[0] = value;
}

void Pl_equip_file_load();
void Weapon_ammo_refill();

/* Menu step that shows a message, waits for it to finish, sets the two bytes at 0x800B5320/22 to 0xB and moves on; draws the menu every frame. */
void func_801DBD78(void)
{
    extern u8 Player_weapon_right_no;
    extern u8 D_800B5321;
    extern u8 D_800B5322;
    extern u8 D_800B5323;
    extern u8 Player_weapon_mode;
    extern u8 D_800B55FF;
    u8 *step = &D_801DC209;

    u8 state = *step;

    switch (state) {
    case 0:
        MojiTaskExec(0, 0x801E4000, 0x1E);
        (*step)++;
        break;
    case 1:
        if (Moji_flag < 0) {
            break;
        }
    case 2:
        *step = state + 1;
        break;
    case 3:
        func_801DBC5C(8);
        D_800B5322 = 0xB;
        Player_weapon_right_no = 0xB;
        D_800B5323 = 1;
        D_800B5321 = 1;
        Player_weapon_mode = 1;
        D_800B55FF = 1;
        Pl_equip_file_load();
        Weapon_ammo_refill();
        *(s32 *)&Support_menu_work = 2;
        break;
    }
    func_801D8490();
}


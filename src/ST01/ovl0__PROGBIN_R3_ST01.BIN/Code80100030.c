#include "common.h"
#include "auto_draft.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_80101094[])(u8 *);

extern u8 D_80100C88[];
extern u8 D_80100CC8[];
extern u8 D_80100CCC[];
extern u8 D_80100CD0[];
extern u8 D_80100CD4[];
extern u8 D_80100D58[];

/* Points the scene system's scratchpad slots at this stage's tables. */
void func_80100030(void) {
    *(u8 **)0x1F800058 = D_80100C88;
    *(u8 **)0x1F80005C = D_80100CC8;
    *(u8 **)0x1F800060 = D_80100CCC;
    *(u8 **)0x1F800064 = D_80100CD0;
    *(u8 **)0x1F800068 = D_80100CD4;
    *(u8 **)0x1F80006C = D_80100D58;
}

#include "stage_screen_setup.h"

extern s8 Game_area_no;
extern s8 Area_change_pos_from_list;
extern s32 D_80100D5C[];
extern void *D_80100D88[];
extern void *D_80100DA4[];
extern StageScreenEntry D_80100DA8[];
extern StageScreenPart D_80100E20[];
extern s32 D_80100EF8[];
extern StageTexRect Map_area_grids[];
void Bg_init(s32);
void Obj_list_create(void *, s32);
void Area_look_load(void *, void *);
void func_8005DC10(s32);

void func_80100098(void) {
    s8 *room = &Game_area_no;
    s32 i;
    void *tex;
    StageTexRect *rect;

    Bg_init(D_80100D5C[*room]);
    i = *room;
    tex = D_80100D88[i];
    STAGE_TEX_SLOT->w = Map_area_grids[i].w;
    STAGE_TEX_SLOT->h = Map_area_grids[i].h;
    STAGE_TEX_SLOT->x = Map_area_grids[i].x;
    STAGE_TEX_SLOT->y = Map_area_grids[i].y;
    STAGE_TEX_SLOT->right = STAGE_TEX_SLOT->w + STAGE_TEX_SLOT->x;
    STAGE_TEX_SLOT->bottom = STAGE_TEX_SLOT->h + STAGE_TEX_SLOT->y;
    STAGE_TEX_SLOT->data = Map_area_grids[i].data;
    STAGE_TEX_SLOT->buffer = 0x8015C000;
    STAGE_TEX_SLOT->table = D_80100DA4[i];
    Obj_list_create(tex, Area_change_pos_from_list);
    Area_look_load(&D_80100E20[D_80100EF8[*room]], &D_80100DA8[*room]);
    func_8005DC10(0);
}

extern M2C_UNK Sce_area_work;
extern s8 Game_area_no;
extern s32 (*D_80100F08[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801001EC(void) {
    D_80100F08[Game_area_no](&Sce_area_work);
}

M2C_UNK Screen_fade_start(M2C_UNK);
M2C_UNK Sce_event_start(M2C_UNK);
extern s16 Screen_fade_state;
extern s8 D_80098A8C;

// Sets up, then waits for the busy flag to clear before starting sound/event 0x47.
void func_8010022C(void *actor) {
    switch (*((u8 *)actor + 4)) {
    case 0:
        Screen_fade_start(8);
        (*((u8 *)actor + 4))++;
    case 1:
        if (Screen_fade_state == 0) {
            Sce_event_start(0x47);
            D_80098A8C = 0;
            (*((u8 *)actor + 4))++;
        }
        break;
    case 2:
        break;
    }
}

/* Empty. This 2-instruction body is the single most duplicated function in
 * the game: 342 instances across the level files. */
void func_801002BC(void) {
}

/* Empty. This 2-instruction body is the single most duplicated function in
 * the game: 342 instances across the level files. */
void func_801002C4(void) {
}

/* Empty. This 2-instruction body is the single most duplicated function in
 * the game: 342 instances across the level files. */
void func_801002CC(void) {
}

/* Empty. This 2-instruction body is the single most duplicated function in
 * the game: 342 instances across the level files. */
void func_801002D4(void) {
}

/* Empty. This 2-instruction body is the single most duplicated function in
 * the game: 342 instances across the level files. */
void func_801002DC(void) {
}

extern u8 Bg_layers[];
extern u16 D_800BBA9C[];
extern u16 D_800BBAE8;
extern u16 D_800BBB20;

// Scrolls the scene down after a delay, driven by the actor's frame counter.
void func_801002E4(u8 *a) {

    if (*(s32 *)(a + 0x10) == 0) {
        D_800BBA9C[0] = 0x82;
        Bg_layers[0] &= 0xFD;
        D_800BBB20 -= 0x38;
        D_800BBAE8 -= 0x10;
        {
            u8 *obj = *(u8 **)(a + 0x24);
            obj[9] = 1;
            obj[0xA] = 0;
        }
        *(s32 *)(a + 0xC) = 3;
    }
    if (*(s32 *)(a + 0x10) == 0x898) {
        Bg_layers[0] |= 2;
    }
    if (a[6] == 0 && *(s32 *)(a + 0x10) >= 0x899) {
        if (--*(s32 *)(a + 0xC) == 0) {
            *(s32 *)(a + 0xC) = 3;
            if ((s16)--D_800BBA9C[0] == -0xB) {
                a[6]++;
            }
        }
    }
}

M2C_UNK Sce_camera_start(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK Sce_actor_spawn(M2C_UNK *);
extern M2C_UNK *Sce_camera_script;
extern M2C_UNK D_80100F1C;
extern M2C_UNK D_80100F30;
extern M2C_UNK D_80100F7C;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100400(void *arg0) {
    Sce_camera_start(0, 0, 0);
    Sce_camera_script = &D_80100F30;
    M2C_FIELD(arg0, M2C_UNK **, 0xA4) = &D_80100F7C;
    Sce_actor_spawn(&D_80100F1C);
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

s32 func_8010045C(ENTITY_WORK *work) {
    if (work->routine != 0xFF) {
        work->funcs->act(work);
    }
}

/* Runs the picture scene: loads it, shows it until its script or the player ends it, then restores play. */
void func_8010049C(u8 *work) {
    extern u8 Player_work[];
    extern u8 D_800C1B92[];
    extern u8 Code800133D8_work[];
    extern u8 Title_task[];
    extern s8 D_80098AA9;
    extern s8 Camera_mode;
    s32 func_80042238();
    M2C_UNK func_80042314();
    M2C_UNK Sound_seq_stop_all();
    M2C_UNK Cd_xa_control();
    M2C_UNK Cd_xa_play();
    s32 Cd_reading_check();
    s32 Sce_skip_check();
    M2C_UNK Sce_camera_move();
    M2C_UNK Sce_cue_update();
    M2C_UNK Camera_reset();
    M2C_UNK Task_chain();
    M2C_UNK func_8010045C();
    M2C_UNK Obj_work_flag_change();

    switch (work[4]) {
    case 0:
        if (func_80042238(Player_work) != 0) {
            Sce_camera_start(0, 0, 0);
            work[4]++;
        }
        break;
    case 1:
        Sound_seq_stop_all();
        Cd_xa_play(0x2000001E);
        work[4]++;
        break;
    case 2:
        if (Cd_reading_check() != 0) {
            *(s32 *)(work + 0xC) = 5;
            work[4]++;
        }
        break;
    case 3:
        if (--*(s32 *)(work + 0xC) == 0) {
            work[4]++;
        }
        break;
    case 4:
        Screen_fade_start(2);
        func_80100400(work);
        work[4]++;
        /* fallthrough */
    case 5:
        if (Screen_fade_state == 0 && (**(u8 **)(work + 0xA4) == 0xFF || Sce_skip_check() != 0)) {
            Screen_fade_start(0xA);
            work[4] = 0xA;
        }
        /* fallthrough */
    case 10:
        func_8010045C(work);
        Sce_camera_move();
        Sce_cue_update();
        if (work[4] == 0xA && Screen_fade_state == 0) {
            Obj_work_flag_change(0x56, 0x80);
            Cd_xa_control(0, 1, 0);
            func_80042314(Player_work);
            Camera_mode = 1;
            Camera_reset();
            D_800C1B92[0] &= 0x7F;
            work[0] = 0;
            D_80098AA9 = 0;
            Code800133D8_work[0]++;
            Task_chain(Title_task);
        }
        break;
    }
}

/* Empty. This 2-instruction body is the single most duplicated function in
 * the game: 342 instances across the level files. */
void func_801006A0(void) {
}

#include "stage_st01_scroller.h"

M2C_UNK Actor_free();

// Scripted scroll: moves y down, then x left, then ends the effect.
void func_801006A8(ScrollerSt01 *obj) {
    switch (obj->state) {
    case 0:
        obj->timerA = 4;
        obj->timerB = 5;
        obj->state++;
        break;
    case 1:
        if (--obj->timerA <= 0) {
            obj->timerA = 4;
            obj->x--;
        }
        if (--obj->timerB <= 0) {
            obj->y++;
            obj->timerB = 5;
            if (obj->y >= 0xDC) {
                obj->state++;
            }
        }
        break;
    case 2:
        if (--obj->timerA <= 0) {
            obj->x--;
            obj->timerA = 4;
            if (obj->x < -0x121) {
                obj->timerA = 0x1E;
                obj->state++;
            }
        }
        break;
    case 3:
        if (--obj->timerA <= 0) {
            Actor_free();
        }
        break;
    }
}

M2C_UNK Obj_model_set(void *, M2C_UNK);
M2C_UNK Obj_anim_set(void *, M2C_UNK, M2C_UNK);
extern void (*D_80100F8C[])(void *);

// Initialises the object once, then runs its current sub-state and draws it.
void func_8010080C(u8 *obj) {
    if (obj[8] == 0) {
        Obj_model_set(obj, 0);
        *(s32 *)(obj + 0x158) = 0x200020;
        *(s32 *)(obj + 0x15C) = 0x20;
        *(s16 *)(obj + 0x15E) = 0x4210;
        *(s16 *)(obj + 0x56) = 0x400;
        *(s32 *)(obj + 0x78) = 0;
        *(s32 *)(obj + 0x10) = 0;
        obj[0] |= 2;
        obj[8]++;
    }
    D_80100F8C[obj[9]](obj);
    Obj_anim_set(obj, 0, 0);
}

void func_801008C0(u8 *work) {
    D_80101094[work[0x8]](work);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801008FC(void *arg0) {
    M2C_FIELD(arg0, s8 *, 9) = 0;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    M2C_FIELD(arg0, s8 *, 0xB) = 0;
    M2C_FIELD(arg0, s16 *, 0x1A) = -0xBE;
    M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) + 1);
}

M2C_UNK Close_EVE_WORK(void *);
void func_80100A70(void *, s32, s32, s32);

// Draws a fading band of scanlines scrolling upward, closing the event past 0x400.
void func_80100920(u8 *obj) {
    s32 i;
    s32 r;
    s32 top = *(s16 *)(obj + 0x1A);

    for (i = 0; i < 0x10; i++) {
        s32 code;
        r = i << 3;
        code = 0x02000000;
        func_80100A70(obj, i + 0x20, top + i, (i << 19) | ((i << 11) | code) | r);
    }
    for (i = 0; i < 0x90; i++) {
        s32 row = i + 0x10;
        func_80100A70(obj, i + 0x30, top + row, 0x02808080);
    }
    for (i = 0; i < 0x10; i++) {
        s32 j = 0x10 - i;
        s32 row = i + 0xA0;
        s32 code;
        r = j << 3;
        code = 0x02000000;
        func_80100A70(obj, i + 0xC0, top + row, (j << 19) | ((j << 11) | code) | r);
    }
    if (++obj[0xB] >= 3) {
        obj[0xB] = 0;
        (*(s16 *)(obj + 0x1A))++;
    }
    if (*(s16 *)(obj + 0x1A) >= 0x400) {
        Close_EVE_WORK(obj);
    }
}

#include "stage_st01_linequad.h"

extern u8 *Draw_buf_now;

// Queues a one-pixel-high textured quad showing texture row `row` at screen line `y`.
void func_80100A70(void *obj, s32 y, s32 row, s32 color) {
    LineQuadSt01 *p;

    if (row >= 0) if (row < 0x400) {
        p = *(LineQuadSt01 **)0x1F800070;
        *(LineQuadSt01 **)0x1F800070 = p + 1;
        p->tag = 0x09000000;
        p->rgbc = color | 0x2C000000;
        p->clut = 0x7C00;
        p->tpage = ((row >> 8) + 0x15) | 0x20;
        p->u1 = p->u3 = 0xFF;
        p->u0 = p->u2 = 0;
        p->v0 = p->v1 = row;
        p->v2 = p->v3 = row;
        p->x0 = p->x2 = 0x20;
        p->x1 = p->x3 = 0x11F;
        p->y2 = p->y3 = y + 1;
        p->y0 = p->y1 = y;
        ((PrimTagSt01 *)p)->addr = ((PrimTagSt01 *)(Draw_buf_now + 0x78))->addr;
        ((PrimTagSt01 *)(Draw_buf_now + 0x78))->addr = (u32)p;
    }
}


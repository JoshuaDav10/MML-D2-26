#include "common.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
/* Mode 6 of the pickup effect (kind 0x87), after a pickup is taken: a narrow,
   tall shape at the fixed angle 0x180 that shrinks and flies up. It goes on to the next mode once it stops rising. */
void Pickup_taken_rise(u8 *arg) {
    typedef struct {
        u8 pad0[0x2E]; s16 velY; u8 pad30[4]; u16 accY; u8 pad36[4]; u16 posY; u8 pad3C[2]; u16 scale;
    } Actor_800459C0;
    extern u16 Pickup_size_tbl[];
    void RotMatrixY();
    Actor_800459C0 *actor = (Actor_800459C0 *)arg;

    *(s16 *)(arg + 0x1A) = *(s16 *)(arg + 0x1C) = *(s16 *)(arg + 0x1E) = *(s16 *)(arg + 0x22) =
        *(s16 *)(arg + 0x24) = *(s16 *)(arg + 0x26) = 0;
    *(s16 *)(arg + 0x18) = *(s16 *)(arg + 0x28) = (s16)actor->scale >> 1;
    *(s16 *)(arg + 0x20) = actor->scale;
    RotMatrixY(0x180, arg + 0x18);
    actor->velY += actor->accY;
    actor->posY += actor->velY;
    actor->scale -= Pickup_size_tbl[arg[0xA]] >> 3;
    if (actor->velY >= 0) {
        arg[8]++;
    }
}

M2C_UNK Sound_call2(M2C_UNK, void *);
M2C_UNK Effect_free(void *);

/* Mode 7 of the pickup effect: plays the collect sound (0x9D for money, byte 3
   zero; 0x9E for life) and frees the effect. */
void Pickup_taken_end(void *effect) {
    M2C_UNK sound;

    sound = 0x9D;
    if (M2C_FIELD(effect, u8 *, 3) != 0) {
        sound = 0x9E;
    }
    Sound_call2(sound, effect + 0x38);
    Effect_free(effect);
}

/* Turns a life pickup (byte 3 not zero) for one frame: two angles at 0xC and 0xE
   grow by a random step and the matrix is rebuilt at the size at 0x3E. */
void Pickup_life_turn(u8 *effect) {
    typedef struct { u8 pad[0xC]; u16 c; u16 e; } A_80045AB4;
    typedef struct { s16 vx, vy, vz, pad; } SVec_80045AB4;
    typedef struct { s32 vx, vy, vz, pad; } Vec_80045AB4;
    typedef struct { s16 m[3][3]; s32 t[3]; } Mat_80045AB4;
    void RotMatrix();
    void ScaleMatrix();
    extern int rand();
    SVec_80045AB4 rot;
    Mat_80045AB4 matrix;
    Vec_80045AB4 scale;
    s32 r;
    s32 x, y;

    matrix = *(Mat_80045AB4 *)(effect + 0x18);
    r = rand();
    x = ((A_80045AB4 *)effect)->e + 0x80;
    rot.vx = ((A_80045AB4 *)effect)->e = x + (r & 0x7F);
    y = ((A_80045AB4 *)effect)->c + 0x40;
    rot.vy = ((A_80045AB4 *)effect)->c = y + (r & 0x3F);
    rot.vz = 0;
    RotMatrix(&rot, &matrix);
    scale.vx = scale.vy = scale.vz = *(s16 *)(effect + 0x3E);
    ScaleMatrix(&matrix, &scale);
    *(Mat_80045AB4 *)(effect + 0x18) = matrix;
}

M2C_UNK RotMatrixY(s16, void *);

/* Turns a money pickup (byte 3 zero) for one frame: builds a matrix of its size
   turned about the Y axis and adds 0x100 to the angle at 0xC. */
void Pickup_money_turn(void *effect) {
    u16 scale;

    scale = M2C_FIELD(effect, u16 *, 0x3E);
    M2C_FIELD(effect, s16 *, 0x26) = 0;
    M2C_FIELD(effect, s16 *, 0x24) = 0;
    M2C_FIELD(effect, s16 *, 0x22) = 0;
    M2C_FIELD(effect, s16 *, 0x1E) = 0;
    M2C_FIELD(effect, s16 *, 0x1C) = 0;
    M2C_FIELD(effect, s16 *, 0x1A) = 0;
    M2C_FIELD(effect, u16 *, 0x28) = scale;
    M2C_FIELD(effect, u16 *, 0x20) = scale;
    M2C_FIELD(effect, u16 *, 0x18) = scale;
    RotMatrixY(M2C_FIELD(effect, s16 *, 0xC), effect + 0x18);
    M2C_FIELD(effect, s16 *, 0xC) = (s16) ((u16) M2C_FIELD(effect, s16 *, 0xC) + 0x100);
}

/* Takes the pickup if the player is inside its box: sets mode 5, then adds money
   (byte 3 zero) or life by the difficulty and the size at byte 0xA. */
void Pickup_take_try(u8 *effect) {
    extern u16 Pickup_reach_tbl[][4];
    extern u16 Pickup_money_tbl[][8];
    extern u16 Pickup_life_tbl[][8];
    extern u8 Player_work[];
    extern u8 Game_work[];
    void Game_money_add();
    void Pl_life_add();
    s32 radius;
    u8 size;

    size = effect[0xA];
    radius = Pickup_reach_tbl[effect[3]][size];
    if ((u32)(*(s16 *)(Player_work + 0x14) - *(s16 *)(effect + 0x38) + radius + 0x32) <= radius * 2 + 0x64 &&
        (u32)(*(s16 *)(Player_work + 0x18) - *(s16 *)(effect + 0x3C) + radius + 0x32) <= radius * 2 + 0x64 &&
        (u32)(*(s16 *)(Player_work + 0x16) - *(s16 *)(effect + 0x3A) + radius) <= radius * 2 + 0x96) {
        effect[8] = 5;
        if (effect[3] == 0) {
            Game_money_add(Pickup_money_tbl[*(s8 *)(Game_work + 0x5B)][size], 0, 0);
        } else {
            Pl_life_add(Pickup_life_tbl[*(s8 *)(Game_work + 0x5B)][size], 0);
        }
    }
}

/* Throws out up to 16 money pickups and then up to 16 life pickups in a ring from
   a point. The packed word holds a count and a roll row for money (low two bytes)
   and for life (high two). Each piece rolls its size; a roll of 5 or more gives none. */
void Pickup_spawn(void *where, u32 drops) {
    typedef struct { s16 x, y, z, w; } Pos_80046B34;
    typedef struct {
        u8 kind, state, flags, group;
        u8 pad4[5];
        u8 step;
        u8 size;
        u8 padB;
        s16 spinX, spinY;
        u8 pad10[8];
        s16 m[3][3];
        u16 pad2A;
        s16 velX, velY, velZ;
        s16 accX, accY, accZ;
        Pos_80046B34 pos;
        s32 color;
        u32 *colors;
    } Piece_80046B34;
    extern u8 Pickup_size_roll_tbl[][16];
    extern u16 Pickup_size_tbl[];
    extern u16 Pickup_angle_step_tbl[];
    extern s16 Pickup_speed_tbl[];
    extern u16 Pickup_rise_speed_tbl[];
    extern u32 Pickup_money_colors[][5];
    extern u32 Pickup_life_colors[][4];
    void *Effect_alloc();
    extern int rand();
    extern int rcos();
    extern int rsin();
    Piece_80046B34 *piece;
    u32 count, moneyCount, moneyRow, lifeCount, lifeRow;
    u32 i;
    u32 step;
    s32 angle;
    u32 roll;
    u32 size;

    moneyCount = drops & 0xFF;
    moneyRow = (drops >> 8) & 0xFF;
    lifeCount = (drops >> 16) & 0xFF;
    drops >>= 24;
    count = moneyCount;
    lifeRow = drops;
    if (count > 0x10) {
        count = 0x10;
    }
    step = Pickup_angle_step_tbl[count];
    angle = rand() & 0xFFF;
    for (i = 0; i < count; i++, angle += step) {
        piece = Effect_alloc();
        if (piece != NULL) {
            piece->kind = 0x15;
            piece->group = 0;
            piece->flags = 0x87;
            rand();
            piece->step = 0;
            piece->pos = *(Pos_80046B34 *)where;
            piece->pos.y -= 0x14;
            roll = rand();
            size = Pickup_size_roll_tbl[moneyRow][roll & 0xF];
            if (size >= 5) {
                Effect_free(piece);
                continue;
            }
            piece->size = size;
            piece->colors = Pickup_money_colors[size];
            piece->pos.w = Pickup_size_tbl[size];
            piece->spinX = roll & 0xFFF;
            piece->spinY = roll >> 4;
            piece->velX = (u32)(rcos(angle) * (Pickup_speed_tbl[size] + (roll & 3))) >> 12;
            piece->velY = Pickup_rise_speed_tbl[size] + (roll & 3);
            piece->velZ = (u32)(rsin(angle) * (Pickup_speed_tbl[size] + (roll & 3))) >> 12;
            piece->accX = 0;
            piece->accY = 5;
            piece->accZ = 0;
            piece->color = 0x2808080;
            piece->m[0][1] = piece->m[0][2] = piece->m[1][0] = piece->m[1][2] = piece->m[2][0] =
                piece->m[2][1] = 0;
            piece->m[0][0] = piece->m[1][1] = piece->m[2][2] = piece->pos.w;
        }
    }
    count = lifeCount;
    if (count > 0x10) {
        count = 0x10;
    }
    step = Pickup_angle_step_tbl[count];
    angle = (angle + 0x800) & 0xFFF;
    for (i = 0; i < count; i++, angle += step) {
        piece = Effect_alloc();
        if (piece != NULL) {
            piece->kind = 0x19;
            piece->group = 1;
            piece->flags = 0x87;
            rand();
            piece->colors = (u32 *)Pickup_life_colors;
            piece->step = 0;
            piece->pos = *(Pos_80046B34 *)where;
            roll = rand();
            size = Pickup_size_roll_tbl[lifeRow][roll & 0xF];
            if (size >= 5) {
                Effect_free(piece);
                continue;
            }
            piece->size = size;
            piece->pos.w = Pickup_size_tbl[size];
            piece->spinX = roll & 0xFFF;
            piece->spinY = roll >> 4;
            piece->velX = (u32)(rcos(angle) * (Pickup_speed_tbl[size] + (roll & 3))) >> 12;
            piece->velY = Pickup_rise_speed_tbl[size] + (roll & 3);
            piece->velZ = (u32)(rsin(angle) * (Pickup_speed_tbl[size] + (roll & 3))) >> 12;
            piece->accX = 0;
            piece->accY = 5;
            piece->accZ = 0;
            piece->color = 0x2202020;
        }
    }
}

/* Refreshes the pickups' colours for this frame: money pickups step through four
   32-colour cycles at five offsets; life pickups take six fixed colours. */
void Pickup_colors_set(void) {
    extern u32 Pickup_money_color_tbl[][32];
    extern u32 Pickup_life_color_tbl[];
    extern u32 Pickup_money_colors[][5];
    extern u32 Pickup_life_colors[][4];
    extern s32 Pickup_colors_frame;
    s32 frame;
    u32 i;
    s32 a, b, c, d, e;
    u32 (*out)[5];

    out = Pickup_money_colors;
    frame = *(u16 *)0x1F800002;
    a = frame & 0x1F;
    b = (frame + 10) & 0x1F;
    c = (frame + 20) & 0x1F;
    d = (frame + 30) & 0x1F;
    Pickup_colors_frame = frame;
    e = (frame + 40) & 0x1F;
    (*out)[0] = Pickup_money_color_tbl[0][a];
    (*out)[1] = Pickup_money_color_tbl[0][b];
    (*out)[2] = Pickup_money_color_tbl[0][c];
    (*out)[3] = Pickup_money_color_tbl[0][d];
    (*out)[4] = Pickup_money_color_tbl[0][e];
    out++;
    (*out)[0] = Pickup_money_color_tbl[1][a];
    (*out)[1] = Pickup_money_color_tbl[1][b];
    (*out)[2] = Pickup_money_color_tbl[1][c];
    (*out)[3] = Pickup_money_color_tbl[1][d];
    (*out)[4] = Pickup_money_color_tbl[1][e];
    out++;
    (*out)[0] = Pickup_money_color_tbl[2][a];
    (*out)[1] = Pickup_money_color_tbl[2][b];
    (*out)[2] = Pickup_money_color_tbl[2][c];
    (*out)[3] = Pickup_money_color_tbl[2][d];
    (*out)[4] = Pickup_money_color_tbl[2][e];
    out++;
    (*out)[0] = Pickup_money_color_tbl[3][a];
    (*out)[1] = Pickup_money_color_tbl[3][b];
    (*out)[2] = Pickup_money_color_tbl[3][c];
    (*out)[3] = Pickup_money_color_tbl[3][d];
    (*out)[4] = Pickup_money_color_tbl[3][e];
    out = (u32 (*)[5])Pickup_life_colors;
    for (i = 0; i < 6; i++) {
        ((u32 *)out)[0] = Pickup_life_color_tbl[i];
        ((u32 *)out)[1] = Pickup_life_color_tbl[i];
        ((u32 *)out)[2] = Pickup_life_color_tbl[i];
        ((u32 *)out)[3] = Pickup_life_color_tbl[i];
        out = (u32 (*)[5])((u32 *)out + 4);
    }
}

/* Throws out the pickups that an object leaves at a point: the first word of row 0
   of the parameter table for its class and kind. Other classes leave nothing. */
void Obj_drops_spawn(u8 *object, void *where) {
    typedef struct { s32 f[4]; } Line_80047148;
    extern Line_80047148 **Actor_param_tbl[];
    extern Line_80047148 **Big_actor_param_tbl[];
    extern Line_80047148 **Shot_param_tbl[];
    extern Line_80047148 **Small_obj_param_tbl[];
    extern u32 Obj_class_from_id();
    void Pickup_spawn();

    switch (Obj_class_from_id(object[1])) {
    case 0x40:
        Pickup_spawn(where, Big_actor_param_tbl[0][object[2]]->f[0]);
        break;
    case 0x20:
        Pickup_spawn(where, Actor_param_tbl[0][object[2]]->f[0]);
        break;
    case 0x60:
        Pickup_spawn(where, Shot_param_tbl[0][object[2]]->f[0]);
        break;
    case 0xE0:
        Pickup_spawn(where, Small_obj_param_tbl[0][object[2]]->f[0]);
        break;
    }
}

/* Like Obj_drops_spawn, but takes the drops from the given 16-byte row (`line`) of the
   object's kind, so one kind can leave different pickups. `window` is the point they
   are thrown from.
   The two do/while (0) do nothing at run time: they only raise the use counts of actor and
   the line offset, which puts the offset in v0 and the row pointer in v1. */
#define SHOW_LINE_80047228(table)                                   \
    {                                                               \
        Line_80047228 *row;                                         \
        s32 index;                                                  \
        s32 offset;                                                 \
        do {                                                        \
            index = actor[2];                                       \
        } while (0);                                                \
        row = table[0][index];                                      \
        do {                                                        \
            offset = line * sizeof(Line_80047228);                  \
        } while (0);                                                \
        Pickup_spawn(window, *(s32 *)((s32)row + offset));         \
    }
void Obj_drops_row_spawn(u8 *actor, void *window, s32 line) {
    typedef struct { s32 f[4]; } Line_80047228;
    extern Line_80047228 **Actor_param_tbl[];
    extern Line_80047228 **Big_actor_param_tbl[];
    extern Line_80047228 **Shot_param_tbl[];
    extern Line_80047228 **Small_obj_param_tbl[];
    extern u32 Obj_class_from_id();
    void Pickup_spawn();

    switch (Obj_class_from_id(actor[1])) {
    case 0x40:
        SHOW_LINE_80047228(Big_actor_param_tbl);
        break;
    case 0x20:
        SHOW_LINE_80047228(Actor_param_tbl);
        break;
    case 0x60:
        SHOW_LINE_80047228(Shot_param_tbl);
        break;
    case 0xE0:
        SHOW_LINE_80047228(Small_obj_param_tbl);
        break;
    }
}
#undef SHOW_LINE_80047228


#include "common.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
/* Spins a flying piece and drops it, moving on once it rises past its peak. */
void func_8004678C(u8 *arg) {
    typedef struct {
        u8 pad0[0x2E]; s16 velY; u8 pad30[4]; u16 accY; u8 pad36[4]; u16 posY; u8 pad3C[2]; u16 scale;
    } Actor_800459C0;
    extern u16 D_80097EE0[];
    void RotMatrixY();
    Actor_800459C0 *actor = (Actor_800459C0 *)arg;

    *(s16 *)(arg + 0x1A) = *(s16 *)(arg + 0x1C) = *(s16 *)(arg + 0x1E) = *(s16 *)(arg + 0x22) =
        *(s16 *)(arg + 0x24) = *(s16 *)(arg + 0x26) = 0;
    *(s16 *)(arg + 0x18) = *(s16 *)(arg + 0x28) = (s16)actor->scale >> 1;
    *(s16 *)(arg + 0x20) = actor->scale;
    RotMatrixY(0x180, arg + 0x18);
    actor->velY += actor->accY;
    actor->posY += actor->velY;
    actor->scale -= D_80097EE0[arg[0xA]] >> 3;
    if (actor->velY >= 0) {
        arg[8]++;
    }
}

M2C_UNK Sound_call2(M2C_UNK, void *);
M2C_UNK func_80031988(void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80046848(void *arg0) {
    M2C_UNK var_a0;

    var_a0 = 0x9D;
    if (M2C_FIELD(arg0, u8 *, 3) != 0) {
        var_a0 = 0x9E;
    }
    Sound_call2(var_a0, arg0 + 0x38);
    func_80031988(arg0);
}

/* Tumbles the piece's matrix by a random step and rescales it. */
void func_80046890(u8 *actor) {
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

    matrix = *(Mat_80045AB4 *)(actor + 0x18);
    r = rand();
    x = ((A_80045AB4 *)actor)->e + 0x80;
    rot.vx = ((A_80045AB4 *)actor)->e = x + (r & 0x7F);
    y = ((A_80045AB4 *)actor)->c + 0x40;
    rot.vy = ((A_80045AB4 *)actor)->c = y + (r & 0x3F);
    rot.vz = 0;
    RotMatrix(&rot, &matrix);
    scale.vx = scale.vy = scale.vz = *(s16 *)(actor + 0x3E);
    ScaleMatrix(&matrix, &scale);
    *(Mat_80045AB4 *)(actor + 0x18) = matrix;
}

M2C_UNK RotMatrixY(s16, void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_800469A4(void *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x3E);
    M2C_FIELD(arg0, s16 *, 0x26) = 0;
    M2C_FIELD(arg0, s16 *, 0x24) = 0;
    M2C_FIELD(arg0, s16 *, 0x22) = 0;
    M2C_FIELD(arg0, s16 *, 0x1E) = 0;
    M2C_FIELD(arg0, s16 *, 0x1C) = 0;
    M2C_FIELD(arg0, s16 *, 0x1A) = 0;
    M2C_FIELD(arg0, u16 *, 0x28) = temp_v0;
    M2C_FIELD(arg0, u16 *, 0x20) = temp_v0;
    M2C_FIELD(arg0, u16 *, 0x18) = temp_v0;
    RotMatrixY(M2C_FIELD(arg0, s16 *, 0xC), arg0 + 0x18);
    M2C_FIELD(arg0, s16 *, 0xC) = (s16) ((u16) M2C_FIELD(arg0, s16 *, 0xC) + 0x100);
}

/* Gives the pickup to the player when the player is inside its box. */
void func_80046A0C(u8 *actor) {
    extern u16 D_80097EEC[][4];
    extern u16 D_8008A678[][8];
    extern u16 D_8008A680[][8];
    extern u8 Player_work[];
    extern u8 Game_work[];
    void func_80043294();
    void func_80043340();
    s32 radius;
    u8 item;

    item = actor[0xA];
    radius = D_80097EEC[actor[3]][item];
    if ((u32)(*(s16 *)(Player_work + 0x14) - *(s16 *)(actor + 0x38) + radius + 0x32) <= radius * 2 + 0x64 &&
        (u32)(*(s16 *)(Player_work + 0x18) - *(s16 *)(actor + 0x3C) + radius + 0x32) <= radius * 2 + 0x64 &&
        (u32)(*(s16 *)(Player_work + 0x16) - *(s16 *)(actor + 0x3A) + radius) <= radius * 2 + 0x96) {
        actor[8] = 5;
        if (actor[3] == 0) {
            func_80043294(D_8008A678[*(s8 *)(Game_work + 0x5B)][item], 0, 0);
        } else {
            func_80043340(D_8008A680[*(s8 *)(Game_work + 0x5B)][item], 0);
        }
    }
}

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code8004678C", func_80046B34);
/* Refreshes the cycling sparkle colours for this frame. */
void func_80046F38(void) {
    extern u32 D_8008A378[][32];
    extern u32 D_8008A578[];
    extern u32 D_8009A6C0[][5];
    extern u32 D_8009A710[][4];
    extern s32 D_800986D0;
    s32 frame;
    u32 i;
    s32 a, b, c, d, e;
    u32 (*out)[5];

    out = D_8009A6C0;
    frame = *(u16 *)0x1F800002;
    a = frame & 0x1F;
    b = (frame + 10) & 0x1F;
    c = (frame + 20) & 0x1F;
    d = (frame + 30) & 0x1F;
    D_800986D0 = frame;
    e = (frame + 40) & 0x1F;
    (*out)[0] = D_8008A378[0][a];
    (*out)[1] = D_8008A378[0][b];
    (*out)[2] = D_8008A378[0][c];
    (*out)[3] = D_8008A378[0][d];
    (*out)[4] = D_8008A378[0][e];
    out++;
    (*out)[0] = D_8008A378[1][a];
    (*out)[1] = D_8008A378[1][b];
    (*out)[2] = D_8008A378[1][c];
    (*out)[3] = D_8008A378[1][d];
    (*out)[4] = D_8008A378[1][e];
    out++;
    (*out)[0] = D_8008A378[2][a];
    (*out)[1] = D_8008A378[2][b];
    (*out)[2] = D_8008A378[2][c];
    (*out)[3] = D_8008A378[2][d];
    (*out)[4] = D_8008A378[2][e];
    out++;
    (*out)[0] = D_8008A378[3][a];
    (*out)[1] = D_8008A378[3][b];
    (*out)[2] = D_8008A378[3][c];
    (*out)[3] = D_8008A378[3][d];
    (*out)[4] = D_8008A378[3][e];
    out = (u32 (*)[5])D_8009A710;
    for (i = 0; i < 6; i++) {
        ((u32 *)out)[0] = D_8008A578[i];
        ((u32 *)out)[1] = D_8008A578[i];
        ((u32 *)out)[2] = D_8008A578[i];
        ((u32 *)out)[3] = D_8008A578[i];
        out = (u32 (*)[5])((u32 *)out + 4);
    }
}

/* Looks up the message for the actor's kind and shows it. */
void func_80047148(u8 *actor, void *window) {
    typedef struct { s32 f[4]; } Line_80047148;
    extern Line_80047148 **D_80098844[];
    extern Line_80047148 **D_8009884C[];
    extern Line_80047148 **D_80098928[];
    extern Line_80047148 **D_8009892C[];
    extern u32 func_8002FE74();
    void func_80046B34();

    switch (func_8002FE74(actor[1])) {
    case 0x40:
        func_80046B34(window, D_8009884C[0][actor[2]]->f[0]);
        break;
    case 0x20:
        func_80046B34(window, D_80098844[0][actor[2]]->f[0]);
        break;
    case 0x60:
        func_80046B34(window, D_80098928[0][actor[2]]->f[0]);
        break;
    case 0xE0:
        func_80046B34(window, D_8009892C[0][actor[2]]->f[0]);
        break;
    }
}

INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code8004678C", func_80047228);

#include "common.h"

/* Keep these stage routines in link order. */
INCLUDE_ASM("config/overlay/splat.us.ST18/../../../asm/ST18/ovl0__progbin_r3_st18.bin/nonmatchings/Code80100B60", func_80100004);
INCLUDE_ASM("config/overlay/splat.us.ST18/../../../asm/ST18/ovl0__progbin_r3_st18.bin/nonmatchings/Code80100B60", func_80100074);
INCLUDE_ASM("config/overlay/splat.us.ST18/../../../asm/ST18/ovl0__progbin_r3_st18.bin/nonmatchings/Code80100B60", func_801001D8);
INCLUDE_ASM("config/overlay/splat.us.ST18/../../../asm/ST18/ovl0__progbin_r3_st18.bin/nonmatchings/Code80100B60", func_801001E8);
INCLUDE_ASM("config/overlay/splat.us.ST18/../../../asm/ST18/ovl0__progbin_r3_st18.bin/nonmatchings/Code80100B60", func_8010023C);
INCLUDE_ASM("config/overlay/splat.us.ST18/../../../asm/ST18/ovl0__progbin_r3_st18.bin/nonmatchings/Code80100B60", func_80100288);
INCLUDE_ASM("config/overlay/splat.us.ST18/../../../asm/ST18/ovl0__progbin_r3_st18.bin/nonmatchings/Code80100B60", func_80100290);
INCLUDE_ASM("config/overlay/splat.us.ST18/../../../asm/ST18/ovl0__progbin_r3_st18.bin/nonmatchings/Code80100B60", func_80100298);
INCLUDE_ASM("config/overlay/splat.us.ST18/../../../asm/ST18/ovl0__progbin_r3_st18.bin/nonmatchings/Code80100B60", func_80100318);
INCLUDE_ASM("config/overlay/splat.us.ST18/../../../asm/ST18/ovl0__progbin_r3_st18.bin/nonmatchings/Code80100B60", func_801004C8);
INCLUDE_ASM("config/overlay/splat.us.ST18/../../../asm/ST18/ovl0__progbin_r3_st18.bin/nonmatchings/Code80100B60", func_801005B0);
INCLUDE_ASM("config/overlay/splat.us.ST18/../../../asm/ST18/ovl0__progbin_r3_st18.bin/nonmatchings/Code80100B60", func_801005D0);
INCLUDE_ASM("config/overlay/splat.us.ST18/../../../asm/ST18/ovl0__progbin_r3_st18.bin/nonmatchings/Code80100B60", func_801005E8);
INCLUDE_ASM("config/overlay/splat.us.ST18/../../../asm/ST18/ovl0__progbin_r3_st18.bin/nonmatchings/Code80100B60", func_801006A0);
INCLUDE_ASM("config/overlay/splat.us.ST18/../../../asm/ST18/ovl0__progbin_r3_st18.bin/nonmatchings/Code80100B60", func_801006C0);
INCLUDE_ASM("config/overlay/splat.us.ST18/../../../asm/ST18/ovl0__progbin_r3_st18.bin/nonmatchings/Code80100B60", func_8010072C);
INCLUDE_ASM("config/overlay/splat.us.ST18/../../../asm/ST18/ovl0__progbin_r3_st18.bin/nonmatchings/Code80100B60", func_801007C0);
INCLUDE_ASM("config/overlay/splat.us.ST18/../../../asm/ST18/ovl0__progbin_r3_st18.bin/nonmatchings/Code80100B60", func_8010081C);
INCLUDE_ASM("config/overlay/splat.us.ST18/../../../asm/ST18/ovl0__progbin_r3_st18.bin/nonmatchings/Code80100B60", func_80100878);
INCLUDE_ASM("config/overlay/splat.us.ST18/../../../asm/ST18/ovl0__progbin_r3_st18.bin/nonmatchings/Code80100B60", func_801009A0);
INCLUDE_ASM("config/overlay/splat.us.ST18/../../../asm/ST18/ovl0__progbin_r3_st18.bin/nonmatchings/Code80100B60", func_80100AE8);
/* On the first step, starts animation 16 and advances. */
void func_80100B74(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 16, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 17 and advances. */
void func_80100BC0(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 17, 0);
        actor[0xA]++;
    }
}

void func_800322A8(void *, s32, s32);

/* On the first step, starts animation 18 and advances. */
void func_80100C0C(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 18, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 19 and advances. */
void func_80100C58(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 19, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 20 and advances. */
void func_80100CA4(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 20, 0);
        actor[0xA]++;
    }
}

/* Starts an animation and moves on to the next one when the partner reaches state 0x35. */
void func_80100CF0(u8 *actor) {
    void func_800322A8();

    switch (actor[0xA]) {
    case 0:
        func_800322A8(actor, 0x1B, 0);
        actor[0xA]++;
        break;
    case 1:
        if (**(u8 **)(actor + 0x98) == 0x35) {
            func_800322A8(actor, 0x15, 0);
            actor[0xA]++;
        }
        break;
    case 2:
        break;
    }
}

/* On the first step, saves the position and starts animation 0x16. */
void func_80100D70(u8 *actor) {
    void func_80030150();
    void func_800322A8();

    if (actor[0xA] == 0) {
        func_80030150(actor + 0x1C, actor + 0x14);
        func_800322A8(actor, 0x16, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 23 and advances. */
void func_80100DCC(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 23, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 24 and advances. */
void func_80100E18(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 24, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 25 and advances. */
void func_80100E64(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 25, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 26 and advances. */
void func_80100EB0(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 26, 0);
        actor[0xA]++;
    }
}

/* Runs a three step timed motion and updates the model every frame. */
void func_80100EFC(u8 *actor) {
    void func_8002FEA4();
    void func_800322A8();

    s32 count;

    switch (actor[0xA]) {
    case 0:
        func_800322A8(actor, 0x10, 0);
        actor[0xC] = 0x14;
        *(s16 *)(actor + 0x56) = 0x5DC;
        *(s32 *)(actor + 0x1C) = 0xFEB60000;
        *(s32 *)(actor + 0x24) = 0xFE520000;
        actor[0xA]++;
        break;
    case 1:
        count = actor[0xC] - 1;
        actor[0xC] = count;
        if ((count << 24) == 0) {
            actor[0xC] = 0x1C;
            actor[0xA]++;
        }
        break;
    case 2:
        count = actor[0xC] - 1;
        actor[0xC] = count;
        if ((count << 24) == 0) {
            actor[0xA]++;
        }
        *(u16 *)(actor + 0x56) += 0x14;
        break;
    }
    func_8002FEA4(actor, 0x50, 0, 0);
}

/* Runs a three step timed motion and updates the model every frame. */
void func_80101014(u8 *actor) {
    void func_8002FEA4();
    void func_800322A8();

    s32 count;

    switch (actor[0xA]) {
    case 0:
        func_800322A8(actor, 2, 0);
        actor[0xC] = 0x14;
        *(s32 *)(actor + 0x1C) = 0xFE5C0000;
        *(s16 *)(actor + 0x56) = 0;
        *(s32 *)(actor + 0x24) = 0xFF3D0000;
        actor[0xA]++;
        break;
    case 1:
        count = actor[0xC] - 1;
        actor[0xC] = count;
        if ((count << 24) == 0) {
            actor[0xC] = 0x1C;
            actor[0xA]++;
        }
        break;
    case 2:
        *(u16 *)(actor + 0x56) -= 0x14;
        break;
    }
    func_8002FEA4(actor, 0x50, 0, 0);
}

#include "types.h"
typedef struct {
    u8 pad0[9];
    u8 action;
    u8 padA[3];
    s8 held;
    s8 glow;
    s8 fading;
    u8 pad10[4];
    s16 pos[4];
    s32 fixed[4];
    u8 pad2C[0x98 - 0x2C];
    u8 *frame;
    u8 pad9C[0xAC - 0x9C];
    u8 motion;
    u8 padAD[0x14B - 0xAD];
    s8 lit;
    u8 pad14C[0x226 - 0x14C];
    s16 tint;
} Actor_801010FC;

typedef struct {
    u8 pad0[0xC];
    u16 height;
} Shown_801010FC;

/* Runs the actor's action, sets the shown part's height from its animation frame and pulses its glow. */
void func_801010FC(void *arg) {
    extern void (*D_801024A8[])();
    extern Shown_801010FC *D_800C4C78;
    extern u16 D_8010214C[];
    extern u16 D_801021C8[];
    extern u16 D_8010219E[];
    void func_80030150();
    void func_80032488();
    void func_801009A0();
    Actor_801010FC *actor = arg;
    Shown_801010FC *shown;

    D_801024A8[actor->action]();
    if (actor->held == 0) {
        func_80030150(actor->fixed, actor->pos);
        func_80032488(actor);
    }
    func_801009A0(actor);
    shown = D_800C4C78;
    switch (actor->action) {
    case 1:
        if (*actor->frame >= 0x22) {
            shown->height = D_8010214C[*actor->frame];
        }
        break;
    case 2:
        if (*actor->frame < 5) {
            shown->height = D_801021C8[*actor->frame];
        }
        break;
    case 5:
        if (actor->motion == 0x15 && *actor->frame >= 0x1B) {
            shown->height = D_8010219E[*actor->frame];
        }
        break;
    }
    if (actor->lit != -1) {
        if (actor->fading == 0) {
            if (++actor->glow == 0xF) {
                actor->fading = 1;
            }
        } else {
            if (--actor->glow == 0) {
                actor->fading = 0;
            }
        }
        actor->tint = (u8)actor->glow * 0x421 + 0x4210;
    }
}

/* On the first state, runs the setup routine, then updates the actor. */
void func_801012D8(u8 *actor) {
    void func_80100AE8();
    void func_801010FC();

    if (actor[8] == 0) {
        func_80100AE8();
    }
    func_801010FC(actor);
}

#include "stage_script_state.h"

/* Restarts the first animation script and applies its first entry. */
void func_8010131C(u8 *actor) {
    extern ScriptState D_801078CC;
    s32 func_8002D404();
    void func_8002D320();
    s32 value;

    D_801078CC.frame = 0;
    value = func_8002D404(*D_801078CC.entry, 0x33, 0x37, 5);
    func_8002D320(*(void **)(actor + 0x88), 0x110010, value);
}

/* Restarts the first animation script and applies its first entry. */
void func_80101378(u8 *actor) {
    extern ScriptState D_801078D4;
    s32 func_8002D404();
    void func_8002D320();
    s32 value;

    D_801078D4.frame = 0;
    value = func_8002D404(*D_801078D4.entry, 0x33, 0x37, 5);
    func_8002D320(*(void **)(actor + 0x88), 0x130012, value);
}

typedef struct { s16 value, frames; } Entry_801013D4;

#define FRAMES_801013D4(track) (((Entry_801013D4 *)(track).entry)->frames)

/* Steps two animation tracks. A negative frame count jumps back in the list,
   zero stops the track, and otherwise the entry is held for that many frames. */
void func_801013D4(u8 *actor) {
    extern ScriptState D_801078CC;
    extern ScriptState D_801078D4;
    void func_8010131C();
    void func_80101378();

    if (FRAMES_801013D4(D_801078CC) != 0) {
        if (FRAMES_801013D4(D_801078CC) < 0) {
            D_801078CC.entry += FRAMES_801013D4(D_801078CC) * 4;
            func_8010131C(actor);
        } else if (++D_801078CC.frame == FRAMES_801013D4(D_801078CC)) {
            D_801078CC.entry += 4;
            func_8010131C(actor);
        }
    }
    if (FRAMES_801013D4(D_801078D4) != 0) {
        if (FRAMES_801013D4(D_801078D4) < 0) {
            D_801078D4.entry += FRAMES_801013D4(D_801078D4) * 4;
            func_80101378(actor);
        } else if (++D_801078D4.frame == FRAMES_801013D4(D_801078D4)) {
            D_801078D4.entry += 4;
            func_80101378(actor);
        }
    }
}
#undef FRAMES_801013D4

#include "stage_face_cue.h"

/* Start the next frame list of either track when its cue comes up, then update the face. */
void func_801014FC(u8 *actor) {
    extern FaceCue *D_801078DC, *D_801078E0;
    extern u8 *D_80102618[], *D_8010264C[];
    extern ScriptState D_801078CC;
    extern ScriptState D_801078D4;
    void func_8010131C();
    void func_80101378();
    void func_801013D4();
    extern u8 Scene_work[];
    CueScene *scene = (CueScene *)Scene_work;

    if (*(u8 *)&D_801078DC->scene != 0xFF && D_801078DC->scene == scene->scene &&
        D_801078DC->time == scene->time) {
        D_801078CC.entry = D_80102618[D_801078DC->frames];
        func_8010131C(actor);
        D_801078DC++;
    }
    if (*(u8 *)&D_801078E0->scene != 0xFF && D_801078E0->scene == scene->scene &&
        D_801078E0->time == scene->time) {
        D_801078D4.entry = D_8010264C[D_801078E0->frames];
        func_80101378(actor);
        D_801078E0++;
    }
    func_801013D4(actor);
}

/* Sets up the model and picks the face cue lists. */
void func_80101644(actor)
    u8 *actor;
{
    extern FaceCue *D_801078DC, *D_801078E0;
    extern FaceCue D_80102688[], D_801026DC[];
    void func_8002F9C4();

    func_8002F9C4(actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x42100200;
    D_801078DC = D_80102688;
    D_801078E0 = D_801026DC;
    actor[8]++;
}

/* On the first step, starts animation 1 and advances. */
void func_801016B8(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 1, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 2 and advances. */
void func_80101704(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 2, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 3 and advances. */
void func_80101750(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 3, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 4 and advances. */
void func_8010179C(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 4, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 5 and advances. */
void func_801017E8(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 5, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 6 and advances. */
void func_80101834(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 6, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 7 and advances. */
void func_80101880(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 7, 0);
        actor[0xA]++;
    }
}

/* On the first step, starts animation 8 and advances. */
void func_801018CC(u8 *actor) {
    if (actor[0xA] == 0) {
        func_800322A8(actor, 8, 0);
        actor[0xA]++;
    }
}

/* Runs the current state handler, moves the actor unless frozen, then updates the face. */
void func_80101918(u8 *actor) {
    extern void (*D_801027C8[])();
    void func_80030150();
    void func_80032488();
    void func_801014FC();

    D_801027C8[actor[9]]();
    if (*(s8 *)(actor + 0xD) == 0) {
        func_80030150(actor + 0x1C, actor + 0x14);
        func_80032488(actor);
    }
    func_801014FC(actor);
}

/* On the first state, runs the setup routine, then updates the actor. */
void func_80101988(u8 *actor) {
    void func_80101644();
    void func_80101918();

    if (actor[8] == 0) {
        func_80101644();
    }
    func_80101918(actor);
}

/* Sets up the model, gives it a starting speed and animation 0. */
void func_801019CC(actor)
    u8 *actor;
{
    void func_8002F9C4();
    void func_800322A8();

    func_8002F9C4(actor, 0);
    *(s32 *)(actor + 0x158) = 0x02000200;
    *(s32 *)(actor + 0x15C) = 0x42100200;
    *(s32 *)(actor + 0x20) = 0xFE700000;
    func_800322A8(actor, 0, 0);
    actor[8]++;
}

/* Empty. This 2-instruction body is the single most duplicated function in
 * the game: 342 instances across the level files. */
void func_80101A38(void) {
}

/* Fires an effect at the actor's position, then lets it rise ever more slowly. */
void func_80101A40(u8 *actor) {
    void func_8010072C();
    struct { s16 x, y, z, pad; } pos;
    s32 x, z;

    switch (actor[0xA]) {
    case 0:
        actor[0xA]++;
        x = *(s16 *)(actor + 0x1E);
        pos.y = 0;
        pos.x = x;
        z = *(s16 *)(actor + 0x26);
        pos.z = z;
        func_8010072C(&pos, 0x1F4, 0);
        break;
    case 1:
        *(s32 *)(actor + 0x20) += 0xFFFF0000;
        break;
    case 2:
        *(s32 *)(actor + 0x20) += 0xFFFE0000;
        break;
    }
}

/* Bobs the actor up and down on a sine wave. */
void func_80101AE4(u8 *actor) {
    s32 rsin();

    if (actor[0xA] == 0) {
        actor[0xC] = 0;
        actor[0xA]++;
    } else {
        s32 phase = actor[0xC] + 1;

        actor[0xC] = phase;
        *(s32 *)(actor + 0x20) = rsin((s8)phase << 6) * 0x140 + 0xFC180000;
    }
}

/* Runs the current state handler, then moves and draws the actor. */
void func_80101B60(u8 *actor) {
    extern void (*D_801027E8[])();
    void func_80030150();
    void func_80032538();
    void func_800334C4();

    D_801027E8[actor[9]]();
    func_80030150(actor + 0x1C, actor + 0x14);
    func_80032538(actor);
    func_800334C4(actor);
}

/* On the first state, runs the setup routine, then updates the actor. */
void func_80101BC4(u8 *actor) {
    void func_801019CC();
    void func_80101B60();

    if (actor[8] == 0) {
        func_801019CC();
    }
    func_80101B60(actor);
}

/* Sets the colour from the brightness and builds the model's rotation matrix. */
void func_80101C08(u8 *actor) {
    typedef struct { s32 m[8]; } Matrix_80101C08;
    typedef struct { s16 x, y, z, pad; } Angle_80101C08;
    void func_8002F9C4();
    void RotMatrix();
    void MulMatrix();
    Matrix_80101C08 matrix;
    Angle_80101C08 angle;

    if (actor[8] == 0) {
        actor[0] |= 4;
        func_8002F9C4(actor, 0);
        *(s16 *)(actor + 0xC) = 0;
        actor[8]++;
    }
    *(s32 *)(actor + 0x40) = actor[0xE] * 0x10101;
    angle.x = 0;
    angle.y = 0x800;
    angle.z = *(u16 *)(actor + 0xC);
    ((Matrix_80101C08 *)(actor + 0x18))->m[0] = 0x1000;
    ((Matrix_80101C08 *)(actor + 0x18))->m[1] = 0;
    ((Matrix_80101C08 *)(actor + 0x18))->m[2] = 0x1000;
    ((Matrix_80101C08 *)(actor + 0x18))->m[3] = 0;
    ((Matrix_80101C08 *)(actor + 0x18))->m[4] = 0x1000;
    ((Matrix_80101C08 *)(actor + 0x18))->m[5] = 0;
    ((Matrix_80101C08 *)(actor + 0x18))->m[6] = 0;
    ((Matrix_80101C08 *)(actor + 0x18))->m[7] = 0;
    matrix.m[0] = 0x1000;
    matrix.m[1] = 0;
    matrix.m[2] = 0x1000;
    matrix.m[3] = 0;
    matrix.m[4] = 0x1000;
    matrix.m[5] = 0;
    matrix.m[6] = 0;
    matrix.m[7] = 0;
    RotMatrix(&angle, &matrix);
    MulMatrix(actor + 0x18, &matrix);
}

/* Steps the four frame animation, closing after four loops, and draws the current frame. */
void func_80101CE8(u8 *actor) {
    typedef struct { u8 pad0[8]; s32 image; u8 padC[0xC]; } Sprite_80101CE8;
    extern u8 D_801027F4[][8];
    void Close_EVE_WORK(actor);
    void func_8002DC84();
    void func_8002DE04();
    Sprite_80101CE8 sprite;

    if ((s8)++actor[0xC] == 4) {
        actor[0xC] = 0;
        if ((s8)++actor[0xD] == 4) {
            Close_EVE_WORK(actor);
            return;
        }
    }
    func_8002DC84(&sprite, *(s32 *)(actor + 0x1C), 0, 5);
    func_8002DE04(sprite.image, 0, D_801027F4[*(s8 *)(actor + 0xD)]);
}

/* Spawns an effect object of type 0xB with its own sound buffer. */
void func_80101D94(void) {
    u8 *func_800316BC();
    s32 func_8003AC24();
    u8 *effect = func_800316BC();

    if (effect != 0) {
        effect[0] = 1;
        effect[2] = 0xB;
        effect[0xD] = 0;
        effect[0xC] = 0;
        *(s32 *)(effect + 0x1C) = func_8003AC24(0xC0000);
    }
}


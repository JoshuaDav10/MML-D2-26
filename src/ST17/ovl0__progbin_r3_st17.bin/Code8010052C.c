#include "common.h"
#include "stage_face_track.h"
#include "stage_face_anim.h"
#include "stage_channel_pair.h"
#include "stage_wide_face_anim.h"
#include "stage_hazard.h"
#include "stage_actor_update.h"
#include "stage_sequence_work.h"
#include "stage_palette_anim.h"
#include "auto_draft.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_8011AEE4[])(u8 *);
extern void (*D_8011B028[])(u8 *);
extern void (*D_8011B0AC[])(u8 *);
extern void (*D_8011BCD4[])(u8 *);
extern void (*D_8011BD08[])(u8 *);
extern void (*D_8011BD1C[])(u8 *);
extern void (*D_8011C0E0[])(u8 *);
extern void (*D_8011C128[])(u8 *);
extern void (*D_8011C250[])(u8 *);
extern void (*D_8011C288[])(u8 *);
extern void (*D_8011C290[])(u8 *);
extern void (*D_8011C2B0[])(u8 *);
extern void (*D_8011C588[])(u8 *);
extern void (*D_8011C620[])(u8 *);
extern void (*D_8011C63C[])(u8 *);
extern void (*D_8011C648[])(u8 *);
extern void (*D_80121230[])(u8 *);
extern void (*D_80121A38[])(u8 *);
extern void (*D_80121FDC[])(u8 *);
extern void (*D_80122A7C[])(u8 *);

extern u8 D_8011A82C[];
extern u8 D_8011A9CC[];
extern u8 D_8011AA18[];
extern u8 D_8011AAD8[];
extern u8 D_8011AB44[];
extern u8 D_8011ABB4[];
extern u8 D_800B5320;

/* Points the scene system's scratchpad slots at this stage's tables. */
void func_8010052C(void) {
    *(u8 **)0x1F800058 = D_8011A82C;
    *(u8 **)0x1F80005C = D_8011A9CC;
    *(u8 **)0x1F800060 = D_8011AA18;
    *(u8 **)0x1F800064 = D_8011AAD8;
    *(u8 **)0x1F800068 = D_8011AB44;
    *(u8 **)0x1F80006C = D_8011ABB4;
    D_800B5320 = 0;
}

extern s8 D_800C1B61;
extern u8 D_800B55FE[];
extern u8 D_800C356D;
s32 func_80022FD4();
s32 func_8002EA50();
s32 func_800371A0();
s32 func_8005DC10();
void func_80100704(void);

typedef struct { u8 x, y, w, h; u32 *data; } TexRect_8010037C;
typedef struct {
    u8 x, y, right, bottom;
    s16 w, h;
    void *data;
    u32 buffer;
    void *table;
} TexSlot_8010037C;
typedef struct { u8 b[0x28]; } Panel_8010037C;
typedef struct { u8 b[8]; } Part_8010037C;
typedef struct { u8 on; } Flag_8010037C;
#define SLOT_8010037C ((TexSlot_8010037C *)0x1F800040)

/* Loads the selected screen: fills the texture slot in scratch memory from the
   screen's rectangle, uploads it, then sets up its panel. */
void func_8010059C(void) {
    extern s32 D_8011ABB8[];
    extern void *D_8011AD1C[];
    extern void *D_8011AD44[];
    extern Panel_8010037C D_8011AD54[];
    extern Part_8010037C D_8011ADF4[];
    extern s32 D_8011AE74[];
    extern TexRect_8010037C D_80164004[];
    s8 *room = (s8 *)&D_800C1B61;
    s32 i;
    void *tex;
    void *data;

    ((void (*)(s32))func_80022FD4)(D_8011ABB8[*room]);
    i = *room;
    SLOT_8010037C->w = D_80164004[i].w;
    SLOT_8010037C->h = D_80164004[i].h;
    SLOT_8010037C->x = D_80164004[i].x;
    SLOT_8010037C->y = D_80164004[i].y;
    SLOT_8010037C->right = SLOT_8010037C->w + SLOT_8010037C->x;
    SLOT_8010037C->bottom = SLOT_8010037C->h + SLOT_8010037C->y;
    data = D_80164004[i].data;
    ((Flag_8010037C *)&D_800B55FE)->on = 1;
    tex = D_8011AD1C[i];
    SLOT_8010037C->buffer = 0x8015C000;
    SLOT_8010037C->data = data;
    SLOT_8010037C->table = D_8011AD44[i];
    ((void (*)(void *, s32))func_8002EA50)(tex, *(s8 *)&D_800C356D);
    ((void (*)(void *, void *))func_800371A0)(&D_8011ADF4[D_8011AE74[*room]], &D_8011AD54[*room]);
    ((void (*)(s32))func_8005DC10)(0);
    func_80100704();
}
#undef SLOT_8010037C

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80100704);
extern s8 D_800C1B62;
extern s8 D_800C1B61;
extern u8 D_800989F8[];
extern void (**D_8011AEA4[])(void *);
/* Run the current script step. */
void func_8010070C(void) {
    D_8011AEA4[D_800C1B62][D_800C1B61](&D_800989F8);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80100760);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80100768);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80100770);
s32 Sce_flag_test(s32);
void func_8001DDE4(s32);

// Steps through four messages. The last three wait for their scenario flag.
void func_80100778(u8 *work) {
    switch (work[4]) {
    case 0:
        func_8001DDE4(0x34);
        work[4]++;
        break;
    case 1:
        if (Sce_flag_test(0x605)) {
            func_8001DDE4(0x35);
            work[4]++;
        }
        break;
    case 2:
        if (Sce_flag_test(0x606)) {
            func_8001DDE4(0x36);
            work[4]++;
        }
        break;
    case 3:
        if (Sce_flag_test(0x607)) {
            func_8001DDE4(0x37);
            work[4]++;
        }
        break;
    case 4:
        break;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80100828);

void func_8010093C(u8 *work) {
    D_8011AEE4[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80100978);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80100ACC);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80100BD0);
M2C_UNK func_80100D2C();
M2C_UNK func_80100E5C(s32, M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80100CEC(s32 arg0, M2C_UNK arg1) {
    func_80100D2C();
    func_80100E5C(arg0, arg1);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80100D2C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80100E5C);
RODATA_FILE(01);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80100F10);
RODATA_FILE(02);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80101130);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010130C);
extern void (*D_8011AEF0[])(void *);
void func_800334C4(void *);

/* Runs the current step routine and saves the pose. */
void func_8010147C(UpdateActor *actor) {
    D_8011AEF0[actor->step](actor);
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    func_80032538(actor);
    func_800334C4(actor);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80101534);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80101630);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801016B4);
extern s32 D_800C4C58;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801017A0(void *arg0) {
    if (D_800C4C58 < 0x18) {
        M2C_FIELD(arg0, u16 *, 0x58) = (u16) (M2C_FIELD(arg0, u16 *, 0x58) - 4);
        return;
    }
    if (D_800C4C58 < 0x38) {
        M2C_FIELD(arg0, u16 *, 0x58) = (u16) (M2C_FIELD(arg0, u16 *, 0x58) + 6);
        M2C_FIELD(arg0, u16 *, 0x14) = (u16) (M2C_FIELD(arg0, u16 *, 0x14) + 0xA);
        return;
    }
    M2C_FIELD(arg0, u16 *, 0x14) = (u16) (M2C_FIELD(arg0, u16 *, 0x14) + 0x14);
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101808(void *arg0) {
    if (D_800C4C58 < 0x64) {
        M2C_FIELD(arg0, u16 *, 0x14) = (u16) (M2C_FIELD(arg0, u16 *, 0x14) + 0x10);
        return;
    }
    if (D_800C4C58 < 0x7C) {
        M2C_FIELD(arg0, u16 *, 0x58) = (u16) (M2C_FIELD(arg0, u16 *, 0x58) - 4);
        M2C_FIELD(arg0, u16 *, 0x14) = (u16) (M2C_FIELD(arg0, u16 *, 0x14) + 8);
        return;
    }
    M2C_FIELD(arg0, u16 *, 0x18) = (u16) (M2C_FIELD(arg0, u16 *, 0x18) - 0x30);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80101870);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801018BC);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80101990);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80101A14);
#include "stage_trail_work.h"
u8 *func_80031418(void);
/* Spawn a trail effect of the given style. */
u8 *func_80101B58(u8 *owner, u8 style, s32 data) {
    u8 *effect;
    TrailWork *trail;
    u8 i;
    u8 j;

    effect = func_80031418();
    if (effect == NULL) {
        return NULL;
    }
    trail = (TrailWork *) (effect + 0x88);
    effect[0] = 1;
    effect[2] = 0x12;
    effect[4] = 0;
    effect[3] = style;
    *(s32 *) (effect + 0xC) = 0;
    switch ((s8) style) {
    case 0:
        effect[0x88] = 0;
        effect[0x8B] = 3;
        effect[0x93] = 1;
        *(s32 *) (effect + 0x98) = 0x2E808080;
        break;
    case 1:
        effect[0x88] = 1;
        effect[0x8B] = 6;
        effect[0x93] = 1;
        *(s32 *) (effect + 0x98) = 0x2E404040;
        break;
    case 3:
        effect[0x88] = 4;
        effect[0x8B] = 6;
        effect[0x93] = 2;
        *(s32 *) (effect + 0x98) = 0x2E404040;
        break;
    default:
        func_80031824(effect);
        return NULL;
    }
    trail->alpha = 0x3F;
    trail->owner = owner[1];
    trail->timer = 0;
    for (i = 0; i < trail->count; i++) {
        trail->length[i] = 7;
        for (j = 0; j < 8; j++) {
            TrailPoint *point = &trail->row[i].point[j];

            point->data = data;
            point->a = 0;
            point->b = 0;
            point->c = 0;
        }
        data += 8;
    }
    return effect;
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80101D04(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s8 *, 0x89) = (s8) (arg1 & 0x3F);
}

/* Calls the handler selected by byte 3, passing the actor and its sub-block at 0x88. */
extern s32 (*D_8011AF14[])();

void func_80101D10(u8 *actor) {
    D_8011AF14[actor[3]](actor, actor + 0x88);
}

extern s16 D_800C1B6C;
extern s16 D_800C1B6E;
void func_801022BC(u8 *arg0, s32 arg1, s32 arg2);

/* Draw one to three smoke columns, more as health falls, growing each. */
void func_80101D4C(void *unused, u8 *smoke) {
    s16 max = D_800C1B6E;
    u8 columns;
    u8 count;
    u8 i;
    u8 j;
    u8 *column;
    u8 *level;

    if (max / 4 >= D_800C1B6C) {
        columns = 3;
    } else if (max / 2 >= D_800C1B6C) {
        columns = 2;
    } else {
        columns = max / 4 * 3 >= D_800C1B6C;
    }
    for (i = 0; i < columns; i++) {
        column = smoke + i;
        count = column[4] >> 3;
        for (j = 0; j < count; j++) {
            func_801022BC(smoke, i, j);
        }
        level = smoke + i;
        if (level[4] < 0x40) {
            level[4]++;
        }
    }
}

RODATA_FILE(03);
void func_801022BC();

typedef struct {
    u8 pad0[4];
    u8 frame, step;
    s16 timer;
    u8 pad8[8];
} Spark_80108794;

typedef struct {
    u8 delay;
    u8 pad1[3];
    u8 heat[6];
    u8 padA[10];
    Spark_80108794 sparks[6][8];
} Jets_80108794;

typedef struct {
    u8 pad0[0xC];
    u8 left, right;
} Switches_80108794;

/* Runs six jets, three on each side. A jet whose switch bit is on grows hotter
   up to 0x40 and draws one spark for every eight steps of heat; when it is
   switched off its heat falls to 7 and its sparks are cleared. */
void func_80101E74(void *arg, void *arg1) {
    Switches_80108794 *switches = arg;
    Jets_80108794 *jets = arg1;
    u8 on = 0;
    u8 i;
    u8 j;
    u8 count;
    Spark_80108794 *spark;

    for (i = 0; i < 6; i++) {
        jets->delay = i < 3 ? 1 : 2;
        switch (i) {
        case 0:
            on = switches->left & 1;
            break;
        case 1:
            on = (switches->left >> 1) & 1;
            break;
        case 2:
            on = (switches->left >> 2) & 1;
            break;
        case 3:
            on = switches->right & 1;
            break;
        case 4:
            on = (switches->right >> 1) & 1;
            break;
        case 5:
            on = (switches->right >> 2) & 1;
            break;
        }
        if (on) {
            count = jets->heat[i] >> 3;
            for (j = 0; j < count; j++) {
                ((void (*)(void *, s32, s32))func_801022BC)(jets, i, j);
            }
            if (jets->heat[i] < 0x40) {
                jets->heat[i]++;
            }
        } else if (jets->heat[i] >= 8) {
            jets->heat[i] = 7;
            for (j = 0; j < 8; j++) {
                spark = &jets->sparks[i][j];
                spark->frame = 0;
                spark->step = 0;
                spark->timer = 0;
            }
        }
    }
}

typedef struct { u8 pad0[4]; u8 a, b; s16 c; u8 pad8[8]; } Slot_80108958;
typedef struct {
    u8 pad0[3];
    u8 count;
    u8 level[0x10];
} Work_80108958;
typedef struct { u8 pad0[0xC]; u8 buttons; } Input_80108958;
#define WORK_80108958 ((Work_80108958 *)arg1)

/* For each row whose bit is set in the input, updates its active slots and
   raises its level; a row whose bit is clear drops back and is wiped. */
void func_80102038(void *arg, u8 *arg1) {
    u8 on = 0;
    u8 i;
    u8 j;
    u8 n;
    Slot_80108958 *slot;

    for (i = 0; i < WORK_80108958->count; i++) {
        switch (i) {
        case 0: on = ((Input_80108958 *)arg)->buttons & 1; break;
        case 1: on = (((Input_80108958 *)arg)->buttons >> 1) & 1; break;
        case 2: on = (((Input_80108958 *)arg)->buttons >> 2) & 1; break;
        case 3: on = (((Input_80108958 *)arg)->buttons >> 3) & 1; break;
        case 4: on = (((Input_80108958 *)arg)->buttons >> 4) & 1; break;
        case 5: on = (((Input_80108958 *)arg)->buttons >> 5) & 1; break;
        }
        if (on) {
            n = WORK_80108958->level[i] >> 3;
            for (j = 0; j < n; j++) {
                ((void (*)(void *, s32, s32))func_801022BC)(arg1, i, j);
            }
            if (WORK_80108958->level[i] < 0x40) {
                WORK_80108958->level[i]++;
            }
        } else if (WORK_80108958->level[i] >= 8) {
            WORK_80108958->level[i] = 7;
            for (j = 0; j < 8; j++) {
                slot = (Slot_80108958 *)(arg1 + ((i << 7) + 0x14) + (j << 4));
                slot->a = 0;
                slot->b = 0;
                slot->c = 0;
            }
        }
    }
}
#undef WORK_80108958

typedef struct { u8 pad0[4]; u8 length[8]; s32 ticks; } Trails_80108B14;

/* Draws each of six growing trails and lengthens them. */
void func_801021F4(s32 unused, u8 *trail) {
    u8 i;
    u8 j;
    u32 count;

    for (i = 0; i < 6; i++) {
        j = 0;
        if (((Trails_80108B14 *)trail)->length[i] >> 3) {
            count = ((Trails_80108B14 *)trail)->length[i] >> 3;
            do {
                func_801022BC(trail, i, j);
                j++;
            } while (j < count);
        }
        if (((Trails_80108B14 *)trail)->length[i] < 0x40) {
            ((Trails_80108B14 *)trail)->length[i]++;
        }
    }
    *(s32 *)(trail + 0xC) += 1;
}

/* Two-stage draw: the first handler gets the actor and the slot pointer; the second runs when bit slot of byte 1 is set. */
extern s32 (*D_8011AF24[])();
extern s32 (*D_8011AF38[])();

void func_801022BC(u8 *arg0, s32 arg1, s32 arg2) {
    u8 *s2;
    s32 s0;

    s0 = arg1 & 0xFF;
    s2 = arg0 + ((s0 << 7) + 0x14) + ((arg2 & 0xFF) << 4);
    D_8011AF24[(s8)arg0[0]](arg0, s2);
    if (((s32)arg0[1] >> s0) & 1) {
        D_8011AF38[(s8)arg0[0xB]](s2, *(s32 *)(arg0 + 0x10));
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80102368);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80102470);
extern int rand(void);
typedef struct { u16 x, y, z; } Point_80108EB8;
typedef struct {
    Point_80108EB8 *origin;
    u8 state, frame;
    s16 life;
    u16 size, x, y, z;
} Spark_80108EB8;

/* Spawns a spark beside its origin, then drifts it with random jitter. */
void func_80102598(s32 unused, Spark_80108EB8 *spark) {
    s16 r = rand();
    u16 life;

    if (spark->state == 0) {
        spark->state++;
        spark->life = 0x40 - (r & 7);
        spark->size = 0xC4 - ((r >> 2) & 7);
        spark->frame = 0;
        spark->x = spark->origin->x + ((r >> 4) & 0x3F);
        spark->y = spark->origin->y;
        spark->z = spark->origin->z - ((r >> 6) & 0x3F);
    } else {
        life = spark->life - 1;
        spark->frame++;
        spark->life = life;
        spark->size += 3;
        spark->x += 0xC;
        spark->x += r & 7;
        spark->y -= 0xC;
        spark->y -= (r >> 2) & 7;
        spark->z += 0x10;
        spark->z += (r >> 4) & 7;
        if (spark->life == 0) {
            spark->state = 0;
        }
    }
}

/* Rising spark. A fresh spark starts near its origin with a random life and
 * size; a live one drifts up, grows, and frees its slot when life runs out. */
void func_801026C0(s32 unused, Spark_80108EB8 *spark) {
    s16 r = rand();

    if (spark->state == 0) {
        spark->state++;
        spark->life = 0x40 - (r & 7);
        spark->size = 0x40 - ((r >> 2) & 7);
        spark->frame = 0;
        spark->x = spark->origin->x - ((r >> 4) & 0x1F);
        spark->y = spark->origin->y;
        spark->z = spark->origin->z - ((r >> 6) & 0x1F);
    } else {
        spark->frame += 2;
        spark->life--;
        spark->size += 2;
        spark->y -= 8;
        spark->y -= r & 7;
        if (spark->life == 0) {
            spark->state = 0;
        }
    }
}

void func_801027B0(void *arg0, void *arg1) {
    s32 randomValue;
    s32 bits;
    s32 step;
    u8 oldStep;

    randomValue = rand();
    oldStep = M2C_FIELD(arg1, u8 *, 4);
    step = oldStep & 0xFF;
    if (step == 0) {
        M2C_FIELD(arg1, u8 *, 4) = (u8) (oldStep + 1);
        bits = randomValue << 0x10;
        M2C_FIELD(arg1, s16 *, 6) = (u16) (0x40 - (randomValue & 3));
        M2C_FIELD(arg1, s16 *, 8) = (s16) (7 - ((bits >> 0x12) & 1));
        M2C_FIELD(arg1, u8 *, 5) = 0U;
        M2C_FIELD(arg1, s16 *, 0xA) = (s16) (M2C_FIELD(M2C_FIELD(arg1, void **, 0), u16 *, 0) - ((bits >> 0x14) & 3));
        M2C_FIELD(arg1, u16 *, 0xC) = (u16) (M2C_FIELD(M2C_FIELD(arg1, void **, 0), u16 *, 2) - ((bits >> 0x16) & 3));
        M2C_FIELD(arg1, s16 *, 0xE) = (s16) (M2C_FIELD(M2C_FIELD(arg1, void **, 0), u16 *, 4) - ((bits >> 0x18) & 3));
        return;
    } else if (step == 1) {
        M2C_FIELD(arg1, u8 *, 5) = (u8) (M2C_FIELD(arg1, u8 *, 5) + 1);
        M2C_FIELD(arg1, s16 *, 6) = (u16) (M2C_FIELD(arg1, s16 *, 6) - 1);
        M2C_FIELD(arg1, u16 *, 0xC) = (u16) (M2C_FIELD(arg1, u16 *, 0xC) - 1);
        if ((s16) M2C_FIELD(arg1, s16 *, 6) == 0) {
            if (M2C_FIELD(arg0, s32 *, 0xC) >= 0x12D) {
                M2C_FIELD(arg1, u8 *, 4) = 2U;
                return;
            }
            M2C_FIELD(arg1, u8 *, 4) = 0U;
        } else {
            return;
        }
    }
}

s32 *func_8002D464();

/* Queues a primitive record built from the actor's settings. */
void func_801028D0(u8 *actor, s32 colour) {
    s32 *record = func_8002D464();

    record[1] = colour - actor[5] * 0x10101;
    record[2] = *(u16 *)(actor + 0xA) | (*(s16 *)(actor + 0xC) << 16);
    record[4] = *(s16 *)(actor + 0xE);
    record[7] = 0x1F40;
    record[3] = 0x3D480040;
    record[5] = 0x4E005F;
    record[9] = 0x1F5F;
    record[6] = *(u16 *)(actor + 8);
    record[8] = 8;
}

extern u8 D_8011AF44[];
s32 *func_8002D464();
    s32 y;

/* Draw the particle's 32-pixel animation frame, fading with its age. */
void func_80102974(u8 *part, s32 color) {
    s32 u = D_8011AF44[(s16)M2C_FIELD(part, u16 *, 6) >> 2];
    s32 *prim = func_8002D464();
    s32 y;

    prim[1] = color - part[5] * 0x10101;
    y = M2C_FIELD(part, s16 *, 0xC) << 16;
    prim[2] = M2C_FIELD(part, u16 *, 0xA) | y;
    prim[4] = M2C_FIELD(part, s16 *, 0xE);
    prim[3] = u | 0x3D480000;
    prim[5] = (u + 0x1F) | 0x4E0000;
    prim[7] = u | 0x1F00;
    prim[9] = (u + 0x1F) | 0x1F00;
    prim[6] = M2C_FIELD(part, u16 *, 8);
    prim[8] = 8;
}

/* Builds the textured primitive for one glyph-like sprite record. */
void func_80102A44(u8 *record, s32 color) {
    s32 *prim;
    s32 uv;

    if (record[4] < 2) {
        uv = D_8011AF44[*(s16 *)(record + 6) >> 2];
        prim = func_8002D464();
        prim[1] = color - record[5] * 0x10101;
        prim[2] = *(u16 *)(record + 0xA) | (*(s16 *)(record + 0xC) << 16);
        prim[4] = *(s16 *)(record + 0xE);
        prim[3] = uv | 0x3D480000;
        prim[5] = (uv + 0x1F) | 0x2E0000;
        prim[7] = uv | 0x1F00;
        prim[9] = (uv + 0x1F) | 0x1F00;
        prim[6] = *(u16 *)(record + 8);
        prim[8] = 8;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80102B28);
RODATA_FILE(04);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80102D3C);

void func_80102FD8(u8 *work) {
    D_8011B028[work[0x9]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80103014);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80103084);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80103108);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801033E4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80103520);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801036B4);
M2C_UNK func_8003648C(s32, void *);
M2C_UNK func_80104900(void *, void *);
extern s32 (*D_8011B044[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801036EC(void *arg0, void *arg1) {
    func_8003648C(arg1 + 0x30, arg0);
    D_8011B044[M2C_FIELD(arg0, u8 *, 0xA)](arg0, arg1);
    if (M2C_FIELD(arg0, u8 *, 0xAC) == 1) {
        M2C_FIELD(arg1, u16 *, 4) = (u16) (M2C_FIELD(arg1, u16 *, 4) & 0xFFF7);
    }
    if (M2C_FIELD(arg1, u16 *, 4) & 8) {
        if (!(M2C_FIELD(arg1, u16 *, 0xA) & 3)) {
            func_80104900(arg0, arg1);
        }
        M2C_FIELD(arg1, u16 *, 0xA) = (u16) (M2C_FIELD(arg1, u16 *, 0xA) + 1);
        return;
    }
    M2C_FIELD(arg1, u16 *, 0xA) = 0U;
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801037B4);
RODATA_FILE(05);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801039E0);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80103E6C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010421C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80104498);
/* Takes a hit: lowers the actor's health and plays the hit or block sound. */
void func_8010483C(u8 *actor, u8 *body) {
    s32 damage = *(s32 *)(body + 0x28) & 0xFFFFFF;

    if (damage != 0) {
        if (*(s32 *)(body + 0x28) & 0x18000000) {
            *(u16 *)(actor + 0xB2) = *(u16 *)(actor + 0x6E);
            *(u16 *)(actor + 0x6E) -= damage;
            if (*(s16 *)(actor + 0x6E) <= 0) {
                *(u16 *)(body + 4) = (*(u16 *)(body + 4) & 0xFFF5) | 0x11;
            }
            Sound_call2(0xA0, actor + 0x14);
            *(s16 *)(actor + 0x15E) = 0x7FFF;
        } else {
            Sound_call2(0xA3, actor + 0x14);
        }
        *(u16 *)(body + 4) |= 4;
    } else {
        *(u16 *)(body + 4) &= 0xFFFB;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80104900);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80104B34);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80104BBC);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80104D78);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80104F38);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80104F98);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801050C8);
/* Fades the flash down and moves it. */
void func_8010526C(u8 *actor) {
    u8 *parent = *(u8 **)(actor + 0x2C);
    s8 step;
    s32 level;

    if (--*(s8 *)(actor + 0xD) == 0 || parent[8] == 2) {
        actor[0xD] = 0;
        actor[8]++;
    }
    step = *(s8 *)(actor + 0xF);
    level = *(s8 *)(actor + 0xD);
    *(s32 *)(actor + 0x18) = level + (level << 8) + (level << 16) + 0x2E000000;
    *(u16 *)(actor + 0x24) += step;
    *(u16 *)(actor + 0x1E) += *(s32 *)(actor + 0x28);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801052F8);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010532C);

void func_8010534C(u8 *work) {
    D_8011B0AC[work[0x8]](work);
}

/* Every eighth tick, throw a randomised debris piece and step it forward. */
void func_80105388(u8 *work) {
    s32 unused[1];
    s32 i;
    u8 *part;

    if (++work[0xB] == 8) {
        part = func_80031618();
        if (part != NULL) {
            part[0] = 1;
            part[3] = 1;
            part[6] = work[6];
            part[0xC] = 0;
            part[0xD] = (rand() & 7) * 2 + 0x40;
            M2C_FIELD(part, u16 *, 0x1C) = M2C_FIELD(work, u16 *, 0x1C) + (rand() & 0xF);
            M2C_FIELD(part, u16 *, 0x1E) = M2C_FIELD(work, u16 *, 0x1E);
            M2C_FIELD(part, u16 *, 0x20) = M2C_FIELD(work, u16 *, 0x20) + (rand() & 0xF);
            M2C_FIELD(part, s32 *, 0x14) = 0x3D48004E;
            part[0x22] = ((rand() & 3) << 5) + 0x20;
            part[0x23] = 0;
            M2C_FIELD(part, s16 *, 0x24) = (s8)work[0xE];
            part[0xF] = work[0xF];
            M2C_FIELD(part, s32 *, 0x28) = M2C_FIELD(work, s32 *, 0x28);
            M2C_FIELD(part, u8 **, 0x2C) = work;
            for (i = 0; i < M2C_FIELD(work, u16 *, 0x26); i++) {
                func_8010534C(part);
            }
            M2C_FIELD(work, u16 *, 0x26) = 0;
            work[0xB] = rand() & 3;
        }
    }
}

void func_80031988(void *work);
void func_80105388(u8 *work);

/* Kind 1 has its own update. Other kinds update until step 2 closes them. */
void func_801054D0(u8 *work) {
    if (work[0x3] == 1) {
        func_8010534C(work);
    } else if (work[0x8] != 2) {
        func_80105388(work);
    } else {
        func_80031988(work);
    }
}

/* Allocates an effect object at the given position and pre-runs it for a few frames. */
M2C_UNK func_80105530(M2C_UNK *position, M2C_UNK type, M2C_UNK variant, M2C_UNK frames, s32 param, s32 flag) {
    s16 count = frames;
    u8 enable = flag;
    s32 pad[1];
    s32 i;
    u8 *work = func_80031618();

    if (work != NULL) {
        work[0] = 1;
        work[2] = 0;
        work[3] = 0;
        work[0xC] = 0;
        work[0xE] = type;
        work[0xF] = variant;
        *(u16 *)(work + 0x1C) = ((u16 *)position)[0];
        *(u16 *)(work + 0x1E) = ((u16 *)position)[1];
        *(u16 *)(work + 0x20) = ((u16 *)position)[2];
        *(s16 *)(work + 0x26) = count;
        if (enable != 0) {
            work[6] |= 0x20;
        } else {
            work[6] &= 0xDF;
        }
        *(s32 *)(work + 0x28) = param;
        for (i = 0; i < count; i++) {
            func_80105388(work);
        }
    }
    return (M2C_UNK)work;
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80105638);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80105830);
RODATA_FILE(06);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80105A0C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80105CF8(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s16 *, 0x94) = (s16) (arg1 & 0x3FF);
}

/* Calls the handler selected by byte 3, passing the actor and its sub-block at 0x88. */
extern s32 (*D_8011B4FC[])();

void func_80105D04(u8 *actor) {
    D_8011B4FC[actor[3]](actor, actor + 0x88);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80105D40);
void func_80106120(u8 *, s32, s32);
typedef struct { u8 pad[3]; u8 length[9]; } W4Trails;

/* Draws and grows each of the nine trails. */
void func_80105EC8(s32 unused, u8 *trail) {
    u8 i;
    u8 j;
    u32 count;

    for (i = 0; i < 9; i++) {
        j = 0;
        if (((W4Trails *)trail)->length[i] >> 3) {
            count = ((W4Trails *)trail)->length[i] >> 3;
            do {
                func_80106120(trail, i, j);
                j++;
            } while (j < count);
        }
        if (((W4Trails *)trail)->length[i] < 0x40) {
            ((W4Trails *)trail)->length[i]++;
        }
    }
    (*(u16 *)(trail + 0x12))++;
}

typedef struct { u8 pad[3]; u8 length[9]; } W4TrailsB;

/* Draws and grows each of the nine trails. */
void func_80105F90(s32 unused, u8 *trail) {
    u8 i;
    u8 j;
    u32 count;

    for (i = 0; i < 9; i++) {
        j = 0;
        if (((W4TrailsB *)trail)->length[i] >> 3) {
            count = ((W4TrailsB *)trail)->length[i] >> 3;
            do {
                func_80106120(trail, i, j);
                j++;
            } while (j < count);
        }
        if (((W4TrailsB *)trail)->length[i] < 0x40) {
            ((W4TrailsB *)trail)->length[i]++;
        }
    }
    (*(u16 *)(trail + 0x12))++;
}

typedef struct { u8 pad[3]; u8 length[9]; } W4TrailsC;

/* Draws and grows each of the nine trails. */
void func_80106058(s32 unused, u8 *trail) {
    u8 i;
    u8 j;
    u32 count;

    for (i = 0; i < 7; i++) {
        j = 0;
        if (((W4TrailsC *)trail)->length[i] >> 3) {
            count = ((W4TrailsC *)trail)->length[i] >> 3;
            do {
                func_80106120(trail, i, j);
                j++;
            } while (j < count);
        }
        if (((W4TrailsC *)trail)->length[i] < 0x40) {
            ((W4TrailsC *)trail)->length[i]++;
        }
    }
    (*(u16 *)(trail + 0x12))++;
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80106120);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801061CC);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801062CC);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801063D8);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801064E4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80106618);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80106760);

/* Queues a primitive record built from the actor's settings. */
void func_80106848(u8 *actor, s32 colour) {
    s32 *record = func_8002D464();

    record[1] = colour - actor[5] * 0x10101;
    record[2] = *(u16 *)(actor + 0xA) | (*(s16 *)(actor + 0xC) << 16);
    record[4] = *(s16 *)(actor + 0xE);
    record[7] = 0x1F40;
    record[3] = 0x3D480040;
    record[5] = 0x4E005F;
    record[9] = 0x1F5F;
    record[6] = *(u16 *)(actor + 8);
    record[8] = 8;
}

extern u8 D_8011B534[];
    s32 y;

/* Draw the particle's 32-pixel animation frame, fading with its age. */
void func_801068EC(u8 *part, s32 color) {
    s32 u = D_8011B534[(s16)M2C_FIELD(part, u16 *, 6) >> 2];
    s32 *prim = func_8002D464();
    s32 y;

    prim[1] = color - part[5] * 0x10101;
    y = M2C_FIELD(part, s16 *, 0xC) << 16;
    prim[2] = M2C_FIELD(part, u16 *, 0xA) | y;
    prim[4] = M2C_FIELD(part, s16 *, 0xE);
    prim[3] = u | 0x3D480000;
    prim[5] = (u + 0x1F) | 0x4E0000;
    prim[7] = u | 0x1F00;
    prim[9] = (u + 0x1F) | 0x1F00;
    prim[6] = M2C_FIELD(part, u16 *, 8);
    prim[8] = 8;
}

/* Builds the textured primitive for one glyph-like sprite record. */
void func_801069BC(u8 *record, s32 color) {
    s32 *prim;
    s32 uv;

    if (record[4] < 2) {
        uv = D_8011B534[*(s16 *)(record + 6) >> 2];
        prim = func_8002D464();
        prim[1] = color - record[5] * 0x10101;
        prim[2] = *(u16 *)(record + 0xA) | (*(s16 *)(record + 0xC) << 16);
        prim[4] = *(s16 *)(record + 0xE);
        prim[3] = uv | 0x3D480000;
        prim[5] = (uv + 0x1F) | 0x4e0000;
        prim[7] = uv | 0x1F00;
        prim[9] = (uv + 0x1F) | 0x1F00;
        prim[6] = *(u16 *)(record + 8);
        prim[8] = 8;
    }
}

    s32 y;

/* Draw the particle's 32-pixel animation frame, fading with its age. */
void func_80106AA0(u8 *part, s32 color) {
    s32 u = D_8011B534[(s16)M2C_FIELD(part, u16 *, 6) >> 2];
    s32 *prim = func_8002D464();
    s32 y;

    prim[1] = color - part[5] * 0x10101;
    y = M2C_FIELD(part, s16 *, 0xC) << 16;
    prim[2] = M2C_FIELD(part, u16 *, 0xA) | y;
    prim[4] = M2C_FIELD(part, s16 *, 0xE);
    prim[3] = u | 0x3D480000;
    prim[5] = (u + 0x1F) | 0x4E0000;
    prim[7] = u | 0x1F00;
    prim[9] = (u + 0x1F) | 0x1F00;
    prim[6] = M2C_FIELD(part, u16 *, 8);
    prim[8] = 8;
}

RODATA_FILE(07);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80106B70);

extern s32 D_8011B5A4[];

void func_80106E94(s32 unused, s8 *entry, s32 index) {
    entry[0xE] = 0;
    entry[0xC] = 0;
    entry[0xD] = -1;
    *(s32 *)(entry + 4) = D_8011B5A4[index];
}

extern s32 D_8011B5B4[];

void func_80106EBC(s32 unused, s8 *entry, s32 index) {
    entry[0x11] = 0;
    entry[0xF] = 0;
    entry[0x10] = -1;
    *(s32 *)(entry + 8) = D_8011B5B4[index];
}

s32 func_8002D404(s32, s32, s32, s32);
void func_8002D320(void *, s32, s32);

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_80106EE4(u8 *actor, FaceAnim *face) {
    s8 next;

    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[0].index = 0;
        } else {
            face->track[0].index++;
        }
    }
    face->track[0].frame = face->frames[0][face->track[0].index];
    if (face->track[0].frame != face->track[0].prevFrame) {
        func_8002D320(*(void **)(actor + 0x88), 0x110010,
                      func_8002D404(face->track[0].frame, 0x33, 0x37, 5));
    }
    face->track[0].prevFrame = face->track[0].frame;

    next = face->frames[1][face->track[1].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[1].index = 0;
        } else {
            face->track[1].index++;
        }
    }
    face->track[1].frame = face->frames[1][face->track[1].index];
    if (face->track[1].frame != face->track[1].prevFrame) {
        func_8002D320(*(void **)(actor + 0x88), 0x130012,
                      func_8002D404(face->track[1].frame, 0x33, 0x37, 5));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

RODATA_FILE(08);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010702C);

extern s32 D_8011B5F8[];

void func_801072E0(s32 unused, s8 *entry, s32 index) {
    entry[0xE] = 0;
    entry[0xC] = 0;
    entry[0xD] = -1;
    *(s32 *)(entry + 4) = D_8011B5F8[index];
}

extern s32 D_8011B600[];

void func_80107308(s32 unused, s8 *entry, s32 index) {
    entry[0x11] = 0;
    entry[0xF] = 0;
    entry[0x10] = -1;
    *(s32 *)(entry + 8) = D_8011B600[index];
}

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_80107330(u8 *actor, FaceAnim *face) {
    s8 next;

    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[0].index = 0;
        } else {
            face->track[0].index++;
        }
    }
    face->track[0].frame = face->frames[0][face->track[0].index];
    if (face->track[0].frame != face->track[0].prevFrame) {
        func_8002D320(*(void **)(actor + 0x88), 0x110010,
                      func_8002D404(face->track[0].frame, 0x33, 0x37, 5));
    }
    face->track[0].prevFrame = face->track[0].frame;

    next = face->frames[1][face->track[1].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[1].index = 0;
        } else {
            face->track[1].index++;
        }
    }
    face->track[1].frame = face->frames[1][face->track[1].index];
    if (face->track[1].frame != face->track[1].prevFrame) {
        func_8002D320(*(void **)(actor + 0x88), 0x130012,
                      func_8002D404(face->track[1].frame, 0x33, 0x37, 5));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

extern s32 D_8011B618[];

/* Start the numbered animation from its first frame. */
void func_80107478(u8 *anim, s32 index) {
    anim[4] = 0;
    *(s32 *)(anim + 8) = D_8011B618[index];
    anim[5] = 0;
}

extern s32 D_8011B63C[];

/* Start the numbered animation from its first frame. */
void func_80107498(u8 *anim, s32 index) {
    anim[6] = 0;
    *(s32 *)(anim + 12) = D_8011B63C[index];
    anim[7] = 0;
}

/* Step the actor's two texture-animation tracks and upload changed cells. */
void func_801074B8(u8 *actor, u8 *track) {
    s8 wait0;
    s8 wait1;

    wait0 = M2C_FIELD(track, s8 *, 0x5);
    if (wait0 == 0) {
        if (M2C_FIELD(track, s8 * *, 0x8)[M2C_FIELD(track, s8 *, 0x4)] != 0x7E) {
            if (M2C_FIELD(track, s8 * *, 0x8)[M2C_FIELD(track, s8 *, 0x4)] == 0x7F) {
                M2C_FIELD(track, s8 *, 0x4) = 0;
            }
            func_8002D320(M2C_FIELD(actor, void * *, 0x88), 0x110010, func_8002D404(M2C_FIELD(track, s8 * *, 0x8)[M2C_FIELD(track, s8 *, 0x4)], 0x33, 0x37, 5));
            M2C_FIELD(track, s8 *, 0x5) = M2C_FIELD(track, u8 * *, 0x8)[M2C_FIELD(track, s8 *, 0x4) + 1];
            M2C_FIELD(track, s8 *, 0x4) += 2;
        }
    } else {
        M2C_FIELD(track, s8 *, 0x5) = wait0 - 1;
    }
    wait1 = M2C_FIELD(track, s8 *, 0x7);
    if (wait1 == 0) {
        if (M2C_FIELD(track, s8 * *, 0xC)[M2C_FIELD(track, s8 *, 0x6)] != 0x7E) {
            if (M2C_FIELD(track, s8 * *, 0xC)[M2C_FIELD(track, s8 *, 0x6)] == 0x7F) {
                M2C_FIELD(track, s8 *, 0x6) = 0;
            }
            func_8002D320(M2C_FIELD(actor, void * *, 0x88), 0x130012, func_8002D404(M2C_FIELD(track, s8 * *, 0xC)[M2C_FIELD(track, s8 *, 0x6)], 0x33, 0x37, 5));
            M2C_FIELD(track, s8 *, 0x7) = M2C_FIELD(track, u8 * *, 0xC)[M2C_FIELD(track, s8 *, 0x6) + 1];
            M2C_FIELD(track, s8 *, 0x6) += 2;
        }
    } else {
        M2C_FIELD(track, s8 *, 0x7) = wait1 - 1;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010761C);
extern void (*D_8011B648[])(u8 *);

/* Runs the current step, then updates the actor and its face. */
void func_8010787C(u8 *actor) {
    WideFaceAnim *face = (WideFaceAnim *)(actor + 0x4E0);

    D_8011B648[actor[9]](actor);
    if (*(s8 *)(actor + 0xD) == 0) {
        func_80032488((UpdateActor *)actor);
    }
    func_80107AEC(actor, face);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801078F0);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80107970);

extern s32 D_8011B700[];
extern s32 D_8011B71C[];

/* Resets both channels and selects their scripts by index. */
void func_80107AA4(s32 unused, ChannelPair *channels, s32 index) {
    channels->first.timer = 0;
    channels->first.step = 0;
    channels->second.timer = 0;
    channels->second.step = 0;
    channels->second.current = -1;
    channels->first.current = -1;
    channels->firstScript = D_8011B700[index];
    channels->secondScript = D_8011B71C[index];
}

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_80107AEC(u8 *actor, WideFaceAnim *face) {
    s16 next;

    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x3FFF) {
        if (next == 0x7FFF) {
            face->track[0].index = 0;
        } else {
            face->track[0].index++;
        }
    }
    face->track[0].frame = face->frames[0][face->track[0].index];
    if (face->track[0].frame != face->track[0].prevFrame) {
        func_8002D320(*(void **)(actor + 0x88), 0x110010,
                      func_8002D404(face->track[0].frame, 0x33, 0x37, 5));
    }
    face->track[0].prevFrame = face->track[0].frame;

    next = face->frames[1][face->track[1].index + 1];
    if (next != 0x3FFF) {
        if (next == 0x7FFF) {
            face->track[1].index = 0;
        } else {
            face->track[1].index++;
        }
    }
    face->track[1].frame = face->frames[1][face->track[1].index];
    if (face->track[1].frame != face->track[1].prevFrame) {
        func_8002D320(*(void **)(actor + 0x88), 0x130012,
                      func_8002D404(face->track[1].frame, 0x33, 0x37, 5));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80107C38);

extern s32 D_8011B774[];

void func_80107EA8(s32 unused, s8 *entry, s32 index) {
    entry[0xE] = 0;
    entry[0xC] = 0;
    entry[0xD] = -1;
    *(s32 *)(entry + 4) = D_8011B774[index];
}

extern s32 D_8011B780[];

void func_80107ED0(s32 unused, s8 *entry, s32 index) {
    entry[0x11] = 0;
    entry[0xF] = 0;
    entry[0x10] = -1;
    *(s32 *)(entry + 8) = D_8011B780[index];
}

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_80107EF8(u8 *actor, FaceAnim *face) {
    s8 next;

    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[0].index = 0;
        } else {
            face->track[0].index++;
        }
    }
    face->track[0].frame = face->frames[0][face->track[0].index];
    if (face->track[0].frame != face->track[0].prevFrame) {
        func_8002D320(*(void **)(actor + 0x88), 0x10000F,
                      func_8002D404(face->track[0].frame, 0x33, 0x37, 5));
    }
    face->track[0].prevFrame = face->track[0].frame;

    next = face->frames[1][face->track[1].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[1].index = 0;
        } else {
            face->track[1].index++;
        }
    }
    face->track[1].frame = face->frames[1][face->track[1].index];
    if (face->track[1].frame != face->track[1].prevFrame) {
        func_8002D320(*(void **)(actor + 0x88), 0x120011,
                      func_8002D404(face->track[1].frame, 0x33, 0x37, 5));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80108040);

extern s32 D_8011B7F4[];

void func_8010832C(s32 unused, s8 *entry, s32 index) {
    entry[0xE] = 0;
    entry[0xC] = 0;
    entry[0xD] = -1;
    *(s32 *)(entry + 4) = D_8011B7F4[index];
}

extern s32 D_8011B804[];

void func_80108354(s32 unused, s8 *entry, s32 index) {
    entry[0x11] = 0;
    entry[0xF] = 0;
    entry[0x10] = -1;
    *(s32 *)(entry + 8) = D_8011B804[index];
}

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_8010837C(u8 *actor, FaceAnim *face) {
    s8 next;

    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[0].index = 0;
        } else {
            face->track[0].index++;
        }
    }
    face->track[0].frame = face->frames[0][face->track[0].index];
    if (face->track[0].frame != face->track[0].prevFrame) {
        func_8002D320(*(void **)(actor + 0x88), 0x10000F,
                      func_8002D404(face->track[0].frame, 0x33, 0x37, 5));
    }
    face->track[0].prevFrame = face->track[0].frame;

    next = face->frames[1][face->track[1].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[1].index = 0;
        } else {
            face->track[1].index++;
        }
    }
    face->track[1].frame = face->frames[1][face->track[1].index];
    if (face->track[1].frame != face->track[1].prevFrame) {
        func_8002D320(*(void **)(actor + 0x88), 0x120011,
                      func_8002D404(face->track[1].frame, 0x33, 0x37, 5));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

extern s32 D_8011B820[];

/* Start the numbered animation from its first frame. */
void func_801084C4(u8 *anim, s32 index) {
    anim[4] = 0;
    *(s32 *)(anim + 8) = D_8011B820[index];
    anim[5] = 0;
}

extern s32 D_8011B83C[];

/* Start the numbered animation from its first frame. */
void func_801084E4(u8 *anim, s32 index) {
    anim[6] = 0;
    *(s32 *)(anim + 12) = D_8011B83C[index];
    anim[7] = 0;
}

/* Step the actor's two texture-animation tracks and upload changed cells. */
void func_80108504(u8 *actor, u8 *track) {
    s8 wait0;
    s8 wait1;

    wait0 = M2C_FIELD(track, s8 *, 0x5);
    if (wait0 == 0) {
        if (M2C_FIELD(track, s8 * *, 0x8)[M2C_FIELD(track, s8 *, 0x4)] != 0x7E) {
            if (M2C_FIELD(track, s8 * *, 0x8)[M2C_FIELD(track, s8 *, 0x4)] == 0x7F) {
                M2C_FIELD(track, s8 *, 0x4) = 0;
            }
            func_8002D320(M2C_FIELD(actor, void * *, 0x88), 0x10000f, func_8002D404(M2C_FIELD(track, s8 * *, 0x8)[M2C_FIELD(track, s8 *, 0x4)], 0x33, 0x37, 5));
            M2C_FIELD(track, s8 *, 0x5) = M2C_FIELD(track, u8 * *, 0x8)[M2C_FIELD(track, s8 *, 0x4) + 1];
            M2C_FIELD(track, s8 *, 0x4) += 2;
        }
    } else {
        M2C_FIELD(track, s8 *, 0x5) = wait0 - 1;
    }
    wait1 = M2C_FIELD(track, s8 *, 0x7);
    if (wait1 == 0) {
        if (M2C_FIELD(track, s8 * *, 0xC)[M2C_FIELD(track, s8 *, 0x6)] != 0x7E) {
            if (M2C_FIELD(track, s8 * *, 0xC)[M2C_FIELD(track, s8 *, 0x6)] == 0x7F) {
                M2C_FIELD(track, s8 *, 0x6) = 0;
            }
            func_8002D320(M2C_FIELD(actor, void * *, 0x88), 0x120011, func_8002D404(M2C_FIELD(track, s8 * *, 0xC)[M2C_FIELD(track, s8 *, 0x6)], 0x33, 0x37, 5));
            M2C_FIELD(track, s8 *, 0x7) = M2C_FIELD(track, u8 * *, 0xC)[M2C_FIELD(track, s8 *, 0x6) + 1];
            M2C_FIELD(track, s8 *, 0x6) += 2;
        }
    } else {
        M2C_FIELD(track, s8 *, 0x7) = wait1 - 1;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80108668);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80108864);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80108998);
extern u8 Scene_work[];
extern void (*D_8011B844[])(UpdateActor *, u8 *, u8 *);
/* Updates an actor: saves its pose, runs its routine, its face and its animation. */
void func_80108A28(UpdateActor *actor) {
    u8 *face;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    actor->prevAction = actor->action;
    face = (u8 *)actor + 0x4E0;
    D_8011B844[actor->routine](actor, Scene_work, face);
    func_801091EC((u8 *)actor, (FaceAnim *)face);
    if (actor->action != actor->prevAction) {
        func_800322A8(actor, actor->action, *(s16 *)((u8 *)actor + 0x4E2));
    } else {
        func_80032488(actor);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80108B28);
RODATA_FILE(09);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80108BD4);

extern s32 D_8011B954[];

void func_8010919C(s32 unused, s8 *entry, s32 index) {
    entry[0xE] = 0;
    entry[0xC] = 0;
    entry[0xD] = -1;
    *(s32 *)(entry + 4) = D_8011B954[index];
}

extern s32 D_8011B978[];

void func_801091C4(s32 unused, s8 *entry, s32 index) {
    entry[0x11] = 0;
    entry[0xF] = 0;
    entry[0x10] = -1;
    *(s32 *)(entry + 8) = D_8011B978[index];
}

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_801091EC(u8 *actor, FaceAnim *face) {
    s8 next;

    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[0].index = 0;
        } else {
            face->track[0].index++;
        }
    }
    face->track[0].frame = face->frames[0][face->track[0].index];
    if (face->track[0].frame != face->track[0].prevFrame) {
        func_8002D320(*(void **)(actor + 0x88), 0x110010,
                      func_8002D404(face->track[0].frame, 0x2A, 0x40, 6));
    }
    face->track[0].prevFrame = face->track[0].frame;

    next = face->frames[1][face->track[1].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[1].index = 0;
        } else {
            face->track[1].index++;
        }
    }
    face->track[1].frame = face->frames[1][face->track[1].index];
    if (face->track[1].frame != face->track[1].prevFrame) {
        func_8002D320(*(void **)(actor + 0x88), 0x130012,
                      func_8002D404(face->track[1].frame, 0x2A, 0x40, 6));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

RODATA_FILE(10);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80109334);

extern s32 D_8011BA68[];

void func_8010971C(s32 unused, s8 *entry, s32 index) {
    entry[0xE] = 0;
    entry[0xC] = 0;
    entry[0xD] = -1;
    *(s32 *)(entry + 4) = D_8011BA68[index];
}

extern s32 D_8011BA90[];

void func_80109744(s32 unused, s8 *entry, s32 index) {
    entry[0x11] = 0;
    entry[0xF] = 0;
    entry[0x10] = -1;
    *(s32 *)(entry + 8) = D_8011BA90[index];
}

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_8010976C(u8 *actor, FaceAnim *face) {
    s8 next;

    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[0].index = 0;
        } else {
            face->track[0].index++;
        }
    }
    face->track[0].frame = face->frames[0][face->track[0].index];
    if (face->track[0].frame != face->track[0].prevFrame) {
        func_8002D320(*(void **)(actor + 0x88), 0x110010,
                      func_8002D404(face->track[0].frame, 0x2A, 0x40, 6));
    }
    face->track[0].prevFrame = face->track[0].frame;

    next = face->frames[1][face->track[1].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[1].index = 0;
        } else {
            face->track[1].index++;
        }
    }
    face->track[1].frame = face->frames[1][face->track[1].index];
    if (face->track[1].frame != face->track[1].prevFrame) {
        func_8002D320(*(void **)(actor + 0x88), 0x130012,
                      func_8002D404(face->track[1].frame, 0x2A, 0x40, 6));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

extern s32 D_8011BACC[];

/* Start the numbered animation from its first frame. */
void func_801098B4(u8 *anim, s32 index) {
    anim[4] = 0;
    *(s32 *)(anim + 8) = D_8011BACC[index];
    anim[5] = 0;
}

extern s32 D_8011BAEC[];

/* Start the numbered animation from its first frame. */
void func_801098D4(u8 *anim, s32 index) {
    anim[6] = 0;
    *(s32 *)(anim + 12) = D_8011BAEC[index];
    anim[7] = 0;
}

/* Step the actor's two texture-animation tracks and upload changed cells. */
void func_801098F4(u8 *actor, u8 *track) {
    s8 wait0;
    s8 wait1;

    wait0 = M2C_FIELD(track, s8 *, 0x5);
    if (wait0 == 0) {
        if (M2C_FIELD(track, s8 * *, 0x8)[M2C_FIELD(track, s8 *, 0x4)] != 0x7E) {
            if (M2C_FIELD(track, s8 * *, 0x8)[M2C_FIELD(track, s8 *, 0x4)] == 0x7F) {
                M2C_FIELD(track, s8 *, 0x4) = 0;
            }
            func_8002D320(M2C_FIELD(actor, void * *, 0x88), 0x110010, func_8002D404(M2C_FIELD(track, s8 * *, 0x8)[M2C_FIELD(track, s8 *, 0x4)], 0x2A, 0x40, 6));
            M2C_FIELD(track, s8 *, 0x5) = M2C_FIELD(track, u8 * *, 0x8)[M2C_FIELD(track, s8 *, 0x4) + 1];
            M2C_FIELD(track, s8 *, 0x4) += 2;
        }
    } else {
        M2C_FIELD(track, s8 *, 0x5) = wait0 - 1;
    }
    wait1 = M2C_FIELD(track, s8 *, 0x7);
    if (wait1 == 0) {
        if (M2C_FIELD(track, s8 * *, 0xC)[M2C_FIELD(track, s8 *, 0x6)] != 0x7E) {
            if (M2C_FIELD(track, s8 * *, 0xC)[M2C_FIELD(track, s8 *, 0x6)] == 0x7F) {
                M2C_FIELD(track, s8 *, 0x6) = 0;
            }
            func_8002D320(M2C_FIELD(actor, void * *, 0x88), 0x130012, func_8002D404(M2C_FIELD(track, s8 * *, 0xC)[M2C_FIELD(track, s8 *, 0x6)], 0x2A, 0x40, 6));
            M2C_FIELD(track, s8 *, 0x7) = M2C_FIELD(track, u8 * *, 0xC)[M2C_FIELD(track, s8 *, 0x6) + 1];
            M2C_FIELD(track, s8 *, 0x6) += 2;
        }
    } else {
        M2C_FIELD(track, s8 *, 0x7) = wait1 - 1;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80109A58);
extern void (*D_8011BAF4[])(u8 *);

/* Runs the current step, then updates the actor and its face. */
void func_80109CA4(u8 *actor) {
    WideFaceAnim *face = (WideFaceAnim *)(actor + 0x4E0);

    D_8011BAF4[actor[9]](actor);
    if (*(s8 *)(actor + 0xD) == 0) {
        func_80032488((UpdateActor *)actor);
    }
    func_8010A3A8(actor, face);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80109D18);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80109E5C);
/* Runs the current motion step and picks the follow-up by the stage number. */
void func_80109F28(u8 *actor) {
    u8 *channels = actor + 0x4E0;

    if (actor[0xA] == 0) {
        func_800322A8(actor, 2, 0);
        func_8010A364((s32)actor, (void *)channels, 3);
        actor[0xD] = 0;
        actor[0xA]++;
    }
    switch (D_800C4C58) {
    case 0x19:
        func_8010A364((s32)actor, (void *)channels, 4);
        break;
    case 0x55:
        func_8010A364((s32)actor, (void *)channels, 5);
        break;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80109FD4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010A04C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010A168);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010A1B4);
extern s32 D_8011BC88[];

/* Restarts both animation channels on the same script. */
void func_8010A364(s32 unused, ChannelPair *channels, s32 index) {
    channels->second.current = -1;
    channels->first.current = -1;
    channels->first.timer = 0;
    channels->first.step = 0;
    channels->second.timer = 0;
    channels->second.step = 0;
    channels->firstScript = (void *)D_8011BC88[index];
    channels->secondScript = (void *)D_8011BC88[index];
}

/* Advance both frame lists of a face and load the texture of each one that changed. */
void func_8010A3A8(u8 *actor, WideFaceAnim *face) {
    s16 next;

    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x3FFF) {
        if (next == 0x7FFF) {
            face->track[0].index = 0;
        } else {
            face->track[0].index++;
        }
    }
    face->track[0].frame = face->frames[0][face->track[0].index];
    if (face->track[0].frame != face->track[0].prevFrame) {
        func_8002D320(*(void **)(actor + 0x88), 0x110010,
                      func_8002D404(face->track[0].frame, 0x2A, 0x40, 6));
    }
    face->track[0].prevFrame = face->track[0].frame;

    next = face->frames[1][face->track[1].index + 1];
    if (next != 0x3FFF) {
        if (next == 0x7FFF) {
            face->track[1].index = 0;
        } else {
            face->track[1].index++;
        }
    }
    face->track[1].frame = face->frames[1][face->track[1].index];
    if (face->track[1].frame != face->track[1].prevFrame) {
        func_8002D320(*(void **)(actor + 0x88), 0x130012,
                      func_8002D404(face->track[1].frame, 0x2A, 0x40, 6));
    }
    face->track[1].prevFrame = face->track[1].frame;
}

void func_8010A4F4(u8 *work) {
    D_8011BCD4[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010A530);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010A6D0);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010A7E4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010A884);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010A9CC);

void func_8010AB3C(u8 *work) {
    D_8011BD08[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010AB78);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010AC6C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010AE0C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010AF08);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010B094);

void func_8010B0F4(u8 *work) {
    D_8011BD1C[work[0xa]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010B130);
M2C_UNK func_8002FEA4(void *, s16, s16, s16);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010B190(void *arg0) {
    if (M2C_FIELD(arg0, s16 *, 0x4E2) == 0) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 7;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
        return;
    }
    func_8002FEA4(arg0, M2C_FIELD(arg0, s16 *, 0x44), M2C_FIELD(arg0, s16 *, 0x46), M2C_FIELD(arg0, s16 *, 0x48));
    if (M2C_FIELD(arg0, s16 *, 0x4E2) >= 3) {
        M2C_FIELD(arg0, u16 *, 0x56) = (u16) ((M2C_FIELD(arg0, u16 *, 0x56) - 0x20) & 0xFFF);
    }
    M2C_FIELD(arg0, s16 *, 0x4E2) = (s16) ((u16) M2C_FIELD(arg0, s16 *, 0x4E2) - 1);
}

M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010B224(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xA7) != 0) {
        M2C_FIELD(arg0, s16 *, 0x44) = 0x400;
        M2C_FIELD(arg0, s16 *, 0x46) = 0x900;
        M2C_FIELD(arg0, s16 *, 0x48) = 0;
        M2C_FIELD(arg0, s16 *, 0x4E2) = 0x20;
        Sound_call(0x1A7, 0, 0);
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
}

M2C_UNK func_8002FEA4(void *, s16, s16, s16);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010B290(void *arg0) {
    if (M2C_FIELD(arg0, s16 *, 0x4E2) == 0) {
        M2C_FIELD(arg0, s16 *, 0x4E2) = 0x5A;
        M2C_FIELD(arg0, s16 *, 0x4E4) = 0;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
        return;
    }
    func_8002FEA4(arg0, M2C_FIELD(arg0, s16 *, 0x44), M2C_FIELD(arg0, s16 *, 0x46), M2C_FIELD(arg0, s16 *, 0x48));
    M2C_FIELD(arg0, s16 *, 0x4E2) = (s16) ((u16) M2C_FIELD(arg0, s16 *, 0x4E2) - 1);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010B300);
M2C_UNK func_8002FEA4(void *, s16, s16, s16);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010B3B4(void *arg0) {
    if (M2C_FIELD(arg0, s16 *, 0x4E2) == 0) {
        M2C_FIELD(arg0, s8 *, 0xAC) = 8;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
        return;
    }
    func_8002FEA4(arg0, M2C_FIELD(arg0, s16 *, 0x44), M2C_FIELD(arg0, s16 *, 0x46), M2C_FIELD(arg0, s16 *, 0x48));
    M2C_FIELD(arg0, s16 *, 0x4E2) = (s16) ((u16) M2C_FIELD(arg0, s16 *, 0x4E2) - 1);
}

M2C_UNK func_8010B520();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010B420(void *arg0) {
    M2C_FIELD(arg0, u16 *, 0x56) = (u16) ((M2C_FIELD(arg0, u16 *, 0x56) - 0x20) & 0xFFF);
    if (M2C_FIELD(arg0, s8 *, 0xA7) != 0) {
        func_8010B520();
    }
}

M2C_UNK func_8001D854(M2C_UNK);
M2C_UNK func_8005D4E8();
M2C_UNK func_8010B7A4();
extern u8 D_80098788;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010B458(void *arg0) {
    s16 temp_v0;
    void *temp_s1;

    func_8010B7A4();
    temp_s1 = arg0 + 0x4E0;
    if ((M2C_FIELD(arg0, u8 *, 0xA) == 0) && (D_80098788 == 0)) {
        func_8001D854(0x10);
        func_8005D4E8();
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
    temp_v0 = M2C_FIELD(temp_s1, s16 *, 2);
    if (temp_v0 == 0) {
        if ((M2C_FIELD(arg0, u8 *, 0xA) != 0) && (D_80098788 == 0)) {
            M2C_FIELD(arg0, s8 *, 0xC) = 1;
            M2C_FIELD(arg0, s8 *, 8) = 2;
            M2C_FIELD(arg0, s8 *, 9) = 0;
            M2C_FIELD(arg0, u8 *, 0xA) = 0U;
        }
    } else {
        M2C_FIELD(temp_s1, s16 *, 2) = (s16) (temp_v0 - 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010B520);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010B58C);
M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);
s32 rcos(s16);
s32 rsin(s16);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010B5DC(void *arg0) {
    s16 temp_a0;
    s16 temp_v0;

    temp_v0 = (M2C_FIELD(arg0, u16 *, 0x56) + 0x800) & 0xFFF;
    temp_a0 = (temp_v0 - 0x400) & 0xFFF;
    M2C_FIELD(arg0, s16 *, 0x4F8) = temp_v0;
    M2C_FIELD(arg0, s16 *, 0x4E0) = temp_a0;
    M2C_FIELD(arg0, s16 *, 0x4F0) = (s16) ((u32) (rsin(temp_a0) * 7) >> 3);
    M2C_FIELD(arg0, s16 *, 0x4F2) = (s16) (M2C_FIELD(arg0, u16 *, 0x4EA) - 0x800);
    M2C_FIELD(arg0, s16 *, 0x4F4) = (s16) ((u32) (rcos(M2C_FIELD(arg0, s16 *, 0x4E0)) * 7) >> 3);
    M2C_FIELD(arg0, s8 *, 0xAC) = 5;
    Sound_call(0x1A6, 0, 0);
    M2C_FIELD(arg0, s16 *, 0x46) = -0x600;
    M2C_FIELD(arg0, s16 *, 0x44) = 0;
    M2C_FIELD(arg0, s16 *, 0x48) = 0;
    M2C_FIELD(arg0, s8 *, 9) = 2;
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010B68C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010B7A4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010B968);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010BA40);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010BC00);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010BC84);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010BE04);
M2C_UNK func_8010B7A4();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010BEF0(void *arg0) {
    func_8010B7A4();
    func_80032488(arg0);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010BF20);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010C014);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010C0C0);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010C1C4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010C30C);
RODATA_FILE(11);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010C36C);
/* Calls the handler selected by byte 3, passing the actor and its sub-block at 0x88. */
extern s32 (*D_8011BE00[])();

void func_8010C6A0(u8 *actor) {
    D_8011BE00[actor[3]](actor, actor + 0x3c0);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010C6DC);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010C880);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010C994);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010CC54);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010CE88);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010D04C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010D2CC);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010D534);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010D6EC);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010D908);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010DA94);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010DD10);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010E164);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010E514);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010E660);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010E7F8(void *arg0, void *arg1) {
    s16 temp_v1;
    s16 var_a2;
    s16 var_a2_2;

    temp_v1 = M2C_FIELD(arg1, s16 *, 0x18);
    if (temp_v1 < 0x1BC) {
        switch (temp_v1) {                          /* irregular */
        case 0x0:
            M2C_FIELD(arg0, s16 *, 0x50) = 1;
            break;
        case 0xAC:
            var_a2 = -1;
            if (M2C_FIELD(arg0, u8 *, 9) == 2) {
                var_a2 = 1;
            }
            M2C_FIELD(arg0, s16 *, 0x4C) = var_a2;
            break;
        case 0xBC:
            M2C_FIELD(arg0, s16 *, 0x4C) = 0;
            break;
        case 0x120:
            M2C_FIELD(arg0, s16 *, 0x4E) = -1;
            M2C_FIELD(arg0, s16 *, 0x50) = -1;
            break;
        case 0x130:
            M2C_FIELD(arg0, s16 *, 0x4E) = 0;
            /* fallthrough */
        case 0x10:
            M2C_FIELD(arg0, s16 *, 0x50) = 0;
            break;
        case 0x1AC:
            var_a2_2 = 1;
            if (M2C_FIELD(arg0, u8 *, 9) == 2) {
                var_a2_2 = -1;
            }
            M2C_FIELD(arg0, s16 *, 0x4C) = var_a2_2;
            M2C_FIELD(arg0, s16 *, 0x4E) = 1;
            break;
        }
        M2C_FIELD(arg1, s16 *, 0x18) = (s16) ((u16) M2C_FIELD(arg1, s16 *, 0x18) + 1);
        return;
    }
    M2C_FIELD(arg1, s16 *, 0x18) = 0;
    M2C_FIELD(arg1, u16 *, 0x14) = (u16) (M2C_FIELD(arg1, u16 *, 0x14) | 5);
    M2C_FIELD(arg0, s16 *, 0x4C) = 0;
    M2C_FIELD(arg0, s16 *, 0x4E) = 0;
    M2C_FIELD(arg0, s16 *, 0x50) = 0;
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010E924);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010EA58);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010EBC0);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010ECD4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010EE0C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010EFC8);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010F0D8);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010F23C);
extern void (*D_8011BED8[])(UpdateActor *, u8 *);
void func_8010F600(UpdateActor *actor, u8 *work);
/* Saves an actor's pose, runs its routine and the follow-up step. */
void func_8010F35C(UpdateActor *actor) {
    u8 *work;

    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    work = (u8 *)actor + 0x400;
    D_8011BED8[actor->routine](actor, work);
    func_8010F600(actor, work);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010F41C);
extern u8 D_800C4C51;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F4D4(UpdateActor *arg0) {
    func_80032488(arg0);
    if (D_800C4C51 == 1) {
        arg0->routine += 1;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010F520);
M2C_UNK func_80032538();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F5D0(void *arg0) {
    func_80032538();
    func_800334C4(arg0);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010F600);
extern void (*D_8011BF78[])(void *);

/* Runs the current step routine and saves the pose. */
void func_8010F724(UpdateActor *actor) {
    D_8011BF78[actor->step](actor);
    actor->prevPos = actor->pos;
    actor->prevFixed = actor->fixed;
    actor->prevRot = actor->rot;
    func_80032538(actor);
    func_800334C4(actor);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010F7DC);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010F944);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010F9C8(void *arg0) {
    if (D_800C4C58 < 0x30) {
        M2C_FIELD(arg0, u16 *, 0x58) = (u16) (M2C_FIELD(arg0, u16 *, 0x58) + 2);
        M2C_FIELD(arg0, u16 *, 0x14) = (u16) (M2C_FIELD(arg0, u16 *, 0x14) + 5);
        return;
    }
    M2C_FIELD(arg0, u16 *, 0x14) = (u16) (M2C_FIELD(arg0, u16 *, 0x14) + 0x18);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8010FA14);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8010FAA0(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xA) == 0) {
        M2C_FIELD(arg0, s16 *, 0x58) = 0;
        M2C_FIELD(arg0, s16 *, 0x14) = 0;
        M2C_FIELD(arg0, s16 *, 0x16) = -0xBB8;
        M2C_FIELD(arg0, u16 *, 0x18) = 0U;
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) + 1);
    }
    M2C_FIELD(arg0, u16 *, 0x18) = (u16) (M2C_FIELD(arg0, u16 *, 0x18) - 0x30);
}

void func_8010FAE0(u8 *work) {
    D_8011C0E0[work[0x8]](work);
}

extern u8 D_8011C0C0[];
void ApplyMatrix();
s32 VectorNormal();
void func_8002F9C4();
void func_80110434();

typedef struct { s16 x, y, z; } Point_80109AA8;
typedef struct { s16 vx, vy, vz, pad; } SVec_80109AA8;
typedef struct { s32 vx, vy, vz, pad; } LVec_80109AA8;

/* One record per kind of shot, 44 bytes. */
typedef struct {
    u8 sound, soundData;
    s16 speed;
    s16 push;
    u8 pad6[0xA];
    u8 hitBox[0xC];
    u8 routine;
    u8 pad1D[3];
    u8 life;
    u8 pad21[0xB];
} Kind_80109AA8;

typedef struct {
    u8 flags, x1, sound, kind;
    u8 pad4[4];
    u8 state;
    u8 pad9[2];
    u8 life;
    u8 padC[8];
    SVec_80109AA8 pos;
    LVec_80109AA8 fixed;
    SVec_80109AA8 prevPos;
    LVec_80109AA8 prevFixed;
    s16 speedX, speedY, speedZ;
    u8 pad4A[2];
    s16 pushX, pushY, pushZ;
    u8 pad52[0x6E - 0x52];
    s16 speed;
    u8 pad70[8];
    u8 *hitBox;
    u8 pad7C[0x10];
    u8 matrix[0x20];
    Point_80109AA8 last;
    u8 padB2[2];
    s32 colour;
    u8 padB8[4];
    s32 hit[4];
    SVec_80109AA8 heading;
    SVec_80109AA8 trail[4];
} Shot_80109AA8;

extern Kind_80109AA8 D_8011BF8C[];
#define KINDS_80109AA8 D_8011BF8C

/* Sets a shot up when it is fired. Its heading is the forward axis of its
   own matrix, made unit length; the speed and the sideways push come from
   the record for its kind, and so do its hit box, its life and which flight
   routine it starts with. Every remembered position starts where it is.
   One variable holds first the speed and then the push: the original keeps
   both in the same register, and two variables get two other registers. */
void func_8010FB1C(Shot_80109AA8 *shot) {
    SVec_80109AA8 v;
    LVec_80109AA8 unit;
    LVec_80109AA8 dir;
    s32 unused[8];
    s32 scale;

    shot->flags |= 6;
    shot->hit[0] = 0;
    shot->hit[1] = 0;
    shot->hit[2] = 0;
    shot->hit[3] = 0;
    shot->hitBox = KINDS_80109AA8[shot->kind].hitBox;
    v.vx = 0;
    v.vy = 0;
    v.vz = -0x1000;
    ((void (*)(void *, void *, void *))ApplyMatrix)(shot->matrix, &v, &dir);
    ((void (*)(void *, void *))VectorNormal)(&dir, &unit);
    v.vx = unit.vx;
    v.vy = unit.vy;
    v.vz = unit.vz;
    shot->heading = v;
    shot->speed = KINDS_80109AA8[shot->kind].speed;
    scale = shot->speed;
    shot->speedX = (v.vx * scale) >> 4;
    shot->speedY = (v.vy * scale) >> 4;
    shot->speedZ = (v.vz * scale) >> 4;
    scale = KINDS_80109AA8[shot->kind].push;
    shot->pushX = (v.vx * scale) >> 4;
    shot->pushY = (v.vy * scale) >> 4;
    shot->pushZ = (v.vz * scale) >> 4;
    shot->sound = KINDS_80109AA8[shot->kind].sound;
    ((void (*)(void *, void *))func_8002F9C4)(shot, &KINDS_80109AA8[shot->kind].soundData);
    shot->sound = 0;
    shot->last.x = shot->pos.vx;
    shot->last.y = shot->pos.vy;
    shot->last.z = shot->pos.vz;
    shot->fixed.vx = shot->pos.vx << 16;
    shot->fixed.vy = shot->pos.vy << 16;
    shot->fixed.vz = shot->pos.vz << 16;
    shot->prevFixed = shot->fixed;
    shot->prevPos = shot->pos;
    shot->trail[0] = shot->pos;
    shot->trail[1] = shot->trail[0];
    shot->trail[2] = shot->trail[1];
    shot->trail[3] = shot->trail[2];
    shot->colour = 0x808080;
    shot->state++;
    shot->life = KINDS_80109AA8[shot->kind].life;
    ((void (*)(void *))func_80110434)(shot);
    ((void (**)(void *))&D_8011C0C0)[KINDS_80109AA8[shot->kind].routine](shot);
}
#undef KINDS_80109AA8

void func_80110434(u8 *actor);
void func_801105F8(u8 *work);
void VectorNormalS(void *, void *);
void func_80033F04(void *, void *, void *, s32, s32);
s32 func_80037694(void *, s32);
void func_801104DC(void *);

typedef struct { s16 x, y, z, pad; } Vec16_8011B998;
typedef struct { s32 x, y, z, pad; } Vec32_8011B998;
typedef struct { u16 lo; s16 hi; } Halves_8011B998;

/* What each kind of homing shot is like. One record per kind, 44 bytes. */
typedef struct {
    s16 accel;
    u16 topSpeed;
    s32 turn, turnStep;
    u8 padC[0x18 - 0xC];
    u8 handler;
    u8 pad19[0x1E - 0x19];
    u8 hitKind;
    u8 pad1F;
    s32 hitMask;
    u8 pad24[0x2C - 0x24];
} ShotKind_8011B998;

extern ShotKind_8011B998 D_8011BF90[];
extern void (*D_8011C0C8[])(void *);
extern void (*D_8011C0D0[])(void *);

typedef struct {
    u8 flags, x1, kind, opts;
    u8 pad4[7];
    u8 life;
    u8 padC[8];
    Vec16_8011B998 pos;
    Vec32_8011B998 fixed;
    Vec16_8011B998 prevPos;
    Vec32_8011B998 prevFixed;
    s16 speedX, speedY, speedZ;
    u8 pad4A[0x6E - 0x4A];
    s16 speed;
    u8 pad70[0xAC - 0x70];
    s16 drawX, drawY, drawZ;
    u8 padB2[0xB8 - 0xB2];
    Vec16_8011B998 *target;
    u8 padBC[0xC4 - 0xBC];
    s32 hitBits;
    u8 padC8[4];
    Vec16_8011B998 aim;
    Vec16_8011B998 trail[4];
} Shot_8011B998;

#define KIND_8011B998 D_8011BF90[shot->opts]
#define TOO_FAR_8011B998(d) ((d) < -0x687E || (d) > 0x687E)

/* One frame of a homing shot.
   If it has hit something it bursts; a hit of the kind 0x7FFF bursts it only
   when one of the kind's bits is set. (That burst has no return in the
   original, so the frame goes on.) Otherwise, until its time runs out, it
   turns its aim a step towards the target, takes its speed along the aim,
   speeds up to the kind's top speed and moves; its last four positions are
   kept for the trail. Then the routine of its kind runs.
   The speed is read into a local once for the three products: the compiler
   forgets what it loaded through a pointer at every store through a pointer,
   so reading the field in each product gives three loads where the original
   has one. For the same reason the field is read again for the sum.
   The burst is written out at each of its three places, as the original has
   it; the compiler folds the two that end in return into one. */
void func_8010FEC4(Shot_8011B998 *shot) {
    Vec16_8011B998 dir;
    Vec16_8011B998 unit;
    Vec32_8011B998 diff;
    s32 hit;
    s32 speed;

    hit = func_80037694(shot, KIND_8011B998.hitKind);
    if (hit != 0) {
        if (hit == 0x7FFF) {
            if (shot->hitBits & KIND_8011B998.hitMask) {
                D_8011C0D0[KIND_8011B998.handler](shot);
                func_800318D8((s32)shot);
            }
        } else {
            D_8011C0D0[KIND_8011B998.handler](shot);
            func_800318D8((s32)shot);
            return;
        }
    }
    shot->prevFixed = shot->fixed;
    shot->prevPos = shot->pos;
    shot->trail[3] = shot->trail[2];
    shot->trail[2] = shot->trail[1];
    shot->trail[1] = shot->trail[0];
    shot->trail[0] = shot->pos;
    if (shot->life-- != 0) {
        diff.x = shot->target->x - shot->pos.x;
        diff.y = shot->target->y - shot->pos.y;
        diff.z = shot->target->z - shot->pos.z;
        if (TOO_FAR_8011B998(diff.x) || TOO_FAR_8011B998(diff.y) || TOO_FAR_8011B998(diff.z)) {
            diff.x >>= 2;
            diff.y >>= 2;
            diff.z >>= 2;
        }
        VectorNormalS(&diff, &unit);
        func_80033F04(&dir, &unit, &shot->aim, KIND_8011B998.turn, KIND_8011B998.turnStep);
        shot->aim = dir;
        speed = shot->speed;
        shot->speedX = (dir.x * speed) >> 4;
        shot->speedY = (dir.y * speed) >> 4;
        shot->speedZ = (dir.z * speed) >> 4;
        speed = shot->speed + KIND_8011B998.accel;
        if (speed >= KIND_8011B998.topSpeed) {
            shot->speed = KIND_8011B998.topSpeed;
        } else {
            shot->speed = speed;
        }
        func_801104DC(shot);
        shot->fixed.x += shot->speedX << 8;
        shot->fixed.y += shot->speedY << 8;
        shot->fixed.z += shot->speedZ << 8;
        shot->drawX = shot->pos.x = ((Halves_8011B998 *)&shot->fixed.x)->hi;
        shot->drawY = shot->pos.y = ((Halves_8011B998 *)&shot->fixed.y)->hi;
        shot->drawZ = shot->pos.z = ((Halves_8011B998 *)&shot->fixed.z)->hi;
    } else {
        D_8011C0D0[KIND_8011B998.handler](shot);
        func_800318D8((s32)shot);
        return;
    }
    func_80110434((u8 *)shot);
    func_801105F8((u8 *)shot);
    D_8011C0C8[KIND_8011B998.handler](shot);
}
#undef KIND_8011B998
#undef TOO_FAR_8011B998

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8011033C);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80110344(s32 arg0) {
    Sound_call2(0x144, arg0 + 0x14);
}

M2C_UNK Sound_call2(M2C_UNK, void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80110368(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xC) = 0xA;
    Sound_call2(0x141, arg0 + 0x14);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80110398);
M2C_UNK Sound_call2(M2C_UNK, void *);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801103A0(void *arg0) {
    s8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s8 *, 0xC);
    if (temp_v1 != 0) {
        if (temp_v1 == 1) {
            Sound_call2(0x142, arg0 + 0x14);
        }
        M2C_FIELD(arg0, s8 *, 0xC) = (s8) ((u8) M2C_FIELD(arg0, s8 *, 0xC) - 1);
    }
}

void func_8011058C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801103F4(void) {
    func_8011058C();
}

void func_8011058C();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80110414(void) {
    func_8011058C();
}

void func_800341BC(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);
extern u8 D_8011BFAB[];
extern u8 D_8011BFAD[];
/* Test this part's hit box using its table entry. */
void func_80110434(u8 *actor) {
    ((void (*)(void *, s32, s32, s32, s32, void *, s32, s32, s32)) func_800341BC)(
        actor + 0x14, D_8011BFAB[actor[3] * 0x2C], 0, 0x8000, actor[1], actor + 0xC4,
        D_8011BFAD[actor[3] * 0x2C] | 0x040A0000, 0, 0x80);
    *(s32 *) (actor + 0xC4) = 0;
}

s32 ratan2(s32, s32);
/* Points the model along its velocity and rebuilds its matrix. */
void func_801104DC(void *arg) {
    u8 *work = arg;
    s16 rot[4];
    s32 scale[4];
    s32 dx;
    s32 dz;

    dx = *(s16 *)(work + 0x44);
    dz = *(s16 *)(work + 0x48);
    rot[0] = ratan2(*(s16 *)(work + 0x46), SquareRoot0(dx * dx + dz * dz));
    rot[1] = ratan2(dx, dz) + 0x800;
    rot[2] = 0;
    scale[0] = scale[1] = scale[2] = 0x200;
    RotMatrixYXZ(rot, work + 0x8C);
    ScaleMatrix(work + 0x8C, scale);
}

/* Spawns a child effect at the actor's position. */
void func_8011058C(actor)
    u8 *actor;
{
    u8 *child = func_80031618();

    if (child != 0) {
        child[0] = 5;
        child[2] = 0x80;
        child[3] = 0x42;
        *(u16 *)(child + 0x38) = *(u16 *)(actor + 0x14);
        *(u16 *)(child + 0x3A) = *(u16 *)(actor + 0x16);
        *(u16 *)(child + 0x3C) = *(u16 *)(actor + 0x18);
    }
}

extern u8 D_8011C0D8[][2];

/* Draw four 32-pixel textured squares at the actor's stored positions. */
void func_801105F8(u8 *work) {
    s32 i;
    s32 u, v, row, uv0, uv1;
    s32 *prim;

    for (i = 0; i < 4; i++) {
        u = D_8011C0D8[i][0];
        v = D_8011C0D8[i][1];
        prim = func_8002D464();
        prim[1] = 0x2E808080;
        prim[2] = M2C_FIELD(work + i * 8, s32 *, 0xD4);
        prim[4] = M2C_FIELD(work + i * 8, s32 *, 0xD8);
        row = v << 8;
        uv0 = u | 0x3D480000;
        prim[3] = row | uv0;
        uv1 = (u + 0x1F) | 0x2E0000;
        prim[5] = row | uv1;
        prim[7] = ((v + 0x1F) << 8) | u;
        prim[9] = ((v + 0x1F) << 8) | (u + 0x1F);
        prim[6] = 0x14;
    }
}

/* Save the pose (position, fixed point, rotation), then run the routine at offset 8. */
typedef struct { s16 x, y, z, pad; } ActorVec16;
typedef struct { s32 x, y, z, pad; } ActorVec32;
extern void (*D_8011C104[])();

void func_801106D8(u8 *actor) {
    *(ActorVec16 *)(actor + 0x2C) = *(ActorVec16 *)(actor + 0x14);
    *(ActorVec32 *)(actor + 0x34) = *(ActorVec32 *)(actor + 0x1C);
    *(ActorVec16 *)(actor + 0x5C) = *(ActorVec16 *)(actor + 0x54);
    D_8011C104[actor[8]](actor);
}

extern u8 D_8011C0EC[], D_8011C0F8[];
s32 func_80049C24(void *);
void func_800341BC(void *, s32, s32, s32, s32, s32 *, s32, s32, s32);

/* Choose the look, size, strength and lifetime of a hazard from its options. */
void func_80110774(Hazard *hazard) {
    hazard->flags |= 0x22;
    hazard->spin = 0;
    if (!(hazard->options & 1)) {
        hazard->u = 0x40;
        hazard->v = 0x80;
        if (!(hazard->options & 0x10)) {
            hazard->color = 0x2C808080;
        } else {
            hazard->color = 0x2C6060C0;
        }
        hazard->texture = 0x3D08000E;
    } else {
        if (!(hazard->options & 8)) {
            hazard->u = D_8011C0EC[0];
            hazard->v = D_8011C0EC[1];
        } else {
            hazard->u = D_8011C0F8[0];
            hazard->v = D_8011C0F8[1];
        }
        hazard->color = 0x2C808080;
        hazard->texture = 0x3D48000E;
    }
    hazard->drawX = hazard->pos.x;
    hazard->drawY = hazard->pos.y;
    hazard->drawZ = hazard->pos.z;
    if (!(hazard->options & 2)) {
        hazard->radius = 0x20;
        if (!(hazard->options & 0x10)) {
            hazard->power = 4;
        } else {
            hazard->power = 0x20;
        }
    } else {
        hazard->radius = 0x10;
        hazard->power = 8;
    }
    if (hazard->options & 0x20) {
        hazard->lifetime = 75;
    } else {
        hazard->lifetime = 240;
    }
    hazard->x10 = 0;
    hazard->x78 = 0;
    hazard->hit = 0;
    func_800341BC(&hazard->pos, hazard->radius, 0, 0xA000, hazard->x1, &hazard->hit,
                  hazard->power | 0x8000000, 0, 0x80);
    if (func_80049C24(hazard)) {
        hazard->routine = 2;
    } else {
        hazard->routine++;
    }
}

void func_8002CA10(void *, s32, s32, s32);
void func_80037738(s32, s32);
extern u8 D_8011C0ED[], D_8011C0F9[];
/* Thrown spark: spin or cycle its frames, fall, and check for hits. */
void func_80110938(u8 *actor) {
    s32 frame;
    s32 hit;

    M2C_FIELD(actor, u8 *, 0xB)--;
    if (!(M2C_FIELD(actor, u8 *, 0xF) & 1)) {
        M2C_FIELD(actor, u16 *, 0x9A) = (M2C_FIELD(actor, u16 *, 0x9A) + 8) & 0x3F;
    } else {
        frame = (0xF0 - M2C_FIELD(actor, u8 *, 0xB)) % 6;
        if (!(M2C_FIELD(actor, u8 *, 0xF) & 8)) {
            M2C_FIELD(actor, u8 *, 0x96) = D_8011C0EC[frame * 2];
            M2C_FIELD(actor, u8 *, 0x97) = D_8011C0ED[frame * 2];
        } else {
            M2C_FIELD(actor, u8 *, 0x96) = D_8011C0F8[frame * 2];
            M2C_FIELD(actor, u8 *, 0x97) = D_8011C0F9[frame * 2];
        }
        M2C_FIELD(actor, s32 *, 0x8C) = 0x2C808080;
        func_8002CA10(actor + 0x14, 0x30, 0x200, 0);
    }
    if ((M2C_FIELD(actor, u8 *, 0xB) != 0) && (M2C_FIELD(actor, s16 *, 0x16) < 0)) {
        M2C_FIELD(actor, u16 *, 0x44) += M2C_FIELD(actor, u16 *, 0x4C);
        M2C_FIELD(actor, u16 *, 0x46) += M2C_FIELD(actor, u16 *, 0x4E);
        M2C_FIELD(actor, u16 *, 0x48) += M2C_FIELD(actor, u16 *, 0x50);
        M2C_FIELD(actor, s32 *, 0x1C) += M2C_FIELD(actor, s16 *, 0x44) << 8;
        M2C_FIELD(actor, s32 *, 0x20) += M2C_FIELD(actor, s16 *, 0x46) << 8;
        M2C_FIELD(actor, s32 *, 0x24) += M2C_FIELD(actor, s16 *, 0x48) << 8;
        func_80030150(actor + 0x1C, actor + 0x14);
        M2C_FIELD(actor, u16 *, 0x90) = M2C_FIELD(actor, u16 *, 0x14);
        M2C_FIELD(actor, u16 *, 0x92) = M2C_FIELD(actor, u16 *, 0x16);
        M2C_FIELD(actor, u16 *, 0x94) = M2C_FIELD(actor, u16 *, 0x18);
    } else {
        M2C_FIELD(actor, u8 *, 0) = 0;
        func_800318D8(actor);
    }
    if (M2C_FIELD(actor, s32 *, 0xBC) & 0x02000000) {
        M2C_FIELD(actor, s32 *, 0xBC) = 0;
        M2C_FIELD(actor, u8 *, 8)++;
    } else {
        func_800341BC(actor + 0x14, M2C_FIELD(actor, u16 *, 0x98), 0, 0xA000, M2C_FIELD(actor, u8 *, 1),
                      (s32 *) (actor + 0xBC), M2C_FIELD(actor, s8 *, 0xE) | 0x08000000, 0, 0x80);
        M2C_FIELD(actor, s32 *, 0xBC) = 0;
        hit = func_80049C24(actor);
        if (hit != 0) {
            M2C_FIELD(actor, u8 *, 8)++;
        }
        if (!(M2C_FIELD(actor, u8 *, 0xF) & 4)) {
            func_80037738(hit, 0x28);
        }
    }
}

u8 *func_80031618(void);
void func_800318D8(void *work);
void func_80110C0C(u8 *work, u8 *spawned);
void func_80110C4C(u8 *work, u8 *spawned);

/* Spawns one object, set up by the kind in the low bit of 0x0F, then closes. */
void func_80110BA0(u8 *work) {
    u8 *spawned = func_80031618();

    if (spawned != 0) {
        if (work[0xF] & 1) {
            func_80110C0C(work, spawned);
        } else {
            func_80110C4C(work, spawned);
        }
    }
    work[0] = 0;
    func_800318D8(work);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80110C0C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80110C4C);

void func_80110C7C(u8 *work) {
    D_8011C128[work[0x8]](work);
}

#include "stage_pos_110298.h"

/* Set up the falling object and play its sound. */
void func_80110CB8(u8 *actor) {
    actor[8] = 1;
    actor[0xB] = 0x18;
    actor[0x96] = 0x60;
    actor[0x97] = 0x20;
    *(s16 *)(actor + 0x98) = 8;
    actor[0] |= 2;
    *(s32 *)(actor + 0x88) = 0x3D48002E;
    *(s32 *)(actor + 0x8C) = 0x2E40E040;
    actor[9] = 0;
    actor[0xA] = 0;
    actor[0xC] = 0;
    actor[0xE] = 0;
    actor[0xF] = 0;
    *(s32 *)(actor + 0xCC) = 0;
    *(s16 *)(actor + 0x90) = *(s16 *)(actor + 0x14) = *(u16 *)(actor + 0x1E);
    *(s16 *)(actor + 0x92) = *(s16 *)(actor + 0x16) = *(u16 *)(actor + 0x22);
    *(s16 *)(actor + 0x94) = *(s16 *)(actor + 0x18) = *(u16 *)(actor + 0x26);
    *(Long110298 *)(actor + 0x34) = *(Long110298 *)(actor + 0x1C);
    *(Pos110298 *)(actor + 0x2C) = *(Pos110298 *)(actor + 0x14);
    *(s32 *)(actor + 0x9C) = 0;
    Sound_call2(0xF0, actor + 0x14);
}

ActorVector func_8011134C(u8 *actor);
void func_801114E4(u8 *actor);

/* Leaper, step 0 of its jump. Counts the frame and keeps the last position.
 * On the first pass it picks where to land and plays the launch sound; after
 * that it flies. */
void func_80110DAC(u8 *actor) {
    *(s32 *)(actor + 0xCC) += 1;
    *(u16 *)(actor + 0x90) = *(u16 *)(actor + 0x14);
    *(u16 *)(actor + 0x92) = *(u16 *)(actor + 0x16);
    *(u16 *)(actor + 0x94) = *(u16 *)(actor + 0x18);
    if (actor[0xB] == 0) {
        actor[0xC] = 1;
        actor[0x8]++;
        *(ActorVector *)(actor + 0xA4) = func_8011134C(actor);
        Sound_call2(0xF1, actor + 0x14);
    } else {
        func_801114E4(actor);
    }
}

void func_80030150();
void func_8011142C();

typedef struct { s16 x, y, z, pad; } Vec16_80110E58;
typedef struct { s32 x, y, z, pad; } Vec32_80110E58;

typedef struct {
    u8 flags, layer;
    u8 pad2[6];
    u8 step;
    u8 pad9[2];
    u8 timer;
    s8 delay, kind;
    u8 padE[6];
    Vec16_80110E58 pos;
    Vec32_80110E58 fixed;
    Vec16_80110E58 prevPos;
    Vec32_80110E58 prevFixed;
    s16 speedX, speedY, speedZ;
    u8 pad4A[0x46];
    s16 hitX, hitY, hitZ;
    u8 pad96[6];
    s32 hitFlags;
    u8 padA0[4];
    Vec16_80110E58 heading;
    u8 padAC[0x20];
    s32 unkCC;
    u8 padD0[4];
    Vec16_80110E58 trail[6];
} Actor_80110E58;

/* Moves a homing shot. It bursts when it hits something. Until its delay has
   run out it stays put with its whole trail on one point. After that it turns
   toward its target a little each frame, moves on and shifts the trail. */
void func_80110E58(void *arg) {
    extern s32 D_8011C11C[], D_8011C110[];
    Actor_80110E58 *actor = arg;
    Vec32_80110E58 *fixed;
    Vec16_80110E58 *pos;
    Vec16_80110E58 heading;
    Vec16_80110E58 target;
    s32 hit;

    hit = ((s32 (*)(void *))func_80049C24)(actor);
    if (hit != 0) {
        ((void (*)(s32, s32))func_80037738)(hit, D_8011C11C[actor->kind]);
        actor->timer = 0x18;
        actor->unkCC = 0;
        actor->step++;
        ((void (*)(s32, void *))Sound_call2)(0xF2, &actor->pos);
        return;
    }
    if (actor->hitFlags & 0x2000000) {
        actor->timer = 0x18;
        actor->unkCC = 0;
        actor->step++;
        ((void (*)(s32, void *))Sound_call2)(0xF2, &actor->pos);
        return;
    }
    actor->prevFixed = actor->fixed;
    actor->prevPos = actor->pos;
    fixed = &actor->fixed;
    pos = &actor->pos;
    if (actor->delay >= 0) {
        actor->hitX = actor->pos.x;
        actor->hitY = actor->pos.y;
        actor->hitZ = actor->pos.z;
        actor->trail[0] = actor->pos;
        actor->trail[1] = actor->trail[0];
        actor->trail[2] = actor->trail[1];
        actor->trail[3] = actor->trail[2];
        actor->trail[4] = actor->trail[3];
        actor->trail[5] = actor->trail[4];
        return;
    }
    if (--actor->timer == 0) {
        ((void (*)(void *))func_800318D8)(actor);
    } else {
        target = ((Vec16_80110E58 (*)(void *))func_8011134C)(actor);
        heading = ((Vec16_80110E58 (*)(void *, void *, s32, s32))func_80033F04)(&target, &actor->heading, 0x32, 0xFFFB10B);
        actor->heading = heading;
        actor->speedX = (heading.x * 25) >> 2;
        actor->speedY = (heading.y * 25) >> 2;
        actor->speedZ = (heading.z * 25) >> 2;
        actor->fixed.x += actor->speedX << 8;
        actor->fixed.y += actor->speedY << 8;
        actor->fixed.z += actor->speedZ << 8;
        ((void (*)(void *, void *))func_80030150)(fixed, pos);
        ((void (*)(void *))func_8011142C)(actor);
        actor->trail[5] = actor->trail[4];
        actor->trail[4] = actor->trail[3];
        actor->trail[3] = actor->trail[2];
        actor->trail[2] = actor->trail[1];
        actor->trail[1] = actor->trail[0];
        actor->trail[0] = actor->pos;
        actor->hitX = actor->pos.x;
        actor->hitY = actor->pos.y;
        actor->hitZ = actor->pos.z;
    }
    if (actor->flags & 1) {
        ((void (*)(void *, s32, s32, s32, s32, void *, s32, s32, s32))func_800341BC)(&actor->pos, 0xC0, 0, 0xA000, actor->layer, &actor->hitFlags,
            D_8011C110[actor->kind] | 0x49000000, 0, 0x80);
    }
    actor->hitFlags = 0;
}

void func_80111780(u8 *actor);

/* One frame of the leap flash. For the first four frames its colour fades
 * from bright green; after that it goes dark and stops being drawn. Ends
 * itself once every spark has finished, otherwise draws the sparks. */
void func_80111298(u8 *actor) {
    u8 red;
    u8 green;
    u8 blue;

    if (*(u32 *)(actor + 0xCC) < 4) {
        red = 0x40 - *(u32 *)(actor + 0xCC) * 0x10;
        green = 0xE0 - *(u32 *)(actor + 0xCC) * 0x38;
        blue = red;
        *(s32 *)(actor + 0x8C) = 0x2E000000 | (blue << 16) | (green << 8) | red;
    } else {
        *(s32 *)(actor + 0x8C) = 0x2E000000;
        actor[0] &= ~2;
    }
    (*(s32 *)(actor + 0xCC))++;
    if (actor[0xB] == 0) {
        func_800318D8(actor);
    } else {
        func_80111780(actor);
    }
}

extern M2C_UNK D_800B51C4;
extern s16 D_800B51C6;
extern s16 D_800B51C8;

/* Returns the unit vector from the actor towards the camera point. */
ActorVector func_8011134C(u8 *actor) {
    ActorVector out;
    s32 d[4];

    d[0] = *(s16 *)&D_800B51C4 - *(s16 *)(actor + 0x14);
    d[1] = D_800B51C6 - *(s16 *)(actor + 0x16);
    d[2] = D_800B51C8 - *(s16 *)(actor + 0x18);
    if (d[0] < -0x687E || d[0] > 0x687E || d[1] < -0x687E || d[1] > 0x687E || d[2] < -0x687E || d[2] > 0x687E) {
        d[0] >>= 2;
        d[1] >>= 2;
        d[2] >>= 2;
    }
    VectorNormalS(d, &out);
    return out;
}

void func_8011142C(u8 *actor) {
    u8 i;

    for (i = 0; i < 6; i++) {
        s32 *prim = func_8002D464();

        prim[1] = 0x2E80C080;
        prim[2] = *(s32 *)(actor + 0xD4 + i * 8);
        prim[4] = *(s32 *)(actor + 0xD8 + i * 8);
        prim[3] = 0x3D482080;
        prim[5] = 0x2E209F;
        prim[7] = 0x3F80;
        prim[9] = 0x3F9F;
        prim[6] = 0xC0 - i * 24;
        prim[8] = 0;
    }
}

typedef struct {
    s16 start;  /* frame on which this spark appears */
    s16 radius; /* distance from the body at that frame */
    u16 angle;
    s16 height;
} LeapSpark;

extern LeapSpark D_8011C138[24];

/* Leaper in flight: draws its ring of 24 sparks. Each spark lives for 16
 * frames from its own start frame, closing in on the body while it turns
 * and brightens. When a spark ends, one pending step is used up. */
void func_801114E4(u8 *actor) {
    ActorVector pos;
    s32 *prim;
    s16 angle;
    s16 frame;
    s16 rise;
    s16 radius;
    u8 red;
    u8 green;
    u8 blue;
    u8 i;

    for (i = 0; i < 24; i++) {
        frame = *(s32 *)(actor + 0xCC);
        if (D_8011C138[i].start < frame && frame < D_8011C138[i].start + 0x10) {
            prim = func_8002D464();
            frame = *(s32 *)(actor + 0xCC) - D_8011C138[i].start;
            angle = (D_8011C138[i].angle + frame * 0x18) & 0xFFF;
            rise = D_8011C138[i].height - frame * (D_8011C138[i].height / 16);
            radius = D_8011C138[i].radius - frame * (D_8011C138[i].radius / 16);
            if (frame < 8) {
                red = (frame + 1) * 12;
                green = (frame + 1) * 28;
                blue = red;
            } else {
                red = 0x60;
                green = 0xE0;
                blue = 0x60;
            }
            pos.x = *(s16 *)(actor + 0x14) + ((rsin(angle) * radius) >> 12);
            pos.z = *(s16 *)(actor + 0x18) + ((rcos(angle) * radius) >> 12);
            pos.y = *(s16 *)(actor + 0x16) + rise;
            prim[1] = 0x2E000000 | (blue << 16) | (green << 8) | red;
            prim[2] = (pos.y << 16) + pos.x;
            prim[4] = pos.z;
            prim[3] = 0x3D482040;
            prim[5] = 0x2E205F;
            prim[7] = 0x3F40;
            prim[9] = 0x3F5F;
            prim[6] = 0x40;
            prim[8] = 0;
        }
        if (frame == D_8011C138[i].start + 0x10) {
            actor[0xB]--;
            *(u16 *)(actor + 0x98) += 8;
        }
    }
}

/* Draws the 24 leap sparks. Each one waits for its start frame, growing
 * slowly; for the 16 frames after that it grows at half the rate and fades.
 * A spark that reaches its last frame is counted off. */
void func_80111780(u8 *actor) {
    ActorVector pos;
    s32 *prim;
    s16 angle;
    s16 elapsed;
    s16 rise;
    s16 radius;
    u8 red;
    u8 green;
    u8 blue;
    u8 i;

    for (i = 0; i < 24; i++) {
        if (*(u32 *)(actor + 0xCC) < D_8011C138[i].start + 0x10) {
            prim = func_8002D464();
            if (*(u32 *)(actor + 0xCC) < D_8011C138[i].start) {
                red = 0x60;
                green = 0xE0;
                blue = 0x60;
                angle = D_8011C138[i].angle;
                rise = (D_8011C138[i].height / 16) * *(u32 *)(actor + 0xCC);
                radius = (D_8011C138[i].radius / 16) * *(u32 *)(actor + 0xCC);
            } else {
                elapsed = *(u32 *)(actor + 0xCC) - D_8011C138[i].start;
                red = 0x60 - elapsed * 6;
                green = 0xE0 - elapsed * 14;
                blue = red;
                angle = D_8011C138[i].angle;
                rise = D_8011C138[i].start * (D_8011C138[i].height / 16);
                radius = D_8011C138[i].start * (D_8011C138[i].radius / 16);
                rise += elapsed * (D_8011C138[i].height / 32);
                radius += elapsed * (D_8011C138[i].radius / 32);
            }
            pos.x = *(s16 *)(actor + 0x14) + ((rsin(angle) * radius) >> 12);
            pos.z = *(s16 *)(actor + 0x18) + ((rcos(angle) * radius) >> 12);
            pos.y = *(s16 *)(actor + 0x16) + rise;
            prim[1] = 0x2E000000 | (blue << 16) | (green << 8) | red;
            prim[2] = (pos.y << 16) + pos.x;
            prim[4] = pos.z;
            prim[3] = 0x3D482040;
            prim[5] = 0x2E205F;
            prim[7] = 0x3F40;
            prim[9] = 0x3F5F;
            prim[6] = 0x30;
            prim[8] = 0;
        }
        if (*(u32 *)(actor + 0xCC) == D_8011C138[i].start + 0x10) {
            actor[0xB]--;
        }
    }
}

/* Calls the handler selected by byte 8, passing the actor and its sub-block at 0x88. */
extern s32 (*D_8011C1F8[])();

void func_80111A7C(u8 *actor) {
    D_8011C1F8[actor[8]](actor, actor + 0xd0);
}

RODATA_WORDS(D_801003B0, "0x00001000, 0x00001000, 0x00001000, 0x00000000");
RODATA_WORDS(D_801003C0, "0xDCD8C950, 0x00000FA0, 0xE0C00000, 0x00000000, 0xE0C0F060, 0x00000000");
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80111AB8);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80111D54);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80111E80);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80111F2C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80111FCC);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801121CC);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80112748);
M2C_UNK func_80051BAC(void *);
extern s32 (*D_8011C248[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80112874(void *arg0) {
    D_8011C248[M2C_FIELD(arg0, u8 *, 8)]();
    func_80051BAC(arg0);
}

extern M2C_UNK Player_work;
s32 func_80112E44(void *arg);
void func_80112F88(void *arg, s32 variant);
void ApplyMatrix(void *, void *, void *);
void RotMatrixYXZ(void *, void *);
void ScaleMatrix(void *, s32 *);
void func_8002F9C4(s32, s32);
extern s8 D_800B56B7, D_800B56B8;
extern u8 D_8011C23C[];
void func_800354E0(s32);
s32 func_80037634(void *, s32);
s32 func_80039B80(void);

typedef struct { s16 x, y, z, pad; } Vec16_801128C4;
typedef struct { s32 x, y, z, pad; } Vec32_801128C4;
typedef struct { u16 lo; s16 hi; } Halves_801128C4;

typedef struct {
    u8 flags, x1, kind, opts;
    u8 pad4[2];
    u8 x6;
    u8 pad7;
    u8 routine;
    u8 pad9[2];
    u8 xB;
    u8 padC;
    s8 aim;
    u8 padE[6];
    Vec16_801128C4 pos;
    Vec32_801128C4 fixed;
    Vec16_801128C4 prevPos;
    Vec32_801128C4 prevFixed;
    s16 speedX, speedY, speedZ;
    u8 pad4A[2];
    s16 accelX, accelY, accelZ;
    u8 pad52[0x64 - 0x52];
    u16 yaw, pitch;
    u8 pad68[0x78 - 0x68];
    u8 *x78;
    s16 x7C;
    u8 pad7E[0x8C - 0x7E];
    u8 matrix[0x20];
    s16 drawX, drawY, drawZ;
    u8 padB2[2];
    u32 color;
    u8 padB8[0xC4 - 0xB8];
    s32 xC4, xC8;
} Shot_801128C4;

/* Turns the aim a little off, by a random even number on each of two axes. */
#define SPREAD_801128C4(mask, half) \
    rot.x += ((rand() & (mask)) - (half)) * 2; \
    rot.y += ((rand() & (mask)) - (half)) * 2

/* Starts a shot. It aims along the shooter's heading, or at the player when
   bit 0x40 of `opts` is clear; the aim is then spread at random, more widely
   on a harder setting (D_800B56B8). The speed comes from turning a unit vector
   by that aim, and is higher from the third level of D_800B56B7 on. Last, the
   position words are filled in and the shot is handed to the engine.
   The switch has a `case 2` beside `default`: with only two case values the
   compiler tests them one after the other, and the original has the three-way
   tree (the middle value first).
   The order of the first five statements and of the three stores into `dir`
   is the original's: both show in the order of the instructions. */
void func_801128C4(Shot_801128C4 *shot) {
    Vec16_801128C4 rot;
    Vec32_801128C4 dir;
    u8 *matrix;

    shot->flags |= 6;
    shot->xC4 = 0;
    shot->xC8 = 0;
    shot->x78 = D_8011C23C;
    shot->x6 |= 0x20;
    if (shot->opts & 0x40) {
        rot.x = shot->pitch;
    } else {
        func_800354E0(shot->aim);
        rot.x = func_80039B80();
    }
    rot.y = shot->yaw & 0xFFF;
    rot.z = 0;
    if (shot->opts & 0x40) {
        SPREAD_801128C4(7, 4);
    } else {
        switch (D_800B56B8) {
        case 0:
            SPREAD_801128C4(3, 2);
            break;
        case 1:
            SPREAD_801128C4(7, 4);
            break;
        case 2:
        default:
            SPREAD_801128C4(0xF, 8);
            break;
        }
    }
    matrix = shot->matrix;
    RotMatrixYXZ(&rot, matrix);
    dir.y = 0x1000;
    dir.z = 0x1000;
    dir.x = 0x1000;
    ScaleMatrix(matrix, (s32 *)&dir);
    rot.x = 0;
    rot.y = 0;
    rot.z = -0x1000;
    ApplyMatrix(matrix, &rot, &dir);
    if (!(shot->opts & 0x40) && D_800B56B7 >= 3) {
        shot->speedX = (u32)(dir.x * 15) >> 1;
        shot->speedY = (u32)(dir.y * 15) >> 1;
        shot->speedZ = (u32)(dir.z * 15) >> 1;
    } else {
        shot->speedX = (u32)(dir.x * 25) >> 2;
        shot->speedY = (u32)(dir.y * 25) >> 2;
        shot->speedZ = (u32)(dir.z * 25) >> 2;
    }
    shot->accelX = 0;
    shot->accelY = 0;
    shot->accelZ = 0;
    shot->x7C = 0;
    if (shot->opts & 0x40) {
        shot->fixed.x += shot->speedX * 0x1C0;
        shot->fixed.y += shot->speedY * 0x1C0;
        shot->fixed.z += shot->speedZ * 0x1C0;
    }
    shot->drawX = shot->pos.x = ((Halves_801128C4 *)&shot->fixed.x)->hi;
    shot->drawY = shot->pos.y = ((Halves_801128C4 *)&shot->fixed.y)->hi;
    shot->drawZ = shot->pos.z = ((Halves_801128C4 *)&shot->fixed.z)->hi;
    shot->prevFixed = shot->fixed;
    shot->prevPos = shot->pos;
    shot->color = 0x02808080;
    shot->kind = 0x82;
    func_8002F9C4((s32)shot, 0);
    shot->kind = 0x2E;
    shot->xB = func_80037634(&Player_work, 2);
    shot->routine++;
    func_80112F88(shot, 0);
    func_80112E44(shot);
    Sound_call2(0x120, (s16 *)&shot->pos);
}
#undef SPREAD_801128C4

s32 func_80037694(void *, s32);
s32 func_80112E44(void *);
void func_80112F88(void *arg, s32 variant);

/* Move the shot until it hits something or its lifetime runs out. */
void func_80112CCC(u8 *work) {
    u8 life;

    if (func_80037694(work, 0) || M2C_FIELD(work, s16 *, 0x7C) != 0) {
        if (work[3] & 0x40) {
            func_800318D8((void *)work);
        } else {
            func_80031930((void *)work);
        }
        func_80112F88(work, 1);
        return;
    }
    M2C_FIELD(work, ActorFixed *, 0x34) = M2C_FIELD(work, ActorFixed *, 0x1C);
    M2C_FIELD(work, ActorVector *, 0x2C) = M2C_FIELD(work, ActorVector *, 0x14);
    life = work[0xB];
    work[0xB] = life + 0xFF;
    if (life != 0) {
        M2C_FIELD(work, s32 *, 0x1C) += M2C_FIELD(work, s16 *, 0x44) << 8;
        M2C_FIELD(work, s32 *, 0x20) += M2C_FIELD(work, s16 *, 0x46) << 8;
        M2C_FIELD(work, s32 *, 0x24) += M2C_FIELD(work, s16 *, 0x48) << 8;
        M2C_FIELD(work, u16 *, 0xAC) = M2C_FIELD(work, u16 *, 0x14) = M2C_FIELD(work, u16 *, 0x1E);
        M2C_FIELD(work, u16 *, 0xAE) = M2C_FIELD(work, u16 *, 0x16) = M2C_FIELD(work, u16 *, 0x22);
        M2C_FIELD(work, u16 *, 0xB0) = M2C_FIELD(work, u16 *, 0x18) = M2C_FIELD(work, u16 *, 0x26);
    } else {
        if (work[3] & 0x40) {
            func_800318D8((void *)work);
        } else {
            func_80031930((void *)work);
        }
        return;
    }
    func_80112E44(work);
}

extern M2C_UNK Player_work;
extern s8 D_800B5321;
s32 func_800375D4(void *, s32);
void func_8003430C(void *, s32, void *, s32, s32, s32, s32, void *, s32, s32, s32);
typedef struct { s16 x, y, z, pad; } Vec_80126F10;

/* Registers the actor's hit sphere, mirrored around its anchor point. */
s32 func_80112E44(void *arg) {
    Vec_80126F10 mirrored;
    s32 mode = func_800375D4(&Player_work, 2);

    mirrored.x = *(s16 *)(((u8 *)arg) + 0x14) * 2 - *(u16 *)(((u8 *)arg) + 0x2C);
    mirrored.y = *(s16 *)(((u8 *)arg) + 0x16) * 2 - *(u16 *)(((u8 *)arg) + 0x2E);
    mirrored.z = *(s16 *)(((u8 *)arg) + 0x18) * 2 - *(u16 *)(((u8 *)arg) + 0x30);
    if (D_800B5321 == 0) {
        mode = 0x1000;
    }
    if (((u8 *)arg)[3] & 0x40) {
        mode = 0x8000005;
        func_8003430C(&mirrored, 0x20, ((u8 *)arg) + 0x14, 0x20, 0x200, 0xA000, ((u8 *)arg)[1], ((u8 *)arg) + 0xC4, mode, 0, 0x80);
    } else if (*(s8 *)(((u8 *)arg) + 0xC) != 0) {
        func_8003430C(&mirrored, 0x20, ((u8 *)arg) + 0x14, 0x20, 0x200, 0x6000, ((u8 *)arg)[1], ((u8 *)arg) + 0xC4, mode | 0x8000000, 0, 0x80);
    } else {
        func_8003430C(&mirrored, 0x20, ((u8 *)arg) + 0x14, 0x20, 0x200, 0x4000, ((u8 *)arg)[1], ((u8 *)arg) + 0xC4, mode | 0x8000000, 0, 0x80);
    }
}

typedef struct {
    u8 state, pad1, kind, variant;
    u8 pad4[0x10];
    s16 x, y, z, pad1A;
    s16 startX, startY, startZ, pad22;
    u8 pad24[0xC];
    s16 childX, childY, childZ, pad36;
    u8 pad38[8];
    s32 angle;
    s16 speedX, speedY, speedZ, pad4A;
    u8 pad4C[0x18];
    s16 heading;
} Actor_80127054;

/* Spawns effect 0x85 at the actor. It copies the position and the speed and
   turns the effect a quarter circle to the side given by the actor's variant;
   variant 0x42 has no direction. */
void func_80112F88(void *arg, s32 variant) {
#define actor ((Actor_80127054 *)arg)
    Actor_80127054 *child = ((void *(*)(void))func_80031618)();

    if (child != NULL) {
        child->state = 1;
        child->kind = 0x85;
        child->startX = actor->x;
        child->startY = actor->y;
        child->startZ = actor->z;
        child->childX = actor->speedX;
        child->childY = actor->speedY;
        child->childZ = actor->speedZ;
        if (actor->variant == 0x40) {
            child->angle = (actor->heading + 0x400) & 0xFFF;
            child->variant = variant + 0x10;
        } else if (actor->variant == 0x41) {
            child->angle = (actor->heading - 0x400) & 0xFFF;
            child->variant = variant + 0x10;
        } else if (actor->variant == 0x42) {
            child->angle = 0xFFFF;
            child->variant = variant + 0x10;
        } else {
            child->angle = (actor->heading + 0x400) & 0xFFF;
            child->variant = variant;
        }
    }
}
#undef actor

void func_80113088(u8 *work) {
    D_8011C250[work[0x3]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801130C4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80113234);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8011338C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80113528);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801136C4);

void func_8011381C(u8 *work) {
    D_8011C288[work[0x3]](work);
}

void func_80113858(u8 *work) {
    D_8011C290[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80113894);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80113A70(void *arg0) {
    s32 temp_v0;

    temp_v0 = M2C_FIELD(arg0, s32 *, 0x28) - 1;
    M2C_FIELD(arg0, s32 *, 0x28) = temp_v0;
    if (temp_v0 == 0) {
        M2C_FIELD(arg0, s8 *, 8) = 2;
        M2C_FIELD(arg0, s32 *, 0x28) = 4;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80113A9C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80113AF4);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80113BA4(void *arg0) {
    u8 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0xE) - 1;
    M2C_FIELD(arg0, u8 *, 0xE) = temp_v0;
    if ((temp_v0 << 0x18) == 0) {
        func_80031988(arg0);
    }
}

void func_80113BE0(u8 *work) {
    D_8011C2B0[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80113C1C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80113C84);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80113EC8);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80113FBC);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80114060);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80114250);

void func_80114374(u8 *work) {
    D_8011C588[work[0x8]](work);
}

extern u16 D_800AD168[];
extern PaletteStep *D_8011C478[];

/* Starts the palette animation chosen by the actor kind. */
void func_801143B0(PaletteAnim *anim) {
    PaletteStep *step;

    anim->steps = anim->step = D_8011C478[anim->kind];
    anim->duration = anim->step->duration;
    step = anim->steps;
    anim->timer = 0;
    anim->to = &D_800AD168[step->paletteLow + (step->paletteHigh << 8)];
    if (func_801146A8(anim) != 0) {
        Close_EVE_WORK(anim);
    }
    anim->pad4[4] = 1;
}

s32 func_801146A8(PaletteAnim *anim);
void func_801144B4(PaletteAnim *anim);
void Close_EVE_WORK(void *work);

/* Advances the timer. When the delay has passed and func_801146A8 reports the
 * end, closes the work. The per-frame update runs either way. */
void func_8011444C(SequenceWork *work) {
    work->timer++;
    if (work->timer > work->delay && func_801146A8(work)) {
        Close_EVE_WORK(work);
    }
    func_801144B4((PaletteAnim *)work);
}

extern PaletteTarget D_8011C4E4[];

void func_801144B4(PaletteAnim *anim) {
    s32 first = D_8011C4E4[anim->kind].first;
    u16 blend = D_8011C4E4[anim->kind].blend;
    s32 count = D_8011C4E4[anim->kind].count;

    writePalette(anim, first, blend, count);
}

extern u16 D_800AD168[];

/* Advance a palette animation to its next step. Returns -1 once it has ended. */
s32 func_801146A8(PaletteAnim *anim) {
    PaletteStep *step = anim->step;
    s8 next;

    anim->from = anim->to;
    next = step->next;
    if (next < 0) {
        if (next == -1) {
            if (anim->duration == anim->timer) {
                return -1;
            }
        } else {
            anim->step = &anim->steps[next & 0x7F];
        }
    } else {
        anim->step++;
    }
    step = anim->step;
    anim->duration = step->duration;
    anim->timer = 0;
    anim->to = &D_800AD168[step->paletteLow + (step->paletteHigh << 8)];
    return 0;
}

extern s8 D_800C1B60;
extern s32 D_8011C590[];
void *func_800316BC(void);
s32 func_8003AC24(s32 id);

/* Starts five overlay pieces and then closes this event. Each piece gets
 * its picture from a table of five; a second set of five is used on every
 * stage variant except number 2. Pieces inherit this event's hidden flag. */
/* Old-style definition: the caller in this file passes its own argument
 * straight through and is recorded as calling this with none. */
M2C_UNK func_8011475C(work)
    u8 *work;
{
    u8 *piece;
    s32 i;
    s32 first;

    first = (D_800C1B60 != 2) ? 5 : 0;
    for (i = 0; i < 5; i++) {
        piece = func_800316BC();
        if (piece != NULL) {
            piece[0] = 1;
            piece[2] = 6;
            piece[3] = i;
            piece[0xD] = 0;
            piece[0xC] = 0;
            piece[0xF] = 1;
            *(s32 *)(piece + 0x1C) = func_8003AC24(D_8011C590[i + first]);
            if (work[6] & 0x20) {
                piece[6] |= 0x20;
            }
        }
    }
    Close_EVE_WORK(work);
}

void func_8002DC84(s32 *out, s32 id, s32 arg2, s32 count);
void func_8002DD1C(u8 *out, s32 table, s32 index);
void func_8002DE04(s32 table, s32 index, s32 *src);

/* Animates the texture coordinates of the model. */
void func_80114854(u8 *actor) {
    u8 corner[8];
    s32 model[4];
    s32 offset;

    func_8002DC84(model, *(s32 *)(actor + 0x1C), 0, 4);
    func_8002DD1C(corner, model[2], 0);
    offset = (++actor[0xC] & 0x18) << 3;
    corner[0] = offset + 6;
    corner[2] = offset + 1;
    corner[4] = offset + 0x3D;
    corner[6] = offset + 0x3F;
    func_8002DE04(model[2], 0, (s32 *)corner);
}

typedef struct {
    u8 frame; /* which 48-wide cell of the texture strip to show */
    u8 hold;  /* frames to stay on it */
} StripStep;

extern StripStep D_8011C5B8[];

void func_8002DC84(s32 *out, s32 id, s32 arg2, s32 count);
void func_8002DD1C(u8 *out, s32 table, s32 index);
void func_8002DE04(s32 table, s32 index, s32 *src);

/* Animates a 14-step texture strip. Counts frames on the current step, moves
 * to the next when its hold runs out, and rewrites the left and right
 * texture edges of the first quad for the cell now showing. */
void func_801148E0(s8 *work) {
    u8 uv[8];
    s32 info[4];
    s32 left;

    func_8002DC84(info, *(s32 *)(work + 0x1C), 0, 4);
    func_8002DD1C(uv, info[2], 0);
    work[0xC]++;
    if (work[0xC] == D_8011C5B8[work[0xD]].hold) {
        work[0xD]++;
        work[0xC] = 0;
        if (work[0xD] == 0xE) {
            work[0xD] = 0;
        }
    }
    left = D_8011C5B8[work[0xD]].frame * 0x30;
    uv[0] = left + 1;
    uv[2] = left + 0x2E;
    uv[4] = left + 1;
    uv[6] = left + 0x2E;
    func_8002DE04(info[2], 0, (s32 *)uv);
}

/* Hold times of the 5-step strip: the second byte of each two-byte step,
 * stored straight after the 14 steps of the first strip. */
extern u8 D_8011C5D5[];

/* Animates the second, 5-step texture strip. Counts frames on the current
 * step, moves on when its hold runs out, and rewrites the texture edges of
 * the first quad (mirrored) for the cell now showing. */
void func_801149C0(s8 *work) {
    u8 uv[8];
    s32 info[4];
    s32 left;

    func_8002DC84(info, *(s32 *)(work + 0x1C), 0, 5);
    func_8002DD1C(uv, info[2], 0);
    work[0xC]++;
    if (work[0xC] == D_8011C5D5[work[0xD] * 2]) {
        work[0xD]++;
        work[0xC] = 0;
        if (work[0xD] == 5) {
            work[0xD] = 0;
        }
    }
    left = D_8011C5B8[work[0xD]].frame * 0x30;
    uv[0] = left + 0x2E;
    uv[2] = left + 0x2E;
    uv[4] = left + 1;
    uv[6] = left + 1;
    func_8002DE04(info[2], 0, (s32 *)uv);
}

/* Advances the strip animation and draws the current 48-pixel frame. */
void func_80114AA0(s8 *work) {
    extern u8 D_8011C5E1[];
    u8 uv[8];
    s32 info[4];
    s16 left;
    s16 right;

    func_8002DC84(info, *(s32 *)(work + 0x1C), 0, 6);
    func_8002DD1C(uv, info[2], 0);
    work[0xC]++;
    if (work[0xC] == D_8011C5E1[work[0xD] * 2]) {
        work[0xD]++;
        work[0xC] = 0;
        if (work[0xD] == 9) {
            work[0xD] = 0;
        }
    }
    uv[0] = left = D_8011C5B8[work[0xD]].frame * 0x30;
 uv[2] = right = left + 0x2F;
 uv[4] = left;
 uv[6] = right;
    func_8002DE04(info[2], 0, (s32 *)uv);
}

extern u8 D_8011C5F4[];
extern u8 D_8011C5F5[];

/* Advances the palette-like animation frame and rewrites the two quads' texture coordinates. */
void func_80114B80(u8 *work) {
    s32 out[4];
    u8 uv[8];
    u8 cell;
    u8 col;
    u8 row;
    s32 x;
    s32 y;

    if ((s8)++work[0xC] == D_8011C5F5[*(s8 *)&work[0xD] * 2]) {
        work[0xD] = *(s8 *)&work[0xD] + 1;
        work[0xC] = 0;
        if (*(s8 *)&work[0xD] == 0xC) {
            work[0xD] = 0;
        }
    }
    cell = D_8011C5F4[*(s8 *)&work[0xD] * 2];
    col = cell % 6;
    row = cell / 6;
    x = col * 40;
    y = row * 40;
    func_8002DC84(out, *(s32 *)(work + 0x1C), 0, 7);
    func_8002DD1C(uv, out[2], 0);
    uv[0] = x + 0x23;
    uv[2] = x + 0x26;
    uv[4] = x + 4;
    uv[6] = x + 1;
    uv[1] = y + 0x54;
    uv[3] = y + 0x67;
    uv[5] = y + 0x54;
    uv[7] = y + 0x67;
    func_8002DE04(out[2], 0, (s32 *)uv);
    func_8002DD1C(uv, out[2], 1);
    uv[0] = x + 0x20;
    uv[2] = x + 0x23;
    uv[4] = x + 7;
    uv[6] = x + 4;
    uv[1] = y + 0x41;
    uv[3] = y + 0x54;
    uv[5] = y + 0x41;
    uv[7] = y + 0x54;
    func_8002DE04(out[2], 1, (s32 *)uv);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80114D30);
M2C_UNK func_8011475C();
extern s32 (*D_8011C60C[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80114D38(void *arg0) {
    if (M2C_FIELD(arg0, s8 *, 0xF) == 0) {
        func_8011475C();
        return;
    }
    D_8011C60C[M2C_FIELD(arg0, u8 *, 3)]();
}

void func_80114D94(u8 *work) {
    D_8011C620[work[0x8]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80114DD0);

void func_80114EC4(u8 *work) {
    D_8011C63C[work[0x3]](work);
}

M2C_UNK MojiTaskExec2(M2C_UNK, M2C_UNK);
M2C_UNK Pl00_shot_enable_off(M2C_UNK *);
M2C_UNK Sound_call(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK func_8001B2F0(M2C_UNK);
M2C_UNK func_8001D494(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK func_8001D854(M2C_UNK);
M2C_UNK func_80053AA4(M2C_UNK);
extern s8 D_800B5325;
extern s8 D_800B55F9;
extern s8 D_800C1B11;
extern s8 Game_work;
extern s32 Moji_flag;
extern M2C_UNK Player_work;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80114F00(void *arg0) {
    u8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 9);
    switch (temp_v1) {                              /* irregular */
    case 0:
        Pl00_shot_enable_off(&Player_work);
        D_800B55F9 = 1;
        D_800B5325 = 0;
        func_8001D854(0x10);
        if (Moji_flag & 0x08000000) {
            func_80053AA4(0);
            func_8001D494(0, 1, 0);
        }
        MojiTaskExec2(0, 0x10);
        M2C_FIELD(arg0, u8 *, 9) = (u8) (M2C_FIELD(arg0, u8 *, 9) + 1);
        return;
    case 1:
        if (!(Moji_flag & 0x08000000)) {
            Sound_call(0x182, 0, 0);
            func_8001B2F0(0x10);
            Game_work = 0xA;
            D_800C1B11 = 0;
            M2C_FIELD(arg0, s8 *, 8) = 3;
            M2C_FIELD(arg0, u8 *, 9) = 0U;
            M2C_FIELD(arg0, s8 *, 0xA) = 0;
            M2C_FIELD(arg0, s8 *, 0xB) = 0;
        }
        return;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80115014);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80115034);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80115274);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801153D0);
RODATA_FILE(12);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8011552C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80115780);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80115A24);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80115C24);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8011606C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801161C8);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80116510);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801166C8);
extern u16 D_800C1C84;

/* Takes the pending value when one is waiting. */
s32 func_80116900(void) {
    if (D_800C1B6C > 0) {
        D_800C1C84 = 0xFFFF;
        return 1;
    }
    return 0;
}

void func_80116930(u8 *work) {
    D_8011C648[work[0x3]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8011696C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80116A64);

void func_80116AC8(u8 *work) {
    D_80121230[work[0x4]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80116B04);
/* Runs the actor's handler and ends the state once it is done. */
void func_80116D94(u8 *actor) {
    if (actor[8] == 0xFF) {
        func_80017C30(0x14);
        actor[5] = 0;
        actor[4]++;
    } else {
        (*(void (**)(u8 *))(*(u8 **)(actor + 0xA4) + 4))(actor);
        if (func_8001DE84() != 0 || actor[0xA] == 1) {
            func_80017C30(8);
            actor[5] = 0;
            actor[4]++;
        }
    }
    func_8001EC0C();
    func_8001F070();
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80116E28);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80117058);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801170D4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80117264);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801172C0(void *arg0) {
    void *temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v0 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(temp_v0, s8 *, 9) = 2;
        M2C_FIELD(temp_v0, s8 *, 0xA) = 0;
        M2C_FIELD(temp_v0, u8 *, 0xD) = (u8) (M2C_FIELD(temp_v0, u8 *, 0xD) + 1);
    }
}

M2C_UNK func_8001EAE8(M2C_UNK *);
M2C_UNK func_8003187C(s32);
M2C_UNK func_80117A40(M2C_UNK, M2C_UNK);
M2C_UNK func_80117BEC(M2C_UNK, M2C_UNK);
extern s8 D_800BBAC8;
extern s8 D_800BBAF7;
extern M2C_UNK D_801212DC;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801172F4(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_80117BEC(1, 1);
        D_800BBAC8 = 3;
        D_800BBAF7 = 6;
        func_8003187C(M2C_FIELD(arg0, s32 *, 0x24));
        func_8001EAE8(&D_801212DC);
        func_80117A40(0, 3);
    }
}

M2C_UNK func_8001EAE8(M2C_UNK *);
M2C_UNK func_80117A40(M2C_UNK, M2C_UNK);
extern M2C_UNK D_80121278;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80117370(void *arg0) {
    u8 *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, u8 **, 0x28);
        *temp_v1 &= 0xFD;
        func_8001EAE8(&D_80121278);
        func_80117A40(0, 2);
    }
}

M2C_UNK func_8003187C(s32);
M2C_UNK func_80117A40(M2C_UNK, M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801173C4(void *arg0) {
    u8 *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_8003187C(M2C_FIELD(arg0, s32 *, 0x24));
        temp_v1 = M2C_FIELD(arg0, u8 **, 0x28);
        *temp_v1 |= 2;
        func_80117A40(0, 3);
    }
}

M2C_UNK func_8001EAE8(M2C_UNK *);
M2C_UNK func_80031824(s32);
M2C_UNK func_80117BEC(M2C_UNK, M2C_UNK);
extern s8 D_800BBA90;
extern M2C_UNK D_8012123C;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80117420(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        D_800BBA90 = 0;
        func_80117BEC(2, 1);
        D_800BBAC8 = 3;
        func_80031824(M2C_FIELD(arg0, s32 *, 0x28));
        func_8001EAE8(&D_8012123C);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8011748C);
M2C_UNK func_8001EAE8(M2C_UNK *);
M2C_UNK func_80031824(s32);
M2C_UNK func_8003187C(s32);
M2C_UNK func_80117A40(M2C_UNK, M2C_UNK);
M2C_UNK func_80117BEC(M2C_UNK, M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801175B4(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_80117BEC(0xC, 0);
        func_80117BEC(6, 1);
        D_800BBAC8 = 3;
        D_800BBAF7 = 2;
        func_8003187C(M2C_FIELD(arg0, s32 *, 0x24));
        func_80031824(M2C_FIELD(arg0, s32 *, 0x28));
        func_8001EAE8(&D_8012123C);
        func_80117A40(0, 3);
    }
}

M2C_UNK func_8001EAE8(M2C_UNK *);
M2C_UNK func_80031824(s32);
M2C_UNK func_80117A40(M2C_UNK, M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80117648(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        D_800BBA90 = 0;
        D_800BBAC8 = 0;
        func_80031824(M2C_FIELD(arg0, s32 *, 0x24));
        func_8001EAE8(&D_80121278);
        func_80117A40(0, 2);
    }
}

M2C_UNK func_8001EAE8(M2C_UNK *);
M2C_UNK func_8003187C(s32);
M2C_UNK func_80117A40(M2C_UNK, M2C_UNK);
M2C_UNK func_80117BEC(M2C_UNK, M2C_UNK);
extern M2C_UNK D_80121250;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801176A8(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_80117BEC(0xD, 0);
        D_800BBA90 = 3;
        func_80117BEC(7, 1);
        D_800BBAC8 = 3;
        D_800BBAF7 = 2;
        func_8003187C(M2C_FIELD(arg0, s32 *, 0x24));
        func_8001EAE8(&D_80121250);
        func_80117A40(0, 3);
    }
}

M2C_UNK func_8001EAE8(M2C_UNK *);
M2C_UNK func_8003187C(s32);
M2C_UNK func_80117BEC(M2C_UNK, M2C_UNK);
extern s8 D_800BBABF;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80117740(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_80117BEC(8, 0);
        D_800BBA90 = 3;
        D_800BBABF = 2;
        func_80117BEC(9, 1);
        D_800BBAC8 = 3;
        D_800BBAF7 = 6;
        func_8003187C(M2C_FIELD(arg0, s32 *, 0x28));
        func_8001EAE8(&D_8012123C);
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x7C) {
        D_800BBABF = 6;
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801177F0(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        D_800BBA90 = 0;
        D_800BBAC8 = 0;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 9) = 5;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xA) = 0;
    }
}

M2C_UNK func_8001EAE8(M2C_UNK *);
M2C_UNK func_80117BEC(M2C_UNK, M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80117830(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_80117BEC(0xB, 0);
        D_800BBA90 = 3;
        D_800BBABF = 2;
        func_80117BEC(0xA, 1);
        D_800BBAC8 = 3;
        D_800BBAF7 = 6;
        func_8001EAE8(&D_80121250);
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 9) = 6;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xA) = 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x7A) {
        D_800BBABF = 6;
    }
}

M2C_UNK func_80031824(s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801178EC(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        D_800BBA90 = 0;
        D_800BBAC8 = 0;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 9) = 4;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 0xA) = 0;
        func_80031824(M2C_FIELD(arg0, s32 *, 0x24));
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80117948);
M2C_UNK func_80031824(s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801179C0(void *arg0) {
    void *temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_80031824(M2C_FIELD(arg0, s32 *, 0x28));
        func_80031824(M2C_FIELD(arg0, s32 *, 0x2C));
        func_80031824(M2C_FIELD(arg0, s32 *, 0x30));
        func_80031824(M2C_FIELD(arg0, s32 *, 0x34));
        temp_v0 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v0, s8 *, 9) = 6;
        M2C_FIELD(temp_v0, u8 *, 0xD) = (u8) (M2C_FIELD(temp_v0, u8 *, 0xD) + 1);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80117A40);
#include "stage_script_cursors.h"

extern s32 D_801219B0[];
extern s32 D_801219BC[];
extern ScriptCursors D_80122B68;

/* Selects a pair of scripts and clears their cursors. */
void func_80117AA4(s32 index) {
    D_80122B68.b68 = D_80122B68.b69 = D_80122B68.b6A = 0;
    D_80122B68.first = D_801219B0[index];
    D_80122B68.b6B = D_80122B68.b6C = D_80122B68.b6D = 0;
    D_80122B68.second = D_801219BC[index];
}

#include "stage_face_script_st17.h"

/* Advances the two face animation tracks and copies their frames to the actor. */
void func_80117B08(u8 *actor) {
    FaceScript *face = (FaceScript *)&D_80122B68;
    s8 next;

    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[0].index = 0;
        } else {
            face->track[0].index++;
        }
    }
    face->track[0].prev = face->track[0].frame = face->frames[0][face->track[0].index];
    next = face->frames[1][face->track[1].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[1].index = 0;
        } else {
            face->track[1].index++;
        }
    }
    face->track[1].prev = face->track[1].frame = face->frames[1][face->track[1].index];
    actor[0x168] = face->track[0].frame;
    actor[0x169] = face->track[1].frame;
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80117BEC);

void func_80117CB0(u8 *work) {
    D_80121A38[work[0x4]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80117CEC);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80117EFC);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801180B4);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80118310(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 1) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 9) = 1;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), s8 *, 8) = 2;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80118340);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801184CC);
extern u8 D_800B55F8;
extern u8 D_80121A6C[];
extern M2C_UNK D_800C3558;
void func_8011896C(M2C_UNK *, s32);

/* Starts the scene's sequences on the first tick and spawns an effect on the second. */
void func_80118578(u8 *work) {
    u8 *effect;

    if (*(s32 *)(work + 0x10) == 0) {
        D_800B55F8 = 0;
        *(s8 *)&Player_work &= ~2;
        **(s8 **)(work + 0x28) &= ~2;
        **(s8 **)(work + 0x24) &= ~2;
        func_8001EAE8((M2C_UNK *)D_80121A6C);
        func_8001EAE8((M2C_UNK *)(D_80121A6C + 0x14));
        func_8011896C(&D_800C3558, 1);
    } else if (*(s32 *)(work + 0x10) == 1) {
        effect = func_800316BC();
        if (effect != NULL) {
            effect[0] = 1;
            effect[2] = 6;
            effect[0xF] = 0;
        }
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8011864C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80118654);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8011865C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80118818);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801188B0);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801188B8);
M2C_UNK func_8001EAE8(M2C_UNK *);
extern M2C_UNK D_80121AA8;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801188C0(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_8001EAE8(&D_80121AA8);
    }
}

M2C_UNK func_8003187C(s32);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801188F8(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_8003187C(M2C_FIELD(arg0, s32 *, 0x38));
    }
}

M2C_UNK func_80017C30(M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8011892C(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0x154) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) | 0x80);
        func_80017C30(0xA);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8011896C);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801189F0);
extern s32 D_80121FBC[];
extern struct { s32 script; s32 pad; s8 a, b, c; } D_80122B78;

/* Selects a script table and resets its three counters. */
void func_80118B44(s32 index) {
    D_80122B78.c = 0;
    D_80122B78.b = 0;
    D_80122B78.a = 0;
    D_80122B78.script = D_80121FBC[index];
}

extern s32 D_80121FCC[];
extern struct { s32 script; u8 pad[3]; s8 a, b, c; } D_80122B7C;

/* Selects a script table and resets its three counters. */
void func_80118B7C(s32 index) {
    D_80122B7C.c = 0;
    D_80122B7C.b = 0;
    D_80122B7C.a = 0;
    D_80122B7C.script = D_80121FCC[index];
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80118BB4);

void func_80118C94(u8 *work) {
    D_80121FDC[work[0x4]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80118CD0);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80118EC0);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80119068);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801192B4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_801192BC);
extern u8 D_80122010[];

/* Starts the scene's sequences on the first tick and spawns an effect on the second. */
void func_801192C4(u8 *work) {
    u8 *effect;

    if (*(s32 *)(work + 0x10) == 0) {
        D_800B55F8 = 0;
        *(s8 *)&Player_work &= ~2;
        **(s8 **)(work + 0x24) &= ~2;
        **(s8 **)(work + 0x28) &= ~2;
        func_8001EAE8((M2C_UNK *)D_80122010);
        func_8001EAE8((M2C_UNK *)(D_80122010 + 0x14));
        func_80119838(&D_800C3558, 1);
    } else if (*(s32 *)(work + 0x10) == 1) {
        effect = func_800316BC();
        if (effect != NULL) {
            effect[0] = 1;
            effect[2] = 6;
            effect[0xF] = 0;
        }
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80119398);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80119444(void *arg0) {
    void *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, void **, 0x24);
        M2C_FIELD(temp_v1, u8 *, 0x8) = (u8) (M2C_FIELD(temp_v1, u8 *, 0x8) + 1);
    }
}

RODATA_FILE(13);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80119474);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8011961C);
M2C_UNK func_8001EAE8(M2C_UNK *);
M2C_UNK func_80119838(M2C_UNK *, M2C_UNK);
extern M2C_UNK D_800C3558;
extern M2C_UNK D_8012204C;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801196A8(void *arg0) {
    u8 *temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        temp_v1 = M2C_FIELD(arg0, u8 **, 0x28);
        *temp_v1 &= 0xFD;
        func_8001EAE8(&D_8012204C);
        func_80119838(&D_800C3558, 0);
    }
}

M2C_UNK func_8001EAE8(M2C_UNK *);
extern M2C_UNK D_80122074;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80119700(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_8001EAE8(&D_80122074);
    }
}

M2C_UNK func_8001EAE8(M2C_UNK *);
extern M2C_UNK D_80122060;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80119738(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_8001EAE8(&D_80122060);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80119770);
M2C_UNK func_80017C30(M2C_UNK);
M2C_UNK func_8003187C(s32);
M2C_UNK func_80119838(M2C_UNK *, M2C_UNK);

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80119778(void *arg0) {
    void *temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        func_8003187C(M2C_FIELD(arg0, s32 *, 0x2C));
        M2C_FIELD(arg0, s32 *, 0x2C) = 0;
        func_8003187C(M2C_FIELD(arg0, s32 *, 0x30));
        M2C_FIELD(arg0, s32 *, 0x30) = 0;
        func_8003187C(M2C_FIELD(arg0, s32 *, 0x34));
        temp_v0 = M2C_FIELD(arg0, void **, 0x28);
        M2C_FIELD(arg0, s32 *, 0x34) = 0;
        M2C_FIELD(temp_v0, s16 *, 0x16) = -0x100;
        M2C_FIELD(temp_v0, s16 *, 0x14) = 0;
        M2C_FIELD(temp_v0, s16 *, 0x18) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x1C) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x20) = 0xFF000000;
        M2C_FIELD(temp_v0, s32 *, 0x24) = 0;
        M2C_FIELD(temp_v0, u8 *, 0) = (u8) (M2C_FIELD(temp_v0, u8 *, 0) | 2);
        func_80119838(&D_800C3558, 3);
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0xC8) {
        M2C_FIELD(arg0, u8 *, 0xA) = (u8) (M2C_FIELD(arg0, u8 *, 0xA) | 0x80);
        func_80017C30(0xA);
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80119838);
extern s32 D_801226AC[];
extern s32 D_80122B90;
extern s8 D_80122B88[];

/* Selects a script table and resets its three counters. */
void func_801198BC(s32 index) {
    D_80122B88[2] = 0;
    D_80122B88[1] = 0;
    D_80122B88[0] = 0;
    D_80122B90 = D_801226AC[index];
}

extern s32 D_801226D0[];
extern s32 D_80122B94;
extern s8 D_80122B8B[];

/* Selects a script table and resets its three counters. */
void func_801198F4(s32 index) {
    D_80122B8B[2] = 0;
    D_80122B8B[1] = 0;
    D_80122B8B[0] = 0;
    D_80122B94 = D_801226D0[index];
}

#include "stage_face_pair_b.h"
/* Step both face animation tracks and show their frames on the player. */
void func_8011992C(void) {
    u8 *player = (u8 *) &Player_work;
    FacePairB *face = (FacePairB *) &D_80122B88;
    s8 next;

    next = face->frames[0][face->track[0].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[0].index = 0;
        } else {
            face->track[0].index++;
        }
    }
    face->track[0].prev = face->track[0].frame = face->frames[0][face->track[0].index];
    next = face->frames[1][face->track[1].index + 1];
    if (next != 0x7E) {
        if (next == 0x7F) {
            face->track[1].index = 0;
        } else {
            face->track[1].index++;
        }
    }
    face->track[1].prev = face->track[1].frame = face->frames[1][face->track[1].index];
    player[0x168] = face->track[0].frame;
    player[0x169] = face->track[1].frame;
}

extern s16 D_800C3560;
extern s16 D_800C3562;
extern s16 D_800C3564;
extern s16 D_800C356A;
extern s8 D_800C356C;
extern u8 D_800C356D;
extern u8 D_800C356E;
extern u8 D_800C356F;
extern u8 D_800C3570;
extern u8 D_800C3571;

/* Requests sound sequence `index` of bank 23 and resets the playback state. */
void func_80119A14(u8 index) {
    D_800C356C = -1;
    D_800C356E = 23;
    D_800C356F = index;
    D_800C3560 = 0;
    D_800C3562 = 0;
    D_800C3564 = 0;
    D_800C356A = 0;
    D_800C356D = 0;
    D_800C3571 = 0xFF;
    D_800C3570 = 0xFF;
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80119A78);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80119BD4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80119BDC);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80119D28);
M2C_UNK Obj_work_flag_change(M2C_UNK, M2C_UNK);
M2C_UNK func_8001EAE8(M2C_UNK *);
M2C_UNK func_8003187C(s32);
M2C_UNK func_80105530(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK, s32, s32);
M2C_UNK func_80119A78();
extern M2C_UNK D_80122718;
extern M2C_UNK D_80122A2C;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80119DE8(void *arg0) {
    s32 temp_v1;
    void *temp_v1_2;

    temp_v1 = M2C_FIELD(arg0, s32 *, 0x10);
    switch (temp_v1) {                              /* irregular */
    case 0:
        func_8003187C(M2C_FIELD(arg0, s32 *, 0x2C));
        func_8001EAE8(&D_80122718);
        Obj_work_flag_change(0x60, 0x80);
        break;
    case 1:
        func_80105530(&D_80122A2C, 0xA, 3, 0x14, -5, 0);
        break;
    case 20:
        temp_v1_2 = M2C_FIELD(arg0, void **, 0x30);
        M2C_FIELD(temp_v1_2, u8 *, 8) = (u8) (M2C_FIELD(temp_v1_2, u8 *, 8) + 1);
        break;
    }
    func_80119A78();
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_80119EB8);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8011A030);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8011A210);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8011A2F4);
INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8011A2FC);
s32 func_8001D878();
s32 func_8001DE84();
M2C_UNK func_8001EC0C();
M2C_UNK func_8001F070();
M2C_UNK func_8001F1DC();
extern M2C_UNK *D_800BC7F0;
extern M2C_UNK D_801227D4;
extern M2C_UNK D_80122A34;
extern s32 D_80122B98;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8011A44C(void *arg0) {
    u8 temp_s1;

    temp_s1 = M2C_FIELD(arg0, u8 *, 5);
    switch (temp_s1) {                              /* irregular */
    case 0:
        func_8001EC0C();
        if (func_8001D878() != 0) {
            func_8001F1DC();
            D_800BC7F0 = &D_801227D4;
            M2C_FIELD(arg0, M2C_UNK **, 0xA4) = &D_80122A34;
            M2C_FIELD(arg0, u8 *, 5) = (u8) (M2C_FIELD(arg0, u8 *, 5) + 1);
        }
        break;
    case 1:
        if (M2C_FIELD(arg0, u8 *, 8) != 0xFF) {
            if ((func_8001DE84() != 0) && !(D_80122B98 & 0x80)) {
                D_80122B98 = (s32) temp_s1;
                M2C_FIELD(arg0, u8 *, 5) = 0U;
                M2C_FIELD(arg0, u8 *, 4) = (u8) (M2C_FIELD(arg0, u8 *, 4) + 1);
            }
            M2C_FIELD(M2C_FIELD(arg0, M2C_UNK **, 0xA4), M2C_UNK (**)(void *), 4)(arg0);
        } else {
            M2C_FIELD(arg0, u8 *, 5) = 0U;
            M2C_FIELD(arg0, u8 *, 4) = (u8) (M2C_FIELD(arg0, u8 *, 4) + 1);
        }
        func_8001EC0C();
        break;
    }
    func_8001F070();
}

INCLUDE_ASM("config/overlay/splat.us.ST17/../../../asm/ST17/ovl0__progbin_r3_st17.bin/nonmatchings/Code8010052C", func_8011A574);

void func_8011A710(u8 *work) {
    D_80122A7C[work[0x4]](work);
}

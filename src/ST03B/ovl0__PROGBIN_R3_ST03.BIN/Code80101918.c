#include "common.h"
#include "auto_draft.h"

/* Each handler receives the original work pointer. The index byte varies
 * with the work layout used by the corresponding table. */
extern void (*D_80115370[])(u8 *);
extern void (*D_801166A8[])(u8 *);
extern void (*D_801166B4[])(u8 *);

#include "stage_sprite_def.h"
u8 *func_8010FD1C(StageSpriteDef *, u8, u8, s16, s32, s32);
extern StageSpriteDef D_80115148[];
extern StageSpriteDef D_80115188[];
extern s32 D_801152E0;
extern u8 D_80115150;
extern u8 D_80115151;
extern s16 D_80115152;
extern s32 D_80115154;
extern u8 D_80115160;
extern u8 D_80115161;
extern s16 D_80115162;
extern s32 D_80115164;
extern u8 D_80115170;
extern u8 D_80115171;
extern s16 D_80115172;
extern s32 D_80115174;
extern u8 D_80115180;
extern u8 D_80115181;
extern s16 D_80115182;
extern s32 D_80115184;
extern u8 D_80115190;
extern u8 D_80115191;
extern s16 D_80115192;
extern s32 D_80115194;
extern u8 D_801151A0;
extern u8 D_801151A1;
extern s16 D_801151A2;
extern s32 D_801151A4;
extern u8 D_801151B0;
extern u8 D_801151B1;
extern s16 D_801151B2;
extern s32 D_801151B4;
extern u8 D_801151C0;
extern u8 D_801151C1;
extern s16 D_801151C2;
extern s32 D_801151C4;
extern u8 *D_8011CA70[];

/* Builds the four objects of the chosen set from their definitions. */
void func_80101918(s32 set) {
    StageSpriteDef *def;

    D_801152E0 = 1;
    switch (set) {
    case 0:
        def = D_80115148;
        D_8011CA70[0] = func_8010FD1C(def, D_80115150, D_80115151, D_80115152, D_80115154, 0);
        D_8011CA70[1] = func_8010FD1C(++def, D_80115160, D_80115161, D_80115162, D_80115164, 0);
        D_8011CA70[2] = func_8010FD1C(++def, D_80115170, D_80115171, D_80115172, D_80115174, 0);
        D_8011CA70[3] = func_8010FD1C(++def, D_80115180, D_80115181, D_80115182, D_80115184, 0);
        break;
    case 1:
        def = D_80115188;
        D_8011CA70[0] = func_8010FD1C(def, D_80115190, D_80115191, D_80115192, D_80115194, 0);
        D_8011CA70[1] = func_8010FD1C(++def, D_801151A0, D_801151A1, D_801151A2, D_801151A4, 0);
        D_8011CA70[2] = func_8010FD1C(++def, D_801151B0, D_801151B1, D_801151B2, D_801151B4, 0);
        D_8011CA70[3] = func_8010FD1C(++def, D_801151C0, D_801151C1, D_801151C2, D_801151C4, 0);
        break;
    }
}

/* Puts the four tracked objects into state 2. */
void func_80101B2C(void) {
    s16 i;

    for (i = 0; i < 4; i++) {
        D_8011CA70[i][8] = 2;
    }
}

#include "stage_st03_prop_entry.h"
extern s32 Sce_flag_test(s32);
extern void Sce_flag_on(s32);
extern void Sce_flag_off(s32);
extern void func_8001EB98(St03PropEntry *);
extern s8 D_800C1B61;
extern u16 D_800C1B72;
extern St03PropEntry D_801151C8[];
extern u8 D_80115364[];
extern u8 D_80115368[];

/* Advances a three-stage flag cycle on a timer and spawns that stage's entries. */
void func_80101B70(void) {
    s32 bits;
    u8 *count;
    u8 first;
    u8 i;

    bits = (Sce_flag_test(0x23B) << 1) | Sce_flag_test(0x23A);
    switch ((u8)bits) {
    case 0:
        count = (u8 *)&D_800C1B72;
        if (*(u16 *)count >= 0xB) {
            Sce_flag_on(0x23A);
            Sce_flag_off(0x23B);
            *(u16 *)count = 0;
        }
        break;
    case 1:
        count = (u8 *)&D_800C1B72;
        if (*(u16 *)count >= 0x15) {
            Sce_flag_off(0x23A);
            Sce_flag_on(0x23B);
            *(u16 *)count = 0;
        }
        break;
    case 2:
        count = (u8 *)&D_800C1B72;
        if (*(u16 *)count >= 0x1F) {
            Sce_flag_on(0x23A);
            Sce_flag_on(0x23B);
            *(u16 *)count = 0;
        }
        break;
    }
    if (D_800C1B61 == 8) {
        count = &D_80115368[(u8)bits];
        first = 0xA;
    } else {
        count = &D_80115364[(u8)bits];
        first = 2;
    }
    for (i = 0; i < *count; i++) {
        func_8001EB98(&D_801151C8[first + i]);
    }
}

void func_80101D18(u8 *work) {
    D_80115370[work[0x4]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80101918", func_80101D54);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80101918", func_80102224);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80101918", func_8010263C);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80101918", func_80102DBC);
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80101918", func_80103578);
M2C_UNK func_8001EC0C();
M2C_UNK func_8001F070();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80103A88(void) {
    func_8001EC0C();
    func_8001F070();
}

#include "stage_st03_model_set.h"
extern void func_8001EAE8(St03ModelEntry *);
extern u8 *D_800C4C6C[];
extern u32 D_8011536C;
extern St03ModelSet D_80116578[];
extern u8 *D_8011CB30[];

/* Loads every model of a set, records its pointer and marks its slot bit. */
void func_80103AB0(s8 set) {
    St03ModelSet *models;
    s16 i;
    s32 id;
    u8 *model;

    models = &D_80116578[set];
    D_8011536C = 0;
    for (i = 0; i < models->count; i++) {
        id = models->entries[i].id;
        func_8001EAE8(&models->entries[i]);
        model = D_8011CB30[id] = D_800C4C6C[id];
        model[6] &= 0xDF;
        D_8011536C |= 0x80000000 >> id;
    }
}

extern u32 D_8011536C;
extern u8 *D_8011CB30[];
s32 func_8002FE74(u8);
typedef void (*QueuedFn_80103BA0)(u8 *);

/* Runs the handler of every object queued in the bit mask. */
void func_80103BA0(void) {
    s32 i;
    u8 *obj;
    s32 kind;

    for (i = 0; D_8011536C != 0; i++) {
        if (D_8011536C & (0x80000000 >> i)) {
            obj = D_8011CB30[i];
            kind = func_8002FE74(obj[1]);
            switch (kind) {
            case 0x20:
                obj[8] = 2;
                (*(QueuedFn_80103BA0 ***)0x1F800058)[obj[2]][obj[4]](obj);
                break;
            case 0x60:
                obj[8] = 2;
                (*(QueuedFn_80103BA0 **)0x1F800060)[obj[2]](obj);
                break;
            }
            D_8011536C &= ~(0x80000000 >> i);
        }
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80101918", func_80103CC4);
u8 *func_80031418(void);
s32 func_80042238(M2C_UNK *);
extern u8 D_800B526D;
extern s16 D_800C0F96;
extern s16 D_800C0F9A;
extern u8 D_8011CA88;
extern M2C_UNK Player_work;

/* Spawns the object for the next cutscene step and locks the player. */
void func_80103DC4(u8 *actor) {
    u8 *obj;

    if (func_80042238(&Player_work) != 0) {
        obj = func_80031418();
        if (obj != NULL) {
            obj[0] = 1;
            obj[2] = 0x24;
            obj[4] = 4;
            M2C_FIELD(obj, s16 *, 0x14) = 0x1884;
            M2C_FIELD(obj, s16 *, 0x16) = -1;
            M2C_FIELD(obj, s16 *, 0x18) = 0x5CDF;
            obj[3] = 0;
            M2C_FIELD(obj, s16 *, 0x56) = 0;
            obj[0xE] = 0;
            M2C_FIELD(obj, s32 *, 0x1C) = M2C_FIELD(obj, s16 *, 0x14) << 16;
            M2C_FIELD(obj, s32 *, 0x20) = M2C_FIELD(obj, s16 *, 0x16) << 16;
            M2C_FIELD(obj, s32 *, 0x24) = M2C_FIELD(obj, s16 *, 0x18) << 16;
            M2C_FIELD(actor, u8 **, 0x24) = obj;
        }
        D_800C0F9A = 0;
        D_800C0F96 = 0;
        D_8011CA88 = 0;
        D_800B526D = (D_800B526D | 0x20) & 0xBF;
        actor[5] = 0;
        actor[6] = 0;
        actor[7] = 0;
        actor[4]++;
    }
}

INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80101918", func_80103EBC);
M2C_UNK func_80039820();
M2C_UNK func_80042314(M2C_UNK *);
extern s8 D_800A395C;
extern u8 D_800B526D;
extern s32 D_800B55D8;
extern s32 D_800B55DC;
extern s32 D_800B55E0;
extern s16 D_800B55E8;
extern s16 D_800B55EA;
extern s16 D_800B55EC;
extern s16 D_800B55F0;
extern s16 D_800B55F2;
extern s16 D_800B55F4;
extern s16 D_800C0F96;
extern s16 D_800C0F9A;
extern u8 D_8011CA88;
extern M2C_UNK Player_work;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_801041C8(void *arg0) {
    u8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 5);
    switch (temp_v1) {                              /* irregular */
    case 0:
        if (D_8011CA88 != 0) {
            D_800B55E8 = 0x1884;
            D_800B55EA = -1;
            D_800B55EC = 0x407E;
            D_800B55D8 = 0x18840000;
            D_800B55DC = 0xFFFF0000;
            D_800B55E0 = 0x407E0000;
            D_800B55F0 = 0;
            D_800B55F2 = 0x800;
            D_800B55F4 = 0;
            D_800B526D |= 0x10;
            M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s16 *, 0x18) = 0x413C;
            M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s32 *, 0x24) = 0x413C0000;
        }
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xC) = 0x69;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 0xD) = 0;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 8) = 0;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s8 *, 4) = 0;
        D_800C0F9A = 0;
        D_800C0F96 = 0;
        M2C_FIELD(arg0, u8 *, 5) = (u8) (M2C_FIELD(arg0, u8 *, 5) + 1);
        return;
    case 1:
        func_80042314(&Player_work);
        D_800A395C = 1;
        func_80039820();
        M2C_FIELD(arg0, s8 *, 0) = 0;
        return;
    }
}

void func_80104328(u8 *work) {
    D_801166A8[work[0x4]](work);
}

#include "stage_find_object.h"
extern StageFindObject D_8009F108[];
extern u16 D_800B51C4;
extern u16 D_800B51C6;
extern u16 D_800B51C8;
extern u16 D_800B5206;
extern s8 D_8011CA90;

/* Finds the type 9 object of kind 2 and copies the camera setup for it. */
void func_80104364(u8 *actor) {
    StageFindObject *obj;
    s32 i;

    if (func_80042238(&Player_work) != 0) {
        for (i = 0, obj = D_8009F108; i < 16; i++, obj++) {
            if (obj->active && obj->type == 9 && obj->kind == 2) {
                break;
            }
        }
        M2C_FIELD(actor, StageFindObject **, 0x24) = obj;
        D_800B526D |= 0x10;
        D_800B55F0 = 0;
        D_800B55F4 = 0;
        D_8011CA90 = 0;
        D_800B55E8 = D_800B51C4;
        D_800B55EA = D_800B51C6;
        D_800B55EC = D_800B51C8;
        D_800B55D8 = D_800B51C4 << 16;
        D_800B55DC = D_800B51C6 << 16;
        D_800B55E0 = D_800B51C8 << 16;
        D_800B55F2 = D_800B5206;
        actor[5] = 0;
        actor[6] = 0;
        actor[7] = 0;
        actor[4]++;
    }
}

void MojiTaskExec2(s32, s32);
s32 func_8001DE84(void);
M2C_UNK func_8001E6C0(M2C_UNK, M2C_UNK, M2C_UNK);
s16 func_80031198(u8 *, void *);
void func_80031824(s32);
void func_80053AA4(s32);
extern s32 D_800BC740;
extern s32 D_800BC744;
extern s32 D_800BC748;
extern s32 D_800BC770;
extern s32 D_800BC774;
extern s32 D_800BC778;
extern s32 Moji_flag;

/* Cutscene: shows the message, then walks the companion and turns the camera to follow. */
void func_801044A4(u8 *actor) {
    u8 *player = (u8 *)&Player_work;
    u8 *obj;

    switch (actor[5]) {
    case 0:
        MojiTaskExec2(0, 0x70);
        M2C_FIELD(actor, u8 **, 0x24)[0xD] = 1;
        M2C_FIELD(actor, u8 **, 0x24)[0xE] = 8;
        D_800B55E8 = -0xB12;
        D_800B55EA = -1;
        D_800B55EC = -0x5289;
        D_800B55D8 = -0x0B120000;
        D_800B55DC = -0x10000;
        D_800B55E0 = 0xAD770000;
        D_800B55F0 = 0;
        D_800B526D |= 0x10;
        D_800B55F2 = func_80031198(player + 0x438, M2C_FIELD(actor, u8 **, 0x24) + 0x14);
        D_800B55F4 = 0;
        func_8001E6C0(0, 0, 0);
        D_800BC740 = 0xF6400000;
        D_800BC744 = 0xFF7C0000;
        D_800BC748 = 0xAEB90000;
        D_800BC770 = 0x08000000;
        D_800BC774 = 0;
        D_800BC778 = 0;
        *player &= 0xFD;
        actor[5]++;
        break;
    case 1:
        if (!(Moji_flag & 0x08000000)) {
            *player |= 2;
            M2C_FIELD(actor, u8 **, 0x24)[0xD] = 1;
            M2C_FIELD(actor, u8 **, 0x24)[0xE] = 2;
            M2C_FIELD(M2C_FIELD(actor, u8 **, 0x24), s16 *, 0x44) = 0x320;
            D_800A395C = 1;
            func_80039820();
            actor[5]++;
        }
        break;
    case 2:
        obj = M2C_FIELD(actor, u8 **, 0x24);
        if (M2C_FIELD(obj, s16 *, 0x56) == 0x800) {
            D_800B526D |= 0x10;
            D_800B55F2 = func_80031198(player + 0x14, M2C_FIELD(actor, u8 **, 0x24) + 0x14);
            if (M2C_FIELD(M2C_FIELD(actor, u8 **, 0x24), s16 *, 0x18) >= -0x3B23) {
                M2C_FIELD(M2C_FIELD(actor, u8 **, 0x24), s16 *, 0x56) = 0xC00;
            }
        } else if (M2C_FIELD(obj, s16 *, 0x14) >= 0x12D) {
            func_80031824((s32)obj);
        }
        if (M2C_FIELD(M2C_FIELD(actor, u8 **, 0x24), s8 *, 0) == 0) {
            actor[5] = 0;
            actor[4]++;
        }
        break;
    }
    if (func_8001DE84() != 0 && actor[4] == 1) {
        *(u8 *)&D_8011CA90 = 1;
        func_80053AA4(0);
        actor[5] = 0;
        actor[4]++;
    }
}

void func_8001D974(void);

/* Cutscene step: moves the camera and releases the player, then ends itself. */
void func_80104778(u8 *actor) {
    u8 *player = (u8 *)&Player_work;

    switch (actor[5]) {
    case 0:
        if (*(u8 *)&D_8011CA90 != 0) {
            D_800B55E8 = -0xB12;
            D_800B55EA = -1;
            D_800B55EC = -0x5289;
            D_800B55D8 = -0x0B120000;
            D_800B55DC = -0x10000;
            D_800B55E0 = 0xAD770000;
            D_800B55F0 = 0;
            D_800B55F2 = 0x800;
            D_800B55F4 = 0;
            *player |= 2;
            D_800B526D |= 0x10;
            func_80031824(M2C_FIELD(actor, s32 *, 0x24));
            D_800A395C = 1;
            func_80039820();
        }
        actor[5]++;
        break;
    case 1:
        func_80042314((M2C_UNK *)player);
        func_8001D974();
        actor[0] = 0;
        break;
    }
}

void func_8010489C(u8 *work) {
    D_801166B4[work[0x4]](work);
}

INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80101918", func_801048D8);
RODATA_FILE(01);
RODATA_WORDS(D_80100108, "0xFFFF1637, 0x00004E3A");
INCLUDE_ASM("config/overlay/splat.us.ST03B/../../../asm/ST03B/ovl0__PROGBIN_R3_ST03.BIN/nonmatchings/Code80101918", func_801048E0);
M2C_UNK func_80030150(void *, void *);
extern s32 (*D_80116790[])();

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80104A74(void *arg0) {
    D_80116790[M2C_FIELD(arg0, s8 *, 0xC)]();
    func_80030150(arg0 + 0x428, arg0 + 0x438);
    func_80030150(arg0 + 0x1C, arg0 + 0x14);
}

M2C_UNK func_8001E6C0(M2C_UNK, M2C_UNK, M2C_UNK);
extern s8 D_800B51B8;
extern s8 D_800B51B9;
extern s32 D_800B51BC;
extern M2C_UNK *D_800BC7F0;
extern M2C_UNK D_801166C0;
extern M2C_UNK D_80116768;

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_80104AD4(void *arg0) {
    func_8001E6C0(0, 0, 0);
    D_800BC7F0 = &D_801166C0;
    M2C_FIELD(arg0, M2C_UNK **, 0xA4) = &D_80116768;
    D_800B51B8 = 3;
    D_800B51B9 = 0;
    D_800B51BC = 0;
}


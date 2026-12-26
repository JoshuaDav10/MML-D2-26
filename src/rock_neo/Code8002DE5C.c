#include "common.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code8002DE5C", func_8002DE5C);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code8002DE5C", func_8002DEEC);
INCLUDE_ASM("config/../asm/rock_neo/nonmatchings/Code8002DE5C", func_8002E3D0);
/* Clears every object pool and its two bit words, and numbers the slots: the
   second byte of a slot holds the pool in its high bits and the index in the low
   ones. The players are only cleared when asked for. */
void func_8002E7A8(s32 clearPlayers) {
    typedef struct { u8 state, id, pad02[0x22]; } Slot24_8002E7A8;
    typedef struct { u8 state, id, pad02[0x46]; } Slot48_8002E7A8;
    typedef struct { u8 state, id, pad02[0x4E]; } Slot50_8002E7A8;
    typedef struct { u8 state, id, pad02[0x10A]; } Slot10C_8002E7A8;
    typedef struct { u8 state, id, pad02[0x3BE]; } Slot3C0_8002E7A8;
    typedef struct { u8 state, id, pad02[0x5A2]; } Slot5A4_8002E7A8;
    typedef struct { u8 state, id, pad02[0x5F2]; } Slot5F4_8002E7A8;
    extern Slot5F4_8002E7A8 Player_work[];
    extern Slot10C_8002E7A8 D_800BFB20[];
    extern Slot3C0_8002E7A8 D_8009F108[];
    extern Slot5A4_8002E7A8 D_800C3580[];
    extern Slot10C_8002E7A8 D_8009CF88[];
    extern Slot48_8002E7A8 D_800A3B40[];
    extern Slot24_8002E7A8 D_800A2D08[];
    extern Slot50_8002E7A8 D_800BF118[];
    extern u8 D_800BBA90[];
    void func_800177CC();
    extern s32 D_800989F0, D_80098A60, D_800987E8, D_8009880C, D_80098B20, D_80098B64;
    extern s32 D_800987CC, D_80098808, D_80098838, D_8009883C, D_800988C8, D_800988CC;
    extern s32 D_800987EC, D_80098818, D_800989CC, D_80098A4C;
    s32 pool;
    u32 i;

    if (clearPlayers != 0) {
        pool = 0;
        func_800177CC(Player_work, (u8 *)Player_work + 0xBE4);
        for (i = 0; i < 2; i++) {
            Player_work[i].id = pool | i;
        }
    }

    pool = 0x10;
    func_800177CC(D_800BFB20, (u8 *)D_800BFB20 + 0x10BC);
    D_800989F0 = 0;
    D_80098A60 = 0;
    for (i = 0; i < 0x10; i++) {
        D_800BFB20[i].id = pool | i;
    }

    pool = 0x20;
    func_800177CC(D_8009F108, (u8 *)D_8009F108 + 0x3BFC);
    D_800987E8 = 0;
    D_8009880C = 0;
    for (i = 0; i < 0x10; i++) {
        D_8009F108[i].id = pool | i;
    }

    pool = 0x40;
    func_800177CC(D_800C3580, (u8 *)D_800C3580 + 0x168C);
    D_80098B20 = 0;
    D_80098B64 = 0;
    for (i = 0; i < 0x4; i++) {
        D_800C3580[i].id = pool | i;
    }

    pool = 0x60;
    func_800177CC(D_8009CF88, (u8 *)D_8009CF88 + 0x217C);
    D_800987CC = 0;
    D_80098808 = 0;
    for (i = 0; i < 0x20; i++) {
        D_8009CF88[i].id = pool | i;
    }

    pool = 0x80;
    func_800177CC(D_800A3B40, (u8 *)D_800A3B40 + 0x11FC);
    D_80098838 = 0;
    D_8009883C = 0;
    D_800988C8 = 0;
    D_800988CC = 0;
    for (i = 0; i < 0x40; i++) {
        D_800A3B40[i].id = pool | i;
    }

    pool = 0xC0;
    func_800177CC(D_800A2D08, (u8 *)D_800A2D08 + 0x23C);
    D_800987EC = 0;
    D_80098818 = 0;
    for (i = 0; i < 0x10; i++) {
        D_800A2D08[i].id = pool | i;
    }

    pool = 0xE0;
    func_800177CC(D_800BF118, (u8 *)D_800BF118 + 0x9FC);
    D_800989CC = 0;
    D_80098A4C = 0;
    for (i = 0; i < 0x20; i++) {
        D_800BF118[i].id = pool | i;
    }

    func_800177CC(D_800BBA90, D_800BBA90 + 0x264);
    func_800177CC(0x8015BC00, 0x8015BFFC);
}

/* Creates the objects of a placement list: one record of 0x14 bytes each, ended
   by a state byte of -1. The kind picks the pool, players only when asked for. */
void func_8002EA50(void *list, s32 withPlayers) {
    typedef struct { s16 x, y, z, w; } Vec_8002EA50;
    typedef struct {
        s8 state;
        u8 kind;
        union { u16 half; u8 bytes[2]; } id;
        u16 flags;
        u8 pad06;
        u8 angle;
        s32 script;
        Vec_8002EA50 pos;
    } Record_8002EA50;
    typedef struct {
        u8 state;
        u8 slot;
        u16 id;
        u16 flags;
        u8 pad06[2];
        s32 x08;
        s32 script;
        s32 pad10;
        Vec_8002EA50 pos;
        s32 fixed[3];
        s32 pad28;
        Vec_8002EA50 from;
        s32 fixedFrom[3];
        u8 pad40[0x14];
        Vec_8002EA50 rot;
        Vec_8002EA50 turn;
        u8 pad64[0x590];
    } Object_8002EA50;
    typedef struct {
        u8 state;
        u8 slot;
        u16 id;
        u16 flags;
        u8 pad06[6];
        s32 script;
        s32 pad10;
        Vec_8002EA50 pos;
        s16 at[4];
        u8 pad24[0x14];
        Vec_8002EA50 from;
    } Small_8002EA50;
    extern Object_8002EA50 Player_work2;
    extern s32 D_8009888C;
    typedef struct {
        s32 on : 8;
        s32 area : 16;
        s32 rest : 8;
    } Mission_8002EA50;
    typedef struct {
        u8 pad00[0x50];
        s16 area;
        u8 pad52[0x26];
        Mission_8002EA50 mission;
        u8 pad7C[0x40];
    } Game_8002EA50;
    extern Game_8002EA50 Game_work;
    void *func_80031418();
    void *func_80031498();
    void *func_80031518();
    void *func_80031618();
    void *func_800316BC();
    void *func_80031734();
    Object_8002EA50 *object;
    Small_8002EA50 *small;
    Object_8002EA50 *player;
    Mission_8002EA50 *mission;

#define record ((Record_8002EA50 *)list)
#define PLACE_8002EA50(o) \
    (o)->state = record->state; \
    (o)->id = record->id.half; \
    (o)->flags = record->flags
#define MOVE_8002EA50(o) \
    (o)->fixed[0] = (o)->fixedFrom[0] = record->pos.x << 16; \
    (o)->fixed[1] = (o)->fixedFrom[1] = record->pos.y << 16; \
    (o)->fixed[2] = (o)->fixedFrom[2] = record->pos.z << 16; \
    (o)->from = record->pos; \
    (o)->pos = (o)->from; \
    (o)->rot.x = (o)->turn.x = 0; \
    (o)->rot.y = (o)->turn.y = record->angle * 0x10; \
    (o)->rot.z = (o)->turn.z = 0

    for (; record->state != -1; list = record + 1) {
        switch (record->kind) {
        case 0:
            if (withPlayers) {
                player = &Player_work2;
                D_8009888C |= 0x80000000U >> record->id.bytes[1];
                if (record->id.bytes[1] == 0) {
                    player--;
                }
                PLACE_8002EA50(player);
                player->script = record->script;
                player->x08 = 0;
                MOVE_8002EA50(player);
            }
            break;
        case 0x20:
            object = func_80031418();
            goto place;
        case 0x40:
            object = func_80031498();
            goto place;
        case 0x60:
            if (record->id.bytes[0] == 0x11) {
                mission = &Game_work.mission;
                if (mission->on == 0) {
                    break;
                }
                if (mission->area != Game_work.area) {
                    break;
                }
            }
            object = func_80031518();
place:
            if (object != NULL) {
                PLACE_8002EA50(object);
                object->script = record->script;
                MOVE_8002EA50(object);
            }
            break;
        case 0x80:
            small = func_80031618();
            goto place_small;
        case 0xC0:
            small = func_800316BC();
            if (small != NULL) {
                PLACE_8002EA50(small);
                small->script = record->script;
                small->pos = record->pos;
            }
            break;
        case 0xE0:
            small = func_80031734();
place_small:
            if (small != NULL) {
                PLACE_8002EA50(small);
                small->script = record->script;
                small->from = record->pos;
                small->at[0] = record->pos.x;
                small->at[1] = record->pos.y;
                small->at[2] = record->pos.z;
            }
            break;
        }
    }
#undef record
#undef PLACE_8002EA50
#undef MOVE_8002EA50
}

/* Applies a command to every live work slot of the kinds chosen by a bit mask:
   0x80 closes the slot, any other command toggles or sets its two flip bits. */
void Obj_work_flag_change(s32 kinds, s32 command) {
    extern u8 Player_work[], D_8009F108[], D_800C3580[], D_800BFB20[], D_8009CF88[];
    extern u8 D_800A3B40[], D_800A2D08[], D_800BF118[], D_800BBA90[];
    extern s32 D_8009888C, D_800987E8, D_80098B20, D_800989F0, D_800987CC;
    extern s32 D_800987EC, D_800989CC;
    extern s32 D_80098838[];
    void func_80052528();
    void func_80031824();
    void func_8003187C();
    void func_80031930();
    void func_800318D8();
    void func_80031988();
    void func_80031A4C();
    void Close_EVE_WORK();
    u8 *object;
    u8 *slot;
    u8 *part;
    s32 flags;
    s32 i;
    s32 j;

    if (kinds & 1) { /* players */
        object = Player_work;
        flags = D_8009888C;
        for (i = 0; i < 2; i++, object += 0x5F4) {
            if ((flags << i) < 0) {
                if (command & 0x80) {
                    D_8009888C &= ~(0x80000000U >> i);
                    object[0] = 0;
                } else {
                    func_8002F3A8(object, command);
                }
            }
        }
    }
    if (kinds & 0x2) { /* actors */
        object = D_8009F108;
        flags = D_800987E8;
        for (i = 0; i < 0x10; i++, object += 0x3c0) {
            if ((flags << i) < 0) {
                if (command & 0x80) {
                    func_80052528(object);
                    func_80031824(object);
                } else {
                    func_8002F3A8(object, command);
                }
            }
        }
    }
    if (kinds & 0x4) { /* large actors */
        object = D_800C3580;
        flags = D_80098B20;
        for (i = 0; i < 4; i++, object += 0x5a4) {
            if ((flags << i) < 0) {
                if (command & 0x80) {
                    func_80052528(object);
                    func_8003187C(object);
                } else {
                    func_8002F3A8(object, command);
                }
            }
        }
    }
    if (kinds & 0x8) { /* shots */
        object = D_800BFB20;
        flags = D_800989F0;
        for (i = 0; i < 0x10; i++, object += 0x10c) {
            if ((flags << i) < 0) {
                if (command & 0x80) {
                    func_80052528(object);
                    func_80031930(object);
                } else {
                    func_8002F3A8(object, command);
                }
            }
        }
    }
    if (kinds & 0x10) { /* effects */
        object = D_8009CF88;
        flags = D_800987CC;
        for (i = 0; i < 0x20; i++, object += 0x10c) {
            if ((flags << i) < 0 || (object[0] & 3)) {
                if (command & 0x80) {
                    func_80052528(object);
                    func_800318D8(object);
                } else {
                    func_8002F3A8(object, command);
                }
            }
        }
    }
    if (kinds & 0x20) { /* pool slots of type 0x80 and up */
        slot = D_800A3B40;
        for (i = 0; i < 2; i++) {
            flags = D_80098838[i];
            for (j = 0; j < 0x20; j++, slot += 0x48) {
                if ((flags << j) < 0 && slot[2] >= 0x80) {
                    if (command & 0x80) {
                        func_80031988(slot);
                    } else {
                        func_8002F3A8(slot, command);
                    }
                }
            }
        }
    }
    if (kinds & 0x40) { /* pool slots of type below 0x80 */
        slot = D_800A3B40;
        for (i = 0; i < 2; i++) {
            flags = D_80098838[i];
            for (j = 0; j < 0x20; j++, slot += 0x48) {
                if ((flags << j) < 0 && slot[2] < 0x80) {
                    if (command & 0x80) {
                        func_80031988(slot);
                    } else {
                        func_8002F3A8(slot, command);
                    }
                }
            }
        }
    }
    if (kinds & 0x80) { /* event slots */
        object = D_800A2D08;
        flags = D_800987EC;
        for (i = 0; i < 0x10; i++, object += 0x24) {
            if ((flags << i) < 0) {
                if (command & 0x80) {
                    Close_EVE_WORK(object);
                } else {
                    func_8002F3A8(object, command);
                }
            }
        }
    }
    if (kinds & 0x100) { /* pickups */
        object = D_800BF118;
        flags = D_800989CC;
        for (i = 0; i < 0x20; i++, object += 0x50) {
            if ((flags << i) < 0) {
                if (command & 0x80) {
                    func_80052528(object);
                    func_80031A4C(object);
                } else {
                    func_8002F3A8(object, command);
                }
            }
        }
    }
    if (kinds & 0x200) { /* screen parts: their flip bits are in the first byte */
        part = D_800BBA90;
        for (i = 0; i < 0xB; i++, part += 0x38) {
            if (part[0] & 3) {
                if (command & 0x80) {
                    part[0] = 0;
                } else {
                    if (command & 1) {
                        part[0] ^= 1;
                    }
                    if (command & 4) {
                        part[0] ^= 2;
                    }
                    if (command & 2) {
                        part[0] |= 1;
                    }
                    if (command & 8) {
                        part[0] |= 2;
                    }
                }
            }
        }
    }
}

/* Toggles or sets the two flip bits of an object from a command mask. */
void func_8002F3A8(u8 *object, s32 mask) {
    if (mask & 1) {
        object[6] ^= 1;
    }
    if (mask & 4) {
        object[6] ^= 2;
    }
    if (mask & 2) {
        object[6] |= 1;
    }
    if (mask & 8) {
        object[6] |= 2;
    }
}

/* Carries the live work slots of the chosen kinds over to a new area: a slot with
   flag 0x20 stays and is moved by the shift, if there is one; any other is closed. */
void func_8002F420(s32 kinds, void *shift) {
    extern u8 D_8009F108[], D_800C3580[], D_800BFB20[], D_8009CF88[];
    extern u8 D_800A3B40[], D_800A2D08[], D_800BF118[];
    extern s32 D_800987E8, D_80098B20, D_800989F0, D_800987CC, D_800987EC, D_800989CC;
    extern s32 D_80098838[];
    void func_8002F884();
    void func_8002F928();
    void func_8002F998();
    void func_80031824();
    void func_8003187C();
    void func_80031930();
    void func_800318D8();
    void func_80031988();
    void func_80031A4C();
    void Close_EVE_WORK();
    u8 *slot;
    s32 flags;
    s32 i;
    s32 j;

    if (kinds & 0x2) { /* actors */
        u8 *object = D_8009F108;

        flags = D_800987E8;
        for (i = 0; i < 0x10; i++, object += 0x3c0) {
            if ((flags << i) < 0) {
                if (object[6] & 0x20) {
                    if (shift != NULL) {
                        func_8002F884(object, shift);
                    }
                } else {
                    func_80031824(object);
                }
            }
        }
    }
    if (kinds & 0x4) { /* large actors */
        u8 *object = D_800C3580;

        flags = D_80098B20;
        for (i = 0; i < 4; i++, object += 0x5a4) {
            if ((flags << i) < 0) {
                if (object[6] & 0x20) {
                    if (shift != NULL) {
                        func_8002F884(object, shift);
                    }
                } else {
                    func_8003187C(object);
                }
            }
        }
    }
    if (kinds & 0x8) { /* shots */
        u8 *object = D_800BFB20;

        flags = D_800989F0;
        for (i = 0; i < 0x10; i++, object += 0x10c) {
            if ((flags << i) < 0) {
                if (object[6] & 0x20) {
                    if (shift != NULL) {
                        func_8002F884(object, shift);
                    }
                } else {
                    func_80031930(object);
                }
            }
        }
    }
    if (kinds & 0x10) { /* effects */
        u8 *object = D_8009CF88;

        flags = D_800987CC;
        for (i = 0; i < 0x20; i++, object += 0x10c) {
            if ((flags << i) < 0) {
                if (object[6] & 0x20) {
                    if (shift != NULL) {
                        func_8002F884(object, shift);
                    }
                } else {
                    func_800318D8(object);
                }
            }
        }
    }
    if (kinds & 0x20) { /* pool slots of type 0x80 and up */
        slot = D_800A3B40;
        for (i = 0; i < 2; i++) {
            flags = D_80098838[i];
            for (j = 0; j < 0x20; j++, slot += 0x48) {
                if ((flags << j) < 0 && slot[2] >= 0x80) {
                    if (slot[6] & 0x20) {
                        if (shift != NULL) {
                            func_8002F928(slot, shift);
                        }
                    } else {
                        func_80031988(slot);
                    }
                }
            }
        }
    }
    if (kinds & 0x40) { /* pool slots of type below 0x80 */
        slot = D_800A3B40;
        for (i = 0; i < 2; i++) {
            flags = D_80098838[i];
            for (j = 0; j < 0x20; j++, slot += 0x48) {
                if ((flags << j) < 0 && slot[2] < 0x80) {
                    if (slot[6] & 0x20) {
                        if (shift != NULL) {
                            func_8002F928(slot, shift);
                        }
                    } else {
                        func_80031988(slot);
                    }
                }
            }
        }
    }
    if (kinds & 0x80) { /* event slots */
        u8 *object = D_800A2D08;

        flags = D_800987EC;
        for (i = 0; i < 0x10; i++, object += 0x24) {
            if ((flags << i) < 0) {
                if (object[6] & 0x20) {
                    if (shift != NULL) {
                        func_8002F998(object, shift);
                    }
                } else {
                    Close_EVE_WORK(object);
                }
            }
        }
    }
    if (kinds & 0x100) { /* pickups */
        u8 *object = D_800BF118;

        flags = D_800989CC;
        for (i = 0; i < 0x20; i++, object += 0x50) {
            if ((flags << i) < 0) {
                if (object[6] & 0x20) {
                    if (shift != NULL) {
                        func_8002F928(object, shift);
                    }
                } else {
                    func_80031A4C(object);
                }
            }
        }
    }
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8002F884(void *arg0, void *arg1) {
    M2C_FIELD(arg0, u16 *, 0x14) = (u16) (M2C_FIELD(arg0, u16 *, 0x14) + M2C_FIELD(arg1, u16 *, 0));
    M2C_FIELD(arg0, u16 *, 0x18) = (u16) (M2C_FIELD(arg0, u16 *, 0x18) + M2C_FIELD(arg1, u16 *, 4));
    M2C_FIELD(arg0, s32 *, 0x1C) = (s32) (M2C_FIELD(arg0, s32 *, 0x1C) + ((s16) M2C_FIELD(arg1, u16 *, 0) << 0x10));
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + ((s16) M2C_FIELD(arg1, u16 *, 4) << 0x10));
    M2C_FIELD(arg0, u16 *, 0x2C) = (u16) (M2C_FIELD(arg0, u16 *, 0x2C) + M2C_FIELD(arg1, u16 *, 0));
    M2C_FIELD(arg0, u16 *, 0x30) = (u16) (M2C_FIELD(arg0, u16 *, 0x30) + M2C_FIELD(arg1, u16 *, 4));
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + ((s16) M2C_FIELD(arg1, u16 *, 0) << 0x10));
    M2C_FIELD(arg0, s32 *, 0x3C) = (s32) (M2C_FIELD(arg0, s32 *, 0x3C) + ((s16) M2C_FIELD(arg1, u16 *, 4) << 0x10));
}

/* Machine translation. Byte-exact, not yet read or named by a person. */
void func_8002F928(void *arg0, void *arg1) {
    if (M2C_FIELD(arg0, u8 *, 0) & 4) {
        M2C_FIELD(arg0, u16 *, 0x38) = (u16) (M2C_FIELD(arg0, u16 *, 0x38) + M2C_FIELD(arg1, u16 *, 0));
        M2C_FIELD(arg0, u16 *, 0x3C) = (u16) (M2C_FIELD(arg0, u16 *, 0x3C) + M2C_FIELD(arg1, u16 *, 4));
        return;
    }
    M2C_FIELD(arg0, u16 *, 0x1C) = (u16) (M2C_FIELD(arg0, u16 *, 0x1C) + M2C_FIELD(arg1, u16 *, 0));
    M2C_FIELD(arg0, u16 *, 0x20) = (u16) (M2C_FIELD(arg0, u16 *, 0x20) + M2C_FIELD(arg1, u16 *, 4));
}


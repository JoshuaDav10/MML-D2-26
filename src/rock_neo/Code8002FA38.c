#include "common.h"

/* Keep these routines in link order. */
/* Looks the object up in a list of model entries by pool class (from byte 1), kind
   (byte 2) and variant, and gives it the entry's model pointer. Actors (0x20, 0x40) also
   get the joint table (0xF8), joint offsets (0x9C), packed poses (0xA0) and the table of
   animation steps (0x90, from the entry's last word). Returns 1 when found. */
s32 func_8002FA38(u8 *object, s32 *list, u8 *variant) {
    typedef struct {
        u8 kind;
        u8 id;
        u8 variant;
        u8 pad03;
        s32 model;
        s32 *motion;
        s32 anim_tbl; /* goes to 0x90 of the object: the table of animation steps */
    } Entry_8002FA38;
    extern s32 D_87654321;
    void func_80017684();
    s32 func_8002FE74();
    s32 count;
    s32 kind;
    s32 i;
    Entry_8002FA38 *entry;
    s32 unused[2]; /* only for the size of the stack frame */

    count = *list++;
    kind = func_8002FE74(object[1]);
    entry = (Entry_8002FA38 *)list;
    if (kind == 0x60 && object[2] >= 0x80) {
        kind = 0x10;
    }
    i = 0;
    if (count > 0) {
        do {
            if (kind == entry->kind && object[2] == entry->id && (variant == 0 || *variant == entry->variant)) {
                switch (kind) {
                case 0x20:
                case 0x40:
                    func_80017684(entry->model + 0x10, object + 0xF8, 0x18);
                    *(s32 *)(object + 0x9C) = entry->motion[0];
                    *(s32 **)(object + 0xA0) = entry->motion + 1;
                    *(s32 *)(object + 0x88) = entry->model;
                    *(s32 *)(object + 0x90) = entry->anim_tbl;
                    break;
                case 0x10:
                case 0x60:
                    *(s32 *)(object + 0x88) = entry->model;
                    break;
                case 0x80:
                case 0xE0:
                    *(s32 *)(object + 0x14) = entry->model;
                    break;
                }
                return 1;
            }
            i++;
            entry++;
        } while (i < count);
    }
    D_87654321 = 0;
    return 0;
}

/* Closes every live work slot whose model data lies below 0x80190000, the memory
   that is about to be loaded over. */
void func_8002FBF4(void) {
    extern u8 D_8009F108[], D_800C3580[], D_800BFB20[], D_8009CF88[];
    extern u8 D_800A3B40[], D_800BF118[];
    extern s32 D_800987E8, D_80098B20, D_800989F0, D_800987CC, D_800989CC;
    extern s32 D_80098838[];
    void func_80052528();
    void func_80031824();
    void func_8003187C();
    void func_80031930();
    void func_800318D8();
    void func_80031988();
    void func_80031A4C();
    u8 *object;
    u8 *slot;
    s32 flags;
    s32 i;
    s32 j;

    object = D_8009F108; /* actors */
    flags = D_800987E8;
    for (i = 0; i < 0x10; i++, object += 0x3c0) {
        if ((flags << i) < 0 && *(u32 *)(object + 0x88) < 0x80190000) {
            func_80052528(object);
            func_80031824(object);
        }
    }

    object = D_800C3580; /* big actors */
    flags = D_80098B20;
    for (i = 0; i < 4; i++, object += 0x5a4) {
        if ((flags << i) < 0 && *(u32 *)(object + 0x88) < 0x80190000) {
            func_80052528(object);
            func_8003187C(object);
        }
    }

    object = D_800BFB20; /* player shots */
    flags = D_800989F0;
    for (i = 0; i < 0x10; i++, object += 0x10c) {
        if ((flags << i) < 0 && *(u32 *)(object + 0x88) < 0x80190000) {
            func_80052528(object);
            func_80031930(object);
        }
    }

    object = D_8009CF88; /* shots */
    flags = D_800987CC;
    for (i = 0; i < 0x20; i++, object += 0x10c) {
        if ((flags << i) < 0 && *(u32 *)(object + 0x88) < 0x80190000) {
            func_80052528(object);
            func_800318D8(object);
        }
    }

    slot = D_800A3B40; /* effects */
    for (i = 0; i < 2; i++) {
        flags = D_80098838[i];
        for (j = 0; j < 0x20; j++, slot += 0x48) {
            if ((flags << j) < 0 && *(u32 *)(slot + 0x14) < 0x80190000) {
                func_80031988(slot);
            }
        }
    }

    object = D_800BF118; /* small objects */
    flags = D_800989CC;
    for (i = 0; i < 0x20; i++, object += 0x50) {
        if ((flags << i) < 0 && *(u32 *)(object + 0x14) < 0x80190000) {
            func_80052528(object);
            func_80031A4C(object);
        }
    }
}


#include "common.h"
#include "memory_map.h"
#include "rock_neo/obj_work.h"
#include "rock_neo/part_kinds.h"
#include "auto_draft.h"

/* Keep these routines in link order. */
/* Looks the object up in a list of model entries by pool class (from byte 1), kind
   (byte 2) and variant, and gives it the entry's model pointer. Actors (0x20, 0x40) also
   get the joint table, joint offsets, packed poses and the table of
   animation steps (from the entry's last word). Returns 1 when found. */
s32 Obj_model_entry_set(MODEL_OBJ *object, s32 *list, u8 *variant) {
    typedef struct {
        u8 kind;
        u8 id;
        u8 variant;
        u8 pad03;
        s32 model;
        s32 *motion;
        s32 anim_tbl; /* goes to 0x90 of the object: the table of animation steps */
    } Entry_8002FA38;
    extern s32 D_87654321; /* not a real address: writing to it stops the program when no entry fits */
    void Mem_copy_words();
    s32 Obj_class_from_id();
    s32 count;
    s32 kind;
    s32 i;
    Entry_8002FA38 *entry;
    s32 unused[2]; /* only for the size of the stack frame */

    count = *list++;
    kind = Obj_class_from_id(((OBJ_WORK *)object)->id);
    entry = (Entry_8002FA38 *)list;
    if (kind == 0x60 && ((OBJ_WORK *)object)->kind >= 0x80) {
        kind = 0x10;
    }
    i = 0;
    if (count > 0) {
        do {
            if (kind == entry->kind && ((OBJ_WORK *)object)->kind == entry->id && (variant == 0 || *variant == entry->variant)) {
                switch (kind) {
                case 0x20:
                case 0x40:
                    Mem_copy_words(entry->model + 0x10, &object->joint_table[0], 0x18);
                    object->joint_offsets = entry->motion[0];
                    object->packed_poses = entry->motion + 1;
                    object->model = entry->model;
                    object->anim_step_table = entry->anim_tbl;
                    break;
                case 0x10:
                case 0x60:
                    object->model = entry->model;
                    break;
                case 0x80:
                case 0xE0:
                    object->sprite_model = entry->model;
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
void Obj_free_below_load_area(void) {
    extern u8 Actor_pool[], Big_actor_pool[], Pl_shot_pool[], Shot_pool[];
    extern u8 Effect_pool[], Small_obj_pool[];
    extern s32 Actor_live_bits, Big_actor_live_bits, Pl_shot_live_bits, Shot_live_bits, Small_obj_live_bits;
    extern s32 Effect_live_bits[];
    void Obj_riders_release();
    void Actor_free();
    void Big_actor_free();
    void Pl_shot_free();
    void Shot_free();
    void Effect_free();
    void Small_obj_free();
    u8 *object;
    u8 *slot;
    s32 flags;
    s32 i;
    s32 j;

    object = Actor_pool; /* actors */
    flags = Actor_live_bits;
    for (i = 0; i < 0x10; i++, object += 0x3c0) {
        if ((flags << i) < 0 && (u32)((MODEL_OBJ *)object)->model < MEM_STAGE_EBD2) {
            Obj_riders_release(object);
            Actor_free(object);
        }
    }

    object = Big_actor_pool; /* big actors */
    flags = Big_actor_live_bits;
    for (i = 0; i < 4; i++, object += 0x5a4) {
        if ((flags << i) < 0 && (u32)((MODEL_OBJ *)object)->model < MEM_STAGE_EBD2) {
            Obj_riders_release(object);
            Big_actor_free(object);
        }
    }

    object = Pl_shot_pool; /* player shots */
    flags = Pl_shot_live_bits;
    for (i = 0; i < 0x10; i++, object += 0x10c) {
        if ((flags << i) < 0 && (u32)((MODEL_OBJ *)object)->model < MEM_STAGE_EBD2) {
            Obj_riders_release(object);
            Pl_shot_free(object);
        }
    }

    object = Shot_pool; /* shots */
    flags = Shot_live_bits;
    for (i = 0; i < 0x20; i++, object += 0x10c) {
        if ((flags << i) < 0 && (u32)((MODEL_OBJ *)object)->model < MEM_STAGE_EBD2) {
            Obj_riders_release(object);
            Shot_free(object);
        }
    }

    slot = Effect_pool; /* effects */
    for (i = 0; i < 2; i++) {
        flags = Effect_live_bits[i];
        for (j = 0; j < 0x20; j++, slot += 0x48) {
            if ((flags << j) < 0 && ((MODEL_OBJ *)slot)->sprite_model < MEM_STAGE_EBD2) {
                Effect_free(slot);
            }
        }
    }

    object = Small_obj_pool; /* small objects */
    flags = Small_obj_live_bits;
    for (i = 0; i < 0x20; i++, object += 0x50) {
        if ((flags << i) < 0 && ((MODEL_OBJ *)object)->sprite_model < MEM_STAGE_EBD2) {
            Obj_riders_release(object);
            Small_obj_free(object);
        }
    }
}


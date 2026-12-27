#include "common.h"

/* Turns an object's id byte (offset 1) into its class, which says the pool it lives in:
   0 player, 0x10 player shot, 0x20 actor, 0x40 big actor, 0x60 shot, 0x80 effect,
   0xC0 event work, 0xE0 small object. Ids 0xA0-0xBF count as 0x80. The words are
   explained in docs/readability/GLOSSARY.md. */
s32 Obj_class_from_id(u32 id)
{
    if (id < 0x20) {
        id = id & 0x10;
    } else {
        id = id & 0xE0;
        if (id == 0xA0) {
            id = 0x80;
        }
    }
    return id;
}

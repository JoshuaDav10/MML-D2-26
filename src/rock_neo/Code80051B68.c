#include "common.h"

/* Keep these routines in link order. */
/* Queues an object for this frame as something solid that others can touch (tested by Obj_solid_run):
 * shape test kind, part number and a size word. Only while bit 0 or 1 of its first byte is set. */
void Obj_solid_add(void *object, s32 kind, s32 part, s32 size) {
    typedef struct {
        void *object;
        s16 first;
        s16 second;
        s32 value;
    } Record_80051B68;
    extern Record_80051B68 *Obj_solid_list_end;

    if (*(u8 *)object & 3) {
        Obj_solid_list_end->object = object;
        Obj_solid_list_end->first = kind;
        Obj_solid_list_end->second = part;
        Obj_solid_list_end->value = size;
        Obj_solid_list_end++;
    }
}


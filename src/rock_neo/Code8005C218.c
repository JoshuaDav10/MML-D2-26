#include "common.h"

extern s8 Text_arg_item;

/* Stores the item number that the next message prints. */
void Text_arg_item_set(s8 item) {
    Text_arg_item = item;
}

#include "common.h"

extern s8 Text_arg_index;

/* Stores the row number that the next message's script commands look things up by. */
void Text_arg_index_set(s8 index) {
    Text_arg_index = index;
}

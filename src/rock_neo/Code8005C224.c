#include "common.h"

extern s32 Text_arg_money;

/* Stores the money amount that the next message prints, adds or takes. */
void Text_arg_money_set(s32 amount) {
    Text_arg_money = amount;
}

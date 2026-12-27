#include "common.h"

extern s32 D_8015C008[];

/* Stores a model address straight into a map block. Nothing found calls it. */
void Map_block_model_store(s32 block, s32 model) {
    D_8015C008[block * 3] = model;
}

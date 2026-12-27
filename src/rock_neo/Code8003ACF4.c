#include "common.h"

extern s32 Map_block_models[];

/* Stores a model address straight into a map block. Nothing found calls it. */
void Map_block_model_store(s32 block, s32 model) {
    Map_block_models[block * 3] = model;
}

#include "common.h"

/* Writes the first word of 16-byte record `index` of a table; Model_face_color_get reads it.
   No caller has been found. */
void Model_face_color_set(s32 *table, s32 index, s32 *word) {
    table[index * 4] = *word;
}

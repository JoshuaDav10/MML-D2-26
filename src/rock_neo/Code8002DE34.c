#include "common.h"
#include "rock_neo/part_kinds.h"
#include "auto_draft.h"

/* Writes the last three words of 16-byte record `index` of a table; Model_face_corners_get reads them.
   No caller has been found. */
void Model_face_corners_set(s32 table, s32 index, CORNER_WORDS *words) {
    FACE_RECORD *entry;

    entry = (index * 0x10) + table;
    entry->corner_words[0] = (s32) words->corner_words[0];
    entry->corner_words[1] = (s32) words->corner_words[1];
    entry->corner_words[2] = (s32) words->corner_words[2];
}


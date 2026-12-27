#include "common.h"

#include "stage_colour4.h"

/* Returns the first word of 16-byte record `index` of a table, typed as a colour. No caller has
   been found. The record fits a face of the table Model_quads_get calls `second`, whose first word
   is the face's colour (Light_bake_faces writes it). Model_face_color_set writes the same word. */
StageColour4 Model_face_color_get(u8 *table, s32 index) {
    StageColour4 colour;

    *(s32 *)&colour = *(s32 *)(table + index * 16);
    return colour;
}


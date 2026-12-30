#include "common.h"
#include "memory_map.h"
#include "rock_neo/part_kinds.h"

/* Keep these routines in link order. */
/* A shot's hit test for one frame, which also does the damage to the map. Returns 0x7FFF if the shot
   touched an object; else tests its move against the map, takes `power` off a breakable block it
   struck, and returns the map's hit code (0 for none). */
s32 Shot_hit_check(PL_SHOT_HIT *shot, s32 power) {
    s32 Obj_map_hit_check();
    void Map_break_damage(u16, s32);
    void Obj_map_collide();
    s32 hit;

    if (shot->hit_word & 0xFF000000) {
        return 0x7FFF;
    }
    hit = Obj_map_hit_check(shot);
    if (hit != 0) {
        if (hit > 0 && (hit & 0xFFFF) <= 0x7FFF && (hit & 0xF0000)) {
            Map_break_damage(hit, power);
        }
        Obj_map_collide(shot);
        return hit;
    }
    return 0;
}

/* If a map hit code names a breakable block, damages that block. */
void Map_break_hit(s32 hit, s32 power) {
    void Map_break_damage(u16, s32);

    if (hit > 0 && (hit & 0xFFFF) <= 0x7FFF && (hit & 0xF0000)) {
        Map_break_damage(hit, power);
    }
}

/* Damages a breakable map block. Its life word holds the life in the low 12 bits and a toughness in
   the top 4 that halves the damage that many times; at 0 the block bursts or collapses. */
void Map_break_damage(u16 block, u32 power) {
    typedef struct { u16 life; u16 pad[5]; } Life_8003777C;
    typedef struct { s32 *info; s32 pad[2]; } Ref_8003777C;
    extern Ref_8003777C Map_block_models[];
    void Map_break_burst();
    void Map_collapse_start();
    Life_8003777C *rec;
    u32 life;
    s32 left;

    rec = &((Life_8003777C *)(MEM_STAGE_IDX + 6))[block];
    life = rec->life;
    left = (life & 0xFFF) - (power >> (life >> 12));
    if (left <= 0) {
        if (*Map_block_models[block].info < 0) {
            Map_break_burst(block);
        } else {
            Map_collapse_start(block);
        }
    } else {
        rec->life = (life & 0xF000) | left;
    }
}

/* Destroys a breakable block with debris: the small burst for toughness 0, the big one otherwise. */
void Map_break_burst(u16 block) {
    typedef struct { u16 life; u16 pad[5]; } Life_80037818;
    void Map_break_debris();
    Life_80037818 *rec;
    u32 life;

    rec = &((Life_80037818 *)(MEM_STAGE_IDX + 6))[block];
    life = rec->life;
    rec->life = 0;
    if ((life >> 12) == 0) {
        Map_break_debris(0, 4, block);
    } else {
        Map_break_debris(4, 4, block);
    }
}


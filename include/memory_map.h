#ifndef MEMORY_MAP_H
#define MEMORY_MAP_H

/* Fixed areas of the console's 2 MB of memory.
 *
 * The main program starts at 0x80010000 and may grow up to MEM_WEAPON_PROGRAM. From there on
 * the game shares out the memory by hand: files from the disc carry the address they are loaded
 * to, and the code knows the same addresses. These numbers are on purpose. They do not depend on
 * where any code or variable is, so they stay as they are when the program changes.
 * docs/SHIFTING.md has the whole map and says how much room each program has. */

/* Weapon program and player data */
#define MEM_WEAPON_PROGRAM   0x800D8800
#define MEM_DRAW_TIMES       0x800D9BCC /* debug timers, Draw_time_* */
#define MEM_PL_JOINTS        0x800DD600 /* joint offsets, then the poses of animations 0x00 to 0x3F */
#define MEM_PL_POSES         (MEM_PL_JOINTS + 4)
#define MEM_PL_POSES_80      0x800E9600 /* poses of animations 0x80 and up */
#define MEM_PL_POSES_RIGHT       0x800ED600 /* right arm, 0x40 to 0x5F */
#define MEM_PL_POSES_RIGHT_ARMED 0x800EF600
#define MEM_PL_POSES_LEFT        0x800F1600 /* left arm, 0x60 to 0x7F */
#define MEM_PL_POSES_LEFT_ARMED  0x800F3600
#define MEM_PL_MODEL         0x800F7800

/* Stage program and the files that come with a stage */
#define MEM_STAGE_PROGRAM    0x80100000
#define MEM_STAGE_HED        0x8013A000 /* list of map models */
#define MEM_SOUND_SEQ        0x8013B000
#define MEM_SOUND_VAB        0x8014B000 /* headers of the sound banks, 0x1820 bytes each */
#define MEM_STAGE_MSG        0x80153000 /* text of the area */
#define MEM_MAP_SEEN         0x8015BC00 /* one bit per map block to draw, two sets of 0x100 bytes */
#define MEM_MAP_SEEN2        0x8015BD00
#define MEM_STAGE_IDX        0x8015C000 /* map blocks, 12 bytes each */
#define MEM_STAGE_MDT        0x80164000 /* map grids */
#define MEM_STAGE_EBD        0x8016C000 /* models of the area */
#define MEM_STAGE_EBD2       0x80190000 /* models of the stage */
#define MEM_STAGE_STG        0x80194000 /* map models */

/* Drawing, menus, tasks */
#define MEM_PRIM_BUF         0x801B8000 /* two drawing lists, 0x20000 bytes each */
#define MEM_MENU_PROGRAM     0x801D8000
#define MEM_MENU_MSG         0x801E4000 /* text of the menu program */
#define MEM_MENU_FIGURE1     0x801EE000
#define MEM_MENU_FIGURE2     0x801EE800
#define MEM_MENU_PARTS       0x801EF000 /* up to 0x801EFFFF */
#define MEM_SUB_SCREEN_MSG   0x801F2000 /* text of the sub screen */
#define MEM_MENU_EBD         0x801F2000 /* models of the menu program, in the same place */
#define MEM_MENU_STG         0x801F6000
#define MEM_TASK_AREA        0x801F8000
#define MEM_TASK_SLOTS       0x801F8100 /* four tasks, 0x80 bytes each */
#define MEM_TASK_NOW         0x801F8300 /* points to the slot of the running task */
#define MEM_TASK_STACKS_END  0x801FEC00
#define MEM_MAIN_STACK_END   0x801FFF80

#endif

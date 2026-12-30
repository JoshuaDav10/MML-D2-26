# Moving code and data

You can add or remove code and data in the main program, the stage programs, the
weapon programs and the menu programs. Everything after the change moves, and
every address follows. With no change, the build is still the original, byte for byte.

## Try it

```sh
./mml disc --play
```

Change the C first. You can add new functions and data. Programs may grow. `./mml disc` fixes the disc's directory and
the game's own table of files by itself. A file that no longer fits its place on
the disc moves to the end of the data track. That stage then loads about a second slower,
because the drive has further to go.

Change every copy when a program is on the disc more than once. These are the same
program with different data files: ST03 and ST03B, ST04 and ST04B, ST0C, ST0CB and
ST0CC, ST10 and ST10B, ST11 and ST11B, SUPPORT and SUPPORT2.

`./mml verify` refuses new functions, because it only accepts the original game.

## Test it

```sh
./mml shift
```

This takes about six minutes and needs your game files, like `./mml verify`. It builds
the game as it is, looks for addresses without a name, and then builds it three
more times with empty space added to all 52 programs:

| Plan | Where the space goes |
|---|---|
| `start` | in front of the code, the data and the variables |
| `middle` | in the middle of them |
| `every` | between as many pieces of data as possible, and between functions |

Then it compares each build with the original, word by word. Every address has to
point to the same thing as before, and nothing else may change.

- `./mml shift --plan start` runs one plan.
- `./mml shift --disc` also writes a disc image of each to `.mml/shift/`, to play.
- `./mml shift --plant` puts five mistakes in on purpose and checks that each is found.

Run it after you add a table, use a new address or change `config/`.

## What each message means

| Message | What to do |
|---|---|
| A word has no name | An address is written as a number. Use the name of the function or variable. In data, add it to `config/pointers.us.txt`. |
| The same, but the number is not an address | A colour or a size can look like one. Add it to `config/lookalikes.us.txt`. |
| A name has the wrong place in another program | A program uses a variable of another one by a fixed number. See `config/names.us.txt`. |
| This program is too long | It would run into the next area of memory. See below. |

## Pieces that have to stay together

The names in the data were given while the code was being worked out. One record often got several
names: a camera and its position, or the columns of a table. The code finds the second
from the place of the first, so nothing may be put between them.

One entry of a table can also have a name of its own. That happened with the wall lights of the first ruins: the second
entry was pushed away from the first, and the walls blinked in wrong colors. So a name that is only used as a single value
stays with the table in front of it. This also counts for tables that are found through a pointer: the song list of
stage 03 was cut in two that way, and it was silent inside the Flutter. The data of Sony's library stays together as well.

`./mml shift` finds these groups by reading the code, and lists them in
`.mml/shift/together.txt`. The ones it cannot find are in `config/together.us.txt`.
**Look there before you put a new variable between two old ones.** Adding it in
front of or behind a group is always fine, and so is adding code anywhere between functions.

## Tables that do not start at number 0

Player shots, effects and text commands are numbered from 0x80 or 0x84, and so are their
tables. The original code starts from the place where number 0 would be, which is inside
some other table. In C, name the real start and subtract:

```c
Pl_shot_kind_tbl[Shot_run_ptr[2] - 0x80]();
```

The compiler makes the same bytes from it, and the table can move.

## What stays fixed

**The areas of memory.** The game shares out the console's 2 MB by hand. Models, maps,
sound and text are loaded to fixed places, and their files on the disc hold those
addresses. `include/memory_map.h` names them all. So a program can grow only until the next area:

| Programs | Start | Must end by | Room left |
|---|---|---|---|
| Main | `80010000` | `800D8800` | 78,200 bytes |
| Weapons | `800D8800` | `800D9B00` | 776 bytes (ARM09R) to 3,776 (ARM07R) |
| Stages | `80100000` | `80139F00` | 1,820 bytes in ST1A, 7,740 in ST05, over 57,000 in all others |
| Menu | `801D8000` | `801E4000` | 32,084 bytes |

The linker stops when a program is too long. Moving an area itself is possible, but it means
changing files that this project does not build.

**The start of each program.** The files on the disc say where they are loaded.

**Small variables.** The main program reaches its small variables from one register, 32 KB in
each direction. The linker stops when they no longer fit.

**The console's own addresses**: its hardware, the scratchpad at `1F800000` and
the BIOS.

**The inside of Sony's library.** Its code was not rewritten for this and does not have to be. It comes from your
disc and moves as one block. Only the addresses in it are filled in again, so that it finds the game, and its own data, at the
new place. Never put anything between its instructions or into its data.

**Data that is not C.** Text, pictures, models, maps and sound come from the original disc.

## What the test cannot see

- It cannot see a name that stands for a place *before* a table, for rows that are numbered from 240, say. Such a
  name moves with whatever happens to be at that place. Write `Table - 240 * ROW` instead. One such name made the
  game write over the colors of the walls (`Palette_dim_set`). The sine and
  cosine functions of Sony's library do the same. There the names are kept together by hand (`config/together.us.txt`).
- It cannot know that two names belong together when only the running game shows
  where a loop ends. Playing shows that. This is why the shifted games are played too.
- When code reaches from one name into the next, it takes the two for one record and keeps them
  together. If that was a mistake in new code, it does not say so.
- ST1A and ST05 are nearly full. There `every` can only try each 8th and each 2nd place
  in the data. In the other programs it tries all of them.
- It does not play the game. A disc can pass every check here and still go wrong: ours did. Compare the running
  games too, area by area: memory, picture and sound. [What we found that way](MILESTONES.md).

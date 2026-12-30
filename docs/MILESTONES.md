# Milestones

## December 30, 2026: the code is shiftable, and the shifted game runs on a real PlayStation

Code and data can now be added or removed, and everything behind the change moves
and still finds its way. That holds for the main program and for the stage, weapon and menu
programs. To prove it, a build with empty space between nearly all
functions and pieces of data was burned to a CD-R. It **works on a real US PlayStation**. With no
change, the build is still the original, byte for byte.

How we know:

1. `./mml shift` builds the game three times with space added in different places, and compares each
   build with the original word by word. In the build on the disc, 214,016 bytes were added over 52 programs
   and 96,814 addresses changed, all to the right place.
2. The moved game and the original were run side by side in an emulator, in 99 areas,
   early and late in the story, and their memory was compared. Then the music and loudness of each area.
3. The owner of this project explored the moved game in the emulator, then tested the disc on the console.

The word-by-word test was not enough. The first shifted disc passed it, and still had blinking walls and crashed when
the pause menu closed. Those two, and what the later checks found, had one kind of cause: something the
game treats as one piece had several names, and space was put between them.

| What went wrong | What had been pulled apart |
|---|---|
| Walls blinked in wrong colors | a table and its second entry; later, a name for a place before the palette |
| Pages of the pause menu crashed the game | tables of the menu |
| Smoke in the wrong spot | the list of places it comes from |
| No music in three rooms | the song list of a stage |
| Wrong angles (found before anyone played it) | the sine table of Sony's library |

`./mml shift` now finds most such pieces by itself, and the rest are on a short list.

What this does not say: the shifted game has not been played from start to end, and small differences in
timing between the two runs were not all followed up. Each area of memory still has an end, and two stage
programs are nearly full. Sony's library moves as one block. Art, sound, text and maps are the original's.

What it opens up: a change no longer has to fit in the space of what it replaces.
[Moving code and data](SHIFTING.md) explains how to use it and how to test it.

The Git tag `milestone/shiftable-2026-12-30` marks the commit.

## December 28, 2026: our build runs on a real PlayStation

Mega Man Legends, built from the C in this repository, was burned to a CD-R and
**runs on a real US PlayStation** with a modchip. It carries no changes: the aim
was to prove the whole path, from C source to a disc in the console.

How we know the disc held our build:

1. `./mml disc` compiled the C and wrote the main program and all 205 archives
   into a disc image. The finished image was the original disc, byte for byte.
2. It played in the DuckStation emulator through the story, the title screen and
   the demonstration scenes. A test change, the title logo upside down, showed
   up on screen, so the emulator was running our code. The change was then removed.
3. `./mml disc --burn` wrote the CD-R. The disc was read back before the console
   saw it, and all game data on it matched the image. Only optional checksums
   that the original leaves empty, and the error codes of the last sector, differed.
4. The owner of this project started it on the console and confirmed that it works.

What this does not say: Sony's library and the boot program are not C yet and
come from the original, as do the art, sound and text. The game has not been
played from start to end on the console, and no modified disc has been tried there.

What it opens up: a change to the C can now be played on the original hardware.

To do it yourself, with your own copy of the game, see
[Play what the code builds](../README.md#play-what-the-code-builds).

## December 26, 2026: every listed function is C

Every function on the project's list compiled from C to the original bytes. The
Git tag `milestone/listed-code-all-c-2026-12-26` marks the commit, and
[the audit](AUDIT-2026-12-26.md) says what was and was not covered.

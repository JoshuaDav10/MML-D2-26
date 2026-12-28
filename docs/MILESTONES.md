# Milestones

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

# Mods

Changes to the game, kept apart from the exact copy in `src/`, which stays as it is.

| Folder | What |
|---|---|
| [bandana](bandana/README.md) | a red bandana with two long tails that swing and flutter; put it on and take it off under Special Items |

```bash
python3 tools/mod.py bandana --track TRACK1
```

`TRACK1` is Track 1 of your own US disc. [Set up](../README.md) the project first; the mod is compiled with the game's own compiler.
The image is written to `.mml/disc-bandana/mml.cue`. It holds the game: play it, but never share it.

## Make your own

A mod is a folder with a C file and a `mod.json`:

- `address` and `room`: its place in the memory that the game leaves empty, `0x800C5700` to `0x800D8800`.
- `calls`: which calls of the game go to your functions instead. Each one is listed as the place of the call, the function
  it calls now, and yours. Yours usually calls the old one too.

`tools/mod.py` stops when a listed place is not that call, when the memory is not empty, or when two mods want the same place.
It puts mods on the original game. To change the game's own C instead, see [moving code and data](../docs/SHIFTING.md).

[How the bandana was made](bandana/HOW-IT-WAS-MADE.md) goes through one from start to end, for beginners.

A save state holds the program too. Use the memory card to go from one version to another.

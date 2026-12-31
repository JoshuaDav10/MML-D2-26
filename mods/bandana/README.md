# Bandana

A red band around Mega Man's head with two long tails that swing, trail behind him when he runs, and flutter a little when he
stands. 14,792 bytes at `0x800CA700`, in memory the game leaves empty. Nine calls of the game are changed; `mod.json` lists them.

**Build it:** `python3 tools/mod.py bandana --track TRACK1`, where `TRACK1` is Track 1 of your own US disc. See [mods](../README.md).

**Put it on or take it off:** pause, Special Items, the red bandana at the end of the first row. It works like the helmet, and saving the game keeps it.

The whole story, step by step for beginners: [HOW-IT-WAS-MADE.md](HOW-IT-WAS-MADE.md).

## How it works, step by step

**1. The hook.** `Obj_draw_non_actors` calls `Pl_model_draw` for the player. `mod.json` points that call at `Mod_band_draw`, which
calls `Pl_model_draw` first and then draws the bandana. So the bandana is there whenever he is, also in scenes, and nowhere else.

**2. Where the head is.** The game already works out a matrix and a place for each of his fifteen parts every frame
(`part_matrix`, `part_pos`). Part 1 is the head. Its model is about 200 units wide and is drawn at 1/8 size, so 8 of our units are
one unit of the world. All sums use the small unit; whole world units would make the cloth shake.

**3. The band.** Twelve corners around the head, twice: along the top and along the bottom. The distances come from a cut through
the real head model at that height, plus a few units. The hair in front reaches further out, so it hangs over the band.

Later in the game he wears a helmet, which replaces the first piece of his head model. The code looks at that piece's number of
triangles (68 with hair, 29 for the helmet) and uses a second, larger set of distances, with the knot higher and further back.

**4. The tails.** Each is a chain of seven points. Every frame, for each point:

1. it keeps 14/16 of its last movement (so it trails behind when he runs),
2. it falls a little, and a light wind pushes it away from his back and from side to side,
3. it is pulled back to its fixed distance from the point before it,
4. it is pushed out of his back, and off the floor.

The side-to-side wind follows his speed: a quarter of its size and a third of its pace when he stands still (`Band_wind`).
There is no cloth simulation. The first point is simply set to the knot.

**5. The ribbon.** Real flat strips vanish when you see them edge-on. So the width is added on the screen, across the direction of
the tail, and gets narrower and wider as if the cloth twists.

**6. Drawing order.** The quads go into his own list of 512 depths, moved a little toward the camera so the hair does not swallow
the band. The color follows the tint the game draws him with, so he still blinks when he is hurt.

When he moves more than 200 world units in a frame, or was not drawn for 30 frames (a door, a new level), the tails start again
hanging down.

## Change it

At the top of `bandana.c`: `RED`, `GREEN`, `BLUE`; `Band_segment` (length), `WIDE`; `BAND_TOP`, `BAND_LOW` (height of the band); `FALL`, `BREEZE`, `FLUTTER`,
`CALM`, `KEEP` (movement).

`tufts.inc` is the hair that hangs over the band, made by `tufts.py`. Make it again when the size of the band changes.

He also wears it in scenes where a stand-in is drawn in his place.

## The item in the menu

`item.inc` adds it to the Special Items page, which was full: six by three.

- **Room.** The columns move from 44 to 38 pixels apart, which leaves a seventh. The page gets its own text script, with the cursor's
  way through 19 entries, and a copy of the list of icons.
- **The picture** is not in the game's pictures. It is 145 bars, one pixel high, drawn as plain rectangles. `icon.py` makes them.
- **On or off** is story flag `0x4E9` (on means taken off), so the memory card keeps it and older saves start with the bandana on. Play
  and scenes both ask it every frame (`Band_on`). No script or code on the disc uses this flag. Flags from `0x600` up would not do: the
  game clears them in each new stage.

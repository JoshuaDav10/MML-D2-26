# How the bandana was made

A walk through the whole job, in the order it happened, with the wrong turns left in. You need no PS1 knowledge to follow it. The short
reference is in [README.md](README.md); the code is [bandana.c](bandana.c).

**The result:** a red band around Mega Man's head and two tails that move by themselves. The first version was 6.7 KB of new code and changed one instruction of
the original game; with cutscenes and the menu item it is 14.8 KB and nine. There is no new model, no new picture and no recorded animation in it.

## 1. Why it was possible at all

Three earlier pieces of work did most of the heavy lifting:

- **The game's code is readable.** The matching decompilation turned the program into C with names. To hang something on his head you must
  know where the game keeps his head. Here that is a field with a name.
- **There is room.** The game leaves 78 KB of memory empty (`0x800C5698` to `0x800D87C0`). The bandana uses 16 KB of it.
- **There is a tool that puts new code in.** `tools/mod.py` compiles a C file with the game's own compiler from 1997, places it in the
  empty memory and points calls of the game at it.

## 2. Finding the right place to step in

The PS1 has no "scene" you can add an object to. Each frame, the program makes a list of flat shapes, and the graphics chip draws that list.
So the question is: at which moment does the game add Mega Man to the list?

Reading the drawing code gave the answer. `Obj_draw_non_actors` checks if he is visible and then calls `Pl_model_draw`, which adds his
body. We point that one call at our own function:

```c
void Mod_band_draw(PL_WORK *pl, u32 *order) {
    Pl_model_draw(pl, order);   /* what the game wanted to do */
    ...                         /* and then the bandana */
}
```

This has a nice effect for free: the bandana appears exactly when he does. It is there in story scenes, and gone when he is hidden, without any
extra checks.

## 3. Where is his head?

His body is 15 separate stiff parts, like a wooden doll. For every pose the game works out, for each part, a **matrix** (how it is turned)
and a **position**. Part 1 is the head.

With those two you can glue anything to the head. Describe a point as "15 to the right, 124 up, 160 behind the middle of the head", turn it
by the matrix, add the position, and you have the point in the world. Nod the head and the point nods along.

One catch: his model is stored 8 times larger than it is shown, and positions in the world are whole numbers. His head is only about 25 world
units wide. Cloth calculated in such coarse steps would shake. So everything is calculated in eighths of a unit, and the tails in 1/128.

## 4. The band: measuring his head

A guessed circle would cut through the hair or float around it. So a small script read the head's real shape from the running game, then sliced
it, like a CT scan, at forehead height and noted how far the surface is from the middle in 12 directions:

| Direction | Front | 30° | 60° | Side | 120° | 150° | Back |
|---|---|---|---|---|---|---|---|
| Distance in the code | 97 | 104 | 122 | 107 | 113 | 125 | 141 |

The band is these 12 corners twice, once for the top edge and once for the bottom edge, joined into 12 flat pieces. The numbers are a few units
larger than the head, so it sits on the surface.

His hair spikes reach far out in front. The band deliberately ignores them, so the hair falls over it. The band also slopes down a little
toward the back, where the knot is: a small block of five faces.

## 5. The tails: the trick that makes them look alive

Each tail is seven dots on a string. The first is fixed to the knot. For each other dot, 30 times a second:

1. **Keep going.** Take the distance it moved last time and move it 14/16 of that again. The missing 2/16 is air resistance.
2. **Fall** a little.
3. **Wind.** Push it a bit away from his back and a bit sideways, back and forth.
4. **Stay on the string.** Put it back at its fixed distance from the dot before it.
5. **Stay outside.** If it is inside his back, push it out. If it is below the floor, lift it.

That is all. Nobody animated "trail behind while running". It follows from rule 4: the head moves on, the dots are dragged after it.
Nobody animated "fly up when he drops" either: the head falls faster than the dots do.

In code, rules 1 to 3 are one line per direction. This is the vertical one:

```c
p->now.y += ((old.y - p->before.y) * KEEP >> 4) + FALL;
```

A real cloth simulation connects a whole grid of points and solves them many times per frame. A 33 MHz processor without decimal numbers has no time
for that, and at this size nobody could see the difference.

**The wave** is a sine curve that runs down the tail: every dot is a bit later in the wave than the one before it, and dots further down
swing wider. The two tails run at slightly different speeds, so they never move as one.

**When to start over.** If he goes through a door, his head jumps across the world in one frame, and the tails would be stretched over the whole map.
If the knot moves more than 200 units in a frame, or has not been drawn for a second, the tails are hung up fresh.

## 6. From dots to cloth

The first version made each tail a real flat strip in 3D. It looked right in most pictures, but in one of them a piece was missing. A strip without
thickness disappears when you look at its edge.

The fix cheats: the dots are placed in 3D, but the *width* is added afterwards on the flat screen, at a right angle to the direction the tail
runs. So it can never vanish. To still look like twisting cloth, the width and the brightness go up and down with the wave.

## 7. In front or behind?

The PS1 does not know which of two shapes is closer. The program sorts them itself, into a list of depths, and what is further away is drawn
first. Mega Man has his own list with 512 steps.

The band lies almost exactly on the hair, so sorting by its true depth would let the hair win at random. Each band piece is therefore filed
slightly closer to the camera than it is. For the knot a bit more, for the tails less. Pieces on the far side of the head face away from you and are left out.

The color is multiplied by the tint the game has just used for him. That is why it dims in fog with him and blinks when he is hit.

## 8. The surprise: a helmet

Everything was tested with the hair from the start of the game. Then the late-game save was loaded for a save slot, and he wore a helmet.
The band was half inside it.

The helmet turned out to replace the first piece of the head model. That piece has 68 triangles with hair and 29 with the helmet. So the code looks at
that number and picks a second set of measurements, taken from the helmet in the same way as in step 4.

The lesson: check a change to his looks at the beginning *and* the end of the game.

## 9. After the first play session

Two wishes came from playing it:

- **A taller band.** The two edges were 25 units apart and are now 30: 20% more.
- **Less flapping when he stands.** The wave had one strength all the time. Now the code follows how fast his head moves and smooths it over
  about a quarter of a second. Standing still, the wave has a quarter of its size and a third of its speed; it grows to full while he runs.
  Measured in the forest: the tip of a tail moves 0.8 units a frame when he stands, down from 3.7, and still about 10 when he runs.

## 10. How it was checked

A hidden copy of the emulator plays the game by itself. A script presses the buttons, reads the game's memory and takes pictures.

- From power on, from eight sides, running, turning, jumping, with hair and helmet, in scenes and through doors.
- All 98 levels were entered with the first finished version. The changes of step 9 were
  checked in the forest and in the Main Gate only.
- Speed, also with the first version: the game still makes one new picture for every two screen refreshes, as the original does.

On December 30, 2026 it also ran on a real PS1, on a disc together with other changes. Not checked: the special weapons.

## Change it yourself

All at the top of `bandana.c`. Then rebuild the disc.

| Name | What it does | Now |
|---|---|---|
| `BAND_TOP`, `BAND_LOW` | upper and lower edge of the band (up is negative) | -131, -101 |
| `RED`, `GREEN`, `BLUE` | color, 0 to 255 | 216, 32, 28 |
| `Band_segment` | length of one piece of each tail; there are six | 58, 50 |
| `WIDE` | half the width of a tail | 23 |
| `CALM` | how much of the wave is left when he stands, in sixteenths | 4 |
| `FLUTTER` | size of the wave when he runs | 56 |
| `BREEZE` | steady wind away from his back | 44 |
| `FALL` | weight of the cloth | 72 |
| `KEEP` | how much speed it keeps, in sixteenths; more is floatier | 14 |

## Make something of your own this way

A scarf, a cape, a tail or an antenna is the same recipe:

1. Find the part to fix it to (`part_matrix`, `part_pos`; the list of parts is in `include/rock_neo/player_work.h`).
2. Draw one fixed point there first, and check it from all sides.
3. Add the chain of dots.
4. Add width and color.
5. Look for the cases that break it: doors, scenes, being hit, other models of him.

## Added later: hair over the band

The first version drew the band over his bangs. The console has no depth for single dots: it draws whole triangles from far to near,
each filed under one distance. His tufts are long triangles that start far back, so they were filed behind the band.

Drawing those triangles again in front of the band hid nearly all of it. So `tufts.py` cuts each one where it passes
through the band and lists only the part outside, 62 small triangles in `tufts.inc`. Every corner is stored as a mix of the corners
of the original triangle, so the list holds no model data, and the game mixes both the position and the picture from its own model.

When to draw one: a part outside one flat side of the band is in front of the whole band if that side faces the camera, and never in
front of it otherwise. The helmet has no tufts, so nothing is drawn twice there.

After changing the size or height of the band, save the 2 MB of main memory from an emulator, without the helmet on, and run `tufts.py` again.

## Added later: cutscenes

In many scenes the band was missing. There the game switches the player off and draws a stand-in: an actor with its own copy of his
body, stored in the files of 16 areas. Our call sat only where the player is drawn.

The copies turned out to have the same head: the same 68 triangles in the same order and the same points, checked in every file. Joints have the
same form too. So the code now dresses a "wearer", which is either the player or a stand-in, and four more calls (in
`Actor_draw_all`) lead to it. A stand-in is known by the numbers of triangles, quads and points in his head and by one point of his
hair, so other characters are left alone. The scene files hold no copy of the helmet.

First it showed in wide shots and not in close ones. For close shots the game makes the whole world two or four times bigger, so that small
movements do not get lost in rounding (`0x1F800074` tells how often it was doubled). Places of joints and the view grow with it, places of objects do not.

## Making it an item (2026-12-29)

The bandana was always on. Now it is an item beside the helmet and the skates.

1. **Read the page first.** The Special Items page is made of three small lists: a text script (which entry is up, down, left and right of
   which), a list of icons, and one help text for each entry. None of it is fixed in code, so a mod can hand the game other lists.
2. **Make room.** Eighteen icons filled the page. Moving the columns six pixels closer gave a seventh column.
3. **Fix what that broke.** The pointing hand is a letter of the font and lies under the icons. With the icons closer together it was half hidden,
   so it is drawn once more in front.
4. **Remember the choice.** The save file holds 2,048 yes-or-no story flags. The first idea was the very last one, `0x7FF`. A search of every
   file on the disc showed that dozens of scenes use it, and the code showed that all flags from `0x600` are cleared in each new stage. `0x4E9` is used by nothing.
5. **Test the whole way.** Off and on in the menu, "No" as the answer, a new stage, a scene, and a real save and load through the memory card.

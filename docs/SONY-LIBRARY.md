# Sony's library inside this game: what it is, and why work on it outlasts this project

Written 2026-12-26. **This is a note of an idea and of what is known so
far. Nothing in it has been built.** Each statement says where it comes
from: *measured* means read from this repository on that day, *from
memory* means nobody has checked it yet.

## The idea

Every PlayStation developer was given the same development kit by Sony.
The part of it that talks to the machine (draw this, play that sound,
read this file from the disc, read the memory card) was linked into each
game as a library. So a large block of this game is not Mega Man code at
all: it is Sony's, and nearly the same block sits inside thousands of
other games.

That makes work on it reusable in a way the rest of this project is not:

1. **Recognising it.** A way to say "these functions are Sony's, and this
   one is `CdControl`" works on any PlayStation game built with a similar
   version of the kit. For someone starting another game, that removes a
   block of code from the work on day one.
2. **Naming it here.** Where the game calls the library, the call reads
   well only if the library function has its Sony name. Every name still
   missing is a call somewhere in the game that reads as an address. This
   part helps the readability work of this project now.
3. **Standing in for it.** A version of the game for a PC does not need
   Sony's code decompiled. It needs new functions with the same names
   that do the same job on a PC. Written once, such a layer serves every
   game that calls the library.

## What is measured here

- The library is one block of the main program, marked `psxsdk/code` in
  `config/splat.us.rock_neo.yaml`: 0x80067FF8 to 0x800806C4, 100,044
  bytes. The audit counts 446 functions in it
  ([POSTMORTEM.md](POSTMORTEM.md), "what was never a target").
- It stays assembly and is never a target of the decompilation. It
  rebuilds exactly because its bytes are carried as they are.
- 256 places in the block already have names in
  `config/syms.us.rock_neo.txt`, and they are Sony's own: sound
  (`Ss...`, `Spu...`), the disc (`Cd...`), drawing (`AddPrim`,
  `DrawOTag`, `ClearOTagR`), matrices (`ApplyMatrix`, `Rot...`), the
  memory card, events and threads. The rest have address names.
- The game file carries Sony's own marks: `Library Programs (c) 1993-1997
  Sony Computer Entertainment Inc.`, and three source file versions,
  `sys.c 1.129 (1996/12/25)`, `intr.c 1.76 (1997/02/12)` and
  `bios.c 1.86 (1997/03/28)`. These date the kit to early 1997 at the
  earliest. Which release of the kit that is has not been worked out.
- The boot program, which this project does not build, has about 292
  functions, and about half are copies of library functions
  ([POSTMORTEM.md](POSTMORTEM.md)).
- `include/psxsdk/` holds three short header files that mirror Sony's
  (`libapi.h`, `libc.h`, `libgpu.h`). Where they came from is not noted.
- Sony's official manuals for the kit are in `notes/reference/psyq/` and
  `notes/reference/PSYQ_Documentation/`, and the hardware description
  known as PSXSPX is in `notes/reference/PSXSPX/`.
  `notes/DOCUMENT_INDEX.md` is the way in. They say what each library
  function is supposed to do.

## Leads outside this project (from memory, none checked)

- **PsyCross**: a layer made for the PC version of Driver 2 that provides
  the library's functions on a PC. If it is what memory says, a port
  would start from it and not from nothing.
- **PSn00bSDK**: an open rebuild of a kit for the PlayStation, with its
  own versions of many library functions.
- **Sets of fingerprints** of the kit's library functions, release by
  release, made for the disassemblers other projects use. If one covers
  this game's release, the address names in the block can be replaced
  mechanically.
- **Other decompilation projects of PlayStation games** have met the
  same block and each handled it somehow: carried as bytes, linked from
  the kit's original object files, or decompiled.

## Questions a proper study should answer

1. **Which release of the kit is this?** The three file versions above
   should fix it. Does every function in the block match that release?
2. **Which libraries, and which functions of each,** are in the block?
   A table of all 446: address, size, Sony name, library, how sure.
3. **What does the game call?** The list of library functions that game
   code calls, with the number of calls each. This is the whole surface a
   port has to replace, and it is far smaller than the library.
4. **What reaches the machine without the library?** Game code that uses
   the geometry chip's instructions directly, writes to hardware
   addresses, or relies on timing. A port has to handle these too, and
   the 17 routines that were assembly in the original.
5. **What is in the boot program** that is not in the main program?
6. **How far do the outside leads go?** For each: what it is, whether it
   is alive, which releases and functions it covers, its licence, and
   what it would take to use it here.
7. **What may be published?** Names and fingerprints are one thing,
   Sony's code and manuals another. This is for the owner to decide with
   proper advice. Nothing in this repository is legal advice.
8. **What is the smallest useful first piece?** Most likely the table of
   question 2 and the names it gives, because that pays off in this
   project at once.

## What must not happen without the owner

- Nothing is sent, published or created outside this computer.
- No file of Sony's kit is downloaded, and no code or manual of Sony's is
  copied into anything meant to be public.

## How this fits the rest

[TOOLKIT-PROPOSAL.md](TOOLKIT-PROPOSAL.md) proposes a separate public
home for the tools and findings of this project. The recognising and the
naming above would be a natural part of it. The stand-in layer is a
project of its own, and comes after the readability work that the owner
put first.

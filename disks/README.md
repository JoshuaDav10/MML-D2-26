# Local US disc input

Keep your disc images, extracted assets and game binaries out of Git.
This folder ignores everything except this README.

Run `./mml extract /path/to/track1.bin` from the project root, or place
the existing US extraction at disks/us. A directory symlink works too.

The verifier reads disks/us/ROCK_NEO.EXE and the 205 original .BIN files
in disks/us/CDDATA/DAT. Run `./mml doctor` to check all of them.

"""Build a playable disc image from the C in this folder.

    ./mml disc            build, then write .mml/disc/mml.bin and mml.cue
    ./mml disc --play     the same, then open it in DuckStation
    ./mml disc --practice the same, then rehearse a burn on a blank CD-R, laser off
    ./mml disc --burn     the same, then write the CD-R

The image starts as a copy of your own Track 1. Each file we build is written over the original at
the same place, so nothing else on the disc moves. An archive that grew past its place goes to the
end of the track instead, and the disc's directory and the main program's table of files
(Cd_file_tbl) are changed to say so.

With no change to the C the result is the original disc, byte for byte, and the command says so.
Uncommitted changes are built too. The image holds the game: never share it or put it in Git."""

import array
import hashlib
import json
import os
import shutil
import struct
import subprocess as sp
import tempfile
from pathlib import Path

import addresses

RAW = 2352  # bytes of a sector in the image
DATA = 2048  # bytes of a file in one sector
TRACK_SHA1 = "904489e2e8d06e1c44e60d8925329f9472b2d037"
MAIN = "ROCK_NEO.EXE"
ARCHIVES = "CDDATA/DAT/"


def register(sub):
    p = sub.add_parser("disc", help="build a playable disc image from the C in this folder")
    p.add_argument("--track", type=Path, help="your Track 1 .bin (found by itself beside disks/us)")
    p.add_argument("--music", type=Path, help="your Track 2 .bin (found by itself beside Track 1)")
    p.add_argument("--play", action="store_true", help="open the result in DuckStation")
    cd = p.add_mutually_exclusive_group()
    cd.add_argument("--practice", action="store_true", help="rehearse a burn on a blank CD-R without writing it")
    cd.add_argument("--burn", action="store_true", help="write a blank CD-R (needs cdrdao)")
    p.add_argument("--device", default="/dev/sr0", help="the CD burner (default /dev/sr0)")
    p.add_argument("--speed", type=int, default=8, help="burning speed to ask for (default 8)")
    p.add_argument("-j", "--jobs", type=int, default=min(os.cpu_count() or 1, 6))


# ---- one sector ----------------------------------------------------------------------------


def _tables():
    edc, forward, back = [], [0] * 256, [0] * 256
    for i in range(256):
        e = i
        for _ in range(8):
            e = (e >> 1) ^ (0xD8018001 if e & 1 else 0)
        edc.append(e)
        j = (i << 1) ^ (0x11D if i & 0x80 else 0)
        forward[i] = j
        back[i ^ j] = i
    return edc, forward, back


EDC, FORWARD, BACK = _tables()


def checksum(data):
    e = 0
    for b in data:
        e = (e >> 8) ^ EDC[(e ^ b) & 0xFF]
    return struct.pack("<I", e)


def parity(block, majors, minors, major_step, minor_step):
    size = majors * minors
    first, second = bytearray(majors), bytearray(majors)
    for major in range(majors):
        i = (major >> 1) * major_step + (major & 1)
        a = b = 0
        for _ in range(minors):
            v = block[i]
            i += minor_step
            if i >= size:
                i -= size
            a = FORWARD[a ^ v]
            b ^= v
        a = BACK[FORWARD[a] ^ b]
        first[major], second[major] = a, a ^ b
    return bytes(first + second)


def seal(sector):
    """Work out the error codes of a data sector (mode 2, form 1) again."""
    s = bytearray(sector)
    if len(s) != RAW or s[15] != 2 or s[18] & 0x20:
        raise ValueError("This is not a data sector of a PlayStation disc.")
    s[2072:2076] = checksum(s[16:2072])
    place = bytes(s[12:16])
    s[12:16] = bytes(4)  # the parity of mode 2 leaves the sector's own address out
    s[2076:2248] = parity(s[12:2076], 86, 24, 2, 86)
    s[2248:2352] = parity(s[12:2248], 52, 43, 86, 88)
    s[12:16] = place
    return bytes(s)


# ---- the disc ------------------------------------------------------------------------------


def read(image, sector, count=1):
    image.seek(sector * RAW)
    raw = image.read(count * RAW)
    if len(raw) != count * RAW:
        raise ValueError(f"The disc image ends before sector {sector + count}.")
    return raw


def payload(image, sector, size):
    count = (size + DATA - 1) // DATA
    raw = read(image, sector, count)
    return b"".join(raw[i * RAW + 24 : i * RAW + 24 + DATA] for i in range(count))[:size]


def files(image):
    """{path: (first sector, size in bytes)} from the disc's own directory."""
    top = payload(image, 16, DATA)
    if top[1:6] != b"CD001":
        raise ValueError("No PlayStation disc directory in this image.")
    found = {}

    def folder(sector, size, prefix):
        data = payload(image, sector, size)
        at = 0
        while at < len(data):
            length = data[at]
            if not length:  # entries never cross a sector
                at = (at // DATA + 1) * DATA
                continue
            start, count = struct.unpack_from("<I4xI", data, at + 2)
            name = data[at + 33 : at + 33 + data[at + 32]]
            if name not in (b"\0", b"\1"):
                path = prefix + name.decode("ascii").split(";")[0]
                if data[at + 25] & 2:
                    folder(start, count, path + "/")
                else:
                    found[path] = (start, count)
            at += length

    root = struct.unpack_from("<I4xI", top, 156 + 2)
    folder(*root, "")
    return found


def sectors(size):
    return (size + DATA - 1) // DATA


def replace(image, where, path, new):
    """Write `new` over the file at `path`. Returns the number of sectors that changed."""
    if path not in where:
        raise ValueError(f"{path} is not on the disc.")
    first, size = where[path]
    if len(new) != size:
        raise ValueError(f"{path} is {len(new):,} bytes and its place on the disc is {size:,}.")
    changed = 0
    for i in range((size + DATA - 1) // DATA):
        part = new[i * DATA : (i + 1) * DATA]
        old = read(image, first + i)
        if old[24 : 24 + len(part)] != part:
            image.seek((first + i) * RAW)
            image.write(seal(old[:24] + part + old[24 + len(part) :]))
            changed += 1
    return changed


def blank(number, last=False):
    """An empty data sector for this place on the disc. `last` marks the end of a file."""
    time = number + 150
    parts = (time // 4500, time // 75 % 60, time % 75)
    head = b"\0" + b"\xff" * 10 + b"\0" + bytes(v // 10 * 16 + v % 10 for v in parts) + b"\2"
    return head + bytes([0, 0, 0x89 if last else 8, 0]) * 2 + bytes(RAW - 24)


def records(image):
    """{path: (sector, offset in it)} of the directory records of files."""
    found = {}

    def folder(first, size, prefix):
        data, at = payload(image, first, size), 0
        while at < len(data):
            length = data[at]
            if not length:
                at = (at // DATA + 1) * DATA
                continue
            start, count = struct.unpack_from("<I4xI", data, at + 2)
            name = data[at + 33 : at + 33 + data[at + 32]]
            if name not in (b"\0", b"\1"):
                path = prefix + name.decode("ascii").split(";")[0]
                if data[at + 25] & 2:
                    folder(start, count, path + "/")
                else:
                    found[path] = first + at // DATA, at % DATA
            at += length

    folder(*struct.unpack_from("<I4xI", payload(image, 16, DATA), 156 + 2), "")
    return found


def patch(image, sector, offset, new):
    old = read(image, sector)
    at = 24 + offset
    image.seek(sector * RAW)
    image.write(seal(old[:at] + new + old[at + len(new) :]))


def move_grown(image, where, built, table):
    """Give files that no longer fit their place a new one at the end of the track.

    `table` is the offset of Cd_file_tbl in the main program: start sector, size and first word
    of each file. Changes `where` and the main program in `built`."""
    grown = [p for p in sorted(built) if p != MAIN and len(built[p]) != where[p][1]]
    if not grown:
        return []
    if table is None:
        raise ValueError("The place of the file table is not known: " + ", ".join(grown))
    image.seek(0, os.SEEK_END)
    before = image.tell() // RAW
    end = max(first + sectors(size) for first, size in where.values())
    gap = read(image, end, before - end)  # the empty sectors that close the track
    program, places = bytearray(built[MAIN]), records(image)
    for path in grown:
        first, size = where[path]
        new = built[path]
        rows = [at for at in range(table, table + 12 * len(where), 12) if struct.unpack_from("<I", program, at)[0] == first]
        if len(rows) != 1:
            raise ValueError(f"{path} is not in the game's table of files once.")
        start = first if sectors(len(new)) <= sectors(size) else end
        if start == end:
            count = sectors(len(new))
            image.seek(end * RAW)
            image.write(b"".join(seal(blank(end + i, i == count - 1)) for i in range(count)))
            end += count
        struct.pack_into("<II", program, rows[0], start, len(new))
        sector, offset = places[path]
        both = struct.pack("<I", start) + struct.pack(">I", start) + struct.pack("<I", len(new)) + struct.pack(">I", len(new))
        patch(image, sector, offset + 2, both)
        where[path] = start, len(new)
    built[MAIN] = bytes(program)
    # Close the track again, with the right place in each sector's header.
    image.seek(end * RAW)
    for i in range(len(gap) // RAW):
        old = gap[i * RAW : (i + 1) * RAW]
        image.write(old[:12] + blank(end + i)[12:16] + old[16:])
    more = image.tell() // RAW - before
    total = struct.unpack_from("<I", payload(image, 16, DATA), 80)[0] + more
    patch(image, 16, 80, struct.pack("<I", total) + struct.pack(">I", total))
    return grown


# ---- the build -----------------------------------------------------------------------------


def file_table(elf):
    """Where Cd_file_tbl is in the main program's file."""
    place = addresses.symbols(elf)["Cd_file_tbl"]
    return place - addresses.FILE_TO_MEMORY


def working_tree(git, root):
    """A Git tree of the folder as it is now, uncommitted files included. The index stays as it was."""
    index = Path(git("rev-parse", "--git-path", "index"))
    index = index if index.is_absolute() else root / index
    with tempfile.TemporaryDirectory(prefix="mml-index-") as tmp:
        copy = Path(tmp) / "index"
        shutil.copy2(index, copy)
        env = dict(os.environ, GIT_INDEX_FILE=str(copy))
        sp.run(["git", "add", "-A"], cwd=root, env=env, check=True)
        return sp.check_output(["git", "write-tree"], cwd=root, env=env, text=True).strip()


def find_track(given, disc):
    if given:
        return given.resolve()
    return disc.resolve().parent / "mml1.us.track1.bin"


def find_music(given, track):
    if given:
        if not given.is_file():
            raise ValueError(f"Missing {given}.")
        return given.resolve()
    return next(iter(sorted(track.parent.glob("*Track 2*.bin"))), None)


def cue(image, music):
    text = f'FILE "{image}" BINARY\n  TRACK 01 MODE2/2352\n    INDEX 01 00:00:00\n'
    if music:
        text += f'FILE "{music}" BINARY\n  TRACK 02 AUDIO\n    INDEX 00 00:00:00\n    INDEX 01 00:02:00\n'
    return text


def layout(image, sound):
    """The disc layout for cdrdao. Track 2 brings its own two seconds of pregap."""
    text = f'CD_ROM_XA\n\nTRACK MODE2_RAW\nDATAFILE "{image}"\n'
    if sound:
        text += f'\nTRACK AUDIO\nFILE "{sound}" 0\nSTART 00:02:00\n'
    return text


def burner(device):
    tool = shutil.which("cdrdao")
    if not tool:
        raise ValueError("cdrdao is not installed.")
    if not Path(device).exists():
        raise ValueError(f"No CD burner at {device}.")
    return tool


def burn(folder, music, device, speed, practice):
    """Write the image to a blank CD-R in one go, or only rehearse it."""
    tool = burner(device)
    sound = None
    if music:
        # cdrdao reads raw sound with the high byte first; a .bin of a disc has the low byte first.
        samples = array.array("H", (folder / "music.bin").read_bytes())
        samples.byteswap()
        sound = folder / "music.raw"
        sound.write_bytes(samples.tobytes())
    toc = folder / "mml.toc"
    toc.write_text(layout(folder / "mml.bin", sound))
    command = [tool, "write", "--device", device, "--speed", str(speed)]
    # Eject after a practice run too: until it is reloaded, the drive calls the blank disc used.
    command += ["--eject", *(["--simulate"] if practice else [])]
    # No input: cdrdao stops with an error instead of waiting at a question.
    if sp.run([*command, str(toc)], stdin=sp.DEVNULL).returncode:
        raise ValueError("The practice run failed." if practice else "The burn failed. Do not trust this disc.")
    print("OK  Practice run finished. Nothing was written. Close the tray again before you burn." if practice else "OK  The disc is burned.")


def sha1(path):
    with path.open("rb") as f:
        return hashlib.file_digest(f, "sha1").hexdigest()


def write(track, music, built, folder, table=None):
    """Make the image in `folder` from `built` ({path on the disc: bytes}). Returns {path: sectors}.

    table: see move_grown."""
    built = dict(built)
    folder.mkdir(parents=True, exist_ok=True)
    part = folder / "mml.bin.part"
    try:
        shutil.copyfile(track, part)
        with part.open("r+b") as image:
            where = files(image)
            move_grown(image, where, built, table)
            changed = {p: n for p, new in built.items() if (n := replace(image, where, p, new))}
            # Read everything back from the image itself.
            for path, new in built.items():
                if payload(image, *where[path]) != new:
                    raise ValueError(f"{path} did not read back from the image.")
        part.replace(folder / "mml.bin")
    finally:
        part.unlink(missing_ok=True)
    if music and not (folder / "music.bin").is_file():
        shutil.copyfile(music, folder / "music.bin.part")
        (folder / "music.bin.part").replace(folder / "music.bin")
    (folder / "mml.cue").write_text(cue("mml.bin", "music.bin" if music else None))
    return changed


def main(args, git, build_env):
    """build_env gives doctor, snapshot, run_worker, DISC, ROOT and STATE of the command line."""
    if args.practice or args.burn:
        burner(args.device)  # before the build, which takes minutes
    track = find_track(args.track, build_env.DISC)
    if not track.is_file():
        raise ValueError(f"Missing {track}. Give your own Track 1 with --track.")
    if sha1(track) != TRACK_SHA1:
        raise ValueError(f"{track} is not Track 1 of the US disc.")
    music = find_music(args.music, track)
    folder = build_env.STATE / "disc"
    folder.mkdir(parents=True, exist_ok=True)
    build_env.doctor()
    with tempfile.TemporaryDirectory(prefix="mml-disc-") as tmp:
        tmp = Path(tmp)
        build_env.snapshot(tmp, working_tree(git, build_env.ROOT))
        build_env.run_worker(tmp, folder / "build.log", args.jobs, "--disc")
        built = {MAIN: (tmp / "build/rock_neo.exe").read_bytes()}
        for original in sorted((build_env.DISC / "CDDATA/DAT").glob("*.BIN")):
            built[ARCHIVES + original.name] = (tmp / "build" / original.name).read_bytes()
        changed = write(track, music, built, folder, file_table(tmp / "build/rock_neo.elf.unstripped"))
    same = sha1(folder / "mml.bin") == TRACK_SHA1
    if same != (not changed):
        raise ValueError("The list of changes and the finished image disagree. Do not use this image.")
    if same:
        print("OK  The image is the original disc, byte for byte: the C holds no change.")
    else:
        print(f"OK  {len(changed)} of {len(built)} built files differ from the original disc:")
        for path, sectors in changed.items():
            print(f"      {path}  ({sectors} sectors)")
    if not music:
        print("Note: no Track 2 was found, so the disc has no sound track. On the US disc it is silent.")
    print("Image:", folder / "mml.cue")
    if args.practice or args.burn:
        burn(folder, music, args.device, args.speed, args.practice)
    if args.play:
        player = shutil.which("duckstation") or shutil.which("duckstation-qt")
        if not player:
            raise ValueError("DuckStation was not found. Open the .cue in your emulator.")
        sp.Popen([player, str(folder / "mml.cue")], stdout=sp.DEVNULL, stderr=sp.DEVNULL, start_new_session=True)
    return 0

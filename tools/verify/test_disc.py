"""The disc command, on a small made-up disc. No game file is needed."""

import json
import struct
import tempfile
import unittest
from pathlib import Path
from unittest import mock

import disc


def sector(number, data):
    head = b"\0" + b"\xff" * 10 + b"\0" + bytes([number // 4500, number // 75 % 60, number % 75, 2])
    return disc.seal(head + bytes([0, 0, 8, 0]) * 2 + data.ljust(disc.DATA, b"\0") + bytes(280))


def entry(name, start, size, folder=False):
    body = struct.pack("<I", start) + struct.pack(">I", start) + struct.pack("<I", size) + struct.pack(">I", size)
    row = b"\0" + body + bytes(7) + bytes([2 if folder else 0]) + bytes(6) + bytes([len(name)]) + name
    row += b"\0" * ((len(row) + 1) % 2)
    return bytes([len(row) + 1]) + row


def small_disc(path):
    """Sectors: 16 directory record, 17 top folder, 18 a sub folder, 19 and 20 A.BIN, 21 B.BIN."""
    top = b"\1CD001\1".ljust(156, b"\0") + entry(b"\0", 17, 2048, True)
    root = entry(b"\0", 17, 2048, True) + entry(b"\1", 17, 2048, True)
    root += entry(b"A.BIN;1", 19, 3000) + entry(b"SUB", 18, 2048, True)
    data = {16: top, 17: root, 18: entry(b"B.BIN;1", 21, 100), 19: b"a" * 2048, 20: b"a" * 952, 21: b"b" * 100}
    path.write_bytes(b"".join(sector(n, data.get(n, b"")) for n in range(22)))
    return path


class Disc(unittest.TestCase):
    def setUp(self):
        t = tempfile.TemporaryDirectory()
        self.addCleanup(t.cleanup)
        self.t = Path(t.name)
        self.track = small_disc(self.t / "track.bin")

    def test_known_checksum(self):
        # The published check value of the CD-ROM error code.
        self.assertEqual(disc.checksum(b"123456789"), struct.pack("<I", 0x6EC2EDC4))

    def test_directory(self):
        with self.track.open("rb") as f:
            self.assertEqual(disc.files(f), {"A.BIN": (19, 3000), "SUB/B.BIN": (21, 100)})

    def test_no_change_is_identical(self):
        built = {"A.BIN": b"a" * 3000, "SUB/B.BIN": b"b" * 100}
        self.assertEqual(disc.write(self.track, None, built, self.t / "out"), {})
        self.assertEqual((self.t / "out/mml.bin").read_bytes(), self.track.read_bytes())

    def test_change_touches_only_its_sector(self):
        new = b"a" * 2500 + b"X" + b"a" * 499
        self.assertEqual(disc.write(self.track, None, {"A.BIN": new}, self.t / "out"), {"A.BIN": 1})
        old, out = self.track.read_bytes(), (self.t / "out/mml.bin").read_bytes()
        differ = {i // disc.RAW for i in range(len(old)) if old[i] != out[i]}
        self.assertEqual(differ, {20})
        s = out[20 * disc.RAW : 21 * disc.RAW]
        self.assertEqual(disc.seal(s), s)

    def test_size_must_stay(self):
        with self.assertRaisesRegex(ValueError, "size has to stay"):
            disc.write(self.track, None, {"A.BIN": b"a" * 3001}, self.t / "out")
        self.assertFalse((self.t / "out/mml.bin").exists())
        self.assertFalse((self.t / "out/mml.bin.part").exists())

    def test_grown_program_is_refused(self):
        config = self.t / "config/splat.us.ST00"
        config.mkdir(parents=True)
        (config / "build.json").write_text(json.dumps({"overlays": [["prog.bin", 0, 0, 64, 0]]}))
        code = self.t / "src/ST00/prog.bin/Code.c"
        code.parent.mkdir(parents=True)
        code.touch()
        built = self.t / "ST00.prog.bin.elf.bin"
        for size in (60, 64):
            built.write_bytes(bytes(disc.DATA + size))
            disc.check_fit(self.t, self.t / "config", self.t / "src")
        built.write_bytes(bytes(disc.DATA + 68))
        with self.assertRaisesRegex(ValueError, r"ST00 prog.bin: \+4 bytes"):
            disc.check_fit(self.t, self.t / "config", self.t / "src")

    def test_music_track(self):
        self.assertNotIn("AUDIO", disc.cue("mml.bin", None))
        self.assertIn("INDEX 01 00:02:00", disc.cue("mml.bin", "music.bin"))

    def test_burn_layout(self):
        self.assertNotIn("AUDIO", disc.layout("mml.bin", None))
        self.assertIn('FILE "music.raw" 0\nSTART 00:02:00', disc.layout("mml.bin", "music.raw"))

    def burn(self, practice, code=0):
        (self.t / "music.bin").write_bytes(b"\1\2\3\4")
        done = mock.Mock(returncode=code)
        with mock.patch.object(disc.shutil, "which", return_value="cdrdao"):
            with mock.patch.object(disc.sp, "run", return_value=done) as run, mock.patch("builtins.print"):
                disc.burn(self.t, True, str(self.track), 8, practice)
        return run.call_args.args[0]

    def test_practice_never_writes(self):
        self.assertIn("--simulate", self.burn(True))
        self.assertNotIn("--simulate", self.burn(False))
        self.assertEqual((self.t / "music.raw").read_bytes(), b"\2\1\4\3")

    def test_failed_burn_is_reported(self):
        with self.assertRaisesRegex(ValueError, "burn failed"):
            self.burn(False, 1)


if __name__ == "__main__":
    unittest.main()

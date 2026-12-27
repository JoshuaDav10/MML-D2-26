#!/usr/bin/env python3
"""Print the message text of one area file:  python3 tools/stage_messages.py disks/us/CDDATA/DAT/ST03_00.BIN [message number]

The text is in the block named ..\\mess\\*.msg (loaded at 0x80153000). It starts with a table of
u16 offsets, one per message. The character map was worked out from the text itself."""
import struct, sys

CH = {0x0C: "'", 0x0D: "!", 0x0E: "?", 0x4F: " ", 0x5C: ",", 0x5E: ".", 0x86: " / "}
CH.update({0x15 + i: c for i, c in enumerate("ABCDEFGHIJKLMNOPQRSTUV")})
CH.update({0x2C: "W", 0x2D: "X", 0x2E: "Y", 0x2F: "Z"})
CH.update({0x30 + i: c for i, c in enumerate("abcdefghijklmn")})
CH.update({0x3F + i: c for i, c in enumerate("opqrstuvwxyz")})
# control codes seen, with the number of argument bytes (from the byte patterns; not from the code)
ARGS = {0xA4: 2, 0x87: 2, 0x8F: 4, 0x84: 4, 0x8C: 6, 0x93: 2, 0x8B: 2}


def messages(path):
    d = open(path, "rb").read()
    for o in range(0, len(d) - 0x800, 0x800):
        name = d[o + 64:o + 128].split(b"\0")[0].decode("latin1").lower()
        if name.startswith("..") and name.endswith(".msg"):
            size = struct.unpack("<I", d[o + 4:o + 8])[0]
            b = d[o + 0x800:o + 0x800 + size]
            n = struct.unpack("<H", b[:2])[0] // 2
            off = list(struct.unpack("<%dH" % n, b[:2 * n])) + [size]
            for i in range(n):
                s, p, out = b[off[i]:off[i + 1]], 0, ""
                while p < len(s):
                    c = s[p]
                    p += 1
                    if c in CH:
                        out += CH[c]
                    elif c >= 0x80:
                        p += ARGS.get(c, 0)
                        out += " " if c in (0x9F, 0x87) else ""
                    else:
                        out += "<%02X>" % c
                yield i, " ".join(out.split())


if __name__ == "__main__":
    for i, t in messages(sys.argv[1]):
        if len(sys.argv) < 3 or int(sys.argv[2], 0) == i:
            print("%02X  %s" % (i, t))

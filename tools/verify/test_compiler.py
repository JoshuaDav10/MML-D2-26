"""The tracked compiler: its one binary fix, and the crash that fix removes. No disc required."""

import hashlib
import subprocess
import unittest
from pathlib import Path

from toolchain import COMPILER_FIX, COMPILER_HASH

ROOT = Path(__file__).resolve().parents[2]
CC = ROOT / "bin/cc1-27"

# The delayed-branch pass moves "i -= 1" (an add of -960 to the walking pointer) from the
# top of the loop into the slot of the branch back to it, and must put the opposite add on
# the way out. Before the fix the compiler crashed there.
LOOP = """
typedef struct { unsigned char b[0x3C0]; } B;
extern B pool[];
extern unsigned char mode[];
extern int took;
extern int now();
extern void one(), two();
void walk(void)
{
    int i;
    unsigned char *p;

    i = 16;
    do {
        i -= 1;
        p = pool[i].b;
        if ((signed char)mode[0x50] == 0x17) {
            if (*(signed char *)p & p[6] & 2) {
                one(p);
            }
        } else {
            if (*(signed char *)p & p[6] & 2) {
                two(p);
            }
        }
    } while (i);
    took = now(1) & 0xFFFF;
}
"""


class CompilerTests(unittest.TestCase):
    def test_the_tracked_compiler_is_the_earlier_one_with_only_the_recorded_bytes_changed(self):
        data = CC.read_bytes()
        self.assertEqual(hashlib.sha256(data).hexdigest(), COMPILER_HASH)
        at, old, new = COMPILER_FIX["offset"], bytes.fromhex(COMPILER_FIX["old"]), bytes.fromhex(COMPILER_FIX["new"])
        self.assertEqual(len(old), len(new))
        self.assertEqual(data[at : at + len(new)], new)
        earlier = data[:at] + old + data[at + len(old) :]
        self.assertEqual(hashlib.sha256(earlier).hexdigest(), COMPILER_FIX["before"])

    def test_an_add_moved_into_the_branch_slot_no_longer_crashes(self):
        done = subprocess.run(
            [CC, "-mcpu=3000", "-quiet", "-w", "-O2", "-G8", "-mel"],
            input=LOOP.encode(),
            capture_output=True,
        )
        self.assertEqual(done.returncode, 0, done.stderr.decode(errors="replace")[:300])
        text = done.stdout.decode()
        self.assertIn("addu\t$16,$16,-960", text)
        self.assertIn("addu\t$16,$16,960", text)  # the opposite add after the branch


if __name__ == "__main__":
    unittest.main()

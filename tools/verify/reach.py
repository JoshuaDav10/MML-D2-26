"""How far code reaches from the names it uses. Part of ./mml shift.

The names in the data were given one by one, and one record often got several: a camera and its
position, a matrix and its rows. Code takes the address of the first and reads the others from
there, so they have to stay neighbours. This file follows such an address through the registers and
into the functions that it is passed to, and collects every place that is read or written.

It reads each function from top to bottom, and the body of a loop that counts to a known number a
second time as in its last round. Where a jump leads forward it also reads on from there, up to the
next jump that is always taken. That can join too much, which only means that ./mml shift leaves a place alone. What it cannot see is a loop with an end that is
only known while the game runs. config/together.us.txt has what playing has shown."""

import bisect
import collections
import math

ROUNDS = 6  # how deep an address is followed through calls
FAR = 0x6000  # the largest record is smaller
ARGUMENTS = (4, 5, 6, 7)
SCRATCH = (*range(1, 16), 24, 25)  # registers that a called function may change
SP = 29
INDEXED = -2  # in place of an argument's number: something unknown was added to the address
NUMBER = -1  # in place of a name's address: the register holds a plain number

LOADED = -3  # in place of a name's address: a word out of a table, one of the listed places
HALF = -4  # in place of a name's address: only its upper half
MANY = 400  # a table with more functions than this is not followed

# Functions that copy or clear memory: which arguments are addresses, which one is the size, its unit
SIZED = {
    "Mem_copy_words": ((0, 1), 2, 4),
    "func_800176A4": ((0, 1), 2, 0x10),
    "func_800176DC": ((0, 1), 2, 0x20),
    "memclr": ((0,), 1, 4),
    "memcpy": ((0, 1), 2, 1),
    "memset": ((0,), 2, 1),
}
CLEAR = "func_800177CC"  # from its first argument to its second


def signed(half):
    return half - 0x10000 if half & 0x8000 else half


class Reach:
    """places[program, address of a name] = the places reached from it.

    A register holds one of these. If it is not listed, it can hold anything.
    (name's address, None, offset)     INDEXED in place of None: an unknown index was added
    (None, which argument, offset)     an address that the function was given
    (NUMBER, None, value)              a plain number
    (LOADED, {(program, address)}, 0)  a word out of a table, one of these places"""

    def __init__(self, programs, values, main):
        self.programs, self.values, self.main = programs, values, main
        self.places = collections.defaultdict(set)  # (program that owns the name, its address)
        helpers = {main_name: programs[main].labels.get(main_name) for main_name in (*SIZED, CLEAR)}
        self.labels = {n: sorted(set(p.labels.values())) for n, p in programs.items()}
        self.tables = {}
        self.sized = {helpers[n]: how for n, how in SIZED.items() if helpers[n]}
        self.clear = helpers[CLEAR]
        self.starts = {
            n: sorted({v for v in p.labels.values() if p.code[0] <= v < p.code[1]}) for n, p in programs.items()
        }
        self.arguments = {(n, a): [set() for _ in ARGUMENTS] for n in programs for a in self.starts[n]}
        for _ in range(ROUNDS):
            if not any([self.function(n, a, i) for n in programs for i, a in enumerate(self.starts[n])]):
                break

        for name in programs:
            self.rows(name)

    def rows(self, name):
        """A table read in rows: the row of an unknown number, times the size of a row. When the next
        name comes sooner than the next row, the names are the columns of one table."""
        p, starts = self.programs[name], set(self.starts[name])
        # register: (None, a number that is only known by its name, times what), (address, None, size
        # of a row) or (HALF, None, size of a row) after the first half of an address
        held, names = {}, 0
        for at in range(p.code[0], p.code[1], 4):
            if at in starts:
                held = {}
            word = p.word(at)
            op, rs, rt, rd = word >> 26, word >> 21 & 31, word >> 16 & 31, word >> 11 & 31
            place = p.relocations[at][0][3] if at in self.values[name] else None
            if place is not None and op == 15:
                held[rt] = HALF, None, 0
            elif place is not None and op not in (2, 3):
                size = held[rs][2] if rs in held and held[rs][0] == HALF else 0
                self.row(name, place, size)
                if op < 40:
                    held.pop(rt, None)
                    if op == 9:
                        held[rt] = place, None, size
            elif op == 0 and word & 63 in (0, 0x21, 0x23) and word:
                names += 2
                a, b = (held.get(r, (None, names + i, 1)) if r else (None, 0, 0) for i, r in enumerate((rs, rt)))
                if rs and rs not in held:
                    held[rs] = a
                if rt and rt not in held:
                    held[rt] = b
                if a[0] is not None and b[0] is None:
                    a, b = b, a  # the address is the second one
                if word & 63 == 0:
                    new = (None, b[1], b[2] << (word >> 6 & 31)) if b[0] is None and rt else None
                elif b[0] is not None:
                    new = (b[0], None, math.gcd(b[2], a[2])) if a[0] is None and word & 63 == 0x21 else None
                    if new and b[0] != HALF:
                        self.row(name, b[0], new[2])
                elif a[1] == b[1] or 0 in (rs, rt):
                    times = a[2] + b[2] if word & 63 == 0x21 else abs(a[2] - b[2])
                    new = None, a[1] or b[1], times
                else:
                    new = None, names, math.gcd(a[2], b[2])
                held.pop(rd, None)
                if new:
                    held[rd] = new
            elif op == 0:
                held.pop(rd, None)
            elif op < 40 and op not in (1, 2, 4, 5, 6, 7):
                held.pop(rt, None)
            if at - 4 in p and p.word(at - 4) >> 26 == 3:
                for r in SCRATCH:
                    held.pop(r, None)

    def row(self, name, place, size):
        owner = name if place in self.programs[name] else self.main
        p = self.programs[owner]
        if 1 < size < 0x1000 and place in p and not p.code[0] <= place < p.code[1]:
            self.places[owner, place].add(place + size - 1)

    def table(self, name, address):
        """The places that the words of a table lead to, from here to the next name."""
        if (name, address) not in self.tables:
            p, labels = self.programs[name], self.labels[name]
            i = bisect.bisect(labels, address)
            end = min(labels[i] if i < len(labels) else p.end, address + FAR)
            found = set()
            for at in range(address, end, 4):
                for _, symbol, fixed, value in p.relocations.get(at, ()):
                    owner, _, inner = symbol.partition(".")
                    if fixed and inner and owner in self.programs:
                        found.add((owner, value))
                    else:
                        place = self.values[name].get(at)
                        found.add((name if place in p else self.main, place))
            self.tables[name, address] = frozenset(found)
        return self.tables[name, address]

    def load(self, function, held, offset):
        """What a register holds after reading from an address."""
        base, argument, at = held
        if base is None or base == NUMBER:
            return None
        if base == LOADED:
            sources = argument
        else:
            sources = [(function[0] if base in self.programs[function[0]] else self.main, base + at)]
        found = set()
        for name, address in sources:
            if address + offset in self.programs[name] and not self.programs[name].code[0] <= address < self.programs[name].code[1]:
                found |= self.table(name, address + offset)
        return (LOADED, frozenset(found), 0) if 0 < len(found) < MANY else None

    def note(self, function, held, offset):
        base, argument, at = held
        if base == LOADED:
            for name, address in argument:
                p = self.programs[name]
                if address in p and not p.code[0] <= address < p.code[1] and 0 < at + offset < FAR:
                    self.places[name, address].add(address + at + offset)
        elif base is None:
            if 0 <= at + offset < FAR:
                self.arguments[function][argument].add(at + offset)
        elif base != NUMBER and (0 < at + offset < FAR or -FAR < at + offset < 0 and argument != INDEXED):
            owner = function[0] if base in self.programs[function[0]] else self.main
            self.places[owner, base].add(base + at + offset)

    def call(self, function, registers, target):
        given = [registers.get(r) for r in ARGUMENTS]
        if target in self.sized:
            pointers, size, unit = self.sized[target]
            if given[size] and given[size][0] == NUMBER and given[size][2] > 0:
                for i in pointers:
                    if given[i]:
                        self.note(function, given[i], given[size][2] * unit - 1)
        elif target == self.clear and given[0] and given[1]:
            if given[0][0] not in (None, NUMBER, LOADED) and given[1][0] not in (None, NUMBER, LOADED):
                self.note(function, given[0], sum(given[1][::2]) - sum(given[0][::2]))
        else:
            if isinstance(target, frozenset):  # through a table of functions
                called = [f for f in target if f in self.arguments]
            else:
                called = [f for f in ((function[0], target), (self.main, target)) if f in self.arguments][:1]
            for i, held in enumerate(given):
                if called and held and held[0] != NUMBER:
                    for offset in set().union(*(self.arguments[f][i] for f in called)):
                        self.note(function, held, offset)
        for r in SCRATCH:
            registers.pop(r, None)

    def function(self, name, start, index):
        """Read one function. True when something new about its arguments came out."""
        starts, me = self.starts[name], (name, start)
        end = starts[index + 1] if index + 1 < len(starts) else self.programs[name].code[1]
        before = [len(s) for s in self.arguments[me]]
        self.jumped = set()  # (place, what the registers held) that was read after a jump
        self.block(me, start, end, {r: (None, i, 0) for i, r in enumerate(ARGUMENTS)}, 0)
        return [len(s) for s in self.arguments[me]] != before

    def block(self, me, start, end, registers, depth):
        """Read some code. registers: what they hold at its start, changed as the code goes on."""
        p = self.programs[me[0]]
        entered = {}  # what the registers held at each place, for the loops
        target = loop = ahead = None  # of a call, a loop or a jump, whose delay slot comes first
        for at in range(start, end, 4):
            entered[at] = dict(registers)
            word = p.word(at)
            op, now, again, then = word >> 26, target, loop, ahead
            target = loop = ahead = None
            if op in (2, 3) or op == 0 and word & 63 == 9:
                target = self.values[me[0]].get(at, NUMBER)
                through = registers.get(word >> 21 & 31) if op == 0 else None
                if through and through[0] == LOADED:
                    target = through[1]
            elif op in (1, 4, 5, 6, 7) and at not in p.relocations and signed(word & 0xFFFF) < 0:
                loop = at + 4 + 4 * signed(word & 0xFFFF)
            if op == 2:
                ahead = at & 0xF0000000 | (word & 0x3FFFFFF) << 2
            elif op in (1, 4, 5, 6, 7):
                ahead = at + 4 + 4 * signed(word & 0xFFFF)
            self.step(me, p, at, word, registers)
            if then is not None and at < then < end and depth < 3:
                self.jump(me, then, end, registers, depth)
            if now is not None:
                self.call(me, registers, now)
            if again is not None and again in entered and depth < 3:
                last = self.last_round(p, again, at, entered[again])
                if last:
                    self.block(me, again, at + 4, last, depth + 1)

    def jump(self, me, start, end, registers, depth):
        """Read on where a jump leads, with what the registers hold at the jump."""
        held = {r: v for r, v in registers.items() if v and v[0] != NUMBER}
        key = start, frozenset(held.items())
        if not held or key in self.jumped:
            return
        self.jumped.add(key)
        p = self.programs[me[0]]
        for at in range(start, end, 4):
            word = p.word(at)
            if word >> 26 == 2 or word >> 26 == 0 and word & 63 == 8:
                end = min(end, at + 8)
                break
        self.block(me, start, end, dict(registers), depth + 1)

    def last_round(self, p, start, end, registers):
        """What the registers hold at the start of the last round of a loop, if that is known.
        `end` is the delay slot of its branch."""
        steps, compared = {}, {}
        for at in range(start, end + 4, 4):
            word = p.word(at)
            op, rs, rt, rd = word >> 26, word >> 21 & 31, word >> 16 & 31, word >> 11 & 31
            if op in (8, 9) and rs == rt and at not in p.relocations:
                steps[rt] = steps.get(rt, 0) + signed(word & 0xFFFF)
            elif op in (10, 11):
                compared[rt] = rs, signed(word & 0xFFFF)
            elif op == 0 and word & 63 in (42, 43):
                limit = registers.get(rt)
                compared[rd] = rs, limit[2] if limit and limit[0] == NUMBER else None

        def begin(r):
            held = (NUMBER, None, 0) if r == 0 else registers.get(r)
            return held[2] if held and held[0] == NUMBER else None

        word = p.word(end - 4)
        op, rs, rt = word >> 26, word >> 21 & 31, word >> 16 & 31
        counter, limit, extra = rs, 0, 0
        if op == 5 and rt == 0 and rs in compared:
            counter, limit = compared[rs]
        elif op == 5:
            if rs not in steps:
                counter, rt = rt, rs
            limit = begin(rt)
        elif op == 1 and rt == 1:
            extra = 1  # it goes on at zero
        elif op != 7:
            return None
        first, step = begin(counter), steps.get(counter)
        if first is None or limit is None or not step or (limit - first) * step < 0:
            return None
        rounds = -(-abs(limit - first) // abs(step)) + extra
        if not 1 < rounds < FAR:
            return None
        return {r: (*held[:2], held[2] + (rounds - 1) * steps.get(r, 0)) for r, held in registers.items()}

    def step(self, me, p, at, word, registers):
        """One instruction."""
        op, rs, rt, rd = word >> 26, word >> 21 & 31, word >> 16 & 31, word >> 11 & 31
        half, special = word & 0xFFFF, word & 63
        zero = (NUMBER, None, 0)
        left, right = (zero if r == 0 else registers.get(r) for r in (rs, rt))
        if at in p.relocations:
            _, symbol, _, base = p.relocations[at][0]
            if op not in (2, 3) and op < 40:
                registers.pop(rt, None)
                if op == 35 and at in self.values[me[0]]:
                    place = self.values[me[0]][at]
                    if value := self.load(me, (place, None, 0), 0):
                        registers[rt] = value
                if op in (9, 13) and at in self.values[me[0]] and not symbol.startswith("."):
                    registers[rt] = base, None, self.values[me[0]][at] - base
        elif op >= 32:
            if left and rs != SP:
                self.note(me, left, signed(half))
            if op < 40:
                value = self.load(me, left, signed(half)) if left and op == 35 and rs != SP else None
                registers.pop(rt, None)
                if value:
                    registers[rt] = value
        elif op in (8, 9, 13, 15):
            registers.pop(rt, None)
            if op == 15:
                registers[rt] = NUMBER, None, half << 16
            elif left and left[0] != LOADED and (op != 13 or left[0] == NUMBER):
                registers[rt] = *left[:2], left[2] + signed(half) if op != 13 else left[2] | half
        elif op == 0 and special not in (8, 9):
            registers.pop(rd, None)
            numbers = bool(left and right and left[0] == right[0] == NUMBER)
            if special in (0x20, 0x21, 0x25):  # a copy, a sum, or an address and an unknown index
                held = [v for v in (left, right) if v]
                if any(v[0] == LOADED for v in held) and 0 not in (rs, rt):
                    held = []
                if len(held) == 2 and held[0][0] == NUMBER:
                    held.reverse()
                if len(held) == 2 and held[1][0] == NUMBER:
                    registers[rd] = *held[0][:2], held[0][2] + held[1][2]
                elif len(held) == 1 and held[0][0] != NUMBER:
                    copy = 0 in (rs, rt) or held[0][0] is None or held[0][0] == LOADED
                    registers[rd] = held[0] if copy else (held[0][0], INDEXED, held[0][2])
            elif special in (0x22, 0x23) and numbers:
                registers[rd] = NUMBER, None, left[2] - right[2]
            elif special in (0, 2, 3) and right and right[0] == NUMBER:
                by = word >> 6 & 31
                registers[rd] = NUMBER, None, right[2] << by if special == 0 else right[2] >> by
            registers.pop(0, None)
        elif 8 < op < 16 or op == 18 and rs in (0, 2):
            registers.pop(rt, None)

    def spans(self, name):
        """[(place of the first name, place of the last)] in the data of one program."""
        p = self.programs[name]
        labels = sorted(set(p.labels.values()))
        found = []
        for (owner, base), places in self.places.items():
            if owner == name and base in p and not p.code[0] <= base < p.code[1]:
                first, last = (labels[max(bisect.bisect(labels, v) - 1, 0)] for v in (min(base, *places), max(places)))
                if first < base or last > base:
                    found.append((min(first, base), max(last, base)))
        return found

"""Copy matched C to stage locations whose bytes equal an already matched twin.

The verified count is by distinct function, so a location like this is not in the queue and no
worker is ever given it. Run this after a round is merged and verified, with no other batch open:

    .venv/bin/python -B tools/verify/twinfill.py BATCH [--dry] [--limit N] [--part K/N] [--only LABEL]
    ./mml batch check BATCH && ./mml batch merge BATCH --alone

--part K/N splits the stages over N processes that may run at the same time. Every copy goes
through the batch's own submit, so it is recorded only when the linked result is exact in the
batch's copy of the target file. Three things stop a plain copy, and each is repaired:

  parse error      a type the target file does not have: its definition is brought along
  too few args     the target file declares a callee with more parameters than the twin's file:
                   the call goes through a cast with the return type the twin's file gives it
  conflicting      the draft's own declaration of a callee is dropped, or the function takes the
                   signature the target file declares and copies its arguments into typed locals

A repair that changes the code is simply not exact and is not recorded.
"""
import collections, os, re, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools/verify'))
import cli, ladder, workqueue

BASE_TYPES = set('void char short int long unsigned signed float double s8 u8 s16 u16 s32 u32 s64 u64 f32 f64'.split())


def function_text(source, name):
    """The function and what stands between it and the item before it: comment, types, externs."""
    m = re.search(r'(?m)^(?![ \t#/*}])[^;{}()\n]*\b' + re.escape(name) + r'\s*\([^;{]*\)\s*\{', source)
    if not m:
        return None
    depth, i = 0, m.end() - 1
    while True:
        depth += {'{': 1, '}': -1}.get(source[i], 0)
        i += 1
        if depth == 0:
            break
    head = source[:m.start()]
    cut = max(head.rfind('\n}\n') + 3 if '\n}\n' in head else 0,
              max((x.end() for x in re.finditer(r'(?m)^(?:INCLUDE_ASM|INCLUDE_RODATA|RODATA_\w+)\(.*\);[^\n]*\n', head)), default=0),
              max((x.end() for x in re.finditer(r'(?m)^#include[^\n]*\n', head)), default=0))
    return source[cut:i].strip('\n') + '\n'


def typedef_names(block):
    """Names a typedef statement declares."""
    block = block.strip()
    m = re.search(r'\(\s*\*\s*(\w+)\s*\)\s*\(', block)           # typedef void (*Fn)(...)
    if m and '{' not in block:
        return [m[1]]
    tail = block[block.rfind('}') + 1:] if '}' in block else re.sub(r'^typedef\b', '', block)
    tail = tail.rstrip(';')
    if '}' not in block:
        return re.findall(r'(\w+)\s*(?:\[[^\]]*\])*\s*$', tail)[-1:]
    return re.findall(r'(\w+)\s*(?:\[[^\]]*\])*\s*(?:,|$)', tail)


def includes(source, folder):
    out = []
    for m in re.finditer(r'(?m)^#include\s+"([^"]+)"[^\n]*\n', source):
        for base in (folder, ROOT / 'include'):
            p = base / m[1]
            if p.exists():
                out.append((m[0], p))
                break
    return out


class Unit:
    """What one source file defines: types by name, with the text that defines each."""

    def __init__(self, path):
        self.path = ROOT / path
        self.text = self.path.read_text()
        self.defs = {}       # name -> text to bring along
        self.order = []
        guarded = [(m.span(), m[0]) for m in ladder.GUARD.finditer(self.text)]
        for m in ladder.TYPEDEF.finditer(self.text):
            block = m[0]
            for (a, b), whole in guarded:
                if a <= m.start() < b:
                    block = whole
            for n in typedef_names(m[0]):
                if n not in self.defs:
                    self.defs[n] = block
                    self.order.append(n)
        self.inc = includes(self.text, self.path.parent)
        self.inc_names = {}
        for line, p in self.inc:
            for m in ladder.TYPEDEF.finditer(p.read_text()):
                for n in typedef_names(m[0]):
                    self.inc_names.setdefault(n, line)

    def knows(self, name):
        return name in self.defs or name in self.inc_names


UNITS = {}


def unit(path):
    if path not in UNITS:
        UNITS[path] = Unit(path)
    return UNITS[path]


def bring_types(text, twin, target):
    """Definitions of the types the draft names that the target file lacks."""
    add, seen, work = [], set(), text
    for _ in range(4):
        new = []
        for n in twin.order:
            if n in seen or target.knows(n) or not re.search(r'\b' + re.escape(n) + r'\b', work):
                continue
            if twin.defs[n] in text or twin.defs[n] in ''.join(add):
                seen.add(n)
                continue
            seen.add(n)
            new.append(twin.defs[n])
        for n, line in twin.inc_names.items():
            if n in seen or target.knows(n) or not re.search(r'\b' + re.escape(n) + r'\b', work):
                continue
            seen.add(n)
            if line not in add and line not in new:
                new.append(line)
        if not new:
            break
        add += [b for b in new if b not in add]
        work = text + ''.join(add)
    if not add:
        return None
    # the twin's own order, so a type stands before the one that uses it
    add.sort(key=lambda b: twin.text.find(b) if b in twin.text else -1)
    return ''.join(b if b.endswith('\n') else b + '\n' for b in add) + text


def declared_return(sources, callee):
    for src in sources:
        m = re.search(r'(?m)^[ \t]*(?:extern\s+)?((?:unsigned\s+|signed\s+|struct\s+)?[A-Za-z_]\w*[ \t\*]*?)\s*\b' + re.escape(callee) + r'\s*\([^;{]*\)\s*;', src)
        if m and m[1].strip() not in ('return', 'else', 'do'):
            return re.sub(r'\s+', ' ', m[1].strip()).replace(' *', '*')
    return 's32'


def cast_calls(text, callee, ret):
    pat = re.compile(r'(?<![\w)])' + re.escape(callee) + r'\s*\(')
    out, last, changed = [], 0, False
    for m in pat.finditer(text):
        start = max(text.rfind(c, 0, m.start()) for c in ';{}\n') + 1
        before = text[start:m.start()]
        if re.fullmatch(r'\s*(?:extern\s+)?(?:unsigned\s+|signed\s+|struct\s+)?[A-Za-z_]\w*[\s\*]+', before):
            continue                                   # a declaration, not a call
        out.append(text[last:m.start()] + f'(({ret} (*)()){callee})(')
        last, changed = m.end(), True
    return ''.join(out) + text[last:] if changed else None


def own_signature(text, name, target):
    """Give the function the signature the target file declares; copy arguments into typed locals."""
    d = re.search(r'(?m)^(?![ \t#/*}])([A-Za-z_][\w \t\*]*?)\s*\b' + re.escape(name) + r'\s*\(([^;{)]*)\)\s*\{', text)
    t = re.search(r'(?m)^(?![ \t#/*}])(?:extern\s+)?([A-Za-z_][\w \t\*]*?)\s*\b' + re.escape(name) + r'\s*\(([^;{)]*)\)\s*;', target.text)
    if not d:
        return None
    if not t:
        # No declaration in the target file: it was called before it is defined, which
        # declares it as returning int. A void definition then clashes; an s32 one does not.
        if d[1].strip() == 'void' and re.search(r'\b' + re.escape(name) + r'\s*\(', target.text):
            return text[:d.start(1)] + 's32' + text[d.end(1):]
        return None
    ret_t = t[1].strip()
    params_d = [p.strip() for p in d[2].split(',')] if d[2].strip() not in ('', 'void') else []
    params_t = [p.strip() for p in t[2].split(',')] if t[2].strip() not in ('', 'void') else []
    if t[2].strip() == '':
        params_t = None                                 # () says nothing about the arguments
    if params_t is not None and len(params_t) < len(params_d):
        return None
    head, locals_ = [], []
    for i, p in enumerate(params_d):
        m = re.fullmatch(r'(.*?)(\w+)', p)
        if not m:
            return None
        ptype, pname = m[1].strip(), m[2]
        ttype = None
        if params_t is not None:
            ttype = re.sub(r'\b\w+$', '', params_t[i]).strip() if re.search(r'[\*\s]\w+$', params_t[i]) else params_t[i]
            ttype = ttype or params_t[i]
        if ttype is None or ttype.replace(' ', '') == ptype.replace(' ', ''):
            head.append(p)
        else:
            head.append(f'{ttype} arg{i}_')
            locals_.append(f'    {ptype} {pname} = ({ptype})arg{i}_;\n')
    for i in range(len(params_d), len(params_t or [])):
        ttype = re.sub(r'\b\w+$', '', params_t[i]).strip() if re.search(r'[\*\s]\w+$', params_t[i]) else params_t[i]
        head.append(f'{ttype or params_t[i]} arg{i}_')
    new_head = f"{ret_t} {name}({', '.join(head) if head else 'void'}) {{\n" + ''.join(locals_)
    rest = text[d.end():]
    return text[:d.start()] + new_head + rest.lstrip('\n')


def repair(text, why, name, twin, target):
    m = re.search(r"too few arguments to function `(\w+)'", why)
    if m:
        return cast_calls(text, m[1], declared_return([text, twin.text], m[1]))
    m = re.search(r"conflicting types for `(\w+)'", why)
    if m:
        if m[1] != name:
            new = ladder.without(text, [m[1]])
            return new if new != text else None
        return own_signature(text, name, target)
    m = re.search(r"`(\w+)' undeclared", why)
    if m:
        d = re.search(r'(?m)^extern [^\n;]*\b' + re.escape(m[1]) + r'\b[^\n;]*;\n', twin.text)
        return d[0] + text if d and d[0] not in text else None
    if 'parse error' in why:
        return bring_types(text, twin, target)
    return None


def main():
    os.chdir(ROOT)
    os.environ.setdefault('MML_WORKER', 'lead')
    args = sys.argv[1:]
    dry = '--dry' in args
    limit = int(args[args.index('--limit') + 1]) if '--limit' in args else None
    only = args[args.index('--only') + 1] if '--only' in args else None
    part = args[args.index('--part') + 1] if '--part' in args else '0/1'
    k, n = map(int, part.split('/'))
    world, batch = ladder.World(cli.git), ladder.Batch(args[0])
    rows = [r for r in world.all if r['realm'] == 'stage']
    twins = collections.defaultdict(list)
    for r in rows:
        if r['form'] == 'C':
            twins[r['sha256']].append(r)
    todo = [r for r in rows if r['form'] != 'C' and r['sha256'] in twins]
    archives = sorted({r['archive'] for r in todo})
    mine = {a for i, a in enumerate(archives) if i % n == k}
    todo = [r for r in todo if r['archive'] in mine and (not only or workqueue.label(r) == only)][:limit]
    done, tally = batch.recorded(), collections.Counter()
    for r in todo:
        label = workqueue.label(r)
        if label in done:
            tally['already'] += 1
            continue
        target = unit(r['source'])
        status, why, steps = 'NO TEXT', '', []
        for t in sorted(twins[r['sha256']], key=lambda t: (t['archive'] != r['archive'], t['source']))[:2]:
            twin = unit(t['source'])
            text = function_text(twin.text, t['name'])
            if not text:
                continue
            if t['name'] != r['name']:
                text = re.sub(r'\b' + re.escape(t['name']) + r'\b', r['name'], text)
            steps = []
            for _ in range(6):
                status, lines = ladder.submit(world, batch, label, text, 'copy', spread=False, dry=dry)
                why = ladder.main_error(lines) or ''
                if status in ('EXACT', 'RECORDED'):
                    break
                kind = re.sub(r"`\w+'", '', why.split(': ', 1)[-1])[:24]
                new = repair(text, why, r['name'], twin, target)
                if not new or new == text:
                    break
                steps.append(kind.strip())
                text = new
            if status in ('EXACT', 'RECORDED'):
                break
        tally[status] += 1
        print(f"{label}  {status}  {'after: ' + ', '.join(steps) + '  ' if steps else ''}{'' if status in ('EXACT', 'RECORDED') else why[:140]}", flush=True)
    print('part', part, dict(tally), flush=True)


if __name__ == '__main__':
    main()

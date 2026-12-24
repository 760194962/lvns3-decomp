#!/usr/bin/env python3
"""Show and steer the register choice of Visual C++ 4.2 (see README.md here).

  py match/regs/regs.py check [files...]                 does the model agree with the compiler?
  py match/regs/regs.py show  FILE FUNCTION [-v]         variables, live ranges and registers
  py match/regs/regs.py solve FILE FUNCTION --want i=esi [--swap x,y] [--free t3] [-o OUT]

Common: --vc <MSVC420 dir> (or MSVC420), --flags. solve also takes --exe (or LVNS3_EXE)
to compare the result with the original.
"""
import argparse, collections, ctypes, difflib, glob, hashlib, math, multiprocessing, os, random, re, shutil, subprocess
import sys, tempfile, time
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
import match

# The addresses below belong to this one file.
C2_SHA1 = "c6ebf6446367b9148e7f2f136592d54ac26a1107"
REG = {0: "eax", 1: "ecx", 2: "edx", 3: "ebx", 5: "ebp", 6: "esi", 7: "edi", 0x20: "mem"}
NUM = {v: k for k, v in REG.items()}
MEM = 0x20
SYM = "esi+4>10>18>"
POINTS = [
    "438f63 $ebx+4>14",                                             # next function: its name
    # one variable in the walk through the buckets: bucket, kind, frame offset, number, storage, name
    "41e308 esp+10 w%sc %s4 %s24 %s20 $%s14" % ((SYM,) * 5),
    "41d965 esp+0 wecx wedx wesp+4",                                # a live range: caller, id, from, to
    "41b5e4 ecx 486e04>0 @T",                                       # before colouring: rule, round
    "41b689 486e04>0 487294>0 @T",                                  # after it: round, registers
]
BUCKETS, WALK = 0x4861C0, "41e376"
TEMP, AUTO = 0x18, 6


def fail(msg):
    sys.exit("regs.py: " + msg)


# ---- the compiler under the tracer ------------------------------------------------

def build(vc):
    """a private copy of the compiler with trace.c in the place of C2.EXE; returns its folder"""
    c2 = os.path.join(vc, "bin", "C2.EXE")
    if not os.path.exists(c2):
        fail("no bin/C2.EXE in %s" % vc)
    if hashlib.sha1(open(c2, "rb").read()).hexdigest() != C2_SHA1:
        fail("this C2.EXE is another version; the addresses in regs.py do not fit it")
    src = [open(os.path.join(HERE, f), "rb").read() for f in ("trace.c", "colour.c")]
    key = hashlib.sha1(b"\0".join(src)).hexdigest()[:12]
    out = os.path.join(tempfile.gettempdir(), "vc42-regs-" + key)
    if os.path.exists(os.path.join(out, "ready")):
        return out
    if not shutil.which("gcc"):
        fail("needs a 64-bit MinGW gcc in PATH")
    os.makedirs(out, exist_ok=True)
    for f in glob.glob(os.path.join(vc, "bin", "*")):
        n = os.path.basename(f).upper()
        if n in ("C1.EXE", "CL.EXE", "C1.ERR", "C23.ERR", "CL.ERR", "CL32.MSG") or n.endswith(".DLL"):
            shutil.copy(f, out)
    shutil.copy(c2, os.path.join(out, "C2R.EXE"))
    for a in (["-o", "C2.EXE", "trace.c"], ["-shared", "-o", "colour.dll", "colour.c"]):
        r = subprocess.run(["gcc", "-O2", *a[:-1], os.path.join(HERE, a[-1])], cwd=out, capture_output=True, text=True)
        if r.returncode:
            fail("gcc: " + r.stderr)
    open(os.path.join(out, "ready"), "w").close()
    return out


class Tools:
    def __init__(self, vc, flags=None):
        self.vc, self.flags = os.path.abspath(vc), flags
        self.dir = build(self.vc)

    def trace(self, text, folder):
        """compile the text; returns {function: Function} in the order of compilation"""
        own = re.search(r"^// FLAGS (.+)$", text, re.M)
        flags = self.flags or (own and own[1]) or match.DEFAULT_FLAGS
        with tempfile.TemporaryDirectory() as td:
            p = lambda n: os.path.join(td, n)
            open(p("t.c"), "w", encoding="utf-8", newline="\n").write(text)
            open(p("points"), "w").write("\n".join(POINTS) + "\n")
            env = dict(os.environ, INCLUDE=os.path.join(self.vc, "include"), REGS_POINTS=p("points"), REGS_LOG=p("log"),
                       PATH=self.dir + os.pathsep + os.environ["PATH"])
            r = subprocess.run([os.path.join(self.dir, "CL.EXE"), "/nologo", "/c", "/w", *flags.split(),
                                "/I" + os.path.abspath(folder), "/Fo" + p("t.obj"), p("t.c")],
                               cwd=td, env=env, capture_output=True, text=True, errors="replace")
            if r.returncode or not os.path.exists(p("log")):
                raise RuntimeError("the compiler failed:\n" + r.stdout + r.stderr)
            log = open(p("log")).read().splitlines()
        out, cur = {}, None
        for l in log:
            t = l.split()
            if t[0] == "438f63":
                name = t[1][1:] if t[1].startswith("_") else t[1]
                cur = out[re.sub(r"@\d+$", "", name)] = Function(name)
            elif cur:
                cur.feed(t)
        return out


# ---- what the compiler had in front of it --------------------------------------

class Var:
    """an entry of the bucket table: a local, a compiler temporary, or something fixed"""
    def __init__(self, v):
        self.bucket = (int(v[0], 16) - BUCKETS) // 4
        self.temp = int(v[1], 16) & 0xFF == TEMP
        self.local = not self.temp and int(v[4], 16) == AUTO        # or a parameter
        self.frame = (int(v[2], 16) ^ 1 << 31) - (1 << 31)
        self.num, self.name, self.ranges = int(v[3], 16), v[5], []
        self.added = False
        if self.name.startswith("_"):
            self.name = self.name[1:]
        if self.temp:
            self.num, self.name = 0, ""


def added():
    """the entry for ranges that the compiler makes after the walk; they are numbered last"""
    v = Var(["%x" % (BUCKETS + 4 * 32), "0", "0", "0", "0", "?"])
    v.name, v.added = "", True
    return v


class Function:
    def __init__(self, name):
        self.name, self.vars, self.tables = name, [], []

    def feed(self, t):
        if t[0] == "41e308":
            self.vars.append(Var(t[1:]))
        elif t[0] == "41d965":
            if t[1] != WALK and not (self.vars and self.vars[-1].added):
                self.vars.append(added())
            self.vars[-1].ranges.append(tuple(int(x, 16) for x in t[2:]))
        elif t[0] in ("41b5e4", "41b689"):
            self.tables.append((t[0], [int(x, 16) for x in t[1:]], []))
        elif t[0] == "N":
            i = t.index(":")
            f = [int(x, 16) for x in t[2:i]]
            self.tables[-1][2].append(dict(
                chain=int(t[1]), at=f[0], prio=f[3:5], deg=f[5] & 0xFFFF, cost=f[5] >> 16, id=f[6] & 0xFFFF,
                flags=f[7], near=[int(x, 16) for x in t[i + 1:]]))

    def ready(self):
        """the last round of colouring as arrays; False if there was nothing to colour"""
        after = [t for t in self.tables if t[0] == "41b689"]
        if not after:
            return False
        rnd, self.k = after[-1][1]
        before = [t for t in self.tables if t[0] == "41b5e4" and t[1][1] == rnd]
        if not before:
            return False
        self.rule, self.rounds = before[-1][1][0], rnd
        self.nodes = nodes = before[-1][2]
        ix = {n["at"]: i for i, n in enumerate(nodes)}
        # chains 0-31 hold the machine registers, 32-63 the ranges to colour, 64-95 those with a wish
        self.active = [n["chain"] >= 32 and not n["flags"] & 0x800 for n in nodes]
        self.late = [i for i, n in enumerate(nodes) if n["chain"] >= 64 and self.active[i]]
        regs = {n["at"]: n["flags"] & 0x3F for n in after[-1][2]}
        self.real = [regs.get(n["at"], MEM) for n in nodes]
        byid = {n["id"]: i for i, n in enumerate(nodes) if n["chain"] >= 32}
        # Every entry takes ids in turn. A volatile global may take one without a live range;
        # the gap in the ids shows it. None stands for such an id.
        expect, idle = None, None
        for v in self.vars:
            v.nodes = [byid.get(r[0]) for r in v.ranges]
        for v in self.vars:
            if not v.ranges:
                idle = idle or v
                continue
            gap = v.ranges[0][0] - (expect if expect is not None else v.ranges[0][0])
            if gap > 0:
                (idle or v).nodes[:0] = [None] * gap
            expect, idle = v.ranges[-1][0] + 1, None
        self.near = [[ix[a] for a in n["near"] if a in ix] for n in nodes]
        # labels: name, name.2 for the second live range; t1, t2.. for temporaries by place in the frame
        temps = sorted({v.frame for v in self.vars if v.temp}, reverse=True)
        seen, self.label = collections.Counter(), {}
        for v in sorted(self.vars, key=lambda v: (v.num, -v.frame)):    # not in the order of the buckets
            base = v.name or ("t%d" % (temps.index(v.frame) + 1) if v.temp else "x" if v.added else "?%x" % v.num)
            for n in v.nodes:
                seen[base] += 1
                if n is not None:
                    self.label[n] = base + (".%d" % seen[base] if seen[base] > 1 else "")
        for i, n in enumerate(nodes):
            if self.active[i] and i not in self.label:
                self.label[i] = "#%x" % n["id"]
        return any(self.active)


class Model:
    """works out the registers of one function for any numbering of its variables"""
    def __init__(self, tools, f):
        self.f, self.k = f, f.k
        self.dll = ctypes.CDLL(os.path.join(tools.dir, "colour.dll"))
        arr = lambda l: (ctypes.c_int * max(1, len(l)))(*l)
        first, flat = [0], []
        for l in f.near:
            flat += l
            first.append(len(flat))
        N = f.nodes
        if not self.dll.graph(len(N), arr(first), arr(flat), arr([n["deg"] for n in N]),
                              arr([n["prio"][1 if f.rule else 0] for n in N]), arr([n["flags"] & 0x3F for n in N])):
            fail("out of memory")
        self.out, self.list = (ctypes.c_int * len(N))(), (ctypes.c_int * len(N))()

    def run(self, keys):
        """keys: one sort key per entry of f.vars; they are walked in that order"""
        f, chains, i = self.f, [[] for _ in range(32)], 0
        for j in sorted(range(len(keys)), key=keys.__getitem__):
            for n in f.vars[j].nodes:
                if n is not None and f.active[n]:
                    chains[i & 31].insert(0, n)
                i += 1
        done = [n for c in chains for n in c]
        order = (done + f.late)[::-1]
        if len(order) > len(f.nodes):
            fail("internal: more ranges than nodes")
        self.list[:len(order)] = order
        left = self.dll.colour(self.list, len(order), self.k, self.out)
        return left, list(self.out)

    def natural(self):
        return [(v.bucket, j) for j, v in enumerate(self.f.vars)]


def same(f, regs):
    return [i for i in range(len(regs)) if f.active[i] and regs[i] != f.real[i]]


class Numbering:
    """what a source edit can move: the locals, the parameters together, and the temporaries"""
    def __init__(self, f):
        self.f = f
        own = [v for v in f.vars if v.local]
        self.params = sorted({v.num for v in own if v.frame > 0})
        self.locals = sorted({v.num for v in own} - set(self.params))
        self.groups = ([-1] if self.params else []) + self.locals
        self.first = {j: min([r[1] for r in v.ranges], default=0) for j, v in enumerate(f.vars)}
        self.of = [None if not v.local else -1 if v.num in self.params else v.num for v in f.vars]

    def keys(self, shift, extra):
        """shift: {group: places}, extra: number of additional 4-byte locals"""
        k = []
        for j, v in enumerate(self.f.vars):
            if v.temp:
                k.append(((v.bucket - 4 * extra) % 32, 1, -v.frame, j))
            elif v.added:
                k.append((32, 0, 0, j))
            else:
                k.append(((v.bucket + shift.get(self.of[j], 0)) % 32, 0, self.first[j], j))
        return k

    def name(self, num):
        return next(v.name for v in self.f.vars if v.num == num and v.local)


# ---- commands ----------------------------------------------------------------

def load(path):
    return open(path, encoding="utf-8").read(), os.path.dirname(os.path.abspath(path))


def pick(tools, path, name):
    text, folder = load(path)
    fs = tools.trace(text, folder)
    f = fs.get(name)
    if not f:
        fail("no function %s in %s (there are: %s)" % (name, path, ", ".join(fs)))
    if not f.ready():
        fail("%s has nothing to colour" % name)
    m = Model(tools, f)
    if same(f, m.run(m.natural())[1]):
        print("warning: the model does not reproduce this function; take the results as hints")
    return text, folder, f, m


def check(tools, files):
    def one(path):
        try:
            return tools.trace(*load(path))
        except RuntimeError as e:
            return e
    good = total = 0
    with ThreadPoolExecutor(min(8, os.cpu_count() or 1)) as pool:
        for path, fs in zip(files, pool.map(one, files)):
            if isinstance(fs, Exception):
                print(path, fs)
                total += 1
                continue
            for f in fs.values():
                if not f.ready():
                    continue
                total += 1
                m = Model(tools, f)
                left, regs = m.run(m.natural())
                bad = same(f, regs)
                good += not bad
                if bad:
                    print("  %-14s %-24s round %d, %d registers: %d of %d live ranges differ" % (
                        os.path.basename(path), f.name, f.rounds, f.k, len(bad), sum(f.active)))
    print("model = compiler for %d of %d functions with something to colour" % (good, total))
    return good == total


def show(tools, path, name, verbose):
    _, _, f, m = pick(tools, path, name)
    nb, rnd, seen = Numbering(f), random.Random(1), collections.defaultdict(collections.Counter)
    runs = 400
    for _ in range(runs):
        _, regs = m.run(nb.keys({g: rnd.randrange(32) for g in nb.groups}, 0))
        for i, r in enumerate(regs):
            seen[i][r] += 1
    print("%s: %d live ranges, %d registers, colouring round %d" % (name, sum(f.active), f.k, f.rounds))
    print("%-22s %-4s %6s %5s %6s %-11s %s" % ("live range", "reg", "cost", "near", "bucket", "from - to", "with other numberings"))
    for v in f.vars:
        for r, n in zip(v.ranges, v.nodes[len(v.nodes) - len(v.ranges):]):
            if n is None or not f.active[n]:
                continue
            other = [(c, x) for x, c in seen[n].items() if x != f.real[n]]
            if not verbose and not other:
                continue
            x = f.nodes[n]
            print("%-22s %-4s %6d %5d %6d %-11s %s" % (
                f.label[n], REG.get(f.real[n], "?"), x["cost"], x["deg"], v.bucket, "%d - %d" % r[1:],
                ", ".join("%s %d%%" % (REG.get(x, "?"), round(100 * c / runs)) for c, x in sorted(other, reverse=True)) or "always this"))
    if not verbose:
        print("(only ranges whose register depends on the numbering; -v lists all)")


def cost_of(m, nb, goal, state):
    regs = m.run(nb.keys(*state))[1]
    return sum(regs[i] != r for i, r in goal)


def search(job):
    """simulated annealing over the numbering, without compiling; one process"""
    folder, f, goal, seed, secs, extras = job
    tools = Tools.__new__(Tools)
    tools.dir = folder
    m, nb, rnd = Model(tools, f), Numbering(f), random.Random(seed)
    cost = lambda s: cost_of(m, nb, goal, s)
    end, best, found, tries = time.time() + secs, None, [], 0
    if not nb.groups:
        return cost(({}, 0)), [], 1
    while time.time() < end and len(found) < 25:
        extra = rnd.randrange(8) if extras and tries % 2 else 0
        s = ({g: rnd.randrange(32) for g in nb.groups}, extra)
        c, heat, tries = cost(s), 1.5, tries + 1
        for step in range(6000):
            if c == 0 or not step & 63 and time.time() > end:
                break
            shift = dict(s[0])
            if rnd.random() < 0.85:
                for _ in range(rnd.choice((1, 1, 2, 3))):
                    shift[rnd.choice(nb.groups)] = rnd.randrange(32)
            else:
                d = rnd.randrange(1, 32)
                shift = {g: (x + d) % 32 for g, x in shift.items()}
            t = (shift, extra)
            u = cost(t)
            if u <= c or rnd.random() < math.exp((c - u) / heat):
                s, c = t, u
            best = c if best is None else min(best, c)
            heat = max(0.15, heat * 0.9993)
        best = c if best is None else min(best, c)
        if c:
            continue
        # fewer padding lines: give neighbours the same shift where the result allows it
        for back in (False, True, False):
            gs = nb.groups[::-1] if back else nb.groups
            for a, b in zip([None] + gs, gs):
                t = (dict(s[0]), extra)
                t[0][b] = t[0][a] if a is not None else 0
                if cost(t) == 0:
                    s = t
        found.append(s)
    return best, found, tries


# ---- writing a numbering into the source ------------------------------------------

WORDS = r"(?:(?:static|const|volatile|register|unsigned|signed|struct|union)\s+)*"
DECL = re.compile(WORDS + r"[A-Za-z_]\w*\b(?:\s+(?:int|char|short|long|double|const|volatile)\b)*(?=[\s*]+(?:const\s+|volatile\s+)?[A-Za-z_]\w*\s*[,;=\[])")
NOT_A_TYPE = {"return", "goto", "else", "case", "extern", "typedef", "break", "continue", "do", "CTX"}


def blank(text):
    """the text with comments and literals blanked, same length"""
    return re.sub(r"/\*.*?\*/|//[^\n]*|\"(?:\\.|[^\"\\\n])*\"|'(?:\\.|[^'\\\n])*'",
                  lambda m: re.sub(r"[^\n]", " ", m[0]), text, flags=re.S)


def find_function(text, name):
    """(start of the definition with its // FUNCTION line, '{', matching '}')"""
    b = blank(text)
    m = re.search(r"^[^\n;{}#]*\b%s\s*\([^;{}]*\)\s*\{" % re.escape(name), b, re.M)
    if not m:
        fail("cannot find the definition of %s in the text" % name)
    depth, i = 0, m.end() - 1
    while True:
        depth += {"{": 1, "}": -1}.get(b[i], 0)
        if not depth:
            break
        i += 1
    start = m.start()
    while text[:start].rstrip(" ").endswith("\n") and re.search(r"(?:^|\n)//[^\n]*\n$", text[:start]):
        start = text.rfind("\n", 0, start - 1) + 1
    return start, m.end() - 1, i


def declarations(text, lo, hi):
    """[(start, end, type, [declarators])] of the local declarations between two places"""
    b, out = blank(text), []
    for m in re.finditer(r"(?<=[{};)])\s*", b[lo:hi]):
        p = lo + m.end()
        d = DECL.match(b, p, hi)
        if not d or d[0].split()[0] in NOT_A_TYPE:
            continue
        i, depth, cuts = d.end(), 0, [d.end()]
        while b[i] != ";" or depth:
            depth += {"(": 1, "[": 1, "{": 1, ")": -1, "]": -1, "}": -1}.get(b[i], 0)
            if b[i] == "," and not depth:
                cuts.append(i + 1)
            i += 1
        parts = [text[x:y - 1].strip() for x, y in zip(cuts, cuts[1:] + [i + 1])]
        out.append((p, i + 1, d[0].strip(), parts))
    return out


def declared(part):
    return re.match(r"[\s*]*(?:(?:const|volatile)\s+)*[\s*]*(\w+)", part)[1]


def pad(n, name, text, indent=""):
    while re.search(r"\b%s\b" % name, text):
        name += "_"
    if re.search(r'#include\s+"match\.h"', text):
        return "%sCTX(%d, %d, %s)\n" % (indent, n // 10, n % 10, name)
    return "%sextern int %s;\n" % (indent, ", ".join("%s_%d" % (name, i) for i in range(n)))


def realise(tools, text, folder, fname, nb, state, more={}):
    """edit the text so that every variable gets its bucket; returns the new text.
    more: {group: n} adds n times 32 declarations there, which leaves the buckets alone"""
    shift, extra = state
    want = {g: next((v.bucket - v.num) % 32 + v.num + shift[g] for v in nb.f.vars if v.num == g) % 32
            for g in nb.locals}
    order = [nb.name(g) for g in nb.locals]
    if extra:
        _, o, _ = find_function(text, fname)
        text = text[:o + 1] + "\n" + "".join("    int regs_unused_%d;\n" % i for i in range(extra)).rstrip("\n") + text[o + 1:]
        g = tools.trace(text, folder)[fname]
        g.ready()
        nb = Numbering(g)
        if [nb.name(x) for x in nb.locals] != order:
            raise ValueError("the additional locals changed the variables")
    now = {g: g % 32 for g in nb.locals}
    start, o, c = find_function(text, fname)
    decls = declarations(text, o, c)
    # used locals in the order of their numbers = the order of their declarations
    names = [declared(p) for d in decls for p in d[3]]
    at, spot = -1, []
    for i, n in enumerate(order):
        left = order[i:].count(n)
        hits = [k for k, x in enumerate(names) if x == n and k > at]
        if not hits or len(hits) < left:
            raise ValueError("cannot find the declaration of %s" % n)
        if len(hits) > left and names.count(n) != order.count(n):
            raise ValueError("%s is declared more than once and not always used" % n)
        at = hits[0]
        spot.append(at)
    head = shift.get(-1, 0) % 32 + 32 * more.get(-1, 0)
    before, total = {}, head
    for g0, g, k in zip(want, nb.locals, spot):
        p = (want[g0] - now[g] - total) % 32 + 32 * more.get(g0, 0)
        if p:
            before[k] = (p, order[spot.index(k)])
        total += p
    k = len(names)
    for a, b, typ, parts in reversed(decls):
        k -= len(parts)
        if not any(k + i in before for i in range(len(parts))):
            continue
        line = text.rfind("\n", 0, a) + 1
        ind = re.match(r"[ \t]*", text[line:])[0]
        new, run = "", []
        for i, p in enumerate(parts):
            if k + i in before:
                if run:
                    new += "%s%s %s;\n" % (ind, typ, ", ".join(run))
                n, v = before[k + i]
                new, run = new + pad(n, "r_" + v, text, ind), []
            run.append(p)
        new += "%s%s %s;" % (ind, typ, ", ".join(run))
        lead = text[line:a].strip()
        text = text[:line if not lead else a] + ("\n" if lead else "") + new + text[b:]
    if head:
        text = text[:start] + pad(head, "r_" + fname, text) + text[start:]
    return text


def compiled(tools, text, folder, name, nb, state, more={}):
    """(new text, Function) of a numbering, or None if it cannot be written"""
    try:
        t = realise(tools, text, folder, name, nb, state, more)
        g = tools.trace(t, folder)[name]
        return (t, g) if g.ready() else None
    except (ValueError, RuntimeError):
        return None


def result(f):
    return {l: f.real[i] for i, l in f.label.items() if not l.startswith("#")}


def graph_of(f):
    """what the last round looks like, whatever the numbering: equal means the same problem"""
    return tuple(sorted((l, f.nodes[i]["cost"], f.nodes[i]["deg"], f.active[i])
                        for i, l in f.label.items() if not l.startswith("#")))


def bases(tools, text, folder, f, goal, seed):
    """[(text, Function)] to start from, one for each graph met. The model computes the last
    round only. What the rounds before it put in memory or split depends on the numbering too,
    so some goals can be reached from one graph and not from another."""
    need = {l for l, r in goal.items() if r == MEM}
    nb, rnd = Numbering(f), random.Random(seed)
    tries = [({g: rnd.randrange(32) for g in nb.groups}, 0) for _ in range(48)]
    met = {graph_of(f): [(text, f), 1]}
    if nb.groups:
        with ThreadPoolExecutor(min(8, os.cpu_count() or 1)) as pool:
            for r in pool.map(lambda s: compiled(tools, text, folder, f.name.split("@")[0], nb, s), tries):
                if r:
                    met.setdefault(graph_of(r[1]), [r, 0])[1] += 1
    fit = [(c, b) for b, c in met.values() if {l for l, r in result(b[1]).items() if l in goal and r == MEM} == need]
    return [b for c, b in sorted(fit, key=lambda x: -x[0])]


def solve(tools, a):
    text, folder, f, m = pick(tools, a.file, a.function)
    now = result(f)

    def known(l):
        if l not in now:
            fail("no live range %s; see the show command" % l)
        return l
    goal = dict(now)
    for x in (x for w in a.want for x in w.split(",")):
        l, _, r = x.partition("=")
        if r not in NUM:
            fail("--want takes NAME=REGISTER, not %s" % x)
        goal[known(l)] = NUM[r]
    for w in a.swap:
        x, _, y = w.partition(",")
        goal[known(x)], goal[known(y)] = goal[y], goal[x]
    for l in (l for w in a.free for l in w.split(",")):
        goal.pop(known(l), None)
    for i, l in f.label.items():
        for j in f.near[i]:
            k = f.label.get(j)
            if i < j and k in goal and goal.get(l, MEM) == goal[k] != MEM:
                fail("%s and %s are alive at the same time and cannot both have %s" % (l, k, REG[goal[k]]))
    print("%s: %d live ranges, %d to change, %d locals to number" % (
        f.name, len(goal), sum(now[l] != r for l, r in goal.items()), len(Numbering(f).locals)))

    exe = match.Exe(a.exe) if a.exe else None
    start = bases(tools, text, folder, f, goal, a.seed)
    if not start:
        print("no numbering tried puts the same variables in memory as wanted")
        return False
    start = start[:a.turns]
    print("%d different graphs to start from" % len(start))

    lines = []

    def differences(code, va):
        """how many instructions differ from the original, jump targets aside"""
        norm = lambda l: l.split()[0] if l[0] == "j" else l
        if not lines:
            n = len(code) + 64
            lines.extend(map(norm, match.disasm(exe.rd(va, n), va)))
        ours = [norm(l) for l in match.disasm(code, va)]
        ops = difflib.SequenceMatcher(None, lines[:len(ours) + 8], ours, autojunk=False).get_opcodes()
        if ops and ops[-1][0] == "delete":
            ops.pop()                               # what follows the function in the original
        return sum(max(o[2] - o[1], o[4] - o[3]) for o in ops if o[0] != "equal")

    def test(job):
        """compile one numbering: (complaint, instructions that differ, text, functions equal to the original)"""
        base, nb, s, more = job
        r = compiled(tools, base, folder, a.function, nb, s, more)
        if not r:
            return "cannot be written into the source", None, None, []
        got = result(r[1])
        off = [l for l, x in goal.items() if got.get(l) != x]
        if off:
            return "%d live ranges came out otherwise" % len(off), None, None, []
        if not exe:
            return "registers as wanted", 0, r[0], []
        codes = {}
        with tempfile.TemporaryDirectory() as td:
            p = os.path.join(td, os.path.basename(a.file))
            open(p, "w", encoding="utf-8", newline="\n").write(r[0])
            ok = match.run([p], tools.vc, exe, a.flags, quiet=True, include=folder, codes=codes)[0]
        if a.function in ok:
            return "registers as wanted, equal to the original", 0, r[0], ok
        n = max(1, differences(*codes[a.function])) if a.function in codes else 1 << 30
        return "registers as wanted, other differences left", n, r[0], ok

    best, pool, rnd = None, ThreadPoolExecutor(min(8, os.cpu_count() or 1)), random.Random(a.seed)
    done = lambda: best and (not exe or a.function in best[2])
    for turn, (base, g) in enumerate(start):
        ids = {l: i for i, l in g.label.items()}
        want = sorted((ids[l], r) for l, r in goal.items() if l in ids and g.active[ids[l]])
        jobs = [(tools.dir, g, want, (a.seed + turn) * 1000 + i, a.seconds / len(start), not a.no_extra)
                for i in range(a.jobs)]
        with multiprocessing.Pool(a.jobs) as procs:
            res = procs.map(search, jobs)
        found = sorted((s for r in res for s in r[1]), key=lambda s: (s[1], len(set(s[0].values()))))
        print("graph %d: %d searches, %d numberings found%s" % (turn + 1, sum(r[2] for r in res), len(found),
              "" if found else ", closest: %d live ranges wrong" % min(r[0] for r in res)))
        nb, said, good = Numbering(g), collections.Counter(), []
        if not turn and all(g.real[i] == r for i, r in want):
            found.insert(0, ({x: 0 for x in nb.groups}, 0))         # as it stands

        def look(jobs):
            nonlocal best
            for job, (note, n, t, ok) in zip(jobs, pool.map(test, jobs)):
                said[note] += 1
                if t:
                    good.append((n, job))
                    if best is None or (a.function not in ok, n) < (a.function not in best[2], best[0]):
                        best = n, t, ok
        found = found[:64]
        for i in range(0, len(found), 8):
            look([(base, nb, s, {}) for s in found[i:i + 8]])
            if done():
                break
        # The registers depend on the numbers modulo 32, the order of two operands on higher
        # bits as well: go on with multiples of 32, from the numberings with the fewest differences.
        end = time.time() + a.finish
        while good and not done() and time.time() < end:
            good.sort(key=lambda x: x[0])
            del good[12:]
            jobs = []
            for _ in range(8):
                _, (_, _, s, more) = good[int(len(good) * rnd.random() ** 2)]
                more = dict(more)
                for _ in range(rnd.choice((1, 1, 2))):
                    more[rnd.choice(nb.groups)] = rnd.randrange(4)
                jobs.append((base, nb, s, more))
            look(jobs)
        for note, c in said.most_common():
            print("  compiled: %d x %s" % (c, note))
        if good and exe and not done():
            print("  closest: %d instructions differ" % min(x[0] for x in good))
        if done():
            break
    if best is None:
        print("No numbering gives these registers. If this stays so with more --seconds, the source is\n"
              "probably not right yet: a variable or a temporary too many or too few.")
        return False
    _, t, ok = best
    if exe:
        had = match.run([a.file], tools.vc, exe, a.flags, quiet=True, include=folder)[0]
        lost = [n for n in had if n not in ok]
        if lost:
            print("no longer equal, because later numbers moved: " + ", ".join(lost))
    out = a.output or "%s.solved.c" % a.function
    open(out, "w", encoding="utf-8", newline="\n").write(t)
    print("written: " + out)
    return bool(done())


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    common = argparse.ArgumentParser(add_help=False)
    common.add_argument("--vc", default=os.environ.get("MSVC420"))
    common.add_argument("--flags")
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("check", parents=[common])
    p.add_argument("files", nargs="*")
    for n in ("show", "solve"):
        p = sub.add_parser(n, parents=[common])
        p.add_argument("file")
        p.add_argument("function")
    sub.choices["show"].add_argument("-v", "--verbose", action="store_true", help="list every live range")
    p.add_argument("--want", action="append", default=[], metavar="NAME=REG", help="this live range in this register")
    p.add_argument("--swap", action="append", default=[], metavar="A,B", help="exchange the registers of two live ranges")
    p.add_argument("--free", action="append", default=[], metavar="NAME", help="any register will do")
    p.add_argument("--exe", default=os.environ.get("LVNS3_EXE"))
    p.add_argument("--seconds", type=float, default=40, help="for the search, all turns together")
    p.add_argument("--turns", type=int, default=3, help="how many graphs to try")
    p.add_argument("--finish", type=float, default=20, help="seconds per graph for the order of operands")
    p.add_argument("--jobs", type=int, default=min(4, os.cpu_count() or 1))
    p.add_argument("--seed", type=int, default=1)
    p.add_argument("--no-extra", action="store_true", help="never add unused locals to move the temporaries")
    p.add_argument("-o", "--output", help="default: FUNCTION.solved.c")
    a = ap.parse_args()
    if not a.vc:
        ap.error("need --vc (or MSVC420)")
    tools = Tools(a.vc, a.flags)
    if a.cmd == "check":
        return check(tools, a.files or sorted(glob.glob(os.path.join(match.ROOT, "match", "*.c"))))
    if a.cmd == "show":
        show(tools, a.file, a.function, a.verbose)
        return True
    if not (a.want or a.swap or a.exe):
        ap.error("solve needs --want, --swap or, to look for the order of operands only, --exe")
    return solve(tools, a)


if __name__ == "__main__":
    sys.exit(not main())

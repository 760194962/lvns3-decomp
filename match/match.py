#!/usr/bin/env python3
"""Compile match/*.c with Visual C++ 4.2 and compare each function with LVNS3.EXE.

  py match/match.py --vc <MSVC420 dir> --exe <LVNS3.EXE> [--flags "/O2 /G5"] [-d NAME] [files...]

A function is marked in the source with a line  // FUNCTION 0x403A70
right above it. Files in src/auto need no mark; match/auto.txt lists the ones that
match as they are. A match means every byte is equal, and every relocated field
(calls, globals, jump tables) points at the same address as in the original.
A line  // FLAGS /O2 /Gy /Op  in a file replaces the default options for that file.
Names resolve through symbols/*.csv, src/auto file names and // SYMBOL lines.
"""
import argparse, csv, functools, glob, os, re, struct, subprocess, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DEFAULT_FLAGS = "/O2 /Gy"


ORDINALS = {17: "InitCommonControls"}     # COMCTL32 import without a name


class Exe:
    def __init__(self, path):
        self.b = b = open(path, "rb").read()
        p = struct.unpack_from("<I", b, 0x3C)[0]
        self.base = struct.unpack_from("<I", b, p + 52)[0]
        n = struct.unpack_from("<H", b, p + 6)[0]
        o = p + 24 + struct.unpack_from("<H", b, p + 20)[0]
        self.secs = [struct.unpack_from("<4I", b, o + 40 * i + 8) for i in range(n)]
        self.imports = {}
        rva = struct.unpack_from("<I", b, p + 24 + 104)[0]
        while True:
            ilt, _, _, name, iat = struct.unpack("<5I", self.rd(self.base + rva, 20))
            if not name:
                break
            i = 0
            while True:
                t = struct.unpack("<I", self.rd(self.base + (ilt or iat) + 4 * i, 4))[0]
                if not t:
                    break
                if t >> 31:
                    s = ORDINALS.get(t & 0xFFFF)
                else:
                    s = self.rd(self.base + t + 2, 64).split(b"\0")[0].decode()
                self.imports[s] = self.base + iat + 4 * i
                i += 1
            rva += 20

    def rd(self, va, n):
        for vs, rva, rs, ro in self.secs:
            if rva <= va - self.base < rva + max(vs, rs):
                o = va - self.base - rva
                return self.b[ro + o : ro + min(o + n, rs)].ljust(n, b"\0")
        raise ValueError("no section for %#x" % va)

    def va(self, off):
        for vs, rva, rs, ro in self.secs:
            if ro <= off < ro + rs:
                return self.base + rva + off - ro


@functools.lru_cache(None)
def load_symbols():
    s = {}
    for f in glob.glob(os.path.join(ROOT, "symbols", "*.csv")):
        for row in csv.reader(open(f, encoding="utf-8-sig")):
            a = [c for c in row if re.fullmatch(r"0x[0-9A-Fa-f]{6}", c.strip())]
            n = [c for c in row if re.fullmatch(r"[A-Za-z_]\w*", c.strip())]
            if a and n:
                s.setdefault(n[0].strip(), int(a[0], 16))
    for f in glob.glob(os.path.join(ROOT, "src", "auto", "*.c")):
        m = re.match(r"([0-9A-F]{6})_(\w+)\.c", os.path.basename(f))
        if m:
            s[m[2]] = int(m[1], 16)
    return s


def parse_obj(b):
    _, nsec, _, symoff, nsym, opt, _ = struct.unpack_from("<HHIIIHH", b, 0)
    strtab = symoff + 18 * nsym
    syms, i = {}, 0
    while i < nsym:
        o = symoff + 18 * i
        raw = b[o : o + 8]
        if raw[:4] == b"\0\0\0\0":
            q = strtab + struct.unpack_from("<I", raw, 4)[0]
            name = b[q : b.index(b"\0", q)].decode("latin1")
        else:
            name = raw.rstrip(b"\0").decode("latin1")
        val, sec, typ, cls, aux = struct.unpack_from("<IhHBB", b, o + 8)
        syms[i] = (name, val, sec, typ, cls)
        i += 1 + aux
    secs = []
    for k in range(nsec):
        o = 20 + opt + 40 * k
        size, ptr, prel = struct.unpack_from("<III", b, o + 16)
        nrel = struct.unpack_from("<H", b, o + 32)[0]
        rel = [struct.unpack_from("<IIH", b, prel + 10 * r) for r in range(nrel)]
        flags = struct.unpack_from("<I", b, o + 36)[0]
        secs.append((b[ptr : ptr + size], rel, flags))
    return syms, secs


def demangle(n):
    m = re.fullmatch(r"__imp__(\w+)@\d+", n)
    if m:
        return "imp", m[1]
    return "sym", re.sub(r"@\d+$", "", n[1:] if n.startswith("_") else n)


def disasm(code, va):
    f = tempfile.NamedTemporaryFile(delete=False, suffix=".bin")
    f.write(code)
    f.close()
    t = subprocess.run(["objdump", "-D", "-b", "binary", "-m", "i386", "-M", "intel",
                        "--no-show-raw-insn", "--adjust-vma=%#x" % va, f.name],
                       capture_output=True, text=True).stdout
    os.unlink(f.name)
    return [re.sub(r"\s+", " ", l.split(":", 1)[1]).strip()
            for l in t.splitlines() if re.match(r"\s+[0-9a-f]+:", l)]


def run(files, vc, exe, flags, diff=None, quiet=False, include=None, codes=None):
    symbols = dict(load_symbols())
    env = dict(os.environ, INCLUDE=os.path.join(vc, "include"), LIB=os.path.join(vc, "lib"),
               PATH=os.path.join(vc, "bin") + os.pathsep + os.environ["PATH"])
    good, total, okbytes = [], 0, 0
    for path in files:
        text = open(path, encoding="utf-8").read()
        own = re.search(r"^// FLAGS (.+)$", text, re.M)
        own = own and own[1]
        for a, n in re.findall(r"// SYMBOL (0x[0-9A-F]+) (\w+)", text):
            symbols[n] = int(a, 16)
        want = [(int(a, 16), n) for a, n in
                re.findall(r"// FUNCTION (0x[0-9A-F]+)[^\n]*\n[^\n(]*?(\w+)\(", text)]
        m = re.match(r"([0-9A-F]{6})_(\w+)\.c$", os.path.basename(path))
        if m:
            want = [(int(m[1], 16), m[2])]
        for a, n in want:
            symbols[n] = a
        with tempfile.TemporaryDirectory() as td:
            obj = os.path.join(td, "o.obj")
            r = subprocess.run([os.path.join(vc, "bin", "CL.EXE"), "/nologo", "/c", "/W3" if not quiet else "/w",
                                *(flags or own or DEFAULT_FLAGS).split(), "/Fo" + obj,
                                *(["/I" + os.path.abspath(include)] if include else []), os.path.abspath(path)],
                               cwd=td, env=env, capture_output=True, text=True, errors="replace")
            if r.returncode:
                print(r.stdout + r.stderr)
                continue
            if not quiet and "warning" in r.stdout and "src" + os.sep + "auto" not in path:
                print(r.stdout)
            syms, secs = parse_obj(open(obj, "rb").read())
        for va, name in want:
            total += 1
            hit = [s for s in syms.values() if s[2] > 0 and s[3] == 0x20 and demangle(s[0])[1] == name]
            if not hit:
                print("  ?     %-24s not in the object" % name)
                continue
            _, off, sec, _, _ = hit[0]
            data, rels, _ = secs[sec - 1]
            ends = [s[1] for s in syms.values() if s[2] == sec and s[3] == 0x20 and s[1] > off]
            code = bytearray(data[off : min(ends + [len(data)])])
            notes = []
            for rva, si, typ in rels:
                k = rva - off
                if not 0 <= k < len(code):
                    continue
                sn, sval, ssec, styp, _ = syms[si]
                kind, nm = demangle(sn)
                add = struct.unpack_from("<i", code, k)[0]
                if ssec == sec:
                    tgt = va + sval - off
                elif ssec > 0 and styp != 0x20 and nm not in symbols:
                    # literal or static data: compare its contents instead of a name
                    tgt = struct.unpack("<i", exe.rd(va + k, 4))[0] - add
                    d = secs[ssec - 1][0]
                    end = min([s[1] for s in syms.values() if s[2] == ssec and s[1] > sval] + [len(d)])
                    lit = d[sval:end]
                    try:
                        same = exe.rd(tgt, len(lit)) == lit
                    except ValueError:
                        same = False
                    if not same and len(lit) > 4 and exe.b.count(lit) == 1:
                        tgt, same = exe.va(exe.b.index(lit)), True
                    if not same:
                        notes.append("data differs: %r" % lit[:24])
                elif kind == "imp":
                    tgt = exe.imports.get(nm)
                else:
                    tgt = symbols.get(nm)
                    m = re.fullmatch(r"g_([0-9a-f]{6})", nm)
                    if tgt is None and m:
                        tgt = int(m[1], 16)
                    if tgt is None and nm in exe.imports:
                        tgt = None
                if tgt is None:
                    notes.append("unknown symbol " + nm)
                    continue
                v = tgt + add - (va + k + 4 if typ == 0x14 else 0)
                struct.pack_into("<I", code, k, v & 0xFFFFFFFF)
            while code and code[-1] in (0x90, 0xCC):
                code.pop()
            orig = exe.rd(va, len(code))
            tail = exe.rd(va + len(code), 1)[0]
            aligned = (va + len(code)) % 16 == 0
            if codes is not None:
                codes[name] = bytes(code), va
            ok = bytes(code) == orig and not notes and (aligned or tail in (0x90, 0xCC))
            if ok:
                good.append(name)
                okbytes += len(code)
            if not quiet:
                same = sum(x == y for x, y in zip(code, orig))
                print("  %-5s %#x %-24s %4d bytes%s" % ("OK" if ok else "diff", va, name, len(code),
                      "" if ok else "  %d%% same %s" % (100 * same // max(1, len(code)), "; ".join(sorted(set(notes))))))
            if diff in (name, "all") and not ok:
                import difflib
                n = len(code)
                while exe.rd(va + n, 1)[0] not in (0xCC,) and n < 6000 and (va + n) % 16:
                    n += 1
                for l in difflib.unified_diff(disasm(exe.rd(va, n), va), disasm(bytes(code), va),
                                              "original", "ours", lineterm="", n=2):
                    print("     ", l)
    return good, total, okbytes


if __name__ == "__main__":
    ap = argparse.ArgumentParser()
    ap.add_argument("--vc", default=os.environ.get("MSVC420"))
    ap.add_argument("--exe", default=os.environ.get("LVNS3_EXE"))
    ap.add_argument("--flags")
    ap.add_argument("-d", "--diff", help="show the difference for this function, or all")
    ap.add_argument("files", nargs="*")
    a = ap.parse_args()
    if not a.vc or not a.exe:
        ap.error("need --vc and --exe (or MSVC420 / LVNS3_EXE)")
    files = a.files or sorted(glob.glob(os.path.join(ROOT, "match", "*.c")))
    if not a.files:
        for n in open(os.path.join(ROOT, "match", "auto.txt")).read().split():
            files.append(os.path.join(ROOT, "src", "auto", n + ".c"))
    g, t, n = run(files, a.vc, Exe(a.exe), a.flags, a.diff)
    print("%d of %d functions match, %d bytes" % (len(g), t, n))
    sys.exit(len(g) != t)

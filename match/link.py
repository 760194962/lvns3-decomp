#!/usr/bin/env python3
"""Link a complete executable from match/ and compare it with the original.

  py match/link.py --vc <MSVC420 dir> --exe <LVNS3.EXE> [--out FILE] [--work DIR]

--exe is the program from the disc (LVNS3.EX there, LVNS3.EXE once installed, without
any no-CD patch). The code comes from match/ and src/auto; the tables, texts, icons,
menus and dialogs are not in this repository and are copied out of that file, and the
C library, the import libraries and the linker are those of Visual C++ 4.2.
README.md explains the steps that are not obvious. The result is written to
build/match/lvns3.exe. Do not publish it: it is the game's program.
"""
import argparse, glob, hashlib, os, re, shutil, struct, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
import match as M

SHA1 = "d0af21cf"                          # start of the SHA-1 of the disc's LVNS3.EX
TEXT = 0x401000, 0x4219A0                  # the game's code; the C library follows
DATA = 0x425020, 0x42E55C                  # its initialised data
BSS = 0x42F398, 0x42F430                   # its static variables without a value
COMMON = 0x42F540, 0x43FDB0                # its global variables without a value
RSRC, RELOC, RELOC_SIZE = 0x441000, 0x442000, 0x34D0
LIBS = ("kernel32 user32 gdi32 winspool comdlg32 advapi32 shell32 ole32 oleaut32 uuid "
        "winmm comctl32 libc").split()
# Imports of code that the original's linker threw away, with the import they follow.
# How many there were and where shows in the import table; which ones does not, so the
# names are arbitrary.
DROPPED = {"GetTickCount": ["__imp__lstrlenA@4"],
           "EnumDisplaySettingsA": ["__imp__GetCursorPos@4", "__imp__GetClientRect@8"]}
DROPPED_RELOCS = 100                       # still counted in the size of .reloc


def run(cmd, cwd, vc):
    env = dict(os.environ, INCLUDE=os.path.join(vc, "include"), LIB=os.path.join(vc, "lib"),
               PATH=os.path.join(vc, "bin") + os.pathsep + os.environ["PATH"])
    r = subprocess.run(cmd, cwd=cwd, env=env, capture_output=True, text=True, errors="replace")
    if r.returncode:
        raise SystemExit("%s failed (%d)\n%s%s" % (os.path.basename(cmd[0]), r.returncode, r.stdout, r.stderr))


# ---- the functions -------------------------------------------------------

def compile_all(vc, exe):
    """{address: (name, code, [(offset, type, target or None, import or library name, addend)])}"""
    files = sorted(glob.glob(os.path.join(HERE, "*.c")))
    files.remove(os.path.join(HERE, "qsort.c"))
    text = {f: open(f, encoding="utf-8").read() for f in files}
    have = {int(x, 16) for t in text.values() for x in re.findall(r"// FUNCTION (0x[0-9A-Fa-f]+)", t)}
    for n in open(os.path.join(HERE, "auto.txt")).read().split():
        if int(n[:6], 16) not in have:
            f = os.path.join(ROOT, "src", "auto", n + ".c")
            files.append(f)
            text[f] = open(f, encoding="utf-8").read()

    def comp(path):
        own = re.search(r"^// FLAGS (.+)$", text[path], re.M)
        with tempfile.TemporaryDirectory() as td:
            obj = os.path.join(td, "o.obj")
            run([os.path.join(vc, "bin", "CL.EXE"), "/nologo", "/c", "/w",
                 *(own[1] if own else M.DEFAULT_FLAGS).split(), "/Fo" + obj, path], td, vc)
            return M.parse_obj(open(obj, "rb").read())

    with ThreadPoolExecutor(6) as ex:
        objs = list(ex.map(comp, files))
    base, out = M.load_symbols(), {}
    for path, (syms, secs) in zip(files, objs):
        names = dict(base)
        for a, n in re.findall(r"// SYMBOL (0x[0-9A-F]+) (\w+)", text[path]):
            names[n] = int(a, 16)
        want = [(int(a, 16), n) for a, n in
                re.findall(r"// FUNCTION (0x[0-9A-F]+)[^\n]*\n[^\n(]*?(\w+)\(", text[path])]
        m = re.match(r"([0-9A-F]{6})_(\w+)\.c$", os.path.basename(path))
        if m:
            want = [(int(m[1], 16), m[2])]
        names.update((n, a) for a, n in want)
        for va, name in want:
            out[va] = name, *function(exe, syms, secs, names, va, name)
    return out


def function(exe, syms, secs, names, va, name):
    _, off, sec, _, _ = next(s for s in syms.values()
                             if s[2] > 0 and s[3] == 0x20 and M.demangle(s[0])[1] == name)
    data, rels, _ = secs[sec - 1]
    ends = [s[1] for s in syms.values() if s[2] == sec and s[3] == 0x20 and s[1] > off]
    code = bytearray(data[off:min(ends + [len(data)])])
    while code and code[-1] in (0x90, 0xCC):
        code.pop()
    out = []
    for pos, si, typ in rels:
        k = pos - off
        if not 0 <= k < len(code):
            continue
        sn, sval, ssec, styp, _ = syms[si]
        kind, nm = M.demangle(sn)
        add = struct.unpack_from("<i", code, k)[0]
        to = ext = None
        if ssec == sec:                                 # a jump table or its cases
            to = va + sval - off
        elif ssec > 0 and styp != 0x20 and nm not in names:     # a text or a constant
            to = struct.unpack("<i", exe.rd(va + k, 4))[0] - add
            d = secs[ssec - 1][0]
            lit = d[sval:min([s[1] for s in syms.values() if s[2] == ssec and s[1] > sval] + [len(d)])]
            if exe.rd(to, len(lit)) != lit:
                raise SystemExit("%s: a constant differs at %#x" % (name, va + k))
        elif kind == "imp":
            ext = sn
        else:
            to = names.get(nm)
            if to is None and re.fullmatch(r"g_[0-9a-f]{6}", nm):
                to = int(nm[2:], 16)
            if to is None:
                raise SystemExit("%s: unknown name %s" % (name, nm))
            if typ == 0x14 and to >= TEXT[1]:           # the C library or an import
                to, ext = None, sn
        out.append((k, typ, to, ext, add))
    return bytes(code), out


# ---- the object file and the resources -----------------------------------

class Obj:
    def __init__(self):
        self.symbols, self.index, self.sections, self.count = [], {}, [], 0

    def sym(self, name, val=0, sec=0, typ=0, cls=2, aux=b""):
        if name not in self.index:
            self.index[name] = self.count
            self.count += 1 + len(aux) // 18
            self.symbols.append((name, val, sec, typ, cls, aux))
        return self.index[name]

    def write(self, path):
        start, body, heads, strs, syms = 20 + 40 * len(self.sections), b"", b"", b"", b""
        for name, data, size, rels, flags in self.sections:
            pd = start + len(body) if data else 0
            body += data or b""
            pr = start + len(body) if rels else 0
            body += b"".join(struct.pack("<IIH", *r) for r in rels)
            heads += struct.pack("<8s6I2HI", name, 0, 0, size, pd, pr, 0, len(rels), 0, flags)
        for name, val, sec, typ, cls, aux in self.symbols:
            b = name.encode()
            if len(b) > 8:
                strs, b = strs + b + b"\0", struct.pack("<II", 0, 4 + len(strs))
            syms += b.ljust(8, b"\0") + struct.pack("<IhHBB", val, sec, typ, cls, len(aux) // 18) + aux
        with open(path, "wb") as f:
            f.write(struct.pack("<HHIIIHH", 0x14C, len(self.sections), 0, start + len(body), self.count, 0, 0)
                    + heads + body + syms + struct.pack("<I", 4 + len(strs)) + strs)


def place(a):
    for sec, (lo, hi) in enumerate((TEXT, DATA, BSS, COMMON)):
        if lo <= a < hi:
            return sec, a - lo
    raise SystemExit("%#x is in none of the game's areas" % a)


def game_obj(exe, funcs, path):
    o = Obj()
    for i, n in enumerate((".text", ".data", ".bss")):
        o.sym(n, 0, i + 1, 0, 3)
    o.sym("_game_common", COMMON[1] - COMMON[0])        # the symbols 0..3 are place()'s areas
    o.sym(".drop", 0, 4, 0, 3, struct.pack("<IHHIHB3x", 4 * DROPPED_RELOCS, DROPPED_RELOCS, 0, 0, 0, 1))
    # the linker takes the imports in the order of the symbols
    ext = {re.sub(r"^(__imp_)?_|@\d+$", "", r[3]): r[3] for f in funcs.values() for r in f[2] if r[3]}
    drop = []
    for dll, name, _ in name_order(exe):
        if name in ext:
            o.sym(ext[name])
        for n in DROPPED.get(name, ()):
            drop.append(o.sym(n))

    text, trel = bytearray(b"\xCC" * (TEXT[1] - TEXT[0])), []
    for va, (name, code, rels) in sorted(funcs.items()):
        code, at = bytearray(code), va - TEXT[0]
        for k, typ, to, imp, add in rels:
            if imp:
                sec, v = o.sym(imp), add
            else:
                sec, v = place(to)
                v += add
                if typ == 0x14:                         # a call inside the game
                    struct.pack_into("<i", code, k, to + add - (va + k + 4))
                    continue
            struct.pack_into("<i", code, k, v)
            trel.append((at + k, sec, typ))
        text[at:at + len(code)] = code

    data, drel, a = bytearray(exe.rd(DATA[0], DATA[1] - DATA[0])), [], RELOC
    while a < RELOC + RELOC_SIZE:
        page, size = struct.unpack("<II", exe.rd(a, 8))
        for (w,) in struct.iter_unpack("<H", exe.rd(a + 8, size - 8)):
            at = exe.base + page + (w & 0xFFF)
            if w >> 12 and DATA[0] <= at < DATA[1]:
                sec, v = place(struct.unpack("<I", exe.rd(at, 4))[0])
                struct.pack_into("<I", data, at - DATA[0], v)
                drel.append((at - DATA[0], sec, 6))
        a += size

    o.sym("_WinMain@16", next(v for v, f in funcs.items() if f[0] == "WinMain") - TEXT[0], 1, 0x20)
    o.sym("_unused", 0, 4, 0x20)
    drop += [1] * (DROPPED_RELOCS - len(drop))
    o.sections = [(b".text", bytes(text), len(text), trel, 0x60500020),
                  (b".data", bytes(data), len(data), drel, 0xC0300040),
                  (b".bss", None, BSS[1] - BSS[0], [], 0xC0300080),
                  (b".text", bytes(4 * DROPPED_RELOCS), 4 * DROPPED_RELOCS,
                   [(4 * i, s, 6) for i, s in enumerate(drop)], 0x60501020)]
    o.write(path)


def resources(exe, path):
    out, items = struct.pack("<IIHHHH", 0, 32, 0xFFFF, 0, 0xFFFF, 0) + bytes(16), []

    def ident(v):
        if v >> 31:
            p = RSRC + (v & 0x7FFFFFFF)
            return exe.rd(p + 2, 2 * struct.unpack("<H", exe.rd(p, 2))[0]) + b"\0\0"
        return struct.pack("<HH", 0xFFFF, v)

    def walk(off, ids):
        for i in range(sum(struct.unpack("<HH", exe.rd(RSRC + off + 12, 4)))):
            n, d = struct.unpack("<II", exe.rd(RSRC + off + 16 + 8 * i, 8))
            if d >> 31:
                walk(d & 0x7FFFFFFF, ids + [n])
            else:
                items.append((struct.unpack("<II", exe.rd(RSRC + d, 8)), ids + [n]))

    walk(0, [])
    for (rva, size), (typ, name, lang) in sorted(items):
        h = ident(typ) + ident(name)
        h += bytes(-len(h) % 4) + struct.pack("<IHHII", 0, 0x1010 if typ in (1, 3) else 0x1030, lang, 0, 0)
        out += struct.pack("<II", size, 8 + len(h)) + h + exe.rd(exe.base + rva, size) + bytes(-size % 4)
    open(path, "wb").write(out)


# ---- the import libraries ------------------------------------------------

def name_order(exe):
    """[(dll, function, hint)] in the order in which the linker met them: the name strings,
    unlike the import table, are not sorted. An import by number is put at the DLL's name."""
    pe = struct.unpack_from("<I", exe.b, 60)[0]
    a, out = exe.base + struct.unpack_from("<I", exe.b, pe + 128)[0], []
    text = lambda va: exe.rd(va, 64).split(b"\0")[0].decode()
    while True:
        ilt, _, _, dll, _ = struct.unpack("<5I", exe.rd(a, 20))
        if not dll:
            return [x[1:] for x in sorted(out)]
        a, name = a + 20, text(exe.base + dll)
        while True:
            t = struct.unpack("<I", exe.rd(exe.base + ilt, 4))[0]
            ilt += 4
            if not t:
                break
            if t >> 31:
                out.append((dll, name, M.ORDINALS[t & 0xFFFF], None))
            else:
                p = exe.base + t
                out.append((t, name, text(p + 2), struct.unpack("<H", exe.rd(p, 2))[0]))


def members(lib):
    p, out = 8, []
    while p < len(lib):
        size = int(lib[p + 48:p + 58])
        out.append((lib[p:p + 16], bytearray(lib[p + 60:p + 60 + size])))
        p += 60 + size + (size & 1)
    return out


def clone(d, old, new, hint):
    """a copy of an import's object file for another function with as many arguments"""
    ns, stamp, pt, n, opt, flags = struct.unpack_from("<HIIIHH", d, 2)
    st = pt + 18 * n
    old_strs, secs = d[st:], []
    for k in range(ns):
        h = bytearray(d[20 + 40 * k:60 + 40 * k])
        size, pd, pr, _, nr = struct.unpack_from("<IIIIH", h, 16)
        body, tail = d[pd:pd + size], bytes([len(old)]) + old + b"\2\0\6\0"
        if h[:8] == b".idata$6":
            body = struct.pack("<H", hint) + new + b"\0"
            body += bytes(len(body) & 1)
        elif body.endswith(tail):                       # its debug information
            body = body[:-len(tail)] + bytes([len(new)]) + new + b"\2\0\6\0"
            body = struct.pack("<H", len(body) - 6) + body[2:]
        secs.append((h, body, d[pr:pr + 10 * nr]))
    start, bodies, heads, syms, strs, k = 20 + 40 * ns, b"", b"", b"", b"", 0
    for h, body, rel in secs:
        struct.pack_into("<II", h, 16, len(body), start + len(bodies))
        bodies += body
        struct.pack_into("<I", h, 24, start + len(bodies) if rel else 0)
        bodies += rel
        heads += h
    while k < n:
        e = d[pt + 18 * k:pt + 18 * k + 18]
        nm = (old_strs[struct.unpack_from("<I", e, 4)[0]:].split(b"\0")[0] if e[:4] == bytes(4)
              else e[:8].rstrip(b"\0")).replace(old, new)
        if len(nm) > 8:
            strs, nm = strs + nm + b"\0", struct.pack("<II", 0, 4 + len(strs))
        syms += nm.ljust(8, b"\0") + e[8:]
        for i in range(e[17]):
            aux = bytearray(d[pt + 18 * (k + 1 + i):pt + 18 * (k + 2 + i)])
            struct.pack_into("<I", aux, 0, len(secs[struct.unpack_from("<h", e, 12)[0] - 1][1]))
            syms += aux
        k += 1 + e[17]
    return (d[:2] + struct.pack("<HIIIHH", ns, stamp, start + len(bodies), n, opt, flags)
            + heads + bodies + syms + struct.pack("<I", 4 + len(strs)) + strs)


def libraries(exe, vc, work):
    """The original was built with the Japanese Visual C++. Its import libraries know one more
    function of USER32 and give other hints (guesses where a DLL has the function)."""
    hints = {}
    for dll, name, hint in name_order(exe):
        hints.setdefault(dll.upper(), {})[name.encode()] = hint
    for dll, h in hints.items():
        name = dll[:-4] + ".LIB"
        lib = open(os.path.join(vc, "lib", name), "rb").read()
        path = os.path.join(work, name)
        if dll == "USER32.DLL":
            new, like = b"WINNLSEnableIME", b"ShowWindow"
            d = next(m for n, m in members(lib) if b"__imp__" + like + b"@8" in m and m[:2] == b"\x4C\x01")
            open(os.path.join(work, "ime.obj"), "wb").write(clone(d, like, new, h[new]))
            run([os.path.join(vc, "bin", "LIB.EXE"), "/nologo", "/out:" + path,
                 os.path.join(vc, "lib", name), "ime.obj"], work, vc)
            lib = open(path, "rb").read()
            # LINK sorts by the name of the member as well: it has to be the DLL's
            assert lib.count(b"ime.obj/".ljust(16)) == 1
            lib = lib.replace(b"ime.obj/".ljust(16), b"USER32.dll/".ljust(16))
        lib = bytearray(lib)
        p = 8
        while p < len(lib):
            size, d = int(lib[p + 48:p + 58]), p + 60
            if lib[d:d + 2] == b"\x4C\x01":
                for k in range(struct.unpack_from("<H", lib, d + 2)[0]):
                    s = d + 20 + 40 * k
                    if lib[s:s + 8] == b".idata$6":
                        n, at = struct.unpack_from("<II", lib, s + 16)
                        hint = h.get(bytes(lib[d + at + 2:d + at + n]).rstrip(b"\0"))
                        if hint is not None:
                            struct.pack_into("<H", lib, d + at, hint)
            p = d + size + (size & 1)
        open(path, "wb").write(lib)


# ---- the linker with the sort of its time --------------------------------

def pe_info(path):
    """(names imported from MSVCRT40.dll, {exported name: forwarded to})"""
    b = open(path, "rb").read()
    pe = struct.unpack_from("<I", b, 60)[0]
    first = pe + 24 + struct.unpack_from("<H", b, pe + 20)[0]
    secs = [struct.unpack_from("<4I", b, first + 40 * i + 8) for i in range(struct.unpack_from("<H", b, pe + 6)[0])]
    at = lambda r: next(r - v + p for s, v, z, p in secs if v <= r < v + max(s, z))
    text = lambda r: b[at(r):b.index(b"\0", at(r))].decode()
    er, es, ir = struct.unpack_from("<III", b, pe + 120)
    imports, exports = set(), {}
    p = at(ir) if ir else None
    while p:
        ilt, _, _, dll, iat = struct.unpack_from("<5I", b, p)
        if not dll:
            break
        if text(dll).upper() == "MSVCRT40.DLL":
            q = at(ilt or iat)
            while struct.unpack_from("<I", b, q)[0]:
                imports.add(text(struct.unpack_from("<I", b, q)[0] + 2))
                q += 4
        p += 20
    if er:
        e = struct.unpack_from("<IIHHIIIIIII", b, at(er))
        for i in range(e[7]):
            k = struct.unpack_from("<H", b, at(e[10]) + 2 * i)[0]
            f = struct.unpack_from("<I", b, at(e[8]) + 4 * k)[0]
            exports[text(struct.unpack_from("<I", b, at(e[9]) + 4 * i)[0])] = text(f) if er <= f < er + es else None
    return imports, exports


def runtime_dll(path, names, forward, code, entry):
    """a MSVCRT40.dll that passes everything on to the one of Windows, except qsort"""
    names, base = sorted(names), 0x1000
    code = code + b"\xCC" * (-len(code) % 16)
    n, exp = len(names), base + len(code)
    strs, funcs, ptrs = b"", [], []

    def put(s):
        nonlocal strs
        a, strs = exp + 40 + 10 * n + len(strs), strs + s.encode() + b"\0"
        return a

    for x in names:
        ptrs.append(put(x))
        funcs.append(base + entry if x == "qsort" else put(forward[x]))
    own = put("MSVCRT40.dll")
    table = struct.pack("<IIHHIIIIIII", 0, 0, 0, 0, own, 1, n, n, exp + 40, exp + 40 + 4 * n, exp + 40 + 8 * n)
    table += struct.pack("<%dI%dI%dH" % (n, n, n), *funcs, *ptrs, *range(n)) + strs
    sec = code + table
    raw = sec + bytes(-len(sec) % 512)
    opt = struct.pack("<HBBIIIIII", 0x10B, 6, 0, len(raw), 0, 0, 0, base, base)
    opt += struct.pack("<IIIHHHHHHIIIIHHIIIIII", 0x60000000, 0x1000, 0x200, 4, 0, 0, 0, 4, 0, 0,
                       base + (len(sec) + 0xFFF & ~0xFFF), 0x400, 0, 2, 0, 0x100000, 0x1000, 0x100000, 0x1000, 0, 16)
    opt += struct.pack("<II", exp, len(table)) + bytes(120)
    h = b"MZ" + bytes(58) + struct.pack("<I", 64) + b"PE\0\0"
    h += struct.pack("<HHIIIHH", 0x14C, 1, 0, 0, 0, len(opt), 0x2102) + opt
    h += struct.pack("<8sIIIIIIHHI", b".text", len(sec), base, len(raw), 0x400, 0, 0, 0, 0, 0x60000020)
    open(path, "wb").write(h.ljust(0x400, b"\0") + raw)


def linker(vc, work):
    """a private copy of LINK.EXE that finds our MSVCRT40.dll next to it"""
    names = {"qsort"}
    for f in ("LINK.EXE", "MSPDB41.DLL", "CVTRES.EXE", "CVTRES.ERR"):
        shutil.copy(os.path.join(vc, "bin", f), work)
        if not f.endswith(".ERR"):
            names |= pe_info(os.path.join(work, f))[0]
    run([os.path.join(vc, "bin", "CL.EXE"), "/nologo", "/c", "/Ox", "/Foqsort.obj",
         os.path.join(HERE, "qsort.c")], work, vc)
    syms, secs = M.parse_obj(open(os.path.join(work, "qsort.obj"), "rb").read())
    entry = next(s for s in syms.values() if s[0] == "_old_qsort")
    code, rels, _ = secs[entry[2] - 1]
    code = bytearray(code)
    for at, si, typ in rels:
        assert typ == 0x14 and syms[si][2] == entry[2]
        struct.pack_into("<i", code, at, syms[si][1] - (at + 4) + struct.unpack_from("<i", code, at)[0])
    win = os.environ["SystemRoot"]
    dll = next(p for p in (os.path.join(win, d, "msvcrt40.dll") for d in ("SysWOW64", "System32")) if os.path.exists(p))
    runtime_dll(os.path.join(work, "MSVCRT40.dll"), names, pe_info(dll)[1], bytes(code), entry[1])


# ---- all together --------------------------------------------------------

def stamps(b):
    """positions of the time stamps: the header's and one per resource directory"""
    pe = struct.unpack_from("<I", b, 60)[0]
    first = pe + 24 + struct.unpack_from("<H", b, pe + 20)[0]
    out = [pe + 8]
    for i in range(struct.unpack_from("<H", b, pe + 6)[0]):
        if b[first + 40 * i:][:5] == b".rsrc":
            base = struct.unpack_from("<I", b, first + 40 * i + 20)[0]

    def walk(off):
        out.append(base + off + 4)
        for i in range(sum(struct.unpack_from("<HH", b, base + off + 12))):
            d = struct.unpack_from("<I", b, base + off + 20 + 8 * i)[0]
            if d >> 31:
                walk(d & 0x7FFFFFFF)

    walk(0)
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--vc", required=True)
    ap.add_argument("--exe", required=True)
    ap.add_argument("--out", default=os.path.join(ROOT, "build", "match", "lvns3.exe"))
    ap.add_argument("--work", help="keep the intermediate files in this folder")
    a = ap.parse_args()
    vc, out = os.path.abspath(a.vc), os.path.abspath(a.out)
    exe = M.Exe(a.exe)
    if not hashlib.sha1(exe.b).hexdigest().startswith(SHA1):
        raise SystemExit("%s is not the LVNS3.EX of the disc" % a.exe)
    with tempfile.TemporaryDirectory() as td:
        work = os.path.abspath(a.work or td)
        os.makedirs(work, exist_ok=True)
        funcs = compile_all(vc, exe)
        print("%d functions compiled" % len(funcs))
        game_obj(exe, funcs, os.path.join(work, "game.obj"))
        resources(exe, os.path.join(work, "game.res"))
        libraries(exe, vc, work)
        linker(vc, work)
        libs = [os.path.join(work if os.path.exists(os.path.join(work, l + ".lib")) else os.path.join(vc, "lib"),
                             l + ".lib") for l in LIBS]
        run([os.path.join(work, "LINK.EXE"), "/nologo", "/subsystem:windows", "/machine:I386", "/incremental:no",
             "/map:lvns3.map", "/out:lvns3.exe", "game.obj", "game.res", *libs], work, vc)
        new = bytearray(open(os.path.join(work, "lvns3.exe"), "rb").read())
    if len(new) != len(exe.b):
        raise SystemExit("the size differs: %d, the original has %d" % (len(new), len(exe.b)))
    diff = [i for i in range(len(new)) if new[i] != exe.b[i]]
    at = stamps(new)
    rest = [i for i in diff if not any(s <= i < s + 4 for s in at)]
    print("%d bytes linked, %d differ, %d of them outside the %d time stamps" % (len(new), len(diff), len(rest), len(at)))
    for i in rest[:20]:
        print("  %#07x: %02x, original %02x" % (i, new[i], exe.b[i]))
    for s in at:                                        # the only thing that is set by hand
        new[s:s + 4] = exe.b[s:s + 4]
    os.makedirs(os.path.dirname(out), exist_ok=True)
    open(out, "wb").write(new)
    same = hashlib.sha1(new).digest() == hashlib.sha1(exe.b).digest()
    print("with the original's time stamps: %s" % ("identical, SHA-1 " + hashlib.sha1(new).hexdigest() if same else "NOT identical"))
    return not same


if __name__ == "__main__":
    sys.exit(main())

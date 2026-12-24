#!/usr/bin/env python3
"""Run scenarios in the original program and in the port and compare them step by step.

  py tools/cross/run.py --vc <MSVC420 dir> --exe <LVNS3.EXE> --data <game folder>
                        [--scn 0001,0033 | all | title | calls] [--seeds 1] [--mode 0] [--pumps 2000] [-j 8]

Both programs run without a window, sound or clock of their own, see README.md here.
--exe is the program from the disc or what match/link.py builds. The game folder is only
read. Exit code 1 means that something differs.
"""
import argparse, collections, csv, glob, os, shutil, struct, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(ROOT, "match"))
import match as M
TITLE = 0xFFFF
REC = struct.Struct("<5I6H6B2x")
FIELDS = "n screen pal state shown scn pos input mx my rng disp mode weather cd skip trans".split()
GAME = ("pak_img gfx trans text script msg save effects opening menus name_entry album music_staff").split()
PORT = "exe_data disc audio audio_bridge debug_menu platform_sdl".split()


# effects called directly: name -> calls. Many are in no scenario at all.
IN = "bg_load,18;trans_in,11;wait_ticks,3;"
CALLS = {}
for n in range(33):
    CALLS["in %d" % n] = IN + "bg_load,32;chr_load,1,0x0101;trans_in,%d;wait_ticks,5" % n
    CALLS["out %d" % n] = IN + "trans_out,%d;wait_ticks,5" % n
for name, args in (("blood_slash", [(0,), (1,)]), ("claw_effect", [()]), ("blood_drip", [(0,), (1,)]),
                   ("screen_quake", [(k * 10 + n,) for k in range(2) for n in range(10)]),
                   ("zoom_punch", [(n,) for n in range(6)]), ("chr_wipe_all", [()]), ("chr_blinds_all", [()]),
                   ("chr_wipe_col", [(n,) for n in range(3)]), ("chr_blinds_col", [(n,) for n in range(3)]),
                   ("chr_fade_a", [(n,) for n in range(1, 5)]), ("chr_fade_b", [(n,) for n in range(1, 5)]),
                   ("staff_roll_credits", [()]), ("staff_roll_lyrics", [()]), ("affection_check", [()]),
                   ("album_viewer", [()]), ("pal_fade_any_to_black", [(1,)]), ("staff_fade_to_white", [(1,)]),
                   ("staff_fade_from_white", [(1,)])):
    for x in args:
        CALLS[" ".join([name, *map(str, x)])] = (IN + "bg_load,32;chr_load,1,0x0101;" * (name[:3] == "chr") +
                                                 ",".join([name, *map(str, x)]) + ";wait_ticks,20")
for w in range(1, 12):
    CALLS["weather %d" % w] = IN + "weather_set,%d;wait_ticks,300;trans_out,0" % w
    CALLS["weather %d with others" % w] = IN + "weather_set,%d;wait_ticks,40;screen_quake,3;zoom_punch,5;bg_load,32;trans_in,9;wait_ticks,20;trans_out,30" % w
for n in range(6):
    CALLS["message %d" % n] = IN + "msg_show,1,%d,%d;wait_ticks,20" % (n % 4, n // 2)
    CALLS["message v %d" % n] = IN + "msg_show_wave_v,1,%d,%d;wait_ticks,20" % (n % 4, n // 2)


def functions():
    with open(os.path.join(ROOT, "symbols", "functions.csv"), encoding="utf-8") as f:
        at = {r["name"]: r["address"][2:] for r in csv.DictReader(f)}
    used = {c.split(",")[0] for s in CALLS.values() for c in s.split(";")}
    return {n: at[n] for n in sorted(used)}


def build(vc, out):
    os.makedirs(os.path.join(out, "inc"), exist_ok=True)
    env = dict(os.environ, INCLUDE=os.path.join(vc, "include"), LIB=os.path.join(vc, "lib"),
               PATH=os.path.join(vc, "bin") + os.pathsep + os.environ["PATH"])
    r = subprocess.run([os.path.join(vc, "bin", "CL.EXE"), "/nologo", "/W3", "/O2", "/I" + HERE,
                        os.path.join(HERE, "host.c"), "/link", "user32.lib", "gdi32.lib"],
                       cwd=out, env=env, capture_output=True, text=True, errors="replace")
    if r.returncode:
        raise SystemExit(r.stdout)
    subprocess.run([sys.executable, os.path.join(HERE, "sdlstub.py"), os.path.join(out, "inc", "SDL.h")],
                   cwd=ROOT, check=True, stdout=subprocess.DEVNULL)
    with open(os.path.join(out, "inc", "cross_fns.h"), "w") as f:
        fns = functions()
        for n in fns:
            f.write('extern char fn_%s[] __asm__("%s");\n' % (n, n))
        f.write("#define CROSS_FNS " + " ".join("FN(0x%s, %s)" % (fns[n], n) for n in fns) + "\n")
    src = ["src/%s.c" % n for n in GAME] + ["port/%s.c" % n for n in PORT]
    for name, flags in (("port", []), ("plain", ["-DLVNS3_PLAIN"])):
        subprocess.run(["gcc", "-O1", "-g", "-w", "-DLVNS3_PORT", "-DLVNS3_CROSSCHECK", *flags, "-Iport", "-Isrc",
                        "-I" + os.path.join(out, "inc"), *src, "-o", os.path.join(out, name + ".exe"), "-lm"],
                       cwd=ROOT, check=True)


# where the original shows colours from uninitialised memory (chr_fade_a) and the port does not
KNOWN = {0x0A91: "pal,shown", 0x0A93: "pal,shown"}
WRITTEN = collections.Counter()


def tag(scn, seed, mode):
    return "%s_%d_%d" % (scn.replace(" ", "_") if isinstance(scn, str) else "%04x" % scn, seed, mode)


def scenarios(a):
    """the scenario numbers in LVNS3SCN.PAK, whose directory is encoded with a key from the program"""
    b = open(os.path.join(a.data, "LVNS3SCN.PAK"), "rb").read()
    key = M.Exe(a.exe).rd(0x427660, 11)
    n = struct.unpack_from("<H", b, 8)[0]
    d = bytes((x - key[i % 11]) & 255 for i, x in enumerate(b[len(b) - 24 * n:]))
    return sorted(int(d[i:i + 4], 16) for i in range(0, len(d), 24))


def one(a, out, scn, seed, mode, pumps, dump=None):
    calls = None
    if isinstance(scn, str):                # an entry of CALLS, with scenario 1 for its messages
        at = functions()
        calls = ";".join(",".join([at[c.split(",")[0]], *c.split(",")[1:]]) for c in CALLS[scn].split(";"))
    """run both; -> (records of the original, of the port, messages)"""
    res, msg, files = [], [], []
    for side in "op":
        d = os.path.join(out, "run", tag(scn, seed, mode) + side + ("" if dump is not None else "_%d" % os.getpid()))
        shutil.rmtree(d, ignore_errors=True)
        os.makedirs(d)
        for f in glob.glob(os.path.join(a.data, "*.ALB")) + glob.glob(os.path.join(a.data, "*.SAV")):
            shutil.copy(f, d)
        log = os.path.join(d, "log")
        env = dict(os.environ, CROSS_SCN="title" if scn == TITLE else "1" if calls else "%x" % scn, CROSS_SEED=str(seed), CROSS_MODE=str(mode),
                   CROSS_PUMPS=str(pumps), CROSS_LOG=log)
        if calls:
            env["CROSS_CALLS"] = calls
        if dump is not None:
            env["CROSS_DUMP"] = str(dump)
        if side == "o":
            cmd = [os.path.join(out, "host.exe"), a.exe, a.data, d]
        else:
            cmd = [os.path.join(out, "plain.exe" if a.plain or calls or scn == TITLE else "port.exe"), "--headless", "--exe", a.exe, "--data-dir", a.data, "--save-dir", d]
        try:
            r = subprocess.run(cmd, env=env, capture_output=True, timeout=60)
            msg.append("%d %s" % (r.returncode, r.stdout.decode("cp932", "replace").strip().split("\n")[-1]))
        except subprocess.TimeoutExpired:
            msg.append("timeout")
        b = open(log, "rb").read() if os.path.exists(log) else b""
        res.append([REC.unpack_from(b, i) for i in range(0, len(b) - REC.size + 1, REC.size)])
        files.append({f: open(os.path.join(d, f), "rb").read() for f in os.listdir(d) if f[-4:].upper() in (".SAV", ".ALB")})
        if dump is None:
            shutil.rmtree(d, ignore_errors=True)
    diff = sorted(f for f in files[0].keys() | files[1].keys() if files[0].get(f) != files[1].get(f))
    if diff:
        msg[1] += ", files differ: " + " ".join(diff)
    given = {f: open(os.path.join(a.data, f), "rb").read() for f in os.listdir(a.data) if f in files[0]}
    WRITTEN.update(f for f in files[0] if files[0][f] != given.get(f))
    return res[0], res[1], msg


def compare(o, p):
    """(first differing record, names of the fields that differ) or None"""
    for i, (x, y) in enumerate(zip(o, p)):
        if x != y:
            return i, [f for f, u, v in zip(FIELDS, x, y) if u != v]
    return None if len(o) == len(p) else (min(len(o), len(p)), ["length"])


def explain(out, scn, seed, mode):
    """what differs in the two dumps of one record"""
    b = [open(os.path.join(out, "run", tag(scn, seed, mode) + x, "log.dump"), "rb").read() for x in "op"]
    n = 640 * 480
    for name, at, flip in (("buffer", 0, True), ("shown", n, False)):
        d = [i for i in range(n) if b[0][at + i] != b[1][at + i]]
        if d:
            ys = [479 - i // 640 if flip else i // 640 for i in d]
            xs = [i % 640 for i in d]
            print("  %s: %d pixels in x %d-%d, y %d-%d; first: original %d, port %d" % (
                name, len(d), min(xs), max(xs), min(ys), max(ys), b[0][at + d[0]], b[1][at + d[0]]))
    d = [i for i in range(236) if b[0][2 * n + 4 * i:][:3] != b[1][2 * n + 4 * i:][:3]]
    if d:
        print("  palette: %d colours, %s" % (len(d), d[:12]))
    s = [x[2 * n + 944:] for x in b]
    d = [i for i in range(9028) if s[0][i] != s[1][i]]
    print("  state: " + (", ".join("+%#x (%#x): %02x/%02x" % (i, 0x434C40 + i, s[0][i], s[1][i]) for i in d[:24]) or "same"))


def name(scn):
    return scn if isinstance(scn, str) else "title" if scn == TITLE else "%04X" % scn


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--vc", required=True)
    ap.add_argument("--exe", required=True)
    ap.add_argument("--data", required=True)
    ap.add_argument("--scn", default="all")
    ap.add_argument("--seeds", type=int, default=1)
    ap.add_argument("--mode", type=int, default=0)
    ap.add_argument("--pumps", type=int, default=2000)
    ap.add_argument("--dump", type=int, help="dump this record of the one scenario given and list what differs")
    ap.add_argument("--part", default="1/1", help="only this share of the scenarios, such as 2/4")
    ap.add_argument("--plain", action="store_true", help="leave out what the port deliberately does otherwise "
                    "(PORT_EXTRAS); always so for title")
    ap.add_argument("--no-build", action="store_true")
    ap.add_argument("-j", type=int, default=8)
    a = ap.parse_args()
    a.vc, a.exe, a.data = map(os.path.abspath, (a.vc, a.exe, a.data))
    out = os.path.join(ROOT, "build", "cross")
    if not a.no_build:
        build(a.vc, out)
    todo = scenarios(a) if a.scn == "all" else list(CALLS) if a.scn == "calls" else [a.scn] if a.scn in CALLS else [TITLE if x == "title" else int(x, 16) for x in a.scn.split(",")]
    part, parts = map(int, a.part.split("/"))
    todo = todo[part - 1::parts]
    jobs = [(s, k) for s in todo for k in range(a.seeds)]

    def job(j):
        o, p, msg = one(a, out, j[0], j[1], a.mode, a.pumps, a.dump)
        return j, o, p, msg, compare(o, p)

    bad = steps = ended = 0
    kinds = collections.Counter()
    if a.dump is not None:
        for s, k in jobs:
            print("%s seed %d record %d" % (name(s), k, a.dump))
            r = one(a, out, s, k, a.mode, a.pumps, a.dump)
            for x, y in zip(*[[(f, v) for f, v in zip(FIELDS, q[-1])] for q in r[:2]]):
                if x != y:
                    print("  %-7s original %#x, port %#x" % (*x, y[1]))
            explain(out, s, k, a.mode)
        return 0
    with ThreadPoolExecutor(a.j) as ex:
        for (s, k), o, p, msg, d in ex.map(job, jobs):
            steps += len(o)
            ended += "script ended" in msg[0]
            if d and msg[0] == msg[1] and KNOWN.get(s) == ",".join(d[1]):
                print("%s: the known difference" % name(s))
            elif d or msg[0] != msg[1]:
                bad += 1
                i, f = d or (len(o), ["end"])
                at = o[min(i, len(o) - 1)] if o else None
                kinds[",".join(f)] += 1
                print("%s seed %d: record %d of %d/%d at %s differs: %s | %s | %s" % (
                    name(s), k, i, len(o), len(p), "%04X:%04X" % at[5:7] if at else "-", ",".join(f), *msg))
    print("%d runs, %d to the end of the script, %d steps compared, %d runs differ" % (len(jobs), ended, steps, bad))
    print("saved in these runs: " + (", ".join("%s %dx" % x for x in sorted(WRITTEN.items())) or "nothing"))
    for f, n in kinds.most_common(12):
        print("  %4d  %s" % (n, f))
    return bad > 0


if __name__ == "__main__":
    sys.exit(main())

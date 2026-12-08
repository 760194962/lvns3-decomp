#!/usr/bin/env python3
"""Regenerate src/auto/*.c from LVNS3.EXE with angr, applying symbols/*.csv.

    pip install angr
    python3 tools/decompile.py path/to/LVNS3.EXE [0xADDR ...]

Only the 1997 CD release is supported (SHA-1 checked).
"""
import csv, hashlib, logging, os, sys, time

SHA1 = "d0af21cf49baa831759d46c77cc412c186228e4b"
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def load_csv(name):
    with open(os.path.join(ROOT, "symbols", name), newline="", encoding="utf-8") as f:
        return [r for r in csv.DictReader(f)]


def main():
    exe = sys.argv[1]
    only = {int(a, 16) for a in sys.argv[2:]}
    if hashlib.sha1(open(exe, "rb").read()).hexdigest() != SHA1:
        sys.exit("not the 1997 LVNS3.EXE (SHA-1 %s expected)" % SHA1)
    logging.disable(logging.WARNING)
    import angr

    p = angr.Project(exe, auto_load_libs=False)
    funcs = {int(r["address"], 16): r for r in load_csv("functions.csv")}
    # jump-table targets that the original reaches with a tail jump are real
    # functions too; telling angr keeps them out of their caller
    cfg = p.analyses.CFGFast(normalize=True, data_references=True, function_starts=sorted(funcs))
    for r in load_csv("globals.csv"):
        p.kb.labels[int(r["address"], 16)] = r["name"]
    for a, r in funcs.items():
        if a in cfg.kb.functions:
            cfg.kb.functions[a].name = r["name"]
    out = os.path.join(ROOT, "src", "auto")
    os.makedirs(out, exist_ok=True)
    todo = sorted((f for f in cfg.kb.functions.values()
                  if not f.is_simprocedure and not f.is_plt and not f.is_alignment
                  and p.loader.main_object.contains_addr(f.addr)), key=lambda f: f.addr)
    for f in todo:
        if only and f.addr not in only:
            continue
        t = time.time()
        try:
            d = p.analyses.Decompiler(f, cfg=cfg.model)
            text = d.codegen.text if d.codegen else None
        except Exception as e:  # keep going
            text = None
            err = repr(e)
        r = funcs.get(f.addr)
        head = "/* %s @ 0x%X" % (f.name, f.addr)
        if r and r["notes"]:
            head += " -- " + r["notes"]
        head += " */\n"
        name = "%06X_%s.c" % (f.addr, f.name)
        with open(os.path.join(out, name), "w", encoding="utf-8") as fh:
            fh.write(head + (text or "/* decompilation failed: %s */\n" % err))
        print("%-40s %5.1fs %s" % (name, time.time() - t, "" if text else "FAILED"), flush=True)


if __name__ == "__main__":
    main()

# lvns3-decomp

A readable decompilation of **`LVNS3.EXE`**, the engine of **ToHeart** (Leaf, 1997,
Windows 95, CD-ROM release), for people who want to understand, preserve or
reimplement it.

This is *not* a matching decompilation: the goal is C that says what the original
does, with real names and the original addresses, not C that rebuilds a
byte-identical EXE.

No game files are included. You need your own copy of the 1997 CD.

| | |
|---|---|
| Target | `LVNS3.EXE` as `LVNS3.EX` on the 1997 CD (copied and renamed by the installer) |
| Size / SHA-1 | 206 336 bytes / `d0af21cf49baa831759d46c77cc412c186228e4b` |
| Built | 1997-05-11, Microsoft linker 4.20 (Visual C++ 4.2), 323 functions |
| Disc | redump: *To Heart* (Japan), version 1.00 |

## Layout

- `symbols/functions.csv`, `symbols/globals.csv` — the knowledge base: address, name,
  what it does. Everything else is generated from these.
- `src/auto/` — machine decompilation of every function (angr), with the names applied.
  One file per function, `ADDRESS_name.c`. Regenerate, don't hand-edit.
- `src/` (other than `auto/`) — hand-cleaned C, module by module, as functions get
  understood. Each function keeps its address in a comment.
- `docs/` — formats and behaviour written out in prose.
- `tools/decompile.py` — regenerates `src/auto/` from your EXE.

## Regenerating

```
pip install angr
python3 tools/decompile.py /path/to/LVNS3.EXE          # all functions
python3 tools/decompile.py /path/to/LVNS3.EXE 0x401230 # one
```

## Status

| Area | State |
|---|---|
| CD music (`0x401190`–`0x401610`) | understood, see `docs/cd-music.md` |
| Bytecode interpreter (`0x40CA90`) | opcode table and arguments understood |
| Message interpreter (`0x4121A0`) | layout, typing, control codes understood |
| Transitions (`0x408EE0`, `0x41A180`) | the effects the scripts use: `src/trans.c` |
| Menus, save/load, title, album | not yet |

## Related

- [toheart-nx](https://github.com/760194962/toheart-nx) — a reimplementation of this
  engine (SDL2, PC and Switch) built from this work; `docs/scn.md` there documents the
  script format.
- [video-game-research/leaf](https://github.com/760194962/video-game-research/tree/main/leaf)
  — archive, image and save formats.

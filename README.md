# lvns3-decomp

A readable decompilation of **`LVNS3.EXE`**, the engine of **To Heart** (Leaf, 1997,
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
| Built | 1997-05-11, Microsoft linker 4.20 (Visual C++ 4.2), 337 functions (287 game + 50 CRT) |
| Disc | redump: *To Heart* (Japan), version 1.00 |

> **Note on official patch v1.04 (`th_ex104.lzh`)**: Leaf's 1997-12-01 v1.04 patch
> (207 872 bytes, SHA-1 `c045cff2a4a10012c1952879a82c8fa2475b4c3c`) adds 976 bytes of
> Win95-specific workarounds for FM-Towns display corruption and certain sound cards
> (`th_ex104.txt`), plus 8 audio global bytes at `0x4250B8` and the `@ Version 1.04`
> string. No game logic, scripts, or asset tables changed, so v1.04 is intentionally
> not merged into the SDL2/Switch port; keep the stock 1.00 `LVNS3.EXE` (`LVNS3.EX` on the disc)
> for `port/exe_data.c`.

## Layout

- `symbols/functions.csv`, `symbols/globals.csv` — the knowledge base: all **337 / 337**
  functions (287 game functions + 50 MSVC 4.2 `LIBC.LIB` CRT functions) and **144**
  global variables with addresses, names, and notes.
- `src/auto/` — machine decompilation of every function (angr), with all symbol names
  applied (`ADDRESS_name.c`, zero remaining `sub_*` functions). Regenerate, don't hand-edit.
- `src/` (other than `auto/`) — hand-cleaned, syntax-checked readable C (`gcc -Wall -Wextra`),
  organized into 16 modules plus `src/lvns3.h`, covering 100% of the 287 game functions
  (`0x401000`–`0x4218F0`). Every function keeps its original virtual address in a comment.
- `match/` — byte-matching sources: with Visual C++ 4.2 all **287 / 287** game functions compile
  to the same bytes as in the original (`match/README.md`). The port does not use them.
- `docs/` — file formats and behaviour notes written out in prose. Open ideas are in
  `docs/future-work.md`.
- `tools/decompile.py` — regenerates `src/auto/` from your EXE.
- `tools/cross/` — runs the original and the port side by side without a window and compares
  every step (`tools/cross/README.md`).
- `tools/pack_web.mjs` — runs the packing page `web/index.html` on this computer (see below).

## Modules (`src/`)

| File | Address range(s) | Contents |
|---|---|---|
| `src/lvns3.h` | — | Shared constants, structs, palette layout, input flags, global externs |
| `src/win32.c` | `0x402E90`–`0x4042C0`, `0x406E50`–`0x407210`, `0x408260`, `0x416FD0`–`0x4172F0`, `0x41CB60`–`0x41CE70` | `WinMain`, `WndProc`, init/shutdown, registry config, input/timing, tracked `GlobalAlloc` allocator |
| `src/cd.c` | `0x401000`–`0x401610` | MCI CD-DA playback, loop polling, aux fade-out (`docs/cd-music.md`) |
| `src/se.c` | `0x4016B0`–`0x401D20` | WaveOut 22050 Hz 16-bit mono PCM sound effects (`TH_VDnn.P16`) & volume fades |
| `src/pak_img.c` | `0x403A70`–`0x404190`, `0x40BC90`–`0x40C6B0`, `0x41C9E0`–`0x41CB00`, `0x41D690`–`0x41E280`, `0x41EE10` | File I/O, `LEAFPACK` PAK archives, LZSS, `LF2`/`LFG` decoders, DIB blitters, Q15 trig, `str_format` |
| `src/gfx.c` | `0x403430`–`0x403A20`, `0x405930`–`0x406160`, `0x40E6D0`–`0x410090`, `0x418BB0`–`0x419F30`, `0x41EE80`–`0x41EFF0`, `0x421560`–`0x4218F0` | Palette engine, colour filters, backgrounds, V/H event CGs, character sprites & palette banks |
| `src/trans.c` | `0x408EE0`–`0x40BC20`, `0x4191A0`, `0x41A180`–`0x41C9A0` | All 33 in/out screen transitions (fades, tiles, diamonds, dither, blinds, wipe, squeeze, iris, scroll/slide/push, melt, zoom) |
| `src/text.c` | `0x414540`, `0x4147F0`–`0x414920` | 24x24 1-bpp glyph drawing and `KNJ_ALL` / `MKFONT` (`LVNS3_01..07.KNJ`) font loading |
| `src/script.c` | `0x401D30`–`0x401E60`, `0x402BA0`–`0x402E50`, `0x408270`, `0x40CA90`, `0x410330`–`0x410610` | `.SCN` loading, bytecode VM (`0x20`–`0xCF`), `op21` subcommands, standard & place choices |
| `src/msg.c` | `0x401ED0`–`0x402B50`, `0x4121A0`–`0x414270`, `0x416690`, `0x41CEE0`–`0x41D490` | Message interpreter, kinsoku/names, redraw/backlog text, blinking wait icon, wavy distorted messages (`docs/messages.md`) |
| `src/save.c` | `0x404F40`–`0x405820`, `0x40E170`–`0x40E620`, `0x40FC20`–`0x40FD10`, `0x414980`–`0x414C30` | Save encryption (`LVNS3_00..04/99.SAV`), snapshots, `game_load`, 2000-entry scenario backlog, 5-slot bookmark UI (`docs/save.md`) |
| `src/effects.c` | `0x4042F0`–`0x404C80`, `0x405F80`, `0x408280`–`0x408A20`, `0x40B230`, `0x415F70`–`0x416990` | Rain & sakura weather overlays, clock & calendar page-flip, screen quake, zoom punch, claw & blood effects |
| `src/opening.c` | `0x406490`–`0x406A40`, `0x407380`–`0x4080F0`, `0x40DD40`–`0x40DD80` | CD check, Leaf logo, 4-part opening (sketches, rising sky/flares/credit, heroines, shuffled CGs), title & start flow (`docs/opening.md`) |
| `src/menus.c` | `0x406ED0`, `0x410240`, `0x4148F0`, `0x415110`–`0x4157D0` | Generic mouse menu runner, confirmation dialog, right-click menu, affection check, font cycle |
| `src/name_entry.c` | `0x41F840`–`0x4213E0` | Four-form hero name editor (kana, kanji by reading, kanji by strokes, katakana derivation) |
| `src/album.c` | `0x410630`–`0x411F10` | Memories Album & `LVNS3.ALB` encryption, sorting/dedup, viewer, info/jump, red date stamp, ghost Easter egg, CG rate (`docs/extras-and-endings.md`) |
| `src/music_staff.c` | `0x406B60`–`0x406C70`, `0x41E470`–`0x41E4F0`, `0x41F160`–`0x41F770` | Hidden 34-track Music Room and both Ending Staff Rolls (credits + *Brand-new Heart* timed lyrics) (`docs/extras-and-endings.md`) |

The remaining 50 functions (`0x4219B0`–`0x4236E0`) are the stock MSVC 4.2 single-threaded static C runtime (`LIBC.LIB`: `WinMainCRTStartup`, SEH unwinders, `_setmbcp`, `_ioinit`, small-block heap `malloc`/`free`, `strncpy`); they are all named in `symbols/functions.csv` and `src/auto/` rather than rewritten in `src/`.

## Regenerating `src/auto/`

```
pip install angr
python3 tools/decompile.py /path/to/LVNS3.EXE          # all functions
python3 tools/decompile.py /path/to/LVNS3.EXE 0x401230 # one
```

## The Switch build on this computer

The finished build goes into `dist/switch/lvns3-nx/`, laid out as on the SD card: copy the
folder `lvns3-nx` into `switch/` there and merge it with the one that is already there, which
keeps the saves. `dist/` is ignored by git and holds game files, so never commit it.

```
gh run download <run> -n lvns3-port-switch -D <new folder>
node tools/pack_web.mjs <new folder>/lvns3-nx.nro <install folder> --exe <LVNS3.EX from the CD>
```

The first line fetches the `.nro` of a CI run, the second packs it with your own game files: the
data and `music/TrackNN.mp3` of the install folder (about 200 MB in all) and the original
`LVNS3.EXE`, which the tool checks. The fonts `LVNS3_NN.KNJ` are left out, so the game has its
own font only; the page used by hand packs them, and takes a patched `LVNS3.EXE` too. To renew only the `.nro` later, give
`dist/switch/lvns3-nx` as the folder and leave out `--exe`. A disc image also works
(`<image.cue> <image.bin>...` instead of the folder), but is packed whole, about 700 MB.

The packing is done by `web/index.html` itself, in Edge or Chrome without a window, so this also
tests the page. Needs Node 22 or newer.

## Related

- [toheart-nx](https://github.com/760194962/toheart-nx) — a reimplementation of this
  engine (SDL2, PC and Switch) built from this work; `docs/scn.md` there documents the
  script format.
- [video-game-research/leaf](https://github.com/760194962/video-game-research/tree/main/leaf)
  — archive, image and save formats.

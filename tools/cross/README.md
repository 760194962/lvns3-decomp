# Running the original and the port side by side

`run.py` runs a scenario in the original program and in the port and compares them at every
call of `pump_messages()`, which both call at the same points: picture buffer, what the window
shows, palette, the whole game state (variables, seen flags, history), script position, input,
random numbers, and at the end the save files.

    py tools/cross/run.py --vc <MSVC420 dir> --exe build/match/lvns3.exe --data <game folder> --scn all

| `--scn` | runs |
|---|---|
| `0001,0033` | these scenarios |
| `all` | every scenario of `LVNS3SCN.PAK`, 993 |
| `title` | the whole program from its start: logo, opening, title, menus, saves (without `PORT_EXTRAS`, below) |
| `calls` | the functions listed in `CALLS` one by one, with effects that no scenario uses |

`--mode` is a sum: 1 normal speed instead of skipping, 2 right clicks too, 4 quick date and time,
8 no input, 16 (with 1) quick clicks. `--seeds N` repeats everything with N kinds of input; from
the second on the variables start with chance values. `--part 1/4` runs a share, `--no-build` keeps
the programs. When something differs, `--dump <record>` shows what, with the same options.

It needs Visual C++ 4.2, gcc, the program from the disc (or the identical one that `match/link.py`
builds, see `match/README.md`) and the game's files. The game folder is only read; saves go to
`build/cross/`. No window opens.

## How it works

- `host.c` loads the original machine code into a small console program and answers its Windows
  calls itself: the clock, the window, the palette, the files. There is no real window, no sound and
  no registry. Scaling (zooms, screen shake) goes through the real GDI, into memory.
- The port is built with `LVNS3_CROSSCHECK` and a stand-in for SDL (`sdlstub.py`) and runs with
  `--headless`.
- `cross.c` is compiled into both. It sets the starting state, moves the clock by 10 ms per
  call, makes up the input from the scenario number and the seed, and writes the records.

## What it cannot tell

- Sound and music are switched off on both sides: their timing is the hardware's.
- Real time: both get the same made-up clock. See `docs/timing.md`.
- The port's own input, scaling to the screen and sound output (`port/`).
- What the port does otherwise on purpose. In `src/` this is inside `#ifdef PORT_EXTRAS`;
  `-DLVNS3_PLAIN` (`--plain`, always for `title` and `calls`) leaves it out. Down going on in story
  text is left out of every comparison build, since the made-up input presses down as well.
- One quirk is avoided by the input rather than compared: when an arrow key comes right after the
  pointer moved, the original's bookmark menu steps from the wrong entry, even to one that does
  not exist.
- Scenarios 0A91 and 0A93 are reported as a known difference. When they are started on their own,
  not from the scenario before them, the original fades a character in with colours from
  uninitialised memory, different ones on every run. The port keeps the right ones.

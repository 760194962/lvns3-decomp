# regs.py: the compiler's register choice

When a function in `match/` has the right instructions but some registers swapped, the
rest is decided by the numbers the compiler gives the variables. This tool shows that
choice and looks for a numbering that gives the registers you want, without trying
random orders of declarations.

It works for any 32-bit C source built with **Visual C++ 4.2**, not only for this game.
It needs Windows, Python 3, a 64-bit MinGW `gcc` and `objdump` in PATH, and your own copy of
the compiler. The addresses in it belong to one `C2.EXE` (SHA-1 `c6ebf644...`); with any
other version it stops.

    set MSVC420=<compiler folder>
    set LVNS3_EXE=<original executable>

    py match/regs/regs.py check
    py match/regs/regs.py show  match/slotmenu.c save_slot_menu
    py match/regs/regs.py solve my.c my_function --want i=esi,n=edi -o out.c

- `check` compares the model with the compiler for each function of the files.
- `show` lists the live ranges whose register depends on the numbering, and what else they
  can get. `-v` lists all. It tries 400 random numberings, so a register that
  never shows up for a range is most likely out of reach without changing the source.
- `solve` keeps all registers but the ones named with `--want NAME=REG` or `--swap A,B`
  (`--free NAME`: any will do). It writes a copy of the source with `CTX` lines (plain
  `extern int` without `match.h`) between the locals; the input stays as it is. With
  `--exe` it also compares with the original. Without `--want` it only looks for the
  order of operands, for example to go on from an earlier result.

Names: `i` is the first live range of the variable `i`, `i.2` the second. `t1`, `t2` are the
compiler's own temporaries by place in the frame, `x` ranges it adds later, `mem` a range
left in memory.

## How it works

`trace.c` stands in for `C2.EXE` in a private copy of the compiler (in the temp folder,
made on the first run). It runs the real one as a debugger and logs the variables, their
live ranges and which are alive together. `colour.c` repeats the choice from that. The rules are at
the end of `../README.md`; new ones found while making this tool:

- The bucket is the symbol number modulo 32, for a member of a structure plus its offset;
  for a temporary its frame offset modulo 32. In a bucket, variables come
  before temporaries, mostly in the order of first use.
- A `volatile` global can take an id without having a live range.
- Colouring runs in rounds. What an early round puts in memory or splits depends on the numbering
  too. The model computes the last round only, so `solve` first compiles some random
  numberings and starts from each different graph it meets.
- The order of two operands (`cmp a,b`, `[a+b]`) depends on higher bits of the numbers.
  Adding 32 declarations keeps the registers but can turn operands around; `solve`
  uses that for the last differences.

## What was tested

- `check`: 260 of 260 functions in `match/*.c` that have something to colour.
- `solve`: the pads were taken out of functions that match, random ones put in, and the
  registers of the original asked for, with 20 to 30 seconds of search. `save_slot_menu`,
  `album_viewer` and `script_run` came back byte-identical every time. `msg_run` did in one
  run and ended two instructions short in another. `name_input` got all its registers back, but
  one `cmp` kept its operands the wrong way round.

## Limits

- It finds numberings, not source. If nothing is found, a variable or a temporary is
  probably missing or too many, as it was in `name_input`.
- You have to say which registers you want; it does not read them from the original.
- It does not move globals. An operand order that depends on a global's number may need
  its declaration moved by hand.
- Added declarations move the numbers of everything after them. `solve` lists functions
  further down the file that stop matching.
- The search is random; try another `--seed` or more `--seconds`.

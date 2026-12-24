# Byte-matching sources

Functions rewritten so that the original compiler produces the same bytes as
in LVNS3.EXE. This proves the source is right, where `src/` is only checked by
reading and testing. The port does not use this folder.

All 287 game functions match. (`match.py` prints 306, because 19 of them are both
here and in `auto.txt`.) `link.py` links them into a complete executable that is
identical to the original.

The executable's linker version is 4.20 and Visual C++ 4.2 with `/O2 /Gy`
reproduces its code. You need your own copy of the compiler and of the
original executable; neither is included here.

    py match/match.py --vc <MSVC 4.2 folder> --exe <LVNS3.EXE>
    py match/match.py --vc ... --exe ... -d album_rate match/album.c

The first form lists every function, `-d` shows how one differs. A function
counts as matching when all bytes are equal and all calls, globals and string
literals resolve to the same addresses or contents as in the original.

    py match/link.py --vc <MSVC 4.2 folder> --exe <LVNS3.EXE>

builds `build/match/lvns3.exe` and compares it with the original, which has to be the
program from the disc (`LVNS3.EX` there), without a no-CD patch. See "Linking" below.

`regs/` has a tool that shows and steers the register choice (`regs/README.md`).

Notes

- The compiler's register choice depends on what it has seen earlier in the
  file. The unused declarations made by `CTX(...)` and `CTX_TYPES(...)` only
  reproduce that state. They should become unnecessary once the neighbouring
  functions are written.
- The order in which globals are declared matters: the compiler loads operands
  in that order. Prefer reordering declarations over adding `CTX`.
- Everything from 0x434C40 on belongs to one structure (`state.h`). As separate
  globals, loops over its arrays and stores to its members compile differently.
- `memset(p, 1, n)` on small arrays is what the original uses, not an
  initialiser.
- `a[i] = 120 + i * 36` in a loop is compiled with a running `short` counter; a
  hand-written `y += 36` is not the same code.
- The same call at the end of both branches of an `if` is merged by the compiler,
  but its shared constants stay visible. If the original pushes them early, the
  call was written twice.
- Independent stores of constants are reordered by the compiler, so the order in
  the listing is not the order in the source.
- Inline assembly keeps the variables it uses in memory and stops loop
  optimisation on them. `size` is a reserved word there.
- `InitCommonControls` is imported by number; `match.py` maps it.
- `g_client_w` and `g_client_h` are `volatile`: the original reads them again in
  every expression.
- `push 0xffffffff` for a -1 argument means the parameter is `short`; a `WORD`
  parameter gives `push 0xffff`.
- `g_waveout` is `volatile` too. Waits on the clock keep the time in a variable
  of their own: `t = GetTickCount();` and then the comparison.
- A parameter that is only passed on, or copied to a local that changes, says so
  in the registers: `x`, `y` as `int`, or `WORD y = top;`. When a function is far
  off although the logic is right, try the parameter types first.
- Loop positions are best written straight into the call
  (`text_draw_glyph(32 + c * 28, 76 + r * 28, ...)`), without `x` and `y`.
- Two buffers next to each other in the frame were an array (`HGLOBAL buf[2]`).
- `a = b = x` stores `b` first.
- In a `switch`, a `case` that only leaves is merged with `default`. If the
  original has a table entry of its own for it, there was a statement without
  effect in it (`i = 0;` in `backlog.c`).
- Some calls were written once per branch and merged by the compiler. It shows in
  which import is kept in a register (`_lclose` in `game_main`).
- `a = b = c = 0` on neighbouring bytes, or a product of two globals, can give the
  right registers with the addresses swapped. `-d` shows it; swap the operands or
  the two declarations.
- Moving a function to its own file is a quick test of whether only the
  surrounding code is in the way (`logo.c`).
- Big `switch` functions shared a few variables between their cases (`b1`..`b4` in
  `script_run`, `h`, `menu`, `i` in `WndProc`): declare them for the whole function,
  not per case. A value that lands in another register in one case may be
  settled by which of the shared variables another case uses.
- `(hi << 8) + lo` was read as two plain statements first (`n = *p++; k = *p++;`).
- Two cases that end in the same call with one different argument were an
  `if`/`else` with two calls; `? :` gives `sbb` code instead.
- An unused local variable can be all that is missing (`unused` in the sources).
  It shifts the compiler's internal numbering, like `CTX` does.
- Only one `CTX` line counts ahead of a function: a second one with the same name
  declares the same names again and changes nothing.
- A random search over small rewrites (types, order of declarations and statements,
  operand order, temporaries) finds the last registers quickly. It must check
  global addresses and call targets as well, or it settles on a wrong program, and
  each result has to be read: some rewrites change the meaning.
- `for (i = 0; i < 46; i++)` with `y = i * 16` differs from `for (i = 0; i < 736;
  i += 16)`: the compiler turns only one of them into a running sum.
- An array element used in several places was often written out each time
  (`g_col_x_blinds[slot % 3]`), without a pointer variable.
- Judge a near match by instructions, not by bytes: one instruction too many shifts
  every jump distance behind it. Masking registers and stack offsets as well shows
  whether the structure of the source is right, before any search for registers.
- The text position (0x434E34) is part of `g_state` (`vars[212]`, `vars[214]`).
  Written as a plain global, the compiler treats constants stored there differently.
- When registers refuse to match in one large function, first compare its prototypes with the
  real definitions in the other files. `msg_run` was stuck at 97 % until `chr_load` was
  declared with a `BYTE` slot, as in `chr.c`; then the rest was a matter of variable order.
- The argument types in a prototype matter to the caller: `msg_run` takes its shadow
  colour as a signed `short`.
- Two uses of one stack slot can mean one variable in the source: `album_sort` counts
  the outer duplicate loop and the days with the same one.
- When a rewrite looks right but the registers do not, shuffle the *global*
  declarations of the file too. `menu_run` and `name_input` both moved closer that way.
- A shared tail in the listing (`push h; jmp` into the end of another path) points to
  `if / else` followed by common statements, not to an early `return` (`pak_load`).
- `game_init_globals` needs no `volatile`. For the Pentium the compiler interleaves
  16-bit stores with 8- and 32-bit ones, so the listing is not the order of the source.
  A search over statement orders found one that comes out as in the original. Orders that
  the compiler maps to the same code can't be told apart, so this is one of several.
- `mem.c` is built with `/Op` (its `// FLAGS` line). With it all 10 functions match;
  without it `mem_lock_once` keeps two registers swapped in every form that was tried.
  Other files can't have had it: `cd_wait_end`, `se_play_ex`, `blood_drip` and
  `pal_fade_to_white` match only without it. That `mem.c` was a separately built module
  is a guess from this.
- `memset` is not always what the source said. A loop that fills an array one element
  at a time compiles to the same block fill, but the code around it differs:
  `mem_free`, `mem_free_all` and `pak_load` only matched with the loop.
- A table indexed with `n * 3 - 1`, `n * 3` and `n * 3 + 1` is `times[n][0..2]`. With
  the two-dimensional array the compiler drops the counter and walks a pointer, which
  settled nearly all registers of `staff_roll_credits`.
- A temporary such as `y = c * 36 + 120` may not exist in the original. Writing the
  expression into every call is one of the first things to try (`album_rate`).
- When only the order of base and index in `[a+b]` differs, the source is probably
  right already: try every `CTX` value before changing it (`menu_run`, `pak_load`).
- A test that is always true (`r = 0; if (!r) ...`) disappears from the code but still
  stops the compiler from reordering across it. `opening` starts its first wait that
  way, and `name_reading_page` matched once its first load stood behind such a test.
- When the first test of a loop uses another operand than the later ones (`cmp [count],0`
  at the top, `cmp i,ebp` at the bottom), the source is an `if` around a `do ... while`,
  not a `for`. That settled `album_sort`.
- Stack slots show which variables are separate: two values that never share a slot, or a
  value that shares the slot of a variable that is dead only there, tell how the cases of a
  `switch` reuse their temporaries. Case 0x96 of `script_run` counts into two variables.
- Which counter a loop uses reaches far: in `opening`, copying the event table with a
  counter other than `i` changed the instruction order in a loop two hundred lines earlier.
- A jump that lands on a test whose outcome is already known is retargeted one step, once.
  Where a jump goes therefore tells nested `if (!r)` blocks from ones written in a row.
- In cases 0x34 and 0x35 of `script_run` the operand is stored in a variable but read again
  as `p[1]`. The compiler joins the reads, and only then picks the original's registers.
- Random rewrites can change the meaning and still score higher: swapping the sides of
  `a / b <= c` as if it were `b <= c`, or using one variable where the listing has two
  stack slots. Read every change before keeping it.
- `auto.txt` lists files in `src/auto/` that already match as they are;
  `match.py` checks them too when no files are named.
- A function that does not match yet has the same logic but different registers
  or instruction order. `match.py` marks it `diff`.
- When only ties are left (the same code with two registers swapped, or `cmp` with its operands
  swapped), the choice depends on symbol numbers: the order of the declarations at the top of the
  file and in the function, and the `CTX` count. Unused locals and empty statements shift it too,
  but are not needed. With the right statements the clean source matches for about one order in
  a thousand; if some pair of places is never right together, the statements are still wrong.
  `WndProc` was found this way (`LOWORD(wParam)` in the `switch` and the index, `EndPaint` in
  each paint branch, `rect_set` on `win_w` rather than on its copy).
- How the compiler (C2.EXE) breaks those ties, read from its disassembly while solving `name_input`:
  - Variables sit in 32 buckets, by symbol number modulo 32. Within a bucket they keep the order
    of first use. Going through the buckets, every live range gets the next id.
  - Colouring picks the range with the lowest cost * 100 / neighbours, and takes `eax ecx edx esi
    edi ebx ebp` in that order. On a tie, the lower id modulo 32 gets the earlier register.
  - Temporaries the compiler makes itself (shared expressions, running pointers) are in the same
    buckets, by their place in the stack frame. So one temporary more or less, even one that
    leaves no code, moves all later ones. The total size of the locals moves them as well.
  - With this the registers can be worked out without compiling. For `name_input` that showed that
    no order of declarations could work until there was one more temporary, in the loop over the
    tabs. Testing `kana_only` as a pointer there gives it, with the same instructions. The original
    may have had something else in that place; many sources compile to the same bytes.
  - `CTX` lines between the locals then give each one its number.

Linking

`link.py` compiles everything, puts the functions at their places in one object file and
links it with the libraries of Visual C++ 4.2. The result has the SHA-1 of the original.
What comes from where:

- The game's code is compiled from the sources here and in `src/auto`.
- The tables and texts (`.data`) and the resources are copied from the original at build
  time, because they are the game's content and not in this repository. The linker still
  lays them out and relocates them.
- The C library is the compiler's `LIBC.LIB`; all of it came out identical.
- The 16 time stamps (header and resource directories) are copied from the original. They
  are the only bytes set after linking.

Three things about the original's build showed up on the way:

- It was built with the Japanese Visual C++. Its `USER32.LIB` has `WINNLSEnableIME`,
  which the English one lacks, and its import libraries hold other hints. `link.py`
  makes copies of the libraries with both corrected.
- LINK sorts the imports by DLL with `qsort`, and which function of one DLL comes first
  is left to the algorithm. The `MSVCRT40.dll` of today's Windows sorts differently.
  `qsort.c` has the old steps, and `link.py` gives a private copy of LINK a small DLL
  with it. The names in the import section are not sorted, so they tell the order the
  linker started from.
- With that, the import table only comes out right if the linker also met one more import
  of KERNEL32 and two more of USER32 and dropped them again. `.reloc` agrees: its size
  counts 100 references more than it holds. So the sources had at least one function that
  nothing called. Which imports those were can't be told; `link.py` uses arbitrary ones.

The object file is put together by hand, with the functions in the original's order and
addresses. How the functions were spread over source files is not known.

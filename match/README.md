# Byte-matching sources

Functions rewritten so that the original compiler produces the same bytes as
in LVNS3.EXE. This proves the source is right, where `src/` is only checked by
reading and testing. The port does not use this folder.

The executable's linker version is 4.20 and Visual C++ 4.2 with `/O2 /Gy`
reproduces its code. You need your own copy of the compiler and of the
original executable; neither is included here.

    py match/match.py --vc <MSVC 4.2 folder> --exe <LVNS3.EXE>
    py match/match.py --vc ... --exe ... -d album_rate match/album.c

The first form lists every function, `-d` shows how one differs. A function
counts as matching when all bytes are equal and all calls, globals and string
literals resolve to the same addresses or contents as in the original.

Notes

- The compiler's register choice depends on what it has seen earlier in the
  file. The unused `extern int ctx_...` lines only reproduce that state. They
  should become unnecessary once the neighbouring functions are written.
- `memset(p, 1, n)` on small arrays is what the original uses, not an
  initialiser.
- `album_rate` does not match yet: same logic, different registers.

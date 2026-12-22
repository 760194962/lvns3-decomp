# Message codes (msg_run 0x4121A0)

Switch on byte − 0x25 (index 0x413820, jumps 0x4136CC). A byte < 0x20 starts a
2-byte character (value − 1 = glyph). `v3` = "typing" (cleared by a click unless
B8 is in force, set again by every visual code), `v2` = per-character wait.

| Code | Args | Meaning |
|---|---|---|
| 25 | 0 | wait for a click (0x404040) |
| 3C 3D 3E 3F 40 41 42 43 | 1 1 0 1 1 1 1 3 | background, erase characters, free background, fill, out effect, H CG, V CG, character |
| 44 a b | 2 | show: 0 0 at once, 0 n one column, 1 0 / 1 n line wipe all / a column (0x418D40 / 0x418F50), 2 0 / 2 n dissolve all / a column (0x4193A0 / 0x419820), 3 0 / 3 n blinds all / a column (0x419D10 / 0x419F30) |
| 45 | 1 | in effect |
| 46 / 48 n | 1 | colour filter n shown at once / logical (0x406160: 1 sepia, 2-4 mono R/G/B, 5 negative, 6 darker) |
| 47 n | 1 | filter for the next background or CG (0x434DEE) |
| 61 / 62 | 2 | variable set / add |
| 70-7C | 0-1 | palette (see scn.md) |
| 80-88 | 0-1 | CD music (see cd-music.md) |
| A0-A8 | 0-2 | sound effect |
| AF | 0 | end |
| B0 / B1 | 0 | new line to the margin / to x 0 |
| B2 / B3 | 0 | wait / page |
| B4 / B5 n | 1 | text / shadow colour: n < 8 → 0xE4 + n, else 0xE5 |
| B6 n | 1 | characters per tick wait (0 = at once) |
| B7 n | 1 | wait n × 10 ms, only while typing |
| B8 / C7 | 0 | no-skip on / off |
| B9 n | 1 | x = margin = n × 8 |
| BA lo hi | 2 | y |
| BB | 0 | dim with a 500 ms flash (0x40F9B0 / 0x40F830) |
| BC n | 1 | quake (0x408280; table n % 10, sound n / 10) |
| BD-C0 n out in | 3 | scene change: background / background / V CG / H CG |
| C1-C3 slot hi lo | 3 | character change: replace / over / clear all first; slot & 0x80 = whole-screen dissolve |
| C4 slot hi lo bg out in | 6 | background and character |
| C5 / C6 | 9 | three characters at once |
| C8 a b / CC a b | 2 | the next 69/6A uses msg_show(n, a, b) / 0x401FF0(n, a, b) |
| C9 | 0 | redraw the text so far (0x413920) |
| CA CB CD | 0 | effects 0x408920, 0x40B230(1), 0x4086A0(1) |
| CE a b | 2 | 0x41C180(a, b) |
| CF n | 1 | weather now (0x415F70) |
| D1-D6, D8-DD, DF-E4, E6-EB, ED-F2 | 0 | hero's names 0-4, glyph 0-5 (0x434CF4 + 12 × name) |
| F3 n | 1 | character palette bookkeeping (0x4218C0) |
| F4 | 0 | 0x43BDFC = 1 |
| F5 / F6 n | 1 | date (calendar) / time (clock) |
| F7 n | 1 | weather at the next scene change |
| F8 n | 1 | zoom punch (0x408A20) |

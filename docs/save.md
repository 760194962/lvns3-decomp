# Saves and the game-state block

`LVNS3_xx.SAV` (00-04 bookmarks, 99 system) is the game-state block at
0x434C40 (9028 bytes) encrypted by 0x405300: bytes 0..0xB2 are a random key,
then `enc[i] = plain[i] + key[i % 0xB3] + i`; the u32 at 0x11C is the byte sum
of the plain block with it zeroed.

Pointers 0x428564 / 68 / 6C / 70 → 0x434C40 (now), 0x4392E0 (previous: the last
choice, 0x40FCE0), 0x432530 (temporary), 0x436F90 (what a save writes; copied
from "now" when a message begins, 0x40FCB0).

| Offset | Field |
|---|---|
| 0xB4 | names: 5 × 6 glyph values (u16, 0xFFFF unused) |
| 0xF0 | weather |
| 0xF2 | character drawing order [6] (u16) |
| 0xFE | script position (the message opcode) |
| 0x100 | script number |
| 0x102 / 0x103 / 0x104 / 0x106 / 0x108 | music, sound effect, its playing flag, loops, fade-in |
| 0x10A / 0x10B / 0x10C / 0x10D | background shown / stored, V CG, H CG |
| 0x10E | characters [6] (u16 id) |
| 0x11A | colour filter |
| 0x120 | script variables (256 bytes; 0x8C queued music, 0x8E next filter, 0x90 choice, 0xAB day, 0xAE time, 0xB0 place, 0xC9 next weather, 0xD2-0xDB message position and colours) |
| 0x1B2 | save time: u16 year, then one byte each for month, day, hour, minute, second |
| 0x1B9 / 0x1BA | clear count (opcode 94 adds 1, stops at 255) / not a bookmark |
| 0x1FE | flags, 512 bytes |
| 0x3FE.. | history: u16, u16, then 2000 × (u16, u16) |

Loading (0x40FD10): music stopped, buffers cleared, variables and flags
restored, script loaded at the saved position, music, background or CG,
characters in drawing order, sound effect, palette, filter, weather, in effect
0, wait 300 ms; the message is then shown again from its start.

## Empty slots, copying and deleting

The list (0x404F40) shows a slot as empty when its file is missing, is not 9028
bytes long, fails the byte sum, or has 0x1BA set. The original never deletes a
file: しおりの初期化 (0x406A40) writes all six with variables and flags zeroed,
0x1AF and 0x1BA set to 1 and the default names.

The names of an empty file still count: changing the names (0x405820) writes
them to the current slot, and opcode 94 takes them back from it.

The port adds コピー / 削除 on a used slot, opened with the backlog button
(`slot_manage` in `src/save.c`). A copy is the same file under the other number;
nothing in it depends on the slot. Deleting writes an empty file as above, with
the names in use if the story is running.

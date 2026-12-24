# Album, Music Room, Endings, Staff Roll & Right-Click Menu

## Memories Album (`LVNS3.ALB`, `0x410630`–`0x411F10`)

`LVNS3.ALB` is a fixed `0x2100` (8448) byte file encrypted the same way as
`LVNS3_xx.SAV`, with a 227-byte random key at `0x00..0xE2`:

- `0xE4` (`int32`): entry count (`0..256`).
- `0xE8` (`uint8`): date stamp hidden (`0` = show red date stamp, non-zero = hide).
- `0xEC` (`256 × 32` bytes): album entries.
- `0x20F4` (`uint32`): sum of all `0x2100` plain bytes with `0x20F4..0x20F7` zeroed.
- Encryption: for `i = 227..0x20FF`, `enc[i] = plain[i] + key[i % 227] + i`.

Each 32-byte entry (`0x410930` / `0x411350`):

| Offset | Field |
|---|---|
| `0x00` | `bg` (`0xFF` if CG) |
| `0x01` | `cg_v` (`0xFF` if none) |
| `0x02` | `cg_h` (`0xFF` if none) |
| `0x03` | `weather` |
| `0x04` | `filter` |
| `0x05` | `day` (`var[0xAB]`, `0xFF` if unknown) |
| `0x06` | `weekday` (`var[0xAD]`) |
| `0x07` | scratch flag during sort (`0` on disk) |
| `0x08..0x13` | `uint16 chr_id[6]` (`0xFFFF` unused) |
| `0x14..0x1F` | `uint16 chr_order[6]` (`0xFFFF` unused) |

Both `cg_load_h` (`0x40FF70`) and `cg_load_v` (`0x410090`) automatically call
`album_add(0)` and `album_save()` during gameplay (`g_43be84 == 4`).

`album_render` (`0x411350`) contains a ghost-photo Easter egg: when `bg % 50 == 39`,
with 50% probability it draws `C1701.LF2`..`C170A.LF2` in slot 0.

`album_rate` (`0x411F10`) computes total and per-heroine CG completion across
9 buckets (8 heroines + other) using the `0xFF`-terminated V/H CG lists pointed
to by `0x4278C0` and `0x427938`.

## Music Room (`0x406C70`, `0x406B60`)

Entered from the hidden 6th item on the title menu (`(416, 252)`). Plays over
background 11 with cherry blossom petals (`weather = 4`). Lists 34 tracks
(`0..33`), mapped to music numbers via `0x428518`, with titles at `0x429AF8`
and composer strings at `0x429808[u16_at_0x425BA8[i]]`.

## Endings, Omake Scenario & Staff Rolls (`0x41E4F0`, `0x41F160`)

- **Opcode `0x94`**: updates the current bookmark slot with cleared-route
  variables (`var[0x50..0x8B]`), the 512-byte seen/event flag bitset (`0x1FE`),
  increments clear count (`0x1B9`), marks current `scn_id` seen, and merges
  everything into `LVNS3_99.SAV` (`0x405630`).
- **Omake scenario (`0x406490`)**: when `var[0x50] == 0xFF` and `(var[0x51] & 3) == 3`
  (all 10 heroines cleared), the bookmark submenu (`0x429150`) gains a 3rd item
  (「お　ま　け」) that launches script `0x0072` (114).
- **Opcode `0x95 00` (`0x41E4F0`)**: plays track 31, shrinks `V93` (or current V CG)
  from `640×480` to `448×336` at `(0, 0)` over white (`t = 5000..7000 ms`),
  fades 14 credit pages (`0x42A528`) from white to pink `(255, 10, 127)` with
  shadow `(255, 194, 229)` while cycling 13 backgrounds (`0x42AA98`) on the
  schedule at `0x42AAE4`, and finishes with `leaf.lf2` + petals. Click skips.
- **Opcode `0x95 nn` (`0x41F160`)**: same shrink (`V98`) and background cycle,
  displaying 14 timed Brand-new Heart lyrics (`0x42A898`, timestamps `0x42AAA8`)
  at `y = 420` while keeping the text palette un-whitened during transitions.

## Right-Click Menu (`0x415110`) & Skip Mode

- Displays current date/weekday (`var[0xAB]`/`var[0xAD]`) at `(208, 80)` (or `y = 48`
  when `Ninomae` is enabled).
- Normally 8 items (`0x429218`): 文字を消す (`pal_undim` / wait / `pal_dim`),
  ロード, セーブ, シナリオ回想 (`0x40E170`, 2000-entry history at save `0x3FE`),
  名前変更 (`0x41F840`), フォント変更, アルバムに追加 (`0x410930(1)`), ゲーム終了.
- When `HKCU\SoftWare\Leaf\ToHeart\Ninomae` is non-zero (`0x406E50`), items 8
  (１つ前の選択肢に戻る, restoring `0x4392E0` saved by `0x40FC20`/`0x40FC50`)
  and 9 (好感度チェック `0x406ED0`, displaying `var[0x14..0x1B]`) are shown.
  More on this switch and other leftovers: `docs/leftovers.md`.
- Seen scripts are tracked in the 512-byte bitset `0x434E3E` (save offset `0x1FE`);
  `0x402C70` sets `g_can_skip` (`0x43BDFC`) when entering a seen script or
  scripts `32..127`, enabling fast-skip (`g_skip` `0x43BE70` / `g_auto_skip` `0x43C264`).

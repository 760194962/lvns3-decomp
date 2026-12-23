# Leaf logo, opening, title and name entry

## LFG ("LEAFCODE", 0x41D700)

    0x00 "LEAFCODE"
    0x08 24 bytes: 16 colours as RGB nibbles (value * 255 / 15)
    0x20 s16 x0/8, y0, x1/8, y1      -> w = (x1 - x0) * 8 + 8, h = y1 - y0 + 1
    0x28 mode, 0x29 transparent index, 0x2C u32 decoded size
    0x30 LZSS: flags MSB first, 1 = literal (sent through the 256-byte table
         at 0x428EF8), 0 = u16 LE: pos = v >> 4, len = (v & 15) + 3;
         ring of 4096 zeros, write position 0xFEE
Each byte is two pixels side by side; the picture fills 2-pixel columns top
to bottom, then the next column to the right. Used by LEAF.LFG and LIGHT.LFG.

## Leaf logo (0x406810)

Front filled with index 15, LEAF.LFG at (0, 40) plus its own offset; CD
track 2 (music 0) once. Fade to white 1600 ms, reveal from white 1600 ms with
entries 5-15 kept white, 80 frames x 62.5 ms of colour cycle (0x4067B0:
entries 5-13 start white; for each, v = frame + entry - 20, on odd v the
row (v/2)/5 of {(0,0,-16),(-16,0,16),(16,-16,0),(0,0,-16),(-16,0,16)} is
added with byte wraparound; entry 14 becomes 208 grey at frame 50), then 25
blind frames (rows k, k-5 .. k-25 from top and bottom, k += 6), 900 ms, fade
to black 1600 ms.

## Opening (0x4073D0)

All waits are 0x407380(t): until the opening clock (GetTickCount when CD
track 3 starts, 0x43DCA4) reaches t ms; a click returns 1 and the opening
ends with trans_out(0) and a CD fade.

1. Background 49, OP00-OP03.LF2 at (120, 90) with petals (weather 4); times
   0x425C00 = 500, 2200, 3700, 6200, 7700, 10200, 11700, 13700: trans_in(0),
   then 4x4 dissolves between picture and empty frame, trans_out(0).
2. LIGHT.LFG regions (w,h)/(x,y) 0x425E10/0x425E28 = 320x320 at 0, 200x200
   at 320, 120x120 at 520; OP_NAME.LF2 over 230 into a 4-aligned box.
   Background 19 (sky) into the back buffer, wait 15000, fade to white
   (800 ms), front = sky, background 0x11 into the back buffer, 0x407BE0(24):
   v = elapsed * 480 / 24000; the screen shows the sky shifted up v rows with
   the top v rows of 0x11 below it. While v <= 70, 0x407F00 draws the flares:
   centre (v*dx/70 - w/2 + 531, v*dy/70 - h/2 - v + 37), dx/dy at 0x425E40 =
   (-317,243), (-190,145), (-126,97); flare value a = p - v*15/70 (bytes,
   skipped if 0 or >= 16); sky index i < 45 becomes i - a, or 1 (white) when
   that wraps or is 0; i >= 45 becomes 1. The palette is whitened by
   (60 - v)/60 for v < 60 (0x40F460). 0x4080F0 draws the credit (values 0/1
   only) for 1 <= v <= 300; above 270 it ORs mask step (v-270)*256/480 (max
   15) from 0x425E60 (16 bytes = 4 rows x 4) into it. Petals 5 during this.
   Then TITLE.LF2 into the back buffer, wait 41700, trans_in(12), wait 48500,
   trans_out(0).
3. Eight scenes (0x425D10, 7 values each: background, then slot/character
   pose three times) at the 40 times of 0x425C30: trans_in(10), pose,
   dissolve, pose, dissolve, pose, dissolve, trans_out(10).
4. V CGs 0x425DF0 = 20 31 41 50 60 70 80 (hex file numbers) shuffled with
   0x403860, then the seventh is replaced by 0x425E0C = 12, so the last picture
   is always V12; times 0x425CD0 (101000 .. 126000), trans_in/out(10), no
   trans_out after the last.
5. Fade to white, background 0x11, title, petals 4, wait 128000, fade from
   white (2400 ms), wait for a click, dim.

## Title (0x40DD80)

If the opening was cut short: background 0x11, title, petals 4,
trans_in(0), wait for a click, dim. Menu 0x40DD40 (0x429070, at (240, 280),
items 34 px apart): ゲームを始める (0x406490), しおりの初期化 (0x406A40),
思い出のアルバム (0x410A90), フォント変更 (0x4148F0), 終了する, and a blank
sixth item positioned by its own B9/BA codes at (416, 252) that opens the
music room (0x406C70). A timeout (-1) replays the opening.

0x406490: choose a slot (0x414C30). A used slot offers 続きから/初めから
(0x429150, a third item when every ending is seen). An empty slot starts a
new game with name entry: CD track 4 (music 2), background 11, petals 4,
trans_in(0), 300 ms, dim, name entry, trans_out(0), script 0000. 初めから on a
used slot keeps the bookmark's names and goes straight to script 0000.

## Name entry (0x41F840)

Names in the game state at 0x434CF4, 6 glyph values each (0xFFFF empty; 258
while editing, drawn as a box). Order: 0 苗字, 1 名前, 3 名前の読み (kana tab
only), 2 あだ名; right click goes back one (from the first it keeps the old
names). Summary at (176, 90 + 40k) with values at x 320, よろしいですか？ at
(224, 280), はい/いいえ at x 272. Name 4 is name 3 with hiragana (64-143)
moved to katakana (+81).

0x41FC60 screen: prompt at (32, 24), name at (176, 24) with the cursor in
0xE8, buttons ← → 削除 標準 (0x42AC48, y 24), white rules with black shadow at
y 56, 308 and (other tabs) 420, tabs かな 漢字 画数 決定 at y 434 (▶ before the
current one). Upper grid 20 x 8 at (32, 76), 28 px cells (24 px hit area),
column 21 holds the arrows 251/252 that scroll one row. かな: 360 values at
0x42AD10. 漢字: 60 readings at 0x42AFE0 (3 x 20 at y 326) choose the list.
画数: 1-24 at (32 + 72c, 326 + 28r) choose the list. 標準 restores
0x42ACF8[name]. Hover is 0xE8; the keys move the mouse pointer 8 px per
10 ms.

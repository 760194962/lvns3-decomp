# Developer Leftovers & Hidden Features

What the original `LVNS3.EXE` (1.00) and `LVNS3SCN.PAK` still hold from
development. Read from the code and the data; the scripts below were read, not
played.

## `Ninomae`: hidden right-click items (works)

The one hidden feature that still works in the release.

- `check_ninomae` (`0x406E50`) reads the DWORD
  `HKCU\SoftWare\Leaf\ToHeart\Ninomae`. `game_main` calls it each time the title
  menu returns, so a change counts from the next start or load on the title.
- Nothing in the game writes the value and no menu mentions it.
- Non-zero gives the right-click menu (`0x415110`) 10 items instead of 8:
  - １つ前の選択肢に戻る: back to the previous choice (grey when there is none).
  - 好感度チェック (`0x406ED0`): the affection values of the 8 heroines
    (`var[0x14..0x1B]`) as numbers.

In the port: `NINOMAE RCLICK+` in the debug menu, or `--ninomae` on the desktop
command line.

## `DEBUG_MENU`: a menu without code (does not work)

The resources hold a second menu next to the real one (`MAX_MENU`):

| Id | Item (popup 表示) |
|---|---|
| 40110 | `F_TMP` |
| 40111 | `F_MAIN` |
| 40112 | `F_SCN` |
| 40113 | `F_VIS` |
| 40114 | `F_HVIS` |
| 40115 | `F_HINT` |
| 40116 | `F_CHR` |
| 40117 | `FLAGS` |

By the names, it showed groups of script variables and flags; that is a guess.
The window class loads only `MAX_MENU`, the name `DEBUG_MENU` is nowhere outside
the resources, and `WndProc` (`0x4172F0`, byte-identical in `match/wndproc.c`)
has no case for these ids. Loading the menu by hand would show items that do
nothing.

Two dialogs are left over in the same way (the EXE imports no dialog function):

- `MAX_DIALOG`, 環境設定: the music, PCM, fast seen text and mouse options as
  check boxes. The release has them in the menu bar.
- `FONT_DIALOG`, フォントの作成: a progress bar for making fonts, which
  `MKFONT.EXE` does in the release.

## Scripts nothing jumps to

No script holds a jump to these, and apart from loading a save the EXE itself
starts only `0x0000`, `0x0072` and the daily scripts (`0x31` + day):

| Script | Content |
|---|---|
| `00F0` | Placeholder from development: the story is not finished past this point and will return to the title; use １つ前の選択肢に戻る to choose again. It then remarks that this item seems to be gone this time. That is the item `Ninomae` brings back. |
| `00F1`, `00F2` | Promotion from before the release: the heroines introduce the game to the viewer. |
| `00F3` | The heroines one by one: a short scene and a profile each. |
| `0088`, `0090`, `0095` | Empty stubs that return at once (`2E`). |

In the port: `JUMP SCN` in the debug menu; `00F1`–`00F3` are also bookmarks.

## The port's debug menu

F9 / ZL+ZR+Plus (`port/debug_menu.c`) was written for the port. It is not a
restored `DEBUG_MENU`; only its `NINOMAE` line switches something the original has.

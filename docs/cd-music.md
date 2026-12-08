# CD music

Functions: `cd_play` 0x401230, `cd_stop` 0x401490, `cd_mark_finish` 0x401510,
`cd_fade_out` 0x401520, `cd_wait_end` 0x401610, `cd_poll_loop` 0x401190.

**Track number.** `cd_play(n, loop)` reads `g_music_to_track[n]` (0x428540), adds 1,
and adds 1 again before playing: the CD track is `table[n] + 2` (music 0 = track 2,
track 1 being data). The table is the identity for 0–26, then 27–31 → 29–33 and
32/33 → 27/28, so the music-room list at 0x428518 (0…26, 32, 33, 27…31) is CD order.

**Playing.** TMSF seek to the track, MSF length of the track (`MCI_STATUS_LENGTH`
with `MCI_TRACK`), play from the track start to that length. A looping track stops
2 s 37 frames (187 frames) before the length. The MCI length runs to the next track's
start, so the cut lands in the next pregap.

**State.** `g_cd_current` (0x434D42, 0xFF none), `g_cd_state` (0x434880: 0 stopped,
1 playing, 2 finish), `g_cd_loop` (0x432352).

- `cd_poll_loop`: if looping, state 1, holdoff `g_cd_holdoff` run out, and the MCI mode
  is stopped (0x20D): stop and `cd_play(current, 1)` again.
- Script `80 n` / `88 n`: nothing if `n` is current; else, if something is current,
  `cd_mark_finish`, `cd_fade_out`, `cd_stop`; then `cd_play(n, 1 / 0)`.
- `81` → `cd_mark_finish` (no more loops). `82` → `cd_stop`. `83 x`, `84 x` → no-ops.
- `85` → `cd_fade_out`: if state ≠ 0, current ≠ 0xFF and the aux device supports
  volume: 32 `auxSetVolume` steps with `wait_ticks(3)` (≈ 960 ms), stop, restore volume.
- `86` → `cd_wait_end`: only in state 1; one-shot: poll every 600 ms until stopped; then stop.
- `87 n`: if `n` is current, clear `g_cd_queued` and turn state 2 back to 1; else queue `n`.
- Scene changes in messages (0x412D09, 0x412FE9), after loading the picture: if state
  is 2, `cd_fade_out` and then, if queued, `cd_play(queued, 1)`. The queue is cleared.
